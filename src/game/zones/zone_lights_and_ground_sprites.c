#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/zones/zone_lights_and_ground_sprites.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

typedef struct SwingingLampPresets {
    u32 word;
} SwingingLampPresets;

typedef struct LightFadePresets {
    u16 half;
} LightFadePresets;

/* Each light handler receives its slot in gZoneLightEffectCallbacks.
 * The cycle tables start at slot 0x18, the owned lights at 0x45,
 * the swinging lamps at 0x33 and the fades at 0x38.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gZoneLightCyclePresets[4] = { 1, 2, 3, 4 };
const u8 gZoneLightCycleCallbackSets[4] = { 23, 24, 25, 26 };
const u8 gZoneLightCycleObjectIds[4] = { 246, 243, 237, 240 };
const u8 gZoneLightOwnedCallbackSets[4] = { 27, 28, 29, 30 };
const SwingingLampPresets gZoneSwingingLampPresets = { 0x02030405 }; // the bytes 2, 3, 4, 5
const LightFadePresets gZoneLightFadePresets = { 0x0001 }; // the bytes 0, 1

void bzero(void *, s32);
void light_set_ambient(s32, s32, s32, u8);

void lights_reset(void) {
    s32 i;
    gPointLights = NULL;
    gAmbientLightChanged = 1;
    gAmbientLightZones = NULL;
    gDirectionalLightZones = NULL;
    light_set_ambient(0xFF, 0xFF, 0xFF, 0);
    gDirectionalLightColor[0] = 0;
    gDirectionalLightColor[1] = 0;
    gDirectionalLightColor[2] = 0;
    gDirectionalAmbientColor[0] = 0xFF;
    gDirectionalAmbientColor[1] = 0xFF;
    gDirectionalAmbientColor[2] = 0xFF;
    for (i = 0; i < 4; i++) {
        gViewLightDirections[i][0] = 0x7F;
        gViewLightDirections[i][1] = 0;
        gViewLightDirections[i][2] = 0;
    }
    gDirectionalLightAmount = 0;
    gDirectionalAmbientAmount = 0;
    bzero(gBlackLight, sizeof(gBlackLight));
}
void zone_setup_light(u32);

void zones_setup_lights(void) {
    u32 var_s0;

    var_s0 = 0;
    if (gZoneCount != 0) {
        do {
            zone_setup_light(var_s0);
            var_s0 += 1;
        } while (var_s0 < gZoneCount);
    }
}

void *memory_alloc(s32, s32, s32, s32);
void zone_ambient_start_effect(s32);
void zone_light_start_effect(PointLight *, s32);

void zone_setup_light(u32 index) {
    s32 type;
    s32 bgr[3];
    u32 color;
    s16 x;
    s16 y;
    s16 z;
    s32 settings;
    s32 strength;
    s32 enabled;
    s32 duration;
    PointLight *light;
    s32 callback;

    type = gZones[index].kindAndShape >> 2;
    switch (type) {
    case ZONE_KIND_LIGHT_SETUP:
    case ZONE_KIND_LIGHT_CONTROL:
    case ZONE_KIND_LIGHT_DIRECTIONAL:
        color = gZones[index].unk_18.w;
        bgr[2] = color & 0xFF;
        bgr[1] = (color >> 8) & 0xFF;
        bgr[0] = (color >> 16) & 0xFF;
        gZones[index].flags |= 4;
        switch (type) {
        case ZONE_KIND_LIGHT_CONTROL:
            light_set_ambient(bgr[2], bgr[1], bgr[0], 0);
            if (gZones[index].unk_20 != 0) {
                zone_ambient_start_effect(gZones[index].unk_20);
            }
            break;
        case ZONE_KIND_LIGHT_SETUP:
            x = gZones[index].x;
            y = gZones[index].y;
            z = gZones[index].z;
            settings = (gZones[index].unk_1C.w >> 8) & 0xFF;
            strength = (gZones[index].unk_18.w >> 24) & 0x7F;
            enabled = (gZones[index].unk_18.w >> 31) & 1;
            callback = gZones[index].unk_20 & 0xFFFF;
            duration = (gZones[index].unk_20 >> 16) & 0xFFFF;
            light = point_light_create_for_zone(x, y, z, settings, bgr[2], bgr[1], bgr[0], strength, enabled,
                duration);
            if (light != 0 && callback != 0) {
                zone_light_start_effect(light, callback);
            }
            break;
        case ZONE_KIND_LIGHT_DIRECTIONAL:
            gDirectionalLightColor[0] = bgr[2];
            gDirectionalLightColor[1] = bgr[1];
            gDirectionalLightColor[2] = bgr[0];
            gDirectionalAmbientColor[0] = gZones[index].unk_1C.w & 0xFF;
            gDirectionalAmbientColor[1] = (gZones[index].unk_1C.w >> 8) & 0xFF;
            gDirectionalAmbientColor[2] = (gZones[index].unk_1C.w >> 16) & 0xFF;
            gDirectionalLightAmount = (gZones[index].unk_1C.w >> 24) & 0xFF;
            gDirectionalAmbientAmount = (gZones[index].unk_18.w >> 24) & 0xFF;
            break;
        }
        break;
    case ZONE_KIND_LIGHT_AMBIENT_LOCAL: {
        LevelPointLink *link = memory_alloc(sizeof(LevelPointLink), 1, 0, 0);
        link->point = &gZones[index];
        link->next = gAmbientLightZones;
        gAmbientLightZones = link;
    } break;
    case ZONE_KIND_LIGHT_DIRECTIONAL_LOCAL: {
        LevelPointLink *link = memory_alloc(sizeof(LevelPointLink), 1, 0, 0);
        link->point = &gZones[index];
        link->next = gDirectionalLightZones;
        gDirectionalLightZones = link;
    } break;
    }
}

void zone_light_start_swing_50(PointLight *light, u8 slot) {
    light_effect_create_swing_50(light, 0xFF, 1);
}

void zone_light_start_flicker_20(PointLight *light, u8 slot) {
    light_effect_create_flicker_20(light, 0xFF, 1);
}
typedef struct {
    u8 bytes[4];
} ZoneLightEventSets;

extern ZoneLightEventSets gZoneLightEventSets;

void zone_light_start_event_set(PointLight *light, s32 slot) {
    LightSettings descriptor;
    ZoneLightEventSets packed = gZoneLightEventSets;

    descriptor.flags = 0;
    descriptor.updateCallback = -1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = packed.bytes[slot - 3];
    light_effect_create_with_light(&descriptor, light, 0, 0xFF, 1);
}

void zone_light_start_follow_object(PointLight *light, u8 slot) {
    light_effect_create_on_placed_object(light, 0xFF, 1);
}
typedef struct {
    u8 bytes[5];
} ZoneLightEventSets2;

extern ZoneLightEventSets2 gZoneLightEventSets2;

void zone_light_start_event_set_2(PointLight *light, s32 slot) {
    LightSettings descriptor;
    ZoneLightEventSets2 packed = gZoneLightEventSets2;

    descriptor.flags = 0;
    descriptor.updateCallback = -1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = packed.bytes[slot - 8];
    light_effect_create_with_light(&descriptor, light, 0, 0xFF, 1);
}


void zone_light_start_swing_127(PointLight *light, u8 slot) {
    light_effect_create_swing_127(light, 0xFF, 1);
}
LightEffect *light_effect_create_sparks();

void zone_light_start_sparks_row_0(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 0, 0, 0xE, 0xFF, 1);
}

void zone_light_start_swing_28(PointLight *light, u8 slot) {
    light_effect_create_swing_28(light, 0xFF, 1);
}
void spark_light_create_model(LightEffect *arg0);

void zone_light_start_sparks_with_model(PointLight *light, s32 slot) {
    LightEffect *sparks;

    sparks = light_effect_create_sparks(light, 0, 2, 0xE, 0xFF, 1);
    if (sparks != 0) {
        spark_light_create_model(sparks);
    }
}
void swinging_beam_lamp_create(PointLight *arg0, u8 arg1, u8 arg2, s32 arg3);

void zone_light_start_swinging_beam_lamp_0(PointLight *light, u8 slot) {
    swinging_beam_lamp_create(light, 0, 0xFF, 1);
}
void zone_light_start_swinging_beam_lamp_1(PointLight *light, u8 slot) {
    swinging_beam_lamp_create(light, 1, 0xFF, 1);
}
void swinging_lamp_create(PointLight *arg0);

void zone_light_start_swinging_lamp(PointLight *light, s32 slot) {
    swinging_lamp_create(light);
}
void zone_light_start_loud_sparks_row_0(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 1, 0, 0xE, 0xFF, 1);
}
LightEffect *light_effect_create_flicker_22(PointLight *arg0, u8 arg1, s32 arg2);

void zone_light_start_flicker_22(PointLight *light, u8 slot) {
    light_effect_create_flicker_22(light, 0xFF, 1);
}
LightEffect *light_effect_create_color_pulse(PointLight *arg0, u8 arg1, u8 arg2, u8 arg3, s8 arg4, s16 arg5, u8 arg6, s32 arg7);

void zone_light_start_color_pulse_row_1(PointLight *light, u8 slot) {
    light_effect_create_color_pulse(light, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
LightEffect *light_effect_create_flicker(PointLight *arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void zone_light_start_flicker_row_1(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 1, 6, 0, 0x12C, 2, 0xFF, 1);
}
void *memcpy(void *, const void *, u32);
LightEffect *light_effect_create_cycle(PointLight *, u8, u8, u8, s16, s8, s8, s8, s8, s8, s32, u8, s32);

/* What light_effect_create_cycle makes: a light with 0x30 bytes of its own before the payload of the caller. */
typedef struct ZoneCycleLight {
    LightEffect light;
    u8 unk_18[0x30];
} ZoneCycleLight;

void zone_light_start_cycle(PointLight *light, s32 slot) {
    LightEffect *result;
    u8 objectId[1];

    objectId[0] = gZoneLightCycleObjectIds[slot - 0x18];
    result = light_effect_create_cycle(light, gZoneLightCyclePresets[slot - 0x18],
                                       gZoneLightCycleCallbackSets[slot - 0x18], 2, 0x12C, 0xC, -1, 0, -1, 1, 1,
                                       0xFF, 1);
    if (result != 0) {
        memcpy((ZoneCycleLight *)result + 1, objectId, 1);
    }
}

void zone_light_start_owned_without_update(PointLight *light, s32 slot) {
    LightSettings settings;

    settings.flags = 2;
    settings.updateCallback = -1;
    settings.timer = 0x12C;
    settings.callbackSet = gZoneLightOwnedCallbackSets[slot - 0x45];
    light_effect_create_with_light(&settings, light, 0, 0xFF, 1);
}
LightEffect *light_effect_create_flashes(PointLight *arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void zone_light_start_flashes_row_1(PointLight *light, u8 slot) {
    light_effect_create_flashes(light, 1, 0, 2, 0x12C, 0xD, 0xFF, 1);
}
void zone_light_start_flicker_row_2(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 2, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_20(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0x14, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_3(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 3, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680LightParameters {
    s32 index;
    f32 offset;
    f32 radius;
} Game36680LightParameters;

s32 pulse_track_add(s32, f32, u8, u8, u8, u8, u8, u8);
/* These callers consume the allocation pointer left by light_effect_create_with_light. */
LightEffect *light_effect_create_with_settings(PointLight *, u8, s8, s16, u8, s32, u8, s32);

void zone_light_start_pulse_track_90(PointLight *light, s32 slot) {
    LightEffect *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 90.0f;
    parameters.index = pulse_track_add(0, 0.0f, 0, 0, 0, 220, 220, 255);
    result = light_effect_create_with_settings(light, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        memcpy(result + 1, &parameters, 12);
    }
}
void zone_light_start_pulse_track_50(PointLight *light, s32 slot) {
    LightEffect *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 50.0f;
    parameters.index = pulse_track_add(0, 0.0f, 0, 0, 0, 220, 220, 255);
    result = light_effect_create_with_settings(light, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        memcpy(result + 1, &parameters, 12);
    }
}
LightEffect *light_effect_create_swing(PointLight *arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);

void zone_light_start_swing_row_1(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 1, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_2(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 2, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flicker_row_4(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 4, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_5(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 5, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_loud_sparks_row_1(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 1, 1, 0xE, 0xFF, 1);
}
void zone_light_start_swing_row_3(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 3, 5, 0x12C, 0, 0, 0xFF, 1);
}
void light_effect_create_without_update(PointLight *, u8, u8, s32);

void zone_light_start_without_update_32(PointLight *light, u8 slot) {
    light_effect_create_without_update(light, 0x20, 0xFF, 1);
}
void zone_light_start_switched_sparks_row_3(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 1, 3, 0x23, 0xFF, 1);
}
void zone_light_start_switched_swing_row_4(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 4, 0x24, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_pulse_track_60(PointLight *light, s32 slot) {
    LightEffect *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 60.0f;
    parameters.index = pulse_track_add(1, 0.1f, 100, 100, 100, 255, 100, 100);
    result = light_effect_create_with_settings(light, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        memcpy(result + 1, &parameters, 12);
    }
}
void zone_light_start_swing_row_5(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 5, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_6(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 6, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flicker_row_7(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 7, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_9(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 9, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_10(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0xA, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_11(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0xB, 0x26, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_loud_sparks_row_4(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 1, 4, 0xE, 0xFF, 1);
}
void zone_light_start_swing_row_7(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 7, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flashes_row_2(PointLight *light, u8 slot) {
    light_effect_create_flashes(light, 2, 0, 2, 0x12C, 0xD, 0xFF, 1);
}

void zone_light_start_swinging_beam_lamp(PointLight *light, s32 slot) {
    SwingingLampPresets presets;

    presets = gZoneSwingingLampPresets;
    swinging_beam_lamp_create(light, *((u8 *)&presets + slot - 0x33), 0xFF, 1);
}
LightEffect *light_effect_create_fade(PointLight *, u8, u8, s32);

void zone_light_start_fade(PointLight *light, s32 slot) {
    LightFadePresets presets;

    presets = gZoneLightFadePresets;
    light_effect_create_fade(light, *((u8 *)&presets + slot - 0x38), 0xFF, 1);
}
void zone_light_start_swing_row_8(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 8, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_9(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 9, 0x28, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flicker_row_15(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0xF, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_swing_row_10(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 0xA, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_sparks_row_5(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 0, 5, 0xE, 0xFF, 1);
}
void zone_light_start_swing_row_11(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 0xB, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_12(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 0xC, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_13(PointLight *light, u8 slot) {
    light_effect_create_swing(light, 0xD, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_color_pulse_row_1_again(PointLight *light, u8 slot) {
    light_effect_create_color_pulse(light, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
void zone_light_start_flicker_row_17(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0x11, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_18(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0x12, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_19(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0x13, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_21(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0x15, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct PendulumObjectIds {
    u8 bytes[6];
} PendulumObjectIds;

typedef struct PendulumLightParams {
    f32 offset;
    f32 angleScale;
    s32 object;
    f32 x;
    f32 y;
    f32 z;
} PendulumLightParams;

s32 light_pendulum_init_attachment(u8, void *);
extern PendulumObjectIds gLightPendulumObjectIds;

void zone_light_start_pendulum(PointLight *light, s32 slot) {
    LightSettings descriptor;
    PendulumLightParams attachment;
    s32 row;
    PendulumObjectIds indices = gLightPendulumObjectIds;
    LightEffect *result;

    row = (gLevel == LEVEL_THE_WINDMILL) ? 1 : 0;
    if (light_pendulum_init_attachment(indices.bytes[row * 3 + slot - 0x49], &attachment) != 0) {
        descriptor.flags = 0;
        descriptor.updateCallback = 0x17;
        descriptor.timer = 0x12C;
        descriptor.callbackSet = 0;
        result = light_effect_create_with_light(&descriptor, light, 0x18, 255, 1);
        if (result != 0) {
            memcpy(result + 1, &attachment, 0x18);
        }
    }
}
void zone_light_start_flicker_row_22(PointLight *light, u8 slot) {
    light_effect_create_flicker(light, 0x16, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct PendulumObjectPosition {
    u8 unk_0[0x10];
    s16 x;
    s16 y;
    s16 z;
} PendulumObjectPosition;

extern PendulumObjectIds gLongLightPendulumObjectIds;

void zone_light_start_long_pendulum(PointLight *light, s32 slot) {
    LightSettings descriptor;
    PendulumLightParams attachment;
    s32 unused;
    PendulumObjectIds indices = gLongLightPendulumObjectIds;
    LightEffect *result;

    attachment.object = (s32)placed_object_find_by_id(indices.bytes[slot - 0x50]);
    if (attachment.object != 0) {
        attachment.offset = -400.0f;
        attachment.angleScale = 4.0f;
        attachment.x = ((PendulumObjectPosition *)attachment.object)->x;
        attachment.y = ((PendulumObjectPosition *)attachment.object)->y;
        attachment.z = ((PendulumObjectPosition *)attachment.object)->z;
        descriptor.flags = 0;
        descriptor.updateCallback = 0x17;
        descriptor.timer = 0x12C;
        descriptor.callbackSet = 0;
        result = light_effect_create_with_light(&descriptor, light, 0x18, 255, 1);
        if (result != 0) {
            memcpy(result + 1, &attachment, 0x18);
        }
    }
}
void zone_light_start_sparks_row_6(PointLight *light, u8 slot) {
    light_effect_create_sparks(light, 0, 6, 0xE, 0xFF, 1);
}
void zone_light_start_loud_sparks(PointLight *light, s32 slot) {
    light_effect_create_sparks(light, 1, (slot - 0x50) & 0xFF, 0xE, 0xFF, 1);
}
typedef void (*ZoneLightEffectCallback)(PointLight *light, s32 slot);

void zone_light_start_effect(PointLight *light, s32 slot) {
    ZoneLightEffectCallback callback;

    if ((slot > 0) && (slot < 0x59)) {
        callback = gZoneLightEffectCallbacks[slot];
        if (callback != 0) {
            callback(light, slot);
        }
    }
}
s32 osGetCount(void);

void zone_ambient_start_color_cycle(s32 slot) {
    f32 parameters[12];
    f32 fraction;
    s32 seed;
    TimedEffect *result;

    parameters[0] = 35.0f;
    parameters[1] = 35.0f;
    parameters[2] = 60.0f;
    parameters[3] = 34.0f;
    parameters[4] = 30.0f;
    parameters[5] = 50.0f;
    seed = osGetCount();
    fraction = (f32)((random_u32() * seed) & 0xFFFFU) * 1.5259022e-05f;
    parameters[6] = (fraction + fraction) * 3.1415927f;
    seed = osGetCount();
    fraction = (f32)((random_u32() * seed) & 0xFFFFU) * 1.5259022e-05f;
    parameters[7] = (fraction + fraction) * 3.1415927f;
    seed = osGetCount();
    fraction = (f32)((random_u32() * seed) & 0xFFFFU) * 1.5259022e-05f;
    parameters[8] = (fraction + fraction) * 3.1415927f;
    parameters[9] = -0.13700001f;
    parameters[10] = 0.048f;
    parameters[11] = 0.007f;
    result = timer_callback_object_create(0x12C, -1, 0x2D, -1, 0, 0, 0x30, 255, 1);
    if (result != 0) {
        memcpy(result + 1, parameters, 0x30);
    }
}
typedef void (*ZoneAmbientEffectCallback)(s32 slot);

void zone_ambient_start_effect(s32 slot) {
    ZoneAmbientEffectCallback callback;

    if ((slot > 0) && (slot < 6)) {
        callback = gZoneAmbientEffectCallbacks[slot];
        if (callback != 0) {
            callback(slot);
        }
    }
}

void bzero(void *, s32);
s32 asset_load_path_into(s32, s32, s32, ...);

void ground_sprites_load_choices(s32 level) {
    bzero(gGroundSpriteChoices, sizeof(gGroundSpriteChoices));
    asset_load_path_into((s32)gGroundSpriteChoices, sizeof(gGroundSpriteChoices), 3, 0xC, level, 0xA);
    bzero(gGroundSpriteTextures, sizeof(gGroundSpriteTextures));
    bzero(gGroundSpriteFrameAddresses, sizeof(gGroundSpriteFrameAddresses));
}
typedef struct Game36680ResourceChoice {
    u16 id;
    u16 flags;
} Game36680ResourceChoice;

/* The second argument counts variadic resource-path components. */
u8 *asset_find_rom_address(s32 *, s32, ...);

void ground_sprites_find_textures(void) {
    s32 i;
    u32 id;
    s32 size;
    u32 length;

    for (i = 0; i < 15; i++) {
        gGroundSpriteTextures[i].source = NULL;
        gGroundSpriteTextures[i].buffer = 0;
        gGroundSpriteTextures[i].size = 0;
        gGroundSpriteTextures[i].active = 0;
        id = ((Game36680ResourceChoice *)gGroundSpriteChoices)[i].id;
        if (id != 0xFF && (gGroundSpriteTriangleCounts[i] != 0 ||
            ((Game36680ResourceChoice *)gGroundSpriteChoices)[i].id == 0x3B)) {
            gGroundSpriteTextures[i].source = asset_find_rom_address(&size, 2, 0, id);
            gGroundSpriteTextures[i].size = (size + 15) & ~15;
            length = gGroundSpriteTextureInfo[id].frameSize;
            if (size == 0 || length == 0) {
                length = 0;
                gGroundSpriteTextures[i].source = NULL;
            }
            gGroundSpriteTexCoordLimits[i][0] = (gGroundSpriteTextureInfo[id].textureWidth << 5) - 1;
            gGroundSpriteTexCoordLimits[i][1] = ((length / gGroundSpriteTextureInfo[id].textureWidth) << 6) / 5 - 1;
        }
    }
}

void ground_sprite_type_init(s32 slot, s32 textureId, s32 selector) {
    const GroundSpriteTexture *info;
    u8 *cursor;
    s32 flags;

    if (textureId != 255) {
        cursor = &gGroundSpriteAnimationLengths[slot];
        info = &gGroundSpriteTextureInfo[textureId];
        *cursor = info->frames;
        flags = info->flags;
        if (flags & 0x10) {
            *cursor -= 1;
            gGroundSpriteTouchedFrames[slot] = *cursor;
        } else {
            gGroundSpriteTouchedFrames[slot] = 0;
        }
        if (flags & 0x80) {
            gGroundSpriteDrawPasses[slot] = 2;
        } else {
            gGroundSpriteDrawPasses[slot] = 1;
        }
        cursor = (u8 *)gGroundSpriteDimensions[slot];
        ((s16 *)cursor)[0] = info->width;
        ((s16 *)cursor)[1] = info->height;
        gGroundSpriteTextureIds[slot] = textureId;
        gGroundSpriteChoiceRows[slot] = selector & 0xFF7F;
        if (selector & 0x80) {
            gGroundSpriteTwoPhaseMask |= 1 << slot;
        }
        if (flags & 1) {
            gGroundSpriteBounceMask |= 1 << slot;
        }
        if (flags & 8) {
            gGroundSpriteRandomDirectionMask |= 1 << slot;
        }
    } else {
        gGroundSpriteAnimationLengths[slot] = 0;
    }
    textureId = gGroundSpritePairDefaults[slot];
    gGroundSpriteTriangleCounts[slot] = 0;
    cursor = gGroundSpriteSlotPairs[slot];
    cursor[0] = textureId;
    cursor[1] = textureId;
}
s32 guRandom(void);

u32 ground_sprite_add(u32 spriteIndex, s32 slot, s32 shade, s16 x, s16 y,
                  s16 z, s32 scaleRange, u8 variant, s32 phaseSeed) {
    s16 scale;

    if (spriteIndex >= gSceneHeader->maxGroundSprites - 1) {
        return gSceneHeader->maxGroundSprites - 1;
    }
    gGroundSprites[spriteIndex].x = x;
    gGroundSprites[spriteIndex].y = y;
    gGroundSprites[spriteIndex].z = z;
    if (gGroundSpriteAnimationLengths[slot] >= 2) {
        if ((1 << slot) & gGroundSpriteTwoPhaseMask) {
            gGroundSprites[spriteIndex].phase = (slot << 2) + (phaseSeed & 1);
        } else {
            // RULE-EXCEPTION: operand order, 0x1500AFE8 addu $t6,$t3,$t5 adds spriteIndex & 3 first; (slot << 2) + (spriteIndex & 3) scores 400
            gGroundSprites[spriteIndex].phase = (spriteIndex & 3) + (slot << 2);
        }
    } else {
        gGroundSprites[spriteIndex].phase = 0x3C;
    }
    gGroundSprites[spriteIndex].type = (shade << 5) | slot;
    gGroundSprites[spriteIndex].variant = variant;
    gGroundSprites[spriteIndex].texture = gGroundSpriteTextureIds[slot];
    if (scaleRange != 0) {
        // RULE-EXCEPTION: redundant + scaleRange - scaleRange, reference performs it (0x1500B07C addu $t2,$t8,$a3; 0x1500B084 subu $a0,$t2,$a3); without it scores 4635
        scale = guRandom() % scaleRange + scaleRange - scaleRange + 0x100;
        gGroundSprites[spriteIndex].width = (gGroundSpriteDimensions[slot][0] * scale) >> 10;
        if (gGroundSpriteTextureInfo[gGroundSpriteTextureIds[slot]].flags & 4) {
            scale = scale + (guRandom() % scaleRange) * 4;
        }
        gGroundSprites[spriteIndex].height = (gGroundSpriteDimensions[slot][1] * scale) >> 10;
    } else {
        gGroundSprites[spriteIndex].width = gGroundSpriteDimensions[slot][0] >> 2;
        gGroundSprites[spriteIndex].height = gGroundSpriteDimensions[slot][1] >> 2;
    }
    return spriteIndex + 1;
}
u32 ground_sprite_add(u32, s32, s32, s16, s16, s16, s32, u8, s32);

#define LERP(a, b, t) ((a) + (t) * (f32)((b) - (a)))
#define FLERP(a, b, t) ((a) + (t) * ((b) - (a)))
u32 ground_sprites_scatter_on_triangle(s16 count, u8 variant, s32 slot, s32 shade, u32 nextIndex, s16 **vertices) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(nextIndex, slot, shade,
                (s16)FLERP(LERP(vertices[0][0], vertices[1][0], weights[0]), vertices[2][0], weights[1]),
                FLERP(LERP(vertices[0][1], vertices[1][1], weights[0]), vertices[2][1], weights[1]),
                FLERP(LERP(vertices[0][2], vertices[1][2], weights[0]), vertices[2][2], weights[1]),
                128, variant, nextIndex);
            index++;
            weights += 2;
            nextIndex = result;
        } while (index != n);
    }
    return nextIndex;
}

typedef struct {
    Vec3f points[3];
} Game36680Triangle;

void collision_compute_triangle_plane(Game36680Triangle);

u32 ground_sprites_place_pattern(s16 pattern, s32 variant, s32 slot, s32 shade, u32 nextIndex, s16 **vertices) {
    f32 centerX;
    f32 centerY;
    f32 centerZ;
    u32 index;
    f32 x;
    f32 y;
    f32 z;
    Game36680Triangle triangle;

    centerX = 0.0f;
    centerY = 0.0f;
    centerZ = 0.0f;
    for (index = 0; index < 3; index++) {
        triangle.points[index].x = vertices[index][0];
        triangle.points[index].y = vertices[index][1];
        triangle.points[index].z = vertices[index][2];
        centerX += triangle.points[index].x / 3.0f;
        centerY += triangle.points[index].y / 3.0f;
        centerZ += triangle.points[index].z / 3.0f;
    }
    collision_compute_triangle_plane(triangle);
    for (index = 1; index <= gGroundSpritePatterns[pattern][0] * 2;) {
        x = gGroundSpritePatterns[pattern][index++] + centerX;
        z = gGroundSpritePatterns[pattern][index++] + centerZ;
        if (gTrianglePlaneY != 0.0f) {
            y = (gTrianglePlaneDot - gTrianglePlaneX * x - gTrianglePlaneZ * z) / gTrianglePlaneY;
        } else {
            y = centerY;
        }
        nextIndex = ground_sprite_add(nextIndex, slot, shade, (s16)(s32)x, (s32)y, (s32)z,
                            0x80, ((u8 *)&variant)[3], (s32)gGroundSpritePhaseSeedMask >> slot);
    }
    gGroundSpritePhaseSeedMask ^= 1 << slot;
    return nextIndex;
}

u32 ground_sprite_place_with_sound(s16 soundDistance, u8 variant, s32 slot, s32 shade, u32 nextIndex, s16 **vertices) {
    u16 distance;
    s32 x;
    s32 y;
    s32 z;

    distance = soundDistance;
    x = (vertices[0][0] + vertices[1][0] + vertices[2][0]) / 3;
    y = (vertices[0][1] + vertices[1][1] + vertices[2][1]) / 3;
    z = (vertices[0][2] + vertices[1][2] + vertices[2][2]) / 3;
    nextIndex = ground_sprite_add(nextIndex, slot, shade, (s16)x, (s16)y, (s16)z, 0x80, variant, nextIndex);
    if ((f32)(u16)soundDistance > 62.5f) {
        distance = 62;
    }
    sound_start_dynamic(0x4D, (s16)x, (s16)y, (s16)z, 0x8000, distance, distance >> 3, 0, 0, 0, 0, 0);
    return nextIndex;
}
void ground_sprites_place_rising(s16 count, u8 variant, s32 slot, s32 shade, u32 nextIndex, s16 **vertices) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(nextIndex, slot, shade,
                (s16)FLERP(LERP(vertices[0][0], vertices[1][0], weights[0]), vertices[2][0], weights[1]),
                FLERP(LERP(vertices[0][1], vertices[1][1], weights[0]), vertices[2][1], weights[1]),
                FLERP(LERP(vertices[0][2], vertices[1][2], weights[0]), vertices[2][2], weights[1]),
                0, variant, nextIndex);
            index++;
            weights += 2;
            nextIndex = result;
        } while (index != n);
    }
    gGroundSpriteAnimationLengths[slot] = 0x57;
}
void ground_sprites_place_held_frame(s16 count, u8 variant, s32 slot, s32 shade, u32 nextIndex, s16 **vertices) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(nextIndex, slot, shade,
                (s16)FLERP(LERP(vertices[0][0], vertices[1][0], weights[0]), vertices[2][0], weights[1]),
                FLERP(LERP(vertices[0][1], vertices[1][1], weights[0]), vertices[2][1], weights[1]),
                FLERP(LERP(vertices[0][2], vertices[1][2], weights[0]), vertices[2][2], weights[1]),
                0, variant, nextIndex);
            index++;
            weights += 2;
            nextIndex = result;
        } while (index != n);
    }
    gGroundSpriteAnimationLengths[slot] = 8;
}

void ground_sprites_place_arcing(s16 count, u8 variant, s32 slot, s32 shade, u32 nextIndex, s16 **vertices) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = count;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(nextIndex, slot, shade,
                (s16)FLERP(LERP(vertices[0][0], vertices[1][0], weights[0]), vertices[2][0], weights[1]),
                FLERP(LERP(vertices[0][1], vertices[1][1], weights[0]), vertices[2][1], weights[1]),
                FLERP(LERP(vertices[0][2], vertices[1][2], weights[0]), vertices[2][2], weights[1]),
                0, variant, nextIndex);
            index++;
            weights += 2;
            nextIndex = result;
        } while (index != n);
    }
    gGroundSpriteAnimationLengths[slot] = 0x21;
}

void ground_sprites_reset_vertex_buffers(s32 arg0) {
    gGroundSpriteVertexBuffers[0] = 0;
    gGroundSpriteVertexBuffers[1] = 0;
    gGroundSpriteDrawCapacity = 0x6E;
}
/* Call context: ground_sprites_reset_vertex_buffers: unique active project prototype */

void ground_sprites_reset(void) {
    gGroundSpriteBillboardPhase = 0;
    gGroundSpriteBillboardCount = 0;
    gGroundSpriteBounceMask = gGroundSpriteTwoPhaseMask = gGroundSpriteRandomDirectionMask = 0;
    gGroundSpriteCount = 0;
    ground_sprites_reset_vertex_buffers(0);
}
void ground_sprite_type_init(s32, s32, s32);
void collision_select_layer(s32);
void ground_sprites_sort_by_axis(s32, s32);

void ground_sprites_create(void) {
    s32 i;
    s32 resource;
    s32 variant;
    u32 packed;
    Game36680ResourceChoice *choice;
    s16 *phase;
    u8 *frames;

    ground_sprites_reset();
    if (gSceneHeader->maxGroundSprites != 0 && (gLevel != LEVEL_THE_WINDMILL || gMemoryExpanded != 0) && gLevel != LEVEL_FRONTEND) {
        i = 0;
        choice = (Game36680ResourceChoice *)gGroundSpriteChoices;
        for (; i < 15; i++) {
            ground_sprite_type_init(i, choice->id, choice->flags);
            choice++;
        }
        gGroundSprites = memory_alloc(gSceneHeader->maxGroundSprites * sizeof(GroundSprite), 1, 2, 0);
        collision_select_layer(0);
        if (gCollisionSurfaceFlags != 0) {
            for (i = 0; i < gCollisionTriangleCount; i++) {
                packed = gCollisionSurfaceFlags[i];
                if (packed & 0xF0000) {
                    resource = ((packed >> 16) & 15) - 1;
                    variant = (packed >> 20) & 7;
                    gGroundSpriteCount = gGroundSpriteMethods[
                        gGroundSpriteVariantChoices[gGroundSpriteChoiceRows[resource]][variant].creator].create(
                        gGroundSpriteVariantChoices[gGroundSpriteChoiceRows[resource]][variant].value, (u8)variant,
                        resource, ((packed >> 5) & 3) ^ 3,
                        gGroundSpriteCount, &gCollisionTriangles[i][0]);
                    gGroundSpriteTriangleCounts[resource]++;
                }
            }
        }
        for (i = 0; i < gGroundSpriteCount; i++) {
            gGroundSprites[i].touched = 0;
        }
        gGroundSpriteSortAxis = 0;
        ground_sprites_sort_by_axis(0, gGroundSpriteCount - 1);
        for (i = 0, phase = gGroundSpritePhases; i != 60; i++, phase++) {
            resource = i >> 2;
            frames = &gGroundSpriteAnimationLengths[resource];
            if (*frames != 0) {
                *phase = (guRandom() % *frames) << 8;
            } else {
                *phase = 0;
            }
            gGroundSpriteReverseBits[resource] = guRandom();
        }
    }
}

/*
 * This unit's complete .data section, 0x80082BE0-0x80082D8C plus end-of-object padding to 0x80082D90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
ZoneLightEventSets gZoneLightEventSets = { { 1, 2, 3, 4 } };
ZoneLightEventSets2 gZoneLightEventSets2 = { { 10, 9, 12, 11, 13 } };
PendulumObjectIds gLightPendulumObjectIds = { { 7, 8, 9, 8, 9, 10 } };
PendulumObjectIds gLongLightPendulumObjectIds = { { 2, 3, 4, 5, 6, 7 } };
void (*gZoneLightEffectCallbacks[])(PointLight *light, s32 slot) = {
    NULL, (ZoneLightEffectCallback)zone_light_start_swing_50,
    (ZoneLightEffectCallback)zone_light_start_flicker_20, zone_light_start_event_set,
    zone_light_start_event_set, zone_light_start_event_set,
    zone_light_start_event_set, (ZoneLightEffectCallback)zone_light_start_follow_object,
    zone_light_start_event_set_2, zone_light_start_event_set_2,
    zone_light_start_event_set_2, zone_light_start_event_set_2,
    zone_light_start_event_set_2, (ZoneLightEffectCallback)zone_light_start_swing_127,
    (ZoneLightEffectCallback)zone_light_start_sparks_row_0, (ZoneLightEffectCallback)zone_light_start_swing_28,
    zone_light_start_sparks_with_model, (ZoneLightEffectCallback)zone_light_start_swinging_beam_lamp_0,
    (ZoneLightEffectCallback)zone_light_start_swinging_beam_lamp_1, zone_light_start_swinging_lamp,
    (ZoneLightEffectCallback)zone_light_start_loud_sparks_row_0, (ZoneLightEffectCallback)zone_light_start_flicker_22,
    (ZoneLightEffectCallback)zone_light_start_color_pulse_row_1,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_1,
    zone_light_start_cycle, zone_light_start_cycle,
    zone_light_start_cycle, zone_light_start_cycle,
    (ZoneLightEffectCallback)zone_light_start_flashes_row_1, (ZoneLightEffectCallback)zone_light_start_flicker_row_2,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_3, zone_light_start_pulse_track_90,
    zone_light_start_pulse_track_50, (ZoneLightEffectCallback)zone_light_start_swing_row_1,
    (ZoneLightEffectCallback)zone_light_start_swing_row_2, (ZoneLightEffectCallback)zone_light_start_flicker_row_4,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_5,
    (ZoneLightEffectCallback)zone_light_start_loud_sparks_row_1,
    (ZoneLightEffectCallback)zone_light_start_swing_row_3, (ZoneLightEffectCallback)zone_light_start_without_update_32,
    (ZoneLightEffectCallback)zone_light_start_switched_sparks_row_3,
    (ZoneLightEffectCallback)zone_light_start_switched_swing_row_4,
    zone_light_start_pulse_track_60, (ZoneLightEffectCallback)zone_light_start_swing_row_5,
    (ZoneLightEffectCallback)zone_light_start_swing_row_6, (ZoneLightEffectCallback)zone_light_start_flicker_row_7,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_9, (ZoneLightEffectCallback)zone_light_start_flicker_row_10,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_11,
    (ZoneLightEffectCallback)zone_light_start_loud_sparks_row_4,
    (ZoneLightEffectCallback)zone_light_start_swing_row_7, zone_light_start_swinging_beam_lamp,
    zone_light_start_swinging_beam_lamp, zone_light_start_swinging_beam_lamp,
    zone_light_start_swinging_beam_lamp, (ZoneLightEffectCallback)zone_light_start_flashes_row_2,
    zone_light_start_fade, zone_light_start_fade,
    (ZoneLightEffectCallback)zone_light_start_swing_row_8, (ZoneLightEffectCallback)zone_light_start_swing_row_9,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_15, (ZoneLightEffectCallback)zone_light_start_swing_row_10,
    (ZoneLightEffectCallback)zone_light_start_sparks_row_5, (ZoneLightEffectCallback)zone_light_start_swing_row_11,
    (ZoneLightEffectCallback)zone_light_start_swing_row_12,
    (ZoneLightEffectCallback)zone_light_start_color_pulse_row_1_again,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_17, (ZoneLightEffectCallback)zone_light_start_flicker_row_18,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_19, zone_light_start_owned_without_update,
    zone_light_start_owned_without_update, zone_light_start_owned_without_update,
    zone_light_start_owned_without_update, zone_light_start_pendulum,
    zone_light_start_pendulum, zone_light_start_pendulum,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_20, (ZoneLightEffectCallback)zone_light_start_swing_row_13,
    (ZoneLightEffectCallback)zone_light_start_flicker_row_21, (ZoneLightEffectCallback)zone_light_start_flicker_row_22,
    zone_light_start_long_pendulum, zone_light_start_long_pendulum,
    zone_light_start_long_pendulum, zone_light_start_long_pendulum,
    zone_light_start_long_pendulum, zone_light_start_long_pendulum,
    (ZoneLightEffectCallback)zone_light_start_sparks_row_6, zone_light_start_loud_sparks,
    zone_light_start_loud_sparks,
};
void (*gZoneAmbientEffectCallbacks[])(s32 slot) = {
    NULL, ambient_light_create_pulse, zone_ambient_start_color_cycle, zone_ambient_start_bright_red_flicker,
    zone_ambient_start_switched_light, zone_ambient_start_dim_red_flicker, NULL, NULL,
};
const f32 *gGroundSpritePatterns[] = { gGroundSpritePattern3, gGroundSpritePattern5, gGroundSpritePattern7 };

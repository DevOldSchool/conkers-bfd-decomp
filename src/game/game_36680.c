#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_36680.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

typedef struct Game36680FourBytes {
    u32 word;
} Game36680FourBytes;

typedef struct Game36680TwoBytes {
    u16 half;
} Game36680TwoBytes;

/* Byte tables of the point-light handlers in gZoneLightEffectCallbacks. A handler gets its slot number as arg1 and subtracts the first slot of its group: 0x18 for the first three tables (zone_light_start_cycle), 0x45 for the fourth (func_15009A38), 0x33 for the fifth (zone_light_start_swinging_beam_lamp) and 0x38 for the last (zone_light_start_fade).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_80095B60[4] = { 1, 2, 3, 4 };
const u8 D_80095B64[4] = { 23, 24, 25, 26 };
const u8 D_80095B68[4] = { 246, 243, 237, 240 };
const u8 D_80095B6C[4] = { 27, 28, 29, 30 };
const Game36680FourBytes D_80095B70 = { 0x02030405 }; // the bytes 2, 3, 4, 5
const Game36680TwoBytes D_80095B74 = { 0x0001 }; // the bytes 0, 1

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
            light = func_1515D5AC(x, y, z, settings, bgr[2], bgr[1], bgr[0], strength, enabled, duration);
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

void zone_light_start_swing_50(PointLight *light, u8 arg1) {
    light_effect_create_swing_50(light, 0xFF, 1);
}

void zone_light_start_flicker_20(PointLight *light, u8 arg1) {
    light_effect_create_flicker_20(light, 0xFF, 1);
}
typedef struct {
    u8 bytes[4];
} Game36680PackedLightIndices;

extern Game36680PackedLightIndices D_80082BE0;

void zone_light_start_event_set(PointLight *light, s32 arg1) {
    LightSettings descriptor;
    Game36680PackedLightIndices packed = D_80082BE0;

    descriptor.flags = 0;
    descriptor.updateCallback = -1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = packed.bytes[arg1 - 3];
    light_effect_create_with_light(&descriptor, light, 0, 0xFF, 1);
}

void zone_light_start_follow_object(PointLight *light, u8 arg1) {
    light_effect_create_on_placed_object(light, 0xFF, 1);
}
typedef struct {
    u8 bytes[5];
} Game36680PackedLightIndices5;

extern Game36680PackedLightIndices5 D_80082BE4;

void zone_light_start_event_set_2(PointLight *light, s32 arg1) {
    LightSettings descriptor;
    Game36680PackedLightIndices5 packed = D_80082BE4;

    descriptor.flags = 0;
    descriptor.updateCallback = -1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = packed.bytes[arg1 - 8];
    light_effect_create_with_light(&descriptor, light, 0, 0xFF, 1);
}


void zone_light_start_swing_127(PointLight *light, u8 arg1) {
    light_effect_create_swing_127(light, 0xFF, 1);
}
LightEffect *light_effect_create_sparks();

void zone_light_start_sparks_row_0(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 0, 0, 0xE, 0xFF, 1);
}

void zone_light_start_swing_28(PointLight *light, u8 arg1) {
    light_effect_create_swing_28(light, 0xFF, 1);
}
void func_150121C0(LightEffect *arg0);

void zone_light_start_sparks_with_model(PointLight *light, s32 arg1) {
    LightEffect *temp_v0;

    temp_v0 = light_effect_create_sparks(light, 0, 2, 0xE, 0xFF, 1);
    if (temp_v0 != 0) {
        func_150121C0(temp_v0);
    }
}
void swinging_beam_lamp_create(PointLight *arg0, u8 arg1, u8 arg2, s32 arg3);

void zone_light_start_swinging_beam_lamp_0(PointLight *light, u8 arg1) {
    swinging_beam_lamp_create(light, 0, 0xFF, 1);
}
void zone_light_start_swinging_beam_lamp_1(PointLight *light, u8 arg1) {
    swinging_beam_lamp_create(light, 1, 0xFF, 1);
}
void swinging_lamp_create(PointLight *arg0);

void zone_light_start_swinging_lamp(PointLight *light, s32 arg1) {
    swinging_lamp_create(light);
}
void zone_light_start_loud_sparks_row_0(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 1, 0, 0xE, 0xFF, 1);
}
LightEffect *light_effect_create_flicker_22(PointLight *arg0, u8 arg1, s32 arg2);

void zone_light_start_flicker_22(PointLight *light, u8 arg1) {
    light_effect_create_flicker_22(light, 0xFF, 1);
}
LightEffect *light_effect_create_color_pulse(PointLight *arg0, u8 arg1, u8 arg2, u8 arg3, s8 arg4, s16 arg5, u8 arg6, s32 arg7);

void zone_light_start_color_pulse_row_1(PointLight *light, u8 arg1) {
    light_effect_create_color_pulse(light, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
LightEffect *light_effect_create_flicker(PointLight *arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void zone_light_start_flicker_row_1(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 1, 6, 0, 0x12C, 2, 0xFF, 1);
}
void *memcpy(void *, const void *, u32);
LightEffect *light_effect_create_cycle(PointLight *, u8, u8, u8, s16, s8, s8, s8, s8, s8, s32, u8, s32);

/* What light_effect_create_cycle makes: a light with 0x30 bytes of its own before the payload of the caller. */
typedef struct Game36680FlickerLight {
    LightEffect light;
    u8 unk_18[0x30];
} Game36680FlickerLight;

void zone_light_start_cycle(PointLight *light, s32 arg1) {
    LightEffect *temp_v0;
    u8 sp40[1];

    sp40[0] = D_80095B68[arg1 - 0x18];
    temp_v0 = light_effect_create_cycle(light, D_80095B60[arg1 - 0x18], D_80095B64[arg1 - 0x18], 2, 0x12C, 0xC, -1, 0, -1, 1, 1, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy((Game36680FlickerLight *)temp_v0 + 1, sp40, 1);
    }
}

void func_15009A38(PointLight *light, s32 arg1) {
    LightSettings sp20;

    sp20.flags = 2;
    sp20.updateCallback = -1;
    sp20.timer = 0x12C;
    sp20.callbackSet = D_80095B6C[arg1 - 0x45];
    light_effect_create_with_light(&sp20, light, 0, 0xFF, 1);
}
LightEffect *light_effect_create_flashes(PointLight *arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void zone_light_start_flashes_row_1(PointLight *light, u8 arg1) {
    light_effect_create_flashes(light, 1, 0, 2, 0x12C, 0xD, 0xFF, 1);
}
void zone_light_start_flicker_row_2(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 2, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_20(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0x14, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_3(PointLight *light, u8 arg1) {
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

void zone_light_start_pulse_track_90(PointLight *light, s32 arg1) {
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
void zone_light_start_pulse_track_50(PointLight *light, s32 arg1) {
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

void zone_light_start_swing_row_1(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 1, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_2(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 2, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flicker_row_4(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 4, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_5(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 5, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_loud_sparks_row_1(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 1, 1, 0xE, 0xFF, 1);
}
void zone_light_start_swing_row_3(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 3, 5, 0x12C, 0, 0, 0xFF, 1);
}
void light_effect_create_without_update(PointLight *, u8, u8, s32);

void func_15009EC8(PointLight *light, u8 arg1) {
    light_effect_create_without_update(light, 0x20, 0xFF, 1);
}
void zone_light_start_switched_sparks_row_3(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 1, 3, 0x23, 0xFF, 1);
}
void zone_light_start_switched_swing_row_4(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 4, 0x24, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_pulse_track_60(PointLight *light, s32 arg1) {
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
void zone_light_start_swing_row_5(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 5, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_6(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 6, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flicker_row_7(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 7, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_9(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 9, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_10(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0xA, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_11(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0xB, 0x26, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_loud_sparks_row_4(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 1, 4, 0xE, 0xFF, 1);
}
void zone_light_start_swing_row_7(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 7, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flashes_row_2(PointLight *light, u8 arg1) {
    light_effect_create_flashes(light, 2, 0, 2, 0x12C, 0xD, 0xFF, 1);
}

void zone_light_start_swinging_beam_lamp(PointLight *light, s32 arg1) {
    Game36680FourBytes sp1C;

    sp1C = D_80095B70;
    swinging_beam_lamp_create(light, *((u8 *)&sp1C + arg1 - 0x33), 0xFF, 1);
}
LightEffect *light_effect_create_fade(PointLight *, u8, u8, s32);

void zone_light_start_fade(PointLight *light, s32 arg1) {
    Game36680TwoBytes sp1C;

    sp1C = D_80095B74;
    light_effect_create_fade(light, *((u8 *)&sp1C + arg1 - 0x38), 0xFF, 1);
}
void zone_light_start_swing_row_8(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 8, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_9(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 9, 0x28, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_flicker_row_15(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0xF, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_swing_row_10(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 0xA, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_sparks_row_5(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 0, 5, 0xE, 0xFF, 1);
}
void zone_light_start_swing_row_11(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 0xB, 5, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_12(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 0xC, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_swing_row_13(PointLight *light, u8 arg1) {
    light_effect_create_swing(light, 0xD, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void zone_light_start_color_pulse_row_1_again(PointLight *light, u8 arg1) {
    light_effect_create_color_pulse(light, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
void zone_light_start_flicker_row_17(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0x11, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_18(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0x12, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_19(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0x13, 6, 0, 0x12C, 2, 0xFF, 1);
}
void zone_light_start_flicker_row_21(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0x15, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680SixIndices {
    u8 bytes[6];
} Game36680SixIndices;

typedef struct Game36680LightAttachment {
    f32 offset;
    f32 scale;
    s32 object;
    f32 x;
    f32 y;
    f32 z;
} Game36680LightAttachment;

s32 func_150B060C(u8, void *);
extern Game36680SixIndices D_80082BEC;

void zone_light_start_pendulum(PointLight *light, s32 arg1) {
    LightSettings descriptor;
    Game36680LightAttachment attachment;
    s32 row;
    Game36680SixIndices indices = D_80082BEC;
    LightEffect *result;

    row = (gLevel == LEVEL_THE_WINDMILL) ? 1 : 0;
    if (func_150B060C(indices.bytes[row * 3 + arg1 - 0x49], &attachment) != 0) {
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
void zone_light_start_flicker_row_22(PointLight *light, u8 arg1) {
    light_effect_create_flicker(light, 0x16, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680AttachmentObject {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
} Game36680AttachmentObject;

extern Game36680SixIndices D_80082BF4;

void zone_light_start_long_pendulum(PointLight *light, s32 arg1) {
    LightSettings descriptor;
    Game36680LightAttachment attachment;
    s32 unused;
    Game36680SixIndices indices = D_80082BF4;
    LightEffect *result;

    attachment.object = (s32)placed_object_find_by_id(indices.bytes[arg1 - 0x50]);
    if (attachment.object != 0) {
        attachment.offset = -400.0f;
        attachment.scale = 4.0f;
        attachment.x = ((Game36680AttachmentObject *)attachment.object)->x;
        attachment.y = ((Game36680AttachmentObject *)attachment.object)->y;
        attachment.z = ((Game36680AttachmentObject *)attachment.object)->z;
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
void zone_light_start_sparks_row_6(PointLight *light, u8 arg1) {
    light_effect_create_sparks(light, 0, 6, 0xE, 0xFF, 1);
}
void zone_light_start_loud_sparks(PointLight *light, s32 arg1) {
    light_effect_create_sparks(light, 1, (arg1 - 0x50) & 0xFF, 0xE, 0xFF, 1);
}
typedef void (*Func1500A94CCallback)(PointLight *arg0, s32 arg1);

void zone_light_start_effect(PointLight *arg0, s32 arg1) {
    Func1500A94CCallback temp_v0;

    if ((arg1 > 0) && (arg1 < 0x59)) {
        temp_v0 = gZoneLightEffectCallbacks[arg1];
        if (temp_v0 != 0) {
            temp_v0(arg0, arg1);
        }
    }
}
s32 osGetCount(void);

void zone_ambient_start_color_cycle(s32 arg0) {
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
typedef void (*Func1500AB5CCallback)(s32 arg0);

void zone_ambient_start_effect(s32 arg0) {
    Func1500AB5CCallback temp_v0;

    if ((arg0 > 0) && (arg0 < 6)) {
        temp_v0 = gZoneAmbientEffectCallbacks[arg0];
        if (temp_v0 != 0) {
            temp_v0(arg0);
        }
    }
}

void bzero(void *, s32);
s32 func_1502B8E0(void *, s32, s32, ...);

void ground_sprites_load_choices(s32 arg0) {
    bzero(gGroundSpriteChoices, sizeof(gGroundSpriteChoices));
    func_1502B8E0(gGroundSpriteChoices, sizeof(gGroundSpriteChoices), 3, 0xC, arg0, 0xA);
    bzero(gGroundSpriteTextures, sizeof(gGroundSpriteTextures));
    bzero(D_800DD478, sizeof(D_800DD478));
}
typedef struct Game36680ResourceChoice {
    u16 id;
    u16 flags;
} Game36680ResourceChoice;

/* The second argument counts variadic resource-path components. */
void *func_1502B020(s32 *, s32, ...);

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
        if (id != 0xFF && (D_800BE478[i] != 0 || ((Game36680ResourceChoice *)gGroundSpriteChoices)[i].id == 0x3B)) {
            gGroundSpriteTextures[i].source = func_1502B020(&size, 2, 0, id);
            gGroundSpriteTextures[i].size = (size + 15) & ~15;
            length = D_80095CE0[id].frameSize;
            if (size == 0 || length == 0) {
                length = 0;
                gGroundSpriteTextures[i].source = NULL;
            }
            D_800DDB80[i][0] = (D_80095CE0[id].textureWidth << 5) - 1;
            D_800DDB80[i][1] = ((length / D_80095CE0[id].textureWidth) << 6) / 5 - 1;
        }
    }
}

void ground_sprite_type_init(s32 arg0, s32 arg1, s32 arg2) {
    const GroundSpriteTexture *info;
    u8 *cursor;
    s32 flags;

    if (arg1 != 255) {
        cursor = &D_800DDBD0[arg0];
        info = &D_80095CE0[arg1];
        *cursor = info->frames;
        flags = info->flags;
        if (flags & 0x10) {
            *cursor -= 1;
            D_800DDBE0[arg0] = *cursor;
        } else {
            D_800DDBE0[arg0] = 0;
        }
        if (flags & 0x80) {
            D_800DDBF0[arg0] = 2;
        } else {
            D_800DDBF0[arg0] = 1;
        }
        cursor = (u8 *)D_800BE438[arg0];
        ((s16 *)cursor)[0] = info->width;
        ((s16 *)cursor)[1] = info->height;
        D_800DDBC0[arg0] = arg1;
        D_800DDC80[arg0] = arg2 & 0xFF7F;
        if (arg2 & 0x80) {
            D_800DDC00 |= 1 << arg0;
        }
        if (flags & 1) {
            D_800DDC04 |= 1 << arg0;
        }
        if (flags & 8) {
            D_800DDC08 |= 1 << arg0;
        }
    } else {
        D_800DDBD0[arg0] = 0;
    }
    arg1 = D_80095CC4[arg0];
    D_800BE478[arg0] = 0;
    cursor = D_800DDC20[arg0];
    cursor[0] = arg1;
    cursor[1] = arg1;
}
s32 guRandom(void);

u32 ground_sprite_add(u32 arg0, s32 arg1, s32 arg2, s16 arg3, s16 arg4,
                  s16 arg5, s32 arg6, u8 arg7, s32 arg8) {
    s16 scale;

    if (arg0 >= gSceneHeader->maxGroundSprites - 1) {
        return gSceneHeader->maxGroundSprites - 1;
    }
    gGroundSprites[arg0].x = arg3;
    gGroundSprites[arg0].y = arg4;
    gGroundSprites[arg0].z = arg5;
    if (D_800DDBD0[arg1] >= 2) {
        if ((1 << arg1) & D_800DDC00) {
            gGroundSprites[arg0].phase = (arg1 << 2) + (arg8 & 1);
        } else {
            // RULE-EXCEPTION: operand order, 0x1500AFE8 addu $t6,$t3,$t5 adds arg0 & 3 first; (arg1 << 2) + (arg0 & 3) scores 400
            gGroundSprites[arg0].phase = (arg0 & 3) + (arg1 << 2);
        }
    } else {
        gGroundSprites[arg0].phase = 0x3C;
    }
    gGroundSprites[arg0].type = (arg2 << 5) | arg1;
    gGroundSprites[arg0].variant = arg7;
    gGroundSprites[arg0].texture = D_800DDBC0[arg1];
    if (arg6 != 0) {
        // RULE-EXCEPTION: redundant + arg6 - arg6, reference performs it (0x1500B07C addu $t2,$t8,$a3; 0x1500B084 subu $a0,$t2,$a3); without it scores 4635
        scale = guRandom() % arg6 + arg6 - arg6 + 0x100;
        gGroundSprites[arg0].width = (D_800BE438[arg1][0] * scale) >> 10;
        if (D_80095CE0[D_800DDBC0[arg1]].flags & 4) {
            scale = scale + (guRandom() % arg6) * 4;
        }
        gGroundSprites[arg0].height = (D_800BE438[arg1][1] * scale) >> 10;
    } else {
        gGroundSprites[arg0].width = D_800BE438[arg1][0] >> 2;
        gGroundSprites[arg0].height = D_800BE438[arg1][1] >> 2;
    }
    return arg0 + 1;
}
u32 ground_sprite_add(u32, s32, s32, s16, s16, s16, s32, u8, s32);

#define LERP(a, b, t) ((a) + (t) * (f32)((b) - (a)))
#define FLERP(a, b, t) ((a) + (t) * ((b) - (a)))
u32 ground_sprites_scatter_on_triangle(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                128, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    return arg4;
}

typedef struct {
    Vec3f points[3];
} Game36680Triangle;

void func_15049350(Game36680Triangle);

u32 ground_sprites_place_pattern(s16 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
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
        triangle.points[index].x = arg5[index][0];
        triangle.points[index].y = arg5[index][1];
        triangle.points[index].z = arg5[index][2];
        centerX += triangle.points[index].x / 3.0f;
        centerY += triangle.points[index].y / 3.0f;
        centerZ += triangle.points[index].z / 3.0f;
    }
    func_15049350(triangle);
    for (index = 1; index <= gGroundSpritePatterns[arg0][0] * 2;) {
        x = gGroundSpritePatterns[arg0][index++] + centerX;
        z = gGroundSpritePatterns[arg0][index++] + centerZ;
        if (D_800CC214 != 0.0f) {
            y = (D_800CC21C - D_800CC210 * x - D_800CC218 * z) / D_800CC214;
        } else {
            y = centerY;
        }
        arg4 = ground_sprite_add(arg4, arg2, arg3, (s16)(s32)x, (s32)y, (s32)z,
                            0x80, ((u8 *)&arg1)[3], (s32)D_800BE430 >> arg2);
    }
    D_800BE430 ^= 1 << arg2;
    return arg4;
}

u32 ground_sprite_place_with_sound(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    u16 distance;
    s32 x;
    s32 y;
    s32 z;

    distance = arg0;
    x = (arg5[0][0] + arg5[1][0] + arg5[2][0]) / 3;
    y = (arg5[0][1] + arg5[1][1] + arg5[2][1]) / 3;
    z = (arg5[0][2] + arg5[1][2] + arg5[2][2]) / 3;
    arg4 = ground_sprite_add(arg4, arg2, arg3, (s16)x, (s16)y, (s16)z, 0x80, arg1, arg4);
    if ((f32)(u16)arg0 > 62.5f) {
        distance = 62;
    }
    sound_start_dynamic(0x4D, (s16)x, (s16)y, (s16)z, 0x8000, distance, distance >> 3, 0, 0, 0, 0, 0);
    return arg4;
}
void func_1500B8F4(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                0, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    D_800DDBD0[arg2] = 0x57;
}
void func_1500BAB8(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                0, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    D_800DDBD0[arg2] = 8;
}

void func_1500BC7C(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    const f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = gGroundSpriteScatterWeights[0];
        do {
            result = ground_sprite_add(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                0, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    D_800DDBD0[arg2] = 0x21;
}

void func_1500BE40(s32 arg0) {
    D_800DDD10[0] = 0;
    D_800DDD10[1] = 0;
    D_800DDD0C = 0x6E;
}
/* Call context: func_1500BE40: unique active project prototype */

void ground_sprites_reset(void) {
    D_800DDD1C = 0;
    D_8008CEB0 = 0;
    D_800DDC04 = D_800DDC00 = D_800DDC08 = 0;
    gGroundSpriteCount = 0;
    func_1500BE40(0);
}
void ground_sprite_type_init(s32, s32, s32);
void collision_select_layer(s32);
void func_1517B89C(s32, s32);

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
                    gGroundSpriteCount = gGroundSpriteMethods[D_8008CF00[D_800DDC80[resource]][variant].creator].create(
                        D_8008CF00[D_800DDC80[resource]][variant].value, (u8)variant, resource, ((packed >> 5) & 3) ^ 3,
                        gGroundSpriteCount, &gCollisionTriangles[i][0]);
                    D_800BE478[resource]++;
                }
            }
        }
        for (i = 0; i < gGroundSpriteCount; i++) {
            gGroundSprites[i].touched = 0;
        }
        D_8008CEB4 = 0;
        func_1517B89C(0, gGroundSpriteCount - 1);
        for (i = 0, phase = D_800DDC90; i != 60; i++, phase++) {
            resource = i >> 2;
            frames = &D_800DDBD0[resource];
            if (*frames != 0) {
                *phase = (guRandom() % *frames) << 8;
            } else {
                *phase = 0;
            }
            D_800DDC10[resource] = guRandom();
        }
    }
}

/*
 * This unit's complete .data section, 0x80082BE0-0x80082D8C plus end-of-object padding to 0x80082D90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game36680PackedLightIndices D_80082BE0 = { { 1, 2, 3, 4 } };
Game36680PackedLightIndices5 D_80082BE4 = { { 10, 9, 12, 11, 13 } };
Game36680SixIndices D_80082BEC = { { 7, 8, 9, 8, 9, 10 } };
Game36680SixIndices D_80082BF4 = { { 2, 3, 4, 5, 6, 7 } };
void (*gZoneLightEffectCallbacks[])(PointLight *arg0, s32 arg1) = {
    NULL, (Func1500A94CCallback)zone_light_start_swing_50,
    (Func1500A94CCallback)zone_light_start_flicker_20, zone_light_start_event_set,
    zone_light_start_event_set, zone_light_start_event_set,
    zone_light_start_event_set, (Func1500A94CCallback)zone_light_start_follow_object,
    zone_light_start_event_set_2, zone_light_start_event_set_2,
    zone_light_start_event_set_2, zone_light_start_event_set_2,
    zone_light_start_event_set_2, (Func1500A94CCallback)zone_light_start_swing_127,
    (Func1500A94CCallback)zone_light_start_sparks_row_0, (Func1500A94CCallback)zone_light_start_swing_28,
    zone_light_start_sparks_with_model, (Func1500A94CCallback)zone_light_start_swinging_beam_lamp_0,
    (Func1500A94CCallback)zone_light_start_swinging_beam_lamp_1, zone_light_start_swinging_lamp,
    (Func1500A94CCallback)zone_light_start_loud_sparks_row_0, (Func1500A94CCallback)zone_light_start_flicker_22,
    (Func1500A94CCallback)zone_light_start_color_pulse_row_1, (Func1500A94CCallback)zone_light_start_flicker_row_1,
    zone_light_start_cycle, zone_light_start_cycle,
    zone_light_start_cycle, zone_light_start_cycle,
    (Func1500A94CCallback)zone_light_start_flashes_row_1, (Func1500A94CCallback)zone_light_start_flicker_row_2,
    (Func1500A94CCallback)zone_light_start_flicker_row_3, zone_light_start_pulse_track_90,
    zone_light_start_pulse_track_50, (Func1500A94CCallback)zone_light_start_swing_row_1,
    (Func1500A94CCallback)zone_light_start_swing_row_2, (Func1500A94CCallback)zone_light_start_flicker_row_4,
    (Func1500A94CCallback)zone_light_start_flicker_row_5, (Func1500A94CCallback)zone_light_start_loud_sparks_row_1,
    (Func1500A94CCallback)zone_light_start_swing_row_3, (Func1500A94CCallback)func_15009EC8,
    (Func1500A94CCallback)zone_light_start_switched_sparks_row_3, (Func1500A94CCallback)zone_light_start_switched_swing_row_4,
    zone_light_start_pulse_track_60, (Func1500A94CCallback)zone_light_start_swing_row_5,
    (Func1500A94CCallback)zone_light_start_swing_row_6, (Func1500A94CCallback)zone_light_start_flicker_row_7,
    (Func1500A94CCallback)zone_light_start_flicker_row_9, (Func1500A94CCallback)zone_light_start_flicker_row_10,
    (Func1500A94CCallback)zone_light_start_flicker_row_11, (Func1500A94CCallback)zone_light_start_loud_sparks_row_4,
    (Func1500A94CCallback)zone_light_start_swing_row_7, zone_light_start_swinging_beam_lamp,
    zone_light_start_swinging_beam_lamp, zone_light_start_swinging_beam_lamp,
    zone_light_start_swinging_beam_lamp, (Func1500A94CCallback)zone_light_start_flashes_row_2,
    zone_light_start_fade, zone_light_start_fade,
    (Func1500A94CCallback)zone_light_start_swing_row_8, (Func1500A94CCallback)zone_light_start_swing_row_9,
    (Func1500A94CCallback)zone_light_start_flicker_row_15, (Func1500A94CCallback)zone_light_start_swing_row_10,
    (Func1500A94CCallback)zone_light_start_sparks_row_5, (Func1500A94CCallback)zone_light_start_swing_row_11,
    (Func1500A94CCallback)zone_light_start_swing_row_12, (Func1500A94CCallback)zone_light_start_color_pulse_row_1_again,
    (Func1500A94CCallback)zone_light_start_flicker_row_17, (Func1500A94CCallback)zone_light_start_flicker_row_18,
    (Func1500A94CCallback)zone_light_start_flicker_row_19, func_15009A38,
    func_15009A38, func_15009A38,
    func_15009A38, zone_light_start_pendulum,
    zone_light_start_pendulum, zone_light_start_pendulum,
    (Func1500A94CCallback)zone_light_start_flicker_row_20, (Func1500A94CCallback)zone_light_start_swing_row_13,
    (Func1500A94CCallback)zone_light_start_flicker_row_21, (Func1500A94CCallback)zone_light_start_flicker_row_22,
    zone_light_start_long_pendulum, zone_light_start_long_pendulum,
    zone_light_start_long_pendulum, zone_light_start_long_pendulum,
    zone_light_start_long_pendulum, zone_light_start_long_pendulum,
    (Func1500A94CCallback)zone_light_start_sparks_row_6, zone_light_start_loud_sparks,
    zone_light_start_loud_sparks,
};
void (*gZoneAmbientEffectCallbacks[])(s32 arg0) = {
    NULL, ambient_light_create_pulse, zone_ambient_start_color_cycle, zone_ambient_start_bright_red_flicker,
    zone_ambient_start_switched_light, zone_ambient_start_dim_red_flicker, NULL, NULL,
};
const f32 *gGroundSpritePatterns[] = { D_80095BE0, D_80095BFC, D_80095C28 };

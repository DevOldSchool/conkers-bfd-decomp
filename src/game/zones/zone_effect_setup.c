#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/zones/zone_effect_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

typedef s32 (*ZoneSubtypeCallback)(Zone *);

void motion_trail_reset(void) {
    gMotionTrailBuffer = 0;
    gMotionTrailAlpha = 0;
    gMotionTrailMode = 0;
}
typedef void (*ZoneInitCallback)(Zone *, void *);

void zones_run_init(void) {
    gWeightedZones = NULL;
    gWeightedZoneArea = 0.0f;
    {
        u32 i;

        for (i = 0; i < gZoneCount; i++) {
            Zone *base = gZones;
            s32 index = base[i].kindAndShape;
            ZoneInitCallback callback = gZoneInitCallbacks[(index >> 2) & 0xFF];

            if (callback != 0) {
                callback(&base[i], callback);
            }
        }
    }
}
typedef struct ZoneFlareShape {
    f32 profile[9];
    s32 sampleCoordinates[8];
    s32 flareNode;
    f32 size;
    s16 packedDepth[4];
    u8 alpha[4];
    u8 callbackSet;
} ZoneFlareShape;

typedef struct ZoneFlarePulse {
    f32 pulse[4];
} ZoneFlarePulse;

typedef struct ZoneFlareObject {
    u8 unk_00[0x10];
    s16 position[3];
} ZoneFlareObject;

typedef struct ZoneFlareAttachment {
    f32 offset;
    f32 directionScale;
    ZoneFlareObject *object;
    f32 position[3];
} ZoneFlareAttachment;

void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(f32 *, f32, f32, f32);
void collision_select_layer(s32);
s32 spatial_tree_find_leaf();
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
/*
 * This unit's .data section, 0x80082E30-0x80082F78 plus end-of-object padding to 0x80082F80:
 * the object-type dispatch table zones_run_init indexes by the type byte, the six-byte
 * initializer IDO emits for zone_create_flare_beam's local objectIds array (0x80082E98, so the table
 * is defined ahead of that function), and the sub-type callback tables of
 * zone_run_type_12_callback, zone_run_type_3_callback, zone_spawn_bobbing_effects (six entries, bounds-checked),
 * zone_run_type_12_effect and zone_create_electric_effect (two entries, bounds-checked).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 zone_run_type_12_callback(Zone *);
s32 zone_run_type_3_callback(Zone *);
s32 zone_create_rising_beam_scatter(Zone *);
s32 zone_create_explosion_emitter(Zone *);
s32 zone_create_bullet_sweep_emitter(Zone *);
s32 zone_create_moving_light_emitter(Zone *);
s32 zone_create_rotating_lights(Zone *);
s32 zone_create_beam_fan_emitter(Zone *);
s32 zone_create_flare_beam(Zone *arg0);
void (*gZoneInitCallbacks[])(Zone *, void *) = {
    NULL, NULL, NULL, (ZoneInitCallback)zone_run_type_3_callback, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, (ZoneInitCallback)zone_run_type_12_callback, NULL, NULL, NULL, NULL,
    (ZoneInitCallback)zone_create_flare_beam, (ZoneInitCallback)zone_create_rising_beam_scatter,
    (ZoneInitCallback)zone_create_explosion_emitter, (ZoneInitCallback)zone_create_bullet_sweep_emitter,
    (ZoneInitCallback)zone_create_moving_light_emitter, (ZoneInitCallback)zone_create_rotating_lights,
    (ZoneInitCallback)zone_create_beam_fan_emitter, NULL, NULL,
};
s32 zone_create_flare_beam(Zone *zone) {
    ZoneFlareShape shape;
    BeamEffectParams descriptor;
    s32 mode;
    s32 textureChoice;
    u8 testVisibility;
    static const s32 sZoneFlareTextures[5] = { 3, 0x15, 0x68, 0x69, 0x7E };
    static const s32 sZoneFlareModes[5] = { 0x3400, 0x3400, 0x2200, 0x3400, 0x3400 };
    static const s32 sZoneFlareCallbackSets[8] = { 2, 3, 4, 5, 6, 7, 8, 9 };

    zone->flags |= 4;
    testVisibility = (zone->unk_20 >> 24) & 0xFF;
    mode = zone->unk_1C.w;
    {
        f32 matrix[4][4];

        descriptor.position.x = zone->x;
        descriptor.position.y = zone->y;
        descriptor.position.z = zone->z;
        matrix_rotate((f32 *)matrix, zone->pitch, zone->yaw, 0.0f);
        matrix_transform_point(matrix, 0.0f, 0.0f, -500.0f,
                      &descriptor.unk_28.x, &descriptor.unk_28.y, &descriptor.unk_28.z);
        descriptor.unk_28.x += descriptor.position.x;
        descriptor.unk_28.y += descriptor.position.y;
        descriptor.unk_28.z += descriptor.position.z;
    }
    shape.profile[1] = zone->halfWidth;
    shape.profile[0] = shape.profile[1];
    shape.profile[3] = zone->height;
    shape.profile[2] = shape.profile[3];
    shape.profile[6] = ((zone->unk_20 >> 8) & 0xFF) * 0.003921569f;
    shape.profile[7] = (zone->unk_20 & 0xFF) * 0.003921569f;
    textureChoice = (zone->unk_18.w >> 24) & 0xFF;
    descriptor.texture = sZoneFlareTextures[textureChoice];
    descriptor.modes = sZoneFlareModes[textureChoice] + 3;
    descriptor.timer = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = zone->unk_18.w & 0xFF;
    descriptor.green = (zone->unk_18.w >> 8) & 0xFF;
    descriptor.blue = (zone->unk_18.w >> 16) & 0xFF;
    descriptor.colorAlpha = 0xFF;
    descriptor.width = 0.0f;
    descriptor.height = 0.0f;
    descriptor.unk_34.x = 1.0f;
    descriptor.unk_34.y = 1.0f;
    descriptor.unk_34.z = 1.0f;
    descriptor.intensity = 0xFF;
    descriptor.alpha = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    descriptor.callbackSet = 3;
    shape.alpha[0] = 0;
    shape.alpha[1] = 0;
    shape.alpha[2] = 0;
    shape.alpha[3] = 0;
    shape.size = 1.0f;
    shape.profile[4] = 0.41f;
    shape.profile[5] = 0.2f;
    shape.profile[8] = 0.000001f;
    if (testVisibility != 0) {
        collision_select_layer(0);
        descriptor.visibility = (s16 *)spatial_tree_find_leaf((s32)descriptor.position.x, (s32)descriptor.position.z);
    } else {
        descriptor.visibility = 0;
        // RULE-EXCEPTION: dead store, the reference performs it (sb zero,211(sp) at +0x2AC); without it the score is 390
        testVisibility = 0;
    }
    shape.callbackSet = 0;
    descriptor.flags = (((zone->unk_20 >> 16) & 0xFF) ? 0x10 : 0) |
                       ((testVisibility ? 0x1000000 : 0) | 0x2006) |
                       0x40000 | 0x80000 | 0x10000 | 0x400000;
    switch (mode) {
    case 8: {
        ZoneFlarePulse extra;
        s32 result;

        extra.pulse[0] = 0.975f;
        extra.pulse[1] = 0.325f;
        extra.pulse[2] = 0.0f;
        extra.pulse[3] = 0.0596f;
        result = flare_beam_effect_create(&shape, 0x70, &descriptor, 0, 0x29, 0, 0, -1, 0xFF, 1);
        if (result != 0) {
            memcpy((void *)(result + 0x170), &extra, 0x10);
        }
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4: {
        // RULE-EXCEPTION: frame, the reference reserves a home that no instruction touches for this call result and the
        // one in cases 9-12; without both locals the frame is 0x188 not 0x190 (score 678), with one of them 43
        s32 result;

        shape.callbackSet = sZoneFlareCallbackSets[mode - 1];
        result = flare_beam_effect_create(&shape, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 9:
    case 10:
    case 11:
    case 12: {
        // RULE-EXCEPTION: frame, see the call result in cases 1-4
        s32 result;

        shape.callbackSet = sZoneFlareCallbackSets[mode - 5];
        result = flare_beam_effect_create(&shape, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 5:
    case 6:
    case 7: {
        const s32 stageSets[3] = { 0xC, 0xD, 0xE };

        shape.callbackSet = stageSets[mode - 5];
        flare_beam_effect_create(&shape, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18: {
        s32 result;
        ZoneFlareAttachment extra;
        u8 objectIds[6] = { 2, 3, 4, 5, 6, 7 };

        extra.object = placed_object_find_by_id(objectIds[mode - 13]);
        if (extra.object == NULL) {
            return 1;
        }
        extra.offset = -80.0f;
        extra.directionScale = fabsf(-0.0125f);
        extra.position[0] = extra.object->position[0];
        extra.position[1] = extra.object->position[1];
        extra.position[2] = extra.object->position[2];
        shape.callbackSet = 0;
        result = flare_beam_effect_create(&shape, 0x78, &descriptor, 0x25, 0, 0, 0, -1, 0xFF, 1);
        if (result != 0) {
            memcpy((void *)(result + 0x170), &extra, 0x18);
        }
        break;
    }
    case 19:
        shape.callbackSet = 0x11;
        descriptor.flags &= ~2;
        flare_beam_effect_create(&shape, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    default:
        flare_beam_effect_create(&shape, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    return 1;
}
s32 zone_run_type_12_callback(Zone *zone) {
    ZoneSubtypeCallback callback;
    s32 index;

    index = zone->subType;
    callback = gZoneType12Callbacks[index];
    if (callback != 0) {
        callback(zone);
    }
    return 1;
}
s32 zone_init_colored_trail(Zone *zone) {
    zone->flags |= 4;
    zone_create_colored_trail_emitter(zone);
    return 1;
}
void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(f32 *, f32, f32, f32);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

typedef struct Game40490BeamPacket {
    f32 position[3];
    f32 direction[3];
    f32 height;
    f32 width;
    f32 rotation[2];
    f32 zero;
    f32 field2C;
    f32 field30;
} Game40490BeamPacket;

s32 zone_create_bubble_column(Zone *zone) {
    s32 result;
    Game40490BeamPacket packet;
    f32 matrix[4][4];

    if (zone->height != 0) {
        f32 inverse;
        s16 height;

        packet.height = 2.0f * (f32)zone->height;
        inverse = 1.0f / packet.height;
        packet.width = (f32)zone->halfWidth;
        packet.rotation[0] = zone->pitch;
        packet.rotation[1] = zone->yaw;
        packet.zero = 0.0f;
        packet.field2C = 0.20019999f;
        packet.field30 = 0.049999997f;
        packet.position[0] = (f32)zone->x;
        packet.position[1] = (f32)zone->y;
        packet.position[2] = (f32)zone->z;
        matrix_rotate((f32 *)matrix, zone->pitch, zone->yaw, 0.0f);
        matrix_transform_point(matrix, 0.0f, packet.height, 0.0f,
                      &packet.direction[0], &packet.direction[1], &packet.direction[2]);
        packet.direction[0] *= inverse;
        packet.direction[1] *= inverse;
        packet.direction[2] *= inverse;
        result = (s32)timer_callback_object_create(0x12C, -1, 0x19, -1, 0, 0x17, 0x34, 0xFF, 0);
        if (result != 0) {
            memcpy((void *)(result + 0x28), &packet, 0x34);
        }
        height = zone->height;
        sound_start_dynamic(0x67C, zone->x,
                      (s16)(zone->y + height), zone->z,
                      0x2EE0, height * 2, height / 2, sound_callback_stop_when_silent_runtime, 0, 0, 8, 0);
    }
    return 1;
}
s32 zone_run_type_3_callback(Zone *zone) {
    ZoneSubtypeCallback callback;
    s32 index;

    index = zone->subType;
    callback = gZoneType3Callbacks[index];
    if (callback != 0) {
        callback(zone);
    }
    return 1;
}
typedef struct FlameEmitterParams {
    Zone *zone;
    f32 area;
    f32 density;
    f32 pending;
    f32 ceilingY;
    f32 scaleRanges[4];
    s16 timerRange[2];
    f32 accelerationRange[2];
    f32 sizeRates[4];
    u8 groundAndAlpha[3];
    u8 unk_43;
    s16 sound;
    u8 unk_46[2];
    f32 groundY;
    u8 unk_4C[0x14];
    s32 zero60;
    s8 zero64;
    s8 zero65;
    u8 unk_66[2];
    s32 zero68;
    s32 visibility;
} FlameEmitterParams;

void collision_select_layer(s32);
s32 spatial_tree_find_leaf();

s32 zone_create_flame_emitter(Zone *zone) {
    FlameEmitterParams packet;
    s32 index;
    TimedEffect *effect;

    index = zone->unk_18.w;
    zone->flags |= 4;
    packet.zone = zone;
    packet.pending = 0.0f;
    switch (zone->kindAndShape & 3) {
    default:
        packet.area = 1.0f;
        packet.ceilingY = 1000.0f;
        break;
    case 2:
        packet.area = (f32)(zone->halfWidth * zone->halfDepth) * 4.0f;
        packet.ceilingY = (f32)(zone->y + zone->height);
        break;
    case 0:
    case 1:
        packet.area = (f32)(zone->halfWidth * zone->halfWidth) * 3.1415927f;
        packet.ceilingY = (f32)(zone->y + zone->height);
        break;
    }
    packet.scaleRanges[0] = gFlameEmitterTemplates[index].scaleRanges[0];
    packet.scaleRanges[1] = gFlameEmitterTemplates[index].scaleRanges[1];
    packet.scaleRanges[2] = gFlameEmitterTemplates[index].scaleRanges[2];
    packet.scaleRanges[3] = gFlameEmitterTemplates[index].scaleRanges[3];
    packet.accelerationRange[0] = gFlameEmitterTemplates[index].accelerationRange[0];
    packet.accelerationRange[1] = gFlameEmitterTemplates[index].accelerationRange[1];
    packet.zero60 = 0;
    packet.zero64 = 0;
    packet.zero65 = 0;
    packet.zero68 = 0;
    packet.timerRange[0] = gFlameEmitterTemplates[index].timerRange[0];
    packet.timerRange[1] = gFlameEmitterTemplates[index].timerRange[1];
    packet.sizeRates[0] = gFlameEmitterTemplates[index].sizeRates[0];
    packet.sizeRates[1] = gFlameEmitterTemplates[index].sizeRates[1];
    packet.sizeRates[2] = gFlameEmitterTemplates[index].sizeRates[2];
    packet.sizeRates[3] = gFlameEmitterTemplates[index].sizeRates[3];
    packet.density = gFlameEmitterTemplates[index].density;
    packet.groundAndAlpha[0] = gFlameEmitterTemplates[index].groundAndAlpha[0];
    packet.groundAndAlpha[1] = gFlameEmitterTemplates[index].groundAndAlpha[1];
    packet.groundAndAlpha[2] = gFlameEmitterTemplates[index].groundAndAlpha[2];
    packet.groundY = -10000.0f;
    if (gFlameEmitterTemplates[index].useVisibility != 0) {
        collision_select_layer(0);
        packet.visibility = spatial_tree_find_leaf(zone->x, zone->z);
    } else {
        packet.visibility = 0;
    }
    if (gFlameEmitterTemplates[index].hasSound != 0) {
        packet.sound = sound_start_dynamic(0x4D, zone->x, zone->y, zone->z,
                                     0x5DC0, 0x3E8, 0x12C, NULL, 0, 0, 0, 0);
    } else {
        packet.sound = 0;
    }
    effect = timer_callback_object_create_without_draw_callback(0x12C, -1, 6, 0, 0xA, 0x70, 0xFF, 0);
    if (effect != NULL) {
        memcpy(effect + 1, &packet, 0x70);
    }
    return 1;
}
typedef void (*ZoneBobbingSpawner)(Zone *, f32);


s32 zone_spawn_bobbing_effects(Zone *zone) {
    ZoneBobbingSpawner callback;
    f32 density;
    s32 index;

    index = zone->unk_18.w;
    zone->flags |= 4;
    if ((gTaskDoneBits[TASK_BEACH_ASSAULT >> 3] & (1 << (TASK_BEACH_ASSAULT & 7))) && (gLevel == LEVEL_W2_HARBOUR)) {
        return 1;
    }
    if ((gCutsceneState[0] == 1) &&
        ((gCutsceneIndex[0] == 0xF) || (gCutsceneIndex[0] == 0x10) || (gCutsceneIndex[0] == 0x11))) {
        return 1;
    }
    if (index >= 6) {
        return 1;
    }
    callback = gZoneBobbingSpawners[index];
    if (callback != 0) {
        density = 0.001f * (f32)zone->unk_1C.w;
        callback(zone, density);
    }
    return 1;
}
typedef struct LifePickupZone {
    s16 x;
    s16 y;
    s16 z;
    u8 unk_6[0xA];
    f32 yaw;
    u8 unk_14[2];
    u8 flags;
    u8 unk_17;
    s32 lives;
    u8 unk_1C[3];
    u8 alternate;
} LifePickupZone;

extern s32 life_pickup_create(f32 *position, f32 yaw, u8 lives, u8 alternate, u8 variant, s32 arg5, s32 arg6);

s32 zone_create_life_pickup(LifePickupZone *zone) {
    f32 position[3];
    s32 lives;

    zone->flags |= 4;
    position[0] = (f32)zone->x;
    position[1] = (f32)zone->y;
    position[2] = (f32)zone->z;
    lives = zone->lives;
    life_pickup_create(&position[0], zone->yaw, lives != 0 ? lives : 1, zone->alternate, 1, 0xFF, 1);
    return 1;
}
void *flame_create(f32 *, u8, u8, s32, u8, s32);

s32 zone_create_flame(Zone *zone) {
    struct {
        f32 position[3];
        f32 sizes[5];
        s16 maxFrameSpeed;
        s16 minFrameSpeed;
        s16 timer;
        u8 color[4];
        s16 flags;
        u8 alphaIntensityCallbacks[4];
        s32 extraSize;
        u8 finalUpdate;
        u8 unk_35[3];
        f32 accelerationY;
        f32 ceilingY;
        f32 shrinkRate;
        f32 growthRate;
    } packet;
    f32 scaledX;
    f32 scaledY;
    s32 textureChoice;

    zone->flags |= 4;
    scaledX = (f32)zone->halfWidth * 0.05f;
    scaledY = (f32)zone->height * 0.02f;
    packet.maxFrameSpeed = 0x6231; packet.minFrameSpeed = 0x1A4D;
    packet.color[0] = 0;
    packet.color[1] = 0;
    packet.color[2] = 0;
    packet.color[3] = 0xFF;
    packet.flags = 0;
    packet.alphaIntensityCallbacks[1] = 0xFF;
    packet.extraSize = 0;
    packet.alphaIntensityCallbacks[2] = 0;
    packet.alphaIntensityCallbacks[3] = 0;
    packet.finalUpdate = 0;
    packet.ceilingY = 99999.9f;
    packet.position[0] = (f32)zone->x;
    packet.position[1] = (f32)zone->y;
    packet.position[2] = (f32)zone->z;
    packet.timer = 300;
    packet.accelerationY = 0.0f;
    packet.shrinkRate = 0.045f;
    packet.growthRate = 0.7f;
    packet.alphaIntensityCallbacks[0] = (random_u32() % 56U) + 200;
    packet.sizes[0] = 22.6f * scaledX; packet.sizes[2] = 13.786f * scaledX;
    packet.sizes[1] = 57.969f * scaledY; packet.sizes[3] = 42.714f * scaledY; packet.sizes[4] = 118.763f * scaledY;
    textureChoice = zone->unk_18.w ? 2 : 1;
    flame_create(packet.position, 10, 1, textureChoice & 0xFF, 0xFF, 1);
    return 1;
}
s32 zone_create_liquid_column(s32 arg0, u8 arg1, s32 arg2);

s32 zone_init_liquid_column(s32 zone) {
    zone_create_liquid_column(zone, 0xFF, 1);
    return 1;
}
s32 zone_run_type_12_effect(Zone *zone) {
    ZoneSubtypeCallback callback;
    s32 index;

    index = zone->unk_18.ub[3];
    callback = gZoneType12EffectCallbacks[index];
    if (callback != 0) {
        callback(zone);
    }
    return 1;
}

s32 zone_store_flamethrower_zone(Zone *zone) {
    s32 index;

    index = zone->unk_1C.w;
    if (index < 0) {
        return 1;
    }
    if (index >= 6) {
        return 1;
    }
    gFlamethrowerZones[index] = zone;
    return 1;
}

s32 zone_register_tracer_origin(Zone *zone) {
    s32 index;

    index = zone->unk_18.w;
    zone->flags |= 4;
    if (index == 0) {
        gTracerOriginZones[0] = zone;
    } else if (index == 1) {
        gTracerSecondOriginZone = zone;
    }
    return 1;
}

s32 zone_reset_type12_effect_3(s32 arg0) {
    gZoneType12Effect3ResetByte = 0;
    return 1;
}
f32 zone_get_area();
extern void collision_select_layer(s32 arg0);
void *memcpy(void *, const void *, u32);

typedef struct Game4049014094Packet {
    void *owner;
    f32 value;
    f32 zero;
    s32 region;
    u8 unk_10[0x1C];
    s8 flag;
    u8 unk_2D[7];
} Game4049014094Packet;

s32 zone_create_ground_beam_emitter(Zone *zone) {
    Game4049014094Packet packet;
    u8 *effect;

    zone->flags |= 4;
    packet.owner = zone;
    packet.value = zone_get_area(zone);
    packet.zero = 0.0f;
    collision_select_layer(0);
    packet.region = spatial_tree_find_leaf(zone->x, zone->z);
    packet.flag = 0;
    effect = timer_callback_object_create(0x12C, -1, 0x21, -1, 0, 0, 0x34, 0xFF, 1);
    if (effect != NULL) {
        memcpy(effect + 0x28, &packet, 0x34);
    }
    // RULE-EXCEPTION: falling off the end, the reference never sets $v0 on the path from beqz $v0 at 0x1501411C to jr $ra; the visible trace is the s32 return copy or $v1,$v0 at 0x15014120 (register-level, tier B), and sibling callbacks return s32; the void form scores 205
}
void rising_beam_scatter_create(s32, u8, void *, s32, f32, f32, s16, u8, s32);

s32 zone_create_rising_beam_scatter(Zone *zone) {
    s32 flags;
    s32 checkVisibility;
    s32 skipGround;
    s32 addLight;
    s32 useTexture71;
    s32 clearOption2;

    flags = zone->unk_18.w;
    useTexture71 = (flags & 8) ? 8 : 0;
    addLight = (flags & 4) ? 4 : 0;
    skipGround = (flags & 2) ? 0 : 2;
    checkVisibility = (flags & 1) ? 1 : 0;
    clearOption2 = (flags & 0x10) ? 0x10 : 0;
    rising_beam_scatter_create((clearOption2 | checkVisibility | skipGround | addLight | useTexture71) & 0xFF,
                  zone->unk_1C.ub[3], zone, 0,
                  -10000.0f, 100.0f, -1, 0xFF, 1);
    return 1;
}
typedef struct RedArcEmitterParams {
    f32 accumulator;
    void *owner;
    u8 flags;
    u8 unk_9[3];
} RedArcEmitterParams;

s32 zone_create_red_arc_emitter(Zone *zone) {
    RedArcEmitterParams packet;
    TimedEffect *effect;

    zone->flags |= 4;
    packet.flags = 1;
    packet.owner = zone;
    packet.accumulator = 0.0f;
    effect = timer_callback_object_create(0x12C, -1, 0x26, -1, 0, 0x24, 0xC, 0xFF, 0);
    if (effect != NULL) {
        memcpy(effect + 1, &packet, 0xC);
    }
    return 1;
}

s32 zone_register_event_27(Zone *zone) {
    s32 slot;

    slot = zone->unk_18.ub[3];
    zone->flags |= 4;
    if ((slot < 0) || (slot >= 3)) {
        return 1;
    }
    gEvent27Zones[slot] = zone;
    return 1;
}
typedef struct Game40490ScaledPacket {
    void *owner;
    f32 scaledX;
    f32 scaledY;
    f32 x;
    f32 y;
    f32 zero;
} Game40490ScaledPacket;

s32 zone_create_explosion_emitter(Zone *zone) {
    Game40490ScaledPacket packet;
    f32 factor;
    f32 low0;
    f32 high0;
    f32 low1;
    f32 high1;
    u32 first;

    zone->flags |= 4;
    if (gViewLastIndex >= 2) {
        return 1;
    }
    if ((gTaskDoneBits[TASK_BEACH_ASSAULT >> 3] & (1 << (TASK_BEACH_ASSAULT & 7))) && (gLevel == LEVEL_W2_HARBOUR)) {
        return 1;
    }
    low0 = (f32)(zone->unk_1C.w & 0xFFFF) * 0.001f;
    high0 = (f32)((zone->unk_1C.w >> 16) & 0xFFFF) * 0.001f;
    low1 = (f32)(zone->unk_20 & 0xFFFF) * 0.001f;
    high1 = (f32)((zone->unk_20 >> 16) & 0xFFFF) * 0.001f;
    factor = zone_get_volume(zone);
    packet.owner = zone;
    packet.scaledX = low0 * factor * 1.271516e-10f;
    packet.scaledY = high0 * factor * 1.271516e-10f;
    packet.x = low1;
    packet.y = high1;
    packet.zero = 0.0f;
    first = (u32)timer_callback_object_create(0x12C, -1, 0x29, -1, 0, 0, 0x18, 0xFF, 0);
    if (first != 0) {
        memcpy((void *)(first + 0x28), &packet, 0x18);
    }
    return 1;
}
typedef struct Game40490144B8Packet {
    void *owner;
    s32 choice;
    s32 low;
    s32 range;
    s16 countX, countY;
    f32 sizeX, sizeY;
    f32 angleX, angleY;
    f32 arc, factor;
    f32 steps, inverse, height;
} Game40490144B8Packet;

f32 math_atan2(f32, f32);
void vector_to_yaw_pitch(void *, f32 *, f32 *);

s32 zone_create_bullet_sweep_emitter(Zone *zone) {
    Game40490144B8Packet packet;
    register u32 value;
    struct { f32 direction[3]; f32 matrix[16]; } scratch;

    zone->flags |= 4;
    if (gViewLastIndex >= 2) {
        return 1;
    }
    matrix_rotate(scratch.matrix, zone->pitch, zone->yaw, 0.0f);
    matrix_transform_point(scratch.matrix, 0.0f, 100.0f, 0.0f, &scratch.direction[0], &scratch.direction[1], &scratch.direction[2]);
    vector_to_yaw_pitch(scratch.direction, &packet.angleX, &packet.angleY);
    packet.angleX *= 0.017453292f;
    packet.angleY *= 0.017453292f;
    packet.low = zone->unk_18.w & 0xFFU;
    packet.range = (zone->unk_18.w >> 8) & 0xFFU;
    value = random_u32();
    packet.owner = zone;
    packet.choice = value % (u32)(packet.range + 1) + packet.low;
    packet.countX = (zone->unk_18.w >> 16) & 0xFFU;
    packet.countY = (zone->unk_18.w >> 24) & 0xFFU;
    packet.sizeX = (f32)(zone->unk_1C.w & 0xFFU) * 0.015625f;
    packet.sizeY = (f32)((zone->unk_1C.w >> 8) & 0xFFU) * 0.015625f;
    packet.steps = (f32)((zone->unk_1C.w >> 24) & 0xFFU);
    packet.inverse = 1.0f / packet.steps;
    packet.height = (f32)zone->height * packet.inverse;
    packet.arc = math_atan2((f32)zone->halfWidth, (f32)zone->height);
    packet.factor = (f32)((zone->unk_1C.w >> 16) & 0xFFU) * 0.00390625f * 0.7853982f;
    value = (u32)timer_callback_object_create(0x12C, -1, 0x2A, -1, 0, 0, 0x38, 0xFF, 0);
    if (value != 0) {
        memcpy((void *)((u32)value + 0x28U), &packet, 0x38);
    }
    return 1;
}
f32 cosf(f32);
f32 sinf(f32);

typedef struct Game40490PlanePoint {
    f32 x;
    f32 z;
} Game40490PlanePoint;

typedef struct Game40490PlanePacket {
    Game40490PlanePoint start;
    Game40490PlanePoint end;
    f32 edge[4];
    f32 top;
    f32 bottom;
    f32 scaleX;
    f32 scaleZ;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    s8 bytes[4];
} Game40490PlanePacket;

s32 zone_create_moving_light_emitter(Zone *sourceZone) {
    Game40490PlanePacket packet;
    TimedEffect *result;
    Game40490PlanePoint corners[4];
    f32 s;
    f32 c;
    f32 z;
    Zone *zone;
    f32 x;

    // RULE-EXCEPTION: copy, a pointer local puts x at 56(sp) (swc1 $f14,56($sp)); with the parameter it is at 60(sp)
    zone = sourceZone;
    zone->flags |= 4;
    x = zone->x;
    z = zone->z;
    s = sinf(zone->yaw * 0.017453292f);
    c = cosf(zone->yaw * 0.017453292f);
    corners[0].x = (zone->halfWidth * c + x) + zone->halfDepth * s;
    corners[0].z = zone->halfDepth * c + z - zone->halfWidth * s;
    corners[1].x = (zone->halfWidth * c + x) + -zone->halfDepth * s;
    corners[1].z = -zone->halfDepth * c + z - zone->halfWidth * s;
    corners[2].x = (-zone->halfWidth * c + x) + -zone->halfDepth * s;
    corners[2].z = -zone->halfDepth * c + z - -zone->halfWidth * s;
    corners[3].x = (-zone->halfWidth * c + x) + zone->halfDepth * s;
    corners[3].z = zone->halfDepth * c + z - -zone->halfWidth * s;
    packet.start = corners[1];
    packet.end = corners[2];
    packet.edge[0] = corners[0].x - corners[1].x;
    packet.edge[1] = corners[0].z - corners[1].z;
    packet.edge[2] = corners[3].x - corners[2].x;
    packet.edge[3] = corners[3].z - corners[2].z;
    packet.top = zone->y + zone->height;
    packet.bottom = zone->y;
    packet.scaleX = (f32)(zone->unk_1C.w & 0xFF) * 0.00390625f * 0.5f;
    packet.scaleZ = (f32)((zone->unk_1C.w >> 8) & 0xFF) * 0.00390625f * 0.5f;
    packet.unk30 = 0.0f;
    packet.unk34 = (f32)((zone->unk_1C.w >> 16) & 0xFF) * 0.00390625f * 250.0f;
    packet.unk38 = (f32)((zone->unk_1C.w >> 24) & 0xFF) * 0.00390625f * 250.0f;
    packet.bytes[0] = zone->unk_18.w & 0xFF;
    packet.bytes[1] = (zone->unk_18.w >> 8) & 0xFF;
    packet.bytes[2] = (zone->unk_18.w >> 16) & 0xFF;
    packet.bytes[3] = (zone->unk_18.w >> 24) & 0xFF;
    result = timer_callback_object_create(0x12C, -1, 0x2C, -1, 0, 0, 0x40, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &packet, 0x40);
    }
    return 1;
}
u32 osGetCount(void);

typedef struct RotatingLightSpawn {
    f32 position[3];
    f32 rotation[3];
    f32 angularVelocity[3];
    LightEffect *children[6];
    f32 rangeScale;
    void *zone;
    s8 flags;
} RotatingLightSpawn;

s32 zone_create_rotating_lights(Zone *zone) {
    RotatingLightSpawn packet;
    TimedEffect *result;
    s32 i;
    s32 lightPosition[3];

    zone->flags |= 4;
    packet.flags = 1;
    packet.zone = zone;
    packet.position[0] = zone->x;
    packet.position[1] = zone->y;
    packet.position[2] = zone->z;
    packet.rotation[0] = (f32)((osGetCount() * random_u32()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.rotation[1] = (f32)((osGetCount() * random_u32()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.rotation[2] = (f32)((osGetCount() * random_u32()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.angularVelocity[0] = (f32)(zone->unk_18.w & 0xFFFF) * 0.15258789f * 0.001f;
    packet.angularVelocity[1] = (f32)((zone->unk_18.w >> 16) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.angularVelocity[2] = (f32)(zone->unk_1C.w & 0xFFFF) * 0.15258789f * 0.001f;
    packet.rangeScale = (f32)((zone->unk_1C.w >> 16) & 0xFFFF) * 0.45776367f * 0.000001f;
    lightPosition[0] = zone->x;
    lightPosition[1] = zone->y;
    lightPosition[2] = zone->z;
    for (i = 0; i < 6; i++) {
        LightSettings light;

        light.flags = 2;
        light.updateCallback = -1;
        light.timer = 0x12C;
        light.callbackSet = 0;
        packet.children[i] = light_effect_create(&light, lightPosition, 5,
                                                 (gLevel == LEVEL_W5_END_ARENA) ? 0xFF : gRotatingLightColors[i][0],
                                                 (gLevel == LEVEL_W5_END_ARENA) ? 0 : gRotatingLightColors[i][1],
                                                 (gLevel == LEVEL_W5_END_ARENA) ? 0 : gRotatingLightColors[i][2],
                                                 0xFF, 0, 0, 0xFF, 0);
    }
    result = timer_callback_object_create(0x12C, -1, 0x2E, -1, 0, 0x29, 0x48, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &packet, 0x48);
    } else {
        for (i = 0; i < 6; i++) {
            if (packet.children[i] != NULL) {
                effect_destroy(packet.children[i]);
            }
        }
    }
    return 1;
}
typedef struct {
    void *object;
    s32 rangeStart;
    s32 rangeSize;
    s32 value;
    f32 matrix[12];
    f32 position[3];
    u8 pad4C[4];
    s8 enabled;
    s8 type;
    u8 pad52[2];
} Game40490ParticlePacket;

void matrix_rotate(f32 *, f32, f32, f32);

s32 zone_create_beam_fan_emitter(Zone *zone) {
    typedef struct {
        Zone *unk0;
        s32 unk4;
        s32 unk8;
        s32 unkC;
        f32 mtx[4][4];
        u8 unk50;
        u8 unk51;
        u8 pad52[2];
    } Pack;
    Pack p;
    TimedEffect *v0;
    s32 v;

    zone->flags |= 4;
    p.unk51 = zone->unk_20;
    v = 0;
    if (zone->unk_1C.w & 1) {
        v = 1;
    } else {
        v = 0;
    }
    p.unk50 = v;
    p.unk0 = zone;
    p.unk4 = zone->unk_18.w & 0xFFFF;
    p.unk8 = (zone->unk_18.w >> 16) & 0xFFFF;
    p.unkC = p.unk4 + (random_u32() % (u32) (p.unk8 + 1));
    matrix_rotate((f32 *)p.mtx, zone->pitch, zone->yaw, 0.0f);
    p.mtx[3][0] = (f32) zone->x;
    p.mtx[3][1] = (f32) zone->y;
    p.mtx[3][2] = (f32) zone->z;
    v0 = timer_callback_object_create(0x12C, -1, 0x31, -1, 0, 0x2A, 0x54, 0xFF, 0);
    if (v0 != NULL) {
        memcpy(v0 + 1, &p, 0x54);
    }
    return 1;
}
void weighted_zone_prepend(WeightedZone **, WeightedZone *);

s32 zone_register_weighted_area(s32 zone) {
    WeightedZone *entry;

    entry = weighted_zone_create(zone);
    if (entry == 0) {
        return 1;
    }
    weighted_zone_prepend(&gWeightedZones, entry);
    *&gWeightedZoneArea += entry->area;
    return 1;
}
void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);

typedef struct FlameColumnTriggerParams {
    void *object;
    s8 id;
    u8 unk_5[3];
    s32 visibility;
    s8 flags;
    u8 unk_D[3];
    s32 sourceActor;
} FlameColumnTriggerParams;

s32 zone_create_flame_column(Zone *zone) {
    FlameColumnTriggerParams packet;
    TimedEffect *result;
    s32 present;
    s32 lightAndSound;
    s32 botDanger;

    zone->disabled = 1;
    packet.object = zone;
    packet.id = zone->unk_1C.w;
    collision_select_layer(0);
    packet.visibility = spatial_tree_find_leaf(zone->x, zone->z, zone);
    present = zone->unk_20;
    if (present != 0) {
        lightAndSound = 1;
    } else {
        lightAndSound = 0;
    }
    if (present != 0) {
        botDanger = 2;
    } else {
        botDanger = 0;
    }
    packet.flags = botDanger | lightAndSound;
    packet.sourceActor = 0;
    result = timer_callback_object_create(0x12C, -1, -1, -1, 0, 0x2C, 0x14, 0xFF,
                           0);
    if (result != NULL) {
        memcpy(result + 1, &packet, 0x14);
    }
    return 1;
}

typedef struct Game40490LargeSpawnPacket {
    void *object;
    f32 zero4;
    s16 minusOne8;
    u8 padA[2];
    f32 coordinates[5];
    f32 constant20;
    u8 pad24[0x14];
    s32 zero38;
    u8 zero3C;
    u8 zero3D;
    u8 pad3E[2];
    s32 zero40;
    s32 value44;
} Game40490LargeSpawnPacket;

s32 zone_create_electric_arc_emitter(Zone *zone) {
    Game40490LargeSpawnPacket packet;
    TimedEffect *result;

    zone->flags |= 4;
    zone->disabled = 1;
    packet.object = zone;
    packet.minusOne8 = -1;
    packet.zero4 = 0.0f;
    packet.coordinates[0] = (f32)zone->x;
    packet.coordinates[1] = (f32)zone->y;
    packet.coordinates[2] = (f32)zone->z;
    packet.coordinates[3] = (f32)zone->halfWidth;
    packet.coordinates[4] = (f32)zone->height;
    packet.zero40 = 0;
    packet.zero3D = 0;
    packet.zero3C = 0;
    packet.zero38 = 0;
    packet.constant20 = -10000.0f;
    collision_select_layer(0);
    packet.value44 = spatial_tree_find_leaf(zone->x, zone->z, zone);
    result = timer_callback_object_create(0x12C, -1, 0x3C, -1, 0, 0x2D, 0x48, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &packet, sizeof(packet));
    }
    return 1;
}
s32 zone_create_electric_effect(Zone *zone) {
    void (*makeEffect)(void);
    s32 index;

    index = zone->unk_1C.w;
    if ((index < 0) || (index >= 2)) {
        return 1;
    }
    makeEffect = gElectricZoneMakers[index];
    if (makeEffect != 0) {
        makeEffect();
    }
    return 1;
}
typedef struct ElectricRectangleParams {
    void *owner;
    s16 timer;
    f32 pending;
    Vec3f corners[4];
    Vec3f edges[4];
    s32 visibility;
    s32 sourceActor;
} ElectricRectangleParams;

void zone_create_electric_rectangle(Zone *zone) {
    ElectricRectangleParams packet;
    TimedEffect *result;
    Vec3f origin;
    Vec3f corners[4];
    f32 matrix[16];
    u8 index;

    packet.owner = zone;
    packet.timer = -1;
    packet.pending = 0.0f;
    zone->disabled = 1;
    origin.x = zone->x;
    origin.y = zone->y;
    origin.z = zone->z;
    corners[0].x = zone->halfWidth;
    corners[0].y = 0.0f;
    corners[0].z = zone->halfDepth;
    corners[1].x = zone->halfWidth;
    corners[1].y = 0.0f;
    corners[1].z = -zone->halfDepth;
    corners[2].x = -zone->halfWidth;
    corners[2].y = 0.0f;
    corners[2].z = -zone->halfDepth;
    corners[3].x = -zone->halfWidth;
    corners[3].y = 0.0f;
    corners[3].z = zone->halfDepth;
    matrix_rotate(matrix, zone->pitch, zone->yaw, 0.0f);
    index = 0;
    matrix[12] = origin.x;
    matrix[13] = origin.y;
    matrix[14] = origin.z;
    do {
        matrix_transform_point(matrix, corners[index].x, corners[index].y, corners[index].z,
                     &packet.corners[index].x, &packet.corners[index].y, &packet.corners[index].z);
        index++;
    } while (index < 4);
    packet.edges[0].x = packet.corners[1].x - packet.corners[0].x;
    packet.edges[0].y = packet.corners[1].y - packet.corners[0].y;
    packet.edges[0].z = packet.corners[1].z - packet.corners[0].z;
    packet.edges[1].x = packet.corners[2].x - packet.corners[1].x;
    packet.edges[1].y = packet.corners[2].y - packet.corners[1].y;
    packet.edges[1].z = packet.corners[2].z - packet.corners[1].z;
    packet.edges[2].x = packet.corners[3].x - packet.corners[2].x;
    packet.edges[2].y = packet.corners[3].y - packet.corners[2].y;
    packet.edges[2].z = packet.corners[3].z - packet.corners[2].z;
    packet.edges[3].x = packet.corners[0].x - packet.corners[3].x;
    packet.edges[3].y = packet.corners[0].y - packet.corners[3].y;
    packet.edges[3].z = packet.corners[0].z - packet.corners[3].z;
    collision_select_layer(0);
    packet.visibility = spatial_tree_find_leaf(zone->x, zone->z);
    packet.sourceActor = 0;
    result = timer_callback_object_create(300, -1, 0x3D, -1, 0, 0x2E, sizeof(packet), 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &packet, sizeof(packet));
    }
}


s32 zone_create_electric_danger(Zone *zone, void *arg1) {
    struct { void *zone; f32 area; s32 leaf; s8 flags; } danger;
    TimedEffect *effect;

    zone->flags |= 4;
    zone->disabled = 1;
    danger.zone = zone;
    danger.area = zone_get_area(zone, arg1);
    collision_select_layer(0);
    danger.leaf = spatial_tree_find_leaf(zone->x, zone->z, zone);
    danger.flags = 0;
    effect = timer_callback_object_create(0x12C, -1, 0x44, -1, 0, 0x2F, 0x10, 0xFF, 0);
    if (effect != NULL) {
        memcpy(effect + 1, &danger, 0x10);
    }
    return 1;
}

typedef struct ClimbRopeRequest {
    u8 id;
    u8 unk_1[3];
    Vec3f upper;
    Vec3f lower;
    f32 height;
    u8 unk_20;
    u8 unk_21[3];
} ClimbRopeRequest;

void climb_rope_create(ClimbRopeRequest *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 zone_init_climb_rope(Zone *zone) {
    Vec3f points[2];
    f32 matrix[4][4];
    ClimbRopeRequest request;

    if (gLevel == LEVEL_W1_COG_LAND) {
        if (zone->unk_18.w < 6U) {
            return 1;
        }
    } else if (gLevel == LEVEL_W1_POO_CABIN) {
        if (zone->unk_18.w < 7U) {
            return 1;
        }
    } else if (gLevel == LEVEL_W2_MACHINEGUNNEST) {
        if (zone->unk_18.w < 2U) {
            return 1;
        }
    }
    matrix_rotate(&matrix[0][0], zone->pitch, zone->yaw, 0.0f);
    matrix[3][0] = (f32)zone->x;
    matrix[3][1] = (f32)zone->y;
    matrix[3][2] = (f32)zone->z;
    matrix_transform_point(matrix, 0.0f, (f32)zone->height, 0.0f,
                  &points[1].x, &points[1].y, &points[1].z);
    points[0].x = (f32)zone->x;
    points[0].y = (f32)zone->y;
    points[0].z = (f32)zone->z;
    request.id = zone->unk_18.w;
    request.upper = points[points[0].y < points[1].y];
    request.lower = points[points[1].y < points[0].y];
    request.unk_20 = 0;
    request.height = fabsf(points[1].y - points[0].y);
    climb_rope_create(&request, 0);
    return 1;
}

s32 (*gZoneType12Callbacks[])(Zone *) = {
    NULL, NULL, NULL, NULL, NULL, zone_init_colored_trail, zone_create_bubble_column, NULL,
    (ZoneSubtypeCallback)zone_create_tripwire_beam, zone_run_type_12_effect,
     (ZoneSubtypeCallback)zone_init_liquid_column,
};
s32 (*gZoneType3Callbacks[])(Zone *) = {
    NULL, NULL, NULL, zone_create_flame_emitter, (ZoneSubtypeCallback)zone_dispatch_scatter, zone_init_climb_rope,
    zone_create_electric_arc_emitter, NULL, (ZoneSubtypeCallback)zone_spawn_bobbing_effects,
    (ZoneSubtypeCallback)zone_register_weighted_area, (ZoneSubtypeCallback)zone_create_green_vapor_emitter, NULL, NULL,
    (ZoneSubtypeCallback)zone_create_life_pickup, zone_create_flame, NULL,
    (ZoneSubtypeCallback)zone_register_tracer_origin, (ZoneSubtypeCallback)zone_create_ground_beam_emitter,
    (ZoneSubtypeCallback)zone_create_red_arc_emitter, (ZoneSubtypeCallback)zone_register_event_27,
    (ZoneSubtypeCallback)zone_create_electric_danger, NULL,
     (ZoneSubtypeCallback)spray_emitter_create_across_diameter,
};
ZoneBobbingSpawner gZoneBobbingSpawners[] = {
    (ZoneBobbingSpawner)zone_spawn_from_nine_models, (ZoneBobbingSpawner)zone_spawn_dark_bobbing_sprites,
    (ZoneBobbingSpawner)zone_spawn_bobbing_beams, (ZoneBobbingSpawner)zone_spawn_bobbing_model_53,
    (ZoneBobbingSpawner)zone_spawn_from_fourteen_models, (ZoneBobbingSpawner)zone_spawn_red_bobbing_sprites,
};
s32 (*gZoneType12EffectCallbacks[])(Zone *) = {
    (ZoneSubtypeCallback)zone_store_flamethrower_zone, NULL, NULL, (ZoneSubtypeCallback)zone_reset_type12_effect_3,
    zone_create_flame_column, (ZoneSubtypeCallback)zone_create_electric_effect, NULL, NULL,
    (ZoneSubtypeCallback)zone_create_electric_effect, (ZoneSubtypeCallback)zone_create_damage_stages, NULL, NULL,
};
void (*gElectricZoneMakers[])(void) = { (void (*)(void))zone_create_electric_rectangle, (void (*)(void))zone_create_electric_ring };

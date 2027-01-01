#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/life_pickup_create.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct LifePickupModes {
    u8 values[3];
} LifePickupModes;

/* The variant selects a pickup mode. lives_display_create indexes the second table by digit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const LifePickupModes gLifePickupModes = { { 3, 1, 2 } };
const LivesDigitTextures gLivesDigitTextures = { { 196, 197, 198, 199, 200, 201, 202, 203, 204, 205 } };

typedef struct LifePickupPayloadPrefix {
    f32 yaw;
    Vec3f pickupPoint;
    u8 lives;
    u8 unk_11[3];
} LifePickupPayloadPrefix;

typedef struct LifePickupParams {
    u8 flags;
    u8 updateCallback, updateCallback2, preCallback;
    s8 postCallback;
    u8 unk_5;
    s16 timer;
    s32 modelId, animationSet, state, geometrySet, geometryClear, presetIndex, combineWord, modeBits1, modeBits2;
    u8 primColorMode, envColorMode;
    u8 unk_2E[2];
    u8 color[8];
    u8 mode;
    u8 unk_39[3];
    s32 actor;
    u8 actorKey, attachmentMode;
    u8 unk_42[2];
    Vec3f position;
    s32 visibility;
    s16 fadeTime;
    s16 fadeRate;
} LifePickupParams;

typedef struct LifePickupObject {
    u8 unk_0[0x120];
    LifePickupPayloadPrefix payload;
} LifePickupObject;

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);
void *life_pickup_create_model(f32, f32 *, s32, u8, u8, u8, s32, u8, s32);
s32 spatial_tree_find_leaf(s32, s32);

/* The three ROM callers pass seven arguments (0x15013D38, 0x1502460C, 0x150265CC); arg5 and arg6 are never read. */
s32 life_pickup_create(Vec3f *position, f32 yaw, u8 lives, u8 alternate, u8 variant, s32 arg5, s32 arg6) {
    s32 result;
    s32 visibility;

    collision_select_layer(0);
    visibility = spatial_tree_find_leaf(position->x, position->z);
    if (variant >= 3) {
        return 0;
    }
    if ((gTaskDoneBits[TASK_FIRST_DEATH >> 3] & (1 << (TASK_FIRST_DEATH & 7))) || variant == 2) {
        LifePickupParams params;
        LifePickupPayloadPrefix payload;
        LifePickupModes modes;

        modes = gLifePickupModes;
        payload.yaw = yaw;
        params.actor = 0;
        params.actorKey = 0;
        params.attachmentMode = 0;
        params.position = *position;
        payload.lives = lives;
        {
            Vec3f offset;

            vector_from_yaw_pitch(yaw * 0.017453292f, 0.0f, 39.0f, &offset);
            payload.pickupPoint.x = position->x + offset.x;
            payload.pickupPoint.y = position->y + offset.y - 40.0f;
            payload.pickupPoint.z = position->z + offset.z;
        }
        params.mode = modes.values[variant];
        // RULE-EXCEPTION: value-neutral cast, the u8 narrowing of the flag ternary rotates the constant registers from li $t8,1 at 0x151BE974; without it 535, (u16) also scores 0 (interchangeable)
        params.flags = (u8)(alternate ? 0x10 : 0) | 0xE;
        params.updateCallback = 1;
        if (gLevel == LEVEL_W1_DOG_FISH) {
            params.updateCallback2 = 6;
        } else {
            params.updateCallback2 = 2;
        }
        params.preCallback = 0;
        params.postCallback = -1;
        params.timer = 0x12C;
        params.modelId = 0xA2;
        params.animationSet = 8;
        params.geometrySet = 0x620405;
        params.geometryClear = 0x40200;
        params.presetIndex = 0x14;
        params.combineWord = 0x37;
        params.modeBits1 = 0x80;
        params.state = 0;
        params.primColorMode = 0;
        params.modeBits2 = 0x20;
        params.envColorMode = 8;
        params.color[0] = 0xFF;
        params.color[1] = 0xFF;
        params.color[2] = 0xFF;
        params.color[3] = 0xFF;
        params.color[4] = 0xFF;
        params.color[5] = 0xFF;
        params.color[6] = 0xFF;
        params.color[7] = 0xFF;
        params.visibility = visibility;
        result = animated_model_effect_create((s32)&params, 0, 1.0f, 3, 0xFF, 0x18, 0xFF, 1);
        if (result != 0) {
            memcpy(&((LifePickupObject *)result)->payload, &payload, 0x18);
        }
    } else {
        result = (s32)life_pickup_create_model(yaw, &position->x, 3, 0xFF, variant, alternate, visibility, 0xFF, 1);
    }
    return result;
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/moving_puff.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

typedef struct PuffParams {
    f32 x, y, z;
    s16 integerX, integerY, integerZ;
    u8 fractionX, fractionZ, fractionY, unk_15;
    s16 scaleX, scaleY, scaleStepX, scaleStepY;
    s16 vx, vz, vy, gravity, lifetime;
    u8 color[3];
    u8 envColor[3];
    u8 brightness, alpha;
    s8 fade;
    u8 endFlags;
} PuffParams;

void moving_effect_create_puff(PuffParams *params, u8 useFloatPosition) {
    MovingEffectParams packet;
    u8 brightness;

    brightness = params->brightness;
    packet.red = (params->color[0] * brightness) >> 8;
    packet.green = (params->color[1] * brightness) >> 8;
    packet.blue = (params->color[2] * brightness) >> 8;
    packet.env0 = (params->envColor[0] * brightness) >> 8;
    packet.env1 = (params->envColor[1] * brightness) >> 8;
    packet.env2 = (params->envColor[2] * brightness) >> 8;
    packet.lifetime = params->lifetime;
    packet.alpha = params->alpha;
    packet.fade = params->fade;
    packet.source = gEffectTextureSources[0];
    packet.frame = 0;
    packet.step = 0x100;
    if (useFloatPosition == 1) {
        packet.x = (s32)params->x;
        packet.y = (s32)params->y;
        packet.z = (s32)params->z;
        packet.fx = (u16)(s32)(params->x * 256.0f);
        packet.fy = (u16)(s32)(params->y * 256.0f);
        packet.fz = (u16)(s32)(params->z * 256.0f);
    } else {
        packet.x = params->integerX;
        packet.y = params->integerY;
        packet.z = params->integerZ;
        packet.fx = params->fractionX;
        packet.fy = params->fractionY;
        packet.fz = params->fractionZ;
    }
    packet.vx = params->vx;
    packet.vz = params->vz;
    packet.vy = params->vy;
    packet.gravity = params->gravity;
    packet.callback = 9;
    packet.flags = 1;
    packet.scaleX = params->scaleX;
    packet.scaleY = params->scaleY;
    packet.unk_04 = params->scaleStepX << 16;
    packet.unk_04 += params->scaleStepY;
    packet.unk_2B = params->endFlags;
    packet.unk_1A = 0;
    packet.unk_08 = 0;
    moving_effect_create(&packet, 0, 0, -1, 0xFF, 1);
}
typedef struct PuffUpdateState {
    u8 unk_0[0x14];
    s32 scaleSteps;
    u8 unk_18[0x1C];
    s16 scaleX;
    s16 scaleY;
    s16 lifetime;
    u8 unk_3A;
    u8 endFlags;
} PuffUpdateState;

void puff_update(PuffUpdateState *puff) {
    s32 scaleSteps;

    scaleSteps = puff->scaleSteps;
    puff->scaleX += (u32)(scaleSteps & 0xFFFF0000) >> 16;
    puff->scaleY += scaleSteps & 0xFFFF;
    if (puff->lifetime == 0) {
        s32 endCallback;

        endCallback = puff->endFlags & 0xF;
        if (endCallback != 0) {
            gPuffEndCallbacks[endCallback]();
        }
    }
}

/*
 * This unit's complete .data section, 0x8008D5D0-0x8008D5D8 plus end-of-object padding to 0x8008D5E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void puff_restart_half_step(s8 *);

void (*gPuffEndCallbacks[])(void) = { NULL, (void (*)(void))puff_restart_half_step };

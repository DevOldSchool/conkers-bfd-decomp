#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/actor_ground_puff.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

f32 sinf(f32);
f32 cosf(f32);

void actor_create_ground_puff(s32 actorIndex, s32 offsetRange, s32 growth, u32 growthRange, s32 scale, s32 fadeRate,
                              s32 vy, u8 eventKey, s32 group) {
    f32 angle;
    f32 x;
    f32 y;
    f32 z;
    // RULE-EXCEPTION: write-only store, the reference keeps both call results in $a0 and stores them to 0x7C(sp) (0x151747B0, 0x151747C4) without reloading them; a scalar drops both stores (1010)
    s32 random[1];
    // RULE-EXCEPTION: once-used copy, the reference copies the first result to $v1 as well (0x1517477C or $v1,$v0) and its overflow check reads $v1; reading random[0] directly scores 415
    s32 offset;
    MovingEffectParams effect;

    if (gActors[actorIndex].in_water == 0 && gActors[actorIndex].waterY == -10000.0f) {
        x = gActors[actorIndex].x_position;
        y = gActors[actorIndex].y_position + 5.0f;
        z = gActors[actorIndex].z_position;
        angle = gActors[actorIndex].yaw * 0.017453292f;
        x -= 10.0f * sinf(angle);
        z -= 10.0f * cosf(angle);
        if (offsetRange != 0) {
            random[0] = random_u32();
            offset = random[0];
            x += (f32)(offset % offsetRange);
            random[0] = random_u32();
            z += (f32)(random[0] % offsetRange);
        }
        if (growthRange != 0) {
            growth += random_u32() % growthRange;
        }
        effect.source = gEffectTextureSources[0];
        effect.unk_04 = growth;
        effect.unk_08 = fadeRate;
        effect.frame = 0;
        effect.step = 0x100;
        effect.x = x;
        effect.y = y;
        effect.z = z;
        effect.vx = 0;
        effect.vz = 0;
        effect.unk_1A = 0;
        effect.callback = 5;
        effect.vy = vy;
        effect.gravity = 0;
        effect.scaleX = scale;
        effect.scaleY = scale;
        effect.lifetime = 0x200;
        effect.fade = 0;
        effect.unk_2B = 0;
        effect.red = 0xFF;
        effect.green = 0xFF;
        effect.blue = 0xFF;
        effect.alpha = 0xFF;
        effect.flags = 0;
        moving_effect_create(&effect, 0, 0, -1, eventKey, group);
    }
}

void ground_puff_update(MovingEffect *puff) {
    s32 growth;
    s32 alpha;

    alpha = puff->alpha;
    if (alpha >= 0xC9) {
        alpha = 0xC8;
    }
    alpha -= gFrameTicks * puff->unk_18;
    if (alpha < 0) {
        puff->lifetime = 0;
        return;
    }
    growth = puff->unk_14;
    puff->alpha = (u8) alpha;
    puff->scaleX = (s16) (puff->scaleX + growth);
    puff->scaleY = (s16) (puff->scaleY + ((s32) (growth * 8) / 7));
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/bullet_end_and_beam_growth.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

f32 math_atan2(f32, f32);
void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

typedef struct BulletAreaHit {
    u8 unk_00[0x30];
    Vec3f position;
    u8 unk_3C[0x24];
    f32 directionX;
    f32 directionY;
    u8 unk_68[0x3C];
    s32 hitFlags;
} BulletAreaHit;

void bullet_end_area_attack(void *bullet) {
    BulletAreaHit *state;

    state = (BulletAreaHit *)((BeamEffect *)bullet + 1);
    if (((BulletAreaHit *)((BeamEffect *)bullet + 1))->hitFlags != 0) {
        area_attack_apply(state->position.x,
                      state->position.y,
                      state->position.z,
                      state->hitFlags | 0x60000,
                      -1,
                      (((u32)(math_atan2(state->directionX,
                                            state->directionY) *
                               10430.378f) &
                        0xFFFF) -
                       0x4000) |
                          1,
                      0, 0);
    }
}
void bullet_create_surface_effects(void *, f32, f32, f32, f32, u8, u8, u8);

void bullet_end_sweep_impact(void *bullet) {
    bullet_create_surface_effects(bullet, 0.35200003f, 0.70100003f, 0.56600004f, 0.22800002f, 0xFF, 0xFF, 0xFF);
}

s32 beam_effect_grow_by_xz_rates(BeamEffect *beam) {
    beam->width = (beam->width + (beam->unk_4C.x * gFrameTimeStep));
    beam->height = (beam->height + (beam->unk_4C.z * gFrameTimeStep));
    return 1;
}

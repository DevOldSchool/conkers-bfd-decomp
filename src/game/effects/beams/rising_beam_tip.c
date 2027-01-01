#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/effects/beams/rising_beam_tip.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

typedef struct RisingBeamTip {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x110];
    f32 blend;
} RisingBeamTip;

void rising_beam_blend_tip(RisingBeamTip *beam) {
    Vec3f target;
    Vec3f end;
    // RULE-EXCEPTION: two names, start is read through this pointer only before the call; without it the frame is 0x58 not 0x60 and 0x1514BE2C addiu $a0,$sp,0x38 moves to the call (score 384), through start-> after the call too 615; an end pointer before the call, or *start in the struct copy, also score 0
    Vec3f *start = &beam->start;

    target.x = start->x;
    target.y = start->y + 100.0f;
    target.z = start->z;
    end.x = beam->end.x + (target.x - beam->end.x) * beam->blend;
    end.y = beam->end.y + (target.y - beam->end.y) * beam->blend;
    end.z = beam->end.z + (target.z - beam->end.z) * beam->blend;
    {
        Vec3f delta;
        f32 length;
        f32 inverse;

        delta.x = end.x - start->x;
        delta.y = end.y - start->y;
        delta.z = end.z - start->z;
        if (vector_normalize(&delta.x, &delta.x, &length, &inverse) != 0) {
            beam->end.x = beam->start.x + delta.x * 100.0f;
            beam->end.y = beam->start.y + delta.y * 100.0f;
            beam->end.z = beam->start.z + delta.z * 100.0f;
        } else {
            beam->end = beam->start;
        }
    }
}

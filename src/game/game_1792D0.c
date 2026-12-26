#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1792D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

typedef struct Game1792D0Beam {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x110];
    f32 blend;
} Game1792D0Beam;

void func_1514BE20(Game1792D0Beam *arg0) {
    Vec3f target;
    Vec3f end;
    // RULE-EXCEPTION: two names, start is read through this pointer only before the call; without it the frame is 0x58 not 0x60 and 0x1514BE2C addiu $a0,$sp,0x38 moves to the call (score 384), through start-> after the call too 615; an end pointer before the call, or *start in the struct copy, also score 0
    Vec3f *start = &arg0->start;

    target.x = start->x;
    target.y = start->y + 100.0f;
    target.z = start->z;
    end.x = arg0->end.x + (target.x - arg0->end.x) * arg0->blend;
    end.y = arg0->end.y + (target.y - arg0->end.y) * arg0->blend;
    end.z = arg0->end.z + (target.z - arg0->end.z) * arg0->blend;
    {
        Vec3f delta;
        f32 length;
        f32 inverse;

        delta.x = end.x - start->x;
        delta.y = end.y - start->y;
        delta.z = end.z - start->z;
        if (vector_normalize(&delta.x, &delta.x, &length, &inverse) != 0) {
            arg0->end.x = arg0->start.x + delta.x * 100.0f;
            arg0->end.y = arg0->start.y + delta.y * 100.0f;
            arg0->end.z = arg0->start.z + delta.z * 100.0f;
        } else {
            arg0->end = arg0->start;
        }
    }
}

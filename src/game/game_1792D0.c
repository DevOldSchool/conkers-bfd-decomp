#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1792D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

s32 func_15145128(f32 *, f32 *, f32 *, f32 *);

typedef struct Game1792D0Beam {
    u8 unknown0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x110];
    f32 blend;
} Game1792D0Beam;

void func_1514BE20(Game1792D0Beam *arg0) {
    Vec3f target;
    Vec3f end;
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
        // RULE-EXCEPTION: two names, start is read through the pointer only before the call; through start-> after it the pointer is rebuilt (0x1514BEEC lwc1 $ft3,0x34($s0) becomes addiu $v0,$s0,0x34) and it scores 615; without the pointer the pre-call code splits at the 20-load block limit and 0x1514BE2C addiu $a0,$sp,0x38 moves to the call (120 with an unused pointer, 384 without)
        if (func_15145128(&delta.x, &delta.x, &length, &inverse) != 0) {
            arg0->end.x = arg0->start.x + delta.x * 100.0f;
            arg0->end.y = arg0->start.y + delta.y * 100.0f;
            arg0->end.z = arg0->start.z + delta.z * 100.0f;
        } else {
            arg0->end = arg0->start;
        }
    }
}

#include "types.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1792D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1514BE20
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 func_15145128(f32 *, f32 *, f32 *, f32 *);

typedef struct Game1792D0Beam {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x110];
    f32 blend;
} Game1792D0Beam;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1514BE20 CURRENT (384) */
void func_1514BE20(Game1792D0Beam *arg0) {
    Vec3f target;
    Vec3f end;

    target.x = arg0->start.x;
    target.y = arg0->start.y + 100.0f;
    target.z = arg0->start.z;
    end.x = arg0->end.x + (target.x - arg0->end.x) * arg0->blend;
    end.y = arg0->end.y + (target.y - arg0->end.y) * arg0->blend;
    end.z = arg0->end.z + (target.z - arg0->end.z) * arg0->blend;
    {
        Vec3f delta;
        f32 length;
        f32 inverse;

        delta.x = end.x - arg0->start.x;
        delta.y = end.y - arg0->start.y;
        delta.z = end.z - arg0->start.z;
        if (func_15145128(&delta.x, &delta.x, &length, &inverse) != 0) {
            arg0->end.x = arg0->start.x + delta.x * 100.0f;
            arg0->end.y = arg0->start.y + delta.y * 100.0f;
            arg0->end.z = arg0->start.z + delta.z * 100.0f;
        } else {
            arg0->end = arg0->start;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1514BE20 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1792D0/func_1514BE20.s")

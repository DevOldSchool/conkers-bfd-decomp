#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DC150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151AECA0
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 height;
    s16 vertices[3][3];
    u8 pad16[2]; s32 owner;
    u8 flags, kind, pad1E[2];
    void *record;
} Game1DC150Hit;
typedef struct {
    Vec3f position;
    f32 values[6];
    s16 ranges[8];
    u8 flags, pad35[3];
    f32 scale;
    s16 mode, count;
    s32 word40;
} Game1DC150Params;
typedef struct { u8 pad00[0x14]; Vec3f position; } Game1DC150Actor;
void func_1504715C(void *, void *);
s32 func_15046C80(void *, u16, f32, void *);
f32 func_150ADA68(void);
void func_15153F18(s16 *, void *, void *, u8, s32);
void func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void *func_15136698(f32, f32, u8, u8, s16, void *, void *, u8, u8, u8, s32);
extern f32 D_800A9DA8, D_800A9DAC, D_800A9DB0, D_800A9DB4, D_800A9DB8;
extern f32 D_800A9DBC, D_800A9DC0, D_800A9DC4, D_800A9DC8;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151AECA0 CURRENT (9215) */
typedef struct {
    s16 angles[4];
    Vec3f position;
    f32 values[6];
    s16 ranges[8];
    u8 flags, pad35[3];
    f32 scale;
    s16 mode, count;
    s32 word40;
} Game1DC150Packet;

void func_151AECA0(Game1DC150Actor *arg0, u8 arg1, s32 arg2) {
    Game1DC150Hit hit;
    Game1DC150Packet params;
    s32 count;
    Vec3f top;
    Vec3f pos;
    Vec3f base;
    Vec3f baseTop;

    if (arg0 == 0) {
        return;
    }
    func_1504715C(&hit, arg0);
    params.position.x = arg0->position.x;
    params.position.y = arg0->position.y;
    params.position.z = arg0->position.z;
    params.values[0] = D_800A9DA8;
    params.ranges[0] = 10;
    params.angles[1] = 255;
    params.angles[2] = -63;
    params.ranges[1] = 0;
    params.angles[0] = 0;
    params.angles[3] = 45;
    params.ranges[2] = 3;
    params.ranges[3] = 2;
    params.ranges[4] = 40;
    params.ranges[5] = 20;
    params.ranges[6] = 155;
    params.ranges[7] = 100;
    params.flags = 0;
    params.mode = 16;
    params.count = 15;
    params.word40 = 0;
    params.values[1] = D_800A9DAC;
    params.values[2] = D_800A9DB0;
    params.values[3] = D_800A9DB4;
    params.values[4] = 18.0f;
    params.values[5] = D_800A9DB8;
    params.scale = 0.5f;
    func_15153F18(params.angles, &params.position, &hit, 255, 1);
    count = func_150ADA20() % 6U + 7;
    top.y = arg0->position.y + 100.0f;
    if (count != 0) {
        for (;;) {
            func_15143874((s16) (func_150ADA20() & 0xFF), func_150ADA68() * 59.0f + 90.0f, &pos.x, &pos.z);
            pos.x += arg0->position.x;
            pos.z += arg0->position.z;
            top.x = pos.x;
            top.z = pos.z;
            if (func_15046C80(&top, 0, arg0->position.y - 500.0f, &hit) == 0) {
                return;
            }
            if (hit.kind == 3) {
                return;
            }
            pos.y = hit.height + 10.0f;
            if (func_150ADA20() & 1) {
                func_151D9B8C(0, func_150ADA68() * 4.5f + 15.0f, func_150ADA68() * 100 + 155, (s32) hit.vertices, &pos.x, 100, 0, 1, 0, arg1, arg2);
            } else {
                func_151DAB58(0, func_150ADA68() * D_800A9DBC + D_800A9DC0, func_150ADA68() * 100 + 155, &pos.x, 1, arg1, arg2);
            }
            count--;
            if (count == 0) {
                break;
            }
        }
    }
    base.x = arg0->position.x;
    base.y = arg0->position.y;
    base.z = arg0->position.z;
    baseTop.x = base.x;
    baseTop.y = base.y + 100.0f;
    baseTop.z = base.z;
    if (func_15046C80(&baseTop, 0, base.y - 500.0f, &hit) == 0) {
        return;
    }
    if (hit.kind == 3) {
        return;
    }
    base.y = hit.height + 10.0f;
    func_15136698((func_150ADA68() * 30.0f + 90.0f) * D_800A9DC4, (func_150ADA68() * 103.0f + 103.0f) * D_800A9DC8, func_150ADA20() % 101U + 0x9B, func_150ADA20() % 101U + 0x64, func_150ADA20() % 56U + 0x46, hit.vertices, &base, 0, 1, arg1, arg2);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151AECA0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1DC150/func_151AECA0.s")

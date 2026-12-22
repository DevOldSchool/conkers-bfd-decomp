#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "game_path.h"

/*
 * Reviewed source unit: src/game/game_B4080.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 *
 * All source-unit functions are implemented.
 */

extern u8 *D_800D2350;

typedef struct GameB4080SearchEntry {
    f32 value0;
    f32 value4;
    f32 phase8;
    f32 directionC;
    f32 direction10;
    f32 speed14;
    u8 pad18[4];
    s32 time1C;
    u8 pad20[4];
    s16 height24;
    u8 pad26[3];
    s8 rank29;
    s8 lap2A;
    u8 nodes2B[4];
    s8 group2F;
    s8 mode30;
    s8 actor31;
    s8 frames32;
    s8 frames33;
    u8 pad34[0x14];
    u8 count48;
    u8 pad49[0x3B];
} GameB4080SearchEntry;

/* This unit's .data section, 0x800872A0-0x80087384 plus end-of-object padding
 * to 0x80087390, in address order. The definitions after func_1508DC24's
 * counter follow that function below. Other units declare D_800872A0,
 * D_80087358 and D_80087380 extern.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
GameB4080SearchEntry *D_800872A0 = NULL;
/* Unreferenced by native code; three zero words. */
s32 D_800872A4[] = { 0, 0, 0 };
/* Five-entry tables indexed by D_800E0BD0. */
f32 D_800872B0[] = { 1.5f, 1.2f, 0.8f, 0.4f, 0.15f };
s16 D_800872C4[] = { -1, -1, 600, 240, 0 };
s8 D_800872D0[] = { 80, 70, 60, 60, 45 };
s8 D_800872D8[] = { 10, 20, 30, 60, 45 };
s8 D_800872E0[] = { 120, 80, 40, 10, 0 };
s8 D_800872E8[] = { 10, 20, 50, 80, 100 };
s8 D_800872F0[] = { 30, 25, 20, 15, 15 };
f32 D_800872F8[] = { 0.05f, 0.1f, 0.125f, 0.25f, 1.0f };
/* Unreferenced by native code. */
f32 D_8008730C[] = { 0.0f, 0.025f, 0.05f, 0.075f, 0.0f };
/* Three ranges for each D_800E0BD0 value. */
s16 D_80087320[] = {
    900, 300, 80,
    600, 300, 80,
    420, 300, 80,
    360, 240, 60,
    300, 180, 60,
};

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15086BD0(s32 arg0, s32 arg1) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;
    s16 (*base)[8];
    u8 *temp_a2;
    u8 *temp_v1;

    if ((arg0 == 0xFF) || (arg1 == 0xFF)) {
        return 0.0f;
    }
    base = (s16 (*)[8])D_800D2350;
    temp_v1 = (u8 *)base[arg0];
    temp_a2 = (u8 *)base[arg1];
    temp_fv1 = (f32) (*(s16 *)((u8 *)temp_v1 + 0) - *(s16 *)((u8 *)temp_a2 + 0));
    temp_fa0 = (f32) (*(s16 *)((u8 *)temp_v1 + 2) - *(s16 *)((u8 *)temp_a2 + 2));
    temp_fa1 = (f32) (*(s16 *)((u8 *)temp_v1 + 4) - *(s16 *)((u8 *)temp_a2 + 4));
    return sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0) + (temp_fa1 * temp_fa1));
}
void func_15086C68(void) {

}
s32 func_150A3194(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

// Returns func_150A3194's result: v0 stays live after the jal at 0x15086CA4 and
// func_15086098 tests it at 0x1508611C and passes it on at 0x15086120.
s32 func_15086C70(s32 arg0) {
    s32 offset;
    s32 temp_v1;
    u8 *temp_v0;

    offset = arg0 * 0x10;
    temp_v0 = D_800D2350 + offset;
    temp_v1 = *(s16 *)((u8 *)temp_v0 + 4);
    return func_150A3194(3, 0xB, *(s16 *)((u8 *)temp_v0 + 0), *(s16 *)((u8 *)temp_v0 + 2), temp_v1);
}
extern s16 D_80087290;

s32 func_15086CBC(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 temp_v1;

    if ((arg0 < 0) || (arg0 >= D_80087290)) {
        return 0;
    }
    temp_v1 = arg0 * 0x10;
    *arg1 = (f32) *(s16 *)((u8 *)D_800D2350 + temp_v1);
    *arg2 = (f32) *(s16 *)((u8 *)D_800D2350 + temp_v1 + 2);
    *arg3 = (f32) *(s16 *)((u8 *)D_800D2350 + temp_v1 + 4);
    return 1;
}

s32 func_15086D48(s32 arg0) {
    s32 i;

    for (i = 0; i < D_80087290; i++) {
        if (arg0 == D_800D2350[i * 0x10 + 7]) {
            return i;
        }
    }
    return 0xFF;
}
u8 func_15085DA8(f32);

typedef struct GameB4080PathNode {
    /* 0x0 */ s16 pos[3];
    /* 0x6 */ u8 unk_06[3];
    /* 0x9 */ u8 links[5];
    /* 0xE */ u8 type;
    /* 0xF */ u8 unk_0F;
} GameB4080PathNode;

f32 func_15086D94(f32 x, f32 arg1, f32 z, f32 dx, f32 dz) {
    s32 group;
    s32 i;
    s32 j;
    u8 n;
    GameB4080PathNode *node;
    GameB4080PathNode *other;
    f32 nx;
    f32 nz;
    f32 d;
    f32 s0;
    f32 s1;
    f32 hx;
    f32 hz;
    f32 len;
    f32 t;
    f32 best;

    group = func_15085DA8(arg1);
    best = 100.0f;
    for (i = 0; i < D_80087290; i++) {
        // RULE-EXCEPTION: shift spelling, the reference recomputes the offset from the index on every pass (0x15086E08 and 0x15087050 sll $t6,$t3,4); i * 0x10 becomes a stepped offset and scores 2000 with frame 0x98
        node = (GameB4080PathNode *)(D_800D2350 + (i << 4));
        if (node->type != 1) {
            continue;
        }
        if (group != node->unk_06[0]) {
            continue;
        }
        for (j = 0; j < 5; j++) {
            n = node->links[j];
            if (n == 0xFF || i >= n) {
                continue;
            }
            other = (GameB4080PathNode *)(D_800D2350 + n * 0x10);
            if (other->type != 1) {
                continue;
            }
            nx = other->pos[2] - node->pos[2];
            nz = -(f32)(other->pos[0] - node->pos[0]);
            d = -(nz * node->pos[2] + nx * node->pos[0]);
            s0 = x * nx + z * nz + d;
            s1 = (x + dx) * nx + (z + dz) * nz + d;
            if ((s1 < 0.0f && s0 >= 0.0f) || (s0 < 0.0f && s1 >= 0.0f)) {
                if (s1 < 0.0f) {
                    s1 = -s1;
                }
                if (s0 < 0.0f) {
                    s0 = -s0;
                }
                t = s0 / (s0 + s1);
                // RULE-EXCEPTION: reuse, the swap temporary shares d's register (0x15086F4C mov.s $f0,$f12; 0x15086F5C mov.s $f14,$f0; 0x15086F6C add.s $f0,$f6,$f8 computes the second plane constant into it); a separate f32 swap local scores 725 and swapping through hx, hz, len, s0 or s1 scores 600-800
                d = nx;
                nx = -nz;
                nz = d;
                d = -(nz * node->pos[2] + nx * node->pos[0]);
                hx = t * dx + x;
                hz = t * dz + z;
                s0 = hx * nx + hz * nz + d;
                s1 = nz * other->pos[2] + nx * other->pos[0] + d;
                if (((s1 > 0.0f && s0 > 0.0f && s0 <= s1) || (s1 < 0.0f && s0 < 0.0f && s1 <= s0)) && t < best) {
                    best = t;
                }
            }
        }
    }
    if (best <= 1.0f) {
        len = sqrtf(dx * dx + dz * dz);
        // RULE-EXCEPTION: uninitialised read, the reference returns the last crossing's t, not best, and loads t's home before any store (0x15086DF8 lwc1 $f28,0x54($sp); 0x150870A0 mul.s $f0,$f0,$f28); len * best scores 2559 and initialising t = 0.0f scores 1279
        return len * t;
    }
    return -1.0f;
}

s32 func_15086D48(s32);
u8 func_150888A8(u8, u8, s8);
void func_15088824(void *);
s32 func_10003C40(s32, s32, s32, s32);
extern s32 D_800D2394;
extern s8 D_800D23A8, D_800D2398, D_800D2399, D_800D239A, D_8008FD90;

void func_150870D0(s32 arg0, s32 arg1, s32 arg2) {
    u8 *base;
    u8 *cursor;
    u8 *candidate;
    u8 *object;
    s32 priority;
    u8 start;
    u8 chosen;
    u8 forward;
    u8 backward;
    u8 path[3];
    s32 index;
    s32 length;
    s32 node;
    s32 none;

    none = 255;
    D_800872A0 = NULL;
    start = func_15086D48(arg0);
    if (start == 255) {
        return;
    }
    priority = D_800D23A8 * 255;
    base = D_800D2350;
    chosen = 255;
    index = 0;
    cursor = base + start * 16;
    priority &= 255;
    do {
        node = cursor[9];
        index++;
        if (none != node) {
            candidate = base + node * 16;
            if (candidate[14] == 0 &&
                ((D_800D23A8 == 0 && candidate[15] >= priority) ||
                 (D_800D23A8 != 0 && priority >= candidate[15]))) {
                priority = candidate[15] & 255;
                chosen = node;
            }
        }
        cursor++;
    } while (index != 5);
    if (chosen != 255) {
        forward = func_150888A8(start, chosen, 0);
        backward = func_150888A8(chosen, start, 0);
    }
    if (chosen == 255 || backward == 255 || forward == 255) {
        return;
    }
    path[1] = chosen;
    path[2] = forward;
    length = 0;
    do {
        path[0] = path[1];
        path[1] = path[2];
        path[2] = func_150888A8(path[0], path[1], 0);
        length++;
    } while (path[0] != start);
    D_800D2399 = arg2;
    D_800D2398 = arg1;
    arg1 += arg2;
    D_800D2394 = 0;
    D_800872A0 = (GameB4080SearchEntry *)func_10003C40(arg1 * 0x84, 1, 0, 0);
    index = 0;
    if (arg1 > 0) {
        do {
            object = (u8 *)(index * 0x84 + (s32)D_800872A0);
            func_15088824(object);
            object[0x2B] = backward;
            object[0x2C] = start;
            object[0x2D] = chosen;
            object[0x2E] = forward;
            if (index < D_800D2398) {
                object[0x31] = index;
            }
            object[0x30] = index >= D_8008FD90;
            object[0x26] = length;
            index++;
        } while (index != arg1);
    }
    D_800D239A = 1;
}

typedef struct GameB4080TeamState {
    u8 unk_0[0x84];
    u8 unk_84;
    u8 unk_85[0x115];
    u8 unk_19A;
    u8 unk_19B[0xF];
    s16 unk_1AA;
    u8 unk_1AC;
    u8 unk_1AD[2];
    u8 unk_1AF;
} GameB4080TeamState;

typedef struct GameB4080SearchActor {
    u8 pad0[0x14];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 pad24[8];
    f32 field2C;
    u8 pad30[4];
    f32 field34;
    u8 pad38[3];
    u8 unk_3B;
    u8 unk_3C[4];
    f32 angle40;
    f32 field44;
    u8 pad48[0x2E];
    s16 rotation76;
    s16 rotation78;
    s16 rotation7A;
    u8 pad7C[0xA8];
    u8 field124;
    u8 unk_125;
    u8 unk_126[2];
    u8 unk_128;
    u8 unk_129[0x13];
    u8 unk_13C;
    u8 unk_13D[2];
    u8 unk_13F;
    u8 unk_140[0xA4];
    s8 unk_1E4;
    u8 unk_1E5[0x2A];
    u8 unk_20F;
    u8 unk_210[0xE];
    s8 unk_21E;
    u8 unk_21F[3];
    s8 unk_222;
    u8 unk_223[9];
    u16 unk_22C;
    u8 unk_22E[4];
    u8 unk_232;
    u8 unk_233[0xCA];
    u8 unk_2FD;
    u8 unk_2FE[0x1A];
    struct CameraCameraTargetState *unk_318;
    GameB4080TeamState *unk_31C;
    u8 unk_320[0xC];
} GameB4080SearchActor;

void func_10023A10(void *, void *, s32);
s32 func_15088A08(void *, f32);
void func_15088F30(GameB4080SearchEntry *, f32 *, f32 *, f32 *);
f32 func_150497E0(f32 *, s32, f32);
f32 func_150498A4(f32 *, s32, f32, f32 *);
s32 func_1508802C(u8 *, u8 *, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s8 D_800D2390;
extern s8 D_800D2398;
extern s8 D_800D23A9;
extern f32 D_800D239C;
extern f32 D_800D23A0;
extern f32 D_800D23A4;
extern f32 D_800CC310;
extern u16 D_800D18A0;
extern s32 D_800BE9E4;
extern u8 D_800CC2D0;

void func_15087350(s32 arg0, s32 arg1, f32 arg2) {
    f32 startX;
    f32 startZ;
    f32 actorX;
    f32 actorZ;
    f32 dx;
    f32 dz;
    f32 plane;
    f32 distance;
    f32 magnitude;
    f32 previous;
    f32 length;
    f32 step;
    f32 scale;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    GameB4080SearchEntry *entry;
    GameB4080SearchActor *actor;
    s8 iterations;
    s8 moved;
    GameB4080SearchEntry copy;
    s32 again;
    f32 inverse;
    s32 i;
    GameB4080SearchEntry *entries;
    s8 order[16];
    s32 j;
    s32 sorted;
    s8 swap;
    s8 index;
    f32 score;
    f32 scores[13];

    iterations = 0;
    entries = D_800872A0;
    if (entries != NULL) {
        entry = &entries[arg0];
        actor = &((GameB4080SearchActor *)&D_800CC2D0)[entry->actor31];
        actorX = actor->field14;
        actorZ = actor->field1C;
        D_800D2390 = 0;
        if (entry->mode30 == 0) {
            entry->value0 = 0.5f;
        } else {
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): startX holds the clamped
            // step here, then the X coordinate on the path. 0x15087444 mul.s writes the step to $f20, a call-saved
            // register, although no call follows before its last use, so it shares a variable that lives across calls.
            // The ROM does not show which one; a separate local scores 65, and sharing startZ or scale scores 35.
            startX = (entry->value4 - entry->value0) * 0.125f;
            if (startX > 0.06f) {
                startX = 0.06f;
            }
            if (startX < -0.06f) {
                startX = -0.06f;
            }
            entry->value0 += startX;
        }
        previous = 10000.0f;
        scale = 0.75f;
        moved = 1;
        do {
            again = 0;
            if (moved != 0) {
                func_15088F30(entry, xs, ys, zs);
                dx = xs[2] - xs[1];
                dz = zs[2] - zs[1];
                length = sqrtf(dx * dx + dz * dz);
            }
            startX = func_150498A4(xs, 0, entry->phase8, &dx);
            startZ = func_150498A4(zs, 0, entry->phase8, &dz);
            inverse = -1.0f / sqrtf(dx * dx + dz * dz);
            dx *= inverse;
            dz *= inverse;
            entry->directionC = dx;
            entry->direction10 = dz;
            plane = -(startX * dx + startZ * dz);
            distance = dx * actorX + dz * actorZ + plane;
            if (distance < -50.0f || distance > 50.0f) {
                magnitude = distance;
                if (distance < 0.0f) {
                    magnitude = -distance;
                }
                if (magnitude > previous) {
                    scale *= 0.5f;
                }
                previous = magnitude;
                again = 1;
                step = distance * scale / length;
                if (step < -0.5f) {
                    step = -0.5f;
                }
                if (step > 0.5f) {
                    step = 0.5f;
                }
                moved = func_15088A08(entry, -step);
            }
            iterations++;
            if (iterations >= 11) {
                again = 0;
            }
        } while (again != 0);
        func_15042D78(0x80);
        entry->frames32 = entry->frames33;
        entry->frames33 = D_800BE9E4;
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): magnitude holds the absolute
        // distance in the loop, then the travelled distance here. 0x15087700 sub.s writes $f12, the register of the
        // loop value; a separate local scores 548, or 10 with scores[] one entry shorter, which keeps the frame size.
        magnitude = (actor->field2C * dx + dz * actor->field34 + plane) - distance;
        entry->speed14 = magnitude * 4.0f / entry->frames32;
        if (entry->mode30 != 0) {
            func_10023A10(entry, &copy, sizeof(copy));
            func_15088A08(&copy, 2.0f * arg2);
            func_15088F30(&copy, xs, ys, zs);
            D_800D239C = func_150497E0(xs, 0, copy.phase8);
            D_800D23A0 = func_150497E0(ys, 0, copy.phase8);
            D_800D23A4 = func_150497E0(zs, 0, copy.phase8);
            if (arg0 < D_800D2398) {
                f32 angle;

                if (arg1 == 0) {
                    angle = D_800CC310 * 0.01745;
                    D_800D239C = func_15047D60(angle) * 300.0f + actor->field14;
                    D_800D23A0 = actor->field18;
                    D_800D23A4 = func_15047C00(angle) * 300.0f + actor->field1C;
                }
                D_800D2104[actor->unk_13F][1].x = D_800D239C;
                D_800D2104[actor->unk_13F][1].y = D_800D23A0;
                D_800D2104[actor->unk_13F][1].z = D_800D23A4;
                actor->field44 = arg1;
                if (D_800D2390 == 1) {
                    actor->field20 = 75.0f;
                } else if (D_800D2390 == 2) {
                    actor->field20 = 55.0f;
                } else if (D_800D2390 == 3) {
                    actor->field20 = 65.0f;
                }
                actor->unk_21E = 0;
            }
        } else {
            entry->value0 = 0.0f;
            func_15088F30(entry, xs, ys, zs);
            startX = func_150497E0(xs, 0, entry->phase8);
            startZ = func_150497E0(zs, 0, entry->phase8);
            entry->value0 = 1.0f;
            func_15088F30(entry, xs, ys, zs);
            dx = func_150497E0(xs, 0, entry->phase8) - startX;
            dz = func_150497E0(zs, 0, entry->phase8) - startZ;
            distance = sqrtf(dx * dx + dz * dz);
            if (distance > 1.0f) {
                // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): distance holds the plane
                // distance in the loop, the segment length above, then its reciprocal. 0x15087A00 div.s writes $f18, the
                // register of the loop distance; a separate local for the length and reciprocal scores 3464.
                distance = 1.0f / distance;
                dx *= distance;
                dz *= distance;
                entry->value0 = ((dx * actorX + dz * actorZ) - (dx * startX + dz * startZ)) * distance;
            } else {
                entry->value0 = 0.0f;
            }
        }
        entry->count48 = arg1;
        D_800D23A9 = 1;
        if (entry->mode30 == 0 && entry->count48 > 0 && !(D_800D18A0 & (1 << entry->actor31))) {
            entry->time1C += D_800BE9E4;
        }
        if (entry->mode30 >= 2 && actor->unk_31C->unk_84 == 0) {
            func_1508802C((u8 *)entry, (u8 *)actor, 0xD);
        }
        if (arg0 == 0) {
            for (i = 0; i < D_800D2398; i++) {
                order[i] = i;
                scores[i] = D_800872A0[i].height24 + D_800872A0[i].phase8;
                if (D_800872A0[i].lap2A != 0x7F) {
                    scores[i] += 30000.0f - D_800872A0[i].lap2A * 1000.0f;
                }
                index = D_800872A0[i].actor31;
                if (D_800D18A0 & (1 << index)) {
                    scores[i] -= 10000.0f;
                }
            }
            do {
                sorted = 1;
                for (i = 0; i < D_800D2398 - 1; i++) {
                    j = i + 1;
                    if (scores[i] < scores[j]) {
                        score = scores[i];
                        swap = order[i];
                        // RULE-EXCEPTION: statement layout (maintainer ruling 2026-12-22, MATCH-PENDING): the two element copies
                        // share a line. The ROM only shows the order of the addu instructions at 0x15087C00 ($v1) and 0x15087C04
                        // ($v0); on separate lines they change places (score 30).
                        order[i] = order[j]; scores[i] = scores[j];
                        sorted = 0;
                        scores[j] = score;
                        order[j] = swap;
                    }
                }
            } while (sorted == 0);
            for (i = 0; i < D_800D2398; i++) {
                D_800872A0[order[i]].rank29 = i + 1;
            }
        }
    }
}
void func_150891E8(void *, void *);
void func_150896EC(void *, void *, s32);
extern s8 D_800D2398;
extern s8 D_800D23A9;
extern u8 D_800CC2D0;

void func_15087CC0(void) {
    s32 var_s0;
    u8 *temp_a0;
    u8 *temp_a1;

    D_800D23A9 = 0;
    if (D_800872A0 != NULL) {
        for (var_s0 = 0; var_s0 < D_800D2398; var_s0++) {
            temp_a0 = (u8 *)&D_800872A0[var_s0];
            temp_a1 = &D_800CC2D0;
            temp_a1 += *(s8 *)(temp_a0 + 0x31) * 0x32C;
            if (*(s32 *)(temp_a1 + 0x318) != 0) {
                if (*(s8 *)(temp_a0 + 0x30) >= 2) {
                    func_150891E8(temp_a0, temp_a1);
                } else if (*(u8 *)(temp_a0 + 0x48) == 0) {
                    func_150896EC(temp_a0, temp_a1, 0);
                } else if (*(s8 *)(temp_a0 + 0x49) != 0) {
                    func_150896EC(temp_a0, temp_a1, 1);
                }
            }
        }
    }
}
u8 func_150888A8(u8, u8, s8);

void func_15087DCC(s32 arg0, s32 arg1) {
    u8 *temp_v1;
    u8 temp_v0;

    if (D_800872A0 != NULL) {
        temp_v1 = (void *)&D_800872A0[arg0];
        if (arg1 != *(s8 *)((u8 *)temp_v1 + 0x2F)) {
            if (arg1 != 0) {
                temp_v0 = func_150888A8((s32) *(u8 *)((u8 *)temp_v1 + 0x2B), *(u8 *)((u8 *)temp_v1 + 0x2C), 1);
                *(s8 *)((u8 *)temp_v1 + 0x2D) = temp_v0;
                *(s8 *)((u8 *)temp_v1 + 0x2E) = func_150888A8((s32) *(u8 *)((u8 *)temp_v1 + 0x2C), temp_v0, 1);
            }
            *(s8 *)((u8 *)temp_v1 + 0x2F) = (s8) arg1;
        }
    }
}
/* Call context: func_1505A630: unique active project prototype */
u16 func_1505A630(f32, f32, s32);

void func_15087E54(s32 arg0, u8 *arg1) {
    s32 angle;
    u16 temp_t7;
    u16 temp_t9;
    u8 *temp_v0;

    if (D_800872A0 != NULL) {
        temp_v0 = (void *)&D_800872A0[arg0];
        angle = (func_1505A630(*(f32 *)((u8 *)temp_v0 + 0x10), *(f32 *)((u8 *)temp_v0 + 0xC), 0) + 0x4000);
        temp_t7 = angle;
        temp_t9 = temp_t7 - *(u16 *)((u8 *)arg1 + 0x76);
        if (temp_t9 & 0x8000) {
            if (temp_t9 < 0xDBFF) {
                *(u16 *)((u8 *)arg1 + 0x76) = (u16) (temp_t7 + 0x2400);
            }
        } else if (temp_t9 >= 0x2401) {
            *(u16 *)((u8 *)arg1 + 0x76) = (u16) (temp_t7 - 0x2400);
        }
    }
}
/* Call context: func_1505A630: unique active declaration in the allowed source */
extern s8 D_800D23A8;

void func_15087EF0(s32 arg0, u8 *arg1) {
    union { u8 *entry; s32 angle; } value;
    s32 temp_v0;

    if (D_800872A0 != NULL) {
        value.entry = (void *)&D_800872A0[arg0];
        temp_v0 = func_1505A630(*(f32 *)((u8 *)value.entry + 0x10), *(f32 *)((u8 *)value.entry + 0xC), 0);
        if (D_800D23A8 == 0) {
            if (*(f32 *)((u8 *)value.entry + 0) < 0.5f) {
                value.angle = (temp_v0 + 0x4A00) & 0xFFFF;
            } else {
                value.angle = (temp_v0 + 0x3600) & 0xFFFF;
            }
        } else {
            if (*(f32 *)value.entry >= 0.5f) {
                value.angle = (temp_v0 + 0x4A00) & 0xFFFF;
            } else {
                value.angle = (temp_v0 + 0x3600) & 0xFFFF;
            }
        }
        *(s16 *)((u8 *)arg1 + 0x76) = value.angle;
    }
}

void func_15087FC4(s32 arg0, s32 arg1) {
    u8 *entry;

    if (D_800872A0 != NULL) {
        entry = (u8 *)&D_800872A0[arg0];
        *(s8 *)(entry + 0x31) = arg1;
    }
}

void func_15087FEC(s32 arg0, s32 arg1) {
    u8 *entry;

    if (D_800872A0 != NULL) {
        entry = (u8 *)&D_800872A0[arg0];
        *(f32 *)(entry + 4) = (f32) ((f32) arg1 * 0.00390625f);
    }
}
s32 func_1507BB28(s32, s32);
extern u8 D_800CC2D0;
extern u8 D_800C3E78;
extern void *D_800D154C;
extern u16 D_800D18A0;

s32 func_1508802C(u8 *arg0, u8 *arg1, s32 arg2) {
    void *object;

    object = *(void **)(arg1 + 0x31C);
    if (*(u8 *)((u8 *)object + 0x120) != 0) {
        return 1;
    }
    if (D_800D18A0 & (1 << ((arg1 - &D_800CC2D0) / 0x32C))) {
        return 1;
    }
    *(u8 *)((u8 *)object + 0x84) = 1;
    *(s32 *)arg1 = 0xC;
    *(s8 *)(arg1 + 0x232) = arg2;
    D_800D154C = arg1;
    D_800C3E78 = *(s8 *)(arg0 + 0x31);
    *(s32 *)(arg1 + 0x218) = func_1507BB28(0, arg2);
    *(s16 *)(arg1 + 0x21C) = 0;
    *(u8 *)(arg1 + 0x125) = 0xFF;
    *(s8 *)(arg0 + 0x30) = 2;
    return 0;
}
extern s8 D_800D239A;

s32 func_150880F8(s32 arg0, s32 arg1) {
    u8 *entry;
    u8 *actor;
    s32 result;
    s8 state;

    result = 0;
    if (D_800872A0 == NULL) {
        return 0;
    }
    entry = (u8 *)&D_800872A0[arg0];
    state = *(s8 *)(entry + 0x30);
    actor = (u8 *)&D_800CC2D0 + (*(s8 *)(entry + 0x31) * 0x32C);
    if (state == 0) {
        result = func_1508802C(entry, actor, arg1);
    } else if (state == 1) {
        *(s8 *)(entry + 0x30) = 2;
        *(u8 *)(actor + 0x125) = 0xFF;
    }
    *(s8 *)(entry + 0x2A) = D_800D239A;
    D_800D239A++;
    return result;
}

s32 func_150881CC(u8 *arg0) {
    f32 *entry;

    if (D_800872A0 == NULL) {
        return 0;
    }
    entry = (f32 *)&D_800872A0[(s32) arg0];
    return (s32) (*entry * 256.0f);
}

s32 func_15088218(s32 arg0) {
    u8 *temp_a0;
    s32 temp_a2;
    s32 temp_v0;

    if (D_800872A0 == NULL) {
        return 0;
    }
    temp_a0 = (void *)&D_800872A0[arg0];
    temp_a2 = *(s16 *)((u8 *)temp_a0 + 0x24);
    temp_v0 = temp_a2 * 0x10;
    temp_v0 += (s32) (*(f32 *)((u8 *)temp_a0 + 8) * 16.0f);
    return temp_v0;
}
s32 func_15088270(s32 arg0) {
    u8 *entry;

    if (D_800872A0 == NULL) {
        return 0;
    }
    entry = (u8 *)&D_800872A0[arg0];
    return (s32) *(f32 *)(entry + 0x14);
}
s8 func_150882B0(s32 arg0) {
    u8 *entry;

    if (D_800872A0 == NULL) {
        return 0;
    }
    entry = (u8 *)&D_800872A0[arg0];
    return *(s8 *)(entry + 0x27);
}
extern s8 D_800D2398;

s32 func_150882E4(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a2;
    void *temp_v1;
    s32 var_a3;
    s32 group;

    if (D_800872A0 == NULL) {
        return 0x10;
    }
    temp_v1 = (void *)&D_800872A0[arg0];
    group = *(s8 *)((u8 *)temp_v1 + 0x29) + arg1;
    var_a3 = 0;
    if (D_800D2398 > 0) {
        var_a2 = (s32)D_800872A0;
        do {
        if ((group == *(s8 *)((u8 *)var_a2 + 0x29)) && (var_a3 != arg0)) {
            var_a0 = (s32)(*(f32 *)((u8 *)temp_v1 + 8) * 16.0f) + *(s16 *)((u8 *)temp_v1 + 0x24) * 0x10;
            var_a0 = (var_a0 - *(s16 *)((u8 *)var_a2 + 0x24) * 0x10) - (s32)(*(f32 *)((u8 *)var_a2 + 8) * 16.0f);
            if (var_a0 < 0) {
                var_a0 = -var_a0;
            }
            return ((u32)var_a0 << 8) | var_a3;
        }
        var_a3++;
        var_a2 += 0x84;
        } while (var_a3 < D_800D2398);
    }
    return 0x10;
}

extern f32 D_8009DA00;

void *func_150883B0(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3) {
    GameB4080SearchEntry *entry;
    GameB4080SearchActor *winner;
    f32 best;
    f32 baseline;
    f32 dz;
    f32 dx;
    f32 sign;
    f32 distance;
    f32 x;
    f32 z;
    s32 i;
    s8 group;
    s8 self;

    if (D_800872A0 == NULL) {
        return NULL;
    }
    entry = &D_800872A0[arg0];
    if (arg1 >= 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    // RULE-EXCEPTION: reuse, arg0 holds the own actor's address after the entry index is consumed (0x1508844C addu $a0,$t4,$t8 builds it in arg0's register); a separate actor pointer scores 20, reusing arg1 190, i 145
    arg0 = (s32)((u8 *)&D_800CC2D0 + entry->actor31 * 0x32C);
    group = entry->group2F;
    self = ((GameB4080SearchActor *)arg0)->field124 - 1;
    // RULE-EXCEPTION: reuse, x and z hold the own actor's position here and each candidate's in the loop (0x15088450/0x150884C8 lwc1 $fv1 and 0x15088454/0x150884CC lwc1 $fa0 share registers); separate candidate locals change the frame to 0x28 and score 2373
    x = ((GameB4080SearchActor *)arg0)->field14;
    z = ((GameB4080SearchActor *)arg0)->field1C;
    dx = entry->directionC * sign;
    dz = entry->direction10 * sign;
    baseline = -(dx * x + dz * z);
    winner = NULL;
    best = D_8009DA00;
    for (i = 0; i < D_800D2398; i++) {
        // RULE-EXCEPTION: reuse, entry moves from the caller's entry to each candidate (0x15088498 addu $v1,$t2,$t7 rebuilds it in the prologue entry's register); a separate candidate pointer scores 200
        entry = &D_800872A0[i];
        if (self != entry->actor31 && (group == 0 || group == entry->group2F)) {
            x = ((GameB4080SearchActor *)((u8 *)&D_800CC2D0 + entry->actor31 * 0x32C))->field14;
            z = ((GameB4080SearchActor *)((u8 *)&D_800CC2D0 + entry->actor31 * 0x32C))->field1C;
            distance = dx * x + dz * z + baseline;
            if (distance > 0.0f && distance < best) {
                best = distance;
                *arg2 = entry->value0;
                *arg3 = entry->group2F;
                winner = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + entry->actor31 * 0x32C);
            }
        }
    }
    return winner;
}
extern u8 D_800CC2D0;
extern s8 D_800D2399;

s32 func_1508855C(s32 arg0) {
    s32 index;
    s32 i;

    index = (arg0 - (s32)&D_800CC2D0) / 0x32C;
    if (D_800872A0 == NULL) {
        return -1;
    }
    if (index == 0) {
        return 0;
    }
    for (i = 1; i < D_800D2398 + D_800D2399; i++) {
        if (index == D_800872A0[i].actor31) {
            return i;
        }
    }
    return -1;
}
void func_10023A10(void *, void *, s32);

void func_150885EC(s32 arg0, s32 arg1) {
    s32 sp24;
    s32 sp20;

    if (D_800872A0 != NULL) {
        sp24 = D_800872A0[arg1].actor31;
        sp20 = D_800872A0[arg1].mode30;
        func_10023A10(&D_800872A0[arg0], &D_800872A0[arg1], 0x84);
        D_800872A0[arg1].actor31 = sp24;
        D_800872A0[arg1].mode30 = sp20;
    }
}
void func_15088824(void *);
extern s32 D_800D2394;

/* Keep slot addresses inline: a named offset local changes IDO stack layout. */
s32 func_1508868C(u8 *arg0) {
    s32 var_v1;
    s32 var_v0;

    if (D_800872A0 == NULL) {
        return -1;
    }
    var_v0 = 1;
    var_v1 = 0;
    if (D_800D2399 > 0) {
        do {
            if (!(D_800D2394 & var_v0)) {
                D_800D2394 |= var_v0;
                var_v1 += D_800D2398;
                func_15088824((void *)&D_800872A0[var_v1]);
                *(s8 *)((s32)D_800872A0 + (var_v1 * 0x84) + 0x30) = 1;
                *(s8 *)((s32)D_800872A0 + (var_v1 * 0x84) + 0x31) =
                    (s8)(((s32)arg0 - (s32)&D_800CC2D0) / 812);
                return var_v1;
            }
            var_v1++;
            var_v0 *= 2;
        } while (var_v1 < D_800D2399);
    }
    return -1;
}
s32 func_1508855C(s32);                             /* extern */
extern s32 D_800D2394;

void func_15088780(s32 arg0) {
    s32 temp_v0;

    if (D_800872A0 != NULL) {
        temp_v0 = func_1508855C(arg0);
        *(s8 *)((u8 *)((s32)D_800872A0 + (temp_v0 * 0x84)) + 0x31) = 0;
        D_800D2394 &= ~(1 << (temp_v0 - D_800D2398));
    }
}
s32 func_150887F8(void) {
    if (D_800872A0 == NULL) {
        return 0;
    }
    return *(u8 *)((u8 *)D_800872A0 + 0x46) == 0xFF;
}
void func_15088824(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0x2B) = 0;
    *(s8 *)((u8 *)arg0 + 0x2C) = 0;
    *(s8 *)((u8 *)arg0 + 0x2D) = 0;
    *(s8 *)((u8 *)arg0 + 0x2E) = 0;
    *(s8 *)((u8 *)arg0 + 0x28) = 0;
    *(s32 *)((u8 *)arg0 + 0x1C) = 0;
    *(s32 *)((u8 *)arg0 + 0x18) = 0;
    *(s32 *)((u8 *)arg0 + 0x20) = -1;
    *(s8 *)((u8 *)arg0 + 0x2F) = 0;
    *(f32 *)((u8 *)arg0 + 8) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0) = 0.5f;
    *(f32 *)((u8 *)arg0 + 4) = 0.5f;
    *(s16 *)((u8 *)arg0 + 0x24) = 0;
    *(s8 *)((u8 *)arg0 + 0x26) = 0;
    *(s8 *)((u8 *)arg0 + 0x27) = 0;
    *(s8 *)((u8 *)arg0 + 0x31) = 0;
    *(f32 *)((u8 *)arg0 + 0xC) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x14) = 0.0f;
    *(s8 *)((u8 *)arg0 + 0x33) = 2;
    *(s8 *)((u8 *)arg0 + 0x30) = 0;
    *(s8 *)((u8 *)arg0 + 0x2A) = 0x7F;
    *(s8 *)((u8 *)arg0 + 0x49) = 0;
    *(f32 *)((u8 *)arg0 + 0x10) = 1.0f;
}

u8 func_150888A8(u8 arg0, u8 arg1, s8 arg2) {
    u8 best;
    u8 alternate;
    s32 wanted;
    s32 i;
    GameB4080PathNode *node;
    GameB4080PathNode *other;

    best = 0xFF;
    alternate = 0xFF;
    if (arg2 != 0) {
        wanted = 1;
    } else {
        wanted = 2;
    }
    node = (GameB4080PathNode *)(D_800D2350 + arg1 * 0x10);
    for (i = 0; i < 5; i++) {
        if (node->links[i] != 0xFF && node->links[i] != arg0) {
            other = &((GameB4080PathNode *)D_800D2350)[node->links[i]];
            if (other->type == 0) {
                if (wanted != other->unk_0F) {
                    if (best == 0xFF || other->unk_0F != 0) {
                        best = node->links[i];
                    }
                } else {
                    alternate = node->links[i];
                }
            }
        }
    }
    if (best == 0xFF) {
        best = alternate;
    }
    return best;
}
typedef struct GameB4080ProgressEntry {
    u8 pad0[8];
    f32 phase;
    u8 padC[0xC];
    s32 previousTime;
    s32 elapsed;
    s32 lastTime;
    s16 steps;
    s8 length;
    s8 lap;
    s8 bestLap;
    u8 pad29[2];
    u8 previousNode, node, nextNode, followingNode;
    s8 group;
    s8 computer;
    s8 actor;
} GameB4080ProgressEntry;

extern u8 D_800BE616;
extern s8 D_800D2390, D_800E0BE7;
extern s16 D_800E0C10[];
extern s32 D_800E0C18[];

s32 func_15088A08(void *arg0, f32 arg1) {
    GameB4080ProgressEntry *entry = arg0;
    f32 phase;
    s16 *best;
    s32 duration;
    s32 elapsed;
    s32 oldBest;
    s32 laps;
    s32 actor;
    s32 currentLap;
    s32 changed;
    s32 total;
    s32 kind;
    s32 alternateKind;

    changed = 0;
    entry->phase += arg1;
    phase = entry->phase;
    if (phase < 0.0f) {
        entry->phase = phase + 1.0f;
        entry->followingNode = entry->nextNode;
        entry->nextNode = entry->node;
        entry->node = entry->previousNode;
        entry->previousNode = func_150888A8(entry->nextNode, entry->node, entry->group);
        changed = -1;
    } else if (phase >= 1.0f) {
        entry->phase = phase - 1.0f;
        entry->previousNode = entry->node;
        entry->node = entry->nextNode;
        entry->nextNode = entry->followingNode;
        entry->followingNode = func_150888A8(entry->node, entry->nextNode, entry->group);
        changed = 1;
        if (D_800D23A8 == 0) {
            kind = ((u8 (*)[0x10])D_800D2350)[entry->node][0xF];
            if (kind == 5) {
                D_800D2390 = 1;
                kind = ((u8 (*)[0x10])D_800D2350)[entry->node][0xF];
            }
            if (kind == 6) {
                D_800D2390 = 2;
            }
        } else {
            alternateKind = ((u8 (*)[0x10])D_800D2350)[entry->node][0xF];
            if (alternateKind == 7) {
                D_800D2390 = 1;
                alternateKind = ((u8 (*)[0x10])D_800D2350)[entry->node][0xF];
            }
            if (alternateKind == 8) {
                D_800D2390 = 2;
                alternateKind = ((u8 (*)[0x10])D_800D2350)[entry->node][0xF];
            }
            if (alternateKind == 9) {
                D_800D2390 = 3;
            }
        }
    }
    if (changed != 0) {
        laps = D_800E0BE7;
        entry->steps += changed;
        actor = entry->actor;
        entry->lap = entry->steps / entry->length;
        if ((D_800BE616 != 0) && (laps < entry->lap)) {
            entry->lap = laps + 1;
        }
        currentLap = entry->lap;
        if (entry->bestLap < currentLap) {
            entry->bestLap = currentLap;
            if ((actor < D_8008FD90) && (entry->computer == 0)) {
                elapsed = entry->elapsed;
                if (elapsed > 0) {
                    currentLap = entry->bestLap;
                    if (laps >= currentLap) {
                        best = &D_800E0C10[actor];
                        duration = elapsed - entry->previousTime;
                        if (duration >= 0x7D01) {
                            duration = 0x7D00;
                        }
                        oldBest = *best;
                        if ((oldBest <= 0) || (duration < oldBest)) {
                            *best = duration;
                        }
                        entry->lastTime = duration;
                    }
                    currentLap = entry->bestLap;
                    if (laps == currentLap) {
                        total = entry->elapsed;
                        if (total >= 0x57E41) {
                            total = 0x57E40;
                        }
                        D_800E0C18[actor] = total;
                    }
                }
            }
            currentLap = entry->bestLap;
            if (laps == currentLap) {
                entry->previousTime = -entry->elapsed;
            } else if (currentLap < laps) {
                entry->previousTime = entry->elapsed;
            }
        }
    }
    return changed;
}

s32 func_15088A08(void *, f32);
void func_15088F30(GameB4080SearchEntry *, f32 *, f32 *, f32 *);
f32 func_150497E0(f32 *, s32, f32);
f32 func_150498A4(f32 *, s32, f32, f32 *);
f32 func_15144BC8(f32);
extern f32 D_8009DA04;

void func_15088D58(GameB4080SearchActor *arg0) {
    GameB4080SearchEntry *entry;
    f32 angle;
    f32 x_derivative;
    f32 z_derivative;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    s32 rotation;
    s32 index;
    s32 i;
    s32 link;
    s32 again;
    u8 *target;
    u8 *cursor;
    int tmp1;
    tmp1 = 0xFF;

    index = func_1508855C((s32)arg0);
    if (index >= 0) {
        entry = &D_800872A0[index];
        entry->value0 = 0.5f;
        entry->value4 = 0.5f;
        entry->phase8 = 0.5f;
        do {
            again = 0;
            i = 0;
            cursor = D_800D2350 + entry->nodes2B[1] * 0x10;
            do {
                link = cursor[9];
                i++;
                if (tmp1 != link) {
                    target = D_800D2350 + link * 0x10;
                    if (target[0xE] == 4) {
                        again = target[0xF];
                    }
                }
                cursor++;
            } while (i != 5);
            if (again != 0) {
                func_15088A08(entry, 1.0f);
            }
        } while (again != 0);
        entry->phase8 = 0.0f;
        func_15088F30(entry, xs, ys, zs);
        arg0->field14 = func_150498A4(xs, 0, entry->phase8, &x_derivative);
        arg0->field18 = func_150497E0(ys, 0, entry->phase8);
        arg0->field1C = func_150498A4(zs, 0, entry->phase8, &z_derivative);
        angle = func_15144BC8((f32)(func_1505A630(entry->direction10, entry->directionC, 0) + 0x8000) * 0.005493164f);
        arg0->angle40 = angle;
        rotation = (s32)(short)(s32)(angle * D_8009DA04) - 0x4000;
        arg0->rotation7A = rotation;
        arg0->rotation78 = rotation;
        arg0->rotation76 = rotation;
    }
}

void func_15088F30(GameB4080SearchEntry *entry, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 x_delta;
    f32 z_delta;
    s32 j;
    s32 i;
    GameB4080PathNode *node;
    GameB4080PathNode *target;

    for (i = 0; i != 4; i++) {
        if (entry->nodes2B[i] != 0xFF) {
            node = &((GameB4080PathNode *)D_800D2350)[entry->nodes2B[i]];
            target = node;
            for (j = 0; j < 5; j++) {
                if ((node->links[j] != 0xFF) && (((GameB4080PathNode *)D_800D2350)[node->links[j]].type == 4)) {
                    target = &((GameB4080PathNode *)D_800D2350)[node->links[j]];
                    j = 5;
                }
            }
            x_delta = (f32) (target->pos[0] - node->pos[0]);
            z_delta = (f32) (target->pos[2] - node->pos[2]);
            arg1[i] = (x_delta * entry->value0) + (f32) node->pos[0];
            arg2[i] = (f32) node->pos[1];
            arg3[i] = (z_delta * entry->value0) + (f32) node->pos[2];
        } else {
            arg1[i] = (f32) (i << 6);
            arg2[i] = 0.0f;
            arg3[i] = 0.0f;
        }
    }
}
u8 func_1508907C(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    GameB4080PathNode *entry;
    GameB4080PathNode *neighbor;
    u8 fallback;
    s32 i;

    fallback = 0xFF;
    if (arg0 >= D_80087290) {
        return 0xFF;
    }
    // RULE-EXCEPTION: operand order, index first as in the reference 0x150890E4 addu $v0,$t7,$t0 (shifted index + base); (GameB4080PathNode *)D_800D2350 + arg0 scores 10 (addu $v0,$t0,$t7)
    entry = arg0 + (GameB4080PathNode *)D_800D2350;
    for (i = 0; i < 5; i++) {
        if (entry->links[i] != 0xFF && entry->links[i] != arg2) {
            neighbor = &((GameB4080PathNode *)D_800D2350)[entry->links[i]];
            if (neighbor->type == arg1 || arg1 == 0xFF) {
                if (neighbor->unk_0F == arg3) {
                    return entry->links[i];
                }
                fallback = entry->links[i];
            }
        }
    }
    return fallback;
}
typedef struct {
    s32 field0;
    s32 field4;
    u8 pad8[4];
    f32 fieldC;
    s32 field10;
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 field2C;
    f32 field30;
    f32 field34;
} GameB4080RailPacket;

typedef struct {
    u8 pad0[0x30];
    s8 state;
    u8 pad31[3];
    f32 phase;
    f32 x;
    f32 y;
    f32 z;
    u8 nodes[4];
    u8 field48;
    s8 active;
    u8 node;
    u8 nextNode;
    GameB4080RailPacket packet;
} GameB4080RailEntry;

typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x20];
    f32 angle;
    u8 pad44[0x2D4];
    u8 *field_318;
} GameB4080RailActor;

u8 func_1508907C(u8, u8, u8, u8);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_1512D560(void *, s32, void *);
extern f32 D_8009DA0C;
extern f32 D_8009DA10;
extern s32 D_800BE9E4;

typedef struct {
    u8 pad0[0x19C];
    f32 field_19C;
    f32 field_1A0;
    f32 field_1A4;
    f32 field_1A8;
} GameB4080RailModel;

extern f32 D_8009DA08;
extern u16 D_8008FDBC;

void func_150891E8(void *arg0, void *arg1) {
    s32 i;
    s32 j;
    GameB4080PathNode *node;
    GameB4080RailPacket *packet;
    f32 dx;
    f32 dz;
    f32 nextDistance;
    f32 dy;
    s32 to;
    f32 distance;
    u8 from;
    GameB4080PathNode *nextNode;
    u8 previous;
    u8 first;
    u8 current;
    u8 team;
    s32 next;
    GameB4080RailModel *model;

    if (((GameB4080RailActor *)arg1)->field_318 == NULL) {
        return;
    }
    if (D_8008FDBC & 0x40) {
        team = 1;
    } else {
        team = 0;
    }
    model = (GameB4080RailModel *)((GameB4080RailActor *)arg1)->field_318;
    if (((GameB4080RailEntry *)arg0)->state == 2) {
        for (i = 0; i < D_80087290; i++) {
            node = (GameB4080PathNode *)(D_800D2350 + i * 0x10);
            if (node->type == 5 && node->unk_0F == 2) {
                ((GameB4080RailEntry *)arg0)->node = i;
                ((GameB4080RailEntry *)arg0)->nextNode = i;
                for (j = 0; j < 5; j++) {
                    if (node->links[j] != 0xFF) {
                        nextNode = &((GameB4080PathNode *)D_800D2350)[node->links[j]];
                        // The ROM unrolls this five-link loop by four. IDO sizes the body by
                        // operation count, and `== 0` / `!= 0` here make it too large for that.
                        if ((!D_800D23A8 && nextNode->unk_0F == 3) || (D_800D23A8 && nextNode->unk_0F != 3)) {
                            ((GameB4080RailEntry *)arg0)->nextNode = node->links[j];
                        }
                    }
                }
                i = D_80087290;
            }
        }
        current = ((GameB4080RailEntry *)arg0)->nextNode;
        distance = D_8009DA08;
        previous = ((GameB4080RailEntry *)arg0)->node;
        first = current;
        do {
            // RULE-EXCEPTION: operand order, the ROM has the scaled index in $t6 (0x15089460) and the
            // base in $t7 (0x1508945C); &((GameB4080PathNode *)D_800D2350)[current] swaps them.
            node = current + (GameB4080PathNode *)D_800D2350;
            next = func_1508907C(current, 0xFF, previous, team);
            previous = current;
            current = next;
            dx = ((GameB4080RailActor *)arg1)->x - node->pos[0];
            dz = ((GameB4080RailActor *)arg1)->z - node->pos[2];
            nextDistance = dx * dx + dz * dz;
            if (nextDistance < distance) {
                distance = nextDistance;
                ((GameB4080RailEntry *)arg0)->node = previous;
                ((GameB4080RailEntry *)arg0)->nextNode = next;
            }
        } while (current != first);
        func_1512D560(((GameB4080RailActor *)arg1)->field_318, 5, NULL);
        ((GameB4080RailEntry *)arg0)->state = 3;
    }
    node = (GameB4080PathNode *)(D_800D2350 + ((GameB4080RailEntry *)arg0)->node * 0x10);
    nextNode = (GameB4080PathNode *)(D_800D2350 + ((GameB4080RailEntry *)arg0)->nextNode * 0x10);
    dx = ((GameB4080RailActor *)arg1)->x - nextNode->pos[0];
    dz = ((GameB4080RailActor *)arg1)->z - nextNode->pos[2];
    nextDistance = dx * dx + dz * dz;
    dx = ((GameB4080RailActor *)arg1)->x - node->pos[0];
    dz = ((GameB4080RailActor *)arg1)->z - node->pos[2];
    distance = dx * dx + dz * dz;
    if (nextDistance < distance) {
        to = ((GameB4080RailEntry *)arg0)->nextNode;
        from = ((GameB4080RailEntry *)arg0)->node;
        ((GameB4080RailEntry *)arg0)->node = to;
        ((GameB4080RailEntry *)arg0)->nextNode = func_1508907C(to, 0xFF, from, team);
        node = nextNode;
        distance = nextDistance;
        dx = ((GameB4080RailActor *)arg1)->x - node->pos[0];
        dz = ((GameB4080RailActor *)arg1)->z - node->pos[2];
    }
    packet = &((GameB4080RailEntry *)arg0)->packet;
    dy = ((GameB4080RailActor *)arg1)->y - node->pos[1];
    distance = sqrtf(dy * dy + distance);
    dx /= distance;
    dy /= distance;
    dz /= distance;
    if (distance > 1000.0f) {
        distance = 1000.0f;
    }
    packet->field0 = 0;
    packet->x1 = ((GameB4080RailActor *)arg1)->x;
    packet->y1 = ((GameB4080RailActor *)arg1)->y;
    packet->z1 = ((GameB4080RailActor *)arg1)->z;
    packet->x0 = ((GameB4080RailActor *)arg1)->x - dx * distance;
    packet->y0 = ((GameB4080RailActor *)arg1)->y - dy * distance;
    packet->z0 = ((GameB4080RailActor *)arg1)->z - dz * distance;
    packet->field4 = 0;
    packet->field30 = 30.0f;
    packet->field34 = 30.0f;
    packet->field2C = 0.0f;
    func_1512D560(((GameB4080RailActor *)arg1)->field_318, 7, packet);
    model->field_19C = 30.0f;
    model->field_1A4 = 30.0f;
    model->field_1A0 = 30.0f;
    model->field_1A8 = 30.0f;
}

void func_150896EC(void *arg0, void *arg1, s32 arg2) {
    u8 *model;
    s32 i;
    s32 valid;
    f32 angle;
    u8 next;
    u8 *p;
    GameB4080RailPacket *packet = &((GameB4080RailEntry *)arg0)->packet;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    f32 xs2[4];
    f32 ys2[4];
    f32 zs2[4];

    if (((GameB4080RailActor *)arg1)->field_318 == NULL) {
        return;
    }
    model = ((GameB4080RailActor *)arg1)->field_318;
    if (arg2 != 0) {
        packet->field10 = 0x78;
        packet->fieldC = D_8009DA0C;
        func_1512D560(((GameB4080RailActor *)arg1)->field_318, 0xA, packet);
        func_1512D560(((GameB4080RailActor *)arg1)->field_318, 6, (void *)model[0x23D]);
        ((GameB4080RailEntry *)arg0)->active = 0;
        return;
    }
    if (((GameB4080RailEntry *)arg0)->active == 0) {
        next = D_800D23A8 + 1;
        for (i = 0; i < D_80087290; i++) {
            p = D_800D2350 + i * 0x10;
            if (p[0xE] == 6 && next == p[0xF]) {
                ((GameB4080RailEntry *)arg0)->nodes[0] = i;
                i = D_80087290;
            }
        }
        ((GameB4080RailEntry *)arg0)->nodes[1] = func_1508907C(((GameB4080RailEntry *)arg0)->nodes[0], 6, 0xFF, 0);
        ((GameB4080RailEntry *)arg0)->nodes[2] = func_1508907C(((GameB4080RailEntry *)arg0)->nodes[1], 6, ((GameB4080RailEntry *)arg0)->nodes[0], 0);
        ((GameB4080RailEntry *)arg0)->nodes[3] = func_1508907C(((GameB4080RailEntry *)arg0)->nodes[2], 6, ((GameB4080RailEntry *)arg0)->nodes[1], 0);
        ((GameB4080RailEntry *)arg0)->x = ((GameB4080RailActor *)arg1)->x;
        ((GameB4080RailEntry *)arg0)->y = ((GameB4080RailActor *)arg1)->y;
        ((GameB4080RailEntry *)arg0)->z = ((GameB4080RailActor *)arg1)->z;
        ((GameB4080RailEntry *)arg0)->phase = 0.0f;
        func_1512D560(((GameB4080RailActor *)arg1)->field_318, 5, (void *)model[0x23D]);
        ((GameB4080RailEntry *)arg0)->active = 1;
    }
    ((GameB4080RailEntry *)arg0)->phase += D_8009DA10 * D_800BE9E4;
    if (((GameB4080RailEntry *)arg0)->phase >= 1.0f) {
        if (((GameB4080RailEntry *)arg0)->nodes[2] == 0xFF) {
            ((GameB4080RailEntry *)arg0)->phase = 1.0f;
        } else {
            ((GameB4080RailEntry *)arg0)->phase -= 1.0f;
            ((GameB4080RailEntry *)arg0)->nodes[0] = ((GameB4080RailEntry *)arg0)->nodes[1];
            ((GameB4080RailEntry *)arg0)->nodes[1] = ((GameB4080RailEntry *)arg0)->nodes[2];
            ((GameB4080RailEntry *)arg0)->nodes[2] = ((GameB4080RailEntry *)arg0)->nodes[3];
            ((GameB4080RailEntry *)arg0)->nodes[3] = func_1508907C(((GameB4080RailEntry *)arg0)->nodes[2], 6, ((GameB4080RailEntry *)arg0)->nodes[1], 0);
        }
    }
    valid = 0;
    for (i = 0; i < 4; i++) {
        if (((GameB4080RailEntry *)arg0)->nodes[i] != 0xFF) {
            func_15086CBC(((GameB4080RailEntry *)arg0)->nodes[i], &xs[i], &ys[i], &zs[i]);
            valid = 1;
            func_15086CBC(func_1508907C(((GameB4080RailEntry *)arg0)->nodes[i], 4, 0xFF, 0), &xs2[i], &ys2[i], &zs2[i]);
        } else if (valid == 1) {
            valid = 0;
            angle = ((GameB4080RailActor *)arg1)->angle * 0.01745;
            xs[i] = ((GameB4080RailEntry *)arg0)->x - func_15047D60(angle) * 500.0f;
            ys[i] = ((GameB4080RailEntry *)arg0)->y + 180.0f;
            zs[i] = ((GameB4080RailEntry *)arg0)->z - func_15047C00(angle) * 500.0f;
            xs2[i] = ((GameB4080RailEntry *)arg0)->x;
            ys2[i] = ((GameB4080RailEntry *)arg0)->y + 120.0f;
            zs2[i] = ((GameB4080RailEntry *)arg0)->z;
        } else {
            xs[i] = xs[i - 1] + (xs[i - 1] - xs[i - 2]);
            ys[i] = ys[i - 1] + (ys[i - 1] - ys[i - 2]);
            zs[i] = zs[i - 1] + (zs[i - 1] - zs[i - 2]);
            xs2[i] = xs2[i - 1] + (xs2[i - 1] - xs2[i - 2]);
            ys2[i] = ys2[i - 1] + (ys2[i - 1] - ys2[i - 2]);
            zs2[i] = zs2[i - 1] + (zs2[i - 1] - zs2[i - 2]);
        }
    }
    angle = ((GameB4080RailEntry *)arg0)->phase;
    packet->x0 = func_150497E0(xs, 0, angle);
    packet->y0 = func_150497E0(ys, 0, angle);
    packet->z0 = func_150497E0(zs, 0, angle);
    packet->x1 = func_150497E0(xs2, 0, angle);
    packet->y1 = func_150497E0(ys2, 0, angle);
    packet->z1 = func_150497E0(zs2, 0, angle);
    packet->field0 = 0;
    packet->field4 = 0;
    packet->field30 = 30.0f;
    packet->field34 = 30.0f;
    packet->field2C = 0.0f;
    func_1512D560(((GameB4080RailActor *)arg1)->field_318, 7, packet);
}
typedef struct {
    f32 radiusSq;
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} GameB4080Entry;

typedef struct {
    u8 unk_00[4];
    s32 unk_04;
    u8 unk_08[8];
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C[16];
    s32 unk_5C[16];
    s32 unk_9C[16];
    u8 unk_DC[0x40];
    s32 unk_11C[16];
    s32 unk_15C[16];
    s32 unk_19C[16];
    u8 unk_1DC[0x40];
    s32 unk_21C[16];
    s32 unk_25C[16];
    s32 unk_29C[16];
    u8 unk_2DC[0x40];
    s32 unk_31C[16];
    s32 unk_35C[16];
    s32 unk_39C[16];
    s32 unk_3DC[16];
    s32 unk_41C[16];
    s32 unk_45C[16];
    s32 unk_49C[16];
    s32 unk_4DC[16];
    s32 unk_51C[16];
    s32 unk_55C[16];
    s32 unk_59C[16];
    s32 unk_5DC[256];
    s32 unk_9DC[256];
    s32 unk_DDC[16];
    u8 unk_E1C[0x48];
    s32 unk_E64[16];
    s32 unk_EA4;
    s32 unk_EA8;
    s32 unk_EAC;
    s32 unk_EB0[16];
    s32 unk_EF0[32];
    s32 unk_F70[32];
    s32 unk_FF0[32];
    s32 unk_1070[32];
    s32 unk_10F0[32];
    s32 unk_1170;
    s32 unk_1174[32];
    s32 unk_11F4[32];
    s32 unk_1274[32];
    s32 unk_12F4[32];
    s32 unk_1374[32];
    s32 unk_13F4[32];
    s32 unk_1474[32];
    s32 unk_14F4[32];
    s32 unk_1574[16];
    u8 unk_15B4[0x100];
    f32 unk_16B4;
    f32 unk_16B8;
    s16 unk_16BC;
    u8 unk_16BE[2];
    s32 unk_16C0[16];
    u8 unk_1700[4];
    s8 unk_1704;
    s8 unk_1705[16];
    s8 unk_1715[16];
    s8 unk_1725[16];
    s8 unk_1735[16];
    s8 count;
    u8 pad1746[2];
    GameB4080Entry entries[8];
    f32 unk_17A8[16];
    f32 unk_17E8[16];
    f32 unk_1828[16];
    f32 unk_1868[16];
} GameB4080Table;

extern GameB4080Table *D_800D23B0;

void func_15089BB0(void) {
    D_800D23B0 = 0;
}
void *func_1509B570(s32);
void func_1508BC20(void);
extern s8 D_800E0BD0;
extern s32 D_800D2E48;

s32 func_15089BC0(void) {
    f32 *scales;
    s32 i;
    s32 id;
    void *resource;

    id = D_800D2E48;
    resource = func_1509B570(id);
    if (resource == NULL) return 0;
    switch (id) {
    case 0xB9:
        D_800D23B0 = resource;
        break;
    case 0xB8:
        D_800D23B0 = resource;
        break;
    case 0xBB:
        D_800D23B0 = resource;
        break;
    case 0xBA:
        D_800D23B0 = resource;
        break;
    case 0xB7:
        D_800D23B0 = resource;
        break;
    case 0xBD:
        D_800D23B0 = resource;
        break;
    case 0xBE:
        D_800D23B0 = resource;
        break;
    default:
        D_800D23B0 = 0;
        return 0;
    }
    func_1508BC20();
    *(s8 *)((u8 *)D_800D23B0 + 0x1700) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1701) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1703) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1702) = 0;
    *(s8 *)((u8 *)D_800D23B0 + 0x1704) = 0;
    *(s16 *)((u8 *)D_800D23B0 + 0x16BC) = id;
    *(f32 *)((u8 *)D_800D23B0 + 0x16B8) = D_800872B0[D_800E0BD0];
    *(s8 *)((u8 *)D_800D23B0 + 0x1745) = 0;
    scales = D_800872F8;
    for (i = 0; i < 16; i++) {
        *(s32 *)((u8 *)D_800D23B0 + i * 4 + 0x16C0) = 0;
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x1868) = scales[D_800E0BD0];
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x17A8) = 0.0f;
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x17E8) = 0.0f;
        *(f32 *)((u8 *)D_800D23B0 + i * 4 + 0x1828) = 0.0f;
    }
    *(s32 *)((u8 *)D_800D23B0 + 0xC) = D_800872F0[D_800E0BD0];
    return 0;
}

f32 func_15047D60(f32);

s32 func_15089F9C(s32 arg0) {
    s32 *cursor;
    s32 mask;
    s32 count;
    s32 index;
    s32 result;
    s32 bit;
    f32 minimum;
    f32 maximum;
    f32 best;
    f32 distance;
    f32 value;
    GameB4080SearchActor *other;
    GameB4080SearchActor *actor;
    f32 dx;
    f32 dz;

    cursor = (s32 *)((u8 *)D_800D23B0 + 0xE64);
    mask = *(s32 *)((u8 *)D_800D23B0 + 0x14);
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    if (*(s32 *)((u8 *)D_800D23B0 + arg0 * 4 + 0x15C) == 0) {
        minimum = 750.0f;
        maximum = 3500.0f;
    } else {
        minimum = 1500.0f;
        maximum = 8000.0f;
    }
    best = -1000000.0f;
    result = -1;
    for (index = 0; index < count; index++) {
        bit = 1 << index;
        if (cursor[index] != 3 && (mask & bit) &&
            (*(s32 *)((u8 *)D_800D23B0 + arg0 * 4 + 0x16C0) & (bit << 16))) {
            other = (GameB4080SearchActor *)(&D_800CC2D0 + index * 0x32C);
            if (other != NULL) {
                actor = (GameB4080SearchActor *)(&D_800CC2D0 + arg0 * 0x32C);
                dx = actor->field14 - other->field14;
                dz = actor->field1C - other->field1C;
                distance = sqrtf(dx * dx + dz * dz);
            } else {
                distance = 32000.0f;
            }
            if (maximum < distance) {
                distance = maximum;
            }
            if (distance < minimum) {
                distance = minimum;
            }
            value = func_15047D60((distance - minimum) * (6.2831855f / (maximum - minimum)) + -1.5707964f) + 1.0f;
            if (best < value) {
                best = value;
                result = index;
            }
        }
    }
    return result;
}
s32 func_150859AC(s16, s16);

s32 func_1508A1BC(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 raw;
    s32 n;
    s32 dist;
    s32 mine;
    s32 idx;
    s32 flags;
    s32 best;
    s32 *active;
    s32 *cursor;
    s32 *teams;
    s32 count;
    s32 mask;
    s32 row;
    s32 *states;
    s32 *links;
    s32 *costs;
    f32 dx;
    struct127 *other;
    struct127 *me;

    cursor = D_800D23B0->unk_E64;
    mask = D_800D23B0->unk_14;
    count = D_800D23B0->unk_10;
    states = D_800D23B0->unk_15C;
    active = D_800D23B0->unk_39C;
    teams = D_800D23B0->unk_9C;
    links = D_800D23B0->unk_5DC;
    costs = D_800D23B0->unk_9DC;
    D_800D23B0->unk_1704++;
    if (D_800D23B0->unk_1704 == D_800D23B0->unk_10) {
        D_800D23B0->unk_1704 = 0;
    }
    idx = D_800D23B0->unk_1704;
    row = idx << 4;
    if (!((1 << idx) & mask)) {
        i = 0;
        while (i < 16) {
            links[row + i] = -1;
            i++;
        }
        return 0;
    }
    n = 0;
    best = 32000;
    mine = cursor[idx];
    flags = D_800D23B0->unk_16C0[idx];
    me = &((struct127 *)&D_800CC2D0)[idx];
    for (i = 0; i < count; i++) {
        if (active[i] > 0 && mine != cursor[i]) {
            other = &((struct127 *)&D_800CC2D0)[i];
            // RULE-EXCEPTION: always-true test on &array[i], asm 1508A344 beqz $v1 tests the element address
            if (other != NULL) {
                dx = me->x_position - other->x_position;
                dist = sqrtf(dx * dx + (me->z_position - other->z_position) * (me->z_position - other->z_position));
            } else {
                dist = 32000;
            }
            raw = dist;
            if (teams[idx] != teams[i]) {
                dist += 500;
            }
            if ((0x10000 << i) & flags) {
                if (dist > 3000 && other->unk65 != 0) {
                    dist = -1;
                }
            } else {
                if (i >= D_8008FD90) {
                    dist *= 2;
                }
                if (D_800D23B0->unk_16BC != 0xB8 && (states[i] == 2 || states[i] == 3)) {
                    dist = -1;
                }
            }
            if (D_800D23B0->unk_16BC == 0xB7) {
                if (dist == -1) {
                    dist = raw;
                }
                if (other->unk13C != 0) {
                    if (i >= D_8008FD90) {
                        dist *= 2;
                    }
                    dist = dist / (func_150859AC(i, 6) + 2);
                }
            }
            if (i < D_8008FD90 && dist != -1) {
                dist = dist * D_800D23B0->unk_16B8;
            }
            if (dist >= 0) {
                j = 0;
                while (j < n && costs[row + j] < dist) {
                    j++;
                }
                for (k = n; k > j; k--) {
                    links[row + k] = links[row + k - 1];
                    costs[row + k] = costs[row + k - 1];
                }
                links[row + j] = i;
                n++;
                costs[row + j] = dist;
            }
            if (raw < best) {
                best = raw;
            }
        }
    }
    i = n;
    while (i < 16) {
        links[row + i] = -1;
        i++;
    }
    // RULE-EXCEPTION: always-true test on inline array unk_51C, asm 1508A6C0 beqz $t6 tests its address
    if (D_800D23B0->unk_51C) {
        D_800D23B0->unk_51C[idx] = best;
    }
    return 0;
}
s32 func_1508DAEC(s32, s32);
void func_1508EBF8(s32, s32);
void func_1508EC5C(s32, s32);
void func_1508B3F8(void);
s32 func_1508CAD8(s32, s32, s32, s32, s32, s32);
f32 func_150ADA68(void);
extern u8 D_800E0BB8[];
extern s32 D_80082FA0;
s32 func_1508A6FC(void) {
    s32 i;
    s32 bit;
    GameB4080SearchActor *actor;
    s32 team;
    s32 added;
    s32 node;
    s32 state;
    s32 result;
    s32 trigger;
    s32 previous;
    s32 hit;
    s32 slot;
    s32 activeMask;
    s32 seenMask;
    s32 count;
    s32 *resets;
    s32 *teams;
    s32 *flags35C;
    s32 *targets;
    s32 *links;
    s32 *modes;
    s32 *timers21C;
    s32 *timers29C;
    s32 *timers25C;
    s32 *timers41C;
    s32 *inputs;
    s32 *zones;
    s32 *teamCounts;
    s32 *timers1574;
    u8 idle;
    s32 half;
    s32 index;

    result = 0;
    activeMask = D_800D23B0->unk_14;
    seenMask = D_800D23B0->unk_18;
    count = D_800D23B0->unk_10;
    teams = D_800D23B0->unk_E64;
    flags35C = D_800D23B0->unk_35C;
    targets = D_800D23B0->unk_31C;
    modes = D_800D23B0->unk_19C;
    timers21C = D_800D23B0->unk_21C;
    timers29C = D_800D23B0->unk_29C;
    timers25C = D_800D23B0->unk_25C;
    timers41C = D_800D23B0->unk_41C;
    inputs = D_800D23B0->unk_3DC;
    teamCounts = D_800D23B0->unk_DDC;
    timers1574 = D_800D23B0->unk_1574;
    resets = D_800D23B0->unk_1C;
    links = D_800D23B0->unk_39C;
    zones = D_800D23B0->unk_9C;
    for (i = 0; i < count; i++) {
        bit = 1 << i;
        resets[i] = 0;
        added = 0;
        if (!(activeMask & bit)) {
            if (!(seenMask & bit)) {
                added = 1;
            }
            seenMask |= bit;
        }
        if ((activeMask & bit) || added) {
            actor = &((GameB4080SearchActor *)&D_800CC2D0)[i];
            team = teams[i];
            if (team != 0 && D_800D23B0->unk_16BC == 0xB9) {
                actor->unk_1E4 = 1;
            }
            previous = timers29C[i];
            // RULE-EXCEPTION: compiler-deleted, dead store; without a non-constant def uopt hoists `trigger = 0` to the targets-block head, trigger lives across calls in $s5 instead of $a2 (ref 1508AD14 or $a2,$zero,$zero) (score 415); other dead non-constant stores also score 0
            trigger = previous;
            timers21C[i] += D_800BE9E4;
            timers29C[i] += D_800BE9E4;
            timers25C[i] -= D_800BE9E4;
            if (timers25C[i] <= 0) {
                timers25C[i] = 0;
            }
            timers41C[i] -= D_800BE9E4;
            if (timers41C[i] <= 0) {
                timers41C[i] = 0;
            }
            timers1574[i] -= D_800BE9E4;
            if (timers1574[i] < 0) {
                timers1574[i] = 0;
            }
            if (modes[i] == 3 && (timers25C[i] & 0x1F) >= 0x1D) {
                func_1508EC5C(i, 0x8000);
            }
            inputs[i] = D_800E0BB8[i];
            D_800E0BB8[i] &= 0x7F;
            // RULE-EXCEPTION: always-true test on inline array unk_4DC, asm 1508A9DC beq $t1,$at (-0x4DC) tests its address
            if (D_800D23B0->unk_4DC != NULL) {
                D_800D23B0->unk_4DC[i] = actor->unk_31C->unk_19A;
            }
            links[i] = func_150859AC(i, 4);
            zones[i] = func_15085DA8(actor->field18);
            if (links[i] == 0 || added != 0 || actor->unk_2FD != 0) {
                if (flags35C[i] == 0) {
                    node = actor->unk_20F;
                    if (node != 0xFF) {
                        D_800D23B0->unk_59C[i] = node;
                    } else {
                        D_800D23B0->unk_59C[i] = -1;
                    }
                    flags35C[i] = 1;
                    timers25C[i] = 0;
                    modes[i] = 0;
                    D_800D23B0->unk_5C[i] = 1;
                    D_800D23B0->unk_11C[i] = -1;
                    teamCounts[team]--;
                    slot = inputs[i] & 0x7F;
                    if (slot < count && team != teams[slot]) {
                        teamCounts[teams[slot]]++;
                    }
                    if (D_800D23B0->unk_16BC != 0xB9) {
                        D_800D23B0->unk_FF0[i] = 0;
                        func_1508DAEC(i, 1);
                    }
                    result |= bit;
                }
            } else {
                flags35C[i] = 0;
            }
            idle = 1;
            if (targets[i] != 0 && D_800D23B0->unk_16BC != 0xB8) {
                s32 limit;

                limit = 0;
                // RULE-EXCEPTION: goto, the skip adds uopt blocks so &timers21C[i] gets $s7 and &flags35C[i] $s6 (ref 1508A8A0 addu $s7,$t8,$s0); the plain if scores 75 with the two swapped
                if (modes[i] == 1 || timers21C[i] >= 0x1E) {
                    goto targeted;
                }
                state = actor->unk_232;
                actor->unk_222 = targets[i] - 2;
                if (state != 4 && state != 5) {
                    func_1508EBF8(i, 4);
                }
                if (state == 4) {
                    timers21C[i] = 0;
                }
                if (state == 5) {
                    timers21C[i] = 0x1E;
                    D_800D23B0->unk_1868[i] = D_800872F8[D_800E0BD0];
                    D_800D23B0->unk_17A8[i] = func_150ADA68() * 50.0f + actor->field14;
                    D_800D23B0->unk_17E8[i] = actor->field18 + 40.0f;
                    D_800D23B0->unk_1828[i] = func_150ADA68() * 50.0f + actor->field1C;
                    if (targets[i] - 2 >= 2) {
                        GameB4080SearchActor *other;

                        other = &((GameB4080SearchActor *)&D_800CC2D0)[targets[i] - 2];
                        D_800D23B0->unk_17A8[i] += (other->field14 - actor->field14) * 0.5f;
                        D_800D23B0->unk_1828[i] += (other->field1C - actor->field1C) * 0.5f;
                    }
                }
            targeted:
                idle = 0;
                trigger = 0;
                if (D_800872D0[D_800E0BD0] < timers29C[i]) {
                    timers29C[i] = 0;
                    previous = -1;
                }
                if (timers29C[i] >= 0 && previous < 0) {
                    trigger = 1;
                }
                if (D_800872C4[D_800E0BD0] != -1 && timers21C[i] >= D_800872C4[D_800E0BD0]) {
                    limit = 1;
                }
                D_800D23B0->unk_1725[i] += (D_800D23B0->unk_1705[i] - D_800D23B0->unk_1725[i]) >> 2;
                D_800D23B0->unk_1735[i] += (D_800D23B0->unk_1715[i] - D_800D23B0->unk_1735[i]) >> 2;
                if (func_1508CAD8(i, targets[i] - 2, trigger, limit, D_800D23B0->unk_1725[i], D_800D23B0->unk_1735[i]) != 0 &&
                    modes[i] != 1) {
                    timers21C[i] = 0;
                }
                if (timers29C[i] == 0) {
                    D_800D23B0->unk_1705[i] = 0;
                    D_800D23B0->unk_1715[i] = 0;
                    if (D_800872E8[D_800E0BD0] < (s32)(func_150ADA68() * 100.0f)) {
                        if (func_150ADA68() > 0.5f) {
                            D_800D23B0->unk_1705[i] = -50;
                        } else {
                            D_800D23B0->unk_1705[i] = 50;
                        }
                        if (func_150ADA68() > 0.5f) {
                            D_800D23B0->unk_1715[i] = 50;
                        } else {
                            D_800D23B0->unk_1715[i] = 0;
                        }
                    }
                }
            }
            if (idle && D_800D23B0->unk_16BC != 0xB8) {
                timers29C[i] = -D_800872E0[D_800E0BD0];
            }
            hit = actor->unk_22C & 0x200;
            actor->unk_22C &= ~0x200;
            if (hit || (inputs[i] & 0x80)) {
                modes[i] = 0;
                resets[i] = 1;
            }
            if (actor->unk_31C->unk_1AC != 0) {
                timers25C[i] = 20;
            }
        } else {
            links[i] = 0;
            zones[i] = -1;
        }
    }
    D_800D23B0->unk_18 = seenMask;
    if (D_800BE9E4 != 0) {
        D_800D23B0->unk_16B4 = D_800BE9E4;
    } else {
        D_800D23B0->unk_16B4 = 1.0f;
    }
    // RULE-EXCEPTION: always-true test on inline array unk_55C, asm 1508B00C beql $t1,$at (-0x55C) tests its address
    if (D_800D23B0->unk_55C != NULL) {
        func_1508B3F8();
    }
    if (D_800D23B0->unk_16BC == 0xB9) {
        half = (s32)(D_800BE628->right - D_800BE628->left) >> 1;
        func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
        for (index = 0; index <= D_80082FA0; index++) {
            GameB4080SearchActor *entry = &((GameB4080SearchActor *)&D_800CC2D0)[index];

            if (entry->unk_128 == 0) {
                func_15042D94((s32)(D_800BE628[index].left + half), (s32)(D_800BE628[index].top + 6.0f), 1, (u8 *)"%d",
                              timers1574[index] / 60);
            }
        }
    }
    return result;
}
extern s8 D_8008FD90;
extern s32 D_8008FDD4;

s16 func_1508B194(s32 arg0) {
    s32 offset;

    if (arg0 >= D_8008FD90) {
        return 0;
    }
    offset = arg0 * 0xC;
    return *(s16 *)((u8 *)(D_8008FDD4 + offset) + 0x70);
}
extern s8 D_8008FD90;
extern s32 D_8008FDD4;

void func_1508B1D4(s32 arg0) {
    if (arg0 < D_8008FD90) {
        *(s16 *)((u8 *)(D_8008FDD4 + (arg0 * 0xC)) + 0x70) = 0;
    }
}
void func_1508B20C(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 i;

    if (D_800D23B0 != NULL) {
        if (D_800D23B0->count < 8) {
            i = D_800D23B0->count++;
            D_800D23B0->entries[i].x = arg0;
            D_800D23B0->entries[i].y = arg1;
            D_800D23B0->entries[i].z = arg2;
            D_800D23B0->entries[i].radiusSq = arg3 * arg3;
        }
    }
}
typedef struct GameB4080FloodState {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 radiusSq;
    /* 0x0C */ f32 distSq[8];
    /* 0x2C */ s16 count;
    /* 0x2E */ u8 nodes[8];
    /* 0x36 */ u8 visited[0x20];
} GameB4080FloodState;

void func_1508B2A8(u8 arg0, GameB4080FloodState *state) {
    GameB4080PathNode *node;
    s32 i;
    u8 link;
    f32 dx;
    f32 dz;

    state->visited[arg0 >> 3] |= 1 << (arg0 & 3);
    node = (GameB4080PathNode *)(D_800D2350 + arg0 * 0x10);
    dx = (f32)node->pos[0] - state->x;
    dz = (f32)node->pos[2] - state->z;
    // RULE-EXCEPTION: reused local dz, the reference sums into dz's register (1508B34C add.s $fv1, $ft0, $ft1)
    dz = dx * dx + dz * dz;
    if (state->radiusSq < dz) {
        if (state->count < 8) {
            state->nodes[state->count] = arg0;
            state->distSq[state->count] = dz;
            state->count++;
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (node->links[i] != 0xFF) {
                link = node->links[i];
                if (!(state->visited[link >> 3] & (1 << (link & 3)))) {
                    func_1508B2A8(node->links[i], state);
                }
            }
        }
    }
}
extern s8 D_8008FD8C;
s32 func_15085DF8(f32 x, f32 y, f32 z, s8 room, s8 group);
void func_100226F0(void *, s32);

void func_1508B3F8(void) {
    s32 i;
    s32 actorIndex;
    s32 j;
    u8 closest;
    u8 searched;
    s32 group;
    s32 node;
    s32 *nodes;
    GameB4080PathNode *point;
    GameB4080SearchActor *actor;
    f32 best;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dz;
    GameB4080FloodState search;
    GameB4080Entry *entries;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xa4 that no instruction touches; without this local the frame is 0x138 not 0x140 (score 229)
    f32 dy;

    nodes = D_800D23B0->unk_55C;
    entries = D_800D23B0->entries;
    for (i = 0; i < D_8008FD8C; i++) {
        if (nodes[i] != -1) {
            nodes[i] = -2;
        }
    }
    for (i = 0; i < D_800D23B0->count; i++) {
        searched = 0;
        search.radiusSq = entries[i].radiusSq;
        x = entries[i].x;
        y = entries[i].y;
        z = entries[i].z;
        for (actorIndex = D_8008FD90; actorIndex < D_8008FD8C; actorIndex++) {
            actor = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + actorIndex * 0x32C);
            dy = actor->field18 - y;
            if (dy < 200.0f && dy > -100.0f) {
                dx = actor->field14 - x;
                dz = actor->field1C - z;
                if (dx * dx + dz * dz < search.radiusSq + 100.0f) {
                    best = 100000000.0f;
                    closest = 0xFF;
                    if (searched == 0) {
                        search.count = 0;
                        group = func_15085DA8(y);
                        node = func_15085DF8(x, y, z, 0, group);
                        searched = 1;
                        if (node != -1) {
                            search.x = x;
                            search.z = z;
                            search.count = 0;
                            func_100226F0(search.visited, 0x20);
                            func_1508B2A8(node, &search);
                        }
                    }
                    for (j = 0; j < search.count; j++) {
                        point = &((GameB4080PathNode *)D_800D2350)[search.nodes[j]];
                        // RULE-EXCEPTION: reuse, dx/dz also hold the node deltas; separate nx/nz locals grow the frame to 0x148 (0x1508B3F8 addiu sp,sp,-320 becomes -328, score 489)
                        dx = point->pos[0] - actor->field14;
                        dz = point->pos[2] - actor->field1C;
                        // RULE-EXCEPTION: reuse, dz holds the squared distance as in sibling func_1508B2A8; a separate distSq local grows the frame to 0x150 (score 13890)
                        dz = dx * dx + dz * dz;
                        if (dz < search.distSq[j] && dz < best) {
                            closest = search.nodes[j];
                            best = dz;
                        }
                    }
                    if (closest != 0xFF) {
                        // RULE-EXCEPTION: value-neutral cast, (u32)closest keeps the index in $v1 (0x1508B89C sll v1,s4,0x2); without it, (s32) or << 4 the index moves to $a0 (score 30)
                        point = (GameB4080PathNode *)(D_800D2350 + (u32)closest * 0x10);
                        if (nodes[actorIndex] != -2) {
                            D_800D23B0->unk_5C[actorIndex] = 1;
                        }
                        nodes[actorIndex] = point->unk_06[1];
                    }
                }
            }
        }
    }
    for (i = 0; i < D_8008FD8C; i++) {
        if (nodes[i] < 0) {
            nodes[i] = -1;
        }
    }
    D_800D23B0->count = 0;
}
s32 func_1508C5B8(s32, s32);

s32 func_1508B9BC(void) {
    s32 mode;
    s32 count;
    s32 *targets;
    u8 *weights;
    s32 winner;
    s32 minimum;
    s32 index;
    s32 cost;
    f32 distance;
    s32 current;
    s32 end;
    s32 *active;
    s32 *neighbors;
    s32 *costs;
    s32 cursor;
    f32 value;

    mode = 1;
    count = *(s32 *)((u8 *)D_800D23B0 + 0x10);
    current = *(s32 *)((u8 *)D_800D23B0 + 4);
    active = (s32 *)((u8 *)D_800D23B0 + 0x39C);
    neighbors = (s32 *)((u8 *)D_800D23B0 + 0x5DC);
    costs = (s32 *)((u8 *)D_800D23B0 + 0x9DC);
    targets = (s32 *)((u8 *)D_800D23B0 + 0x11C);
    if (count >= 9) {
        mode = 4;
    }
    func_1508C5B8(0, mode);
    func_1508A1BC();
    weights = (u8 *)D_800D23B0 + current * 16 + 0x15B4;
    winner = -1;
    minimum = 10000000;
    index = 0;
    if (count > 0) {
        do {
            if (active[index] > 0) {
                cost = -1;
                if (index != current) {
                    cursor = index * 16;
                    end = cursor + 16;
                    while (cursor < end && neighbors[cursor] != -1) {
                        if (neighbors[cursor] == current) {
                            cost = costs[cursor];
                            cursor = end;
                        } else {
                            cursor++;
                        }
                    }
                    if (cost != -1) {
                        value = (f32)(u32)weights[index] * 0.003921569f;
                        if (index == targets[current]) {
                            value *= 0.8f;
                        }
                        cost = (s32)((f32)cost * value);
                        if (cost < minimum) {
                            minimum = cost;
                            winner = index;
                        }
                    }
                }
            }
            index++;
        } while (index != count);
    }
    *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x49C) = winner;
    if (winner != -1) {
        f32 dx;
        f32 dz;
        GameB4080SearchActor *actor;
        GameB4080SearchActor *other;

        actor = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + current * 0x32C);
        other = (GameB4080SearchActor *)((u8 *)&D_800CC2D0 + winner * 0x32C);
        dx = actor->field14 - other->field14;
        dz = actor->field1C - other->field1C;
        distance = sqrtf(dx * dx + dz * dz);
        *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x45C) = (s32)distance;
    } else {
        *(s32 *)((u8 *)D_800D23B0 + current * 4 + 0x45C) = minimum;
    }
    return 0;
}

f32 func_150ADA68(void);
extern s8 D_8008FD8C;

void func_1508BC20(void) {
    s32 row;
    s32 count;
    s32 index;
    s32 direction;
    s32 brightness;
    f32 scale;
    s32 baseStep;
    s32 step;
    u8 *output;
    s32 i;
    s8 used[16];

    count = D_8008FD8C;
    scale = count;
    output = D_800D23B0->unk_15B4;
    // RULE-EXCEPTION: reuse, i holds the halved count before the loops (0x1508BC5C sra $v0,$s3,1); a separate local grows the frame 0x88 -> 0x90 and scores 1532
    i = count >> 1;
    if (i < 2) {
        i = 2;
    }
    baseStep = 0xAA / i;
    for (row = 0; row < count; row++) {
        // RULE-EXCEPTION: layout, the clear loop and its body share a line; split, sb zero,-4($v0) leaves 0x1508BCE0 for the delay slot at 0x1508BCF0 (scores 20)
        for (i = 0; i < 16; i++) used[i] = 0;
        direction = -1;
        brightness = 0x55;
        step = baseStep;
        index = func_150ADA68() * scale;
        if (func_150ADA68() > 0.5f) {
            direction = 1;
        }
        while (used[index] != 0) {
            index += direction;
            if (index < 0) {
                index = count - 1;
            }
            if (index >= count) {
                index = 0;
            }
        }
        used[index] = 1;
        for (i = 0; i < count; i++) {
            if (brightness < 0x100) {
                output[index] = brightness;
            } else {
                output[index] = 0xFF;
            }
            index++;
            if (index >= count) {
                index = 0;
            }
            brightness += step;
            if (brightness >= 0x100) {
                step = -step;
            }
        }
        output += 0x10;
    }
}

s32 func_1508BF14(void) {
    s32 player;
    s32 count;
    s32 pass;
    s32 team;
    s32 *teams;
    s32 *table;
    s32 *weights;
    s32 i;
    s32 j;
    s8 counters[16];
    s32 k;
    s32 weight;
    s32 end;
    s32 *modes;
    s32 *flags;
    s32 *outValue;
    s32 *outIndex;
    s32 best;
    s32 bestIndex;

    player = D_800D23B0->unk_04;
    count = D_800D23B0->unk_10;
    modes = D_800D23B0->unk_15C;
    flags = D_800D23B0->unk_39C;
    teams = D_800D23B0->unk_E64;
    outValue = D_800D23B0->unk_45C;
    outIndex = D_800D23B0->unk_49C;
    team = teams[player];
    table = D_800D23B0->unk_5DC;
    weights = D_800D23B0->unk_9DC;
    i = 0;
    while (i < count) {
        counters[i++] = 0;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < count; i++) {
            // RULE-EXCEPTION: reuse, k holds the mode flag before the row scan (0x1508C004 or a0,zero,zero / 0x1508C018 li a0,1 share the scan index's $a0); a separate flag local scores 289 (frame 0xb0 -> 0xb8); reusing end/weight instead scores 160/125
            k = 0;
            if (modes[i] == 2 || modes[i] == 3) {
                k = 1;
            }
            if ((k && pass == 0) || (!k && pass != 0)) {
                if (team == teams[i]) {
                    bestIndex = -1;
                    best = 10000000;
                    for (j = 0; j < count; j++) {
                        if (flags[j] > 0 && team != teams[j]) {
                            weight = -1;
                            k = j * 16;
                            end = k + 16;
                            while (k < end && table[k] != -1) {
                                if (i == table[k]) {
                                    weight = weights[k];
                                    k = end;
                                } else {
                                    k++;
                                }
                            }
                            if (weight != -1) {
                                weight <<= counters[j];
                                if (weight < best) {
                                    best = weight;
                                    bestIndex = j;
                                }
                            }
                        }
                    }
                    counters[bestIndex]++;
                    outValue[i] = best;
                    outIndex[i] = bestIndex;
                }
            }
        }
    }
    return 0;
}
s32 func_1508C194(s32 arg0) {
    return 0;
}
typedef struct GameB4080SightInner {
    u8 pad0[0x75];
    u8 kind75;
    u8 pad76[0xE];
    u8 flag84;
    u8 pad85[0x8F];
    s16 height114;
} GameB4080SightInner;

typedef struct GameB4080SightActor {
    s32 type;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x184];
    s16 pointX;
    s16 pointY;
    s16 pointZ;
    u8 pad1AA[0x172];
    GameB4080SightInner *inner;
} GameB4080SightActor;

void *func_1505EEF4(s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_15086D94(f32, f32, f32, f32, f32);

void func_1508C1A4(s32 arg0, s32 arg1) {
    s32 blocked;
    s32 seen;
    GameB4080SightActor *from;
    GameB4080SightActor *to;
    s32 fromFlag;
    s32 toFlag;
    GameB4080SightInner *fromInner;
    f32 distance;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 hitDistance;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;

    seen = 0;
    blocked = 0;
    from = func_1505EEF4(arg0 & 0xFFFF0FFF);
    to = func_1505EEF4(arg1 & 0xFFFF0FFF);
    if (from != NULL && to != NULL) {
        x0 = from->x;
        z0 = from->z;
        fromInner = from->inner;
        fromFlag = fromInner->flag84;
        if (fromFlag) {
            y0 = from->y + fromInner->height114 * 0.75f;
            if ((fromInner->kind75 & 0x7F) == 9) {
                y0 -= 50.0f;
            }
        } else if (from->type == 0x1F) {
            y0 = from->y + 80.0f;
        } else if (to->inner->flag84 && D_800872C4[D_800E0BD0] != -1) {
            x0 = from->pointX;
            y0 = from->pointY;
            z0 = from->pointZ;
        } else {
            y0 = from->y + 40.0f;
        }
        x1 = to->x;
        z1 = to->z;
        toFlag = to->inner->flag84;
        if (toFlag) {
            y1 = to->y + to->inner->height114 * 0.75f;
            if ((to->inner->kind75 & 0x7F) == 9) {
                y1 -= 50.0f;
            }
        } else if (to->type == 0x1F) {
            y1 = to->y + 80.0f;
        } else if (fromFlag && D_800872C4[D_800E0BD0] != -1) {
            x1 = to->pointX;
            y1 = to->pointY;
            z1 = to->pointZ;
        } else {
            y1 = to->y + 40.0f;
        }
        distance = sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0) +
                         (z1 - z0) * (z1 - z0));
        if (func_150AC9C0(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0, NULL, NULL, &hitX,
                          &hitY, &hitZ, &hitDistance, NULL, NULL, 0.0f) == 0) {
            blocked = 1;
        } else if (distance < hitDistance) {
            blocked = 1;
        }
        seen = blocked;
        if (blocked && func_15086D94(x0, y0, z0, x1 - x0, z1 - z0) > 0.0f) {
            blocked = 0;
        }
    }
    if (blocked) {
        *(s32 *)((u8 *)D_800D23B0 + arg0 * 4 + 0x16C0) |= 1 << arg1;
        *(s32 *)((u8 *)D_800D23B0 + arg1 * 4 + 0x16C0) |= 1 << arg0;
    }
    if (seen) {
        *(s32 *)((u8 *)D_800D23B0 + arg0 * 4 + 0x16C0) |= 0x10000 << arg1;
        *(s32 *)((u8 *)D_800D23B0 + arg1 * 4 + 0x16C0) |= 0x10000 << arg0;
    }
}
s32 func_1508C5B8(s32 arg0, s32 arg1) {
    u8 a;
    u8 b;
    u8 team;
    s32 i;
    s32 j;
    s32 m;
    f32 ox;
    f32 oz;
    f32 dx;
    f32 dz;
    s32 count;
    s32 other;
    s32 bits;
    s8 best[4];
    f32 dist[4];
    s32 *ids;

    a = D_800D23B0->unk_1700[0];
    b = D_800D23B0->unk_1700[1];
    ids = D_800D23B0->unk_E64;
    if (arg1 != 0) {
        for (i = 0; i < D_8008FD90; i++) {
            ox = ((GameB4080SearchActor *)&D_800CC2D0)[i].field14;
            // The reference copies the 0x14 load for both (0x1508C664/0x1508C668 mov.s).
            oz = ((GameB4080SearchActor *)&D_800CC2D0)[i].field14;
            for (j = 0; j < 3; j++) {
                best[j] = -1;
                dist[j] = 900000000.0f;
            }
            for (j = D_8008FD90; j < D_8008FD8C; j++) {
                if (ids[i] != ids[j] && !(D_800D23B0->unk_16C0[i] & (0x10001 << j))) {
                    dx = ox - ((GameB4080SearchActor *)&D_800CC2D0)[i].field14;
                    dz = oz - ((GameB4080SearchActor *)&D_800CC2D0)[i].field1C;
                    if (i == D_800D23B0->unk_11C[j]) {
                        dx *= 0.5f;
                        dz *= 0.5f;
                    }
                    // RULE-EXCEPTION: reuse, dx holds the squared distance (0x1508C724 add.s $fv1 sums into dx's register); a separate local grows the frame to 0xD0 and scores 1101
                    dx = dx * dx + dz * dz;
                    m = 2;
                    while (m >= 0 && dx < dist[m]) {
                        dist[m + 1] = dist[m];
                        best[m + 1] = best[m];
                        best[m] = j;
                        dist[m] = dx;
                        m--;
                    }
                }
            }
            for (j = 0; j < 3; j++) {
                if (best[j] != -1) {
                    other = best[j];
                    D_800D23B0->unk_16C0[i] &= ~(0x10001 << other);
                    D_800D23B0->unk_16C0[other] &= ~(0x10001 << i);
                    func_1508C1A4(i, other);
                }
            }
        }
    }
    while (arg1 != 0) {
        team = ((GameB4080SearchActor *)&D_800CC2D0)[a].unk_128;
        count = 0;
        do {
            b++;
            if (b >= D_8008FD8C) {
                a++;
                if (a >= D_8008FD8C - 1) {
                    a = 0;
                }
                team = ((GameB4080SearchActor *)&D_800CC2D0)[a].unk_128;
                b = a + 1;
            }
            D_800D23B0->unk_16C0[a] &= ~(0x10001 << b);
            D_800D23B0->unk_16C0[b] &= ~(0x10001 << a);
            bits = (1 << a) | (1 << b);
            count++;
        } while (count < 64 && ((D_800D18A0 & bits) ||
                                team == ((GameB4080SearchActor *)&D_800CC2D0)[b].unk_128));
        func_1508C1A4(a, b);
        arg1--;
    }
    D_800D23B0->unk_1700[0] = a;
    D_800D23B0->unk_1700[1] = b;
    return D_800D23B0->unk_16C0[arg0];
}
extern s8 D_8008FD8C;
extern u16 D_800D18A0;
extern GameB4080Table *D_800D23B0;
extern u8 D_800CC2D0;

s32 func_1508C9CC(void) {
    s8 current;
    s32 found;
    s32 scanned;
    void *actor;
    void *object;

    scanned = 0;
    found = -1;
    current = *(s8 *)((u8 *)D_800D23B0 + 0x1702);
    do {
        current += 1;
        if (current >= D_8008FD8C) {
            current = 0;
        }
        actor = (u8 *)&D_800CC2D0 + current * 0x32C;
        if (*(s32 *)actor != 0) {
            object = *(void **)((u8 *)actor + 0x31C);
            if (object != 0 && *(u8 *)((u8 *)object + 0x84) != 0 &&
                !(D_800D18A0 & (1 << current))) {
                scanned = D_8008FD8C;
                found = current;
            }
        }
        scanned += 1;
    } while (scanned < D_8008FD8C);
    *(s8 *)((u8 *)D_800D23B0 + 0x1702) = current;
    return found;
}
extern s8 D_8008FD90;

s8 func_1508CA88(void) {
    (*(s8 *)((u8 *)D_800D23B0 + 0x1703))++;
    if (*(s8 *)((u8 *)D_800D23B0 + 0x1703) >= D_8008FD90) {
        *(s8 *)((u8 *)D_800D23B0 + 0x1703) = 0;
    }
    return *(s8 *)((u8 *)D_800D23B0 + 0x1703);
}
typedef struct GameB4080CameraControl {
    u16 flags;
    s8 x;
    s8 y;
} GameB4080CameraControl;

typedef struct GameB4080CameraVehicle {
    u8 unk_00[0x1A4];
    f32 pitch;
    f32 scaledPitch;
    u8 unk_1AC[0x1C0];
    GameB4080CameraControl *control;
} GameB4080CameraVehicle;

typedef struct GameB4080CameraLink {
    u8 unk_00[0x78];
    u8 kind;
    u8 unk_79[0xC];
    s8 stickX;
    s8 stickY;
    u8 unk_87[3];
    u16 buttons;
    s16 held;
    s8 mode;
    s8 latch;
    f32 pitch;
    u8 unk_94[0xAC];
    f32 height;
    u8 unk_144[0x28];
    f32 angles[2];
    f32 previous[2];
} GameB4080CameraLink;

typedef struct GameB4080CameraActor {
    u8 unk_00[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x20];
    f32 yaw;
    u8 unk_44[0x32];
    u16 angle;
    u8 unk_78[2];
    u16 targetAngle;
    u8 unk_7C[0x29C];
    GameB4080CameraVehicle *vehicle;
    GameB4080CameraLink *link;
    u8 unk_320[0xC];
} GameB4080CameraActor;

typedef struct GameB4080CameraTarget {
    s32 type;
    u8 unk_04[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0xC];
    f32 aimX;
    u8 unk_30[4];
    f32 aimZ;
    u8 unk_38[0x16C];
    s16 nodeX;
    s16 nodeY;
    s16 nodeZ;
} GameB4080CameraTarget;

f32 func_15047D60(f32);
void func_15048758(f32 *);
void func_150DA5EC(GameB4080CameraActor *, f32);
f32 func_15144BC8(f32);
extern s32 D_800BE9AC;
extern s8 D_800E0BD0;

s32 func_1508CAD8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    GameB4080CameraTarget *target;
    f32 amount;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 speed;
    f32 wanted;
    f32 current;
    f32 yawDiff;
    f32 pitchDiff;
    f32 tilt;
    f32 dist;
    f32 side;
    f32 yaw;
    f32 *out;
    f32 aspect;
    f32 height;
    s32 held;
    s32 headAim;
    s32 mode;
    f32 rise;
    f32 pitch;
    s32 kind;
    s32 hasVehicle;
    s32 turned;
    GameB4080CameraVehicle *vehicle;
    GameB4080CameraActor *actor;

    headAim = 1;
    turned = 0;
    actor = &((GameB4080CameraActor *)&D_800CC2D0)[arg0];
    aspect = D_800BE628->scale_y / D_800BE628->scale_x;
    if (arg1 != -1) {
        vehicle = actor->vehicle;
        if (vehicle != NULL) {
            hasVehicle = 1;
        } else {
            hasVehicle = 0;
        }
        kind = actor->link->kind;
        if (kind == 9 || kind == 0x38 || kind == 0x15) {
            hasVehicle = 0;
        }
        target = func_1505EEF4(arg1 & 0xFFFF0FFF);
        if (target == NULL) {
            return 1;
        }
        held = 0;
        mode = 0;
        if (kind == 0x24 || kind == 0x18 || kind == 0x23 || kind == 0x41) {
            held = 1;
        } else if (kind == 9) {
            mode = 1;
        } else if (kind == 0x15 || kind == 0x1B || kind == 3) {
            mode = 1;
            if (kind != 0x1B) {
                mode = 3;
            }
            headAim = 0;
        } else if (kind == 0x38) {
            mode = 2;
        }
        if (kind == 3) {
            arg3 = 0;
        }
        height = 40.0f;
        if (target->type == 0x1F) {
            arg3 = 0;
            height = 80.0f;
        }
        dx = 0.0f;
        dz = 0.0f;
        if (D_800D23B0->unk_16BC == 0xB9 || D_800E0BD0 >= 3) {
            switch (actor->link->kind) {
            case 0x18:
            case 0x41:
                amount = 0.016f;
                break;
            case 0x14:
            case 0x3F:
                amount = 0.024767801f;
                break;
            case 0x1B:
                amount = 0.016f;
                break;
            case 0x16:
                amount = 0.032f;
                break;
            default:
                amount = 0.0f;
                break;
            }
            if (amount != 0.0f) {
                dx = target->x - actor->x;
                dz = target->z - actor->z;
                dy = target->y - actor->y;
                amount = sqrtf(dx * dx + dy * dy + dz * dz) * amount / D_800D23B0->unk_16B4;
                dx = (target->x - target->aimX) * amount;
                dz = (target->z - target->aimZ) * amount;
            }
        }
        if (arg3 == 0) {
            dx = target->x + dx - D_800D23B0->unk_17A8[arg0];
            dz = target->z + dz - D_800D23B0->unk_1828[arg0];
        } else {
            dx = target->nodeX + dx - D_800D23B0->unk_17A8[arg0];
            dz = target->nodeZ + dz - D_800D23B0->unk_1828[arg0];
        }
        speed = D_800D23B0->unk_1868[arg0] * D_800BE9E4;
        if (kind == 3) {
            speed = 1.0f;
            arg5 = 0;
            arg4 = 0;
        }
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        D_800D23B0->unk_17A8[arg0] += dx * speed;
        D_800D23B0->unk_1828[arg0] += dz * speed;
        dx = D_800D23B0->unk_17A8[arg0] - actor->x;
        dz = D_800D23B0->unk_1828[arg0] - actor->z;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist < 1.0f) {
            dist = 1.0f;
        } else {
            f32 oldDx;

            if ((dist < 100.0f || kind == 3) && arg5 != 0) {
                arg5 = 0;
                if (arg4 == 0) {
                    arg4 = 50;
                }
            }
            side = arg4;
            if (kind == 9) {
                side *= 1.25f;
            }
            side /= dist;
            oldDx = dx;
            dx -= dz * side;
            dz += oldDx * side;
        }
        wanted = (u32)func_1505A630(dx, -dz, 0) * 0.005493164f;
        if (kind != 3) {
            current = actor->link->angles[0];
        } else {
            current = actor->yaw - 90.0f;
        }
        wanted = func_15144BC8(wanted);
        current = func_15144BC8(current);
        yawDiff = func_15144BC8(current - wanted);
        if (yawDiff > 180.0f) {
            // RULE-EXCEPTION: operand order, 0x1508D0AC add.s $fv1,$ft1,$fv0 adds to a loaded -360.0; `-= 360.0f` scores 2483 and `+= -360.0f` scores 10
            yawDiff = -360.0f + yawDiff;
        }
        if (yawDiff > 45.0f || yawDiff < -45.0f) {
            turned = 1;
        }
        if (arg3 == 0) {
            rise = target->y + height - arg5 - D_800D23B0->unk_17E8[arg0];
        } else {
            rise = (f32)target->nodeY - arg5 - D_800D23B0->unk_17E8[arg0];
        }
        D_800D23B0->unk_17E8[arg0] += rise * speed;
        // RULE-EXCEPTION: reuse, rise holds both height offsets (0x1508D128 and 0x1508D15C sub.s $fa1 use the argument register of 0x1508D1A8); passing the second one directly scores 1305
        rise = actor->link->height - D_800D23B0->unk_17E8[arg0];
        wanted = (u32)func_1505A630(dist, rise, 0) * 0.005493164f;
        // RULE-EXCEPTION: reuse, current holds the pitch heading here as it held the yaw heading above (0x1508D1F4 lwc1 $fa1,0x170($t6) takes the same register); a separate local scores 4322
        current = actor->link->angles[1];
        while (wanted > 180.0f) {
            wanted -= 360.0f;
        }
        while (current > 180.0f) {
            current -= 360.0f;
        }
        pitchDiff = func_15144BC8(current - wanted);
        while (pitchDiff > 180.0f) {
            pitchDiff -= 360.0f;
        }
        yaw = yawDiff * 8.0f;
        pitch = pitchDiff * 8.0f;
        if (yaw < -90.0f) {
            yaw = -90.0f;
        }
        if (yaw > 90.0f) {
            yaw = 90.0f;
        }
        if (pitch < -30.0f) {
            pitch = -30.0f;
        }
        if (pitch > 30.0f) {
            pitch = 30.0f;
        }
        // RULE-EXCEPTION: reuse, amount holds a second scaled length (0x1508D36C sqrt.s, 0x1508D370 mul.s); the frame has 29 homes, 0x9C($sp) to 0x2C($sp), and a separate local is a 30th that moves the spills at 0x24($sp) and 0x1C($sp) (scores 112 at best); reusing dy, side, rise, pitchDiff or current instead also scores 0
        amount = sqrtf(yaw * yaw + pitch * pitch) * 1.5f;
        tilt = amount - 20.0f;
        if (amount < 20.0f) {
            tilt = 0.0f;
        }
        // RULE-EXCEPTION: operand order, 0x1508D394 add.s $ft5,$ft1,$ft5 adds to a loaded -80.0; `-= 80.0f` scores 205 and `+= -80.0f` scores 10
        tilt = -80.0f + tilt;
        if (kind == 3) {
            tilt = 35.0f;
            pitch = 0.0f;
        }
        if (headAim) {
            out = &actor->link->pitch;
            actor->link->angles[0] -= yawDiff;
            actor->link->angles[1] = wanted;
            func_15048758(actor->link->angles);
            actor->link->previous[0] = actor->link->angles[0];
            actor->link->previous[1] = actor->link->angles[1];
            actor->link->stickX = 0;
            actor->link->stickY = 0;
        } else if (hasVehicle) {
            out = &vehicle->pitch;
            vehicle->control->x = yaw;
            vehicle->control->y = -pitch;
        } else {
            out = &actor->link->pitch;
            actor->link->stickX = yaw;
            actor->link->stickY = -pitch;
        }
        if (mode != 0) {
            if (kind == 0x1B) {
                if (tilt < -50.0f && (D_800D23B0->unk_16C0[arg0] & (0x10001 << arg1))) {
                    actor->link->buttons |= 0x2000;
                    actor->link->mode = 2;
                }
            } else if (kind == 3) {
                f32 rate;

                rate = (dist - 136.0f) / 664.0f;
                if (rate < 0.0f) {
                    rate = 0.0f;
                }
                rate = func_15047D60((D_800BE9AC & 0x3F) * 0.09815625f) * 0.175f + rate;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                rate = rate * 0.025690002f + 0.017241f;
                actor->link->stickY = 0;
                actor->link->stickX = 0;
                actor->angle -= (s32)(yaw * 16.0f);
                actor->targetAngle = actor->angle;
                actor->yaw = (s16)(actor->targetAngle + 0x4000) * 0.005493164f;
                func_150DA5EC(actor, rate);
            } else if (D_800D23B0->unk_29C[arg0] >= 0) {
                actor->link->buttons = 0x2000;
                if (mode == 1) {
                    actor->link->mode = 2;
                    if (D_800872D8[D_800E0BD0] < D_800D23B0->unk_29C[arg0]) {
                        actor->link->buttons &= ~0x2000;
                        actor->link->mode = 0;
                    }
                } else if (mode == 2) {
                    if (arg2 != 0) {
                        actor->link->mode = 10;
                    } else {
                        actor->link->buttons &= ~0x2000;
                    }
                } else {
                    actor->link->mode = 2;
                }
            }
        } else if (arg2 != 0) {
            if (held) {
                actor->link->held = 0;
                actor->link->buttons = 0;
            } else {
                actor->link->held = 0x2000;
                actor->link->latch = 1;
            }
        } else if (held) {
            if (vehicle != NULL) {
                vehicle->control->flags |= 0x2000;
            }
            actor->link->buttons = 0x2000;
            actor->link->mode = 2;
        }
        actor->link->buttons |= 0x10;
        actor->link->mode = 1;
        *out += (tilt - *out) * 0.125f;
        if (hasVehicle) {
            vehicle->scaledPitch = vehicle->pitch * aspect;
        }
        if (vehicle != NULL) {
            vehicle->control->flags |= 0x10;
        }
    }
    return turned;
}
typedef struct GameB4080TargetState {
    u8 pad0[0x129];
    s8 target129;
    s8 active12A;
} GameB4080TargetState;

typedef struct GameB4080TargetActor {
    u8 pad0[0x14];
    f32 x14;
    u8 pad18[4];
    f32 z1C;
    u8 pad20[0x2FC];
    GameB4080TargetState *state31C;
} GameB4080TargetActor;

void func_1508EB90(s32, s32, s32);
f32 func_150ADA68(void);
extern f32 D_8009DA8C;
extern s8 D_800E0BD0;

// RULE-EXCEPTION: falling off the end, s32 matches the game_CB3D0.c caller prototype and the reference leaves $v0 unset after 0x1508D9AC; return 0 at the end scores 610
s32 func_1508D850(s32 arg0) {
    s32 *targets;
    s32 *timers;
    s32 index;
    GameB4080TargetActor *other;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 range;
    s16 limit;
    GameB4080TargetActor *self;

    targets = D_800D23B0->unk_11C;
    timers = D_800D23B0->unk_29C;
    self = (GameB4080TargetActor *)(&D_800CC2D0 + arg0 * 0x32C);
    self->state31C->target129 = targets[arg0];
    index = targets[arg0];
    if (index < 0) {
        return 0;
    }
    other = (GameB4080TargetActor *)(&D_800CC2D0 + index * 0x32C);
    dx = other->x14 - self->x14;
    dz = other->z1C - self->z1C;
    dist = sqrtf(dx * dx + dz * dz);
    if (D_8009DA8C < dist) {
        range = 0;
    } else if (dist > 2000.0f) {
        range = 1;
    } else {
        range = 2;
    }
    // RULE-EXCEPTION: once-used copy, limit takes $v1 for lh v1 at 0x1508D950 (and lui v1 at 0x1508D888); the inline lookup scores 584 (first diff 0x1508D854 lui a3)
    limit = D_80087320[D_800E0BD0 * 3 + range];
    if (limit < timers[arg0]) {
        timers[arg0] = 0;
        if (D_800D23B0->unk_16C0[arg0] & (0x10000 << targets[arg0])) {
            func_1508EB90(arg0, 0x61, 0x2000);
        }
    }
    if (timers[arg0] == 0) {
        self->state31C->active12A = 0;
        if (D_800872E8[D_800E0BD0] < (s32)(func_150ADA68() * 100.0f)) {
            self->state31C->active12A = 1;
        }
    }
}
// RULE-EXCEPTION: falling off the end, s32 matches the game_CB3D0.c caller prototype and the reference leaves $v0 unset; void moves or $v0,$a0,$zero (0x1508DA94) into the blez delay slot (scores 290)
s32 func_1508DA1C(void) {
    s32 *first = D_800D23B0->unk_EB0;
    s32 *second = D_800D23B0->unk_F70;
    s32 *third = D_800D23B0->unk_FF0;
    s32 *fourth = D_800D23B0->unk_1070;
    s32 *fifth = D_800D23B0->unk_10F0;
    s32 *sixth = D_800D23B0->unk_12F4;
    s32 i;

    for (i = 0; i < D_800D23B0->unk_10; i++) {
        first[i] = -1;
    }
    for (i = 0; i < D_800D23B0->unk_EA4; i++) {
        second[i] = -1;
        third[i] = 0;
        fifth[i] = -1;
        fourth[i] = 1;
        sixth[i] = 0;
    }
}
s32 func_1508DAEC(s32 arg0, s32 arg1) {
    s32 *base;
    u8 *entry;
    u8 *actor;
    s32 current;
    s32 offset;
    s32 value;

    base = (s32 *)D_800D23B0;
    if (base == 0) {
        return 0;
    }
    current = (base + arg0)[0x3AC];
    if (current >= 0) {
        if (arg1 < 0) {
            return 1;
        }
        (base + arg0)[0x3AC] = -1;
        offset = current * 4;
        entry = (u8 *)D_800D23B0 + offset;
        if (!(*(s32 *)(entry + 0x11F4) & 2)) {
            *(s32 *)(entry + 0xF70) = -1;
            *(s32 *)((u8 *)D_800D23B0 + offset + 0x10F0) = -1;
            actor = &D_800CC2D0 + (arg0 * 0x32C);
            value = *(s32 *)((u8 *)D_800D23B0 + 0xEAC);
            if (arg1 == 1) {
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x12F4) = 0x12C;
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x1374) =
                    (s32)*(f32 *)(actor + 0x14);
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x13F4) =
                    (s32)(*(f32 *)(actor + 0x18) + 50.0f);
                *(s32 *)((u8 *)D_800D23B0 + offset + 0x1474) =
                    (s32)*(f32 *)(actor + 0x1C);
                value = 4;
            }
            *(s32 *)((u8 *)D_800D23B0 + offset + 0x1070) = value;
        }
    }
    return 0;
}
typedef struct GameB4080PlayerState {
    u8 pad0[0x75];
    u8 field75;
    u8 pad76[2];
    s8 field78;
    u8 pad79[0xA1];
    u8 field11A;
    u8 pad11B[0xD];
    u8 field128;
    u8 pad129[3];
    s16 field12C;
    u8 pad12E[0x6C];
    u8 field19A;
    u8 field19B;
} GameB4080PlayerState;

typedef struct GameB4080Player {
    s32 active;
    u8 type;
    u8 pad5[0x60];
    u8 owner;
    u8 pad66[0xBF];
    s8 field125;
    u8 pad126[2];
    u8 field128;
    u8 pad129[0x1F3];
    GameB4080PlayerState *state;
    u8 pad320[0xC];
} GameB4080Player;

typedef struct GameB4080Pickup {
    u8 pad0[6];
    u8 kind;
} GameB4080Pickup;

typedef struct GameB4080Marker {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x58];
    s8 field6E;
    u8 pad6F[0x11];
    s32 owner;
} GameB4080Marker;

void func_1502EA0C(GameB4080Player *, s32, s32, s32, s32, s32);
void func_1502EA50(GameB4080Player *);
void func_15030158(GameB4080Pickup *, s32);
s32 func_15033E28(GameB4080Player *, GameB4080Pickup **);
void func_15060F28(GameB4080Player *, s32);
void func_15080620(s32, s32, s32, s32);
s32 func_15083568(GameB4080Player *, s32, f32, s32);
s32 func_1508E780(s32);
void func_151027E8(GameB4080Player *);
extern s32 D_800BE9E4;

/* Per-frame multiplayer update: refreshes each player's carried-item effects, then
 * the item markers' delay, respawn and pickup timers. */
s32 func_1508DC24(void) {
    s32 target;
    s32 i;
    // prev is unsigned: with s32 the k loop below no longer reloads i on each pass (lw $t8,0x110($sp) at 0x1508E1C4; score 1840)
    u32 prev;
    s32 next;
    s32 sound;
    s32 effect;
    s32 count;
    s32 j;
    s32 item;
    f32 x;
    f32 y;
    f32 z;
    GameB4080Marker *marker;
    s32 value;
    s32 node;
    s32 *assigned;
    s32 *markers;
    s32 *owners;
    s32 *carried;
    s32 *timers;
    s32 *spawned;
    s32 *items;
    s32 *flags;
    s32 *fixed;
    s32 *delays;
    s32 *posX;
    s32 *posY;
    s32 *posZ;
    GameB4080Pickup *list[10];
    GameB4080Player *actor;
    GameB4080Player *other;
    s32 k;
    s32 n;
    static s8 D_80087340 = 0;

    assigned = D_800D23B0->unk_EB0;
    markers = D_800D23B0->unk_EF0;
    owners = D_800D23B0->unk_F70;
    carried = D_800D23B0->unk_FF0;
    timers = D_800D23B0->unk_1070;
    spawned = D_800D23B0->unk_10F0;
    items = D_800D23B0->unk_1174;
    flags = D_800D23B0->unk_11F4;
    fixed = D_800D23B0->unk_1274;
    delays = D_800D23B0->unk_12F4;
    posX = D_800D23B0->unk_1374;
    posY = D_800D23B0->unk_13F4;
    posZ = D_800D23B0->unk_1474;
    for (i = 0; i < D_800D23B0->unk_10; i++) {
        actor = &((GameB4080Player *)&D_800CC2D0)[i];
        if (D_800D23B0->unk_16BC == 0xB9 && actor->field128 != 0) {
            continue;
        }
        prev = actor->state->field75 & 0x7F;
        next = carried[i];
        if (actor->state->field19B >= 5) {
            next = 0x3A;
        } else if (actor->state->field19B > 0) {
            next = 0x26;
        }
        if (next == 0) {
            if (assigned[i] != -1) {
                next = items[assigned[i]];
            } else {
                next = D_800D23B0->unk_1170;
            }
        } else if (next == 0x457) {
            next = 0;
        }
        if (D_800D23B0->unk_16BC == 0xB8) {
            prev = actor->state->field128 & ~0x20;
        }
        if (next != prev) {
            sound = func_1508E780(prev);
            if (sound != -1) {
                sound &= ~0x1000;
                func_1508EB90(i, 0x4C, sound);
                if (sound == 0x1D) {
                    func_1508EB90(i, 0x4C, 0x1E);
                }
                actor->state->field11A = 0;
            }
            effect = func_1508E780(next);
            if (effect > 0x1000) {
                effect &= ~0x1000;
                func_1508EB90(i, 0x4B, effect);
            }
            if (D_800D23B0->unk_16BC == 0xB8) {
                if (prev == 0x80) {
                    func_1502EA50(actor);
                    actor->field125 = 0;
                }
                actor->state->field128 = next;
                if (next == 1) {
                    actor->state->field12C = 600;
                } else if (next == 0x80) {
                    actor->state->field12C = 1800;
                    func_1502EA0C(actor, 0, 0, 0xFF, 0xBF, 4);
                } else if (next == 0x10) {
                    actor->state->field12C = 3;
                }
            } else {
                func_15080620(i, 1, next, 0);
                if (next == 0 && prev != 3) {
                    actor->state->field78 = 0;
                }
                if (prev == 0x20) {
                    func_1508EB90(i, 0x45, 4);
                }
                if (next == 0x20) {
                    func_1508EB90(i, 0x45, 3);
                }
            }
        }
        if (D_80087340 == i && D_800D23B0->unk_16BC != 0xB8) {
            s32 found;

            sound = func_1508E780(next);
            found = 0;
            count = func_15033E28(actor, list);
            if (count == 0 && actor->state->field11A == 2 && sound != 0x55 && sound != 0x2E) {
                func_15083568(actor, sound, 1.0f, 0);
                if (sound == 0x1D) {
                    func_15083568(actor, 0x1E, 1.0f, 0);
                }
            }
            if (count != 0 && next != 0x20) {
                if (sound != -1) {
                    sound &= ~0x1000;
                    for (j = 0; j < count; j++) {
                        if ((list[j]->kind != 0x1E || sound != 0x1D) && sound != list[j]->kind &&
                            list[j]->kind != 0x2A && list[j]->kind != 0x22 && list[j]->kind != 0x2D &&
                            list[j]->kind != 0x72 && list[j]->kind != 0x73 && list[j]->kind != 0x76 &&
                            list[j]->kind != 0x77 && list[j]->kind != 0x78 && list[j]->kind != 7) {
                            func_15030158(list[j], 0);
                            actor->state->field11A = 0;
                        } else if (sound == list[j]->kind) {
                            found = 1;
                        }
                    }
                    if (!found && actor->state->field11A == 2 && sound != 0x55 && sound != 0x2E) {
                        func_15083568(actor, sound, 1.0f, 0);
                        if (sound == 0x1D) {
                            func_15083568(actor, 0x1E, 1.0f, 0);
                        }
                    }
                } else {
                    for (j = 0; j < count; j++) {
                        if (list[j]->kind != 0x2A && list[j]->kind != 0x22 && list[j]->kind != 0x2C &&
                            list[j]->kind != 0x64 && list[j]->kind != 0x2D && list[j]->kind != 0x72 &&
                            list[j]->kind != 0x73 && list[j]->kind != 0x76 && list[j]->kind != 0x77 &&
                            list[j]->kind != 0x78 && list[j]->kind != 7) {
                            func_15030158(list[j], 0);
                            actor->state->field11A = 0;
                        }
                    }
                }
            }
            if (sound != 0x55) {
                for (k = D_800D23B0->unk_10; k < 25; k++) {
                    other = &((GameB4080Player *)&D_800CC2D0)[k];
                    // RULE-EXCEPTION: interchangeable, split skips keep found in $s5 and actor in $s6; one && condition scores 415 (other splits also score 0)
                    if (other->active == 0) {
                        continue;
                    }
                    if (other->owner != i + 1) {
                        continue;
                    }
                    if (other->type != 0x6E) {
                        continue;
                    }
                    func_151027E8(other);
                    func_15060F28(other, 0);
                    break;
                }
            }
        }
    }
    D_80087340++;
    if (D_80087340 >= D_800D23B0->unk_10) {
        D_80087340 = 0;
    }
    for (i = 0; i < D_800D23B0->unk_EA4; i++) {
        marker = func_151149AC(markers[i]);
        if (marker == NULL) {
            continue;
        }
        if (delays[i] != 0) {
            delays[i] -= D_800BE9E4;
            if (delays[i] <= 0) {
                timers[i] = 4;
                delays[i] = 0;
            }
        }
        if (timers[i] > 0) {
            timers[i] -= D_800BE9E4;
            if (timers[i] <= 0) {
                timers[i] = 0;
                marker->field6E = 0;
                if (delays[i] != 0) {
                    marker->x = posX[i];
                    marker->y = posY[i];
                    marker->z = posZ[i];
                } else if (!(flags[i] & 4)) {
                    if (flags[i] & 1) {
                        // RULE-EXCEPTION: reuse, x holds the node count in the out-parameter's home, swc1 0xF0($sp) at 0x1508E384; a separate local scores 1422
                        x = D_800D23B0->unk_EA8;
                        do {
                            value = func_150ADA68() * 0.99999f * x;
                            for (n = 0; n < D_800D23B0->unk_EA8; n++) {
                                if (value == spawned[n]) {
                                    value = -1;
                                    n = 1000;
                                }
                            }
                        } while (value == -1);
                    } else {
                        value = fixed[i];
                    }
                    spawned[i] = value;
                    node = func_15086D48(D_800D23B0->unk_14F4[value]);
                    if (node != -1) {
                        func_15086CBC(node, &x, &y, &z);
                        marker->x = x;
                        // RULE-EXCEPTION: value-neutral cast, addiu $t9,$t8,0x3C at 0x1508E45C is an integer add; y + 60 scores 1335, (s32)y + 60 scores 710
                        marker->y = (s16)y + 60;
                        marker->z = z;
                    }
                }
            }
        } else if (timers[i] == 0) {
            target = marker->owner - 1;
            if (target != -1) {
                marker->owner = 0;
                if (items[i] == 0x8AE) {
                    ((GameB4080Player *)&D_800CC2D0)[target].state->field19A += 3;
                    if (((GameB4080Player *)&D_800CC2D0)[target].state->field19A >= 7) {
                        ((GameB4080Player *)&D_800CC2D0)[target].state->field19A = 6;
                    }
                    timers[i] = D_800D23B0->unk_EAC;
                } else {
                    func_1508DAEC(target, 0);
                    if (flags[i] & 2) {
                        timers[i] = D_800D23B0->unk_EAC;
                    } else {
                        timers[i] = -1;
                        owners[i] = target | 0x2000;
                        spawned[i] = -1;
                    }
                    delays[i] = 0;
                    assigned[target] = i;
                    D_800D23B0->unk_5C[target] = 1;
                }
                if (D_800D23B0->unk_16BC == 0xB9) {
                    ((GameB4080Player *)&D_800CC2D0)[target].state->field12C = 600;
                }
                if (D_800D23B0->unk_16BC == 0xB8) {
                    u8 current;

                    // RULE-EXCEPTION: once-used copy, current takes $a0 for lbu $a0,0x128($v0) at 0x1508E628; the direct field compare scores 60
                    // RULE-EXCEPTION: frame, item owns the untouched home at 0xF4($sp); reading items[i] directly swaps the compare operands (score 20; 178 without the local)
                    item = items[i];
                    current = ((GameB4080Player *)&D_800CC2D0)[target].state->field128;
                    if (item == current) {
                        if (item == 1) {
                            ((GameB4080Player *)&D_800CC2D0)[target].state->field12C = 600;
                        } else if (item == 0x80) {
                            ((GameB4080Player *)&D_800CC2D0)[target].state->field12C = 1800;
                        } else if (item == 0x10) {
                            ((GameB4080Player *)&D_800CC2D0)[target].state->field12C = 3;
                        }
                    }
                }
            }
        }
    }
}
/* Unreferenced by native code; three zero words. */
s32 D_80087344[] = { 0, 0, 0 };
/* Unreferenced by native code. */
u8 D_80087350[] = { 0, 2, 4, 6, 8 };
/* Read by game_DAFA0 (func_150ADAF0). */
u8 D_80087358[] = {
    1, 4, 4, 4, 4, 4, 3, 3,
    3, 4, 4, 4, 4, 4, 3, 2,
    3, 3, 4, 4, 4, 4, 4, 4,
    2, 2, 2, 2, 1, 4, 4, 0,
};
/* Unreferenced by native code; two zero words. */
s32 D_80087378[] = { 0, 0 };
u32 D_80087380 = 0;
void func_1508E6C8(void) {

}
s32 func_1508E6D0(s32 arg0) {
    switch (arg0) {
    case 0x3F:
        return 0x708;
    case 0x14:
        return 0xC80;
    case 0x22:
        return 0x1F4;
    case 0x23:
        return 0x2710;
    case 0x16:
        return 0x186A0;
    case 0x15:
        return 0x1F4;
    case 0x21:
        return 0x1F4;
    case 0x24:
        return 0x186A0;
    case 0x19:
    case 0x40:
        return 0x1F4;
    case 0x9:
        return 0x1388;
    case 0x38:
        return 0x1388;
    case 0x18:
    case 0x41:
        return 0x186A0;
    case 0x3:
        return 0x2EE;
    case 0x37:
        return 0x5DC;
    default:
        return 0x186A0;
    }
}
s32 func_1508E780(s32 arg0) {
    if (*(s16 *)((u8 *)D_800D23B0 + 0x16BC) != 0xB8) {
        switch (arg0) {                             /* switch 1 */
        case 0x14:                                  /* switch 1 */
            return 0x28;
        case 0x3F:                                  /* switch 1 */
            return 0x2F;
        case 0x22:                                  /* switch 1 */
            return 0x56;
        case 0x23:                                  /* switch 1 */
            return 0x16;
        case 0x16:                                  /* switch 1 */
            return 0x24;
        case 0x15:                                  /* switch 1 */
            return 0x4B;
        case 0x21:                                  /* switch 1 */
            return 0x58;
        case 0x24:                                  /* switch 1 */
            return 0x63;
        case 0x19:                                  /* switch 1 */
            return 0x57;
        case 0x40:                                  /* switch 1 */
            return 0x21;
        case 0x9:                                   /* switch 1 */
            return 0x1D;
        case 0x38:                                  /* switch 1 */
            return 0x7B;
        case 0x39:                                  /* switch 1 */
            return 0x82;
        case 0x37:                                  /* switch 1 */
            return 0x85;
        case 0x18:                                  /* switch 1 */
            return 0x55;
        case 0x41:                                  /* switch 1 */
            return 0x2E;
        case 0x25:                                  /* switch 1 */
            return 0x1060;
        default:                                    /* switch 1 */
            return -1;
        }
    } else {
        switch (arg0) {                             /* switch 2; irregular */
        case 8:                                     /* switch 2 */
            return -1;
        case 1:                                     /* switch 2 */
            return 0x105C;
        case 16:                                    /* switch 2 */
            return 0x1019;
        case 2:                                     /* switch 2 */
            return 0x1059;
        default:                                    /* switch 2 */
            return -1;
        }
    }
}
extern u8 D_800D18A4[];
extern u16 D_800D18A2;
extern s32 D_800BE9F0;
extern s8 D_8008FD94;
void func_15085710(s16, s16, s32);
void func_15062800(struct Game83300SwapActor *, struct Game83300SwapActor *);

/* Resource returned by func_1509B570 for the current scene: per-slot actor links. */
typedef struct GameB4080SlotLinks {
    u8 unk_0[0x24B8];
    s32 unk_24B8[9];
    s32 unk_24DC[9];
} GameB4080SlotLinks;

s32 func_1508E89C(s32 arg0, s32 arg1) {
    GameB4080SearchActor *actor;
    s32 saved;
    GameB4080SlotLinks *links;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x40 that no instruction touches; without this local the frame is 0x48 not 0x50 (score 138)
    GameB4080SearchActor *otherActor;
    u8 other;

    if (D_800D18A4[arg0] >= 0x33) {
        if (!(D_800D18A2 & (1 << arg0))) {
            actor = &((GameB4080SearchActor *)&D_800CC2D0)[arg0];
            D_800D18A2 |= 1 << arg0;
            D_800D18A0 &= ~(1 << arg0);
            D_800D18A0 |= 1 << arg1;
            func_15085710(arg0, 2, func_150859AC(arg1, 3));
            func_15085710(arg1, 2, 0);
            if (D_800D23B0->unk_18 != 0) {
                D_800D23B0->unk_18 &= ~(1 << arg0);
                D_800D23B0->unk_18 |= 1 << arg1;
            }
            // RULE-EXCEPTION: always-true test on inline array unk_9C, asm 1508E9A0 beqz $t8 tests its address
            if (D_800D23B0->unk_9C) {
                D_800D23B0->unk_9C[arg0] = D_800D23B0->unk_9C[arg1];
            }
            // RULE-EXCEPTION: always-true test on inline array unk_39C, asm 1508E9D0 beqz $t7 tests its address
            if (D_800D23B0->unk_39C) {
                D_800D23B0->unk_39C[arg0] = D_800D23B0->unk_39C[arg1];
            }
            // RULE-EXCEPTION: always-true test on inline array unk_3DC, asm 1508E9F0 beqz $t6 tests its address
            if (D_800D23B0->unk_3DC) {
                D_800D23B0->unk_3DC[arg0] = D_800D23B0->unk_3DC[arg1];
            }
            // RULE-EXCEPTION: always-true test on inline array unk_EB0, asm 1508EA0C beqz $t8 tests its address
            if (D_800D23B0->unk_EB0) {
                D_800D23B0->unk_EB0[arg0] = D_800D23B0->unk_EB0[arg1];
                if (D_800D23B0->unk_EB0[arg0] >= 0) {
                    D_800D23B0->unk_F70[D_800D23B0->unk_EB0[arg0]] = arg0;
                }
            }
            D_800D23B0->unk_16C0[arg0] = D_800D23B0->unk_16C0[arg1];
            saved = actor->unk_31C->unk_1AA;
            func_15062800((struct Game83300SwapActor *)&((GameB4080SearchActor *)&D_800CC2D0)[arg1], (struct Game83300SwapActor *)actor);
            if (D_800BE9F0 == 0x3F && actor->unk_13C >= 0x64) {
                other = actor->unk_13C - 0x64;
                links = func_1509B570(D_800D2E48);
                if (links != NULL) {
                    s32 index = actor - (GameB4080SearchActor *)&D_800CC2D0;
                    s32 slot;

                    otherActor = &((GameB4080SearchActor *)&D_800CC2D0)[other];
                    slot = otherActor->unk_3B - 0x14;

                    links->unk_24B8[slot] = index | 0x2000;
                    links->unk_24DC[slot] = index;
                }
            }
            actor->unk_31C->unk_84 = 0;
            actor->unk_125 = 0x5A;
            actor->unk_31C->unk_1AA = saved;
            actor->unk_31C->unk_1AF = 0x40;
            func_15128774(actor->unk_318, (struct CameraCameraTarget *)actor);
            D_8008FD94++;
        }
    }
    return 0;
}
typedef struct {
    u8 field_0;
    u8 pad_1[0x32B];
} GameB4080EntityIdRecord;

extern GameB4080EntityIdRecord D_800CC40F[];
s32 func_1509BFB0(s32, s32, s32, ...);

void func_1508EB90(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = D_800CC40F[arg0].field_0;
    func_1509BFB0(1, temp_v0 | 0x2000, arg1, arg2);
}
void func_1508EBF8(s32 arg0, s32 arg1) {
    u8 temp_v0;

    temp_v0 = D_800CC40F[arg0].field_0;
    func_1509BFB0(1, temp_v0 | 0x2000, 0x14, arg1);
}
void func_1508EC5C(s32 arg0, s32 arg1) {
    u8 temp_v0;

    temp_v0 = D_800CC40F[arg0].field_0;
    func_1509BFB0(1, temp_v0 | 0x2000, 0x61, arg1);
}
extern void *D_800D23C0;

typedef struct GameB4080Group {
    u16 unk0;
    u16 count;
    s32 unk4;
    u16 entries[8];
} GameB4080Group;

s32 func_1508ECC0(u16 arg0, u16 arg1, u16 arg2) {
    u32 i;
    u32 j;
    u32 k;
    u16 key;

    key = (arg0 << 12) + arg1;
    for (i = 0; i < D_80087380; i++) {
        for (j = 0; j < ((GameB4080Group *)D_800D23C0)[i].count; j++) {
            if (key == ((GameB4080Group *)D_800D23C0)[i].entries[j]) {
                for (k = 0; k < ((GameB4080Group *)D_800D23C0)[i].count; k++) {
                    if (arg2 == (((GameB4080Group *)D_800D23C0)[i].entries[k] >> 12) && k != j) {
                        return ((GameB4080Group *)D_800D23C0)[i].entries[k] & 0xFFF;
                    }
                }
                return -1;
            }
        }
    }
    return -1;
}
extern void *D_800D23C0;

void func_1508EDBC(u32 arg0) {
    s32 temp_v0;

    if (arg0 < (u32) D_80087380) {
        temp_v0 = arg0 * 0x18;
        *(s16 *)((u8 *)D_800D23C0 + temp_v0 + 2) = 0;
        *(s32 *)((u8 *)D_800D23C0 + temp_v0 + 4) = 0;
        *(s16 *)((u8 *)D_800D23C0 + temp_v0) = 0;
    }
}
void func_1503DDD0(s32);
void func_15114B94(u32);


void func_1508EE0C(u16 arg0, u16 arg1) {
    u32 i;
    u32 j;
    s32 operand;
    u16 key;

    key = (arg0 << 12) + arg1;
    for (i = 0; i < D_80087380; i++) {
        for (j = 0; j < ((GameB4080Group *)D_800D23C0)[i].count; j++) {
            if (((GameB4080Group *)D_800D23C0)[i].entries[j] == key) {
                for (j = 0; j < ((GameB4080Group *)D_800D23C0)[i].count; j++) {
                    operand = ((GameB4080Group *)D_800D23C0)[i].entries[j] & 0xFFF;
                    switch (((GameB4080Group *)D_800D23C0)[i].entries[j] >> 12) {
                    case 2:
                        func_15114B94(operand);
                        break;
                    case 3:
                        func_1503DDD0(operand);
                        break;
                    }
                }
                func_1508EDBC(i);
                return;
            }
        }
    }
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_CDE80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

s32 func_150A1DA0(struct127 *, struct178 *, s32);
extern s32 D_800DBFF0;
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000FC18(s32, s16, s16, s16, s32);
void func_150A23E4(struct178 *);

typedef struct GameCDE80Listener {
    u8 unk_000[0x938];
    f32 unk_938;
    f32 unk_93C;
    f32 unk_940;
    f32 unk_944;
    u8 unk_948;
    s8 unk_949;
    u8 unk_94A[0x56];
} GameCDE80Listener;

// ZONE is the zone the loop's index selects (it reads index from the enclosing scope)
void func_150A09D0(s32 arg0) {
    u32 index;
    s32 remaining;

    for (index = 0; index < D_800D3094; index++) {
        switch (D_800D3098[index].unk_15 >> 2) {
        case 2:
            if (D_800D3098[index].unk_20 == 1) {
                D_800D3098[index].unk_20 ^= 3;
            } else if (D_800D3098[index].unk_20 == 2) {
                func_1000FC18((D_800D3098[index].unk_1C.w >> 16) & 0xFFFF, D_800D3098[index].unk0, D_800D3098[index].unk_2, D_800D3098[index].unk4, D_800D3098[index].unk_18.w);
                D_800D3098[index].unk_20 = 0;
            }
            if (D_800C35EA[0] == 1 && func_150A1DA0(D_800CC2D0, (&D_800D3098[index]), 0) == 0) {
                func_150A23E4((&D_800D3098[index]));
            }
            break;
        case 7:
            if ((D_800D3098[index].unk_15 & 3) == 3) {
                D_800D3098[index].unk_20 = 0;
            } else if (D_800D3098[index].unk_20 == 1) {
                D_800D3098[index].unk_20 = 2;
            } else if (D_800D3098[index].unk_20 == 2 && func_1000E46C(D_800D3098[index].unk_17, 0, D_800D3098[index].unk_18.w, 0) != 0) {
                if (func_1000E46C(D_800D3098[index].unk_17, 100, D_800D3098[index].unk_1C.w, 0) != 0) {
                    D_800D3098[index].unk_20 = 0;
                }
            }
            break;
        case 4:
            if (D_800D3098[index].unk_17 != 9) {
                remaining = D_800D3098[index].unk_1C.w & 0xFF;
                if (remaining != 0) {
                    if (D_800D3098[index].unk_14 == 0) {
                        remaining--;
                    } else {
                        remaining = 0;
                    }
                    D_800D3098[index].unk_1C.w = (D_800D3098[index].unk_1C.w & ~0xFF) | remaining;
                    if (remaining == 0) {
                        // RULE-EXCEPTION: once-used local, packed holds the reloaded word (0x150A0BD4 lw $v1,0x1C($v0)); inline and an unused declaration score 275; a function-scope copy or reusing remaining as (u32) also score 0 (plain s32 reuse 200)
                        u32 packed = D_800D3098[index].unk_1C.w;

                        D_800DDF5C[(packed >> 8) & 0xFF] = 0;
                        D_800D3098[index].unk_1C.w &= 0xFFFF0000;
                    }
                }
            }
            /* fallthrough */
        case 0:
            if (D_800D3098[index].unk_17 == 12 && D_800D3098[index].unk_14 == 0) {
                s32 actorIndex;

                for (actorIndex = 0; actorIndex <= D_80082FA0; actorIndex++) {
                    GameCDE80Listener *actor = (GameCDE80Listener *)(D_800DBFF0 + actorIndex * 0x9A0);

                    actor->unk_93C = D_800D3098[index].unk0;
                    actor->unk_940 = D_800D3098[index].unk_2;
                    actor->unk_944 = D_800D3098[index].unk4;
                    actor->unk_938 = D_800D3098[index].unk_6;
                    actor->unk_949 = D_800D3098[index].unk_18.w;
                    actor->unk_948 = 1;
                }
            }
            break;
        }
    }
}

f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */

void func_150A0D14(struct178 *arg0) {
    f32 temp_fs0;

    temp_fs0 = arg0->unk_C * D_8009F5A0;
    arg0->unk_24 = func_150AD78C(temp_fs0);
    arg0->unk_28 = func_150AD780(temp_fs0);
    temp_fs0 = arg0->unk_10 * D_8009F5A4;
    arg0->unk_2C = func_150AD78C(temp_fs0);
    arg0->unk_30 = func_150AD780(temp_fs0);
}
typedef struct { s32 active; u8 model, kind; } GameCDE80ActorHeader;
s32 func_150AD9A0(s32, s32, s32);
void func_15035808(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

void func_150A0D8C(void) {
    u32 zoneIndex;
    s32 offset;
    s32 actorIndex;
    struct127 *actor;
    struct178 *zone;
    s16 vertical;
    s32 distance;
    f32 edge;

    for (zoneIndex = 0, offset = 0; zoneIndex < D_800D3094; zoneIndex++, offset += sizeof(struct178)) {
        zone = (struct178 *)((u8 *)D_800D3098 + offset);
        if (zone->unk_14 == 0 && (zone->unk_15 >> 2) == 6) {
            for (actorIndex = 0; actorIndex != 25; actorIndex++) {
                actor = D_800CC2D0 + actorIndex;
                if (actor->interaction_state == 0) {
                    continue;
                }
                if ((actor->unk5 == 0 || actor->unk5 == 1) && func_150A1DA0(actor, (struct178 *)(offset + (u32)D_800D3098), 1) == 0) {
                    zone = (struct178 *)((u8 *)D_800D3098 + offset);
                    vertical = actor->y_position - zone->unk_2;
                    if (zone->unk_17 == 0) {
                        distance = func_150AD9A0((s16)(actor->x_position - zone->unk0), vertical, (s16)(actor->z_position - zone->unk4));
                        zone = (struct178 *)((u8 *)D_800D3098 + offset);
                        if (distance < zone->unk_6) {
                            edge = zone->unk_6 * 0.2f;
                            if (edge > 100.0f) {
                                edge = 100.0f;
                            }
                            func_15035808(2, actorIndex, zone->unk0, zone->unk_2, zone->unk4, 0.0f, zone->unk_10, zone->unk_6 - edge, zone->unk_6, 255.0f);
                        }
                    } else {
                        func_15035808(1, actorIndex, actor->x_position, actor->unk180, actor->z_position, 0.0f, 0.0f, 100.0f, 150.0f, 255.0f);
                    }
                }
            }
        }
    }
}
s32 func_150A1040(s32 arg0) {
    return arg0 + 0x400;
}

void func_150A104C(u8 *arg0, struct178 **arg1, s32 arg2) {
    struct127 actor;
    struct178 *entry;

    actor.x_position = *(f32 *)(arg0 + 0x2F8);
    actor.y_position = *(f32 *)(arg0 + 0x2FC);
    actor.z_position = *(f32 *)(arg0 + 0x300);
    actor.unk180 = actor.y_position;
    actor.old_x_position = *(f32 *)(arg0 + 0x304);
    actor.old_y_position = *(f32 *)(arg0 + 0x308);
    actor.old_z_position = *(f32 *)(arg0 + 0x30C);
    *(f32 *)(arg0 + 0x364) = -10000.0f;
    *(s32 *)(arg0 + 0x84) &= ~0x40000;
    for (; arg2 != 0; arg2--, arg1++) {
        entry = *arg1;
        if (entry != NULL && func_150A1DA0(&actor, entry, 0) == 0) {
            entry = *arg1;
            if ((entry->unk_15 >> 2) != 1) {
                continue;
            }
            switch (entry->unk_17) {
            case 2:
                *(f32 *)(arg0 + 0x364) = (f32)(entry->unk_8 + entry->unk_2);
                break;
            case 0:
                *(s32 *)(arg0 + 0x84) |= 0x40000;
                break;
            case 6:
                *(s32 *)(arg0 + 0x84) &= ~0x40000;
                break;
            }
        }
    }
}
typedef struct GameCDE80Mask {
    u64 words[3];
} GameCDE80Mask;

typedef struct GameCDE80Box {
    GameCDE80Mask mask;
    u8 priority;
    u8 pad19;
    s16 minX;
    s16 maxX;
    s16 minY;
    s16 maxY;
    s16 minZ;
    s16 maxZ;
    u8 pad26[2];
} GameCDE80Box;

typedef struct GameCDE80Camera {
    u8 pad0[0x700];
    u16 zone;
} GameCDE80Camera;

typedef struct GameCDE80Rider {
    u8 pad0[0x4C];
    u16 angle;
    u8 pad4E[0x47];
    u8 zone;
    u8 unk96;
    u8 flip;
    u8 pad98[0x82];
    u8 unk11A;
} GameCDE80Rider;


extern GameCDE80Box *D_800D309C;
u64 func_10026800(u64, u64);
u64 func_100268A4(u64, u64);
void func_1000D96C(s32, s32, s32);
void func_10023720(void);
void func_10023764(void);
void func_100267A0(s32, s32 *);
void func_1501D348(s32, s32, s32, s32, s32);
void func_15055C88(struct127 *);
void func_15080500(struct127 *, struct178 *, s32, s32, s32);
void func_150806A8(s32);
void func_150829D8(struct127 *);
void func_150A104C(u8 *, struct178 **, s32);
void func_150A24C0(struct178 *, s32);
void func_1512D560(void *, s32, void *);
void func_151AE06C(struct127 *, void *);

void func_150A25D4(struct178 *, struct127 *, s32, s64);
void func_150A11C4(struct127 *arg0) {
    u32 i;
    u32 base;
    u64 *current;
    u64 *previous;
    u32 best;
    s32 slot;
    s16 x;
    s16 y;
    s32 found;
    s16 z;
    GameCDE80Camera *camera;
    s32 k;
    GameCDE80Mask mask;
    GameCDE80Box *box;
    u64 bits;
    u64 prevBits;
    GameCDE80Rider *rider;
    u16 angle;
    s32 flip;
    u16 *entry;
    s32 slotIndex;
    s32 word;

    best = 1000;
    slot = arg0->unk127;
    camera = (GameCDE80Camera *)arg0->camera;
    if (camera == NULL) {
        slot = 0xFF;
    } else if (D_800D3274 != 0) {
        func_150A104C((u8 *)camera, (struct178 **)D_800D3270, D_800D3274);
    }
    x = arg0->x_position;
    y = arg0->y_position;
    z = arg0->z_position;
    if (arg0->unk127 != 0xFF) {
        func_150806A8(arg0->unk127);
    }
    func_150829D8(arg0);
    arg0->unk120 = -10000;
    D_800D3278 = 0;
    slotIndex = arg0 - D_800CC2D0;
    found = 0;
    if (slotIndex < 16) {
        entry = &D_800D30D0[slotIndex];
        if (*entry > 0) {
            box = &D_800D309C[*entry - 1];
            if (box->minX < x && x < box->maxX && box->minY < y && y < box->maxY && box->minZ < z && z < box->maxZ) {
                for (i = 0; i < 3; i++) {
                    mask.words[i] = box->mask.words[i];
                }
                found = 1;
            }
        }
        *entry = 0;
    }
    if (!found) {
        for (i = 0; i < 3; i++) {
            mask.words[i] = D_800D30B8[i];
        }
    }
    current = mask.words;
    bits = mask.words[0];
    for (i = 0, base = 0; i < D_800D3094; i++) {
        if (bits == 0) {
            bits = current[1];
            base += 64;
            i = base;
            current++;
            if (i >= D_800D3094) {
                continue;
            }
        }
        if (bits & 1) {
            box = &D_800D309C[i];
            if (box->minX < x && x < box->maxX && box->minY < y && y < box->maxY && box->minZ < z && z < box->maxZ) {
                for (k = 0; k < 3; k++) {
                    mask.words[k] &= box->mask.words[k];
                }
                if (slotIndex < 16 && box->priority < best) {
                    D_800D30D0[slotIndex] = i + 1;
                    best = box->priority;
                }
            } else {
                *current ^= func_100268A4(1, i - base);
            }
        }
        bits = func_10026800(bits, 1);
    }
    current = mask.words;
    base = 0;
    for (i = 0; i < 3; i++) {
        mask.words[i] |= D_800D30A0[i];
    }
    if (slotIndex < 16) {
        previous = ((u64 (*)[3])D_800D30F0)[slotIndex];
        prevBits = previous[0];
        previous[0] = 0;
    } else {
        // RULE-EXCEPTION: prevBits stays unset for actors past the 16 tracked slots; this path in the ROM
        // (0x150A1644) stores nothing to 0x80($sp), which is still read at 0x150A1D48
        previous = NULL;
    }
    bits = mask.words[0];
    for (i = 0; i < D_800D3094; i++) {
        if (bits == 0) {
            base += 64;
            i = base;
            if (i >= D_800D3094) {
                continue;
            }
            bits = current[1];
            current++;
            if (previous != NULL) {
                prevBits = previous[1];
                previous++;
                *previous = 0;
            }
        }
        if (bits & 1) {
            if (func_150A1DA0(arg0, (&D_800D3098[i]), 0) == 0) {
                switch (D_800D3098[i].unk_15 >> 2) {
                case 0:
                    if (camera != NULL && D_800D3098[i].unk_17 != 12) {
                        func_1512D560(camera, 1, (&D_800D3098[i]));
                        camera->zone = i;
                    }
                    break;
                case 1:
                    switch (D_800D3098[i].unk_17) {
                    case 0:
                        arg0->unkF8 &= ~4;
                        break;
                    case 1:
                        arg0->unkF8 &= ~2;
                        break;
                    case 2:
                        arg0->unk120 = D_800D3098[i].unk_2 + D_800D3098[i].unk_8;
                        break;
                    case 3:
                        arg0->unkF8 |= 2;
                        break;
                    case 4:
                        func_15055C88(arg0);
                        break;
                    case 5:
                        rider = (GameCDE80Rider *)arg0->unk31C;
                        if (rider->zone == 0 && arg0->stunned == 0 && arg0->health != 0 && arg0->disable_run == 0 &&
                            (rider->unk11A == 0 || D_800BE9F0 == 6) && arg0->unk44 > 8.0f) {
                            f32 height;

                            height = D_800D3098[i].unk_2 + D_800D3098[i].unk_8;
                            flip = 0;
                            angle = D_800D3098[i].unk_10 * 182.04445f;
                            angle -= rider->angle;
                            if (height < arg0->y_position + 250.0f && arg0->unk28 == 0.0f) {
                                angle -= 0x8000;
                                flip = 1;
                            }
                            if (angle > 0x2000 && angle < 0x6000) {
                                rider->flip = flip;
                                ((GameCDE80Rider *)arg0->unk31C)->unk96 = 0;
                                arg0->disable_jump = 0x12;
                                ((GameCDE80Rider *)arg0->unk31C)->zone = i + 1;
                                if (D_800D3098[i].unk_18.w != 0) {
                                    rider = (GameCDE80Rider *)arg0->unk31C;
                                    rider->zone |= 0x80;
                                }
                            }
                        }
                        break;
                    case 6:
                        arg0->unkF8 |= 4;
                        break;
                    case 7:
                        arg0->unkF4 |= 0x100000;
                        break;
                    case 8:
                        if (D_800D3098[i].unk_18.w != 0) {
                            D_800DF0E1 |= 1 << slotIndex;
                        } else {
                            D_800DF0E0 |= 1 << slotIndex;
                        }
                        break;
                    case 9:
                        arg0->unkF8 |= 0x08000000;
                        break;
                    }
                    break;
                case 2:
                    func_150A23E4((&D_800D3098[i]));
                    break;
                case 7:
                    if (D_800D3098[i].unk_20 == 0) {
                        if (func_1000E46C(D_800D3098[i].unk_17, 100, D_800D3098[i].unk_18.w, 0) != 0) {
                            if (func_1000E46C(D_800D3098[i].unk_17, 0, D_800D3098[i].unk_1C.w, 0) != 0) {
                                D_800D3098[i].unk_20 = 1;
                            }
                        }
                    } else {
                        D_800D3098[i].unk_20 = 1;
                    }
                    break;
                case 14:
                    if (slot != 0xFF && !(prevBits & 1)) {
                        func_1000D96C(D_800D3098[i].unk_17, D_800D3098[i].unk_18.w, D_800D3098[i].unk_1C.w & 0xFF);
                        if (D_800D3098[i].unk_17) {
                            func_1000E46C(D_800D3098[i].unk_17, 0, D_800D3098[i].unk_20 & 0xFFFF, 0);
                        }
                    }
                    break;
                case 25:
                    if (D_800D3098[i].unk_17 == 0) {
                        D_80041FD8 = D_800D3098[i].unk_18.w;
                    }
                    break;
                case 4:
                    func_150A24C0((&D_800D3098[i]), slot);
                    break;
                case 8:
                    func_10023720();
                    func_100267A0(func_150A1040(0xB0000054), &word);
                    func_10023764();
                    if (func_150A1040(word) == 0x01090C2B && D_800C35EA[0] == 0 && arg0->health != 0) {
                        // RULE-EXCEPTION: block-scoped local; without this block the constant 0xFF is loaded above the
                        // branch at 0x150A1BDC, but the ROM loads it below (0x150A1BE8) and leaves the delay slot at
                        // 0x150A1BF8 empty. The compare below reloads the zone table (0x150A1BC8). The table comes first in the
                        // address sum at 0x150A1BB8 (addu $v0,$t5,$s0); (&D_800D3098[i]) here puts the index first and swaps the operands
                        struct178 *zone = &D_800D3098[0] + i;

                        func_15172E7C(arg0, zone->unk_17, zone->unk_18.w);
                        if (D_800BE9F0 != D_800D3098[i].unk_17) {
                            arg0->immune = 0xFF;
                            arg0->unk1CC = arg0->y_position;
                        }
                    }
                    break;
                case 11:
                    func_15080500(arg0, (&D_800D3098[i]), 1, D_800D3098[i].unk_17, D_800D3098[i].unk_18.w);
                    break;
                case 12:
                    func_150A25D4((&D_800D3098[i]), arg0, slot, prevBits);
                    break;
                case 3:
                    if (D_800D3098[i].unk_17 == 5) {
                        func_151AE06C(arg0, (&D_800D3098[i]));
                    }
                    break;
                case 13:
                    if (slot != 0xFF && !(prevBits & 1) && D_800E0B94 == 0 && arg0->health != 0 && D_800C35EA[0] == 0) {
                        if (D_800D3098[i].unk_17 == 0) {
                            D_800D3098[i].unk_14 = 1;
                        }
                        func_1501D348(D_800BE9F0, D_800D3098[i].unk_18.w, 0, 0, 0);
                        D_800D3098[i].unk_1C.w++;
                    }
                    break;
                }
                if (previous != NULL) {
                    *previous |= func_100268A4(1, i - base);
                }
            }
        }
        bits = func_10026800(bits, 1);
        prevBits = func_10026800(prevBits, 1);
    }
}

s32 func_150AD960(s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* A zero result means the actor is in the zone or has crossed its plane. */
s32 func_150A1DA0(struct127 *actor, struct178 *zone, s32 useRadius) {
    s16 x, y, z, margin;
    s16 prevX, prevY, prevZ;
    f32 cos, sin;
    f32 temp, rotZ;
    f32 fraction;
    f32 prevTemp, prevRotZ;

    /* The US code reads the disabled flag before the two null checks. */
    if (zone->unk_14 == 1 || actor == NULL || zone == NULL) {
        return 1;
    }
    x = actor->x_position - zone->unk0;
    y = actor->y_position - zone->unk_2;
    z = actor->z_position - zone->unk4;
    if (useRadius) {
        margin = actor->unkE4;
    } else {
        margin = 0;
    }

    if (!(zone->unk_16 & 1) || (s32)actor->y_position - actor->unk180 <= 5.0f) {
        switch (zone->unk_15 & 3) {
            case 0: /* Cylinder */
                if (zone->unk_C > 0.01f || zone->unk_10 > 0.01f) {
                    sin = zone->unk_2C;
                    cos = zone->unk_30;
                    temp = x;
                    rotZ = z;
                    x = temp * cos - rotZ * sin;
                    rotZ = rotZ * cos + temp * sin;
                    sin = zone->unk_24;
                    cos = zone->unk_28;
                    temp = y;
                    z = rotZ * cos - temp * sin;
                    y = temp * cos + rotZ * sin;
                }
                if (func_150AD960(x, z, 0, 0) < zone->unk_6 + margin && y > 0 && y < zone->unk_8) {
                    return 0;
                }
                break;
            case 1: /* Sphere */
                if (func_150AD9A0(x, y, z) < zone->unk_6 + margin) {
                    return 0;
                }
                break;
            case 2: /* Box */
                sin = zone->unk_2C;
                cos = zone->unk_30;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                if (x >= zone->unk_6 + margin || x <= -zone->unk_6 - margin) {
                    break;
                }
                rotZ = rotZ * cos + temp * sin;
                sin = zone->unk_24;
                cos = zone->unk_28;
                temp = y;
                z = rotZ * cos - temp * sin;
                if (z >= zone->unk_A + margin || z <= -zone->unk_A - margin) {
                    break;
                }
                y = temp * cos + rotZ * sin;
                if (y < zone->unk_8 && y > 0) {
                    return 0;
                }
                break;
            case 3: /* Test where the segment crosses the plane from negative Z. */
                prevX = actor->old_x_position - zone->unk0;
                prevY = actor->old_y_position - zone->unk_2;
                prevZ = actor->old_z_position - zone->unk4;
                sin = zone->unk_2C;
                cos = zone->unk_30;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                prevTemp = prevX;
                prevRotZ = prevZ;
                prevX = prevTemp * cos - prevRotZ * sin;
                rotZ = rotZ * cos + temp * sin;
                prevRotZ = prevRotZ * cos + prevTemp * sin;
                sin = zone->unk_24;
                cos = zone->unk_28;
                temp = y;
                z = rotZ * cos - temp * sin;
                prevTemp = prevY;
                prevZ = prevRotZ * cos - prevTemp * sin;
                if (prevZ < 0 && z >= 0) {
                    y = temp * cos + rotZ * sin;
                    prevY = prevTemp * cos + prevRotZ * sin;
                    fraction = (f32)prevZ / (prevZ - z);
                    if (fabsf(prevX + fraction * (x - prevX)) < zone->unk_6) {
                        temp = prevY + fraction * (y - prevY);
                        if (temp >= 0.0f && temp < zone->unk_8) {
                            return 0;
                        }
                    }
                }
                break;
        }
    }
    return 1;
}

void func_150A23E4(struct178 *arg0) {
    struct178 *zone = arg0;

    if (zone->unk_20 == 0) {
        s32 flags;
        s32 farFlags;
        u32 packed;
        u8 mode;

        farFlags = 0;
        flags = 8;
        if (!(zone->unk_15 & 3)) {
            farFlags = 0x8000;
        }
        mode = zone->unk_17;
        if ((mode >> 7) != 0) {
            flags = 0x108;
        }
        packed = zone->unk_1C.w;
        func_1000FA64(packed >> 16, zone->unk0, zone->unk_2, zone->unk4, (mode & 0x7F) * 0x147,
                      zone->unk_18.w | farFlags, (u16)packed, 0, 0, 0, flags, 0);
        zone->unk_20 = 1;
    } else {
        zone->unk_20 = 1;
    }
}
s32 func_15183290(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_150A24C0(struct178 *arg0, s32 arg1) {
    struct178 *zone = arg0;
    s32 mode;
    s32 low18;
    s32 half18;
    s32 byte1A;
    s32 byte1C;
    s32 byte1D;
    s32 state;
    s32 result;
    s32 count;

    if (arg1 == 0xFF) {
        return;
    }
    if ((zone->unk_1C.w & 0xFF) == 0 || zone->unk_17 == 9) {
        mode = zone->unk_17;
        low18 = zone->unk_18.w & 0xFF;
        half18 = zone->unk_18.h[0];
        byte1A = zone->unk_18.ub[2];
        byte1C = zone->unk_1C.ub[0];
        byte1D = zone->unk_1C.ub[1];
        state = zone->unk_20;
        result = func_15183290(zone->unk0, zone->unk_2 + byte1D * 16, zone->unk4, low18, mode, zone->unk_6, arg1, half18, byte1A, byte1C, state);
        if (result != -1 && zone->unk_17 != 9) {
            zone->unk_1C.w = (result << 8) | 0xF0 | (zone->unk_1C.w & 0xFFFF0000);
        }
    } else {
        count = zone->unk_1C.w & 0xFF;
        if (count < 2) {
            count = 2;
        }
        zone->unk_1C.w = (zone->unk_1C.w & ~0xFF) | count;
    }
}

void func_150E7290(s32, s32, s32);
void func_150E68B0(void *, s32, void *, u8);
void func_10010344(s32, void *, s32, s32, s32);
void func_151C8674(void *, s32);
void func_1515F270(void *, void *);
void func_151CE51C(void *, void *);

void func_150A25D4(struct178 *event, struct127 *actor, s32 slot, s64 prevBits) {
    u8 *color;

    switch (event->unk_17) {
    case 0:
        break;
    case 1:
        if (slot != 0xFF) {
            func_150E7290(slot, 0xFF, 0);
        }
        break;
    case 2:
        if (slot != 0xFF) {
            color = D_800D9EB8[slot];
            color[0] = event->unk_18.w;
            color[1] = event->unk_1C.w;
            color[2] = event->unk_20;
        }
        break;
    case 3:
        if (slot != 0xFF) {
            func_150E68B0(actor, slot, event, event->unk_18.w);
        }
        break;
    case 6:
        {
            u8 *timer = &D_800D3090;

            if (!(prevBits & 1)) {
                *timer = 30;
                func_10010344(0x66F, actor, 0x5DC0, 0x190, 0x1F4);
            }
            *timer += D_800BE9E4;
            if (*timer >= 31) {
                if (actor->unkB2 > 1440) {
                    actor->unkB2 = 1200;
                } else if (actor->unkB2 < 241) {
                    actor->unkB2 = 90;
                } else {
                    actor->unkB2 -= 240;
                }
                *timer = 0;
            }
        }
        break;
    case 8:
        func_151C8674(actor, (s32)event);
        break;
    case 9:
        func_1515F270(actor, event);
        break;
    case 10:
        func_151CE51C(actor, event);
        break;
    }
}
s32 func_150A1DA0();

void func_150A278C(void *arg0) {
    u32 index;

    if (*(u8 *)((u8 *)arg0 + 0x65) == 0) {
        index = 0;
        if (D_800D3094 != 0) {
            do {
                if (((D_800D3098[index].unk_15 >> 2) == 8) &&
                    (func_150A1DA0(arg0, &D_800D3098[index], 0) == 0)) {
                    func_15172E7C(arg0, D_800D3098[index].unk_17, D_800D3098[index].unk_18.w);
                }
                index++;
            } while (index < D_800D3094);
        }
    }
}
u64 func_100268A4(u64, u64);

void func_150A2864(u32 arg0, s32 arg1) {
    s32 i;

    arg0 &= 0xFFF;
    if (arg0 < D_800D3094) {
        D_800D3098[arg0].unk_14 = arg1;
    }
    if (arg1 == 1) {
        for (i = 0; i < 16; i++) {
            ((u64 (*)[3])D_800D30F0)[i][arg0 >> 6] &= ~func_100268A4(1, arg0 & 0x3F);
        }
    }
}

void func_150A2940(s32 arg0, s32 arg1, s32 arg2) {
    u32 temp_t6;

    arg0 &= 0xFFF;
    temp_t6 = arg0;
    if (temp_t6 < (u32) D_800D3094) {
        if (arg1 != -1) {
            D_800D3098[temp_t6].unk_18.w = arg1;
        }
        if (arg2 != -1) {
            D_800D3098[temp_t6].unk_17 = arg2;
        }
        D_800D3098[temp_t6].unk_1C.w = 0;
    }
}
u64 func_10026800(u64, u64);

s32 func_150A29C8(u32 arg0, u32 arg1) {
    arg1 &= 0xFFF;
    if (D_800D3094 < arg1) {
        return 1;
    }
    if (arg0 < 0x10U && (D_800D2340 & (1 << arg0))) {
        if (func_10026800(((u64 (*)[3])D_800D30F0)[arg0][arg1 >> 6], arg1 & 0x3F) & 1) {
            return 0;
        }
        return 1;
    }
    return func_150A1DA0(D_800CC2D0 + arg0, &D_800D3098[arg1], 1);
}
u64 func_10026800(u64, u64);

typedef struct GameA2AECRow {
    s32 words[6];
} GameA2AECRow;

u32 func_150A2AEC(u32 arg0, s32 arg1, s32 *arg2) {
    u32 index;
    s32 count;

    if (arg0 < 0x10U && (D_800D2340 & (1 << arg0))) {
        for (count = 0; count < arg1; count++) {
            index = arg2[count] & 0xFFF;
            if (index < D_800D3094) {
                if (func_10026800(((u64 (*)[3])D_800D30F0)[arg0][index >> 6], index & 0x3F) & 1) {
                    return index;
                }
            }
        }
    } else {
        for (count = 0; count < arg1; count++) {
            index = arg2[count] & 0xFFF;
            if (index < D_800D3094 &&
                func_150A1DA0(&D_800CC2D0[arg0],
                               &D_800D3098[index], 1) == 0) {
                return index;
            }
        }
    }
    return -1U;
}

u64 func_10026800(u64, u64);
extern u8 D_800D2138[];

s32 func_150A2CA4(s32 arg0) {
    s32 i;
    u32 index;

    arg0 &= 0xFFF;
    index = arg0;

    if (D_800D3094 < index) {
        return -1;
    }
    for (i = 0; i != 16; i++) {
        if (*(u16 *)(D_800D2138 + 0x208) & (1 << i)) {
            if (func_10026800(((u64 (*)[3])D_800D30F0)[i][index >> 6], index & 0x3F) & 1) {
                return i;
            }
        }
    }
    return -1;
}
typedef struct GameCDE80ActorSnapshot {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    u8 pad38[0x148];
    f32 field_180;
    u8 pad184[0x1AC];
} GameCDE80ActorSnapshot;

extern s32 D_800DBFF0;

s32 func_150A2D84(s32 arg0, s32 arg1) {
    u8 *source;
    struct127 actor;

    source = (u8 *) (D_800DBFF0 + (arg0 * 0x9A0));
    arg1 &= 0xFFF;
    if ((u32) D_800D3094 < (u32)arg1) {
        return 1;
    }
    actor.x_position = *(f32 *) (source + 0x2F8);
    actor.y_position = *(f32 *) (source + 0x2FC);
    actor.z_position = *(f32 *) (source + 0x300);
    actor.unk180 = actor.y_position;
    actor.old_x_position = *(f32 *) (source + 0x304);
    actor.old_y_position = *(f32 *) (source + 0x308);
    actor.old_z_position = *(f32 *) (source + 0x30C);
    return func_150A1DA0(&actor, &D_800D3098[arg1], 0);
}

/* Test which side of the rotated zone plane contains the point. */
s32 func_150A2E4C(struct178 *zone, f32 x, f32 y, f32 z) {
    f32 sin;
    f32 cos;
    f32 originalX;
    f32 rotZ;
    f32 rotY;

    x -= zone->unk0;
    y -= zone->unk_2;
    /* At 0x150A2E88 the US code subtracts zone Z from the adjusted Y. */
    z = y - zone->unk4;
    sin = zone->unk_2C;
    cos = zone->unk_30;
    /* Same yaw rotation as func_150A1DA0. Only its Z result reaches the pitch test. */
    originalX = x;
    x = originalX * cos - z * sin;
    rotZ = z * cos + originalX * sin;
    sin = zone->unk_24;
    cos = zone->unk_28;
    rotY = rotZ * cos - y * sin;
    if (0.0f >= rotY) {
        return 1;
    }
    return 0;
}

s32 func_150A2E4C(struct178 *, f32, f32, f32);

s32 func_150A2EE4(s32 arg0, s32 arg1) {
    struct127 *actor;

    arg1 &= 0xFFF;
    if (D_800D3094 < (u32)arg1) {
        return 1;
    }
    if ((D_800D3098[arg1].unk_15 & 3) == 3) {
        actor = D_800CC2D0 + arg0;
        return func_150A2E4C(&D_800D3098[arg1], actor->x_position, actor->y_position, actor->z_position);
    }
    return 0;
}
extern s32 D_800DBFF0;

s32 func_150A2FA4(s32 arg0, s32 arg1) {
    u8 *actor;

    actor = (u8 *)((arg0 * 0x9A0) + D_800DBFF0);
    arg1 &= 0xFFF;
    if (D_800D3094 < arg1) {
        return 1;
    }
    if ((D_800D3098[arg1].unk_15 & 3) == 3) {
        return func_150A2E4C(&D_800D3098[arg1], *(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x2FC), *(f32 *)(actor + 0x300));
    }
    return 0;
}
s32 func_150A3058(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    u32 i;
    struct127 actor;

    actor.x_position = (f32)arg1;
    actor.old_x_position = (f32)arg1;
    actor.y_position = (f32)arg2;
    actor.unk180 = (f32)arg2;
    actor.old_y_position = (f32)arg2;
    actor.z_position = (f32)arg3;
    actor.old_z_position = (f32)arg3;
    for (i = 0; i < D_800D3094; i++) {
        if ((D_800D3098[i].unk_14 == 0) &&
            (((s32)D_800D3098[i].unk_15 >> 2) == 3) &&
            (arg0 == D_800D3098[i].unk_17) &&
            (func_150A1DA0(&actor, &D_800D3098[i], 0) == 0)) {
            return 1;
        }
    }
    return 0;
}
struct178 *func_150A3194(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    struct127 actor;

    actor.x_position = (f32)arg2;
    actor.old_x_position = (f32)arg2;
    actor.y_position = (f32)arg3;
    actor.unk180 = (f32)arg3;
    actor.old_y_position = (f32)arg3;
    actor.z_position = (f32)arg4;
    actor.old_z_position = (f32)arg4;
    for (i = 0; i < D_800D3094; i++) {
        if ((D_800D3098[i].unk_14 == 0) &&
            (arg0 == ((s32)D_800D3098[i].unk_15 >> 2)) &&
            (arg1 == D_800D3098[i].unk_17) &&
            (func_150A1DA0(&actor, &D_800D3098[i], 0) == 0)) {
            return &D_800D3098[i];
        }
    }
    return NULL;
}

s32 func_150A1DA0(struct127 *, struct178 *, s32); /* extern */

s32 func_150A32B4(struct178 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    struct127 actor;

    actor.x_position = (f32)arg1;
    actor.y_position = (f32)arg2;
    actor.z_position = (f32)arg3;
    actor.old_z_position = (f32)arg3;
    actor.unk180 = (f32)arg2;
    actor.old_y_position = (f32)arg2;
    actor.old_x_position = (f32)arg1;
    if (func_150A1DA0(&actor, arg0, 0) == 0) {
        return 1;
    }
    return 0;
}

void func_150A3330(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    *arg1 = D_800D3098[arg0].unk_17;
    *arg2 = D_800D3098[arg0].unk_18.w;
    *arg3 = D_800D3098[arg0].unk_1C.w;
    *arg4 = D_800D3098[arg0].unk_20;
}
void func_150A3398(s32 arg0, u16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg1 & 1) {
        D_800D3098[arg0].unk_17 = arg2;
    }
    if (arg1 & 2) {
        D_800D3098[arg0].unk_18.w = arg3;
    }
    if (arg1 & 4) {
        D_800D3098[arg0].unk_1C.w = arg4;
    }
    if (arg1 & 8) {
        D_800D3098[arg0].unk_20 = arg5;
    }
}
void func_150A3444(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    D_800D3098[arg0].unk0 = arg1;
    D_800D3098[arg0].unk_2 = arg2;
    D_800D3098[arg0].unk4 = arg3;
}

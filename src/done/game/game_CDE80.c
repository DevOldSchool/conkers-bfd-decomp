#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CDE80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

typedef struct {
    s32 active;
    u8 model;
    u8 kind;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field2C;
    f32 field30;
    f32 field34;
    u8 pad38[0xAC];
    s16 radius;
    u8 padE6[0x9A];
    f32 field180;
    u8 pad184[0x1A8];
} GameCDE80Actor;

s32 func_150A1DA0(GameCDE80Actor *, s32, s32);
typedef struct {
    s16 x, y, z, radius;
    s16 height, depth;
    f32 pitch;
    f32 strength;
    u8 disabled, flags, conditions, mode;
    union {
        s32 word;
        struct {
            s16 unk_18;
            u8 unk_1A;
            u8 unk_1B;
        } part;
    } value;
    union {
        u32 word;
        struct {
            u8 unk_1C;
            u8 unk_1D;
            u8 unk_1E;
            u8 unk_1F;
        } part;
    } packed;
    u32 state;
    f32 pitchSin;
    f32 pitchCos;
    f32 yawSin;
    f32 yawCos;
} GameCDE80Zone;
extern u32 D_800D3094;
extern s32 D_800D3098;
extern s32 D_800DBFF0;
extern s32 D_80082FA0;
extern u8 D_800CC2D0;
extern u8 D_800C35EA;
extern u8 D_800DDF5C[];
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000FC18(s32, s16, s16, s16, s32);
void func_150A23E4(void *);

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
#define ZONE (&((GameCDE80Zone *)D_800D3098)[index])
void func_150A09D0(s32 arg0) {
    u32 index;
    s32 remaining;

    for (index = 0; index < D_800D3094; index++) {
        switch (ZONE->flags >> 2) {
        case 2:
            if (ZONE->state == 1) {
                ZONE->state ^= 3;
            } else if (ZONE->state == 2) {
                func_1000FC18((ZONE->packed.word >> 16) & 0xFFFF, ZONE->x, ZONE->y, ZONE->z, ZONE->value.word);
                ZONE->state = 0;
            }
            // RULE-EXCEPTION: operand order, the zone address arguments are index * 0x34 + D_800D3098 as in func_150A3058 (0x150A0AD8 addu $a1,$s0,$t4 and 0x150A0AEC addu $a0,$s0,$t5); the ZONE spelling scores 10 at each call, 20 at both
            if (D_800C35EA == 1 &&
                func_150A1DA0((GameCDE80Actor *)&D_800CC2D0, index * 0x34 + D_800D3098, 0) == 0) {
                func_150A23E4((void *)(index * 0x34 + D_800D3098));
            }
            break;
        case 7:
            if ((ZONE->flags & 3) == 3) {
                ZONE->state = 0;
            } else if (ZONE->state == 1) {
                ZONE->state = 2;
            } else if (ZONE->state == 2 && func_1000E46C(ZONE->mode, 0, ZONE->value.word, 0) != 0) {
                if (func_1000E46C(ZONE->mode, 100, ZONE->packed.word, 0) != 0) {
                    ZONE->state = 0;
                }
            }
            break;
        case 4:
            if (ZONE->mode != 9) {
                remaining = ZONE->packed.word & 0xFF;
                if (remaining != 0) {
                    if (ZONE->disabled == 0) {
                        remaining--;
                    } else {
                        remaining = 0;
                    }
                    ZONE->packed.word = (ZONE->packed.word & ~0xFF) | remaining;
                    if (remaining == 0) {
                        // RULE-EXCEPTION: once-used local, packed holds the reloaded word (0x150A0BD4 lw $v1,0x1C($v0)); inline and an unused declaration score 275; a function-scope copy or reusing remaining as (u32) also score 0 (plain s32 reuse 200)
                        u32 packed = ZONE->packed.word;

                        D_800DDF5C[(packed >> 8) & 0xFF] = 0;
                        ZONE->packed.word &= 0xFFFF0000;
                    }
                }
            }
            /* fallthrough */
        case 0:
            if (ZONE->mode == 12 && ZONE->disabled == 0) {
                s32 actorIndex;

                for (actorIndex = 0; actorIndex <= D_80082FA0; actorIndex++) {
                    GameCDE80Listener *actor = (GameCDE80Listener *)(D_800DBFF0 + actorIndex * 0x9A0);

                    actor->unk_93C = ZONE->x;
                    actor->unk_940 = ZONE->y;
                    actor->unk_944 = ZONE->z;
                    actor->unk_938 = ZONE->radius;
                    actor->unk_949 = ZONE->value.word;
                    actor->unk_948 = 1;
                }
            }
            break;
        }
    }
}
#undef ZONE

f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern f32 D_8009F5A0;
extern f32 D_8009F5A4;

void func_150A0D14(void *arg0) {
    f32 temp_fs0;

    temp_fs0 = *(f32 *)((u8 *)arg0 + 0xC) * D_8009F5A0;
    *(f32 *)((u8 *)arg0 + 0x24) = func_150AD78C(temp_fs0);
    *(f32 *)((u8 *)arg0 + 0x28) = func_150AD780(temp_fs0);
    temp_fs0 = *(f32 *)((u8 *)arg0 + 0x10) * D_8009F5A4;
    *(f32 *)((u8 *)arg0 + 0x2C) = func_150AD78C(temp_fs0);
    *(f32 *)((u8 *)arg0 + 0x30) = func_150AD780(temp_fs0);
}
typedef struct { s32 active; u8 model, kind; } GameCDE80ActorHeader;
extern u8 D_800CC2D0;
extern u32 D_800D3094;
extern s32 D_800D3098;
s32 func_150AD9A0(s32, s32, s32);
void func_15035808(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

void func_150A0D8C(void) {
    u32 zoneIndex;
    s32 offset;
    s32 actorIndex;
    GameCDE80Actor *actor;
    GameCDE80Zone *zone;
    s16 vertical;
    s32 distance;
    f32 edge;

    for (zoneIndex = 0, offset = 0; zoneIndex < D_800D3094; zoneIndex++, offset += 0x34) {
        zone = (GameCDE80Zone *)(D_800D3098 + offset);
        if (zone->disabled == 0 && (zone->flags >> 2) == 6) {
            for (actorIndex = 0; actorIndex != 25; actorIndex++) {
                actor = (GameCDE80Actor *)&D_800CC2D0 + actorIndex;
                if (actor->active == 0) {
                    continue;
                }
                if ((actor->kind == 0 || actor->kind == 1) && func_150A1DA0(actor, offset + D_800D3098, 1) == 0) {
                    zone = (GameCDE80Zone *)(D_800D3098 + offset);
                    vertical = actor->y - zone->y;
                    if (zone->mode == 0) {
                        distance = func_150AD9A0((s16)(actor->x - zone->x), vertical, (s16)(actor->z - zone->z));
                        zone = (GameCDE80Zone *)(D_800D3098 + offset);
                        if (distance < zone->radius) {
                            edge = zone->radius * 0.2f;
                            if (edge > 100.0f) {
                                edge = 100.0f;
                            }
                            func_15035808(2, actorIndex, zone->x, zone->y, zone->z, 0.0f, zone->strength, zone->radius - edge, zone->radius, 255.0f);
                        }
                    } else {
                        func_15035808(1, actorIndex, actor->x, actor->field180, actor->z, 0.0f, 0.0f, 100.0f, 150.0f, 255.0f);
                    }
                }
            }
        }
    }
}
s32 func_150A1040(s32 arg0) {
    return arg0 + 0x400;
}

void func_150A104C(u8 *arg0, u8 **arg1, s32 arg2) {
    GameCDE80Actor actor;
    u8 *entry;

    actor.x = *(f32 *)(arg0 + 0x2F8);
    actor.y = *(f32 *)(arg0 + 0x2FC);
    actor.z = *(f32 *)(arg0 + 0x300);
    actor.field180 = actor.y;
    actor.field2C = *(f32 *)(arg0 + 0x304);
    actor.field30 = *(f32 *)(arg0 + 0x308);
    actor.field34 = *(f32 *)(arg0 + 0x30C);
    *(f32 *)(arg0 + 0x364) = -10000.0f;
    *(s32 *)(arg0 + 0x84) &= ~0x40000;
    for (; arg2 != 0; arg2--, arg1++) {
        entry = *arg1;
        if (entry != 0 && func_150A1DA0(&actor, (s32)entry, 0) == 0) {
            entry = *arg1;
            if ((entry[0x15] >> 2) != 1) {
                continue;
            }
            switch (entry[0x17]) {
            case 2:
                *(f32 *)(arg0 + 0x364) = (f32)(*(s16 *)(entry + 2) + *(s16 *)(entry + 8));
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
extern u16 D_800D30D0[16];
extern u64 D_800D30B8[];
extern u64 D_800D30A0[];
extern u8 **D_800D3270;
extern s32 D_800D3274;
extern s32 D_800D3278;
extern u8 D_800DF0E0;
extern u8 D_800DF0E1;
extern s8 D_80041FD8;
extern u8 D_800E0B94;
extern s32 D_800BE9F0;
extern u8 D_800D30F0[];
u64 func_10026800(u64, u64);
u64 func_100268A4(u64, u64);
void func_1000D96C(s32, s32, s32);
void func_10023720(void);
void func_10023764(void);
void func_100267A0(s32, s32 *);
void func_1501D348(s32, s32, s32, s32, s32);
void func_15055C88(struct127 *);
void func_15080500(struct127 *, void *, s32, s32, s32);
void func_150806A8(s32);
void func_150829D8(struct127 *);
void func_150A104C(u8 *, u8 **, s32);
void func_150A24C0(void *, s32);
void func_1512D560(void *, s32, void *);
void func_151AE06C(struct127 *, void *);

struct GameA25D4Event;
void func_150A25D4(struct GameA25D4Event *, struct127 *, s32, s64);
#define ZONE (&((GameCDE80Zone *)D_800D3098)[i])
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
        func_150A104C((u8 *)camera, D_800D3270, D_800D3274);
    }
    x = arg0->x_position;
    y = arg0->y_position;
    z = arg0->z_position;
    if (arg0->unk127 != 0xFF) {
        func_150806A8(arg0->unk127);
    }
    func_150829D8(arg0);
    *(s16 *)&arg0->unk120 = -10000;
    D_800D3278 = 0;
    slotIndex = arg0 - (struct127 *)&D_800CC2D0;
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
            if (func_150A1DA0((GameCDE80Actor *)arg0, (s32)(i + (GameCDE80Zone *)D_800D3098), 0) == 0) {
                switch (ZONE->flags >> 2) {
                case 0:
                    if (camera != NULL && ZONE->mode != 12) {
                        func_1512D560(camera, 1, i + (GameCDE80Zone *)D_800D3098);
                        camera->zone = i;
                    }
                    break;
                case 1:
                    switch (ZONE->mode) {
                    case 0:
                        arg0->unkF8 &= ~4;
                        break;
                    case 1:
                        arg0->unkF8 &= ~2;
                        break;
                    case 2:
                        *(s16 *)&arg0->unk120 = ZONE->y + ZONE->height;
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

                            height = ZONE->y + ZONE->height;
                            flip = 0;
                            angle = ZONE->strength * 182.04445f;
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
                                if (ZONE->value.word != 0) {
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
                        if (ZONE->value.word != 0) {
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
                    func_150A23E4(i + (GameCDE80Zone *)D_800D3098);
                    break;
                case 7:
                    if (ZONE->state == 0) {
                        if (func_1000E46C(ZONE->mode, 100, ZONE->value.word, 0) != 0) {
                            if (func_1000E46C(ZONE->mode, 0, ZONE->packed.word, 0) != 0) {
                                ZONE->state = 1;
                            }
                        }
                    } else {
                        ZONE->state = 1;
                    }
                    break;
                case 14:
                    if (slot != 0xFF && !(prevBits & 1)) {
                        func_1000D96C(ZONE->mode, ZONE->value.word, ZONE->packed.word & 0xFF);
                        if (ZONE->mode) {
                            func_1000E46C(ZONE->mode, 0, ZONE->state & 0xFFFF, 0);
                        }
                    }
                    break;
                case 25:
                    if (ZONE->mode == 0) {
                        D_80041FD8 = ZONE->value.word;
                    }
                    break;
                case 4:
                    func_150A24C0(i + (GameCDE80Zone *)D_800D3098, slot);
                    break;
                case 8:
                    func_10023720();
                    func_100267A0(func_150A1040(0xB0000054), &word);
                    func_10023764();
                    if (func_150A1040(word) == 0x01090C2B && D_800C35EA == 0 && arg0->health != 0) {
                        // RULE-EXCEPTION: block-scoped local; without this block the constant 0xFF is loaded above the
                        // branch at 0x150A1BDC, but the ROM loads it below (0x150A1BE8) and leaves the delay slot at
                        // 0x150A1BF8 empty. The compare below reloads the zone table (0x150A1BC8)
                        GameCDE80Zone *zone = ZONE;

                        func_15172E7C((struct Game1A0100Actor *)arg0, zone->mode, zone->value.word);
                        if (D_800BE9F0 != ZONE->mode) {
                            arg0->immune = 0xFF;
                            arg0->unk1CC = arg0->y_position;
                        }
                    }
                    break;
                case 11:
                    func_15080500(arg0, i + (GameCDE80Zone *)D_800D3098, 1, ZONE->mode, ZONE->value.word);
                    break;
                case 12:
                    func_150A25D4((struct GameA25D4Event *)(i + (GameCDE80Zone *)D_800D3098), arg0, slot, prevBits);
                    break;
                case 3:
                    if (ZONE->mode == 5) {
                        func_151AE06C(arg0, i + (GameCDE80Zone *)D_800D3098);
                    }
                    break;
                case 13:
                    if (slot != 0xFF && !(prevBits & 1) && D_800E0B94 == 0 && arg0->health != 0 && D_800C35EA == 0) {
                        if (ZONE->mode == 0) {
                            ZONE->disabled = 1;
                        }
                        func_1501D348(D_800BE9F0, ZONE->value.word, 0, 0, 0);
                        ZONE->packed.word++;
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
#undef ZONE

s32 func_150AD960(s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* A zero result means the actor is in the zone or has crossed its plane. */
s32 func_150A1DA0(GameCDE80Actor *actor, s32 address, s32 useRadius) {
    s16 x, y, z, margin;
    s16 prevX, prevY, prevZ;
    f32 cos, sin;
    f32 temp, rotZ;
    f32 fraction;
    f32 prevTemp, prevRotZ;

#define ZONE ((GameCDE80Zone *)address)
    /* The US code reads the disabled flag before the two null checks. */
    if (ZONE->disabled == 1 || actor == NULL || address == 0) {
        return 1;
    }
    x = actor->x - ZONE->x;
    y = actor->y - ZONE->y;
    z = actor->z - ZONE->z;
    if (useRadius) {
        margin = actor->radius;
    } else {
        margin = 0;
    }

    if (!(ZONE->conditions & 1) || (s32)actor->y - actor->field180 <= 5.0f) {
        switch (ZONE->flags & 3) {
            case 0: /* Cylinder */
                if (ZONE->pitch > 0.01f || ZONE->strength > 0.01f) {
                    sin = ZONE->yawSin;
                    cos = ZONE->yawCos;
                    temp = x;
                    rotZ = z;
                    x = temp * cos - rotZ * sin;
                    rotZ = rotZ * cos + temp * sin;
                    sin = ZONE->pitchSin;
                    cos = ZONE->pitchCos;
                    temp = y;
                    z = rotZ * cos - temp * sin;
                    y = temp * cos + rotZ * sin;
                }
                if (func_150AD960(x, z, 0, 0) < ZONE->radius + margin && y > 0 && y < ZONE->height) {
                    return 0;
                }
                break;
            case 1: /* Sphere */
                if (func_150AD9A0(x, y, z) < ZONE->radius + margin) {
                    return 0;
                }
                break;
            case 2: /* Box */
                sin = ZONE->yawSin;
                cos = ZONE->yawCos;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                if (x >= ZONE->radius + margin || x <= -ZONE->radius - margin) {
                    break;
                }
                rotZ = rotZ * cos + temp * sin;
                sin = ZONE->pitchSin;
                cos = ZONE->pitchCos;
                temp = y;
                z = rotZ * cos - temp * sin;
                if (z >= ZONE->depth + margin || z <= -ZONE->depth - margin) {
                    break;
                }
                y = temp * cos + rotZ * sin;
                if (y < ZONE->height && y > 0) {
                    return 0;
                }
                break;
            case 3: /* Test where the segment crosses the plane from negative Z. */
                prevX = actor->field2C - ZONE->x;
                prevY = actor->field30 - ZONE->y;
                prevZ = actor->field34 - ZONE->z;
                sin = ZONE->yawSin;
                cos = ZONE->yawCos;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                prevTemp = prevX;
                prevRotZ = prevZ;
                prevX = prevTemp * cos - prevRotZ * sin;
                rotZ = rotZ * cos + temp * sin;
                prevRotZ = prevRotZ * cos + prevTemp * sin;
                sin = ZONE->pitchSin;
                cos = ZONE->pitchCos;
                temp = y;
                z = rotZ * cos - temp * sin;
                prevTemp = prevY;
                prevZ = prevRotZ * cos - prevTemp * sin;
                if (prevZ < 0 && z >= 0) {
                    y = temp * cos + rotZ * sin;
                    prevY = prevTemp * cos + prevRotZ * sin;
                    fraction = (f32)prevZ / (prevZ - z);
                    if (fabsf(prevX + fraction * (x - prevX)) < ZONE->radius) {
                        temp = prevY + fraction * (y - prevY);
                        if (temp >= 0.0f && temp < ZONE->height) {
                            return 0;
                        }
                    }
                }
                break;
        }
    }
    return 1;
#undef ZONE
}

void func_150A23E4(void *arg0) {
    GameCDE80Zone *zone = arg0;

    if (zone->state == 0) {
        s32 flags;
        s32 farFlags;
        u32 packed;
        u8 mode;

        farFlags = 0;
        flags = 8;
        if (!(zone->flags & 3)) {
            farFlags = 0x8000;
        }
        mode = zone->mode;
        if ((mode >> 7) != 0) {
            flags = 0x108;
        }
        packed = zone->packed.word;
        func_1000FA64(packed >> 16, zone->x, zone->y, zone->z, (mode & 0x7F) * 0x147,
                      zone->value.word | farFlags, (u16)packed, 0, 0, 0, flags, 0);
        zone->state = 1;
    } else {
        zone->state = 1;
    }
}
s32 func_15183290(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_150A24C0(void *arg0, s32 arg1) {
    GameCDE80Zone *zone = arg0;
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
    if ((zone->packed.word & 0xFF) == 0 || zone->mode == 9) {
        mode = zone->mode;
        low18 = zone->value.word & 0xFF;
        half18 = zone->value.part.unk_18;
        byte1A = zone->value.part.unk_1A;
        byte1C = zone->packed.part.unk_1C;
        byte1D = zone->packed.part.unk_1D;
        state = zone->state;
        result = func_15183290(zone->x, zone->y + byte1D * 16, zone->z, low18, mode, zone->radius, arg1, half18, byte1A, byte1C, state);
        if (result != -1 && zone->mode != 9) {
            zone->packed.word = (result << 8) | 0xF0 | (zone->packed.word & 0xFFFF0000);
        }
    } else {
        count = zone->packed.word & 0xFF;
        if (count < 2) {
            count = 2;
        }
        zone->packed.word = (zone->packed.word & ~0xFF) | count;
    }
}
typedef struct GameA25D4Event {
    u8 pad0[0x17];
    u8 type;
    s32 value18;
    s32 value1C;
    s32 value20;
} GameA25D4Event;

typedef struct GameA25D4Color {
    u8 r;
    u8 g;
    u8 b;
} GameA25D4Color;

void func_150E7290(s32, s32, s32);
void func_150E68B0(void *, s32, void *, u8);
void func_10010344(s32, void *, s32, s32, s32);
void func_151C8674(void *, s32);
void func_1515F270(void *, void *);
void func_151CE51C(void *, void *);
extern GameA25D4Color D_800D9EB8[];
extern u8 D_800D3090;
extern s32 D_800BE9E4;

void func_150A25D4(GameA25D4Event *event, struct127 *actor, s32 slot, s64 prevBits) {
    GameA25D4Color *color;

    switch (event->type) {
    case 0:
        break;
    case 1:
        if (slot != 0xFF) {
            func_150E7290(slot, 0xFF, 0);
        }
        break;
    case 2:
        if (slot != 0xFF) {
            color = &D_800D9EB8[slot];
            color->r = event->value18;
            color->g = event->value1C;
            color->b = event->value20;
        }
        break;
    case 3:
        if (slot != 0xFF) {
            func_150E68B0(actor, slot, event, event->value18);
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
extern u32 D_800D3094;
extern s32 D_800D3098;

void func_150A278C(void *arg0) {
    s32 offset;
    u32 index;
    u8 *entry;

    if (*(u8 *)((u8 *)arg0 + 0x65) == 0) {
        index = 0;
        offset = 0;
        if (D_800D3094 != 0) {
            do {
                if (((*(u8 *)((u8 *)D_800D3098 + offset + 0x15) >> 2) == 8) &&
                    (func_150A1DA0(arg0, offset + D_800D3098, 0) == 0)) {
                    entry = (u8 *)D_800D3098 + offset;
                    func_15172E7C(arg0, entry[0x17], *(s32 *)(entry + 0x18));
                }
                index++;
                offset += 0x34;
            } while (index < D_800D3094);
        }
    }
}
u64 func_100268A4(u64, u64);
extern u8 D_800D30F0[];

void func_150A2864(u32 arg0, s32 arg1) {
    s32 i;

    arg0 &= 0xFFF;
    if (arg0 < D_800D3094) {
        ((GameCDE80Zone *)D_800D3098)[arg0].disabled = arg1;
    }
    if (arg1 == 1) {
        for (i = 0; i < 16; i++) {
            ((u64 (*)[3])D_800D30F0)[i][arg0 >> 6] &= ~func_100268A4(1, arg0 & 0x3F);
        }
    }
}

void func_150A2940(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    u32 temp_t6;

    arg0 &= 0xFFF;
    temp_t6 = arg0;
    if (temp_t6 < (u32) D_800D3094) {
        if (arg1 != -1) {
            *(s32 *)((u8 *)(D_800D3098 + (temp_t6 * 0x34)) + 0x18) = arg1;
        }
        temp_v0 = temp_t6 * 0x34;
        if (arg2 != -1) {
            *(s8 *)((u8 *)(D_800D3098 + temp_v0) + 0x17) = arg2;
        }
        *(s32 *)((u8 *)(D_800D3098 + temp_v0) + 0x1C) = 0;
    }
}
u64 func_10026800(u64, u64);
extern u16 D_800D2340;
extern u8 D_800CC2D0;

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
    return func_150A1DA0((GameCDE80Actor *)&D_800CC2D0 + arg0, arg1 * 0x34 + D_800D3098, 1);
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
                func_150A1DA0((GameCDE80Actor *)((u8 *)&D_800CC2D0 + arg0 * 0x32C),
                               index * 0x34 + D_800D3098, 1) == 0) {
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
    GameCDE80Actor actor;

    source = (u8 *) (D_800DBFF0 + (arg0 * 0x9A0));
    arg1 &= 0xFFF;
    if ((u32) D_800D3094 < (u32)arg1) {
        return 1;
    }
    actor.x = *(f32 *) (source + 0x2F8);
    actor.y = *(f32 *) (source + 0x2FC);
    actor.z = *(f32 *) (source + 0x300);
    actor.field180 = actor.y;
    actor.field2C = *(f32 *) (source + 0x304);
    actor.field30 = *(f32 *) (source + 0x308);
    actor.field34 = *(f32 *) (source + 0x30C);
    return func_150A1DA0(&actor, ((u32)arg1 * 0x34) + D_800D3098, 0);
}

/* Test which side of the rotated zone plane contains the point. */
s32 func_150A2E4C(s32 address, f32 x, f32 y, f32 z) {
    f32 sin;
    f32 cos;
    f32 originalX;
    f32 rotZ;
    f32 rotY;

#define ZONE ((GameCDE80Zone *)address)
    x -= ZONE->x;
    y -= ZONE->y;
    /* At 0x150A2E88 the US code subtracts zone Z from the adjusted Y. */
    z = y - ZONE->z;
    sin = ZONE->yawSin;
    cos = ZONE->yawCos;
    /* Same yaw rotation as func_150A1DA0. Only its Z result reaches the pitch test. */
    originalX = x;
    x = originalX * cos - z * sin;
    rotZ = z * cos + originalX * sin;
    sin = ZONE->pitchSin;
    cos = ZONE->pitchCos;
    rotY = rotZ * cos - y * sin;
#undef ZONE
    if (0.0f >= rotY) {
        return 1;
    }
    return 0;
}

s32 func_150A2E4C(s32, f32, f32, f32);
extern u8 D_800CC2D0;

s32 func_150A2EE4(s32 arg0, s32 arg1) {
    GameCDE80Actor *actor;

    arg1 &= 0xFFF;
    if (D_800D3094 < (u32)arg1) {
        return 1;
    }
    if ((((GameCDE80Zone *)D_800D3098)[arg1].flags & 3) == 3) {
        actor = (GameCDE80Actor *)&D_800CC2D0 + arg0;
        return func_150A2E4C(arg1 * 0x34 + D_800D3098, actor->x, actor->y, actor->z);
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
    if ((((GameCDE80Zone *)D_800D3098)[arg1].flags & 3) == 3) {
        return func_150A2E4C(arg1 * 0x34 + D_800D3098, *(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x2FC), *(f32 *)(actor + 0x300));
    }
    return 0;
}
typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xC];
    f32 field2C;
    f32 field30;
    f32 field34;
    u8 pad38[0x148];
    f32 field180;
    u8 pad184[0x1A8];
} GameCDE80Actor3058;

s32 func_150A3058(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    u32 i;
    GameCDE80Actor actor;
    u8 *entry;

    actor.x = (f32)arg1;
    actor.field2C = (f32)arg1;
    actor.y = (f32)arg2;
    actor.field180 = (f32)arg2;
    actor.field30 = (f32)arg2;
    actor.z = (f32)arg3;
    actor.field34 = (f32)arg3;
    for (i = 0; i < D_800D3094; i++) {
        entry = (u8 *)D_800D3098 + i * 0x34;
        if ((entry[0x14] == 0) &&
            (((s32)entry[0x15] >> 2) == 3) &&
            (arg0 == entry[0x17]) &&
            (func_150A1DA0(&actor, i * 0x34 + D_800D3098, 0) == 0)) {
            return 1;
        }
    }
    return 0;
}
s32 func_150A3194(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    GameCDE80Actor actor;
    u8 *entry;

    actor.x = (f32)arg2;
    actor.field2C = (f32)arg2;
    actor.y = (f32)arg3;
    actor.field180 = (f32)arg3;
    actor.field30 = (f32)arg3;
    actor.z = (f32)arg4;
    actor.field34 = (f32)arg4;
    for (i = 0; i < D_800D3094; i++) {
        entry = (u8 *)D_800D3098 + i * 0x34;
        if ((entry[0x14] == 0) &&
            (arg0 == ((s32)entry[0x15] >> 2)) &&
            (arg1 == entry[0x17]) &&
            (func_150A1DA0(&actor, i * 0x34 + D_800D3098, 0) == 0)) {
            return i * 0x34 + D_800D3098;
        }
    }
    return 0;
}

s32 func_150A1DA0(GameCDE80Actor *, s32, s32); /* extern */

s32 func_150A32B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    GameCDE80Actor actor;

    actor.x = (f32)arg1;
    actor.y = (f32)arg2;
    actor.z = (f32)arg3;
    actor.field34 = (f32)arg3;
    actor.field180 = (f32)arg2;
    actor.field30 = (f32)arg2;
    actor.field2C = (f32)arg1;
    if (func_150A1DA0(&actor, arg0, 0) == 0) {
        return 1;
    }
    return 0;
}
extern s32 D_800D3098;

void func_150A3330(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    s32 temp_v0;

    temp_v0 = arg0 * 0x34;
    *arg1 = (s32) *(u8 *)((u8 *)(D_800D3098 + temp_v0) + 0x17);
    *arg2 = *(s32 *)((u8 *)(D_800D3098 + temp_v0) + 0x18);
    *arg3 = *(s32 *)((u8 *)(D_800D3098 + temp_v0) + 0x1C);
    *arg4 = *(s32 *)((u8 *)(D_800D3098 + temp_v0) + 0x20);
}
void func_150A3398(s32 arg0, u16 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg1 & 1) {
        *(s8 *)((u8 *)(D_800D3098 + (arg0 * 0x34)) + 0x17) = arg2;
    }
    if (arg1 & 2) {
        *(s32 *)((u8 *)(D_800D3098 + (arg0 * 0x34)) + 0x18) = arg3;
    }
    if (arg1 & 4) {
        *(s32 *)((u8 *)(D_800D3098 + (arg0 * 0x34)) + 0x1C) = arg4;
    }
    if (arg1 & 8) {
        *(s32 *)((u8 *)(D_800D3098 + (arg0 * 0x34)) + 0x20) = arg5;
    }
}
void func_150A3444(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 offset;

    offset = arg0 * 0x34;
    *(s16 *)(D_800D3098 + offset) = arg1;
    *(s16 *)(D_800D3098 + offset + 2) = arg2;
    *(s16 *)(D_800D3098 + offset + 4) = arg3;
}

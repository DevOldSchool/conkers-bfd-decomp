#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_CDE80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

s32 func_150A1DA0(struct127 *, struct178 *, s32);
s32 func_1000E46C(s32, s32, s32, s32);
void func_1000FC18(s32, s16, s16, s16, s32);
void func_150A23E4(struct178 *);

void func_150A09D0(s32 arg0) {
    u32 index;
    s32 remaining;

    for (index = 0; index < D_800D3094; index++) {
        switch (D_800D3098[index].kindAndShape >> 2) {
        case ZONE_KIND_SOUND:
            if (D_800D3098[index].unk_20 == 1) {
                D_800D3098[index].unk_20 ^= 3;
            } else if (D_800D3098[index].unk_20 == 2) {
                func_1000FC18((D_800D3098[index].unk_1C.w >> 16) & 0xFFFF, D_800D3098[index].x, D_800D3098[index].y, D_800D3098[index].z, D_800D3098[index].unk_18.w);
                D_800D3098[index].unk_20 = 0;
            }
            if (D_800C35EA[0] == 1 && func_150A1DA0(D_800CC2D0, (&D_800D3098[index]), 0) == 0) {
                func_150A23E4((&D_800D3098[index]));
            }
            break;
        case ZONE_KIND_TUNE_CHANNEL:
            if ((D_800D3098[index].kindAndShape & 3) == 3) {
                D_800D3098[index].unk_20 = 0;
            } else if (D_800D3098[index].unk_20 == 1) {
                D_800D3098[index].unk_20 = 2;
            } else if (D_800D3098[index].unk_20 == 2 && func_1000E46C(D_800D3098[index].unk_17, 0, D_800D3098[index].unk_18.w, 0) != 0) {
                if (func_1000E46C(D_800D3098[index].unk_17, 100, D_800D3098[index].unk_1C.w, 0) != 0) {
                    D_800D3098[index].unk_20 = 0;
                }
            }
            break;
        case ZONE_KIND_MINI_SHAPE:
            if (D_800D3098[index].unk_17 != 9) {
                remaining = D_800D3098[index].unk_1C.w & 0xFF;
                if (remaining != 0) {
                    if (D_800D3098[index].disabled == 0) {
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
        case ZONE_KIND_CAMERA:
            if (D_800D3098[index].unk_17 == 12 && D_800D3098[index].disabled == 0) {
                s32 actorIndex;

                for (actorIndex = 0; actorIndex <= D_80082FA0; actorIndex++) {
                    struct108 *actor = &D_800DBFF0[actorIndex];

                    actor->keepOutX = D_800D3098[index].x;
                    actor->keepOutY = D_800D3098[index].y;
                    actor->keepOutZ = D_800D3098[index].z;
                    actor->keepOutRadius = D_800D3098[index].halfWidth;
                    actor->unk_949 = D_800D3098[index].unk_18.w;
                    actor->keepOutActive = 1;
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

    temp_fs0 = arg0->pitch * 0.017453292f;
    arg0->sinPitch = func_150AD78C(temp_fs0);
    arg0->cosPitch = func_150AD780(temp_fs0);
    temp_fs0 = arg0->yaw * 0.017453292f;
    arg0->sinYaw = func_150AD78C(temp_fs0);
    arg0->cosYaw = func_150AD780(temp_fs0);
}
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
        if (zone->disabled == 0 && (zone->kindAndShape >> 2) == ZONE_KIND_REFLECTION) {
            for (actorIndex = 0; actorIndex != 25; actorIndex++) {
                actor = D_800CC2D0 + actorIndex;
                if (actor->interaction_state == 0) {
                    continue;
                }
                if ((actor->unk5 == 0 || actor->unk5 == 1) && func_150A1DA0(actor, (struct178 *)(offset + (u32)D_800D3098), 1) == 0) {
                    zone = (struct178 *)((u8 *)D_800D3098 + offset);
                    vertical = actor->y_position - zone->y;
                    if (zone->unk_17 == 0) {
                        distance = func_150AD9A0((s16)(actor->x_position - zone->x), vertical, (s16)(actor->z_position - zone->z));
                        zone = (struct178 *)((u8 *)D_800D3098 + offset);
                        if (distance < zone->halfWidth) {
                            edge = zone->halfWidth * 0.2f;
                            if (edge > 100.0f) {
                                edge = 100.0f;
                            }
                            func_15035808(2, actorIndex, zone->x, zone->y, zone->z, 0.0f, zone->yaw, zone->halfWidth - edge, zone->halfWidth, 255.0f);
                        }
                    } else {
                        func_15035808(1, actorIndex, actor->x_position, actor->groundY, actor->z_position, 0.0f, 0.0f, 100.0f, 150.0f, 255.0f);
                    }
                }
            }
        }
    }
}
s32 func_150A1040(s32 arg0) {
    return arg0 + 0x400;
}

void func_150A104C(struct108 *arg0, struct178 **arg1, s32 arg2) {
    struct127 actor;
    struct178 *entry;

    actor.x_position = arg0->position.x;
    actor.y_position = arg0->position.y;
    actor.z_position = arg0->position.z;
    actor.groundY = actor.y_position;
    actor.old_x_position = arg0->previousPosition.x;
    actor.old_y_position = arg0->previousPosition.y;
    actor.old_z_position = arg0->previousPosition.z;
    arg0->waterYOverride = -10000.0f;
    arg0->unk84 &= ~0x40000;
    for (; arg2 != 0; arg2--, arg1++) {
        entry = *arg1;
        if (entry != NULL && func_150A1DA0(&actor, entry, 0) == 0) {
            entry = *arg1;
            if ((entry->kindAndShape >> 2) != ZONE_KIND_CHARACTER_FLAGS) {
                continue;
            }
            switch (entry->unk_17) {
            case 2:
                arg0->waterYOverride = (f32)(entry->height + entry->y);
                break;
            case 0:
                arg0->unk84 |= 0x40000;
                break;
            case 6:
                arg0->unk84 &= ~0x40000;
                break;
            }
        }
    }
}
typedef struct GameCDE80Mask {
    u64 words[3];
} GameCDE80Mask;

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


u64 __ull_rshift(u64, u64);
u64 __ll_lshift(u64, u64);
void func_1000D96C(s32, s32, s32);
void __osPiGetAccess(void);
void __osPiRelAccess(void);
void osPiRawReadIo(s32, s32 *);
void func_1501D348(s32, s32, s32, s32, s32);
void func_15055C88(struct127 *);
void func_15080500(struct127 *, struct178 *, s32, s32, s32);
void func_150806A8(s32);
void func_150829D8(struct127 *);
void func_150A104C(struct108 *, struct178 **, s32);
void func_150A24C0(struct178 *, s32);
void camera_push_command(void *, s32, void *);
void func_151AE06C(struct127 *, void *);

void func_150A25D4(struct178 *, struct127 *, s32, s64);
void func_150A11C4(struct127 *actor) {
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
    VolumeBounds *box;
    u64 bits;
    u64 prevBits;
    GameCDE80Rider *rider;
    u16 angle;
    s32 flip;
    u16 *entry;
    s32 slotIndex;
    s32 word;

    best = 1000;
    slot = actor->playerIndex;
    camera = (GameCDE80Camera *)actor->camera;
    if (camera == NULL) {
        slot = 0xFF;
    } else if (D_800D3274 != 0) {
        func_150A104C((struct108 *)camera, D_800D3270, D_800D3274);
    }
    x = actor->x_position;
    y = actor->y_position;
    z = actor->z_position;
    if (actor->playerIndex != 0xFF) {
        func_150806A8(actor->playerIndex);
    }
    func_150829D8(actor);
    actor->minWaterY = -10000;
    D_800D3278 = 0;
    slotIndex = actor - D_800CC2D0;
    found = 0;
    if (slotIndex < 16) {
        entry = &D_800D30D0[slotIndex];
        if (*entry > 0) {
            box = &D_800D309C[*entry - 1];
            if (box->minX < x && x < box->maxX && box->minY < y && y < box->maxY && box->minZ < z && z < box->maxZ) {
                for (i = 0; i < 3; i++) {
                    mask.words[i] = box->mask[i];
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
                    mask.words[k] &= box->mask[k];
                }
                if (slotIndex < 16 && box->count < best) {
                    D_800D30D0[slotIndex] = i + 1;
                    best = box->count;
                }
            } else {
                *current ^= __ll_lshift(1, i - base);
            }
        }
        bits = __ull_rshift(bits, 1);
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
            if (func_150A1DA0(actor, (&D_800D3098[i]), 0) == 0) {
                switch (D_800D3098[i].kindAndShape >> 2) {
                case ZONE_KIND_CAMERA:
                    if (camera != NULL && D_800D3098[i].unk_17 != 12) {
                        camera_push_command(camera, 1, (&D_800D3098[i]));
                        camera->zone = i;
                    }
                    break;
                case ZONE_KIND_CHARACTER_FLAGS:
                    switch (D_800D3098[i].unk_17) {
                    case 0:
                        actor->unkF8 &= ~4;
                        break;
                    case 1:
                        actor->unkF8 &= ~2;
                        break;
                    case 2:
                        actor->minWaterY = D_800D3098[i].y + D_800D3098[i].height;
                        break;
                    case 3:
                        actor->unkF8 |= 2;
                        break;
                    case 4:
                        func_15055C88(actor);
                        break;
                    case 5:
                        rider = (GameCDE80Rider *)actor->extension;
                        if (rider->zone == 0 && actor->stunned == 0 && actor->health != 0 && actor->disable_run == 0 &&
                            (rider->unk11A == 0 || D_800BE9F0 == LEVEL_THE_WINDMILL) && actor->unk44 > 8.0f) {
                            f32 height;

                            height = D_800D3098[i].y + D_800D3098[i].height;
                            flip = 0;
                            angle = D_800D3098[i].yaw * 182.04445f;
                            angle -= rider->angle;
                            if (height < actor->y_position + 250.0f && actor->heightAboveGround == 0.0f) {
                                angle -= 0x8000;
                                flip = 1;
                            }
                            if (angle > 0x2000 && angle < 0x6000) {
                                rider->flip = flip;
                                ((GameCDE80Rider *)actor->extension)->unk96 = 0;
                                actor->disable_jump = 0x12;
                                ((GameCDE80Rider *)actor->extension)->zone = i + 1;
                                if (D_800D3098[i].unk_18.w != 0) {
                                    rider = (GameCDE80Rider *)actor->extension;
                                    rider->zone |= 0x80;
                                }
                            }
                        }
                        break;
                    case 6:
                        actor->unkF8 |= 4;
                        break;
                    case 7:
                        actor->unkF4 |= 0x100000;
                        break;
                    case 8:
                        if (D_800D3098[i].unk_18.w != 0) {
                            D_800DF0E1 |= 1 << slotIndex;
                        } else {
                            D_800DF0E0 |= 1 << slotIndex;
                        }
                        break;
                    case 9:
                        actor->unkF8 |= 0x08000000;
                        break;
                    }
                    break;
                case ZONE_KIND_SOUND:
                    func_150A23E4((&D_800D3098[i]));
                    break;
                case ZONE_KIND_TUNE_CHANNEL:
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
                case ZONE_KIND_TUNE:
                    if (slot != 0xFF && !(prevBits & 1)) {
                        func_1000D96C(D_800D3098[i].unk_17, D_800D3098[i].unk_18.w, D_800D3098[i].unk_1C.w & 0xFF);
                        if (D_800D3098[i].unk_17) {
                            func_1000E46C(D_800D3098[i].unk_17, 0, D_800D3098[i].unk_20 & 0xFFFF, 0);
                        }
                    }
                    break;
                case ZONE_KIND_AUDIO_CONTROL:
                    if (D_800D3098[i].unk_17 == 0) {
                        D_80041FD8 = D_800D3098[i].unk_18.w;
                    }
                    break;
                case ZONE_KIND_MINI_SHAPE:
                    func_150A24C0((&D_800D3098[i]), slot);
                    break;
                case ZONE_KIND_WARP:
                    __osPiGetAccess();
                    osPiRawReadIo(func_150A1040(0xB0000054), &word);
                    __osPiRelAccess();
                    if (func_150A1040(word) == 0x01090C2B && D_800C35EA[0] == 0 && actor->health != 0) {
                        // RULE-EXCEPTION: block-scoped local; without this block the constant 0xFF is loaded above the
                        // branch at 0x150A1BDC, but the ROM loads it below (0x150A1BE8) and leaves the delay slot at
                        // 0x150A1BF8 empty. The compare below reloads the zone table (0x150A1BC8). The table comes first in the
                        // address sum at 0x150A1BB8 (addu $v0,$t5,$s0); (&D_800D3098[i]) here puts the index first and swaps the operands
                        struct178 *zone = &D_800D3098[0] + i;

                        func_15172E7C(actor, zone->unk_17, zone->unk_18.w);
                        if (D_800BE9F0 != D_800D3098[i].unk_17) {
                            actor->immune = 0xFF;
                            actor->fallStartY = actor->y_position;
                        }
                    }
                    break;
                case ZONE_KIND_CONTEXT:
                    func_15080500(actor, (&D_800D3098[i]), 1, D_800D3098[i].unk_17, D_800D3098[i].unk_18.w);
                    break;
                case ZONE_KIND_EFFECT:
                    func_150A25D4((&D_800D3098[i]), actor, slot, prevBits);
                    break;
                case ZONE_KIND_NEUTRAL:
                    if (D_800D3098[i].unk_17 == 5) {
                        func_151AE06C(actor, (&D_800D3098[i]));
                    }
                    break;
                case ZONE_KIND_CUTSCENE:
                    if (slot != 0xFF && !(prevBits & 1) && D_800E0B94 == 0 && actor->health != 0 && D_800C35EA[0] == 0) {
                        if (D_800D3098[i].unk_17 == 0) {
                            D_800D3098[i].disabled = 1;
                        }
                        func_1501D348(D_800BE9F0, D_800D3098[i].unk_18.w, 0, 0, 0);
                        D_800D3098[i].unk_1C.w++;
                    }
                    break;
                }
                if (previous != NULL) {
                    *previous |= __ll_lshift(1, i - base);
                }
            }
        }
        bits = __ull_rshift(bits, 1);
        prevBits = __ull_rshift(prevBits, 1);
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

    /* The US code reads zone->disabled before the two null checks. */
    if (zone->disabled == 1 || actor == NULL || zone == NULL) {
        return 1;
    }
    x = actor->x_position - zone->x;
    y = actor->y_position - zone->y;
    z = actor->z_position - zone->z;
    if (useRadius) {
        margin = actor->collisionRadius;
    } else {
        margin = 0;
    }

    if (!(zone->flags & 1) || (s32)actor->y_position - actor->groundY <= 5.0f) {
        switch (zone->kindAndShape & 3) {
            case 0: /* Cylinder */
                if (zone->pitch > 0.01f || zone->yaw > 0.01f) {
                    sin = zone->sinYaw;
                    cos = zone->cosYaw;
                    temp = x;
                    rotZ = z;
                    x = temp * cos - rotZ * sin;
                    rotZ = rotZ * cos + temp * sin;
                    sin = zone->sinPitch;
                    cos = zone->cosPitch;
                    temp = y;
                    z = rotZ * cos - temp * sin;
                    y = temp * cos + rotZ * sin;
                }
                if (func_150AD960(x, z, 0, 0) < zone->halfWidth + margin && y > 0 && y < zone->height) {
                    return 0;
                }
                break;
            case 1: /* Sphere */
                if (func_150AD9A0(x, y, z) < zone->halfWidth + margin) {
                    return 0;
                }
                break;
            case 2: /* Box */
                sin = zone->sinYaw;
                cos = zone->cosYaw;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                if (x >= zone->halfWidth + margin || x <= -zone->halfWidth - margin) {
                    break;
                }
                rotZ = rotZ * cos + temp * sin;
                sin = zone->sinPitch;
                cos = zone->cosPitch;
                temp = y;
                z = rotZ * cos - temp * sin;
                if (z >= zone->halfDepth + margin || z <= -zone->halfDepth - margin) {
                    break;
                }
                y = temp * cos + rotZ * sin;
                if (y < zone->height && y > 0) {
                    return 0;
                }
                break;
            case 3: /* Test where the segment crosses the plane from negative Z. */
                prevX = actor->old_x_position - zone->x;
                prevY = actor->old_y_position - zone->y;
                prevZ = actor->old_z_position - zone->z;
                sin = zone->sinYaw;
                cos = zone->cosYaw;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                prevTemp = prevX;
                prevRotZ = prevZ;
                prevX = prevTemp * cos - prevRotZ * sin;
                rotZ = rotZ * cos + temp * sin;
                prevRotZ = prevRotZ * cos + prevTemp * sin;
                sin = zone->sinPitch;
                cos = zone->cosPitch;
                temp = y;
                z = rotZ * cos - temp * sin;
                prevTemp = prevY;
                prevZ = prevRotZ * cos - prevTemp * sin;
                if (prevZ < 0 && z >= 0) {
                    y = temp * cos + rotZ * sin;
                    prevY = prevTemp * cos + prevRotZ * sin;
                    fraction = (f32)prevZ / (prevZ - z);
                    if (fabsf(prevX + fraction * (x - prevX)) < zone->halfWidth) {
                        temp = prevY + fraction * (y - prevY);
                        if (temp >= 0.0f && temp < zone->height) {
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
        if (!(zone->kindAndShape & 3)) {
            farFlags = 0x8000;
        }
        mode = zone->unk_17;
        if ((mode >> 7) != 0) {
            flags = 0x108;
        }
        packed = zone->unk_1C.w;
        func_1000FA64(packed >> 16, zone->x, zone->y, zone->z, (mode & 0x7F) * 0x147,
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
        result = func_15183290(zone->x, zone->y + byte1D * 16, zone->z, low18, mode, zone->halfWidth, arg1, half18, byte1A, byte1C, state);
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

void func_150A278C(struct127 *actor) {
    u32 index;

    if (actor->parentIndexPlusOne == 0) {
        index = 0;
        if (D_800D3094 != 0) {
            do {
                if (((D_800D3098[index].kindAndShape >> 2) == ZONE_KIND_WARP) &&
                    (func_150A1DA0(actor, &D_800D3098[index], 0) == 0)) {
                    func_15172E7C(actor, D_800D3098[index].unk_17, D_800D3098[index].unk_18.w);
                }
                index++;
            } while (index < D_800D3094);
        }
    }
}
u64 __ll_lshift(u64, u64);

void func_150A2864(u32 arg0, s32 disabled) {
    s32 i;

    arg0 &= 0xFFF;
    if (arg0 < D_800D3094) {
        D_800D3098[arg0].disabled = disabled;
    }
    if (disabled == 1) {
        for (i = 0; i < 16; i++) {
            ((u64 (*)[3])D_800D30F0)[i][arg0 >> 6] &= ~__ll_lshift(1, arg0 & 0x3F);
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
u64 __ull_rshift(u64, u64);

s32 func_150A29C8(u32 arg0, u32 arg1) {
    arg1 &= 0xFFF;
    if (D_800D3094 < arg1) {
        return 1;
    }
    if (arg0 < 0x10U && (D_800D2340 & (1 << arg0))) {
        if (__ull_rshift(((u64 (*)[3])D_800D30F0)[arg0][arg1 >> 6], arg1 & 0x3F) & 1) {
            return 0;
        }
        return 1;
    }
    return func_150A1DA0(D_800CC2D0 + arg0, &D_800D3098[arg1], 1);
}
u64 __ull_rshift(u64, u64);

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
                if (__ull_rshift(((u64 (*)[3])D_800D30F0)[arg0][index >> 6], index & 0x3F) & 1) {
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

u64 __ull_rshift(u64, u64);

s32 func_150A2CA4(s32 arg0) {
    s32 i;
    u32 index;

    arg0 &= 0xFFF;
    index = arg0;

    if (D_800D3094 < index) {
        return -1;
    }
    for (i = 0; i != 16; i++) {
        if (D_800D2138.playerMask & (1 << i)) {
            if (__ull_rshift(((u64 (*)[3])D_800D30F0)[i][index >> 6], index & 0x3F) & 1) {
                return i;
            }
        }
    }
    return -1;
}

s32 func_150A2D84(s32 arg0, s32 arg1) {
    struct108 *source;
    struct127 actor;

    source = &D_800DBFF0[arg0];
    arg1 &= 0xFFF;
    if ((u32) D_800D3094 < (u32)arg1) {
        return 1;
    }
    actor.x_position = source->position.x;
    actor.y_position = source->position.y;
    actor.z_position = source->position.z;
    actor.groundY = actor.y_position;
    actor.old_x_position = source->previousPosition.x;
    actor.old_y_position = source->previousPosition.y;
    actor.old_z_position = source->previousPosition.z;
    return func_150A1DA0(&actor, &D_800D3098[arg1], 0);
}

/* Test which side of the rotated zone plane contains the point. */
s32 func_150A2E4C(struct178 *zone, f32 x, f32 y, f32 z) {
    f32 sin;
    f32 cos;
    f32 originalX;
    f32 rotZ;
    f32 rotY;

    x -= zone->x;
    y -= zone->y;
    /* At 0x150A2E88 the US code subtracts zone Z from the adjusted Y. */
    z = y - zone->z;
    sin = zone->sinYaw;
    cos = zone->cosYaw;
    /* Same yaw rotation as func_150A1DA0. Only its Z result reaches the pitch test. */
    originalX = x;
    x = originalX * cos - z * sin;
    rotZ = z * cos + originalX * sin;
    sin = zone->sinPitch;
    cos = zone->cosPitch;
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
    if ((D_800D3098[arg1].kindAndShape & 3) == 3) {
        actor = D_800CC2D0 + arg0;
        return func_150A2E4C(&D_800D3098[arg1], actor->x_position, actor->y_position, actor->z_position);
    }
    return 0;
}

s32 func_150A2FA4(s32 arg0, s32 arg1) {
    struct108 *actor;

    actor = &D_800DBFF0[arg0];
    arg1 &= 0xFFF;
    if (D_800D3094 < arg1) {
        return 1;
    }
    if ((D_800D3098[arg1].kindAndShape & 3) == 3) {
        return func_150A2E4C(&D_800D3098[arg1], actor->position.x, actor->position.y, actor->position.z);
    }
    return 0;
}
s32 func_150A3058(s32 arg0, s16 x, s16 y, s16 z) {
    u32 i;
    struct127 actor;

    actor.x_position = (f32)x;
    actor.old_x_position = (f32)x;
    actor.y_position = (f32)y;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.z_position = (f32)z;
    actor.old_z_position = (f32)z;
    for (i = 0; i < D_800D3094; i++) {
        if ((D_800D3098[i].disabled == 0) &&
            (((s32)D_800D3098[i].kindAndShape >> 2) == ZONE_KIND_NEUTRAL) &&
            (arg0 == D_800D3098[i].unk_17) &&
            (func_150A1DA0(&actor, &D_800D3098[i], 0) == 0)) {
            return 1;
        }
    }
    return 0;
}
struct178 *func_150A3194(s32 arg0, s32 arg1, s32 x, s32 y, s32 z) {
    u32 i;
    struct127 actor;

    actor.x_position = (f32)x;
    actor.old_x_position = (f32)x;
    actor.y_position = (f32)y;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.z_position = (f32)z;
    actor.old_z_position = (f32)z;
    for (i = 0; i < D_800D3094; i++) {
        if ((D_800D3098[i].disabled == 0) &&
            (arg0 == ((s32)D_800D3098[i].kindAndShape >> 2)) &&
            (arg1 == D_800D3098[i].unk_17) &&
            (func_150A1DA0(&actor, &D_800D3098[i], 0) == 0)) {
            return &D_800D3098[i];
        }
    }
    return NULL;
}

s32 func_150A1DA0(struct127 *, struct178 *, s32); /* extern */

s32 func_150A32B4(struct178 *zone, s32 x, s32 y, s32 z) {
    struct127 actor;

    actor.x_position = (f32)x;
    actor.y_position = (f32)y;
    actor.z_position = (f32)z;
    actor.old_z_position = (f32)z;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.old_x_position = (f32)x;
    if (func_150A1DA0(&actor, zone, 0) == 0) {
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
    D_800D3098[arg0].x = arg1;
    D_800D3098[arg0].y = arg2;
    D_800D3098[arg0].z = arg3;
}

#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_104AE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

void func_150D7630(s32 arg0) {
    if (arg0 == 0) {
        D_800D9910 += D_800BE9E4 << 6;
    }
}
s32 func_1510D0EC(s32, s32 *, s32, s32);

/* This unit's .data section, 0x80088900-0x80088908 plus end-of-object padding
 * to 0x80088910 (partial: the zero block at 0x800888F0 stays outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 *D_80088900[2] = { D_80090230, D_80090244 };

typedef struct { s32 *entries[2]; } PointerPair;
Gfx *func_150D765C(Gfx *gdl) {
    s32 temp_v0;
    s32 sp60[3];
    s32 i;
    s32 base;
    s32 var_s2;
    PointerPair table;

    var_s2 = 0;
    table = *(PointerPair *)D_80088900;
    base = D_800D9910 >> 8;
    for (i = 0; i < 6; i++) {
        if (i >= 4) {
            var_s2 = 1;
        }
        temp_v0 = func_1510D0EC(table.entries[var_s2][(base + i * 13) % 5], sp60, 3, 0);
        gSPSegment(gdl++, i + 2, temp_v0);
    }
    return gdl;
}
void func_10010154(s32, void *, s32, s32, s32);
u8 *func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
s32 func_1508855C(s32);
void func_150885EC(s32, s32);

void func_150D7790(u8 *arg0, s32 arg1) {
    s32 new_id;
    s32 old_id;
    s32 variant;
    u8 *created;

    /* Keep field reads inline: named pointer/value locals change IDO stack layout. */
    variant = 0;
    if ((*(u8 **)(arg0 + 0x31C)) != 0 && *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) <= 0) {
        return;
    }
    switch (arg1) {
    case 0x30:
    case 0x31:
        if ((*(u8 **)(arg0 + 0x31C)) != 0) {
            *(s16 *)((*(u8 **)(arg0 + 0x31C)) + 0x12C) = 0x78;
            *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) -= 1;
            func_10010154(0x628, arg0, 0x7FFF, 0x1F4, 0x3E8);
        }
        return;
    case 0x33:
        variant = 1;
    case 0x32:
        break;
    default:
        return;
    }
    created = func_1506C460(*(f32 *)(arg0 + 0x40), 310.0f, 0.0f, 0.0f,
                             ((variant * 0x1E) + 0x1E), 0xD, 0.0f, 1.0f, 0, 1, variant == 0);
    if (created != 0) {
        *(s8 *)(created + 0x124) = D_800C3E78 + 1;
    }
    if (created != 0 && ((variant * 0x1E) + 0x1E) != 0x1E) {
        *(s8 *)(created + 0x221) = -1;
        old_id = func_1508855C((s32)arg0);
        if (old_id != -1) {
            new_id = func_1508868C(created);
            if (new_id != -1) {
                func_150885EC(old_id, new_id);
            }
        }
    }
    if ((*(u8 **)(arg0 + 0x31C)) != 0) {
        *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) -= 1;
    }
}
typedef struct Game104AE0State {
    u8 unk_0[0x4E];
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50[0x28];
    u8 unk_78;
    u8 unk_79[0xA1];
    u8 unk_11A;
} Game104AE0State;
ActorAttachment *func_15033E84(struct127 *);
void func_15052490(void *, u16, f32, f32);
void func_1505327C(void *, f32, f32, s32, s32);
s32 func_150535F4(void *);
void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);
void func_15059140(void *);
void func_1505A3A8(f32, void *, f32, f32, u8);
void func_1506B100(s32, f32, f32);
s32 func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_1505C7D8(void *, s32);
void func_1001091C(void *, s32);
void func_100109D0(s32);
void func_10010FFC(s32, s32, s32, s32, s32, void *);
s32 func_100107F8(void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_150D7928(struct127 *actor) {
    f32 turn;
    u8 target;
    u8 type;
    f32 speed;
    struct127 *other;
    s32 variant;
    u16 old;
    f32 minSpeed;
    f32 lift;
    s32 j;
    u16 heading;
    s16 *dst;
    f32 savedSpeed;
    s32 i;
    s16 *src;
    ActorAttachment *info;
    s32 volume;

    target = actor->unk124;
    speed = actor->xz_velocity;
    type = actor->id;
    variant = -1;
    if (type == 0x48) {
        info = func_15033E84(actor);
        if (info != NULL) {
            variant = info->id;
        }
    }
    actor->floatWeight = 0x19;
    if (actor->collisionRadius != 0) {
        actor->unk90 = actor->collisionRadius;
    }
    if (actor->carriedActor != 0 && D_800CC2D0[target].extension->unk4E != 0) {
        other = &D_800CC2D0[target];
        heading = other->facingAngle;
        actor->collisionRadius = 0;
        actor->groundY = other->groundY;
        actor->groundMaterial = other->groundMaterial;
        dst = (s16 *)&actor->unk18C;
        src = (s16 *)&other->unk18C;
        for (j = 0; j < 9; j++) {
            dst[j] = src[j];
        }
        actor->gravity = 6.0f;
        turn = other->unk_54 * 0.45f;
        actor->unk44 = other->roll;
        if (type == 0x7F) {
            other->immune = 0x14;
            other->groundMaterial &= ~0x1F;
            other->groundMaterial |= 4;
            actor->y_position = other->y_position;
            actor->x_position += (other->x_position - actor->x_position) * 0.5f;
            actor->z_position += (other->z_position - actor->z_position) * 0.5f;
            other->disable_jump = 0xA;
            if (((Game104AE0State *)other->extension)->unk_4F == 2) {
                minSpeed = other->unk44 * 1.35f;
                if (speed < minSpeed) {
                    speed = minSpeed;
                }
                other->speedPercent = 0x46;
            }
        } else {
            actor->y_velocity = 0.0f;
        }
        old = actor->unk21C;
        actor->unk21C += (s16)(heading - old) / 3;
        actor->facingAngle = old;
        actor->moveAngle = old;
        actor->xz_velocity = other->xz_velocity;
        if (actor->attackMoveIndexPlusOne != 0) {
            func_1505C7D8(actor, D_800C3E78);
        }
    } else {
        actor->unk21C = actor->facingAngle;
        if (actor->carriedActor != 0) {
            if (D_800CC2D0[target].stunned != 0) {
                actor->target_speed = 15.0f;
                actor->y_velocity = 80.0f;
            }
            actor->carriedActor = 0;
        }
        target = D_800C3E78;
        actor->parentIndexPlusOne = 0;
        actor->collisionRadius = actor->unk90;
        func_1505A3A8(0.0f, actor, 0.0f, 0.5f, 1);
        savedSpeed = actor->xz_velocity;
        actor->stunned = 0x1E;
        func_15059140(actor);
        actor->xz_velocity = savedSpeed;
        turn = (actor->roll - actor->unk44) * 0.8f;
        if (actor->scriptKey == 4) {
            if (type == 0x48) {
                D_800CC2D0[0].zoneSetId = 1;
            }
            if (func_15052F9C(actor, 50.0f, 0x17, 4, 0, 5, 0, 0, 0, 0) != 0) {
                return;
            }
        } else {
            for (i = 0; i != 2; i++) {
                if (D_800CC2D0[i].interaction_state == 1 && D_800CC2D0[i].extension->currentAction == 0 && D_800CC2D0[i].extension->actionStage == 0 &&
                    ((1 << i) & D_800CC268) && D_800CC2D0[i].y_velocity < 0.0f) {
                    actor->unk124 = i;
                    lift = 39.0f;
                    if (type == 0x48) {
                        D_800CC2D0[i].stunned = 0;
                        lift = 0.0f;
                    }
                    func_1505327C(actor, lift, 3.0f, 4, -1);
                }
            }
        }
    }
    actor->immune = 0xFF;
    actor->heightAboveGround = actor->y_position - actor->groundY;
    if (type == 0x48) {
        if (variant == 0x7A) {
            f32 base = actor->groundY + 180.0f;

            actor->unkF8 |= 0x10000;
            func_15058EA4(actor, base + 10.0f, 1.2f, base, -1.1f, 4.0f, -4.0f);
            if (actor->carriedActor != 0) {
                D_800CC2D0[actor->unk124].rootOffsetY = 0x1E;
            }
            actor->roll = -actor->y_velocity;
            actor->yaw = actor->facingAngle * 0.005493164f;
        }
    } else {
        func_1506B100(0, 2.0f, 4.0f);
        if (actor->heightAboveGround > 75.0f) {
            if (actor->unk102 < 0x1E) {
                actor->unk102++;
            }
        } else if (actor->unk102 < 0xA) {
            actor->unk102 = 0;
        }
        if (actor->unk102 >= 0xB) {
            other = &D_800CC2D0[target];
            if (other->heightAboveGround == 0.0f || actor->in_water != 0 ||
                (actor->unk124 != 0 && ((Game104AE0State *)other->extension)->unk_4F == 2)) {
                if (actor->carriedActor != 0) {
                    D_800CC2D0[actor->unk124].rootOffsetY = 0;
                    D_800CC2D0[actor->unk124].extension->unk4E = 0;
                    D_800CC2D0[actor->unk124].in_water = 0;
                    D_800CC2D0[actor->unk124].gravity = 4.0f;
                }
                func_100109D0((s32)actor);
                func_10010FFC(0, 0x51, 0x6D60, 0, 0, actor);
                actor->health = 0;
            }
        }
        if (actor->y_scale < 1.0f) {
            actor->y_scale += 0.05f;
        }
        if (actor->heightAboveGround == 0.0f) {
            actor->target_speed = 0.0f;
            actor->unk_BC *= 0.5f;
        }
        if (actor->target_speed == 0.0f) {
            actor->roll = actor->unk44 + turn;
        } else {
            actor->roll += actor->target_speed;
            if (actor->roll < 0.0f) {
                actor->roll += 360.0f;
            } else if (actor->roll > 360.0f) {
                actor->roll -= 360.0f;
            }
        }
        if (actor->carriedActor != 0) {
            actor->modelOffsetY = (s16)(fabsf(actor->roll * 0.7f) + 44.0f);
            D_800CC2D0[actor->unk124].rootOffsetY = (s16)(actor->modelOffsetY + 44) * actor->y_scale;
        } else {
            actor->modelOffsetY = 44.0f;
        }
        if (0.2f < speed && actor->heightAboveGround < 10.0f && actor->health != 0 && D_800C35EA[0] != 1) {
            volume = 1000.0f * speed;
            if (volume > 0x4650) {
                volume = 0x4650;
            }
            if (func_100107F8(actor) == 0) {
                func_10010154(0x678, actor, volume, 0x3E8, 0x7D0);
            } else {
                func_1001091C(actor, volume);
            }
        } else {
            func_100109D0((s32)actor);
        }
        func_15052490(actor, actor->moveAngle, speed, 0.55f);
    }
    func_150535F4(actor);
}

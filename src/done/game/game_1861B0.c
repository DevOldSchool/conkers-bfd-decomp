#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1861B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void func_1519F400(ActorStateEffect *arg0);

void func_15158D00(ActorStateEffect *arg0) {
    func_1514EDF0(arg0, arg0->actor);
    func_15169824(arg0);
}
typedef struct Game58D2CRule { u32 before; u32 after; } Game58D2CRule;
s32 func_15159084(void *, u8);
s32 func_15159120(void *, u8);
s32 func_15159184(void *, u8);
s32 func_15159230(void *, void *, u8);
s32 func_151592B8(void *, u8);
extern Game58D2CRule D_800A6200[];

void func_15158D2C(ActorStateEffect *arg0) {
    s32 index;
    u8 result4;
    u8 old0;
    u8 old1;
    u8 old2;
    u8 old3;
    u8 old4;
    u32 after;
    s8 callback;
    Game58D2CRule *rule;

    old0 = arg0->state[0];
    old1 = arg0->state[1];
    old2 = arg0->state[2];
    old3 = arg0->state[3];
    old4 = arg0->state[4];
    if ((arg0->state[0] = func_15159084(arg0->actor, arg0->id)) == 0) {
        arg0->state[1] = func_15159120(arg0->actor, arg0->id);
    } else {
        arg0->state[1] = 2;
    }
    if (arg0->state[0] == 0) {
        if (arg0->state[1] == 0) {
            arg0->state[2] = 1;
        } else {
            arg0->state[2] = func_15159184(arg0->actor, arg0->id);
        }
    } else {
        arg0->state[2] = 0;
    }
    arg0->state[3] = func_15159230(arg0->actor, &arg0->position, arg0->state[3]);
    arg0->position.x = arg0->actor->x_position;
    arg0->position.y = arg0->actor->y_position;
    arg0->position.z = arg0->actor->z_position;
    arg0->state[4] = result4 = func_151592B8(arg0->actor, arg0->id);
    if (arg0->flags & 1) {
        after = (1 << (arg0->state[1] + 3)) | (1 << (arg0->state[2] + 6)) | (1 << (arg0->state[3] + 9)) | (1 << arg0->state[0]) | (1 << (result4 + 13));
        for (index = 0; index != 28; index++) {
            callback = D_8008B02C[arg0->id][index];
            rule = &D_800A6200[index];
            if (callback != -1) {
                u32 before = (1 << old0) | (1 << (old1 + 3)) | (1 << (old2 + 6)) | (1 << (old3 + 9)) |
                             (1 << (old4 + 13));
                if (rule->before == (rule->before | before) && rule->after == (rule->after | after)) {
                    D_8008AFD0[callback](arg0);
                }
            }
        }
    }
}
void func_15158FA4(ActorStateEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_v0;

    temp_v0 = arg2;
    if (temp_v0 == 0) {
        if ((arg1->subject.actor == arg0->actor) ||
            (arg1->unk_04.key == arg0->actorKey)) {
            func_1516972C(arg0);
        }
    } else if (temp_v0 == 0x2D) {
        temp_v0 = arg1->subject.address;
        if (temp_v0 == (s32)arg0->actor) {
            arg0->actor = arg1->unk_04.actor;
            arg0->actorKey = arg1->unk_09;
        } else if (arg0->actor == arg1->unk_04.actor) {
            ActorStateEffect *dst = arg0;

            dst->actor = (struct127 *)temp_v0;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_v0 == 4) {
        if ((arg1->subject.actor == arg0->actor) ||
            (arg1->unk_04.key == arg0->actorKey)) {
            func_1519F400(arg0);
        }
    }
}

s32 func_15159084(void *arg0, u8 arg1) {
    s32 flags;
    s32 result;

    flags = *(s32 *)((u8 *)arg0 + 0x184) & 0x1F;
    if ((arg1 == 2) || (arg1 == 3)) {
        result = 0;
    } else {
        if ((D_800A63A0 == *(f32 *)((u8 *)arg0 + 0x118)) && !(flags & 0xA)) {
            result = 1;
        } else if ((*(f32 *)((u8 *)arg0 + 0x118) < *(f32 *)((u8 *)arg0 + 0x18)) || (*(u8 *)((u8 *)arg0 + 0x137) != 0)) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

/*
 * This unit's complete .data section, 0x8008AFD0-0x8008B040.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void func_151A99D0(ActorStateEffect *);
void func_151A9AA4(ActorStateEffect *);
void func_151A9BA0(ActorStateEffect *);
void func_151A9CA0(ActorStateEffect *);
void func_151A9DC0(ActorStateEffect *);
void func_151A9EC0(ActorStateEffect *);
void func_151A9FC8(ActorStateEffect *);
void func_151AA09C(ActorStateEffect *);
void func_151AA170(s32);
void func_151AA17C(ActorStateEffect *);
void func_151AA1D0(void);
void func_151AA1F0(void);
void func_151AA210(ActorStateEffect *);
void func_151AAABC(ActorStateEffect *);
void func_151AADF8(ActorStateEffect *);
void func_151AB1C4(ActorStateEffect *);
void func_151AB828(ActorStateEffect *);
void func_150C5DC0(ActorStateEffect *);
void func_150C5F40(ActorStateEffect *);
void func_150C66F0(ActorStateEffect *);
void func_150C6870(ActorStateEffect *);
void func_151AB854(ActorStateEffect *);
void func_151AE6B0(ActorStateEffect *);

void (*D_8008AFD0[])(ActorStateEffect *) = {
    func_151A99D0,
    func_151A9AA4,
    func_151A9BA0,
    func_151A9CA0,
    func_151A9DC0,
    func_151A9EC0,
    func_151A9FC8,
    func_151AA09C,
    (void (*)(ActorStateEffect *))func_151AA170,
    func_151AA17C,
    (void (*)(ActorStateEffect *))func_151AA1D0,
    (void (*)(ActorStateEffect *))func_151AA1F0,
    func_151AA210,
    func_151AAABC,
    func_151AADF8,
    func_151AB1C4,
    func_151AB828,
    func_150C5DC0,
    func_150C5F40,
    func_150C66F0,
    func_150C6870,
    (void (*)(ActorStateEffect *))func_151AB854,
    func_151AE6B0,
};

s8 *D_8008B02C[] = { D_800A62E0, D_800A62FC, D_800A6318, D_800A6334, D_800A6350 };

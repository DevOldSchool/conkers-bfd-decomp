#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1861B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

typedef struct Game58D2CRule { u32 before; u32 after; } Game58D2CRule;

/* The 28 state-change rules of the actor state effect (masks of the old and the new states each applies to), and for each of five effect ids the number of the callback each rule runs, -1 for none (actor_state_effect_update). Then the one emitter preset that bubble_emitter_create_for_zone (game_1865D0) uses.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game58D2CRule D_800A6200[28] = {
    { 0x21FFA, 0x3FFC9 },
    { 0x3FFFF, 0x3FFC9 },
    { 0x21FFA, 0x3FFD1 },
    { 0x3FFFF, 0x3FFD1 },
    { 0x05FFA, 0x3FFC9 },
    { 0x05FFA, 0x3FFD1 },
    { 0x11FFA, 0x3FFC9 },
    { 0x11FFA, 0x3FFD1 },
    { 0x3FFC9, 0x3FFFA },
    { 0x3FFD1, 0x3FFFA },
    { 0x3FF7F, 0x3FEB9 },
    { 0x3FEB9, 0x3FF7F },
    { 0x3FFFF, 0x20DC9 },
    { 0x3FFFF, 0x20289 },
    { 0x3FFFF, 0x3E291 },
    { 0x3FFFF, 0x08C91 },
    { 0x3FFFF, 0x3E5C9 },
    { 0x3FFFF, 0x3E491 },
    { 0x3FFFF, 0x3E451 },
    { 0x3FFFF, 0x3FE51 },
    { 0x3FFFF, 0x3E851 },
    { 0x3FFFF, 0x3E251 },
    { 0x3ECB9, 0x3E2B9 },
    { 0x3E2B9, 0x3ECB9 },
    { 0x3FFFF, 0x3E2B9 },
    { 0x2BEB9, 0x3FE51 },
    { 0x3FFF9, 0x3FFFA },
    { 0x3FFD1, 0x3FFEF },
};
const s8 D_800A62E0[28] = {
    0, 8, 1, -1, 2, 3, 4, 5, 6, 7, 9, 10,
    -1, -1, -1, -1, -1, -1, -1, 13, -1, -1, 11, 12,
    14, 15, 16, 21,
};
const s8 D_800A62FC[28] = {
    22, -1, 22, -1, 22, 22, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
const s8 D_800A6318[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
const s8 D_800A6334[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, 18, -1, -1, -1, -1,
    17, -1, -1, -1,
};
const s8 D_800A6350[28] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1,
};
const Game1865D0EmitterPreset D_800A636C[1] = {
    { 3.7e-07f, 1.12e-06f, 20, 90, 0.15f, 0.37f, 60.0f, 88.0f, 0.079f, 0.12900001f, 7.0f, 0.14285715f, 60, 140, { 163, 216, 0 }, { 0 } },
};

void wake_trails_stop(ActorStateEffect *arg0);

void actor_state_effect_free(ActorStateEffect *arg0) {
    actor_detach_effect(arg0, arg0->actor);
    effect_free(arg0);
}
s32 func_15159084(Actor *, u8);
s32 func_15159120(Actor *, u8);
s32 func_15159184(Actor *, u8);
s32 func_15159230(void *, void *, u8);
s32 func_151592B8(Actor *, u8);

void actor_state_effect_update(ActorStateEffect *arg0) {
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
void actor_state_effect_event(ActorStateEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_v0;

    temp_v0 = arg2;
    if (temp_v0 == 0) {
        if ((arg1->subject.actor == arg0->actor) ||
            (arg1->unk_04.key == arg0->actorKey)) {
            effect_destroy(arg0);
        }
    } else if (temp_v0 == 0x2D) {
        temp_v0 = arg1->subject.address;
        if (temp_v0 == (s32)arg0->actor) {
            arg0->actor = arg1->unk_04.actor;
            arg0->actorKey = arg1->unk_09;
        } else if (arg0->actor == arg1->unk_04.actor) {
            ActorStateEffect *dst = arg0;

            dst->actor = (Actor *)temp_v0;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_v0 == 4) {
        if ((arg1->subject.actor == arg0->actor) ||
            (arg1->unk_04.key == arg0->actorKey)) {
            wake_trails_stop(arg0);
        }
    }
}

s32 func_15159084(Actor *arg0, u8 arg1) {
    s32 flags;
    s32 result;

    flags = arg0->groundMaterial & 0x1F;
    if ((arg1 == 2) || (arg1 == 3)) {
        result = 0;
    } else {
        if ((-10000.0f == arg0->waterY) && !(flags & 0xA)) {
            result = 1;
        } else if ((arg0->waterY < arg0->y_position) || (arg0->unk137 != 0)) {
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

s8 *D_8008B02C[] = {
    (s8 *)D_800A62E0, (s8 *)D_800A62FC, (s8 *)D_800A6318, (s8 *)D_800A6334, (s8 *)D_800A6350,
};

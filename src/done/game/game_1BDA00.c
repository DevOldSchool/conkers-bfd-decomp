#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BDA00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game1BDA00CallbackState {
    u8 pad0[0x8A];
    u8 callback_index;
} Game1BDA00CallbackState;

void func_151D33FC(ParticleListEffect *, EffectEvent *);

void func_15190550(Game1BDA00CallbackState *arg0, void *arg1, u8 arg2) {
    Game1BDA00Callback callback;

    if (arg2 == 0x2A) {
        func_151D33FC((ParticleListEffect *)arg0, arg1);
    }
    callback = D_8008D684[arg0->callback_index];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
s32 func_1505D024(void *, s32, u16, s32);

s32 func_151905BC(CharacterFireEffect *arg0) {
    s32 temp_v0;
    CharacterFireDamage *temp_s0;
    u8 *temp_v0_2;

    temp_s0 = (CharacterFireDamage *)(arg0 + 1);
    ((CharacterFireDamage *)(arg0 + 1))->elapsed += D_800BE9E4;
    if (((CharacterFireDamage *)(arg0 + 1))->elapsed >= ((CharacterFireDamage *)(arg0 + 1))->period) {
        do {
            func_1505D024(arg0->list.actor, 0x60021, 0,
                          ((s32)((u8 *)temp_s0->source -
                                 (u8 *)D_800CC2D0)) /
                              812);
            temp_v0 = temp_s0->period;
        } while ((temp_s0->elapsed -= temp_v0) >= temp_v0);
    }
    temp_v0_2 = (u8 *)arg0->list.actor->extension;
    if ((temp_v0_2 != 0) && (temp_v0_2[0x84] == 0)) {
        *(s16 *)(temp_v0_2 + 0x46) = 0x3E8;
    }
    return 1;
}
typedef struct Game1BDA00Leaf {
    u8 pad0[0x1AC];
    s8 field_1AC;
} Game1BDA00Leaf;

typedef struct Game1BDA00Inner {
    u8 pad0[0x31C];
    Game1BDA00Leaf *field_31C;
} Game1BDA00Inner;

typedef struct Game1BDA00Object {
    u8 pad0[0x10];
    Game1BDA00Inner *field_10;
} Game1BDA00Object;

void func_151906C4(Game1BDA00Object *arg0) {
    Game1BDA00Leaf *leaf = arg0->field_10->field_31C;

    if (leaf) {
        leaf->field_1AC = 0;
    }
}

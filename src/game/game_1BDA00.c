#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BDA00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void func_151D33FC(ParticleListEffect *, EffectEvent *);

void func_15190550(CharacterFireEffect *arg0, void *arg1, u8 arg2) {
    Game1BDA00Callback callback;

    if (arg2 == 0x2A) {
        func_151D33FC(&arg0->list, arg1);
    }
    callback = D_8008D684[arg0->packet.field5A];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
s32 actor_take_hit(void *, s32, u16, s32);

s32 func_151905BC(CharacterFireEffect *arg0) {
    s32 period;
    CharacterFireDamage *temp_s0;
    ActorExtension *extension;

    temp_s0 = (CharacterFireDamage *)(arg0 + 1);
    ((CharacterFireDamage *)(arg0 + 1))->elapsed += gFrameTicks;
    if (((CharacterFireDamage *)(arg0 + 1))->elapsed >= ((CharacterFireDamage *)(arg0 + 1))->period) {
        do {
            actor_take_hit(arg0->list.actor, 0x60021, 0,
                          ((s32)((u8 *)temp_s0->source -
                                 (u8 *)gActors)) /
                              812);
            period = temp_s0->period;
        } while ((temp_s0->elapsed -= period) >= period);
    }
    extension = arg0->list.actor->extension;
    if ((extension != 0) && (extension->computerControlled == 0)) {
        extension->bitten = 0x3E8;
    }
    return 1;
}
void func_151906C4(CharacterFireEffect *arg0) {
    ActorExtension *leaf = arg0->list.actor->extension;

    if (leaf) {
        leaf->onFire = 0;
    }
}

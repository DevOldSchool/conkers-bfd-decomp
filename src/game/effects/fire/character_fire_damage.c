#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/character_fire_damage.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void particle_list_destroy_for_owner(ParticleListEffect *, EffectEvent *);

void character_fire_event(CharacterFireEffect *fire, void *event, u8 code) {
    CharacterFireEventCallback callback;

    if (code == 0x2A) {
        particle_list_destroy_for_owner(&fire->list, event);
    }
    callback = gCharacterFireEventCallbacks[fire->packet.eventCallback];
    if (callback != 0) {
        callback(fire, event, code);
    }
}
s32 actor_take_hit(void *, s32, u16, s32);

s32 character_fire_apply_damage(CharacterFireEffect *fire) {
    s32 period;
    CharacterFireDamage *damage;
    ActorExtension *extension;

    damage = (CharacterFireDamage *)(fire + 1);
    ((CharacterFireDamage *)(fire + 1))->elapsed += gFrameTicks;
    if (((CharacterFireDamage *)(fire + 1))->elapsed >= ((CharacterFireDamage *)(fire + 1))->period) {
        do {
            actor_take_hit(fire->list.actor, 0x60021, 0,
                          ((s32)((u8 *)damage->source -
                                 (u8 *)gActors)) /
                              812);
            period = damage->period;
        } while ((damage->elapsed -= period) >= period);
    }
    extension = fire->list.actor->extension;
    if ((extension != 0) && (extension->computerControlled == 0)) {
        extension->bitten = 0x3E8;
    }
    return 1;
}
void character_fire_clear_flag(CharacterFireEffect *fire) {
    ActorExtension *extension = fire->list.actor->extension;

    if (extension) {
        extension->onFire = 0;
    }
}

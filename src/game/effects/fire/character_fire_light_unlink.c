#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/character_fire_light_unlink.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

typedef struct CharacterFireParent {
    u8 unk_0[0x84];
    s32 light;
} CharacterFireParent;

typedef struct CharacterFireLight {
    LightEffect light;
    u8 unk_18[0x28];
    CharacterFireParent *parent;
} CharacterFireLight;

void light_effect_destroy_with_actor_event(LightEffect *light, EffectEvent *event, u8 code) {
    s32 actorAddress;
    s32 eventAddress;
    u8 actorKey;
    u8 eventKey;

    if (!code && ((actorAddress = (s32)((EffectOwner *)(light + 1))->actor, eventAddress = event->subject.address,
        actorKey = ((EffectOwner *)(light + 1))->actorKey, eventKey = event->unk_04.key,
        (actorAddress == eventAddress)) || (actorKey == eventKey))) {
        effect_destroy(light);
    }
}
CharacterFireParent *character_fire_unlink_light(CharacterFireLight *light) {
    CharacterFireParent *parent = light->parent;

    parent->light = 0;
    return parent;
}

void character_fire_light_free_later(LightEffect *light) {
    character_fire_unlink_light((CharacterFireLight *)light);
    light_effect_free_later(light);
}

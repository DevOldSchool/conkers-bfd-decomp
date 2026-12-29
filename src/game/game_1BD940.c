#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BD940.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void sound_stop_dynamic(void *, void *, s32);
void emission_points_release(s32);

void func_15190490(LightEffect *arg0) {
    func_15190454((struct Game1BD8B0Object *)arg0);
    light_effect_free(arg0);
}
void func_151904BC(CharacterFireEffect *owner) {
    Game1BC650CreatePacket *sp18 = &owner->packet;

    if (sp18->child != 0) {
        effect_destroy(sp18->child);
    }
    sound_stop_dynamic(&func_1518E298, owner, (s32)owner->list.actor);
    emission_points_release(sp18->record.model);
}
/* Call context: effect_send_event_to_type: unique active project prototype */
void effect_send_event_to_type(s32, s8 *, u8);

void func_15190518(Actor *arg0) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = arg0;
    descriptor.kind = arg0->unique_id;
    effect_send_event_to_type(0x3E, (s8 *)&descriptor, 0x2A);
}

#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A6060-0x800A606C (12 bytes, placed with the four zero
 * bytes up to 0x800A6070).
 * Original file unknown. The list starts on a 16-byte address after the twelve zero bytes that end
 * line_effects_and_sparking_walls's object, and one zero word follows it up to the literal of display_list_effects: one object's whole
 * .rodata. It fits model_animation_effects, the only unit linked between those two, which passes the list on; it is not
 * defined there because a second unit, event_effect, reads it too, and the rule for a table in its only
 * reader asks for one reader. event_effect links far earlier and cannot own it.
 * Candidates: model_animation_effects, or an object of its own.
 * Read by: model_animation_effects (animated_model_effect_send_event), event_effect (event_query_effect).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Three effect kinds: animated_model_effect_send_event passes the list with its length, 3, to effect_send_event, and event_query_effect
 * walks the effect lists of all three. */
const s32 gAnimatedModelEffectTypes[3] = { 54, 76, 91 };

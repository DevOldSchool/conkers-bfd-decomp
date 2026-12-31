#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Data-only source file: US GAME .data 0x8008D680-0x8008D68C (12 bytes, placed with the zero word up
 * to 0x8008D690).
 * Original file unknown. The two tables fill one 16-byte block between the placed .data of character_fire,
 * which ends at 0x8008D680 with gCharacterFireUpdateCallbacks, and the point records of
 * game_data_8008D690.c. character_fire's end was put there as the nearest 16-byte address, not by content.
 * Candidates: the object that holds character_fire's .data (one original object with joint_emitter_presets and
 * joint_emitter_release_and_smoke, see game_data_800A7460.c), of which this block would be the tail; or an object that holds
 * character_fire_damage, of which it would be the whole .data. No code padding separates the units from joint_emitter_presets
 * to fire_source_and_emitter_stop, so the code does not decide. The unit boundaries are not changed here.
 * Read by: character_fire (gCharacterFireExpiredCallbacks), character_fire_damage (gCharacterFireEventCallbacks).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

void character_fire_clear_flag(CharacterFireEffect *);
void character_fire_swap_damage_source(CharacterFireEffect *, EffectEvent *, u8);

/* character_fire_expire uses the signed byte at offset 0x89 of the effect.
 * Every caller selects zero or -1. In the US build the first argument register
 * still holds the effect pointer when character_fire_clear_flag runs. */
void (*gCharacterFireExpiredCallbacks[1])(void) = { (void (*)(void))character_fire_clear_flag };
/* character_fire_event uses byte 0x8A. Only indices 0 and 1 occur in the
 * known calls. The next zero word could be an unused third entry.
 * character_fire_swap_damage_source takes an EffectEvent pointer as the
 * second argument. The table type follows the caller. */
CharacterFireEventCallback gCharacterFireEventCallbacks[2] = { NULL,
    (CharacterFireEventCallback)character_fire_swap_damage_source };

#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088720-0x80088740 (32 bytes).
 * Original file unknown. The variables stand between the placed .data of game_E3C90, which ends at
 * 0x80088720, and the sound id of game_E6A10 at 0x80088740. They are interleaved by reader: two actor
 * pointers and a position that game_E6A10 uses, then the sound ids of game_E5E90, the unit linked before
 * it, in the 16-byte block of the second pointer. Two objects in link order would have game_E5E90's data
 * first, so the bytes show one original object mapped as game_E5E90 and game_E6A10: their literals also
 * follow each other off a 16-byte address, and no code padding separates them.
 * Candidates: that one object. The unit boundaries are not changed here.
 * Read by: game_E6A10 (the pointers and the position), game_E5E90 (the sound ids), game_35EC0 (it clears
 * the pointers and the position at the start of a scene).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Two actors that model_0d_debris_track_conker of game_E6A10 keeps up to date, and a position between them. */
Actor *gConkerActor = NULL;
Vec3f gDebrisLookTarget = { 0.0f, 0.0f, 0.0f };
Actor *gDebrisContactActor = NULL;
/* The two break sounds are alternatives. The third is used on contacts that keep the debris alive. */
s32 gDebrisBreakSounds[2] = { 156, 157 };
s32 gDebrisBounceSound = 161;

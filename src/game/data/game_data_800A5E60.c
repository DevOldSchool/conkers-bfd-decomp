#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A5E60-0x800A5FD4 (372 bytes, placed
 * with the twelve zero bytes up to 0x800A5FE0).
 * Original file unknown. The tables follow the literals of actor_start_effects, which
 * end at 0x800A5E60, and stand before the first table of particle_spread_and_emission, which
 * starts at 0x800A5FE0; the twelve zero bytes mark an object end between the
 * two. The two units are adjacent in link order.
 * Candidate: an object of its own that holds only data. Not actor_start_effects: its
 * last function loads the literal directly before the block, and an object's
 * tables stand before its literals. Not particle_spread_and_emission: its own data starts
 * after the object end.
 * Read by: actor_start_effects (actor_create_start_effects directly and through gActorStartEffectsByLevel; the
 * records through gAttachedEffectKinds), cutscene_events (the records, through gAttachedEffectKinds).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Rows of action numbers for the 22 level slots, one array each: actor_create_start_effects calls
 * gActorStartEffectCallbacks[gActorStartEffectsByLevel[levelSlot][column]].
 * actor_get_start_effects selects four columns for row 0, nine for 1 and two for 7.
 * Other rows use only column zero, if any. Row 3 has no selected column. Its declared
 * count of one is the minimum that fits the four bytes including alignment. */
const u8 gStartEffectsBarnOutside[1] = { 0 };
/* Row 0. */
const u8 gStartEffectsBrontoCavern[4] = { 1, 2, 8, 11 };
/* Row 1. */
const u8 gStartEffectsBoilerRoom[9] = { 3, 7, 7, 7, 7, 4, 5, 6, 9 };
/* Row 2: not read, for the same reason as row 3; its count of one rests on the space in the same way. */
const u8 gStartEffectsTheWindmill[1] = { 0 };
/* Rows 4 to 21. */
const u8 gStartEffectsBarnArena[1] = { 12 };
const u8 gStartEffectsDogFish[1] = { 16 };
const u8 gStartEffectsOutsideMolehole[1] = { 14 };
const u8 gStartEffectsTankFactory[2] = { 15, 31 };
const u8 gStartEffectsDinoArena[1] = { 0 };
const u8 gStartEffectsDogFishNurseryPart1[1] = { 21 };
const u8 gStartEffectsLiftTunnel[1] = { 24 };
const u8 gStartEffectsFlameTunnel[1] = { 25 };
const u8 gStartEffectsMachineGunNest[1] = { 26 };
const u8 gStartEffectsCanyon[1] = { 27 };
const u8 gStartEffectsTankTunnel[1] = { 32 };
const u8 gStartEffectsWarBoss[1] = { 33 };
const u8 gStartEffectsBullPaddock[1] = { 34 };
const u8 gStartEffectsPooCabin[1] = { 35 };
const u8 gStartEffectsLab[1] = { 37 };
const u8 gStartEffectsPooBoss[1] = { 40 };
const u8 gStartEffectsFrontend[1] = { 44 };
const u8 gStartEffectsMultiplayerBeach[1] = { 57 };
/* Action numbers by levelSlot (0 to 21), for an actor on a level that has a row; all are 0, which means no
 * action. */
const u8 gActorStartEffectLevelDefaults[22] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
/* Action numbers by modelSlot (0 to 27), which actor_get_start_effects sets from the actor id. */
const u8 gActorStartEffectsByModel[28] = {
    10, 13, 17, 18, 19, 20, 22, 28, 29, 30, 36, 38,
    39, 41, 42, 43, 45, 46, 47, 48, 49, 50, 51, 52,
    53, 54, 55, 56,
};
/* One record for each of the 28 effect kinds, reached through gAttachedEffectKinds, which lists them in kind order:
 * the control and destroy callback indices, then the child and sibling links. A value of -1 means none. Here
 * in address order: kinds 27 to 21, 8, 9, 10, 18, 11, 16, 17, 19, 20, 15, 12, 13, 14, 7, 6, 4, 3, 5, 2, 1
 * and 0. */
const s16 gAttachedEffectKind27[4] = { 7, 0, -1, -1 };
const s16 gAttachedEffectKind26[4] = { 7, 0, -1, 27 };
const s16 gAttachedEffectKind25[4] = { 6, 0, -1, 26 };
const s16 gAttachedEffectKind24[4] = { 0, 2, -1, 25 };
const s16 gAttachedEffectKind23[4] = { 0, 0, -1, -1 };
const s16 gAttachedEffectKind22[4] = { 0, 0, -1, 23 };
const s16 gAttachedEffectKind21[4] = { 0, 0, -1, 22 };
const s16 gAttachedEffectKind8[4] = { 1, 0, 9, -1 };
const s16 gAttachedEffectKind9[4] = { 1, 0, -1, -1 };
const s16 gAttachedEffectKind10[4] = { 1, 0, -1, 10 };
const s16 gAttachedEffectKind18[4] = { 0, 0, -1, 19 };
const s16 gAttachedEffectKind11[4] = { 3, 1, 12, 16 };
const s16 gAttachedEffectKind16[4] = { 0, 0, 17, 18 };
const s16 gAttachedEffectKind17[4] = { 0, 0, -1, -1 };
const s16 gAttachedEffectKind19[4] = { 0, 0, -1, 20 };
const s16 gAttachedEffectKind20[4] = { 5, 0, -1, 21 };
const s16 gAttachedEffectKind15[4] = { 3, 0, -1, -1 };
const s16 gAttachedEffectKind12[4] = { 3, 1, 14, 15 };
const s16 gAttachedEffectKind13[4] = { 4, 1, -1, -1 };
const s16 gAttachedEffectKind14[4] = { 3, 1, -1, 13 };
const s16 gAttachedEffectKind7[4] = { 1, 0, -1, 8 };
const s16 gAttachedEffectKind6[4] = { 2, 0, -1, 7 };
const s16 gAttachedEffectKind4[4] = { 1, 0, -1, -1 };
const s16 gAttachedEffectKind3[4] = { 1, 0, -1, 4 };
const s16 gAttachedEffectKind5[4] = { 1, 0, 6, -1 };
const s16 gAttachedEffectKind2[4] = { 1, 0, 3, 5 };
const s16 gAttachedEffectKind1[4] = { 1, 0, 2, 11 };
const s16 gAttachedEffectKind0[4] = { 0, -1, 1, -1 };

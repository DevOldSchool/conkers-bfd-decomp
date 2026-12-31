#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x8008D690-0x8008F840 (8,624 bytes).
 * Original file unknown (maintainer ruling of 2026-12-24, for this block
 * only). The block stands 16 bytes after the .data of character_fire and ends
 * where the .data of actor_surface_effect starts; its reader, joint_emitter_presets, links
 * before both and defines only the 16 pointers that lead here.
 * Candidates: a unit linked from character_fire to actor_surface_effect, or an object of
 * its own; no unit in that stretch refers to the block.
 * Read by: joint_emitter_presets (joint_emitter_update), through its table gJointEmitterProfiles. No
 * code addresses the block directly, and the only words outside it that
 * point into it are those 16 pointers.
 * Limits of the evidence:
 * - No code found selects table index 0, so the record gJointEmitterProfile0, its rows
 *   gJointEmitterRows0, the emitter gJointEmitterConfigs[0] and the definition gJointParticleDefinitions[0] are
 *   pointed at but not reached.
 * - The last point of gJointEmitterPoints1And8 (0x8008D9C0) is covered by no emitter count.
 * - The emitter that uses gJointEmitterPoints14And15 with a count of 72 reads past the 53
 *   points of that array into the definitions, as the code and the ROM have
 *   it; the values are kept.
 * - Six rows for each record is the extent of its pointer array; the reader
 *   does not bound the row.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Points of the emitters: an offset and a bone. */
JointEmitterPoint gJointEmitterPoints1And8[52] = {
    { { 26.0f, 0.0f, 0.0f }, 1, { 0, 0 } },
    { { 0.0f, 0.0f, -22.0f }, 1, { 0, 0 } },
    { { -29.0f, 0.0f, 9.0f }, 1, { 0, 0 } },
    { { 12.0f, 15.0f, -14.0f }, 1, { 0, 0 } },
    { { -17.0f, 9.0f, 21.0f }, 1, { 0, 0 } },
    { { -8.0f, 28.0f, -14.0f }, 1, { 0, 0 } },
    { { 18.0f, -1.0f, 19.0f }, 1, { 0, 0 } },
    { { 0.0f, -21.0f, 19.0f }, 1, { 0, 0 } },
    { { -6.0f, 24.0f, 13.0f }, 1, { 0, 0 } },
    { { 1.0f, 5.0f, 0.0f }, 2, { 0, 0 } },
    { { 10.0f, -4.0f, -3.0f }, 2, { 0, 0 } },
    { { 10.0f, -13.0f, -6.0f }, 2, { 0, 0 } },
    { { 6.0f, 0.0f, 0.0f }, 3, { 0, 0 } },
    { { 12.0f, -12.0f, 6.0f }, 3, { 0, 0 } },
    { { 15.0f, -18.0f, -8.0f }, 3, { 0, 0 } },
    { { 14.0f, -10.0f, 0.0f }, 4, { 0, 0 } },
    { { 17.0f, -19.0f, 12.0f }, 4, { 0, 0 } },
    { { -1.0f, -5.0f, 0.0f }, 7, { 0, 0 } },
    { { -10.0f, 4.0f, -4.0f }, 7, { 0, 0 } },
    { { -6.0f, 0.0f, 0.0f }, 8, { 0, 0 } },
    { { -12.0f, -15.0f, 0.0f }, 8, { 0, 0 } },
    { { 10.0f, -17.0f, 0.0f }, 10, { 0, 0 } },
    { { 10.0f, 8.0f, 23.0f }, 10, { 0, 0 } },
    { { 3.0f, 8.0f, -12.0f }, 10, { 0, 0 } },
    { { 0.0f, 0.0f, 14.0f }, 12, { 0, 0 } },
    { { 10.0f, -8.0f, 12.0f }, 15, { 0, 0 } },
    { { -14.0f, 0.0f, 21.0f }, 15, { 0, 0 } },
    { { 18.0f, 0.0f, 0.0f }, 16, { 0, 0 } },
    { { 18.0f, -14.0f, 28.0f }, 16, { 0, 0 } },
    { { 0.0f, -5.0f, -14.0f }, 17, { 0, 0 } },
    { { 8.0f, -5.0f, 5.0f }, 17, { 0, 0 } },
    { { 0.0f, -12.0f, -10.0f }, 18, { 0, 0 } },
    { { 12.0f, 3.0f, 17.0f }, 18, { 0, 0 } },
    { { 0.0f, 0.0f, 38.0f }, 19, { 0, 0 } },
    { { 0.0f, -10.0f, -14.0f }, 20, { 0, 0 } },
    { { 0.0f, -10.0f, -14.0f }, 21, { 0, 0 } },
    { { 0.0f, -10.0f, -5.0f }, 22, { 0, 0 } },
    { { 0.0f, 10.0f, 15.0f }, 23, { 0, 0 } },
    { { 0.0f, 9.0f, -21.0f }, 24, { 0, 0 } },
    { { -23.0f, 19.0f, -49.0f }, 24, { 0, 0 } },
    { { 13.0f, 13.0f, -24.0f }, 24, { 0, 0 } },
    { { 0.0f, 24.0f, -17.0f }, 25, { 0, 0 } },
    { { -42.0f, 18.0f, -46.0f }, 25, { 0, 0 } },
    { { 23.0f, 21.0f, -17.0f }, 25, { 0, 0 } },
    { { 40.0f, -1.0f, 0.0f }, 26, { 0, 0 } },
    { { -38.0f, -1.0f, -26.0f }, 26, { 0, 0 } },
    { { -8.0f, 35.0f, -35.0f }, 26, { 0, 0 } },
    { { 0.0f, 0.0f, -38.0f }, 27, { 0, 0 } },
    { { 0.0f, -32.0f, 12.0f }, 27, { 0, 0 } },
    { { 0.0f, -21.0f, 1.0f }, 27, { 0, 0 } },
    { { 42.0f, -14.0f, -6.0f }, 26, { 0, 0 } },
    { { -32.0f, -14.0f, -6.0f }, 25, { 0, 0 } },
};

JointEmitterPoint gJointEmitterPoints7And9[29] = {
    { { 19.0f, -26.0f, -41.0f }, 26, { 0, 0 } },
    { { -9.0f, -32.0f, -9.0f }, 26, { 0, 0 } },
    { { -42.0f, -13.0f, -28.0f }, 26, { 0, 0 } },
    { { 1.0f, -36.0f, -47.0f }, 25, { 0, 0 } },
    { { -40.0f, 1.0f, -47.0f }, 25, { 0, 0 } },
    { { 32.0f, 1.0f, -47.0f }, 25, { 0, 0 } },
    { { 27.0f, 10.0f, -23.0f }, 25, { 0, 0 } },
    { { 0.0f, -33.0f, -23.0f }, 25, { 0, 0 } },
    { { 31.0f, 0.0f, -23.0f }, 25, { 0, 0 } },
    { { 14.0f, -5.0f, -31.0f }, 24, { 0, 0 } },
    { { 21.0f, 0.0f, -40.0f }, 24, { 0, 0 } },
    { { -19.0f, -15.0f, 4.0f }, 24, { 0, 0 } },
    { { -13.0f, 0.0f, -24.0f }, 24, { 0, 0 } },
    { { 0.0f, 8.0f, -24.0f }, 24, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, 24, { 0, 0 } },
    { { 0.0f, 9.0f, -21.0f }, 24, { 0, 0 } },
    { { -23.0f, 19.0f, -49.0f }, 24, { 0, 0 } },
    { { 13.0f, 13.0f, -24.0f }, 24, { 0, 0 } },
    { { 0.0f, 24.0f, -17.0f }, 25, { 0, 0 } },
    { { -42.0f, 18.0f, -46.0f }, 25, { 0, 0 } },
    { { 23.0f, 21.0f, -17.0f }, 25, { 0, 0 } },
    { { 40.0f, -1.0f, 0.0f }, 26, { 0, 0 } },
    { { -38.0f, -1.0f, -26.0f }, 26, { 0, 0 } },
    { { -8.0f, 35.0f, -35.0f }, 26, { 0, 0 } },
    { { 0.0f, 0.0f, -38.0f }, 27, { 0, 0 } },
    { { 0.0f, -32.0f, 12.0f }, 27, { 0, 0 } },
    { { 0.0f, -21.0f, 1.0f }, 27, { 0, 0 } },
    { { 42.0f, -14.0f, -6.0f }, 26, { 0, 0 } },
    { { -32.0f, -14.0f, -6.0f }, 25, { 0, 0 } },
};

JointEmitterPoint gJointEmitterShared72Points[72] = {
    { { -27.0f, 0.0f, 0.0f }, 1, { 0, 0 } },
    { { -27.0f, 19.0f, -13.0f }, 1, { 0, 0 } },
    { { -5.0f, 19.0f, 22.0f }, 1, { 0, 0 } },
    { { 8.0f, 36.0f, 19.0f }, 1, { 0, 0 } },
    { { 17.0f, 6.0f, 12.0f }, 1, { 0, 0 } },
    { { 13.0f, 37.0f, -13.0f }, 1, { 0, 0 } },
    { { 0.0f, 38.0f, -19.0f }, 2, { 0, 0 } },
    { { 0.0f, 28.0f, 9.0f }, 2, { 0, 0 } },
    { { 7.0f, 12.0f, -1.0f }, 3, { 0, 0 } },
    { { -5.0f, 19.0f, -5.0f }, 3, { 0, 0 } },
    { { 0.0f, 60.0f, -28.0f }, 5, { 0, 0 } },
    { { 22.0f, 63.0f, -13.0f }, 5, { 0, 0 } },
    { { 14.0f, 74.0f, -10.0f }, 5, { 0, 0 } },
    { { -33.0f, 41.0f, -9.0f }, 5, { 0, 0 } },
    { { 13.0f, 19.0f, 21.0f }, 6, { 0, 0 } },
    { { 0.0f, 0.0f, 17.0f }, 7, { 0, 0 } },
    { { 0.0f, -19.0f, 77.0f }, 10, { 0, 0 } },
    { { 0.0f, 12.0f, 0.0f }, 11, { 0, 0 } },
    { { -3.0f, 17.0f, 0.0f }, 13, { 0, 0 } },
    { { -13.0f, -9.0f, 51.0f }, 15, { 0, 0 } },
    { { -18.0f, 0.0f, 0.0f }, 16, { 0, 0 } },
    { { -35.0f, 5.0f, 6.0f }, 16, { 0, 0 } },
    { { -7.0f, 7.0f, 0.0f }, 16, { 0, 0 } },
    { { -33.0f, 5.0f, 7.0f }, 16, { 0, 0 } },
    { { -31.0f, 8.0f, 0.0f }, 17, { 0, 0 } },
    { { -10.0f, 0.0f, 0.0f }, 17, { 0, 0 } },
    { { -24.0f, 5.0f, 0.0f }, 17, { 0, 0 } },
    { { -26.0f, 13.0f, -19.0f }, 18, { 0, 0 } },
    { { -58.0f, -5.0f, -19.0f }, 18, { 0, 0 } },
    { { -10.0f, -12.0f, -0.0f }, 18, { 0, 0 } },
    { { 12.0f, 0.0f, -4.0f }, 25, { 0, 0 } },
    { { 24.0f, 0.0f, 0.0f }, 25, { 0, 0 } },
    { { 40.0f, 7.0f, 0.0f }, 25, { 0, 0 } },
    { { 0.0f, 5.0f, 0.0f }, 26, { 0, 0 } },
    { { 29.0f, 5.0f, 0.0f }, 26, { 0, 0 } },
    { { 19.0f, -7.0f, 0.0f }, 26, { 0, 0 } },
    { { 26.0f, 10.0f, 0.0f }, 26, { 0, 0 } },
    { { 10.0f, 10.0f, 0.0f }, 27, { 0, 0 } },
    { { 14.0f, 5.0f, 0.0f }, 28, { 0, 0 } },
    { { 44.0f, -12.0f, 0.0f }, 30, { 0, 0 } },
    { { -9.0f, -8.0f, 0.0f }, 34, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, 34, { 0, 0 } },
    { { 0.0f, -12.0f, -18.0f }, 35, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, 35, { 0, 0 } },
    { { -12.0f, -0.0f, 22.0f }, 36, { 0, 0 } },
    { { -17.0f, -4.0f, 35.0f }, 36, { 0, 0 } },
    { { -16.0f, 6.0f, 30.0f }, 36, { 0, 0 } },
    { { 0.0f, 3.0f, 19.0f }, 37, { 0, 0 } },
    { { -14.0f, 4.0f, 0.0f }, 37, { 0, 0 } },
    { { 0.0f, 4.0f, 26.0f }, 37, { 0, 0 } },
    { { 0.0f, 0.0f, -0.0f }, 38, { 0, 0 } },
    { { 0.0f, -6.0f, 12.0f }, 38, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, 39, { 0, 0 } },
    { { 8.0f, -15.0f, -6.0f }, 39, { 0, 0 } },
    { { 0.0f, 0.0f, -10.0f }, 40, { 0, 0 } },
    { { 8.0f, 0.0f, 18.0f }, 40, { 0, 0 } },
    { { -6.0f, 0.0f, 38.0f }, 40, { 0, 0 } },
    { { 0.0f, 10.0f, 4.0f }, 41, { 0, 0 } },
    { { 13.0f, -6.0f, 4.0f }, 41, { 0, 0 } },
    { { 0.0f, 0.0f, 25.0f }, 41, { 0, 0 } },
    { { 0.0f, -8.0f, -16.0f }, 42, { 0, 0 } },
    { { 6.0f, -9.0f, -14.0f }, 42, { 0, 0 } },
    { { -5.0f, -24.0f, -29.0f }, 42, { 0, 0 } },
    { { 0.0f, -8.0f, -16.0f }, 43, { 0, 0 } },
    { { 0.0f, -5.0f, -24.0f }, 43, { 0, 0 } },
    { { 0.0f, 0.0f, -10.0f }, 43, { 0, 0 } },
    { { 0.0f, 0.0f, 0.0f }, 44, { 0, 0 } },
    { { 0.0f, 0.0f, -10.0f }, 44, { 0, 0 } },
    { { 0.0f, 0.0f, -18.0f }, 44, { 0, 0 } },
    { { 0.0f, 0.0f, -30.0f }, 44, { 0, 0 } },
    { { 0.0f, 0.0f, -20.0f }, 45, { 0, 0 } },
    { { 0.0f, 18.0f, -10.0f }, 45, { 0, 0 } },
};

JointEmitterPoint gJointEmitterPoints10[57] = {
    { { 0.0f, 0.0f, -110.0f }, 1, { 0, 0 } },
    { { 52.0f, 0.0f, -82.0f }, 1, { 0, 0 } },
    { { 79.0f, 19.0f, -66.0f }, 1, { 0, 0 } },
    { { 111.0f, 19.0f, -34.0f }, 1, { 0, 0 } },
    { { 0.0f, 0.0f, 114.0f }, 1, { 0, 0 } },
    { { -44.0f, 8.0f, 114.0f }, 1, { 0, 0 } },
    { { -91.0f, 19.0f, 86.0f }, 1, { 0, 0 } },
    { { -52.0f, 0.0f, -82.0f }, 1, { 0, 0 } },
    { { -79.0f, 19.0f, -66.0f }, 1, { 0, 0 } },
    { { -111.0f, 19.0f, -34.0f }, 1, { 0, 0 } },
    { { 44.0f, 8.0f, 114.0f }, 1, { 0, 0 } },
    { { 91.0f, 19.0f, 86.0f }, 1, { 0, 0 } },
    { { -2.0f, 1.0f, -118.0f }, 2, { 0, 0 } },
    { { -67.0f, 24.0f, -78.0f }, 2, { 0, 0 } },
    { { -37.0f, 65.0f, -82.0f }, 2, { 0, 0 } },
    { { -82.0f, 101.0f, -35.0f }, 2, { 0, 0 } },
    { { -36.0f, 101.0f, -35.0f }, 2, { 0, 0 } },
    { { 67.0f, 24.0f, -78.0f }, 2, { 0, 0 } },
    { { 37.0f, 65.0f, -82.0f }, 2, { 0, 0 } },
    { { 82.0f, 101.0f, -35.0f }, 2, { 0, 0 } },
    { { 36.0f, 101.0f, -35.0f }, 2, { 0, 0 } },
    { { 0.0f, 74.0f, 1.0f }, 3, { 0, 0 } },
    { { -24.0f, 74.0f, 36.0f }, 3, { 0, 0 } },
    { { -51.0f, 58.0f, -3.0f }, 3, { 0, 0 } },
    { { 24.0f, 74.0f, 36.0f }, 3, { 0, 0 } },
    { { 51.0f, 58.0f, -3.0f }, 3, { 0, 0 } },
    { { -1.0f, 58.0f, 98.0f }, 11, { 0, 0 } },
    { { 62.0f, 19.0f, 62.0f }, 11, { 0, 0 } },
    { { 74.0f, 94.0f, 62.0f }, 11, { 0, 0 } },
    { { 112.0f, 44.0f, 24.0f }, 11, { 0, 0 } },
    { { 38.0f, 121.0f, 71.0f }, 11, { 0, 0 } },
    { { -62.0f, 19.0f, 62.0f }, 11, { 0, 0 } },
    { { -74.0f, 94.0f, 62.0f }, 11, { 0, 0 } },
    { { -112.0f, 44.0f, 24.0f }, 11, { 0, 0 } },
    { { -38.0f, 121.0f, 71.0f }, 11, { 0, 0 } },
    { { 0.0f, 31.0f, 0.0f }, 13, { 0, 0 } },
    { { 35.0f, 2.0f, 28.0f }, 13, { 0, 0 } },
    { { 17.0f, 2.0f, -31.0f }, 13, { 0, 0 } },
    { { 56.0f, 2.0f, -31.0f }, 13, { 0, 0 } },
    { { 56.0f, 2.0f, 38.0f }, 13, { 0, 0 } },
    { { 0.0f, 28.0f, 0.0f }, 14, { 0, 0 } },
    { { 17.0f, 28.0f, 27.0f }, 14, { 0, 0 } },
    { { 61.0f, 28.0f, 18.0f }, 14, { 0, 0 } },
    { { 61.0f, 28.0f, -39.0f }, 14, { 0, 0 } },
    { { 50.0f, 10.0f, 1.0f }, 15, { 0, 0 } },
    { { 34.0f, 21.0f, 3.0f }, 17, { 0, 0 } },
    { { 0.0f, 31.0f, 0.0f }, 22, { 0, 0 } },
    { { -35.0f, 2.0f, 28.0f }, 22, { 0, 0 } },
    { { -17.0f, 2.0f, -31.0f }, 22, { 0, 0 } },
    { { -56.0f, 2.0f, -31.0f }, 22, { 0, 0 } },
    { { -56.0f, 2.0f, 38.0f }, 22, { 0, 0 } },
    { { 0.0f, 28.0f, 0.0f }, 23, { 0, 0 } },
    { { -17.0f, 28.0f, 27.0f }, 23, { 0, 0 } },
    { { -61.0f, 28.0f, 18.0f }, 23, { 0, 0 } },
    { { -61.0f, 28.0f, -39.0f }, 23, { 0, 0 } },
    { { -50.0f, 10.0f, 1.0f }, 24, { 0, 0 } },
    { { 34.0f, 21.0f, 3.0f }, 26, { 0, 0 } },
};

JointEmitterPoint gJointEmitterPoints11[14] = {
    { { 0.0f, 0.0f, 114.0f }, 1, { 0, 0 } },
    { { -44.0f, 8.0f, 114.0f }, 1, { 0, 0 } },
    { { -91.0f, 19.0f, 86.0f }, 1, { 0, 0 } },
    { { 44.0f, 8.0f, 114.0f }, 1, { 0, 0 } },
    { { 91.0f, 19.0f, 86.0f }, 1, { 0, 0 } },
    { { -1.0f, 58.0f, 98.0f }, 11, { 0, 0 } },
    { { 62.0f, 19.0f, 62.0f }, 11, { 0, 0 } },
    { { 74.0f, 94.0f, 62.0f }, 11, { 0, 0 } },
    { { 112.0f, 44.0f, 24.0f }, 11, { 0, 0 } },
    { { 38.0f, 121.0f, 71.0f }, 11, { 0, 0 } },
    { { -62.0f, 19.0f, 62.0f }, 11, { 0, 0 } },
    { { -74.0f, 94.0f, 62.0f }, 11, { 0, 0 } },
    { { -112.0f, 44.0f, 24.0f }, 11, { 0, 0 } },
    { { -38.0f, 121.0f, 71.0f }, 11, { 0, 0 } },
};

JointEmitterPoint gJointEmitterPoints12[11] = {
    { { 0.0f, 31.0f, 0.0f }, 13, { 0, 0 } },
    { { 35.0f, 2.0f, 28.0f }, 13, { 0, 0 } },
    { { 17.0f, 2.0f, -31.0f }, 13, { 0, 0 } },
    { { 56.0f, 2.0f, -31.0f }, 13, { 0, 0 } },
    { { 56.0f, 2.0f, 38.0f }, 13, { 0, 0 } },
    { { 0.0f, 28.0f, 0.0f }, 14, { 0, 0 } },
    { { 17.0f, 28.0f, 27.0f }, 14, { 0, 0 } },
    { { 61.0f, 28.0f, 18.0f }, 14, { 0, 0 } },
    { { 61.0f, 28.0f, -39.0f }, 14, { 0, 0 } },
    { { 50.0f, 10.0f, 1.0f }, 15, { 0, 0 } },
    { { 34.0f, 21.0f, 3.0f }, 17, { 0, 0 } },
};

JointEmitterPoint gJointEmitterPoints13[11] = {
    { { 0.0f, 31.0f, 0.0f }, 22, { 0, 0 } },
    { { -35.0f, 2.0f, 28.0f }, 22, { 0, 0 } },
    { { -17.0f, 2.0f, -31.0f }, 22, { 0, 0 } },
    { { -56.0f, 2.0f, -31.0f }, 22, { 0, 0 } },
    { { -56.0f, 2.0f, 38.0f }, 22, { 0, 0 } },
    { { 0.0f, 28.0f, 0.0f }, 23, { 0, 0 } },
    { { -17.0f, 28.0f, 27.0f }, 23, { 0, 0 } },
    { { -61.0f, 28.0f, 18.0f }, 23, { 0, 0 } },
    { { -61.0f, 28.0f, -39.0f }, 23, { 0, 0 } },
    { { -50.0f, 10.0f, 1.0f }, 24, { 0, 0 } },
    { { 34.0f, 21.0f, 3.0f }, 26, { 0, 0 } },
};

JointEmitterPoint gJointEmitterPoints14And15[53] = {
    { { 26.0f, 0.0f, 0.0f }, 1, { 0, 0 } },
    { { 26.0f, 0.0f, 0.0f }, 1, { 0, 0 } },
    { { 0.0f, 0.0f, -22.0f }, 1, { 0, 0 } },
    { { -29.0f, 0.0f, 9.0f }, 1, { 0, 0 } },
    { { 12.0f, 15.0f, -14.0f }, 1, { 0, 0 } },
    { { -17.0f, 9.0f, 21.0f }, 1, { 0, 0 } },
    { { -8.0f, 28.0f, -14.0f }, 1, { 0, 0 } },
    { { 18.0f, -1.0f, 19.0f }, 1, { 0, 0 } },
    { { 0.0f, -21.0f, 19.0f }, 1, { 0, 0 } },
    { { -6.0f, 24.0f, 13.0f }, 1, { 0, 0 } },
    { { 1.0f, 5.0f, 0.0f }, 2, { 0, 0 } },
    { { 10.0f, -4.0f, -3.0f }, 2, { 0, 0 } },
    { { 10.0f, -13.0f, -6.0f }, 2, { 0, 0 } },
    { { 6.0f, 0.0f, 0.0f }, 3, { 0, 0 } },
    { { 12.0f, -12.0f, 6.0f }, 3, { 0, 0 } },
    { { 15.0f, -18.0f, -8.0f }, 3, { 0, 0 } },
    { { 14.0f, -10.0f, 0.0f }, 4, { 0, 0 } },
    { { 17.0f, -19.0f, 12.0f }, 4, { 0, 0 } },
    { { -1.0f, -5.0f, 0.0f }, 7, { 0, 0 } },
    { { -10.0f, 4.0f, -4.0f }, 7, { 0, 0 } },
    { { -6.0f, 0.0f, 0.0f }, 8, { 0, 0 } },
    { { -12.0f, -15.0f, 0.0f }, 8, { 0, 0 } },
    { { 10.0f, -17.0f, 0.0f }, 10, { 0, 0 } },
    { { 10.0f, 8.0f, 23.0f }, 10, { 0, 0 } },
    { { 3.0f, 8.0f, -12.0f }, 10, { 0, 0 } },
    { { 0.0f, 0.0f, 14.0f }, 12, { 0, 0 } },
    { { 10.0f, -8.0f, 12.0f }, 15, { 0, 0 } },
    { { -14.0f, 0.0f, 21.0f }, 15, { 0, 0 } },
    { { 18.0f, 0.0f, 0.0f }, 16, { 0, 0 } },
    { { 18.0f, -14.0f, 28.0f }, 16, { 0, 0 } },
    { { 0.0f, -5.0f, -14.0f }, 17, { 0, 0 } },
    { { 8.0f, -5.0f, 5.0f }, 17, { 0, 0 } },
    { { 0.0f, -12.0f, -10.0f }, 18, { 0, 0 } },
    { { 12.0f, 3.0f, 17.0f }, 18, { 0, 0 } },
    { { 0.0f, 0.0f, 38.0f }, 19, { 0, 0 } },
    { { 0.0f, -10.0f, -14.0f }, 20, { 0, 0 } },
    { { 0.0f, -10.0f, -14.0f }, 21, { 0, 0 } },
    { { 0.0f, -10.0f, -5.0f }, 22, { 0, 0 } },
    { { 0.0f, 10.0f, 15.0f }, 23, { 0, 0 } },
    { { 0.0f, 9.0f, -21.0f }, 24, { 0, 0 } },
    { { -23.0f, 19.0f, -49.0f }, 24, { 0, 0 } },
    { { 13.0f, 13.0f, -24.0f }, 24, { 0, 0 } },
    { { 0.0f, 24.0f, -17.0f }, 25, { 0, 0 } },
    { { -42.0f, 18.0f, -46.0f }, 25, { 0, 0 } },
    { { 23.0f, 21.0f, -17.0f }, 25, { 0, 0 } },
    { { 40.0f, -1.0f, 0.0f }, 26, { 0, 0 } },
    { { -38.0f, -1.0f, -26.0f }, 26, { 0, 0 } },
    { { -8.0f, 35.0f, -35.0f }, 26, { 0, 0 } },
    { { 0.0f, 0.0f, -38.0f }, 27, { 0, 0 } },
    { { 0.0f, -32.0f, 12.0f }, 27, { 0, 0 } },
    { { 0.0f, -21.0f, 1.0f }, 27, { 0, 0 } },
    { { 42.0f, -14.0f, -6.0f }, 26, { 0, 0 } },
    { { -32.0f, -14.0f, -6.0f }, 25, { 0, 0 } },
};

/* The 17 particle definitions. */
JointParticleDefinition gJointParticleDefinitions[17] = {
    { 22.6f, 13.786f, 57.969f, 42.714f, 118.763f, 25137.0f, 6733.0f, { 0.5f, 0.455f, 0.05f }, 32, 8, 0.85f, 0.262f, 47, 0, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 22.6f, 13.786f, 2.3883228f, 1.7598168f, 4.8930354f, 25137.0f, 6733.0f, { 0.0f, 0.815f, 0.034f }, 17, 15, 0.85f, 0.262f, 11, 17, 0, 9, 6, { 8, 7, 0, 6 }, 0 },
    { 19.1196f, 11.662956f, 41.737682f, 30.754082f, 85.50936f, 25137.0f, 6733.0f, { 0.243f, 0.295f, 0.037f }, 37, 6, 0.575f, 0.332f, 42, 23, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 28.656801f, 17.480648f, 65.56294f, 48.309536f, 134.32095f, 25137.0f, 6733.0f, { 0.03f, 0.735f, -0.02f }, 13, 19, 1.0f, 0.5f, 7, 14, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 13.469601f, 8.216456f, 35.82484f, 26.397251f, 73.39553f, 25137.0f, 6733.0f, { 0.309f, 0.279f, -0.007f }, 32, 8, 0.5f, 0.209f, 40, 15, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 14.464f, 8.82304f, 37.10016f, 27.33696f, 76.008316f, 25137.0f, 6733.0f, { 0.419f, 0.0f, 0.022f }, 25, 10, 0.853f, 0.099f, 30, 4, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 7.006f, 4.27366f, 20.521027f, 15.120756f, 42.042103f, 25137.0f, 6733.0f, { 0.154f, 0.5f, 0.015f }, 40, 6, 0.706f, 0.279f, 36, 8, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 51.5506f, 31.445866f, 2.434698f, 1.793988f, 4.988046f, 25137.0f, 6733.0f, { 0.144f, 0.0f, -0.11f }, 24, 10, 1.0f, 0.5f, 25, 0, 0, 9, 6, { 8, 7, 0, 6 }, 0 },
    { 43.188602f, 26.345047f, 60.809483f, 44.806988f, 124.58239f, 25137.0f, 6733.0f, { 0.288f, 0.5f, -0.014f }, 18, 14, 0.863f, 0.5f, 35, 10, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 84.524f, 51.559643f, 5.008522f, 3.6904898f, 10.261124f, 25137.0f, 6733.0f, { 0.226f, 0.801f, 0.011f }, 29, 8, 0.85f, 0.262f, 23, 17, 0, 9, 6, { 8, 7, 0, 6 }, 0 },
    { 32.5214f, 19.838055f, 3.3390145f, 2.4603264f, 6.840749f, 25137.0f, 6733.0f, { 0.0f, 0.137f, -0.011f }, 25, 10, 0.85f, 0.262f, 23, 10, 0, 9, 6, { 8, 7, 0, 6 }, 0 },
    { 23.2328f, 14.1720085f, 4.295503f, 3.1651075f, 8.800339f, 25137.0f, 6733.0f, { 0.0f, 0.0f, 0.011f }, 17, 15, 0.85f, 0.262f, 21, 14, 0, 9, 6, { 8, 7, 0, 6 }, 0 },
    { 24.1594f, 14.737234f, 3.5766876f, 2.635454f, 7.3276772f, 25137.0f, 6733.0f, { 0.0f, 0.0f, -0.0f }, 17, 15, 0.85f, 0.262f, 15, 7, 0, 9, 6, { 8, 7, 0, 6 }, 0 },
    { 8.3f, 17.9f, 25.4f, 29.5f, 57.969f, 25137.0f, 6733.0f, { 0.3f, 0.455f, -0.033f }, 22, 11, 0.85f, 0.308f, 36, 14, 0, 12, 5, { 7, 7, 0, 5 }, 1 },
    { 33.5836f, 20.485996f, 79.88129f, 58.859894f, 163.65541f, 25137.0f, 6733.0f, { 0.293f, 0.80100006f, -0.039f }, 15, 17, 0.14f, 0.091000006f, 20, 40, 0, 9, 5, { 7, 8, 0, 5 }, 0 },
    { 22.6f, 13.786f, 57.969f, 42.714f, 118.763f, 25137.0f, 6733.0f, { 0.5f, 0.455f, 0.05f }, 32, 8, 0.85f, 0.262f, 47, 0, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
    { 28.656801f, 17.480648f, 65.56294f, 48.309536f, 134.32095f, 25137.0f, 6733.0f, { 0.03f, 0.735f, -0.02f }, 13, 19, 1.0f, 0.5f, 7, 14, 0, 9, 5, { 7, 7, 0, 5 }, 0 },
};

/* The 24 emitters. */
JointEmitterConfig gJointEmitterConfigs[24] = {
    { &gJointParticleDefinitions[0], 72, gJointEmitterShared72Points, 4.0f, 72, 10, 0, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[1], 51, gJointEmitterPoints1And8, 5.0f, 13, 15, 10, 2, 2, { 0, 0 },
      22.1f, 47.1f, 0.0f, { 0.0f, -24.3f, -17.6f }, 1 },
    { &gJointParticleDefinitions[2], 51, gJointEmitterPoints1And8, 5.0f, 23, 17, 33, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[3], 51, gJointEmitterPoints1And8, 5.0f, 51, 12, 8, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[4], 72, gJointEmitterShared72Points, 0.919f, 2, 8, 2, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[5], 72, gJointEmitterShared72Points, 2.096f, 12, 22, 4, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[6], 72, gJointEmitterShared72Points, 4.0f, 13, 13, 4, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[7], 72, gJointEmitterShared72Points, 5.0f, 72, 3, 0, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[8], 72, gJointEmitterShared72Points, 2.363f, 3, 10, 4, 2, 4, { 0, 0 },
      28.8f, 65.8f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[9], 20, NULL, 5.5f, 7, 8, 8, 1, 2, { 0, 0 },
      110.3f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[10], 20, NULL, 5.0f, 13, 10, 11, 1, 2, { 0, 0 },
      30.8f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[11], 20, NULL, 5.0f, 14, 7, 14, 1, 2, { 0, 0 },
      27.4f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 4 },
    { &gJointParticleDefinitions[12], 20, NULL, 5.0f, 13, 12, 7, 1, 2, { 0, 0 },
      37.7f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[1], 29, gJointEmitterPoints7And9, 5.0f, 13, 15, 10, 2, 1, { 0, 0 },
      22.1f, 47.1f, 0.0f, { 0.0f, -24.3f, -17.6f }, 1 },
    { &gJointParticleDefinitions[2], 29, gJointEmitterPoints7And9, 5.0f, 23, 17, 33, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[3], 29, gJointEmitterPoints7And9, 5.0f, 51, 12, 8, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[13], 51, gJointEmitterPoints1And8, 1.5f, 51, 18, 10, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[13], 29, gJointEmitterPoints7And9, 1.5f, 29, 18, 10, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[14], 57, gJointEmitterPoints10, 5.0f, 57, 3, 13, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[14], 14, gJointEmitterPoints11, 5.0f, 14, 3, 13, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[14], 11, gJointEmitterPoints12, 5.0f, 11, 3, 13, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[14], 11, gJointEmitterPoints13, 5.0f, 11, 3, 13, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[15], 72, gJointEmitterPoints14And15, 4.0f, 72, 10, 0, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
    { &gJointParticleDefinitions[16], 51, &gJointEmitterPoints14And15[1], 5.0f, 51, 12, 8, 1, 1, { 0, 0 },
      1.0f, 1.0f, 0.0f, { 0.0f, 0.0f, 0.0f }, 0 },
};

/* For each record six rows of emitter pointers: one for each animation group, a default and one for an owner
 * without bones or with all four low bits of its flags74 set. */
JointEmitterConfig *gJointEmitterRows0[12] = {
    &gJointEmitterConfigs[0], &gJointEmitterConfigs[0],
    &gJointEmitterConfigs[0], &gJointEmitterConfigs[0],
    &gJointEmitterConfigs[0], &gJointEmitterConfigs[0],
    &gJointEmitterConfigs[0], &gJointEmitterConfigs[0],
    &gJointEmitterConfigs[0], &gJointEmitterConfigs[0],
    &gJointEmitterConfigs[0], &gJointEmitterConfigs[0],
};

JointEmitterConfig *gJointEmitterRows1[30] = {
    &gJointEmitterConfigs[2], &gJointEmitterConfigs[3], &gJointEmitterConfigs[1], &gJointEmitterConfigs[2],
        &gJointEmitterConfigs[2],
    &gJointEmitterConfigs[2], &gJointEmitterConfigs[3], &gJointEmitterConfigs[1], &gJointEmitterConfigs[2],
        &gJointEmitterConfigs[2],
    &gJointEmitterConfigs[2], &gJointEmitterConfigs[3], &gJointEmitterConfigs[1], &gJointEmitterConfigs[2],
        &gJointEmitterConfigs[2],
    &gJointEmitterConfigs[2], &gJointEmitterConfigs[3], &gJointEmitterConfigs[1], &gJointEmitterConfigs[2],
        &gJointEmitterConfigs[2],
    &gJointEmitterConfigs[2], &gJointEmitterConfigs[3], &gJointEmitterConfigs[1], &gJointEmitterConfigs[2],
        &gJointEmitterConfigs[2],
    &gJointEmitterConfigs[2], &gJointEmitterConfigs[3], &gJointEmitterConfigs[1], &gJointEmitterConfigs[2],
        &gJointEmitterConfigs[2],
};

JointEmitterConfig *gJointEmitterRows7[30] = {
    &gJointEmitterConfigs[14], &gJointEmitterConfigs[15], &gJointEmitterConfigs[13], &gJointEmitterConfigs[14],
        &gJointEmitterConfigs[14],
    &gJointEmitterConfigs[14], &gJointEmitterConfigs[15], &gJointEmitterConfigs[13], &gJointEmitterConfigs[14],
        &gJointEmitterConfigs[14],
    &gJointEmitterConfigs[14], &gJointEmitterConfigs[15], &gJointEmitterConfigs[13], &gJointEmitterConfigs[14],
        &gJointEmitterConfigs[14],
    &gJointEmitterConfigs[14], &gJointEmitterConfigs[15], &gJointEmitterConfigs[13], &gJointEmitterConfigs[14],
        &gJointEmitterConfigs[14],
    &gJointEmitterConfigs[14], &gJointEmitterConfigs[15], &gJointEmitterConfigs[13], &gJointEmitterConfigs[14],
        &gJointEmitterConfigs[14],
    &gJointEmitterConfigs[14], &gJointEmitterConfigs[15], &gJointEmitterConfigs[13], &gJointEmitterConfigs[14],
        &gJointEmitterConfigs[14],
};

JointEmitterConfig *gJointEmitterRows2[18] = {
    &gJointEmitterConfigs[4], &gJointEmitterConfigs[5], &gJointEmitterConfigs[8],
    &gJointEmitterConfigs[4], &gJointEmitterConfigs[5], &gJointEmitterConfigs[8],
    &gJointEmitterConfigs[4], &gJointEmitterConfigs[5], &gJointEmitterConfigs[8],
    &gJointEmitterConfigs[4], &gJointEmitterConfigs[5], &gJointEmitterConfigs[8],
    &gJointEmitterConfigs[4], &gJointEmitterConfigs[5], &gJointEmitterConfigs[8],
    &gJointEmitterConfigs[4], &gJointEmitterConfigs[5], &gJointEmitterConfigs[8],
};

JointEmitterConfig *gJointEmitterRows3[18] = {
    &gJointEmitterConfigs[7], &gJointEmitterConfigs[6], &gJointEmitterConfigs[6],
    &gJointEmitterConfigs[7], &gJointEmitterConfigs[6], &gJointEmitterConfigs[6],
    &gJointEmitterConfigs[7], &gJointEmitterConfigs[6], &gJointEmitterConfigs[6],
    &gJointEmitterConfigs[7], &gJointEmitterConfigs[6], &gJointEmitterConfigs[6],
    &gJointEmitterConfigs[7], &gJointEmitterConfigs[6], &gJointEmitterConfigs[6],
    &gJointEmitterConfigs[7], &gJointEmitterConfigs[6], &gJointEmitterConfigs[6],
};

JointEmitterConfig *gJointEmitterRows5[12] = {
    &gJointEmitterConfigs[10], &gJointEmitterConfigs[10],
    &gJointEmitterConfigs[10], &gJointEmitterConfigs[10],
    &gJointEmitterConfigs[10], &gJointEmitterConfigs[10],
    &gJointEmitterConfigs[10], &gJointEmitterConfigs[10],
    &gJointEmitterConfigs[10], &gJointEmitterConfigs[10],
    &gJointEmitterConfigs[10], &gJointEmitterConfigs[10],
};

JointEmitterConfig *gJointEmitterRows6[18] = {
    &gJointEmitterConfigs[11], &gJointEmitterConfigs[12], &gJointEmitterConfigs[12],
    &gJointEmitterConfigs[11], &gJointEmitterConfigs[12], &gJointEmitterConfigs[12],
    &gJointEmitterConfigs[11], &gJointEmitterConfigs[12], &gJointEmitterConfigs[12],
    &gJointEmitterConfigs[11], &gJointEmitterConfigs[12], &gJointEmitterConfigs[12],
    &gJointEmitterConfigs[11], &gJointEmitterConfigs[12], &gJointEmitterConfigs[12],
    &gJointEmitterConfigs[11], &gJointEmitterConfigs[12], &gJointEmitterConfigs[12],
};

JointEmitterConfig *gJointEmitterRows4[12] = {
    &gJointEmitterConfigs[9], &gJointEmitterConfigs[9],
    &gJointEmitterConfigs[9], &gJointEmitterConfigs[9],
    &gJointEmitterConfigs[9], &gJointEmitterConfigs[9],
    &gJointEmitterConfigs[9], &gJointEmitterConfigs[9],
    &gJointEmitterConfigs[9], &gJointEmitterConfigs[9],
    &gJointEmitterConfigs[9], &gJointEmitterConfigs[9],
};

JointEmitterConfig *gJointEmitterRows8[30] = {
    &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16],
        &gJointEmitterConfigs[16],
    &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16],
        &gJointEmitterConfigs[16],
    &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16],
        &gJointEmitterConfigs[16],
    &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16],
        &gJointEmitterConfigs[16],
    &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16],
        &gJointEmitterConfigs[16],
    &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16], &gJointEmitterConfigs[16],
        &gJointEmitterConfigs[16],
};

JointEmitterConfig *gJointEmitterRows9[30] = {
    &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17],
        &gJointEmitterConfigs[17],
    &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17],
        &gJointEmitterConfigs[17],
    &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17],
        &gJointEmitterConfigs[17],
    &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17],
        &gJointEmitterConfigs[17],
    &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17],
        &gJointEmitterConfigs[17],
    &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17], &gJointEmitterConfigs[17],
        &gJointEmitterConfigs[17],
};

JointEmitterConfig *gJointEmitterRows10[12] = {
    &gJointEmitterConfigs[18], &gJointEmitterConfigs[18],
    &gJointEmitterConfigs[18], &gJointEmitterConfigs[18],
    &gJointEmitterConfigs[18], &gJointEmitterConfigs[18],
    &gJointEmitterConfigs[18], &gJointEmitterConfigs[18],
    &gJointEmitterConfigs[18], &gJointEmitterConfigs[18],
    &gJointEmitterConfigs[18], &gJointEmitterConfigs[18],
};

JointEmitterConfig *gJointEmitterRows11[12] = {
    &gJointEmitterConfigs[19], &gJointEmitterConfigs[19],
    &gJointEmitterConfigs[19], &gJointEmitterConfigs[19],
    &gJointEmitterConfigs[19], &gJointEmitterConfigs[19],
    &gJointEmitterConfigs[19], &gJointEmitterConfigs[19],
    &gJointEmitterConfigs[19], &gJointEmitterConfigs[19],
    &gJointEmitterConfigs[19], &gJointEmitterConfigs[19],
};

JointEmitterConfig *gJointEmitterRows12[12] = {
    &gJointEmitterConfigs[20], &gJointEmitterConfigs[20],
    &gJointEmitterConfigs[20], &gJointEmitterConfigs[20],
    &gJointEmitterConfigs[20], &gJointEmitterConfigs[20],
    &gJointEmitterConfigs[20], &gJointEmitterConfigs[20],
    &gJointEmitterConfigs[20], &gJointEmitterConfigs[20],
    &gJointEmitterConfigs[20], &gJointEmitterConfigs[20],
};

JointEmitterConfig *gJointEmitterRows13[12] = {
    &gJointEmitterConfigs[21], &gJointEmitterConfigs[21],
    &gJointEmitterConfigs[21], &gJointEmitterConfigs[21],
    &gJointEmitterConfigs[21], &gJointEmitterConfigs[21],
    &gJointEmitterConfigs[21], &gJointEmitterConfigs[21],
    &gJointEmitterConfigs[21], &gJointEmitterConfigs[21],
    &gJointEmitterConfigs[21], &gJointEmitterConfigs[21],
};

JointEmitterConfig *gJointEmitterRows14[12] = {
    &gJointEmitterConfigs[22], &gJointEmitterConfigs[22],
    &gJointEmitterConfigs[22], &gJointEmitterConfigs[22],
    &gJointEmitterConfigs[22], &gJointEmitterConfigs[22],
    &gJointEmitterConfigs[22], &gJointEmitterConfigs[22],
    &gJointEmitterConfigs[22], &gJointEmitterConfigs[22],
    &gJointEmitterConfigs[22], &gJointEmitterConfigs[22],
};

JointEmitterConfig *gJointEmitterRows15[12] = {
    &gJointEmitterConfigs[23], &gJointEmitterConfigs[23],
    &gJointEmitterConfigs[23], &gJointEmitterConfigs[23],
    &gJointEmitterConfigs[23], &gJointEmitterConfigs[23],
    &gJointEmitterConfigs[23], &gJointEmitterConfigs[23],
    &gJointEmitterConfigs[23], &gJointEmitterConfigs[23],
    &gJointEmitterConfigs[23], &gJointEmitterConfigs[23],
};

/* Animation ids compared with the owner's animationId. */
u8 gJointEmitterSharedAnimations0[7] = { 15, 0, 1, 11, 233, 33, 54 };

u8 gJointEmitterSharedAnimations1[1] = { 2 };

u8 gJointEmitterSharedAnimations2[6] = { 50, 56, 57, 55, 105, 207 };

u8 gJointEmitterAnimations2[10] = { 0, 4, 7, 9, 12, 13, 14, 15, 16, 17 };

u8 gJointEmitterAnimations3[2] = { 2, 6 };

u8 gJointEmitterAnimations6[1] = { 2 };

JointEmitterAnimationGroup gJointEmitterSharedGroups[3] = {
    { 7, { 0, 0 }, gJointEmitterSharedAnimations0 },
    { 1, { 0, 0 }, gJointEmitterSharedAnimations1 },
    { 6, { 0, 0 }, gJointEmitterSharedAnimations2 },
};

JointEmitterAnimationGroup gJointEmitterGroups2[1] = {
    { 10, { 0, 0 }, gJointEmitterAnimations2 },
};

JointEmitterAnimationGroup gJointEmitterGroups3[1] = {
    { 2, { 0, 0 }, gJointEmitterAnimations3 },
};

JointEmitterAnimationGroup gJointEmitterGroups6[1] = {
    { 1, { 0, 0 }, gJointEmitterAnimations6 },
};

/* The 16 records that gJointEmitterProfiles of joint_emitter_presets points at. */
JointEmitterProfile gJointEmitterProfile0 = { gJointEmitterRows0, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile1 = { gJointEmitterRows1, 3, 0, gJointEmitterSharedGroups };
JointEmitterProfile gJointEmitterProfile7 = { gJointEmitterRows7, 3, 0, gJointEmitterSharedGroups };
JointEmitterProfile gJointEmitterProfile2 = { gJointEmitterRows2, 1, 0, gJointEmitterGroups2 };
JointEmitterProfile gJointEmitterProfile3 = { gJointEmitterRows3, 1, 0, gJointEmitterGroups3 };
JointEmitterProfile gJointEmitterProfile5 = { gJointEmitterRows5, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile6 = { gJointEmitterRows6, 1, 0, gJointEmitterGroups6 };
JointEmitterProfile gJointEmitterProfile4 = { gJointEmitterRows4, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile8 = { gJointEmitterRows8, 3, 0, gJointEmitterSharedGroups };
JointEmitterProfile gJointEmitterProfile9 = { gJointEmitterRows9, 3, 0, gJointEmitterSharedGroups };
JointEmitterProfile gJointEmitterProfile10 = { gJointEmitterRows10, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile11 = { gJointEmitterRows11, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile12 = { gJointEmitterRows12, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile13 = { gJointEmitterRows13, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile14 = { gJointEmitterRows14, 0, 0, NULL };
JointEmitterProfile gJointEmitterProfile15 = { gJointEmitterRows15, 0, 0, NULL };

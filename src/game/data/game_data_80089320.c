#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80089320-0x8008946C (332 bytes, placed with the four zero
 * bytes up to 0x80089470).
 * Original file unknown. The three tables follow the sound table that placed_object_target_motion owns
 * (0x80089260-0x80089320) and are read by three units in link order: placed_object_target_motion, placed_object_texture_animation and
 * placed_object_mesh_and_sway. None of them starts on a 16-byte address after the first, so they are one object's data,
 * and no single one of those units can hold it. The code from placed_object_spin_and_drop to placed_object_follow_and_sink has no padding
 * between its units, and their literals form one run in .rodata (0x800A2F70-0x800A337F) with tables of
 * placed_object_mesh_and_sway in front of the literals of placed_object_spin_and_drop: the bytes show one original object mapped as those
 * 14 units, of which this is part of the .data.
 * Candidates: that one object. The unit boundaries are not changed here.
 * Read by: placed_object_target_motion (gPlacedObjectMorphAnimations), placed_object_texture_animation (gPlacedObjectTextureSequences),
 * placed_object_mesh_and_sway (gPlacedObjectScrollPresets).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* placed_object_interpolate_morph_frames reads a bank and frame count by an unchecked index.
 * Two entries, both zero, fit before the next table. */
PlacedObjectMorphAnimation gPlacedObjectMorphAnimations[2] = { { 0, 0 }, { 0, 0 } };
/* placed_object_animate_texture searches all 24 rows. The frame lists are in game_data_80090150.c. */
PlacedObjectTextureSequence gPlacedObjectTextureSequences[24] = {
    { gPlacedObjectBounceTextures, 15, 11, LEVEL_W1_TRAINING, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 10, LEVEL_W1_TRAINING, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 12, LEVEL_W1_TRAINING, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 7, LEVEL_THE_WINDMILL, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 9, LEVEL_THE_WINDMILL, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 12, LEVEL_THE_WINDMILL, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 13, LEVEL_THE_WINDMILL, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 7, LEVEL_W1_WINDMILL_EXPLODED, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 9, LEVEL_W1_WINDMILL_EXPLODED, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 11, LEVEL_W1_WINDMILL_EXPLODED, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 7, LEVEL_W1_DOG_FISH, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 4, LEVEL_W1_DOG_FISH, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 5, LEVEL_W1_DOG_FISH, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 6, LEVEL_W1_DOG_FISH, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 9, LEVEL_W1_DOG_FISH, 2, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 10, LEVEL_W1_DOG_FISH, 1, 1, { 0 } },
    { gPlacedObjectLoopTextures, 3, 9, LEVEL_W1_DOG_FISH_NURSERY_PART1, 6, 0, { 0 } },
    { gPlacedObjectLoopTextures, 3, 9, LEVEL_W1_INSIDE_SAFE, 6, 0, { 0 } },
    { gPlacedObjectBounceTextures, 15, 9, LEVEL_W3_HORROR_INTRO, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 10, LEVEL_W3_HORROR_INTRO, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 11, LEVEL_W3_HORROR_INTRO, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 12, LEVEL_W3_HORROR_INTRO, 1, 1, { 0 } },
    { gPlacedObjectBounceTextures, 15, 13, LEVEL_W3_HORROR_INTRO, 1, 1, { 0 } },
    { &gLevelSegmentTextureIds[5], 3, 255, LEVEL_W1_DOG_FISH_NURSERY_PART1, 3, 0, { 0 } },
};
/* placed_object_update_linked_scroll uses an unchecked byte as the index and updates the counter.
 * Two records fit before the matrix at 0x80089470. */
PlacedObjectScrollPreset gPlacedObjectScrollPresets[2] = {
    { 0.67f, 0.026f, 73, 794, 230, 0, 25, 0, 0, { 0 } },
    { 0.67f, 0.026f, 73, 794, 230, 0, 25, 128, 0, { 0 } },
};

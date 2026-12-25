#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80089320-0x8008946C (332 bytes, placed with the four zero
 * bytes up to 0x80089470).
 * Original file unknown. The three tables follow the sound table that game_143DE0 owns
 * (0x80089260-0x80089320) and are read by three units in link order: game_143DE0, game_1478C0 and
 * game_1483E0. None of them starts on a 16-byte address after the first, so they are one object's data,
 * and no single one of those units can hold it. The code from game_142560 to game_14C3F0 has no padding
 * between its units, and their literals form one run in .rodata (0x800A2F70-0x800A337F) with tables of
 * game_1483E0 in front of the literals of game_142560: the bytes show one original object mapped as those
 * 14 units, of which this is part of the .data.
 * Candidates: that one object. The unit boundaries are not changed here.
 * Read by: game_143DE0 (D_80089320), game_1478C0 (D_80089324), game_1483E0 (D_80089444).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* func_15116EA4 takes the bank and the frame count of a morph animation by a number it does not bound; two
 * entries, both zero, are the space before the next table. */
Game143DE0MorphAnim D_80089320[2] = { { 0, 0 }, { 0, 0 } };
/* The texture sequences that func_1511A494 searches in a loop over 24. The frame lists they name are in
 * game_data_80090150.c. */
Game1478C0Sequence D_80089324[24] = {
    { D_8009177C, 15, 11, D_BACKGROUNDS_W1_TRAINING, 1, 1, { 0 } },
    { D_8009177C, 15, 10, D_BACKGROUNDS_W1_TRAINING, 1, 1, { 0 } },
    { D_8009177C, 15, 12, D_BACKGROUNDS_W1_TRAINING, 1, 1, { 0 } },
    { D_8009177C, 15, 7, D_BACKGROUNDS_THE_WINDMILL, 1, 1, { 0 } },
    { D_8009177C, 15, 9, D_BACKGROUNDS_THE_WINDMILL, 1, 1, { 0 } },
    { D_8009177C, 15, 12, D_BACKGROUNDS_THE_WINDMILL, 1, 1, { 0 } },
    { D_8009177C, 15, 13, D_BACKGROUNDS_THE_WINDMILL, 1, 1, { 0 } },
    { D_8009177C, 15, 7, D_BACKGROUNDS_W1_WINDMILL_EXPLODED, 1, 1, { 0 } },
    { D_8009177C, 15, 9, D_BACKGROUNDS_W1_WINDMILL_EXPLODED, 1, 1, { 0 } },
    { D_8009177C, 15, 11, D_BACKGROUNDS_W1_WINDMILL_EXPLODED, 1, 1, { 0 } },
    { D_8009177C, 15, 7, D_BACKGROUNDS_W1_DOG_FISH, 1, 1, { 0 } },
    { D_8009177C, 15, 4, D_BACKGROUNDS_W1_DOG_FISH, 1, 1, { 0 } },
    { D_8009177C, 15, 5, D_BACKGROUNDS_W1_DOG_FISH, 1, 1, { 0 } },
    { D_8009177C, 15, 6, D_BACKGROUNDS_W1_DOG_FISH, 1, 1, { 0 } },
    { D_8009177C, 15, 9, D_BACKGROUNDS_W1_DOG_FISH, 2, 1, { 0 } },
    { D_8009177C, 15, 10, D_BACKGROUNDS_W1_DOG_FISH, 1, 1, { 0 } },
    { D_800917D8, 3, 9, D_BACKGROUNDS_W1_DOG_FISH_NURSERY_PART1, 6, 0, { 0 } },
    { D_800917D8, 3, 9, D_BACKGROUNDS_W1_INSIDE_SAFE, 6, 0, { 0 } },
    { D_8009177C, 15, 9, D_BACKGROUNDS_W3_HORROR_INTRO, 1, 1, { 0 } },
    { D_8009177C, 15, 10, D_BACKGROUNDS_W3_HORROR_INTRO, 1, 1, { 0 } },
    { D_8009177C, 15, 11, D_BACKGROUNDS_W3_HORROR_INTRO, 1, 1, { 0 } },
    { D_8009177C, 15, 12, D_BACKGROUNDS_W3_HORROR_INTRO, 1, 1, { 0 } },
    { D_8009177C, 15, 13, D_BACKGROUNDS_W3_HORROR_INTRO, 1, 1, { 0 } },
    { &D_80090324[5], 3, 255, D_BACKGROUNDS_W1_DOG_FISH_NURSERY_PART1, 3, 0, { 0 } },
};
/* func_1511D394 takes the scroll record of a byte it does not bound, and counts in it; two records are the
 * space before the matrix at 0x80089470. */
Game1483E0ScrollEntry D_80089444[2] = {
    { 0.67f, 0.026f, 73, 794, 230, 0, 25, 0, 0, { 0 } },
    { 0.67f, 0.026f, 73, 794, 230, 0, 25, 128, 0, { 0 } },
};

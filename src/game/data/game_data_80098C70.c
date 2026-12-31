#include "types.h"

/*
 * Data-only source file: US GAME .data 0x80085CE0-0x80085E80 (416 bytes)
 * and .rodata 0x80098C70-0x80098D40 (208 bytes).
 * Original file unknown. Not read.
 * The 52 pointers of the table name all 52 strings, so both sections are one object.
 * Candidates: matrix_transforms, matrix_local_translation and collision_queries_and_triggers.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

/* One accented letter, in Latin-1, and the number of its accent glyph. */
typedef struct GameData80098C70Accent {
    const char *text;
    u8 character;
    u8 glyph;   // 0 to 26; a small letter and its capital share one
} GameData80098C70Accent;

GameData80098C70Accent gTextLatin1AccentGlyphs[52] = {
    { "\xDF", 0xDF, 0 }, { "\xE0", 0xE0, 1 }, { "\xC0", 0xC0, 1 },
    { "\xE1", 0xE1, 2 }, { "\xC1", 0xC1, 2 }, { "\xE2", 0xE2, 3 },
    { "\xC2", 0xC2, 3 }, { "\xE3", 0xE3, 4 }, { "\xC3", 0xC3, 4 },
    { "\xE4", 0xE4, 5 }, { "\xC4", 0xC4, 5 }, { "\xE7", 0xE7, 6 },
    { "\xC7", 0xC7, 6 }, { "\xE8", 0xE8, 7 }, { "\xC8", 0xC8, 7 },
    { "\xE9", 0xE9, 8 }, { "\xC9", 0xC9, 8 }, { "\xEA", 0xEA, 9 },
    { "\xCA", 0xCA, 9 }, { "\xEB", 0xEB, 10 }, { "\xCB", 0xCB, 10 },
    { "\xEC", 0xEC, 11 }, { "\xCC", 0xCC, 11 }, { "\xED", 0xED, 12 },
    { "\xCD", 0xCD, 12 }, { "\xEE", 0xEE, 13 }, { "\xCE", 0xCE, 13 },
    { "\xEF", 0xEF, 14 }, { "\xCF", 0xCF, 14 }, { "\xF1", 0xF1, 15 },
    { "\xD1", 0xD1, 15 }, { "\xF2", 0xF2, 16 }, { "\xD2", 0xD2, 16 },
    { "\xF3", 0xF3, 17 }, { "\xD3", 0xD3, 17 }, { "\xF4", 0xF4, 18 },
    { "\xD4", 0xD4, 18 }, { "\xF5", 0xF5, 19 }, { "\xD5", 0xD5, 19 },
    { "\xF6", 0xF6, 20 }, { "\xD6", 0xD6, 20 }, { "\xF9", 0xF9, 21 },
    { "\xD9", 0xD9, 21 }, { "\xFA", 0xFA, 22 }, { "\xDA", 0xDA, 22 },
    { "\xFB", 0xFB, 23 }, { "\xDB", 0xDB, 23 }, { "\xFC", 0xFC, 24 },
    { "\xDC", 0xDC, 24 }, { "\xFD", 0xFD, 25 }, { "\xDD", 0xDD, 25 },
    { "\xFF", 0xFF, 26 },
};

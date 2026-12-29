#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A7460-0x800A7B14 (1,716 bytes).
 * Original file unknown. These are the constants of the "fire on a character" effect. They follow the
 * literals of game_1BA1D0, which end at 0x800A7460, a 16-byte address, and stand directly before the switch
 * table of game_1BA670 (0x800A7B14), which does not start on a 16-byte address; that unit's literal and the
 * literals of game_1BB950 and game_1BC650 follow without a gap up to 0x800A8008. An object writes its
 * constants and strings before its literals and switch tables, so the bytes show one original object mapped
 * as the units game_1BA670, game_1BB950, game_1BBFC0 and game_1BC650, of which this is the constant part.
 * No present unit can hold it alone: game_1BA670, whose placed data follows, reads none of it.
 * Candidates: that one object. The unit boundaries are not changed here.
 * Read by: game_1BB950 (the two names), game_1BC650 (everything else; the records through its D_8008D630),
 * game_50D80 (the byte lists that func_1519003C returns).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The effect names that effect_character_body_fire_to_smoke and effect_character_tail_fire_to_smoke pass to joint_emitter_create_preset. */
const char gBodyFireToSmokeName[58] = "effects_characterfire_conker_all_over_fire_to_smoke_death";
const char gTailFireToSmokeName[54] = "effects_characterfire_conker_tail_fire_to_smoke_death";
/* One effect kind: joint_emitter_send_event copies the struct to a local and passes that as a list of length 1 to
 * effect_send_event. */
const JointEmitterEventKind gJointEmitterEventKind = { 33 };
/* One record for each of 19 character models; D_8008D630 of game_1BC650 points at each, and func_1518F51C adds
 * a record number that func_1518FDC4 keeps at 0, so every pointer reaches one record. */
const Game1BC650Record D_800A74D8[19] = {
    { 0.504f, 0.517f, 20.0f, 10.0f, 0.46100003f, 0.574f, 0.404f, 0.41200003f, 80, 100, 20, 60, { 0 }, 30, 0.271f,
      0.21f, 0.347f, 0.934411f, 16, 15, 20, 40, 0, 0, { 0 }, 0.085f },
    { 0.30100003f, 1.108f, 10.0f, 10.0f, 0.628f, 1.1010001f, 1.8320001f, 1.342f, 80, 120, 20, 100, { 0 }, 40,
      0.4f, 0.123f, 0.27f, 1.0f, 18, 14, 50, 50, 5, 1, { 0 }, 1.0f },
    { 0.34500003f, 0.38300002f, 35.0f, 0.0f, 0.52900004f, 0.66300005f, 0.45200002f, 0.577f, 80, 80, 16, 64, { 0 },
      35, 0.428f, 0.31500003f, 0.36200002f, 0.91916f, 16, 15, 18, 20, 2, 0, { 0 }, 0.083000004f },
    { 1.5660001f, 1.595f, 10.0f, 5.0f, 0.50200003f, 0.453f, 0.24300002f, 0.34800002f, 80, 80, 10, 30, { 0 }, 15,
      0.304f, 0.149f, 0.259f, 0.918552f, 15, 17, 45, 25, 1, 0, { 0 }, 0.060000002f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 4, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 3, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 7, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 8, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 9, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 10, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 11, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 13, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 12, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 14, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 15, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 16, 0, { 0 }, 0.064f },
    { 0.698f, 0.60800004f, 15.0f, 10.0f, 0.312f, 0.354f, 0.404f, 0.30400002f, 80, 80, 12, 48, { 0 }, 25, 0.393f,
      0.19800001f, 0.30400002f, 0.922707f, 12, 21, 15, 10, 17, 0, { 0 }, 0.064f },
    { 1.0f, 0.1f, 30.0f, 20.0f, 0.6f, 0.6f, 0.8f, 0.6f, 80, 80, 12, 48, { 0 }, 70, 0.393f, 0.19800001f,
      0.30400002f, 0.922707f, 12, 21, 15, 10, 18, 0, { 0 }, 0.064f },
    { 0.504f, 0.517f, 20.0f, 10.0f, 0.46100003f, 0.574f, 0.404f, 0.41200003f, 80, 100, 20, 60, { 0 }, 30, 0.271f,
      0.21f, 0.347f, 0.934411f, 16, 15, 20, 40, 19, 0, { 0 }, 0.085f },
};
/* Lists of record numbers, one byte each, for the callers of func_1519003C in game_50D80, which pass each byte
 * to func_1518F51C. The count of one is the one the function returns with the list; that each is a byte
 * and not a word rests on the callers' loads. func_1519003C returns this list, with a count of 1, for actor ids 0 to 4; the lists after it are for
 * the ids 0x49, 0x58, 0x50, 0x5A, 0x5F, 0x74, 0x75, 0x7A, 0x80, 0x11, 0x14, 0x3B, 0x98, 0x99, 0x16, 0x88, 0x90, 0x9C, 0x9D, 0x9F, 0xA0, 0x87, 0xB0, 0xB1, 0xB4, 0x70, 0xB2, 0x53 and 0x96, in that order. */
const u8 D_800A7AC8[1] = { 0 };
const u8 D_800A7ACC[1] = { 0 };
const u8 D_800A7AD0[1] = { 0 };
const u8 D_800A7AD4[1] = { 0 };
const u8 D_800A7AD8[1] = { 0 };
const u8 D_800A7ADC[1] = { 0 };
const u8 D_800A7AE0[1] = { 0 };
const u8 D_800A7AE4[1] = { 0 };
const u8 D_800A7AE8[1] = { 0 };
const u8 D_800A7AEC[1] = { 0 };
const u8 D_800A7AF0[1] = { 0 };
const u8 D_800A7AF4[1] = { 0 };
const u8 D_800A7AF8[1] = { 0 };
const u8 D_800A7AFC[1] = { 0 };
const u8 D_800A7B00[1] = { 0 };
const u8 D_800A7B04[1] = { 0 };
const u8 D_800A7B08[1] = { 0 };
const u8 D_800A7B0C[1] = { 0 };
const u8 D_800A7B10[1] = { 0 };

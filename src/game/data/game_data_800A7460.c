#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A7460-0x800A7B14 (1,716 bytes).
 * Original file unknown. These are the constants of the "fire on a character" effect. They follow the
 * literals of lift_sprite_semicircle, which end at 0x800A7460, a 16-byte address, and stand directly before the switch
 * table of joint_emitter_presets (0x800A7B14), which does not start on a 16-byte address; that unit's literal and the
 * literals of joint_emitter_release_and_smoke and character_fire follow without a gap up to 0x800A8008. An object writes its
 * constants and strings before its literals and switch tables, so the bytes show one original object mapped
 * as the units joint_emitter_presets, joint_emitter_release_and_smoke, joint_particle_segments and character_fire, of which this is the constant part.
 * No present unit can hold it alone: joint_emitter_presets, whose placed data follows, reads none of it.
 * Candidates: that one object. The unit boundaries are not changed here.
 * Read by: joint_emitter_release_and_smoke (the two names), character_fire (everything else; the records through its gCharacterFireRows),
 * cutscene_events (the byte lists that character_fire_get_variants returns).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The effect names that effect_character_body_fire_to_smoke and effect_character_tail_fire_to_smoke pass to joint_emitter_create_preset. */
const char gBodyFireToSmokeName[58] = "effects_characterfire_conker_all_over_fire_to_smoke_death";
const char gTailFireToSmokeName[54] = "effects_characterfire_conker_tail_fire_to_smoke_death";
/* One effect kind: joint_emitter_send_event copies the struct to a local and passes that as a list of length 1 to
 * effect_send_event. */
const JointEmitterEventKind gJointEmitterEventKind = { 33 };
/* gCharacterFireRows points at the 19 settings records. character_fire_select_row
 * accepts variant zero only, so a valid call uses the start of its row. */
const CharacterFireSettings gCharacterFireSettings[19] = {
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
/* character_fire_get_variants returns one byte and count 1 for each supported model.
 * The scenes pass that byte to character_fire_create. Row 4 is listed for model
 * 0x75 only, although the constructor accepts four other models for this row. */
const u8 gCharacterFireVariantsForRow0[1] = { 0 };
const u8 gCharacterFireVariantsForRow1[1] = { 0 };
const u8 gCharacterFireVariantsForRow2[1] = { 0 };
const u8 gCharacterFireVariantsForRow3[1] = { 0 };
const u8 gCharacterFireVariantsForRow4[1] = { 0 };
const u8 gCharacterFireVariantsForRow5[1] = { 0 };
const u8 gCharacterFireVariantsForRow6[1] = { 0 };
const u8 gCharacterFireVariantsForRow7[1] = { 0 };
const u8 gCharacterFireVariantsForRow8[1] = { 0 };
const u8 gCharacterFireVariantsForRow9[1] = { 0 };
const u8 gCharacterFireVariantsForRow10[1] = { 0 };
const u8 gCharacterFireVariantsForRow11[1] = { 0 };
const u8 gCharacterFireVariantsForRow12[1] = { 0 };
const u8 gCharacterFireVariantsForRow13[1] = { 0 };
const u8 gCharacterFireVariantsForRow14[1] = { 0 };
const u8 gCharacterFireVariantsForRow15[1] = { 0 };
const u8 gCharacterFireVariantsForRow16[1] = { 0 };
const u8 gCharacterFireVariantsForRow17[1] = { 0 };
const u8 gCharacterFireVariantsForRow18[1] = { 0 };

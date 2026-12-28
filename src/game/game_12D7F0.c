#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_12D7F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct { u8 bytes[5]; } Game12D7F0Copy5;
extern Game12D7F0Copy5 D_80088BC0;


void level_wmp_heist_update(s32 arg0) {
    s32 var_s2;
    Game12D7F0Copy5 sp44;
    u32 var_s0;
    u8 *temp_s0;
    u8 *var_s1;

    sp44 = D_80088BC0;
    if (arg0 == 0) {
        var_s1 = D_800BE500;
        gLevelTextureFrame += 1;
        var_s2 = 0;
        do {
            var_s0 = *var_s1 != 0 ? 0x46 : 0x23;
            if ((random_u32() % 1000U) < var_s0) {
                temp_s0 = &sp44.bytes[var_s2];
                if ((*var_s1 ^= 1) != 0) {
                    light_effect_send_event(*temp_s0, 0x18, 0);
                } else {
                    light_effect_send_event(*temp_s0, 0x1C, 0);
                    light_effect_send_event(*temp_s0, 0x17, 0);
                }
            }
            var_s2++;
            var_s1++;
        } while (var_s2 != 5);
    }
}

typedef struct Game12D7F0Command {
    u32 w0;
    u32 w1;
} Game12D7F0Command;

s32 flat_asset_load(s32, s32 *, s32, s32);

Game12D7F0Command *level_wmp_heist_draw(Game12D7F0Command *arg0) {
    s32 workspace[4];
    s32 phase;
    s32 value;
    u8 *selector;
    s32 command;

    phase = gLevelTextureFrame >> 2;
    value = flat_asset_load(D_80090324[phase % 3], workspace, 3, 0);
    { Game12D7F0Command *slot = arg0++; slot->w0 = 0xDB060008; slot->w1 = value; }
    value = flat_asset_load(D_80090324[(phase + 1) % 3], workspace, 3, 0);
    { Game12D7F0Command *slot = arg0++; slot->w0 = 0xDB06000C; slot->w1 = value; }
    selector = D_800BE500;
    command = 0x10;
    do {
        value = flat_asset_load(D_80090324[selector[0] + 3], workspace, 3, 0);
        { Game12D7F0Command *slot = arg0++; slot->w0 = 0xDB060000 | (command & 0xFFFF); slot->w1 = value; }
        command += 4;
        selector++;
    } while (command != 0x24);
    return arg0;
}

/*
 * This unit's complete .data section, 0x80088BC0-0x80088BC5 plus end-of-object padding to 0x80088BD0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game12D7F0Copy5 D_80088BC0 = { { 9, 10, 11, 12, 13 } };

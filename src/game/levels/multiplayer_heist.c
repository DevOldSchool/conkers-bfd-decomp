#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/multiplayer_heist.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct { u8 bytes[5]; } HeistLightSelectors;
extern HeistLightSelectors gHeistLightSelectors;


void level_wmp_heist_update(s32 arg0) {
    s32 index;
    HeistLightSelectors selectors;
    u32 threshold;
    u8 *selector;
    u8 *state;

    selectors = gHeistLightSelectors;
    if (arg0 == 0) {
        state = gHeistLightStates;
        gLevelTextureFrame += 1;
        index = 0;
        do {
            threshold = *state != 0 ? 0x46 : 0x23;
            if ((random_u32() % 1000U) < threshold) {
                selector = &selectors.bytes[index];
                if ((*state ^= 1) != 0) {
                    light_effect_send_event(*selector, 0x18, 0);
                } else {
                    light_effect_send_event(*selector, 0x1C, 0);
                    light_effect_send_event(*selector, 0x17, 0);
                }
            }
            index++;
            state++;
        } while (index != 5);
    }
}

typedef struct HeistSegmentCommand {
    u32 w0;
    u32 w1;
} HeistSegmentCommand;

s32 flat_asset_load(s32, s32 *, s32, s32);

HeistSegmentCommand *level_wmp_heist_draw(HeistSegmentCommand *gdl) {
    s32 workspace[4];
    s32 phase;
    s32 value;
    u8 *selector;
    s32 command;

    phase = gLevelTextureFrame >> 2;
    value = flat_asset_load(gLevelSegmentTextureIds[phase % 3], workspace, 3, 0);
    { HeistSegmentCommand *slot = gdl++; slot->w0 = 0xDB060008; slot->w1 = value; }
    value = flat_asset_load(gLevelSegmentTextureIds[(phase + 1) % 3], workspace, 3, 0);
    { HeistSegmentCommand *slot = gdl++; slot->w0 = 0xDB06000C; slot->w1 = value; }
    selector = gHeistLightStates;
    command = 0x10;
    do {
        value = flat_asset_load(gLevelSegmentTextureIds[selector[0] + 3], workspace, 3, 0);
        { HeistSegmentCommand *slot = gdl++; slot->w0 = 0xDB060000 | (command & 0xFFFF); slot->w1 = value; }
        command += 4;
        selector++;
    } while (command != 0x24);
    return gdl;
}

/*
 * This unit's complete .data section, 0x80088BC0-0x80088BC5 plus end-of-object padding to 0x80088BD0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
HeistLightSelectors gHeistLightSelectors = { { 9, 10, 11, 12, 13 } };

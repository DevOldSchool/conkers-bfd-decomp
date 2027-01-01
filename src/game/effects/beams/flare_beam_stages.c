#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/flare_beam_stages.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void flare_beam_first_stage_event(BeamEffect *beam, u8 *value, u8 code) {
    u8 stage;

    if (code == 0x36) {
        stage = *value;
        switch (stage) {                          /* irregular */
        case 1:
            beam->flags = (beam->flags | 2);
            beam->red = 0xFF;
            beam->green = 0;
            beam->blue = 0;
            return;
        case 2:
            beam->flags = (beam->flags | 2);
            beam->red = 0xFF;
            beam->green = 0;
            beam->blue = 0;
            return;
        case 3:
            beam->red = 0;
            beam->flags = (beam->flags | 2);
            beam->green = 0xFF;
            beam->blue = 0;
            return;
        default:
        case 0:
            beam->flags = (beam->flags & ~2);
            break;
        }
    }
}
void flare_beam_second_stage_event(BeamEffect *beam, u8 *value, u8 code) {
    u8 stage;

    if (code == 0x36) {
        stage = *value;
        switch (stage) {                          /* irregular */
        case 1:
            beam->flags = (beam->flags & ~2);
            return;
        case 2:
            beam->flags = (beam->flags | 2);
            beam->red = 0xFF;
            beam->green = 0;
            beam->blue = 0;
            return;
        case 3:
            beam->red = 0;
            beam->flags = (beam->flags | 2);
            beam->green = 0xFF;
            beam->blue = 0;
            return;
        default:
        case 0:
            beam->flags = (beam->flags & ~2);
            break;
        }
    }
}
void flare_beam_third_stage_event(BeamEffect *beam, u8 *value, u8 code) {
    u8 stage;

    if (code == 0x36) {
        stage = *value;
        switch (stage) {                          /* irregular */
        case 1:
            beam->flags = (beam->flags & ~2);
            return;
        case 2:
            beam->flags = (beam->flags & ~2);
            return;
        case 3:
            beam->red = 0;
            beam->flags = (beam->flags | 2);
            beam->green = 0xFF;
            beam->blue = 0;
            return;
        default:
        case 0:
            beam->flags = (beam->flags & ~2);
            break;
        }
    }
}

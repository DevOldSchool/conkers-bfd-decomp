#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1048D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void func_150D7420(BeamEffect *arg0, u8 *arg1, u8 arg2) {
    u8 temp_v0;

    if (arg2 == 0x36) {
        temp_v0 = *arg1;
        switch (temp_v0) {                          /* irregular */
        case 1:
            arg0->flags = (arg0->flags | 2);
            arg0->red = 0xFF;
            arg0->green = 0;
            arg0->blue = 0;
            return;
        case 2:
            arg0->flags = (arg0->flags | 2);
            arg0->red = 0xFF;
            arg0->green = 0;
            arg0->blue = 0;
            return;
        case 3:
            arg0->red = 0;
            arg0->flags = (arg0->flags | 2);
            arg0->green = 0xFF;
            arg0->blue = 0;
            return;
        default:
        case 0:
            arg0->flags = (arg0->flags & ~2);
            break;
        }
    }
}
void func_150D74DC(BeamEffect *arg0, u8 *arg1, u8 arg2) {
    u8 temp_v0;

    if (arg2 == 0x36) {
        temp_v0 = *arg1;
        switch (temp_v0) {                          /* irregular */
        case 1:
            arg0->flags = (arg0->flags & ~2);
            return;
        case 2:
            arg0->flags = (arg0->flags | 2);
            arg0->red = 0xFF;
            arg0->green = 0;
            arg0->blue = 0;
            return;
        case 3:
            arg0->red = 0;
            arg0->flags = (arg0->flags | 2);
            arg0->green = 0xFF;
            arg0->blue = 0;
            return;
        default:
        case 0:
            arg0->flags = (arg0->flags & ~2);
            break;
        }
    }
}
void func_150D758C(BeamEffect *arg0, u8 *arg1, u8 arg2) {
    u8 temp_v0;

    if (arg2 == 0x36) {
        temp_v0 = *arg1;
        switch (temp_v0) {                          /* irregular */
        case 1:
            arg0->flags = (arg0->flags & ~2);
            return;
        case 2:
            arg0->flags = (arg0->flags & ~2);
            return;
        case 3:
            arg0->red = 0;
            arg0->flags = (arg0->flags | 2);
            arg0->green = 0xFF;
            arg0->blue = 0;
            return;
        default:
        case 0:
            arg0->flags = (arg0->flags & ~2);
            break;
        }
    }
}

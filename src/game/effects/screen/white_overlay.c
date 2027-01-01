#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/screen/white_overlay.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game1A0420Command {
    u32 word0;
    u32 word1;
} Game1A0420Command;


Game1A0420Command *white_overlay_draw(Game1A0420Command *cursor) {
    s32 alpha = gWhiteOverlayAlpha;

    if (alpha != 0) {
        { Game1A0420Command *command = cursor++; command->word0 = 0xD9E0FFFE; command->word1 = 0; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xD9FFFFFF; command->word1 = 0x00200004; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xE7000000; command->word1 = 0; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xE3000A01; command->word1 = 0; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xFA000000; command->word1 = 0xFFFFFF00 | (alpha & 0xFF); }
        { Game1A0420Command *command = cursor++; command->word0 = 0xE200001C; command->word1 = 0x00504340; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xE3000C00; command->word1 = 0; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xE3000F00; command->word1 = 0; }
        { Game1A0420Command *command = cursor++; command->word0 = 0xFCFFFFFF; command->word1 = 0xFFFDF6FB; }
        {
            Game1A0420Command *command = cursor++;
            command->word0 = 0xF6000000 |
                (((u32)gViews->bottom & 0x3FF) << 2) |
                (((u32)gViews->right & 0x3FF) << 14);
            command->word1 =
                (((u32)gViews->top & 0x3FF) << 2) |
                (((u32)gViews->left & 0x3FF) << 14);
        }
    }
    return cursor;
}

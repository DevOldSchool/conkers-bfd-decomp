#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1A0420.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game1A0420Command {
    u32 word0;
    u32 word1;
} Game1A0420Command;


Game1A0420Command *func_15172F70(Game1A0420Command *cursor) {
    s32 alpha = D_800DD2D0;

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
                (((u32)D_800BE628->bottom & 0x3FF) << 2) |
                (((u32)D_800BE628->right & 0x3FF) << 14);
            command->word1 =
                (((u32)D_800BE628->top & 0x3FF) << 2) |
                (((u32)D_800BE628->left & 0x3FF) << 14);
        }
    }
    return cursor;
}

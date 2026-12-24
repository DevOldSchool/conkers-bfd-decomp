#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FFB70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

/* Type 0x3C, in the list D_800DD0E0. */
typedef struct Game1FFB70Effect {
    EffectLink link;
    u8 unk_0C[2];
    s16 level;              // 0 to 300; the effect ends outside that range
    s16 id;
    s16 phase;
    s16 opacity;
    s8 step;                // added to level each tick, below 0 to fade out
    u8 unk_17;
} Game1FFB70Effect;

void func_151D26C0(s16 arg0) {
    Game1FFB70Effect *temp_v0;

    temp_v0 = func_15167A68(0x3C, 1, 0x18, 0, 0xFF, 1);
    temp_v0->opacity = 0;
    temp_v0->phase = 0;
    temp_v0->level = 0;
    temp_v0->step = 1;
    temp_v0->id = arg0;
}

void func_151D2718(s16 arg0) {
    Game1FFB70Effect *var_v0;

    var_v0 = D_800DD0E0;
    if (var_v0 != 0) {
        do {
            if (arg0 == var_v0->id) {
                var_v0->step = -2;
            }
            var_v0 = (Game1FFB70Effect *)var_v0->link.next;
        } while (var_v0 != 0);
    }
}

void func_151D275C(void *arg0) {
    Game1FFB70Effect *p = arg0;
    s8 temp_v0;
    u16 temp_v1; // stored as s16 either way, but s32 here changes register allocation

    p->level += D_800BE9E4 * (temp_v0 = p->step);
    if (temp_v0 > 0 && p->level >= 0xED) {
        temp_v1 = 0x128 - p->level;
        p->opacity = (s16)(temp_v1 * 4);
        if (p->opacity < 0) {
            p->opacity = 0;
        }
    } else {
        p->opacity = (s16)(p->level * 2);
    }
    if (p->opacity >= 0x80) {
        p->opacity = 0x80;
    }
    p->phase = (s16)(p->phase + 1);
    if (p->phase >= 0x100) {
        p->phase = (s16)(p->phase - 0x100);
    }
    if (p->level >= 0x12D || p->level < 0) {
        func_1516972C(arg0);
    }
}
typedef struct GameD2830Command { u32 word0, word1; } GameD2830Command;
s32 func_1510D0EC(s32, s32 *, s32, s32);

void *func_151D2830(GameD2830Command *arg0, Game1FFB70Effect *arg1, s16 arg2) {
    s32 resource;

    if (arg2 != arg1->id || arg1->opacity == 0) return arg0;
    { GameD2830Command *command = arg0++; command->word0 = 0xD7000002; command->word1 = -1; }
    { GameD2830Command *command = arg0++; command->word0 = 0xE7000000; command->word1 = 0; }
    { GameD2830Command *command = arg0++; command->word0 = 0xFC12D225; command->word1 = 0xFFA7FFFF; }
    { GameD2830Command *command = arg0++; command->word0 = 0xEF002C3F; command->word1 = 0x00504244; }
    resource = func_1510D0EC((s32)D_A48, 0, 3, 0);
    { GameD2830Command *command = arg0++; command->word0 = 0xFD700000; command->word1 = resource; }
    { GameD2830Command *command = arg0++; command->word0 = 0xF5700000; command->word1 = 0x07018060; }
    { GameD2830Command *command = arg0++; command->word0 = 0xE6000000; command->word1 = 0; }
    { GameD2830Command *command = arg0++; command->word0 = 0xF3000000; command->word1 = 0x077FF000; }
    { GameD2830Command *command = arg0++; command->word0 = 0xE7000000; command->word1 = 0; }
    { GameD2830Command *command = arg0++; command->word0 = 0xF5681000; command->word1 = 0x00018060; }
    { GameD2830Command *command = arg0++; command->word0 = 0xF2000000; command->word1 = 0x000FC0FC; }
    { GameD2830Command *command = arg0++; command->word0 = 0xFB000000; command->word1 = (arg1->opacity & 255) | 0x00FF0000; }
    { GameD2830Command *command = arg0++; command->word0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(0x500, 12, 12) | _SHIFTL(0x3C0, 0, 12); command->word1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); }
    { GameD2830Command *command = arg0++; command->word0 = _SHIFTL(0xE1, 24, 8); command->word1 = _SHIFTL(arg1->phase << 3, 16, 16) | _SHIFTL(0x400, 0, 16); }
    { GameD2830Command *command = arg0++; command->word0 = _SHIFTL(0xF1, 24, 8); command->word1 = _SHIFTL(0x400, 16, 16) | _SHIFTL(0x400, 0, 16); }
    { GameD2830Command *command = arg0++; command->word0 = 0xE7000000; command->word1 = 0; }
    { GameD2830Command *command = arg0++; command->word0 = 0xFB000000; command->word1 = ((arg1->opacity >> 1) & 255) | 0xFF000000; }
    { GameD2830Command *command = arg0++; command->word0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(0x500, 12, 12) | _SHIFTL(0x3C0, 0, 12); command->word1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); }
    { GameD2830Command *command = arg0++; command->word0 = _SHIFTL(0xE1, 24, 8); command->word1 = _SHIFTL(arg1->phase << 3, 16, 16) | _SHIFTL(0, 0, 16); }
    { GameD2830Command *command = arg0++; command->word0 = _SHIFTL(0xF1, 24, 8); command->word1 = _SHIFTL(0x200, 16, 16) | _SHIFTL(0x200, 0, 16); }
    return arg0;
}

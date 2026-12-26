#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_F5800.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_narrow_effect_record_cores.md
 */

void func_150C8350(void) {
    s32 i;
    s32 target;
    s32 diff;
    s32 step;
    s32 dist;
    s32 sign;
    s32 pos;

    for (i = 0; i < 10; i++) {
        if (D_800BE4E0[i].speed != D_800BE4E0[i].target) {
            target = D_800BE4E0[i].target;
            if (D_800BE4E0[i].speed < 0) {
                target = -target;
            }
            diff = target - D_800BE4E0[i].speed;
            step = gFrameTicks * 0x10;
            dist = diff < 0 ? -diff : diff;
            if (dist < step) {
                D_800BE4E0[i].speed = target;
            } else {
                if (diff < 0) {
                    sign = -1;
                } else {
                    sign = 1;
                }
                D_800BE4E0[i].speed = D_800BE4E0[i].speed + step * sign;
            }
        }
        D_800BE4E0[i].pos += D_800BE4E0[i].speed * D_800BE4E0[i].dir * gFrameSteps;
        pos = D_800BE4E0[i].pos;
        if (pos >= 0x500) {
            D_800BE4E0[i].pos = pos - 0x500;
            D_800BE4E0[i].pos = 0x500 - D_800BE4E0[i].pos;
            D_800BE4E0[i].dir = -D_800BE4E0[i].dir;
            if (D_800BE4E0[i].pos >= 0x500) {
                D_800BE4E0[i].pos = 0x4FF;
            }
        } else if (pos < 0) {
            D_800BE4E0[i].pos = -pos;
            D_800BE4E0[i].dir = -D_800BE4E0[i].dir;
            if (D_800BE4E0[i].pos < 0) {
                D_800BE4E0[i].pos = 0;
            }
        }
    }
}
void level_w1_dino_arena_update(s32 arg0) {
    if (arg0 == 0) {
        func_150C8350();
    }
}
void func_150CDB6C(s32);

void func_150C851C(s32 target) {
    s32 base;
    s32 range;
    s32 i;

    if (D_800BE4E0 != 0) {
        func_150CDB6C(target);
        range = ((s32)(target * 0x32) >> 8) + 0x32; base = (s32)(target * 0x12C) >> 8;
        for (i = 0; i < 10; i++) {
            target = base;
            target += random_u32() % (u32)range;
            D_800BE4E0[i].target = target;
        }
    }
}
s32 flat_asset_load(s32, s32 *, s32, s32);

typedef struct GameF5800Command {
    u32 w0;
    u32 w1;
} GameF5800Command;

GameF5800Command *level_w1_dino_arena_draw(GameF5800Command *arg0) {
    typedef struct { s32 *entries[2]; } PointerPair;
    s32 record_offset;
    s32 command_offset;
    s32 workspace[2];
    s32 variant;
    PointerPair tables;
    s32 result;

    tables = *(PointerPair *)D_80088810;
    // RULE-EXCEPTION: R4, the reference steps a byte offset in $s0 by 0xA (0x150C86FC) and adds it to a reloaded D_800BE4E0 (0x150C8670, 0x150C86B4); an index in place of record_offset changes the frame, the registers or the order (about 45 loops tried)
    for (record_offset = 0, command_offset = 4; command_offset != 0x2C; command_offset += 4, record_offset += sizeof(TextureSwing)) {
        variant = ((TextureSwing *)((u8 *)D_800BE4E0 + record_offset))->pos >> 8;
        if (variant < 0) {
            variant = 0;
        } else if (variant >= 5) {
            variant = 4;
        }
        if (((TextureSwing *)((u8 *)D_800BE4E0 + record_offset))->table >= 2) {
            ((TextureSwing *)((u8 *)D_800BE4E0 + record_offset))->table = 0;
        }
        result = flat_asset_load(tables.entries[((TextureSwing *)((u8 *)D_800BE4E0 + record_offset))->table][variant], workspace, 3, 0);
        { GameF5800Command *command = arg0++; command->w0 = (command_offset & 0xFFFF) | 0xDB060000; command->w1 = result; }
    }
    return arg0;
}

/*
 * This unit's complete .data section, 0x80088810-0x80088818 plus end-of-object padding to 0x80088820.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

s32 *D_80088810[2] = { D_80090230, D_80090244 };

#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/dino_arena_texture_swings.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_narrow_effect_record_cores.md
 */

void texture_swings_update(void) {
    s32 i;
    s32 target;
    s32 difference;
    s32 step;
    s32 distance;
    s32 sign;
    s32 position;

    for (i = 0; i < 10; i++) {
        if (gTextureSwings[i].speed != gTextureSwings[i].target) {
            target = gTextureSwings[i].target;
            if (gTextureSwings[i].speed < 0) {
                target = -target;
            }
            difference = target - gTextureSwings[i].speed;
            step = gFrameTicks * 0x10;
            distance = difference < 0 ? -difference : difference;
            if (distance < step) {
                gTextureSwings[i].speed = target;
            } else {
                if (difference < 0) {
                    sign = -1;
                } else {
                    sign = 1;
                }
                gTextureSwings[i].speed = gTextureSwings[i].speed + step * sign;
            }
        }
        gTextureSwings[i].pos += gTextureSwings[i].speed * gTextureSwings[i].dir * gFrameSteps;
        position = gTextureSwings[i].pos;
        if (position >= 0x500) {
            gTextureSwings[i].pos = position - 0x500;
            gTextureSwings[i].pos = 0x500 - gTextureSwings[i].pos;
            gTextureSwings[i].dir = -gTextureSwings[i].dir;
            if (gTextureSwings[i].pos >= 0x500) {
                gTextureSwings[i].pos = 0x4FF;
            }
        } else if (position < 0) {
            gTextureSwings[i].pos = -position;
            gTextureSwings[i].dir = -gTextureSwings[i].dir;
            if (gTextureSwings[i].pos < 0) {
                gTextureSwings[i].pos = 0;
            }
        }
    }
}
void level_w1_dino_arena_update(s32 arg0) {
    if (arg0 == 0) {
        texture_swings_update();
    }
}
void dino_arena_set_particle_rate(s32);

void texture_swings_set_target(s32 target) {
    s32 base;
    s32 range;
    s32 i;

    if (gTextureSwings != 0) {
        dino_arena_set_particle_rate(target);
        range = ((s32)(target * 0x32) >> 8) + 0x32; base = (s32)(target * 0x12C) >> 8;
        for (i = 0; i < 10; i++) {
            target = base;
            target += random_u32() % (u32)range;
            gTextureSwings[i].target = target;
        }
    }
}
s32 flat_asset_load(s32, s32 *, s32, s32);

typedef struct DinoArenaSegmentCommand {
    u32 w0;
    u32 w1;
} DinoArenaSegmentCommand;

DinoArenaSegmentCommand *level_w1_dino_arena_draw(DinoArenaSegmentCommand *gdl) {
    typedef struct { s32 *entries[2]; } PointerPair;
    s32 swingOffset;
    s32 segmentOffset;
    s32 workspace[2];
    s32 variant;
    PointerPair tables;
    s32 result;

    tables = *(PointerPair *)gDinoArenaTextureTables;
    // RULE-EXCEPTION: R4, the reference steps a byte offset in $s0 by 0xA (0x150C86FC) and adds it to a reloaded gTextureSwings (0x150C8670, 0x150C86B4); an index in place of swingOffset changes the frame, the registers or the order (about 45 loops tried)
    for (swingOffset = 0, segmentOffset = 4; segmentOffset != 0x2C; segmentOffset += 4, swingOffset += sizeof(TextureSwing)) {
        variant = ((TextureSwing *)((u8 *)gTextureSwings + swingOffset))->pos >> 8;
        if (variant < 0) {
            variant = 0;
        } else if (variant >= 5) {
            variant = 4;
        }
        if (((TextureSwing *)((u8 *)gTextureSwings + swingOffset))->table >= 2) {
            ((TextureSwing *)((u8 *)gTextureSwings + swingOffset))->table = 0;
        }
        result = flat_asset_load(tables.entries[((TextureSwing *)((u8 *)gTextureSwings + swingOffset))->table][variant], workspace, 3, 0);
        { DinoArenaSegmentCommand *command = gdl++; command->w0 = (segmentOffset & 0xFFFF) | 0xDB060000; command->w1 = result; }
    }
    return gdl;
}

/*
 * This unit's complete .data section, 0x80088810-0x80088818 plus end-of-object padding to 0x80088820.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

s32 *gDinoArenaTextureTables[2] = { gArenaRaceTextureFrames0, gArenaRaceTextureFrames1 };

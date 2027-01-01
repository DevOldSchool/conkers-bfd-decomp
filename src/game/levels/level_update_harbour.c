#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_update_harbour.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */


s32 harbour_texture_zone_disabled(s32 index) {
    ThreeByteIndices indices = gHarbourTextureZones;

    if (gZones[indices.values[index]].disabled != 0) {
        return 1;
    }
    return 0;
}

typedef struct HarbourZoneActor {
    u8 unk_0[0x14];
    f32 x, y, z;
} HarbourZoneActor;

void *actor_find_by_id(u8);
void zone_set_disabled(u32, s32);
void zone_set_position(s32, s16, s16, s16);
void level_texture_advance_frame(s32, s32);

void level_w2_harbour_update(s32 arg0) {
    HarbourZoneActor *actor;
    s32 actorId;
    s32 slot;
    s32 iteration;
    f32 x;
    f32 y;
    f32 z;
    s32 animate;
    s32 index;
    Gfx *commands;
    s32 opcode;
    s32 horizontal;
    s32 vertical;
    u8 *scrollTicks;

    if (arg0 == 0) {
        level_texture_advance_frame(5, 4);
        actorId = 6;
        slot = 3;
        for (iteration = 0; iteration < 2; iteration++) {
            actor = actor_find_by_id(actorId);
            if (actor != NULL) {
                zone_set_disabled(slot, 0);
                x = actor->x;
                y = actor->y + 200.0f;
                z = actor->z;
                zone_set_position(slot, x, y, z);
            } else {
                zone_set_disabled(slot, 1);
            }
            actorId = 7;
            slot = 4;
        }
        commands = gLevelDisplayLists[0];
        for (iteration = 0, scrollTicks = gHarbourScrollTicks; iteration != 3; iteration++, scrollTicks++) {
            animate = harbour_texture_zone_disabled(iteration);
            index = -1;
            if (animate != 0) {
                if (*scrollTicks < 0x60) {
                    *scrollTicks += gFrameTicks;
                    if (*scrollTicks > 0x60) {
                        *scrollTicks = 0x60;
                    }
                }
            } else {
                *scrollTicks = 0;
            }
            do {
                index++;
                while (*(s8 *)&commands[index].words.w0 != -3 && *(s8 *)&commands[index].words.w0 != -0x21) {
                    index++;
                }
                if (*(s8 *)&commands[index].words.w0 == -0x21) {
                    index = -1;
                    break;
                }
            } while (commands[index].words.w1 != (iteration << 24) + 0x02000000);
            if (index != -1) {
                opcode = *(s8 *)&commands[index].words.w0;
                while (opcode != -0xE) {
                    index++;
                    opcode = *(s8 *)&commands[index].words.w0;
                }
                // RULE-EXCEPTION: redundant test, the reference repeats it at 0x150DFB24 (beq $s0,$s5) after 0x150DFAF0 branches past it to the latch; sequential ifs score 5
                if (index != -1) {
                    if (animate != 0) {
                        horizontal = commands[index].words.w0 & 0xFFF;
                        vertical = (commands[index].words.w0 >> 12) & 0xFFF;
                        horizontal += (*scrollTicks / 16) * gFrameTicks;
                    } else {
                        horizontal = 2;
                        vertical = 2;
                    }
                    commands[index].words.w0 = ((vertical & 0xFFF) << 12) | 0xF2000000 | (horizontal & 0xFFF);
                }
            }
        }
    }
}

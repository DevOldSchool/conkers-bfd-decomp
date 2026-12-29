#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_AD6B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

/* The five values that func_15080348 steps an actor's byte 0x134 through, one each time its countdown runs
 * out; the index wraps to 0 at 5.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_8009BD10[5] = { 0, 1, 2, 3, 4 };

void func_15080200(void) {
    D_800D1930 = D_800D1928 = D_800D192C = 0;
}
void actor_set_mouth_shape(Actor *, s32, s32);
s32 voice_read_text(u8 *, s32);

void cutscene_update_lip_sync(void) {
    u8 buffer[0x100];
    s32 var_a2;

    if (voice_read_text(buffer, 0x100) != 0) {
        do {
            if (buffer[0] == 0x4C) {
                var_a2 = buffer[4] & 0x7F;
                var_a2 = (buffer[5] & 0x7F) | (var_a2 << 7);
                var_a2 = (buffer[6] & 0x7F) | (var_a2 << 7);
                var_a2 = (buffer[7] & 0x7F) | (var_a2 << 7);
                var_a2 /= 367;
                if (var_a2 == 0) {
                    var_a2 = 0x14;
                }
                actor_set_mouth_shape(&gActors[gCutsceneLipSyncActorIndex],
                              buffer[3] - 1, var_a2);
            }
        } while (voice_read_text(buffer, 0x100) != 0);
    }
}
s32 guRandom(void);

void func_15080348(Actor *arg0) {
    s32 var_v1;
    s32 countdown;

    if ((D_800D1928 != 0) && (arg0 != 0)) {
        if (D_800D1928 == 1) {
            if (D_800427F0 < 0x3E8) {
                arg0->unk1FF = 0;
            } else {
                arg0->unk1FF = 1;
            }
        } else {
            var_v1 = D_800D192C;
            if (D_800427F0 >= 0x3E9) {
                countdown = arg0->unk_135;
                var_v1 += 1;
                countdown -= gFrameTicks;
                if (countdown < 0) {
                if (var_v1 >= 5) {
                    var_v1 = 0;
                }
                arg0->unk_134 = (s8)D_8009BD10[var_v1];
                arg0->unk_135 = (u8)((guRandom() % 7) + 4);
                D_800D192C = var_v1;
                }
            }
        }
        D_800427F0 = 0;
    }
}
void actor_set_expression(Actor *, s32, s32);
s32 actor_get_expression_count(Actor *);

void actor_set_mouth_shape(Actor *actor, s32 expressionIndex, s32 morphDurationOverride) {
    s32 active;

    if (actor != 0) {
        if (actor_get_expression_count(actor) > 0) {
            if (expressionIndex == 0) {
                D_800D1928 = 0;
                actor->expressionTimer = 0x14;
                actor_set_expression(actor, 0, 0xA);
                return;
            }
            actor->expressionTimer = 0xFFFE;
            if (expressionIndex == 1) {
                D_800D1928 = 2;
                return;
            }
            if (morphDurationOverride != 0) {
                if (morphDurationOverride >= 0x15) {
                    morphDurationOverride = 0x14;
                }
                if (morphDurationOverride <= 0) {
                    morphDurationOverride = 1;
                }
            }
            actor_set_expression(actor, expressionIndex, morphDurationOverride);
            return;
        }
        active = expressionIndex != 0;
        D_800D1928 = active;
        if (active == 0) {
            actor->unk1FF = 0;
        }
    }
}

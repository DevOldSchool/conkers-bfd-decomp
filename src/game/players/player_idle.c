#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/player_idle.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

typedef struct PlayerIdleFrame {
    u16 id;
    u8 speed;
    u8 duration;
    u8 delay;
    u8 unk_5;
    u8 flags;
    u8 unk_7;
} PlayerIdleFrame;

/*
 * This unit's .rodata tables, 0x8009B8B0-0x8009BBFC: 70 animation frames, the
 * frame sequences of gPlayerIdleSequences (frame indices ending with 0), the byte strings
 * of gPlayerIdleCandidateSets and their lengths.
 * Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const PlayerIdleFrame gPlayerIdleFrames[70] = {
    { 0xF, 100, 70, 0, 0, 0, 0 }, { 0xF, 100, 100, 0, 0, 0, 0 }, { 0xF, 100, 70, 0, 0, 0, 0 },
    { 0xF, 100, 70, 0, 2, 1, 0 }, { 0x4, 100, 100, 1, 0, 0, 0 }, { 0x4, 100, 70, 0, 0, 1, 0 },
    { 0x3, 100, 70, 0, 0, 1, 0 }, { 0x25, 100, 70, 0, 3, 0, 0 }, { 0x25, 100, 70, 0, 3, 1, 0 },
    { 0xD, 100, 70, 0, 0, 0, 0 }, { 0x19F, 100, 70, 5, 0, 4, 0 }, { 0xE, 100, 70, 0, 0, 0, 0 },
    { 0x5B, 100, 70, 5, 2, 0, 0 }, { 0xF, 100, 70, 0, 1, 0, 0 }, { 0x72, 100, 70, 0, 0, 0, 0 },
    { 0x52, 100, 70, 0, 0, 0, 0 }, { 0x61, 100, 70, 0, 0, 0, 0 }, { 0x25, 100, 70, 0, 0, 0, 0 },
    { 0x171, 100, 70, 0, 0, 0, 0 }, { 0x172, 100, 70, 0, 0, 8, 0 }, { 0x173, 100, 70, 0, 0, 0, 0 },
    { 0x174, 100, 70, 0, 0, 8, 0 }, { 0x17A, 100, 70, 0, 0, 8, 0 }, { 0x11, 100, 70, 0, 0, 0, 0 },
    { 0x26, 100, 70, 0, 0, 0, 0 }, { 0x29, 100, 70, 0, 0, 0, 0 }, { 0x55, 100, 70, 0, 0, 0, 0 },
    { 0x57, 120, 70, 0, 0, 0, 0 }, { 0x56, 100, 70, 0, 0, 0, 0 }, { 0x49, 100, 70, 0, 0, 0, 0 },
    { 0x47, 100, 70, 0, 0, 0, 0 }, { 0x81, 100, 70, 0, 0, 0, 0 }, { 0x5E, 100, 70, 0, 0, 0, 0 },
    { 0x5F, 100, 70, 0, 0, 0, 0 }, { 0x60, 100, 70, 0, 0, 0, 0 }, { 0xB3, 100, 70, 0, 0, 0, 0 },
    { 0xFA, 100, 70, 0, 0, 0, 0 }, { 0x63, 100, 70, 0, 0, 0, 0 }, { 0x82, 100, 70, 0, 0, 0, 0 },
    { 0x83, 100, 70, 0, 0, 0, 0 }, { 0x87, 100, 70, 0, 0, 0, 0 }, { 0xBB, 100, 70, 0, 0, 0, 0 },
    { 0x88, 100, 70, 2, 0, 0, 0 }, { 0x89, 100, 70, 0, 0, 0, 0 }, { 0x87, 100, 70, 0, 0, 0, 0 },
    { 0x88, 100, 70, 0, 0, 2, 0 }, { 0x89, 100, 70, 0, 0, 2, 0 }, { 0x8A, 100, 70, 0, 0, 0, 0 },
    { 0x67, 100, 70, 0, 0, 0, 0 }, { 0x73, 100, 70, 5, 0, 0, 0 }, { 0x86, 100, 70, 0, 0, 0, 0 },
    { 0x91, 100, 70, 0, 0, 0, 0 }, { 0x94, 100, 20, 0, 0, 0, 0 }, { 0xBA, 100, 20, 0, 0, 1, 0 },
    { 0x9A, 100, 70, 0, 0, 0, 0 }, { 0x9B, 100, 70, 0, 0, 8, 0 }, { 0xAF, 100, 70, 0, 0, 0, 0 },
    { 0x126, 100, 70, 0, 0, 0, 0 }, { 0x7F, 100, 70, 0, 0, 0, 0 }, { 0x144, 100, 70, 0, 0, 0, 0 },
    { 0x1B9, 100, 70, 0, 0, 0, 0 }, { 0x1BA, 100, 70, 0, 0, 0, 0 }, { 0x1BB, 100, 70, 0, 0, 0, 0 },
    { 0x1BC, 100, 70, 0, 0, 16, 0 }, { 0x1CB, 100, 70, 0, 0, 16, 0 }, { 0x1CC, 100, 70, 0, 0, 16, 0 },
    { 0x165, 100, 70, 0, 0, 0, 0 }, { 0x22A, 100, 70, 0, 0, 0, 0 }, { 0xBD, 100, 70, 0, 0, 0, 0 },
    { 0x229, 100, 70, 0, 0, 0, 0 },
};
const u8 gPlayerIdleDefaultFrames[] = { 0 };
const u8 gPlayerIdlePhaseTwo19Frames[] = { 4, 5, 6, 4, 1, 0 };
const u8 gPlayerIdleSequence23Frames[] = { 12, 0 };
const u8 gPlayerIdleSequence24Frames[] = { 7, 0 };
const u8 gPlayerIdleSequence25Frames[] = { 7, 0 };
const u8 gPlayerIdleHandheldFrames[] = { 9, 10, 11, 0 };
const u8 gPlayerIdlePhaseTwo21Frames[] = { 17, 0 };
const u8 gPlayerIdleSpiralPanelAFrames[] = { 18, 19, 19, 19, 19, 19, 20, 0 };
const u8 gPlayerIdleSpiralPanelBFrames[] = { 18, 19, 19, 19, 21, 19, 19, 21, 19, 19, 22, 19, 19, 20, 0 };
const u8 gPlayerIdleMagazineFrames[] = { 23, 24, 25, 0 };
const u8 gPlayerIdleSnorkelFrames[] = { 26, 27, 28, 0 };
const u8 gPlayerIdleDrinksCanFrames[] = { 29, 30, 31, 0 };
const u8 gPlayerIdleJugglingFrames[] = { 32, 33, 35, 36, 34, 0 };
const u8 gPlayerIdleDripWaitFrames[] = { 15, 0 };
const u8 gPlayerIdleSequence12Frames[] = { 16, 0 };
const u8 gPlayerIdlePhaseTwo9Frames[] = { 38, 0 };
const u8 gPlayerIdlePhaseTwo10Frames[] = { 39, 0 };
const u8 gPlayerIdlePhaseTwo6Frames[] = { 40, 43, 41, 42, 47, 0 };
const u8 gPlayerIdlePhaseTwo7Frames[] = { 44, 46, 45, 45, 45, 45, 46, 46, 45, 45, 45, 45, 45, 45, 46, 46, 46, 46,
    47, 0 };
const u8 gPlayerIdlePhaseTwo8Frames[] = { 48, 49, 50, 0 };
const u8 gPlayerIdleBlowtorchFrames[] = { 51, 52, 53, 0 };
const u8 gPlayerIdlePhaseTwo5Frames[] = { 54, 0 };
const u8 gPlayerIdlePocketWatchFrames[] = { 55, 0 };
const u8 gPlayerIdleScriptedFrames[] = { 56, 0 };
const u8 gPlayerIdleScripted26Frames[] = { 57, 0 };
const u8 gPlayerIdleAction9AFrames[] = { 58, 0 };
const u8 gPlayerIdleAction9BFrames[] = { 59, 0 };
const u8 gPlayerIdleAction35AFrames[] = { 66, 0 };
const u8 gPlayerIdleAction35BFrames[] = { 67, 0 };
const u8 gPlayerIdleAction22AFrames[] = { 68, 0 };
const u8 gPlayerIdleAction22BFrames[] = { 69, 0 };
const u8 gPlayerIdleRockSolid27Frames[] = { 60, 61, 61, 62, 0 };
const u8 gPlayerIdleRockSolidBeatFrames[] = { 63, 63, 63, 63, 64, 64, 64, 64, 63, 63, 63, 63, 65, 65, 65, 65, 0 };
const u8 gPlayerIdlePhaseOneCandidates[] = { 13, 14, 15, 16, 17, 18, 20 };
const u8 gPlayerIdlePhaseTwoCandidates[] = { 6, 7, 8, 9, 10, 19, 21, 5, 4 };
const u8 gPlayerIdleDefaultCandidates[] = { 0 };
const u8 gPlayerIdleLookTargetCandidates[] = { 22 };
const u8 gPlayerIdleScriptedCandidates[] = { 26 };
const u8 gPlayerIdleAction9Candidates[] = { 1, 1, 1, 1, 1, 2 };
const u8 gPlayerIdleAction35Candidates[] = { 29, 29, 29, 29, 29, 30 };
const u8 gPlayerIdleAction22Candidates[] = { 31, 31, 31, 31, 31, 32 };
const u8 gPlayerIdleAttachment23Candidates[] = { 17, 18, 6, 8, 9, 10, 19, 21, 5, 4 };
const u8 gPlayerIdleRockSolidCandidates[] = { 28 };
const u8 gPlayerIdleRockSolidAlternatesCandidates[] = { 27, 28 };
const u8 gPlayerIdleCandidateCounts[11] = { 7, 9, 1, 1, 1, 6, 10, 1, 2, 6, 6 };

void player_idle_append_sequence(u8 *candidates, s32 *count, u8 sequence) {
    s32 index;
    u8 *slot;

    index = *count;
    if ((index + 1) < 0x28) {
        slot = candidates + index;
        *slot = sequence;
        *count += 1;
    }
}
void bcopy(const void *, void *, s32);

void player_idle_append_set(u8 *candidates, s32 *candidateCount, s32 setIndex) {
    struct { s32 count; const u8 *source; } copy;

    copy.source = gPlayerIdleCandidateSets[setIndex];
    copy.count = gPlayerIdleCandidateCounts[setIndex];
    if ((*candidateCount + copy.count) < 0x28) {
        bcopy(copy.source, candidates + *candidateCount, (s32) copy.count);
        *candidateCount += copy.count;
    }
}
s32 player_idle_filter_candidates(u8 *candidates, s32 candidateCount, u8 *output,
                   s32 *outputCount, u8 *history) {
    s32 recycled;
    s32 i;
    s32 j;
    s32 duplicate;
    s32 recentCount;
    u8 recent[5];
    s32 remaining;

    recycled = 0;
    *outputCount = 0;
    i = 0;
    if (candidateCount > 0) {
        do {
            duplicate = 0;
            for (j = 0; j < *outputCount; j++) {
                if (output[j] == candidates[i]) {
                    duplicate = 1;
                    break;
                }
            }
            if (duplicate == 0) {
                for (j = 0; j != 5; j++) {
                    if (history[j] == candidates[i]) {
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate == 0) {
                    output[*outputCount] = candidates[i];
                    *outputCount += 1;
                }
            }
            i++;
        } while (i != candidateCount);
    }
    recentCount = 0;
    if (*outputCount == 0) {
        for (i = 0; i < 5; i++) {
            if (history[i] != 0) {
                j = 0;
                if (candidateCount > 0) {
                    do {
                        if (history[i] == candidates[j]) {
                            recent[recentCount] = history[i];
                            recentCount++;
                            break;
                        }
                        j++;
                    } while (j != candidateCount);
                }
            }
        }
        if (recentCount == 0) {
            output[0] = 0;
            *outputCount = 1;
        } else {
            remaining = recentCount >> 1;
            if (remaining == 0) {
                remaining = 1;
            }
            while (remaining != 0) {
                recentCount--;
                output[*outputCount] = recent[recentCount];
                *outputCount += 1;
                remaining--;
            }
            recycled = 1;
        }
    }
    return recycled;
}
void player_idle_push_history(u8, u8 *);

void player_idle_remember_sequence(u8 sequence, u8 *history) {
    player_idle_push_history(sequence, history);
    if (sequence == 0x11) {
        player_idle_push_history(0x12, history);
    } else if (sequence == 0x12) {
        player_idle_push_history(0x11, history);
    }
}
void player_idle_push_history(u8 sequence, u8 *history) {
    s32 index;

    for (index = 4; index != 0; index--) {
        history[index] = history[index - 1];
    }
    history[0] = sequence;
}

typedef struct PlayerIdleState {
    u8 mode;
    u8 playbackDelay;
    u16 timer;
    u8 sequence;
    u8 frame;
    u8 previousFlags;
    u8 history[5];
    u8 phase;
    u8 phaseCount;
    s16 bodyDripTicks;
} PlayerIdleState;

typedef struct PlayerIdleExtension {
    u8 unk_0[0x58];
    PlayerIdleState animation;
    u8 unk_68[0x10];
    u8 currentAction;
} PlayerIdleExtension;

void player_idle_update_phase(void) {
    PlayerIdleState *state;
    s32 phase;

    state = &((PlayerIdleExtension *)gActorCurrent->extension)->animation;
    phase = state->phase;
    if (phase == 0) {
        state->phase = 1;
        state->phaseCount = 0;
        return;
    }
    if (phase == 1) {
        random_u32();
        if (state->phaseCount >= 3) {
            state->phase = 2;
            state->phaseCount = 0;
            return;
        }
    } else {
        if (state->phaseCount >= (s32)(random_u32() & 3) + 8) {
            state->phase = 1;
            state->phaseCount = 0;
        }
    }
}
void player_idle_forget_oldest_match(s32 sequence, u8 *history) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        if (sequence == history[i]) {
            history[i] = 0;
            return;
        }
    }
}
void *actor_find_attachment(void *, s32, s32);
u8 actor_state_effect_matches(void *, s16, s16, s16, s16, s16);
s32 player_idle_has_look_target(void *);
s32 player_idle_selection_threshold(s32);
void player_idle_send_drip_end(Actor *);

void player_idle_choose_sequence(void) {
    PlayerIdleState *state;
    u8 candidates[40];
    u8 output[40];
    s32 count;
    s32 outputCount;
    s32 index;
    u8 *history;
    s32 setIndex;
    s32 recycled;
    s32 dripSequence;

    state = &((PlayerIdleExtension *)gActorCurrent->extension)->animation;
    count = 0;
    if (gActorCurrent->idleOverrideUpdates != 0) {
        if (gActorCurrent->idleOverrideSequence < 0x21) {
            player_idle_append_sequence(candidates, &count, gActorCurrent->idleOverrideSequence);
        }
    } else if (gPlayerIdleRequests & 2) {
        player_idle_append_sequence(candidates, &count, 3);
        gPlayerIdleRequests = 0;
    } else if (((PlayerIdleExtension *)gActorCurrent->extension)->animation.bodyDripTicks != 0 &&
               gActorCurrent->extension->currentAction == 0) {
        if (state->timer >= 0x79) {
            ((PlayerIdleExtension *)gActorCurrent->extension)->animation.bodyDripTicks = 0;
            state->timer = 0;
            state->phase = 0;
            dripSequence = 0xC;
            player_idle_send_drip_end(gActorCurrent);
        } else {
            dripSequence = 0xB;
        }
        player_idle_append_sequence(candidates, &count, dripSequence);
    } else if (gActorCurrent->health < 2) {
        player_idle_append_sequence(candidates, &count, 0);
    } else if (actor_state_effect_matches(&gActors[gDebugActorIndex], 0, 0, -1, -1, -1) != 0) {
        player_idle_append_sequence(candidates, &count, 0);
    } else if (state->timer >= player_idle_selection_threshold(state->phase)) {
        player_idle_update_phase();
        setIndex = -1;
        if (gActorCurrent->lookAndAnimationFlags & 0x200) {
            setIndex = 2;
        } else if (gActorCurrent->extension->currentAction == 9) {
            setIndex = 5;
        } else if (gActorCurrent->extension->currentAction == 0x23) {
            setIndex = 9;
        } else if (gActorCurrent->extension->currentAction == 0x16) {
            setIndex = 0xA;
        } else if (actor_find_attachment(gActorCurrent, 0x17, 0) != 0) {
            setIndex = 6;
        } else if (gLevel == LEVEL_W1_ROCK_SOLID) {
            if (gPlayerIdleRequests & 4) {
                setIndex = 8;
            } else {
                setIndex = 7;
            }
        } else if (gActorCurrent->id == 0x96 || gLevel == LEVEL_W1_BARN_ARENA ||
                   gLevel == LEVEL_W2_LIFTTUNNEL || gLevel == LEVEL_W2_FLAMETUNNEL || gLevel == LEVEL_W2_MACHINEGUNNEST ||
                   gLevel == LEVEL_W2_LAB || gLevel == LEVEL_W2_TANK_FACTORY || gLevel == LEVEL_W2_TANKTUNNEL ||
                   gLevel == LEVEL_W2_WARBOSS || gLevel == LEVEL_W2_CANYON || gLevel == LEVEL_W5_BANK ||
                   gLevel == LEVEL_W5_BANK_END) {
            setIndex = 2;
        } else if (gPlayerIdleRequests != 0) {
            if (gPlayerIdleRequests & 1) {
                setIndex = 4;
            }
            gPlayerIdleRequests = 0;
        }
        if (setIndex != -1) {
            count = 0;
            player_idle_append_set(candidates, &count, setIndex);
        } else if (state->phase == 1) {
            player_idle_append_set(candidates, &count, 0);
        } else {
            player_idle_append_set(candidates, &count, 1);
            if (state->phase == 2 && state->phaseCount >= 4 && player_idle_has_look_target(gActorCurrent) != 0) {
                player_idle_append_set(candidates, &count, 3);
            }
        }
    } else {
        player_idle_append_sequence(candidates, &count, 0);
    }
    history = state->history;
    recycled = player_idle_filter_candidates(candidates, count, output, &outputCount, history);
    if (outputCount >= 2) {
        index = random_u32() % outputCount;
    } else {
        index = 0;
    }
    state->sequence = output[index];
    state->frame = 0;
    state->phaseCount++;
    if (state->phase != 0) {
        state->timer = 0;
    }
    if (recycled) {
        player_idle_forget_oldest_match(state->sequence, history);
    }
    player_idle_remember_sequence(state->sequence, history);
}

s32 player_idle_advance_sequence(void) {
    PlayerIdleState *animation;
    u8 sequence;
    s32 next;

    animation = &((PlayerIdleExtension *)gActorCurrent->extension)->animation;
    sequence = animation->sequence;
    if (sequence == 0) {
        return 1;
    }
    animation->frame++;
    next = gPlayerIdleSequences[sequence][animation->frame];
    if (next == 0) {
        animation->sequence = 0;
        animation->frame = 0;
        return 1;
    }
    return 0;
}
s32 player_idle_selection_threshold(s32 phase) {
    u32 random;
    s32 base;
    u32 range;

    if (phase == 0) {
        base = 0xB4;
        range = 0x3C;
    } else {
        if (gLevel == LEVEL_W1_ROCK_SOLID) {
            return 0;
        }
        base = 0;
        if (phase == 1) {
            base = 0x3C;
            range = 0x3C;
        } else {
            range = 0x1E;
        }
    }
    random = random_u32(range);
    return (random % range) + base;
}
void actor_play_animation(Actor *, u16, f32, f32, f32, f32, s32);

void player_play_carry_idle(Actor *actor) {
    s32 animationId;
    s32 carriedIndex;

    carriedIndex = actor->carriedActor;
    if (carriedIndex >= 0x64) {
        switch (gCarriedActorModelIds[carriedIndex * 0x32C]) {
        default:
            animationId = 0xD8;
            break;
        case 0x57:
            animationId = 0x115;
            break;
        case 0x8C:
            animationId = 0x1A5;
            break;
        case 0xA8:
        case 0xA9:
            animationId = 0x1AF;
            break;
        case 0x89:
        case 0xBA:
            animationId = 0x1FA;
            break;
        }
        actor_play_animation(actor, animationId, 1.0f, 4.0f,
                      0.0f, 0.0f, 0);
        return;
    }
    actor_play_animation(actor, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
typedef struct PlayerIdlePlayback {
    u8 unk_0[8];
    s16 unk_8;
    u8 unk_A[0xD];
    u8 unk_17;
    u8 unk_18[2];
    u8 unk_1A;
    u8 unk_1B[0x17];
    u16 flags;
    u8 unk_34[0x1A];
    u8 unk_4E;
    u8 unk_4F[9];
    PlayerIdleState animation;
    u8 unk_68[0x10];
    u8 currentAction;
    u8 unk_79[0xA7];
    u8 unk_120;
    u8 unk_121[0x77];
    u8 unk_198;
    u8 unk_199[0x19];
    u8 unk_1B2;
} PlayerIdlePlayback;


void player_die(void *, s32);

void player_play_idle(void) {
    PlayerIdlePlayback *playback;
    const PlayerIdleFrame *frame;
    PlayerIdleState *animation;
    s32 id;
    f32 duration;
    f32 speed;

    duration = 4.0f;
    speed = 1.0f;
    if (gCutsceneState[0] == 1 || gActorCurrent->drawType == 4 || gDebugActorIndex >= gPlayerCountWithBots) {
        return;
    }
    animation = &((PlayerIdlePlayback *)gActorCurrent->extension)->animation;
    animation->mode = 1;
    if ((gActorCurrent->lookAndAnimationFlags & 0x20) || gActorCurrent->extension->deathStage) {
        return;
    }
    if (animation->playbackDelay > 0) {
        animation->playbackDelay--;
        animation->timer = 0;
        return;
    }
    if (!gActorCurrent->health) {
        player_die(gActorCurrent, 0);
        return;
    }
    if (gActorCurrent->disable_run >= 250) {
        gActorCurrent->disable_run = 0;
    }
    if (gActorCurrent->disable_jump == 255) {
        gActorCurrent->disable_jump = 0;
    }
    gActorCurrent->counter5 = 0;
    gActorCurrent->speedPercent = 0;
    gActorCurrent->moveAngle = gActorCurrent->facingAngle;
    gActorCurrent->movementAnimationFlags &= 0xFE;
    gActorCurrent->lookAndAnimationFlags &= 0xFFF8;
    // rom-evidence: lhu t4,0x2F8(a0) then sh t4,0x2F8(a0) after clearing flags
    gActorCurrent->lookAndAnimationFlags = gActorCurrent->lookAndAnimationFlags;
    playback = (PlayerIdlePlayback *)gActorCurrent->extension;
    if (playback->unk_17) {
        s32 choice = 0x4F;

        if (random_u32() & 3) {
            choice = 0x4D;
        }
        actor_play_animation(gActorCurrent, choice, 1.0f, 4.0f, 0.0f, 0.0f, 0);
        return;
    }
    id = -1;
    switch (playback->currentAction) {
    case 2:
    case 0x13: id = 0x3E; break;
    case 0x38: id = 0x1DF; break;
    case 0x39: id = 0x1EA; break;
    case 0x37: id = 0x1F3; break;
    case 0x3B: id = 0x221; break;
    case 0x26: id = 0x177; break;
    case 0x3A: id = 0x1FA; break;
    case 0x25: id = 0xD8; break;
    case 0x2D:
    case 0x2E: id = 0x1AF; break;
    case 0x15: id = 0xE2; break;
    case 0xC: id = 0xBD; break;
    case 0x14:
    case 0x3F: id = 0xF9; break;
    case 0x22: id = 0x15A; break;
    case 0x21: id = 0x122; break;
    case 0x19:
    case 0x40: id = 0x10F; break;
    case 0x12: id = 0x10A; break;
    case 0x18:
    case 0x41: id = 0xC5; break;
    case 0x24: id = 0x153; break;
    }
    if (playback->unk_1B2 && playback->currentAction == 0x16) {
        id = 0x2C5;
    }
    if (playback->unk_4E == 2) {
        id = 5;
    }
    if (playback->unk_8) {
        duration = 8.0f;
        speed = 1.5f;
        id = 0xAB;
    }
    if (playback->unk_1A) {
        id = 0x63;
        duration = 8.0f;
    }
    if (playback->flags & 2) {
        id = 0x6B;
        duration = 8.0f;
    } else if (playback->flags & 1) {
        id = 0xAF;
        duration = 8.0f;
    }
    if (id != -1) {
        actor_play_animation(gActorCurrent, id, speed, duration, 0.0f, 0.0f, 0);
        return;
    }
    if (gActorCurrent->carriedActor >= 100) {
        player_play_carry_idle(gActorCurrent);
        return;
    }
    if (gMultiplayer && playback->currentAction != 35 && playback->currentAction != 22 &&
         playback->currentAction != 9) {
        actor_play_animation(gActorCurrent, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        return;
    }
    {
        s32 choice;
        s32 cursor;

        if (player_idle_advance_sequence()) {
            playback = (PlayerIdlePlayback *)gActorCurrent->extension;
            if (playback->unk_198 && !animation->sequence) {
                switch (playback->currentAction) {
                case 3: id = 0x2C; break;
                case 22: id = 0xBD; break;
                case 9: id = 0x7F; break;
                case 35: id = 0x165; break;
                default:
                    player_play_carry_idle(gActorCurrent);
                    return;
                }
                if (id != -1) {
                    actor_play_animation(gActorCurrent, id, 1.0f, 4.0f, 0.0f, 0.0f, 0);
                    return;
                }
            }
            player_idle_choose_sequence();
        }
        choice = animation->sequence;
        cursor = animation->frame;
        id = gPlayerIdleSequences[choice][cursor];
        frame = &gPlayerIdleFrames[id];
        if (id == 0) {
            choice = -1;
            playback = (PlayerIdlePlayback *)gActorCurrent->extension;
            switch (playback->currentAction) {
            case 9: choice = 0x3A; break;
            case 35: choice = 0x42; break;
            case 22: choice = 0x44; break;
            default:
                if (gActorCurrent->health == 1) {
                    choice = 0xE;
                } else if (playback->unk_1A) {
                    choice = 0x25;
                }
                break;
            }
            if (choice != -1) {
                frame = &gPlayerIdleFrames[choice];
            }
        }
        actor_play_animation(gActorCurrent, frame->id, frame->speed * 0.01f,
                       frame->duration * 0.1f, 0.0f, 0.0f, 0);
        animation->playbackDelay = frame->delay;
        animation->mode = 1;
    }
}

void music_post_cue(u32, s32);
void music_clear_channel_cue(s32);
void music_change(s32, s32, s32);
void music_stop(s32, s32);
void sound_stop_actor_channel2(s32);

void player_idle_apply_frame_flags(void *actor) {
    const PlayerIdleFrame *frame;
    u8 sequence;
    s32 flags;
    s32 previousFlags;
    PlayerIdleState *animation;
    s32 index;
    f32 beatLevel;
    AnimationPlayback *playback;
    s32 changed;

    animation = &((PlayerIdleExtension *)((Actor *)actor)->extension)->animation;
    if (animation->sequence != 0) {
        sequence = animation->sequence;
        index = animation->frame;
        frame = &gPlayerIdleFrames[gPlayerIdleSequences[sequence][index]];
        flags = frame->flags;
    } else {
        flags = 0;
    }
    if (flags & 0x10) {
        beatLevel = gMusicBeatLevels[gMusicBeatPlayer][0];
        if (beatLevel >= 0.0f) {
            playback = ((Actor *)actor)->animation;
            playback->animationTime = playback->duration * (32768.0f - beatLevel) / 32768.0f;
        }
    }
    previousFlags = animation->previousFlags;
    if (flags != previousFlags) {
        changed = flags ^ previousFlags;
        if ((changed & flags & 1) == 1) {
            ((Actor *)actor)->lookAndAnimationFlags |= 1;
        } else if ((changed & previousFlags & 1) == 1) {
            ((Actor *)actor)->lookAndAnimationFlags &= 0xFFFE;
        }
        if ((changed & flags & 2) == 2) {
            music_post_cue(1, 0);
        } else if ((changed & previousFlags & 2) == 2) {
            music_clear_channel_cue(1);
        }
        if ((changed & flags & 4) == 4) {
            if (gPlayerIdleMusicTrack == 0) {
                gPlayerIdleMusicTrack = 0x15;
            } else if (gPlayerIdleMusicTrack++ == 0x17) {
                gPlayerIdleMusicTrack = 0x15;
            }
            music_change(gPlayerIdleMusicTrack, 0, 0);
        } else if ((changed & previousFlags & 4) == 4) {
            music_stop(gPlayerIdleMusicTrack, 0);
        }
        if ((changed & flags & 8) != 8 && (changed & previousFlags & 8) == 8) {
            sound_stop_actor_channel2((s32)actor);
        }
        animation->previousFlags = flags;
    }
}


void player_idle_apply_frame_flags(void *);
void player_idle_send_drip_end(Actor *);

void player_update_idle_state(Actor *actor) {
    PlayerIdleState *anim;
    u8 overrideUpdates;
    u16 timer;
    s16 dripTicks;
    s32 limit;

    if ((actor->extension == NULL) || (actor->playerIndex == 0xFF)) {
        return;
    }
    overrideUpdates = actor->idleOverrideUpdates;
    anim = &((PlayerIdleExtension *)actor->extension)->animation;
    if (overrideUpdates != 0) {
        actor->idleOverrideUpdates = overrideUpdates - 1;
    }
    if ((anim->mode == 1) && (gCutsceneState[0] != 1)) {
        limit = 0xFFFF - gFrameTicks;
        timer = anim->timer;
        if (timer < limit) {
            anim->timer = timer + gFrameTicks;
        }
    } else {
        anim->timer = 0;
        anim->sequence = 0;
        anim->frame = 0;
        anim->phase = 0;
        anim->phaseCount = 0;
    }
    dripTicks = ((PlayerIdleExtension *)actor->extension)->animation.bodyDripTicks;
    if (dripTicks != 0) {
        if (gFrameTicks < dripTicks) {
            ((PlayerIdleExtension *)actor->extension)->animation.bodyDripTicks = dripTicks - gFrameTicks;
        } else {
            player_idle_send_drip_end(actor);
            ((PlayerIdleExtension *)actor->extension)->animation.bodyDripTicks = 0;
        }
    }
    player_idle_apply_frame_flags(actor);
}
void body_drip_send_event();

void player_idle_send_drip_end(Actor *actor) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = actor;
    descriptor.kind = actor->unique_id;
    body_drip_send_event((u8 *)(s32)&descriptor, 0xD);
    timed_effect_send_event((s32 *)(s32)&descriptor, 0xD);
}
typedef struct IdleLookActor {
    u8 unk_0[0x14];
    f32 position[3];
} IdleLookActor;

typedef struct IdleLookEffect {
    EffectLink link;
    u8 unk_C[0x8C];
    f32 position[3];
} IdleLookEffect;

typedef struct IdleLookEffectTypes {
    s32 entries[3];
} IdleLookEffectTypes;

Zone *zone_find_at_point(s32, s32, s32, s32, s32);
s32 actor_look_accept_target(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
extern IdleLookEffectTypes gPlayerIdleLookEffectTypes;

s32 player_idle_has_look_target(void *actor) {
    Zone *found;
    f32 z;
    f32 distanceLimitSquared;
    IdleLookEffectTypes types;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 output[3];
    f32 squared;
    s32 i;
    s32 effectType;
    IdleLookEffect *target;

    found = zone_find_at_point(4, 5, (s32)((IdleLookActor *)actor)->position[0],
                          (s32)((IdleLookActor *)actor)->position[1],
                          (s32)((IdleLookActor *)actor)->position[2]);
    if (found == NULL) {
        found = zone_find_at_point(4, 11, (s32)((IdleLookActor *)actor)->position[0],
                              (s32)((IdleLookActor *)actor)->position[1],
                              (s32)((IdleLookActor *)actor)->position[2]);
    }
    if (found != NULL) {
        types = gPlayerIdleLookEffectTypes;
        distanceLimitSquared = 1000000.0f;
        for (i = 0; i < 3; i++) {
            effectType = types.entries[i];
            target = (IdleLookEffect *)gEffectLists[0][effectType];
            if (target != 0) {
                do {
                    x = target->position[0];
                    y = target->position[1];
                    z = target->position[2];
                    dx = x - ((IdleLookActor *)actor)->position[0];
                    dy = y - ((IdleLookActor *)actor)->position[1];
                    squared = dx * dx + dy * dy;
                    squared += (z - ((IdleLookActor *)actor)->position[2]) *
                               (z - ((IdleLookActor *)actor)->position[2]);
                    if (squared < distanceLimitSquared &&
                        actor_look_accept_target((Actor *)actor - gActors, 0, 0, x, y, z, output, 90.0f, 0,
                                                 0) != 0) {
                        return 1;
                    }
                    target = (IdleLookEffect *)target->link.next;
                } while (target != 0);
            }
        }
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x80086BA0-0x80086C5C plus
 * end-of-object padding to 0x80086C60, in address order.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Frame sequences, indexed by animation sequence (player_idle_advance_sequence) and target group. */
const u8 *gPlayerIdleSequences[] = {
    gPlayerIdleDefaultFrames, gPlayerIdleAction9AFrames, gPlayerIdleAction9BFrames, gPlayerIdleScriptedFrames,
    gPlayerIdlePocketWatchFrames, gPlayerIdlePhaseTwo5Frames, gPlayerIdlePhaseTwo6Frames, gPlayerIdlePhaseTwo7Frames,
    gPlayerIdlePhaseTwo8Frames, gPlayerIdlePhaseTwo9Frames, gPlayerIdlePhaseTwo10Frames, gPlayerIdleDripWaitFrames,
    gPlayerIdleSequence12Frames, gPlayerIdleJugglingFrames, gPlayerIdleSnorkelFrames, gPlayerIdleDrinksCanFrames,
    gPlayerIdleMagazineFrames, gPlayerIdleSpiralPanelAFrames, gPlayerIdleSpiralPanelBFrames,
        gPlayerIdlePhaseTwo19Frames,
    gPlayerIdleHandheldFrames, gPlayerIdlePhaseTwo21Frames, gPlayerIdleBlowtorchFrames, gPlayerIdleSequence23Frames,
    gPlayerIdleSequence24Frames, gPlayerIdleSequence25Frames, gPlayerIdleScripted26Frames,
        gPlayerIdleRockSolid27Frames,
    gPlayerIdleRockSolidBeatFrames, gPlayerIdleAction35AFrames, gPlayerIdleAction35BFrames, gPlayerIdleAction22AFrames,
    gPlayerIdleAction22BFrames,
};
/* Byte strings player_idle_append_set copies; gPlayerIdleCandidateCounts holds their lengths. */
const u8 *gPlayerIdleCandidateSets[] = {
    gPlayerIdlePhaseOneCandidates, gPlayerIdlePhaseTwoCandidates, gPlayerIdleDefaultCandidates,
        gPlayerIdleLookTargetCandidates,
    gPlayerIdleScriptedCandidates, gPlayerIdleAction9Candidates, gPlayerIdleAttachment23Candidates,
        gPlayerIdleRockSolidCandidates,
    gPlayerIdleRockSolidAlternatesCandidates, gPlayerIdleAction35Candidates, gPlayerIdleAction22Candidates,
};
IdleLookEffectTypes gPlayerIdleLookEffectTypes = { { 21, 22, 23 } };

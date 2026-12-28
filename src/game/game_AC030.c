#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_AC030.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

typedef struct GameAC030Frame {
    u16 id;
    u8 speed;
    u8 duration;
    u8 delay;
    u8 unk_5;
    u8 flags;
    u8 pad7;
} GameAC030Frame;

/*
 * This unit's .rodata tables, 0x8009B8B0-0x8009BBFC: 70 animation frames, the
 * frame sequences of D_80086BA0 (frame indices ending with 0), the byte strings
 * of D_80086C24 and their lengths.
 * Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const GameAC030Frame D_8009B8B0[70] = {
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
const u8 D_8009BAE0[] = { 0 };
const u8 D_8009BAE4[] = { 4, 5, 6, 4, 1, 0 };
const u8 D_8009BAEC[] = { 12, 0 };
const u8 D_8009BAF0[] = { 7, 0 };
const u8 D_8009BAF4[] = { 7, 0 };
const u8 D_8009BAF8[] = { 9, 10, 11, 0 };
const u8 D_8009BAFC[] = { 17, 0 };
const u8 D_8009BB00[] = { 18, 19, 19, 19, 19, 19, 20, 0 };
const u8 D_8009BB08[] = { 18, 19, 19, 19, 21, 19, 19, 21, 19, 19, 22, 19, 19, 20, 0 };
const u8 D_8009BB18[] = { 23, 24, 25, 0 };
const u8 D_8009BB1C[] = { 26, 27, 28, 0 };
const u8 D_8009BB20[] = { 29, 30, 31, 0 };
const u8 D_8009BB24[] = { 32, 33, 35, 36, 34, 0 };
const u8 D_8009BB2C[] = { 15, 0 };
const u8 D_8009BB30[] = { 16, 0 };
const u8 D_8009BB34[] = { 38, 0 };
const u8 D_8009BB38[] = { 39, 0 };
const u8 D_8009BB3C[] = { 40, 43, 41, 42, 47, 0 };
const u8 D_8009BB44[] = { 44, 46, 45, 45, 45, 45, 46, 46, 45, 45, 45, 45, 45, 45, 46, 46, 46, 46, 47, 0 };
const u8 D_8009BB58[] = { 48, 49, 50, 0 };
const u8 D_8009BB5C[] = { 51, 52, 53, 0 };
const u8 D_8009BB60[] = { 54, 0 };
const u8 D_8009BB64[] = { 55, 0 };
const u8 D_8009BB68[] = { 56, 0 };
const u8 D_8009BB6C[] = { 57, 0 };
const u8 D_8009BB70[] = { 58, 0 };
const u8 D_8009BB74[] = { 59, 0 };
const u8 D_8009BB78[] = { 66, 0 };
const u8 D_8009BB7C[] = { 67, 0 };
const u8 D_8009BB80[] = { 68, 0 };
const u8 D_8009BB84[] = { 69, 0 };
const u8 D_8009BB88[] = { 60, 61, 61, 62, 0 };
const u8 D_8009BB90[] = { 63, 63, 63, 63, 64, 64, 64, 64, 63, 63, 63, 63, 65, 65, 65, 65, 0 };
const u8 D_8009BBA4[] = { 13, 14, 15, 16, 17, 18, 20 };
const u8 D_8009BBAC[] = { 6, 7, 8, 9, 10, 19, 21, 5, 4 };
const u8 D_8009BBB8[] = { 0 };
const u8 D_8009BBBC[] = { 22 };
const u8 D_8009BBC0[] = { 26 };
const u8 D_8009BBC4[] = { 1, 1, 1, 1, 1, 2 };
const u8 D_8009BBCC[] = { 29, 29, 29, 29, 29, 30 };
const u8 D_8009BBD4[] = { 31, 31, 31, 31, 31, 32 };
const u8 D_8009BBDC[] = { 17, 18, 6, 8, 9, 10, 19, 21, 5, 4 };
const u8 D_8009BBE8[] = { 28 };
const u8 D_8009BBEC[] = { 27, 28 };
const u8 D_8009BBF0[11] = { 7, 9, 1, 1, 1, 6, 10, 1, 2, 6, 6 };

void func_1507EB80(u8 *arg0, s32 *arg1, u8 arg2) {
    s32 temp_v0;
    u8 *temp_v1;

    temp_v0 = *arg1;
    if ((temp_v0 + 1) < 0x28) {
        temp_v1 = arg0 + temp_v0;
        *temp_v1 = arg2;
        *arg1 += 1;
    }
}
void bcopy(const void *, void *, s32);

void func_1507EBB8(u8 *arg0, s32 *arg1, s32 arg2) {
    struct { s32 count; const u8 *source; } copy;

    copy.source = D_80086C24[arg2];
    copy.count = D_8009BBF0[arg2];
    if ((*arg1 + copy.count) < 0x28) {
        bcopy(copy.source, arg0 + *arg1, (s32) copy.count);
        *arg1 += copy.count;
    }
}
s32 func_1507EC38(u8 *candidates, s32 candidate_count, u8 *output,
                   s32 *output_count, u8 *history) {
    s32 result;
    s32 i;
    s32 j;
    s32 duplicate;
    s32 scratch_count;
    u8 scratch[5];
    s32 take;

    result = 0;
    *output_count = 0;
    i = 0;
    if (candidate_count > 0) {
        do {
            duplicate = 0;
            for (j = 0; j < *output_count; j++) {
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
                    output[*output_count] = candidates[i];
                    *output_count += 1;
                }
            }
            i++;
        } while (i != candidate_count);
    }
    scratch_count = 0;
    if (*output_count == 0) {
        for (i = 0; i < 5; i++) {
            if (history[i] != 0) {
                j = 0;
                if (candidate_count > 0) {
                    do {
                        if (history[i] == candidates[j]) {
                            scratch[scratch_count] = history[i];
                            scratch_count++;
                            break;
                        }
                        j++;
                    } while (j != candidate_count);
                }
            }
        }
        if (scratch_count == 0) {
            output[0] = 0;
            *output_count = 1;
        } else {
            take = scratch_count >> 1;
            if (take == 0) {
                take = 1;
            }
            while (take != 0) {
                scratch_count--;
                output[*output_count] = scratch[scratch_count];
                *output_count += 1;
                take--;
            }
            result = 1;
        }
    }
    return result;
}
void func_1507EEB8(u8, u8 *);

void func_1507EE58(u8 arg0, u8 *arg1) {
    func_1507EEB8(arg0, arg1);
    if (arg0 == 0x11) {
        func_1507EEB8(0x12, arg1);
    } else if (arg0 == 0x12) {
        func_1507EEB8(0x11, arg1);
    }
}
void func_1507EEB8(u8 arg0, u8 *arg1) {
    s32 index;

    for (index = 4; index != 0; index--) {
        arg1[index] = arg1[index - 1];
    }
    arg1[0] = arg0;
}

typedef struct GameAC030AnimationState {
    u8 mode;
    u8 pad1;
    u16 timer;
    u8 sequence;
    u8 frame;
    u8 unk_6;
    u8 history[5];
    u8 field_C;
    u8 field_D;
    s16 delay;
} GameAC030AnimationState;

typedef struct GameAC030NestedState {
    u8 pad0[0x58];
    GameAC030AnimationState animation;
    u8 unk_68[0x10];
    u8 unk_78;
} GameAC030NestedState;

void func_1507EEF4(void) {
    GameAC030AnimationState *state;
    s32 mode;

    state = &((GameAC030NestedState *)gActorCurrent->extension)->animation;
    mode = state->field_C;
    if (mode == 0) {
        state->field_C = 1;
        state->field_D = 0;
        return;
    }
    if (mode == 1) {
        random_u32();
        if (state->field_D >= 3) {
            state->field_C = 2;
            state->field_D = 0;
            return;
        }
    } else {
        if (state->field_D >= (s32)(random_u32() & 3) + 8) {
            state->field_C = 1;
            state->field_D = 0;
        }
    }
}
void func_1507EFA0(s32 arg0, u8 *arg1) {
    s32 i;

    for (i = 4; i >= 0; i--) {
        if (arg0 == arg1[i]) {
            arg1[i] = 0;
            return;
        }
    }
}
void *actor_find_attachment(void *, s32, s32);
u8 actor_state_effect_matches(void *, s16, s16, s16, s16, s16);
s32 func_1507FFD8(void *);
s32 func_1507F4C0(s32);
void func_1507FF94(Actor *);

void func_1507EFD0(void) {
    GameAC030AnimationState *state;
    u8 candidates[40];
    u8 output[40];
    s32 count;
    s32 output_count;
    s32 index;
    u8 *history;
    s32 choice;
    s32 found;
    s32 id;

    state = &((GameAC030NestedState *)gActorCurrent->extension)->animation;
    count = 0;
    if (gActorCurrent->unk_13A != 0) {
        if (gActorCurrent->unk_139 < 0x21) {
            func_1507EB80(candidates, &count, gActorCurrent->unk_139);
        }
    } else if (D_800D18C0 & 2) {
        func_1507EB80(candidates, &count, 3);
        D_800D18C0 = 0;
    } else if (((GameAC030NestedState *)gActorCurrent->extension)->animation.delay != 0 &&
               gActorCurrent->extension->currentAction == 0) {
        if (state->timer >= 0x79) {
            ((GameAC030NestedState *)gActorCurrent->extension)->animation.delay = 0;
            state->timer = 0;
            state->field_C = 0;
            id = 0xC;
            func_1507FF94(gActorCurrent);
        } else {
            id = 0xB;
        }
        func_1507EB80(candidates, &count, id);
    } else if (gActorCurrent->health < 2) {
        func_1507EB80(candidates, &count, 0);
    } else if (actor_state_effect_matches(&gActors[gDebugActorIndex], 0, 0, -1, -1, -1) != 0) {
        func_1507EB80(candidates, &count, 0);
    } else if (state->timer >= func_1507F4C0(state->field_C)) {
        func_1507EEF4();
        choice = -1;
        if (gActorCurrent->unk2F8 & 0x200) {
            choice = 2;
        } else if (gActorCurrent->extension->currentAction == 9) {
            choice = 5;
        } else if (gActorCurrent->extension->currentAction == 0x23) {
            choice = 9;
        } else if (gActorCurrent->extension->currentAction == 0x16) {
            choice = 0xA;
        } else if (actor_find_attachment(gActorCurrent, 0x17, 0) != 0) {
            choice = 6;
        } else if (gLevel == LEVEL_W1_ROCK_SOLID) {
            if (D_800D18C0 & 4) {
                choice = 8;
            } else {
                choice = 7;
            }
        } else if (gActorCurrent->id == 0x96 || gLevel == LEVEL_W1_BARN_ARENA ||
                   gLevel == LEVEL_W2_LIFTTUNNEL || gLevel == LEVEL_W2_FLAMETUNNEL || gLevel == LEVEL_W2_MACHINEGUNNEST ||
                   gLevel == LEVEL_W2_LAB || gLevel == LEVEL_W2_TANK_FACTORY || gLevel == LEVEL_W2_TANKTUNNEL ||
                   gLevel == LEVEL_W2_WARBOSS || gLevel == LEVEL_W2_CANYON || gLevel == LEVEL_W5_BANK ||
                   gLevel == LEVEL_W5_BANK_END) {
            choice = 2;
        } else if (D_800D18C0 != 0) {
            if (D_800D18C0 & 1) {
                choice = 4;
            }
            D_800D18C0 = 0;
        }
        if (choice != -1) {
            count = 0;
            func_1507EBB8(candidates, &count, choice);
        } else if (state->field_C == 1) {
            func_1507EBB8(candidates, &count, 0);
        } else {
            func_1507EBB8(candidates, &count, 1);
            if (state->field_C == 2 && state->field_D >= 4 && func_1507FFD8(gActorCurrent) != 0) {
                func_1507EBB8(candidates, &count, 3);
            }
        }
    } else {
        func_1507EB80(candidates, &count, 0);
    }
    history = state->history;
    found = func_1507EC38(candidates, count, output, &output_count, history);
    if (output_count >= 2) {
        index = random_u32() % output_count;
    } else {
        index = 0;
    }
    state->sequence = output[index];
    state->frame = 0;
    state->field_D++;
    if (state->field_C != 0) {
        state->timer = 0;
    }
    if (found) {
        func_1507EFA0(state->sequence, history);
    }
    func_1507EE58(state->sequence, history);
}

s32 func_1507F454(void) {
    GameAC030AnimationState *animation;
    u8 sequence;
    s32 next;

    animation = &((GameAC030NestedState *)gActorCurrent->extension)->animation;
    sequence = animation->sequence;
    if (sequence == 0) {
        return 1;
    }
    animation->frame++;
    next = D_80086BA0[sequence][animation->frame];
    if (next == 0) {
        animation->sequence = 0;
        animation->frame = 0;
        return 1;
    }
    return 0;
}
s32 func_1507F4C0(s32 arg0) {
    u32 random;
    s32 base;
    u32 range;

    if (arg0 == 0) {
        base = 0xB4;
        range = 0x3C;
    } else {
        if (gLevel == LEVEL_W1_ROCK_SOLID) {
            return 0;
        }
        base = 0;
        if (arg0 == 1) {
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

void func_1507F54C(Actor *arg0) {
    s32 id;
    s32 index;

    index = arg0->carriedActor;
    if (index >= 0x64) {
        switch (D_800B85A4[index * 0x32C]) {
        default:
            id = 0xD8;
            break;
        case 0x57:
            id = 0x115;
            break;
        case 0x8C:
            id = 0x1A5;
            break;
        case 0xA8:
        case 0xA9:
            id = 0x1AF;
            break;
        case 0x89:
        case 0xBA:
            id = 0x1FA;
            break;
        }
        actor_play_animation(arg0, id, 1.0f, 4.0f,
                      0.0f, 0.0f, 0);
        return;
    }
    actor_play_animation(arg0, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
typedef struct GameAC030Playback {
    u8 pad0[8];
    s16 unk_8;
    u8 padA[0xD];
    u8 unk_17;
    u8 pad18[2];
    u8 unk_1A;
    u8 pad1B[0x17];
    u16 flags;
    u8 pad34[0x1A];
    u8 unk_4E;
    u8 pad4F[9];
    GameAC030AnimationState animation;
    u8 pad68[0x10];
    u8 kind;
    u8 pad79[0xA7];
    u8 unk_120;
    u8 pad121[0x77];
    u8 unk_198;
    u8 pad199[0x19];
    u8 unk_1B2;
} GameAC030Playback;


void player_die(void *, s32);

void player_play_idle(void) {
    GameAC030Playback *playback;
    const GameAC030Frame *frame;
    GameAC030AnimationState *animation;
    s32 id;
    f32 duration;
    f32 speed;

    duration = 4.0f;
    speed = 1.0f;
    if (gCutsceneState[0] == 1 || gActorCurrent->drawType == 4 || gDebugActorIndex >= gPlayerCountWithBots) {
        return;
    }
    animation = &((GameAC030Playback *)gActorCurrent->extension)->animation;
    animation->mode = 1;
    if ((gActorCurrent->unk2F8 & 0x20) || gActorCurrent->extension->deathStage) {
        return;
    }
    if (animation->pad1 > 0) {
        animation->pad1--;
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
    gActorCurrent->unk100 &= 0xFE;
    gActorCurrent->unk2F8 &= 0xFFF8;
    // rom-evidence: lhu t4,0x2F8(a0) then sh t4,0x2F8(a0) after clearing flags
    gActorCurrent->unk2F8 = gActorCurrent->unk2F8;
    playback = (GameAC030Playback *)gActorCurrent->extension;
    if (playback->unk_17) {
        s32 choice = 0x4F;

        if (random_u32() & 3) {
            choice = 0x4D;
        }
        actor_play_animation(gActorCurrent, choice, 1.0f, 4.0f, 0.0f, 0.0f, 0);
        return;
    }
    id = -1;
    switch (playback->kind) {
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
    if (playback->unk_1B2 && playback->kind == 0x16) {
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
        func_1507F54C(gActorCurrent);
        return;
    }
    if (gMultiplayer && playback->kind != 35 && playback->kind != 22 && playback->kind != 9) {
        actor_play_animation(gActorCurrent, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        return;
    }
    {
        s32 choice;
        s32 cursor;

        if (func_1507F454()) {
            playback = (GameAC030Playback *)gActorCurrent->extension;
            if (playback->unk_198 && !animation->sequence) {
                switch (playback->kind) {
                case 3: id = 0x2C; break;
                case 22: id = 0xBD; break;
                case 9: id = 0x7F; break;
                case 35: id = 0x165; break;
                default:
                    func_1507F54C(gActorCurrent);
                    return;
                }
                if (id != -1) {
                    actor_play_animation(gActorCurrent, id, 1.0f, 4.0f, 0.0f, 0.0f, 0);
                    return;
                }
            }
            func_1507EFD0();
        }
        choice = animation->sequence;
        cursor = animation->frame;
        id = D_80086BA0[choice][cursor];
        frame = &D_8009B8B0[id];
        if (id == 0) {
            choice = -1;
            playback = (GameAC030Playback *)gActorCurrent->extension;
            switch (playback->kind) {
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
                frame = &D_8009B8B0[choice];
            }
        }
        actor_play_animation(gActorCurrent, frame->id, frame->speed * 0.01f,
                       frame->duration * 0.1f, 0.0f, 0.0f, 0);
        animation->pad1 = frame->delay;
        animation->mode = 1;
    }
}

void music_post_cue(u32, s32);
void func_1000E8C4(s32);
void music_change(s32, s32, s32);
void music_stop(s32, s32);
void sound_stop_actor_channel2(s32);

void func_1507FC2C(void *arg0) {
    const GameAC030Frame *frame;
    u8 group;
    s32 flags;
    s32 old;
    GameAC030AnimationState *animation;
    s32 index;
    f32 fade;
    struct197 *light;
    s32 changed;

    animation = &((GameAC030NestedState *)((Actor *)arg0)->extension)->animation;
    if (animation->sequence != 0) {
        group = animation->sequence;
        index = animation->frame;
        frame = &D_8009B8B0[D_80086BA0[group][index]];
        flags = frame->flags;
    } else {
        flags = 0;
    }
    if (flags & 0x10) {
        fade = gMusicBeatLevels[gMusicBeatPlayer][0];
        if (fade >= 0.0f) {
            light = ((Actor *)arg0)->animation;
            light->animationTime = light->duration * (32768.0f - fade) / 32768.0f;
        }
    }
    old = animation->unk_6;
    if (flags != old) {
        changed = flags ^ old;
        if ((changed & flags & 1) == 1) {
            ((Actor *)arg0)->unk2F8 |= 1;
        } else if ((changed & old & 1) == 1) {
            ((Actor *)arg0)->unk2F8 &= 0xFFFE;
        }
        if ((changed & flags & 2) == 2) {
            music_post_cue(1, 0);
        } else if ((changed & old & 2) == 2) {
            func_1000E8C4(1);
        }
        if ((changed & flags & 4) == 4) {
            if (D_800D18C4 == 0) {
                D_800D18C4 = 0x15;
            } else if (D_800D18C4++ == 0x17) {
                D_800D18C4 = 0x15;
            }
            music_change(D_800D18C4, 0, 0);
        } else if ((changed & old & 4) == 4) {
            music_stop(D_800D18C4, 0);
        }
        if ((changed & flags & 8) != 8 && (changed & old & 8) == 8) {
            sound_stop_actor_channel2((s32)arg0);
        }
        animation->unk_6 = flags;
    }
}


void func_1507FC2C(void *);
void func_1507FF94(Actor *);

void func_1507FEA0(Actor *arg0) {
    GameAC030AnimationState *anim;
    u8 cooldown;
    u16 timer;
    s16 delay;
    s32 limit;

    if ((arg0->extension == NULL) || (arg0->playerIndex == 0xFF)) {
        return;
    }
    cooldown = arg0->unk_13A;
    anim = &((GameAC030NestedState *)arg0->extension)->animation;
    if (cooldown != 0) {
        arg0->unk_13A = cooldown - 1;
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
        anim->field_C = 0;
        anim->field_D = 0;
    }
    delay = ((GameAC030NestedState *)arg0->extension)->animation.delay;
    if (delay != 0) {
        if (gFrameTicks < delay) {
            ((GameAC030NestedState *)arg0->extension)->animation.delay = delay - gFrameTicks;
        } else {
            func_1507FF94(arg0);
            ((GameAC030NestedState *)arg0->extension)->animation.delay = 0;
        }
    }
    func_1507FC2C(arg0);
}
void body_drip_send_event();

void func_1507FF94(Actor *arg0) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = arg0;
    descriptor.kind = arg0->unique_id;
    body_drip_send_event((u8 *)(s32)&descriptor, 0xD);
    timed_effect_send_event((s32 *)(s32)&descriptor, 0xD);
}
typedef struct GameAC030Position {
    u8 pad0[0x14];
    f32 position[3];
} GameAC030Position;

typedef struct GameAC030Target {
    EffectLink link;
    u8 padC[0x8C];
    f32 position[3];
} GameAC030Target;

typedef struct GameAC030TargetGroups {
    s32 entries[3];
} GameAC030TargetGroups;

Zone *zone_find_at_point(s32, s32, s32, s32, s32);
s32 actor_look_accept_target(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
extern GameAC030TargetGroups D_80086C50;

s32 func_1507FFD8(void *arg0) {
    Zone *found;
    f32 z;
    f32 limit;
    GameAC030TargetGroups groups;
    f32 x;
    f32 y;
    f32 dx;
    f32 dy;
    f32 output[3];
    f32 squared;
    s32 i;
    s32 id;
    GameAC030Target *target;

    found = zone_find_at_point(4, 5, (s32)((GameAC030Position *)arg0)->position[0],
                          (s32)((GameAC030Position *)arg0)->position[1],
                          (s32)((GameAC030Position *)arg0)->position[2]);
    if (found == NULL) {
        found = zone_find_at_point(4, 11, (s32)((GameAC030Position *)arg0)->position[0],
                              (s32)((GameAC030Position *)arg0)->position[1],
                              (s32)((GameAC030Position *)arg0)->position[2]);
    }
    if (found != NULL) {
        groups = D_80086C50;
        limit = 1000000.0f;
        for (i = 0; i < 3; i++) {
            id = groups.entries[i];
            target = (GameAC030Target *)gEffectLists[0][id];
            if (target != 0) {
                do {
                    x = target->position[0];
                    y = target->position[1];
                    z = target->position[2];
                    dx = x - ((GameAC030Position *)arg0)->position[0];
                    dy = y - ((GameAC030Position *)arg0)->position[1];
                    squared = dx * dx + dy * dy;
                    squared += (z - ((GameAC030Position *)arg0)->position[2]) *
                               (z - ((GameAC030Position *)arg0)->position[2]);
                    if (squared < limit &&
                        actor_look_accept_target((Actor *)arg0 - gActors, 0, 0, x, y, z, output, 90.0f, 0,
                                                 0) != 0) {
                        return 1;
                    }
                    target = (GameAC030Target *)target->link.next;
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
/* Frame sequences, indexed by animation sequence (func_1507F454) and target group. */
const u8 *D_80086BA0[] = {
    D_8009BAE0, D_8009BB70, D_8009BB74, D_8009BB68,
    D_8009BB64, D_8009BB60, D_8009BB3C, D_8009BB44,
    D_8009BB58, D_8009BB34, D_8009BB38, D_8009BB2C,
    D_8009BB30, D_8009BB24, D_8009BB1C, D_8009BB20,
    D_8009BB18, D_8009BB00, D_8009BB08, D_8009BAE4,
    D_8009BAF8, D_8009BAFC, D_8009BB5C, D_8009BAEC,
    D_8009BAF0, D_8009BAF4, D_8009BB6C, D_8009BB88,
    D_8009BB90, D_8009BB78, D_8009BB7C, D_8009BB80,
    D_8009BB84,
};
/* Byte strings func_1507EBB8 copies; D_8009BBF0 holds their lengths. */
const u8 *D_80086C24[] = {
    D_8009BBA4, D_8009BBAC, D_8009BBB8, D_8009BBBC,
    D_8009BBC0, D_8009BBC4, D_8009BBDC, D_8009BBE8,
    D_8009BBEC, D_8009BBCC, D_8009BBD4,
};
GameAC030TargetGroups D_80086C50 = { { 21, 22, 23 } };

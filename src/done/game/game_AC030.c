#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AC030.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

extern s32 D_800BE9F0;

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
void func_10023A10(void *, void *, s32);
extern void *D_80086C24[];
extern u8 D_8009BBF0[];

void func_1507EBB8(u8 *arg0, s32 *arg1, s32 arg2) {
    struct { s32 count; void *source; } copy;

    copy.source = D_80086C24[arg2];
    copy.count = D_8009BBF0[arg2];
    if ((*arg1 + copy.count) < 0x28) {
        func_10023A10(copy.source, arg0 + *arg1, (s32) copy.count);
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
extern void *D_800D154C;

void func_1507EEF4(void) {
    u8 *temp_v1;
    s32 temp_v0;

    temp_v1 = (void *)(*(void **)((u8 *)D_800D154C + 0x31C));
    temp_v0 = *(u8 *)((u8 *)temp_v1 + 0x64);
    temp_v1 += 0x58;
    if (temp_v0 == 0) {
        *(s8 *)((u8 *)temp_v1 + 0xC) = 1;
        *(u8 *)((u8 *)temp_v1 + 0xD) = 0;
        return;
    }
    if (temp_v0 == 1) {
        func_150ADA20();
        if ((s32) *(u8 *)((u8 *)temp_v1 + 0xD) >= 3) {
            *(s8 *)((u8 *)temp_v1 + 0xC) = 2;
            *(u8 *)((u8 *)temp_v1 + 0xD) = 0;
            return;
        }
    } else {
        if ((s32) *(u8 *)((u8 *)temp_v1 + 0xD) >= ((s32)(func_150ADA20() & 3) + 8)) {
            *(s8 *)((u8 *)temp_v1 + 0xC) = 1;
            *(u8 *)((u8 *)temp_v1 + 0xD) = 0U;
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
void *func_1503195C(void *, s32, s32);
u8 func_1515942C(void *, s16, s16, s16, s16, s16);
s32 func_1507FFD8(void *);
s32 func_1507F4C0(s32);
void func_1507FF94(void *);
extern u8 D_800C3E78;
extern u8 D_800D18C0;
extern u8 D_800CC2D0[];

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

typedef struct GameAC030RootState {
    u8 unk_0[4];
    u8 unk_4;
    u8 unk_5[0x122];
    u8 field_127;
    u8 unk_128[0x11];
    u8 unk_139;
    u8 cooldown;
    u8 unk_13B[0x8F];
    u8 unk_1CA;
    u8 unk_1CB[0x12D];
    u16 unk_2F8;
    u8 unk_2FA[0x22];
    GameAC030NestedState *nested;
    u8 unk_320[0xC];
} GameAC030RootState;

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

    state = &((GameAC030RootState *)D_800D154C)->nested->animation;
    count = 0;
    if (((GameAC030RootState *)D_800D154C)->cooldown != 0) {
        if (((GameAC030RootState *)D_800D154C)->unk_139 < 0x21) {
            func_1507EB80(candidates, &count, ((GameAC030RootState *)D_800D154C)->unk_139);
        }
    } else if (D_800D18C0 & 2) {
        func_1507EB80(candidates, &count, 3);
        D_800D18C0 = 0;
    } else if (((GameAC030RootState *)D_800D154C)->nested->animation.delay != 0 &&
               ((GameAC030RootState *)D_800D154C)->nested->unk_78 == 0) {
        if (state->timer >= 0x79) {
            ((GameAC030RootState *)D_800D154C)->nested->animation.delay = 0;
            state->timer = 0;
            state->field_C = 0;
            id = 0xC;
            func_1507FF94(D_800D154C);
        } else {
            id = 0xB;
        }
        func_1507EB80(candidates, &count, id);
    } else if (((GameAC030RootState *)D_800D154C)->unk_1CA < 2) {
        func_1507EB80(candidates, &count, 0);
    } else if (func_1515942C(&((GameAC030RootState *)D_800CC2D0)[D_800C3E78], 0, 0, -1, -1, -1) != 0) {
        func_1507EB80(candidates, &count, 0);
    } else if (state->timer >= func_1507F4C0(state->field_C)) {
        func_1507EEF4();
        choice = -1;
        if (((GameAC030RootState *)D_800D154C)->unk_2F8 & 0x200) {
            choice = 2;
        } else if (((GameAC030RootState *)D_800D154C)->nested->unk_78 == 9) {
            choice = 5;
        } else if (((GameAC030RootState *)D_800D154C)->nested->unk_78 == 0x23) {
            choice = 9;
        } else if (((GameAC030RootState *)D_800D154C)->nested->unk_78 == 0x16) {
            choice = 0xA;
        } else if (func_1503195C(D_800D154C, 0x17, 0) != 0) {
            choice = 6;
        } else if (D_800BE9F0 == 0x31) {
            if (D_800D18C0 & 4) {
                choice = 8;
            } else {
                choice = 7;
            }
        } else if (((GameAC030RootState *)D_800D154C)->unk_4 == 0x96 || D_800BE9F0 == 0x10 ||
                   D_800BE9F0 == 0x1B || D_800BE9F0 == 0x1E || D_800BE9F0 == 0x26 ||
                   D_800BE9F0 == 0x2F || D_800BE9F0 == 0xE || D_800BE9F0 == 0x28 ||
                   D_800BE9F0 == 0x23 || D_800BE9F0 == 0x1C || D_800BE9F0 == 0x36 ||
                   D_800BE9F0 == 0x3A) {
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
            if (state->field_C == 2 && state->field_D >= 4 && func_1507FFD8(D_800D154C) != 0) {
                func_1507EBB8(candidates, &count, 3);
            }
        }
    } else {
        func_1507EB80(candidates, &count, 0);
    }
    history = state->history;
    found = func_1507EC38(candidates, count, output, &output_count, history);
    if (output_count >= 2) {
        index = func_150ADA20() % output_count;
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

extern u8 *D_80086BA0[];

s32 func_1507F454(void) {
    GameAC030AnimationState *animation;
    u8 sequence;
    s32 next;

    animation = &((GameAC030RootState *)D_800D154C)->nested->animation;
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
        if (D_800BE9F0 == 0x31) {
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
    random = func_150ADA20(range);
    return (random % range) + base;
}
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
extern u8 D_800B85A4[];

void func_1507F54C(u8 *arg0) {
    s32 id;
    s32 index;

    index = arg0[0x13C];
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
        func_1505E650(arg0, id, 1.0f, 4.0f,
                      0.0f, 0.0f, 0);
        return;
    }
    func_1505E650(arg0, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
typedef struct GameAC030Frame {
    u16 id;
    u8 speed;
    u8 duration;
    u8 delay;
    u8 pad5[3];
} GameAC030Frame;

extern struct GameFC2CFrame D_8009B8B0[];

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

typedef struct GameAC030Actor {
    u8 pad0[5];
    u8 mode;
    u8 pad6[0x70];
    u16 unk_76;
    u8 pad78[2];
    u16 unk_7A;
    u8 pad7C[7];
    u8 unk_83;
    u8 pad84[5];
    u8 unk_89;
    u8 unk_8A;
    u8 pad8B[0x1F];
    u8 unk_AA;
    u8 padAB[0x55];
    u8 flags;
    u8 pad101[0x3B];
    u8 index;
    u8 pad13D[0x8D];
    u8 state;
    u8 pad1CB[0x12D];
    u16 animationFlags;
    u8 pad2FA[0x22];
    GameAC030Playback *playback;
} GameAC030Actor;

#define CURRENT_ACTOR ((GameAC030Actor *)D_800D154C)

void func_1507CD64(void *, s32);
extern s8 D_8008FD8C;
extern u8 D_800C35EA;
extern u8 D_800BE616;

void func_1507F640(void) {
    GameAC030Playback *playback;
    GameAC030Frame *frame;
    GameAC030AnimationState *animation;
    s32 id;
    f32 duration;
    f32 speed;

    duration = 4.0f;
    speed = 1.0f;
    if (D_800C35EA == 1 || CURRENT_ACTOR->mode == 4 || D_800C3E78 >= D_8008FD8C) {
        return;
    }
    animation = &CURRENT_ACTOR->playback->animation;
    animation->mode = 1;
    if ((CURRENT_ACTOR->animationFlags & 0x20) || CURRENT_ACTOR->playback->unk_120) {
        return;
    }
    if (animation->pad1 > 0) {
        animation->pad1--;
        animation->timer = 0;
        return;
    }
    if (!CURRENT_ACTOR->state) {
        func_1507CD64(D_800D154C, 0);
        return;
    }
    if (CURRENT_ACTOR->unk_89 >= 250) {
        CURRENT_ACTOR->unk_89 = 0;
    }
    if (CURRENT_ACTOR->unk_8A == 255) {
        CURRENT_ACTOR->unk_8A = 0;
    }
    CURRENT_ACTOR->unk_83 = 0;
    CURRENT_ACTOR->unk_AA = 0;
    CURRENT_ACTOR->unk_76 = CURRENT_ACTOR->unk_7A;
    CURRENT_ACTOR->flags &= 0xFE;
    CURRENT_ACTOR->animationFlags &= 0xFFF8;
    // rom-evidence: lhu t4,0x2F8(a0) then sh t4,0x2F8(a0) after clearing flags
    CURRENT_ACTOR->animationFlags = CURRENT_ACTOR->animationFlags;
    playback = CURRENT_ACTOR->playback;
    if (playback->unk_17) {
        s32 choice = 0x4F;

        if (func_150ADA20() & 3) {
            choice = 0x4D;
        }
        func_1505E650(D_800D154C, choice, 1.0f, 4.0f, 0.0f, 0.0f, 0);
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
        func_1505E650(D_800D154C, id, speed, duration, 0.0f, 0.0f, 0);
        return;
    }
    if (CURRENT_ACTOR->index >= 100) {
        func_1507F54C(D_800D154C);
        return;
    }
    if (D_800BE616 && playback->kind != 35 && playback->kind != 22 && playback->kind != 9) {
        func_1505E650(D_800D154C, 0xF, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        return;
    }
    {
        s32 choice;
        s32 cursor;

        if (func_1507F454()) {
            playback = CURRENT_ACTOR->playback;
            if (playback->unk_198 && !animation->sequence) {
                switch (playback->kind) {
                case 3: id = 0x2C; break;
                case 22: id = 0xBD; break;
                case 9: id = 0x7F; break;
                case 35: id = 0x165; break;
                default:
                    func_1507F54C(D_800D154C);
                    return;
                }
                if (id != -1) {
                    func_1505E650(D_800D154C, id, 1.0f, 4.0f, 0.0f, 0.0f, 0);
                    return;
                }
            }
            func_1507EFD0();
        }
        choice = animation->sequence;
        cursor = animation->frame;
        id = D_80086BA0[choice][cursor];
        frame = &((GameAC030Frame *)D_8009B8B0)[id];
        if (id == 0) {
            choice = -1;
            playback = CURRENT_ACTOR->playback;
            switch (playback->kind) {
            case 9: choice = 0x3A; break;
            case 35: choice = 0x42; break;
            case 22: choice = 0x44; break;
            default:
                if (CURRENT_ACTOR->state == 1) {
                    choice = 0xE;
                } else if (playback->unk_1A) {
                    choice = 0x25;
                }
                break;
            }
            if (choice != -1) {
                frame = &((GameAC030Frame *)D_8009B8B0)[choice];
            }
        }
        func_1505E650(D_800D154C, frame->id, frame->speed * 0.01f,
                       frame->duration * 0.1f, 0.0f, 0.0f, 0);
        animation->pad1 = frame->delay;
        animation->mode = 1;
    }
}

#undef CURRENT_ACTOR
typedef struct GameFC2CFrame { u8 pad0[6]; u8 flags; u8 pad7; } GameFC2CFrame;
typedef struct GameFC2CSequence { u8 pad0[4]; u8 id; u8 frame; u8 flags; u8 pad7; } GameFC2CSequence;
extern GameFC2CFrame D_8009B8B0[];
extern s32 D_800418B0[][16];
extern u8 D_800419A0;
extern s32 D_800D18C4;
void func_1000E7A0(u32, s32);
void func_1000E8C4(s32);
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_100109D0(s32);

void func_1507FC2C(void *arg0) {
    GameFC2CFrame *frame;
    u8 group;
    s32 flags;
    s32 old;
    GameFC2CSequence *sequence;
    s32 index;
    f32 fade;
    u8 *light;
    s32 changed;

    sequence = (GameFC2CSequence *)((u8 *)((GameAC030RootState *)arg0)->nested + 0x58);
    if (sequence->id != 0) {
        group = sequence->id;
        index = sequence->frame;
        frame = &D_8009B8B0[D_80086BA0[group][index]];
        flags = frame->flags;
    } else {
        flags = 0;
    }
    if (flags & 0x10) {
        fade = D_800418B0[D_800419A0][0];
        if (fade >= 0.0f) {
            light = *(u8 **)((u8 *)arg0 + 0x2D0);
            *(f32 *)(light + 8) = *(f32 *)(light + 0x18) * (32768.0f - fade) / 32768.0f;
        }
    }
    old = sequence->flags;
    if (flags != old) {
        changed = flags ^ old;
        if ((changed & flags & 1) == 1) {
            *(u16 *)((u8 *)arg0 + 0x2F8) |= 1;
        } else if ((changed & old & 1) == 1) {
            *(u16 *)((u8 *)arg0 + 0x2F8) &= 0xFFFE;
        }
        if ((changed & flags & 2) == 2) {
            func_1000E7A0(1, 0);
        } else if ((changed & old & 2) == 2) {
            func_1000E8C4(1);
        }
        if ((changed & flags & 4) == 4) {
            if (D_800D18C4 == 0) {
                D_800D18C4 = 0x15;
            } else if (D_800D18C4++ == 0x17) {
                D_800D18C4 = 0x15;
            }
            func_1000D96C(D_800D18C4, 0, 0);
        } else if ((changed & old & 4) == 4) {
            func_1000DE1C(D_800D18C4, 0);
        }
        if ((changed & flags & 8) != 8 && (changed & old & 8) == 8) {
            func_100109D0((s32)arg0);
        }
        sequence->flags = flags;
    }
}


void func_1507FC2C(void *);
void func_1507FF94(void *);
extern s32 D_800BE9E4;
extern u8 D_800C35EA;

void func_1507FEA0(GameAC030RootState *arg0) {
    GameAC030AnimationState *anim;
    u8 cooldown;
    u16 timer;
    s16 delay;
    s32 limit;

    if ((arg0->nested == NULL) || (arg0->field_127 == 0xFF)) {
        return;
    }
    cooldown = arg0->cooldown;
    anim = &arg0->nested->animation;
    if (cooldown != 0) {
        arg0->cooldown = cooldown - 1;
    }
    if ((anim->mode == 1) && (D_800C35EA != 1)) {
        limit = 0xFFFF - D_800BE9E4;
        timer = anim->timer;
        if (timer < limit) {
            anim->timer = timer + D_800BE9E4;
        }
    } else {
        anim->timer = 0;
        anim->sequence = 0;
        anim->frame = 0;
        anim->field_C = 0;
        anim->field_D = 0;
    }
    delay = arg0->nested->animation.delay;
    if (delay != 0) {
        if (D_800BE9E4 < delay) {
            arg0->nested->animation.delay = delay - D_800BE9E4;
        } else {
            func_1507FF94(arg0);
            arg0->nested->animation.delay = 0;
        }
    }
    func_1507FC2C(arg0);
}
void func_15191B8C();

void func_1507FF94(void *arg0) {
    struct {
        void *object;
        u8 kind;
    } descriptor;

    descriptor.object = arg0;
    descriptor.kind = *(u8 *)((u8 *)arg0 + 0x3B);
    func_15191B8C((u8 *)(s32)&descriptor, 0xD);
    func_151494E0((s32 *)(s32)&descriptor, 0xD);
}
typedef struct GameAC030Position {
    u8 pad0[0x14];
    f32 position[3];
} GameAC030Position;

typedef struct GameAC030Target {
    u8 pad0[8];
    struct GameAC030Target *next;
    u8 padC[0x8C];
    f32 position[3];
} GameAC030Target;

typedef struct GameAC030TargetGroups {
    s32 entries[3];
} GameAC030TargetGroups;

s32 func_150A3194(s32, s32, s32, s32, s32);
s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
extern GameAC030TargetGroups D_80086C50;
extern u8 D_800CC2D0[];
extern GameAC030Target *D_800DCE50[];

s32 func_1507FFD8(void *arg0) {
    s32 found;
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

    found = func_150A3194(4, 5, (s32)((GameAC030Position *)arg0)->position[0],
                          (s32)((GameAC030Position *)arg0)->position[1],
                          (s32)((GameAC030Position *)arg0)->position[2]);
    if (found == 0) {
        found = func_150A3194(4, 11, (s32)((GameAC030Position *)arg0)->position[0],
                              (s32)((GameAC030Position *)arg0)->position[1],
                              (s32)((GameAC030Position *)arg0)->position[2]);
    }
    if (found != 0) {
        groups = D_80086C50;
        limit = 1000000.0f;
        for (i = 0; i < 3; i++) {
            id = groups.entries[i];
            target = D_800DCE50[id];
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
                        func_15037698(((u8 *)arg0 - D_800CC2D0) / 812, 0, 0, x, y, z,
                                      output, 90.0f, 0, 0) != 0) {
                        return 1;
                    }
                    target = target->next;
                } while (target != 0);
            }
        }
    }
    return 0;
}

/* Frame sequences in this unit's .rodata. */
extern u8 D_8009BAE0[], D_8009BAE4[], D_8009BAEC[], D_8009BAF0[], D_8009BAF4[], D_8009BAF8[];
extern u8 D_8009BAFC[], D_8009BB00[], D_8009BB08[], D_8009BB18[], D_8009BB1C[], D_8009BB20[];
extern u8 D_8009BB24[], D_8009BB2C[], D_8009BB30[], D_8009BB34[], D_8009BB38[], D_8009BB3C[];
extern u8 D_8009BB44[], D_8009BB58[], D_8009BB5C[], D_8009BB60[], D_8009BB64[], D_8009BB68[];
extern u8 D_8009BB6C[], D_8009BB70[], D_8009BB74[], D_8009BB78[], D_8009BB7C[], D_8009BB80[];
extern u8 D_8009BB84[], D_8009BB88[], D_8009BB90[], D_8009BBA4[], D_8009BBAC[], D_8009BBB8[];
extern u8 D_8009BBBC[], D_8009BBC0[], D_8009BBC4[], D_8009BBCC[], D_8009BBD4[], D_8009BBDC[];
extern u8 D_8009BBE8[], D_8009BBEC[];

/*
 * This unit's complete .data section, 0x80086BA0-0x80086C5C plus
 * end-of-object padding to 0x80086C60, in address order.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Frame sequences, indexed by animation sequence (func_1507F454) and target group. */
u8 *D_80086BA0[] = {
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
void *D_80086C24[] = {
    D_8009BBA4, D_8009BBAC, D_8009BBB8, D_8009BBBC,
    D_8009BBC0, D_8009BBC4, D_8009BBDC, D_8009BBE8,
    D_8009BBEC, D_8009BBCC, D_8009BBD4,
};
GameAC030TargetGroups D_80086C50 = { { 21, 22, 23 } };

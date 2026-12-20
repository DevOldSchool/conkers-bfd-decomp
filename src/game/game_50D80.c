#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_50D80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150242F8
 * - func_1502460C
 * - func_150265CC
 * - func_15029BB8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_150238D0(void) {

}
typedef struct {
    f32 x, y, z;
    u8 unk_0C[0x2C];
    f32 unk_38;
    u8 unk_3C[8];
} Game50D80DispatchState;
typedef struct Game50D80Fade {
    u8 owner, index, enabled, pad3;
    u16 remaining, total, fadeIn, fadeOut, level;
    u8 event;
} Game50D80Fade;
typedef struct Game50D80FadeOwner {
    u16 pad0;
    s16 x, y, z;
    u8 pad8[8];
    u32 flags;
    u8 pad14[4];
    Game50D80Fade *fade;
} Game50D80FadeOwner;
void func_10004074(s32);
extern s32 D_800BE9E4, D_800C35B0[], D_800C3640[];
extern u8 D_800C35E8[], D_800C3C88, D_800C3C89;
extern Game50D80DispatchState *D_800C3958[];

s32 func_150238D8(Game50D80FadeOwner *arg0, s32 arg1, u32 *arg2,
    s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    Game50D80Fade *fade;
    s32 ramp;
    s32 in;
    s32 total;

    fade = arg0->fade;
    if ((fade->enabled != 0 && D_800C35B0[fade->owner] >= D_800C3640[fade->owner]) ||
        (arg0->flags & 0x80)) {
        *arg2 = 0;
        *arg6 = 0;
        func_10004074((s32)fade);
        return 1;
    }
    if (fade->event == D_800C35E8[fade->owner]) {
        if (D_800C3958[fade->owner] != 0) {
            arg0->x = D_800C3958[fade->owner][fade->index].x;
            arg0->y = D_800C3958[fade->owner][fade->index].y +
                      D_800C3958[fade->owner][fade->index].unk_38;
            arg0->z = D_800C3958[fade->owner][fade->index].z;
        }
    }
    if (fade->remaining != 0xFFFF) {
        if (D_800BE9E4 < fade->remaining) {
            fade->remaining -= D_800BE9E4;
        } else {
            *arg2 = 0;
            *arg6 = 0;
            func_10004074((s32)fade);
            return 1;
        }
    }
    *arg2 = fade->level;
    ramp = fade->fadeOut;
    if (fade->remaining < ramp) {
        if (fade->remaining != 0) {
            *arg2 = *arg2 * (u32)fade->remaining / ramp;
        }
    } else if (fade->fadeIn != 0) {
        total = fade->total;
        in = fade->fadeIn;
        if (total - in < fade->remaining) {
            *arg2 = *arg2 * (total - fade->remaining) / in;
        }
    }
    if (fade->remaining != 0xFFFF && D_800C3C88 != 0) {
        *arg2 = *arg2 * D_800C3C89 / 30U;
        if (D_800BE9E4 >= D_800C3C89) {
            *arg2 = 0;
            *arg6 = 0;
            func_10004074((s32)fade);
            return 1;
        }
    }
    return 0;
}

typedef struct {
    s8 kind;
    u8 step;
    s16 value;
    s8 field4;
    s8 field5;
    u8 pad6[2];
} Game50D80Record;

extern u16 *D_800C35D8[];
extern s32 D_800C3640[];
extern u8 D_800C3688[];

s32 func_15023BB0(u32 arg0, s32 arg1, s32 arg2, void **arg3, s32 arg4, s32 arg5,
                  s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    Game50D80Record **slot;
    Game50D80Record *record;
    s32 offset;
    s32 time;
    u32 count;

    slot = (Game50D80Record **)(D_800C3688 + arg10 * 0x78 + arg2 * 4);
    if (*slot != NULL) {
        time = (*slot)->value;
        record = *slot + 4;
        offset = (u8 *)record - (u8 *)*slot;
        count = D_800C35D8[arg10][arg2];
        while ((u32)(offset >> 3) < count) {
            if (record->step == 0 && record->kind == 0) {
                time = record->value;
            } else {
                if ((arg0 < (u32)record) && (arg1 == record->kind) &&
                    ((arg4 == 0) || ((arg4 == 1) && (arg5 == record->value))) &&
                    ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->field4))) &&
                    ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field5)))) {
                    *arg3 = record;
                    return time;
                }
                while (record->step == 0) {
                    if (record->kind == 0) {
                        time = record->value;
                        break;
                    }
                    offset += 8;
                    record++;
                    if ((u32)(offset >> 3) >= count) {
                        break;
                    }
                    if ((arg0 < (u32)record) && (arg1 == record->kind) &&
                        ((arg4 == 0) || ((arg4 == 1) && (arg5 == record->value))) &&
                        ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->field4))) &&
                        ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field5)))) {
                        *arg3 = record;
                        return time;
                    }
                }
                time += record->step;
            }
            offset += 8;
            record++;
        }
    }
    *arg3 = NULL;
    return D_800C3640[arg10];
}

void func_15023DE0(void **arg0, void **arg1, s32 *arg2, s32 *arg3,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10, s32 arg11) {
    Game50D80Record **slot;
    Game50D80Record *record;
    s32 offset;
    s32 time;
    u32 count;

    if (arg0 != NULL) {
        *arg0 = NULL;
    }
    *arg1 = NULL;
    if (arg2 != NULL) {
        *arg2 = 0;
    }
    *arg3 = D_800C3640[arg11];
    slot = (Game50D80Record **)(D_800C3688 + arg11 * 0x78 + arg4 * 4);
    if (*slot == NULL) {
        return;
    }
    record = *slot + 4;
    offset = (u8 *)record - (u8 *)*slot;
    count = D_800C35D8[arg11][arg4];
    time = (*slot)->value;
    while ((u32)(offset >> 3) < count) {
        if (record->step == 0 && record->kind == 0) {
            time = record->value;
        } else {
            if ((arg10 >= time) && (arg5 == record->kind) &&
                ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->value))) &&
                ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                if (arg0 != NULL) {
                    *arg0 = record;
                }
                if (arg2 != NULL) {
                    *arg2 = time;
                }
            }
            if ((arg10 < time) && (arg5 == record->kind) &&
                ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->value))) &&
                ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                *arg1 = record;
                *arg3 = time;
                return;
            }
            offset = (u8 *)record - (u8 *)*slot;
            count = D_800C35D8[arg11][arg4];
            while (record->step == 0) {
                if (record->kind == 0) {
                    time = record->value;
                    break;
                }
                offset += 8;
                record++;
                if ((u32)(offset >> 3) >= count) {
                    break;
                }
                if ((D_800C35B0[arg11] >= time) && (arg5 == record->kind) &&
                    ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->value))) &&
                    ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                    if (arg0 != NULL) {
                        *arg0 = record;
                    }
                    if (arg2 != NULL) {
                        *arg2 = time;
                    }
                    offset = (u8 *)record - (u8 *)*slot;
                    count = D_800C35D8[arg11][arg4];
                } else if ((D_800C35B0[arg11] < time) && (arg5 == record->kind) &&
                    ((arg6 == 0) || ((arg6 == 1) && (arg7 == record->value))) &&
                    ((arg8 == 0) || ((arg8 == 1) && (arg9 == record->field4)))) {
                    *arg1 = record;
                    *arg3 = time;
                    return;
                }
            }
            time += record->step;
        }
        offset += 8;
        record++;
    }
}

void func_1502A8A0(void *, s32, s32, s32, s32);
extern s32 D_800C3D50;

void func_15024130(s32 arg0, s32 arg1) {
    s32 i;
    u8 *entry;

    for (i = 0; i < arg0; i++) {
        entry = (u8 *)D_800C3D50 + i * 0xC;
        func_1502A8A0(*(void **)entry, entry[8], *(u16 *)(entry + 0xA), *(s32 *)(entry + 4), arg1);
    }
}
extern u16 D_800C3C9A;

typedef struct Game50D80QueueEntry {
    s32 record;
    s32 time;
    u8 track;
    u8 unk_9;
    s16 offset;
} Game50D80QueueEntry;

void func_150241B4(Game50D80QueueEntry *queue, s32 *count, s32 record, s32 track, s32 offset, s32 time, s32 owner) {
    s32 i;
    s32 pos;

    if (*count >= D_800C3C9A) {
        func_15024130(*count, owner);
        *count = 0;
        return;
    }
    pos = *count;
    for (i = 0; i < *count; i++) {
        if (queue[i].time >= time) {
            pos = i;
            break;
        }
    }
    for (i = *count - 1; i >= pos; i--) {
        queue[i + 1] = queue[i];
    }
    queue[pos].record = record;
    queue[pos].track = track;
    queue[pos].offset = offset;
    queue[pos].time = time;
    *count += 1;
}
void func_15024130(s32, s32);
void func_150241B4(Game50D80QueueEntry *, s32 *, s32, s32, s32, s32, s32);
extern s32 D_800C35B8[];
extern u8 D_800C35C0[], D_800C35EA[], D_800C363A[], D_800C3C8C;
extern u8 D_800C3638;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150242F8 CURRENT (4995) */
void func_150242F8(s32 mode, s32 owner) {
    u8 *record;
    s32 time;
    s32 track;
    s32 queued;

    if (D_800C3C8C != 2 && D_800C35EA[owner] == 1 && D_800C3C9A != 0) {
        D_800C3638 = 0;
        queued = 0;
        for (track = 0; track < D_800C363A[owner]; track++) {
            if (*(u8 **)(D_800C3688 + owner * 0x78 + track * 4) != NULL &&
                D_800C35B8[owner] != D_800C35B0[owner]) {
                record = *(u8 **)(D_800C3688 + owner * 0x78 + track * 4) + 0x20;
                time = ((Game50D80Record *)*(u8 **)(D_800C3688 + owner * 0x78 + track * 4))->value;
                while ((u32)(((s32)(record - *(u8 **)(D_800C3688 + owner * 0x78 + track * 4)) >> 3)) < D_800C35D8[owner][track]) {
                    if (((Game50D80Record *)record)->step == 0 && ((Game50D80Record *)record)->kind == 0) {
                        time = ((Game50D80Record *)record)->value;
                    } else {
                        if (D_800C35B0[owner] >= time && D_800C35B8[owner] < time) {
                            while (1) {
                                if ((u32)(((s32)(record - *(u8 **)(D_800C3688 + owner * 0x78 + track * 4)) >> 3)) >= D_800C35D8[owner][track]) break;
                                if ((mode == 0 && ((Game50D80Record *)record)->kind != 0x11) || (mode == 1 && ((Game50D80Record *)record)->kind == 0x11)) {
                                    func_150241B4((Game50D80QueueEntry *)D_800C3D50, &queued, (s32)record, track,
                                        ((s32)(record - *(u8 **)(D_800C3688 + owner * 0x78 + track * 4)) >> 3), time, owner);
                                }
                                if (((Game50D80Record *)record)->step != 0 || (((Game50D80Record *)record)->step == 0 && ((Game50D80Record *)record)->kind == 0)) break;
                                record += 8;
                            }
                        }
                        if (D_800C35B0[owner] < time) break;
                        while (((Game50D80Record *)record)->step == 0) {
                            if (((Game50D80Record *)record)->kind == 0) {
                                time = ((Game50D80Record *)record)->value;
                                break;
                            }
                            record += 8;
                            if ((u32)(((s32)(record - *(u8 **)(D_800C3688 + owner * 0x78 + track * 4)) >> 3)) >= D_800C35D8[owner][track]) break;
                        }
                        time += ((Game50D80Record *)record)->step;
                    }
                    record += 8;
                }
            }
        }
        func_15024130(queued, owner);
        D_800C3638 = 1;
        if (mode == 0) D_800C35C0[owner] = 1;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150242F8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_150242F8.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_1502460C.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_150265CC.s")
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_15029BB8.s")
typedef struct {
    u16 kind;
    u8 index;
    u8 pad3[5];
} Game50D80DispatchEntry;


extern u8 D_800C35E8[];
extern Game50D80DispatchEntry *D_800C35F0[];
extern Game50D80DispatchState *D_800C3958[];
extern u8 D_800C3C88;
void *func_15083E90(u8);
s32 func_1502460C(void *, s32, s32, s32, s32, void *, void *, void *, s32);
s32 func_150265CC(void *, s32, s32, s32, s32, void *, void *, void *, s32);
s32 func_15029BB8(void *, s32, s32, s32, s32, void *, void *, void *, s32, s32);

void func_1502A8A0(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *actor;
    void *object;
    void *state;
    Game50D80DispatchEntry *entry;
    s32 flag;

    actor = 0;
    object = 0;
    flag = D_800C35E8[arg4];
    entry = &D_800C35F0[arg4][arg1];
    state = 0;
    if (entry->kind == 2) {
        actor = func_15083E90(entry->index);
        if (actor == 0) {
            return;
        }
        state = (u8 *)actor + 0x14;
    } else if (entry->kind == 3) {
        object = func_151149AC(entry->index);
        if (object == 0) {
            return;
        }
    }
    if (state == 0) {
        state = &D_800C3958[arg4][arg1];
    }
    if (D_800C3C88 != 2) {
        if (func_1502460C(arg0, arg1, arg2, arg3, arg4, actor, object, state, flag) != 0) {
            return;
        }
        if (func_150265CC(arg0, arg1, arg2, arg3, arg4, actor, object, state, flag) != 0) {
            return;
        }
        if (func_15029BB8(arg0, arg1, arg2, arg3, arg4, actor, object, state, flag, 0) != 0) {
            return;
        }
    } else {
        if (func_1502460C(arg0, arg1, arg2, arg3, arg4, actor, object, state, flag) != 0) {
            return;
        }
        func_15029BB8(arg0, arg1, arg2, arg3, arg4, actor, object, state, flag, 1);
    }
}

/*
 * This unit's .data section from 0x80084110 to 0x8008415A plus end-of-object padding to
 * 0x80084160 (one end fixed): the two RGB colours func_15029BB8 (and game_49D30) pick
 * by index, and the aggregates func_1502460C and func_150265CC copy whole into their
 * frames; those are file-scope definitions until the two functions are matched.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80084110[6] = { 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF };
u8 D_80084118[9] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xA0, 0x3C, 0x3C, 0x3C };
u8 D_80084124[6] = { 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00 };
s32 D_8008412C[4] = { 13, 14, 15, 16 };
u8 D_8008413C[9] = { 0xFF, 0x00, 0x00, 0x00, 0x35, 0x46, 0xFF, 0xFF, 0xFF };
u8 D_80084148[18] = {
    0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0xAB, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_50D80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1502460C
 * - func_150265CC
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
    s16 unk_6;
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

void func_150242F8(s32 mode, s32 owner) {
    Game50D80Record *record;
    s32 time;
    s32 track;
    s32 queued;

    if (D_800C3C8C == 2 || D_800C35EA[owner] != 1 || D_800C3C9A == 0) {
        return;
    }
    D_800C3638 = 0;
    queued = 0;
    for (track = 0; track < D_800C363A[owner]; track++) {
        if (*(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4) == NULL) {
            continue;
        }
        if (D_800C35B8[owner] != D_800C35B0[owner]) {
            record = *(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4) + 4;
            time = (*(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4))->value;
            while ((u32)(record - *(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4)) < D_800C35D8[owner][track]) {
                if (record->step == 0 && record->kind == 0) {
                    time = record->value;
                } else {
                    if (D_800C35B0[owner] >= time && D_800C35B8[owner] < time) {
                        while (1) {
                            if ((u32)(record - *(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4)) >= D_800C35D8[owner][track]) {
                                break;
                            }
                            if ((mode == 0 && record->kind != 0x11) || (mode == 1 && record->kind == 0x11)) {
                                // RULE-EXCEPTION: cast, the argument is the unsigned index the compare at 0x1502445C keeps in $v0 (sw $v0,0x10($sp) at 0x150244B0); without the cast it scores 1880
                                func_150241B4((Game50D80QueueEntry *)D_800C3D50, &queued, (s32)record, track,
                                              (u32)(record - *(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4)), time, owner);
                            }
                            if (record->step != 0 || (record->step == 0 && record->kind == 0)) {
                                break;
                            } else {
                                record++;
                            }
                        }
                    }
                    if (D_800C35B0[owner] < time) {
                        break;
                    }
                    while (record->step == 0) {
                        if (record->kind == 0) {
                            time = record->value;
                            break;
                        }
                        record++;
                        if ((u32)(record - *(Game50D80Record **)(D_800C3688 + owner * 0x78 + track * 4)) >= D_800C35D8[owner][track]) {
                            break;
                        }
                    }
                    time += record->step;
                }
                record++;
            }
        }
    }
    func_15024130(queued, owner);
    D_800C3638 = 1;
    if (mode == 0) {
        D_800C35C0[owner] = 1;
    }
}
typedef struct {
    u16 kind;
    u8 index;
    u8 pad3[5];
} Game50D80DispatchEntry;
extern Game50D80DispatchEntry *D_800C35F0[];
void func_1501C730(s32, s32, s32, s32, s32);
s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
void * func_1503195C(void *, s32, s32);
s32 func_15053430(u8 *);
void func_1505959C(void *, s32, void *);
void func_15060F28(u8 *, s32);
void func_15073F1C(void);
s32 func_15083568(s32, s32, f32, s32);
void func_150836CC(void *, s32);
void func_15093818(s32);
void func_150B648C(u8);
void func_150B7220(s32, s32, s32, s32);
void func_150C5C74(void *);
void func_150C5C9C(void *);
void func_150C851C(s32);
void func_150E0300(void);
void func_150F5340(void);
void func_150F5420(s32, s32, s32, s32);
void func_150FAA40(u8, s32);
void func_150FAD28(void);
void func_1510A930(s32, s32, s32);
void func_1510B458(s32, f32, f32);
void func_15147D64(s32, u8);
s32 func_1514D3B0(void *, s16, s32, s32);
void func_151645C4(u8);
void func_15169040(s32, u8);
void * func_1516D378(void *);
void * func_1516D3C4(void *);
void func_1517F488(s32, s32, s32, s32, s32, s32);
void func_1517F720(s32, s32, s32, s32, s32);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
u8 * func_1519003C(u8 *, s32 *);
void func_15190518(void *);
void func_15191B8C(void *, u8);
s32 func_1519D030(void *, s32, s16, u8, u8, s32);
void func_151A9390(u8, u8, void *, f32 *, f32, f32, s16, u8, s32);
void func_151C970C(s32, void *);
void func_151C9DE8(s32, u8, s8, u8, s32);
void func_151C9ED4(void *);
void func_151CD35C(s32);
void func_151CD394(s32);
void func_151DE7D4(void);
void func_151E53E8(s32);

s32 func_10011FB0(s8, s8, s32, s32);    /* extern */
s32 func_15023440(void *, s8, s32);         /* extern */
void *func_150234A4(s32, s32, s32);         /* extern */
s32 func_15052F9C(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
s32 func_1507E7E4(void *, s32, s32, s32, s32); /* extern */
s32 func_1507EB4C(void *, s16);                 /* extern */
s32 func_1516A7B0(s32, s32, s32, s32, void *, s32); /* extern */
s32 func_1518D1C0(void *, s16, s16, s32, s32, s32, s32 *); /* extern */
s32 func_151BE850(f32 *, s32, s32, s32, s32, s32, s32); /* extern */
extern s32 D_80041FDC;
extern u8 D_80084118[];
extern u8 D_80084124[];
extern s32 D_8008412C[4];
extern u8 D_8008413C[];
extern s32 D_80090214[];
extern u8 D_80096A20[];
extern u8 D_80096A30[];
extern f32 D_80096BE0;
extern void *D_800B0DF0;
extern s32 D_800BE9E8;
extern s8 D_800BE9ED;
extern s32 D_800BE9F0;
extern s8 D_800BEA0C;
extern u8 D_800BEAAB;
extern s8 D_800C35C2;
extern s8 D_800C35C3;
extern u8 **D_800C35E0[];
extern u8 D_800C35F8;
extern f32 D_800C364C;
extern f32 D_800C3650;
extern s8 D_800C3654[];
extern s8 D_800C3656[];
extern s8 D_800C3658[];
extern s8 D_800C365A[];
extern s8 D_800C365C[];
extern s8 D_800C365E[];
extern s8 D_800C3660[];
extern s8 D_800C3662;
extern f32 D_800C3674;
extern f32 D_800C3678;
extern s32 D_800C367C;
extern s8 D_800C3680;
extern s8 D_800C3681;
extern s8 D_800C3682;
extern s8 D_800C3683;
extern s8 D_800C3C8B;
extern s8 D_800C3C8D;
extern s8 D_800C3C9D;
extern s16 D_800C3C9E;
extern u8 D_800C3E78;
extern u8 D_800CC2D0[];
extern void *D_800D154C;
extern s8 D_800D18D0;
extern s32 D_800D2450;
extern s32 D_800D3098;
extern s8 D_800D9890;
extern f32 D_800D9B1C;
extern f32 D_800D9B20;
extern s8 D_800DBEAC;
extern void *D_800DBFF0;
extern s8 D_800DBFF4;
extern s16 D_800DDE08;
extern s16 D_800DDE10;
extern u8 *D_800DDE18;
extern s8 D_800DDE40;
extern u8 *D_800DDE44;
extern u8 *D_800DDE48;
extern u8 *D_800DDE4C;
extern s8 D_800E0BF4;

typedef struct Game50D80DispatchView {
    u8 pad0[0x10];
    s32 field_10;
    u8 pad14[0x10];
    f32 field_24;
    f32 field_28;
} Game50D80DispatchView;

typedef struct Game50D80PlayerState {
    u8 pad0[0x18];
    s16 field_18;
    u8 pad1A[0xD];
    s8 field_27;
    u8 pad28[0x26];
    s8 field_4E;
} Game50D80PlayerState;

typedef struct Game50D80Marker {
    u8 pad0[0x73];
    u8 field_73;
} Game50D80Marker;

typedef struct Game50D80Sprite {
    u8 pad0[0x18];
    s16 field_18;
    s16 field_1A;
} Game50D80Sprite;

typedef struct Game50D80Anim {
    u8 pad0[6];
    s16 field_6;
} Game50D80Anim;

extern Game50D80Anim *D_800D1C90[];

typedef struct Game50D80Command {
    s8 field_0;
    u8 pad1[0x1];
    s16 field_2;
    s8 field_4;
    s8 field_5;
    union {
        s16 value;
        struct {
            u8 high;
            u8 low;
        } bytes;
    } field_6;
} Game50D80Command;

typedef struct Game50D80Actor {
    u8 pad0[0x4];
    u8 field_4;
    s8 field_5;
    u8 pad6[0x1A];
    f32 field_20;
    f32 field_24;
    u8 pad28[0x13];
    u8 field_3B;
    f32 field_3C;
    u8 pad40[0x1C];
    s32 field_5C;
    u8 pad60[0x5];
    s8 field_65;
    u8 pad66[0x2];
    s8 field_68[4];
    s8 field_6C[4];
    u8 pad70[0x24];
    s32 field_94;
    u8 pad98[0x4];
    s32 field_9C;
    u8 *field_A0;
    s8 field_A4;
    u8 field_A5;
    u8 field_A6;
    u8 field_A7;
    u8 padA8[0x1];
    s8 field_A9;
    u8 padAA[0x1E];
    f32 field_C8;
    s16 field_CC;
    u8 padCE[0x2A];
    s32 field_F8;
    u8 padFC[0x5];
    u8 field_101;
    u8 pad102[0x22];
    s8 field_124;
    u8 pad125[0xF];
    s8 field_134;
    s8 field_135;
    u8 pad136[0x6];
    s8 field_13C;
    u8 pad13D[0x8C];
    s8 field_1C9;
    u8 pad1CA[0x35];
    s8 field_1FF;
    u8 pad200[0x1];
    s8 field_201;
    u8 pad202[0x4];
    s8 field_206;
    u8 pad207[0x1];
    s8 field_208;
    u8 pad209[0xDB];
    s32 field_2E4[3];
    u8 pad2F0[0x2C];
    Game50D80PlayerState *field_31C;
} Game50D80Actor;

typedef struct Game50D80Target {
    u8 pad0[0x6E];
    s8 field_6E;
    u8 pad6F[0xD];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
} Game50D80Target;

typedef struct Game50D80Element {
    u8 pad0[0x4];
    s32 field_4;
    u8 *field_8;
    s8 field_C;
    u8 padD[0xF];
    u8 *field_1C;
    u8 *field_20;
    u8 *field_24;
    s16 field_28;
    s16 field_2A;
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    s8 field_2F;
    u8 pad30[0x4];
    void *field_34;
} Game50D80Element;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1502460C CURRENT (53664) */
s32 func_1502460C(Game50D80Command *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, Game50D80Actor *arg5, Game50D80Target *arg6, void *arg7, s32 arg8) {
    Game50D80Element *sp150;
    u8 sp140[9];
    void *sp138;
    void *sp12C;
    u8 sp11C[6];
    f32 sp10C;
    f32 sp108;
    f32 sp104;
    f32 sp100;
    f32 spFC;
    f32 spF8;
    u8 spF7;
    s32 spE4[3];
    u8 spE0;
    void *spDC;
    s32 spD4;
    void *spCC;
    u8 spB8[16];
    u8 spB0;
    void *spAC;
    void *sp98;
    void *sp90;
    void *sp88;
    u8 sp78[9];
    void *sp70;
    void *sp68;
    s16 var_a2;
    s16 var_a2_2;
    s16 var_a3;
    s16 var_v0_2;
    s16 var_v1_2;
    s32 temp_a1;
    s32 temp_a1_3;
    s32 temp_s0_3;
    s32 var_v0_8;
    s32 amount;
    s32 code;
    s32 flag;
    s32 kind;
    s32 preset;
    u8 preset2;
    Game50D80Element *ptr;
    u8 **ptr2;
    u8 *ptr3;
    Game50D80DispatchState **ptr4;
    void *ptr5;
    Game50D80DispatchState *ptr6;
    Game50D80PlayerState *ptr7;
    Game50D80Anim *ptr8;
    Game50D80Element *result;
    void *result2;
    Game50D80Sprite *result3;
    Game50D80Marker *result4;
    u8 *result5;
    s32 result6;
    s32 result7;
    s32 slot;
    s32 value;
    s32 value2;
    s8 value3;
    u8 value4;

    if ((D_800E0BF4 != 0) && ((temp_a1 = arg0->field_0, (temp_a1 == 7)) || (temp_a1 == 0xE) || (temp_a1 == 0xF) || (temp_a1 == 0x10) || (temp_a1 == 0x12))) {
        (*(s32 *)((u8 *)(&sp140) + 0)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_80084118)) + 0));
        (*(s32 *)((u8 *)(&sp140) + 4)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_80084118)) + 4));
        (*(u8 *)((u8 *)(&sp140) + 8)) = (u8) (*(u8 *)((u8 *)(((u8 *) D_80084118)) + 8));
        kind = arg0->field_0;
        if (!(((kind == 7) && (D_800BEAAB != 0)) || ((kind == 0xE) && (D_800BEAAB != 4)) || ((kind == 0xF) && (D_800BEAAB != 2)) || ((kind == 0x10) && (D_800BEAAB != 3)) || ((kind == 0x12) && (D_800BEAAB != 1)))) {
            preset = 0;
            if (arg0->field_4 == 0) {
                preset = 1;
            }
            result = func_150234A4(arg1, preset, 1);
            ptr = result;
            if (result != NULL) {
                flag = arg0->field_4;
                if (flag == 0) {
                    if ((*(u8 *)((u8 *)(result) + 0xC)) != 0) {
                        sp150 = result;
                        func_1516D2E0(result->field_34);
                        ptr = sp150;
                    }
                    ptr2 = &D_800C35E0[arg4][arg0->field_2];
                    ptr3 = *ptr2;
                    value = *ptr3;
                    if (value == 0xBE) {
                        ptr->field_4 = 0x8013;
                        ptr3 += 1;
                    } else if (value == 0xBF) {
                        ptr->field_4 = 0x8019;
                        ptr3 += 1;
                    } else {
                        ptr->field_4 = 0x8011;
                    }
                    ptr->field_8 = ptr3;
                    ptr->field_2A = 0x64;
                    ptr->field_C = 1;
                    ptr->field_28 = 0;
                    ptr4 = &D_800C3958[arg4];
                    ptr->field_1C = (*ptr4)[arg1].unk_0C;
                    ptr->field_2F = 1;
                    ptr->field_20 = &(*ptr4)[arg1].unk_0C[4];
                    ptr->field_24 = &(*ptr4)[arg1].unk_0C[8];
                    ptr->field_2C = (u8) (*(u8 *)((u8 *)(((u8 *) &sp140 + (arg0->field_5 * 3))) + 0));
                    ptr->field_2D = (u8) (*(u8 *)((u8 *)(((u8 *) &sp140 + (arg0->field_5 * 3))) + 1));
                    ptr->field_2E = (u8) (*(u8 *)((u8 *)(((u8 *) &sp140 + (arg0->field_5 * 3))) + 2));
                    if (arg0->field_5 == 2) {
                        ptr->field_4 = (s32) (ptr->field_4 | 0x40000);
                    }
                    sp150 = ptr;
                    (*(s32 *)((u8 *)(sp150) + 0x34)) = func_1516A7B0(0, 0, 0, 0, (u8 *) ptr + 4, arg8);
                } else if (flag == 1) {
                    func_15023440(ptr, arg0->field_5, 1);
                } else {
                    if (arg0->field_5 == 0) {
                        sp150 = ptr;
                        result2 = func_1516D378(ptr->field_34);
                    } else {
                        sp150 = ptr;
                        result2 = func_1516D3C4(ptr->field_34);
                    }
                    sp150->field_34 = result2;
                    amount = arg0->field_6.value;
                    value = amount - 1;
                    if (amount != 0) {
                        ptr5 = (u8 *) &sp140 + (value * 3);
                        sp150->field_2C = (u8) (*(u8 *)((u8 *)(ptr5) + 0));
                        sp150->field_2D = (u8) (*(u8 *)((u8 *)(ptr5) + 1));
                        sp150->field_2E = (u8) (*(u8 *)((u8 *)(ptr5) + 2));
                        if (value == 2) {
                            sp150->field_4 = (s32) (sp150->field_4 | 0x40000);
                        } else {
                            sp150->field_4 = (s32) (sp150->field_4 & 0xFFFBFFFF);
                        }
                    }
                }
            }
        }
    } else {
        temp_a1_3 = arg0->field_0;
        if (temp_a1_3 == 0xC) {
            code = arg0->field_2;
            if (code != 0) {
                if (arg0->field_6.value != 0) {
                    func_1507EB4C(arg5, code);
                } else {
                    if (arg0->field_5 != 0) {
                        preset = 0xFFFF;
                    } else {
                        preset = func_15023BB0((u32) arg0, (s32) temp_a1_3, arg1, &sp138, 0, 0, 0, 0, 0, 0, arg4) - arg3;
                    }
                    func_1507E7E4(arg5, arg0->field_2 & 0xFF, 3, preset & 0xFFFF, (s32) arg0->field_4);
                }
            }
        } else if (temp_a1_3 == 0xD) {
            if (arg5 != NULL) {
                flag = arg0->field_4;
                if (flag == 0) {
                    func_15083568((s32) arg5, arg0->field_2 + 1, 1.0f, 0);
                } else if (flag == 1) {
                    func_150836CC(arg5, arg0->field_2 + 1);
                } else {
                    result3 = func_1503195C(arg5, arg0->field_2 + 1, 0);
                    if (result3 != NULL) {
                        flag = arg0->field_4;
                        if (flag == 2) {
                            result3->field_18 = (s16) D_80090214[arg0->field_5];
                        } else if (flag == 3) {
                            result3->field_1A = (s16) D_80090214[arg0->field_5];
                        }
                    }
                }
            }
        } else if (temp_a1_3 == 4) {
            if (arg5 != NULL) {
                value = (s32) (func_15023BB0((u32) arg0, (s32) temp_a1_3, arg1, &sp12C, 0, 0, 0, 0, 0, 0, arg4) - arg3) / 2;
                value2 = value;
                if (value >= 0x100) {
                    value2 = 0xFF;
                } else if (value == 0) {
                    value2 = 1;
                }
                if (arg0->field_4 == 0) {
                    arg5->field_135 = (s8) value2;
                    arg5->field_134 = (s8) arg0->field_2;
                }
            }
        } else if (temp_a1_3 == 3) {
            code = arg0->field_2;
            if ((code < (s32) D_800C363A[arg4]) && (D_800C35F0[arg4][code].kind == 1) &&
                (code != D_800C35F8)) {
                D_800C35F8 = (u8) code;
                D_800DBFF4 = 4;
                (*(s32 *)((u8 *)(D_800DBFF0) + 0x5F0)) = (s32) ((*(s32 *)((u8 *)(D_800DBFF0) + 0x5F0)) | 4);
            }
        } else if (temp_a1_3 == 9) {
            if (arg5 != NULL) {
                arg5->field_6C[arg0->field_4] = (s8) (arg0->field_2 + 0xA);
            }
        } else if (temp_a1_3 == 1) {
            if (arg5 != NULL) {
                var_v0_2 = arg0->field_2;
                if (var_v0_2 == 0) {
                    var_v0_2 = 0xFF;
                }
                arg5->field_1C9 = (s8) var_v0_2;
            }
        } else if (temp_a1_3 == 5) {
            temp_s0_3 = arg0->field_2;
            if (temp_s0_3 == 0x3B) {
                if (arg0->field_4 == 0) {
                    D_800DDE18 = &D_800C3958[arg4][arg1].unk_0C[0x1C];
                } else {
                    D_800DDE18 = NULL;
                }
            } else if (temp_s0_3 == 8) {
                D_800C3656[arg4] = arg0->field_4 == 0;
            } else if (temp_s0_3 == 9) {
                D_800C3658[arg4] = arg0->field_4 == 0;
            } else if (temp_s0_3 == 0xD) {
                D_800C3654[arg4] = arg0->field_4 == 0;
            } else if (temp_s0_3 == 0x12) {
                D_800C365A[arg4] = arg0->field_4 == 0;
            } else if (temp_s0_3 == 0x13) {
                D_800C365C[arg4] = arg0->field_4;
            } else if (temp_s0_3 == 0x15) {
                D_800C365E[arg4] = arg0->field_4 == 0;
            } else if (temp_s0_3 == 0x14) {
                if (arg5 != NULL) {
                    if (arg0->field_4 == 0) {
                        func_15053430((u8 *) arg5);
                    } else {
                        func_15060F28((u8 *) arg5, 0);
                    }
                }
            } else if (temp_s0_3 == 0x41) {
                (*(s32 *)((u8 *)(&sp11C) + 0)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_80084124)) + 0));
                (*(u16 *)((u8 *)(&sp11C) + 4)) = (u16) (*(u16 *)((u8 *)(((u8 *) D_80084124)) + 4));
                if (arg5 != NULL) {
                    if (arg0->field_4 == 0) {
                        arg5->field_A5 = (u8) (*(u8 *)((u8 *)(((u8 *) &sp11C + (arg0->field_5 * 3))) + 0));
                        arg5->field_A6 = (u8) (*(u8 *)((u8 *)(((u8 *) &sp11C + (arg0->field_5 * 3))) + 1));
                        arg5->field_A4 = 1;
                        arg5->field_A7 = (u8) (*(u8 *)((u8 *)(((u8 *) &sp11C + (arg0->field_5 * 3))) + 2));
                        arg5->field_A0 = &D_800C3958[arg4][arg1].unk_0C[0x24];
                    } else {
                        arg5->field_A4 = 0;
                        arg5->field_A0 = NULL;
                    }
                }
            } else if (temp_s0_3 == 0x44) {
                var_a2 = 0;
                preset = 1;
                if (arg0->field_5 != 0) {
                    var_a2 = arg0->field_6.value;
                    preset = 2;
                }
                func_1501C730(preset, (s32) arg0->field_4, (s32) var_a2, 0, 0);
            } else if (temp_s0_3 == 0x17) {
                if (arg5 != NULL) {
                    value3 = arg0->field_4 == 0;
                    value = value3 & 0xFF;
                    arg5->field_1FF = value3;
                    if (value != 0) {
                        arg5->field_1FF = (s8) (value + arg0->field_5);
                    }
                    if (arg0->field_4 == 0) {
                        arg5->field_201 = (s8) arg0->field_6.value;
                    }
                }
            } else if (temp_s0_3 == 0x16) {
                if (arg5 != NULL) {
                    value3 = arg0->field_4 == 0;
                    value = value3 & 0xFF;
                    arg5->field_206 = value3;
                    if (value != 0) {
                        arg5->field_206 = (s8) (value + arg0->field_5);
                    }
                    if (arg0->field_4 == 0) {
                        arg5->field_208 = (s8) arg0->field_6.value;
                    }
                }
            } else if (temp_s0_3 != 0x18) {
                if (temp_s0_3 == 0x1D) {
                    if ((D_800C35F0[arg4][arg1].kind == 3) && (arg6 != NULL)) {
                        if (arg0->field_4 == 0) {
                            arg6->field_6E = 1;
                        } else {
                            arg6->field_6E = 0;
                        }
                    }
                } else if (temp_s0_3 == 0x1E) {
                    D_800C35C2 = arg0->field_4 + 1;
                    D_800C35C3 = (s8) D_800BE9F0;
                } else if (temp_s0_3 == 3) {
                    result4 = func_151149AC(arg0->field_6.bytes.low);
                    if (result4 != NULL) {
                        value4 = result4->field_73 & ~3;
                        result4->field_73 = value4;
                        if (arg0->field_5 == 0) {
                            result4->field_73 = (u8) (value4 | 2);
                        } else {
                            result4->field_73 = (u8) (result4->field_73 | 1);
                        }
                    }
                } else if (temp_s0_3 == 0x6C) {
                    flag = (u8) arg0->field_4;
                    switch (flag) {                  /* switch 1 */
                    case 0:                             /* switch 1 */
                        ptr6 = &D_800C3958[arg4][arg1];
                        sp104 = ptr6->x;
                        sp108 = ptr6->y;
                        sp10C = ptr6->z;
                        func_151BE850(&sp104, ((Game50D80DispatchView *)ptr6)->field_10, 1, 0, 2, 0xFF, 1);
                        break;
                    case 1:                             /* switch 1 */
                        ptr6 = &D_800C3958[arg4][arg1];
                        spF8 = ptr6->x;
                        spFC = ptr6->y;
                        sp100 = ptr6->z;
                        func_151A9390(5U, 1U, NULL, &spF8, D_80096BE0, 100.0f, -1, (u8) arg8, 1);
                        break;
                    case 2:                             /* switch 1 */
                        preset = 0x2C;
                        if (arg0->field_5 != 0) {
                            preset = 0x2B;
                        }
                        func_151494E0(NULL, preset & 0xFF);
                        break;
                    case 3:                             /* switch 1 */
                        if (arg0->field_5 != 0) {
                            func_1515F170(1, 0U);
                            func_1515F170(2, 1U);
                        } else {
                            func_1515F170(1, 1U);
                            func_1515F170(2, 0U);
                        }
                        break;
                    case 4:                             /* switch 1 */
                        func_151645C4((u8) arg0->field_5);
                        break;
                    case 5:                             /* switch 1 */
                        func_151616D0(0x28U, 0x17U, 0);
                        break;
                    case 6:                             /* switch 1 */
                        func_151CD35C((s32) arg0->field_5);
                        break;
                    case 7:                             /* switch 1 */
                        preset = 1;
                        if (arg0->field_5 != 0) {
                            preset = 0;
                        }
                        func_1515F170(3, preset & 0xFF);
                        break;
                    case 8:                             /* switch 1 */
                        func_150B648C((u8) arg0->field_5);
                        break;
                    case 9:                             /* switch 1 */
                        preset2 = 0;
                        (*(s32 *)((u8 *)(&spE4[0]) + 0)) = (*(s32 *)((u8 *)(((u8 *) D_80096A20)) + 0));
                        (*(s32 *)((u8 *)(&spE4[0]) + 4)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_80096A20)) + 4));
                        (*(s32 *)((u8 *)(&spE4[0]) + 8)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_80096A20)) + 8));
                        (*(s32 *)((u8 *)(&spE4[0]) + 0xC)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_80096A20)) + 0xC));
                        do {
                            spF7 = preset2;
                            func_151C970C(2, ((&spE4[0])[preset2] * 0x34) + D_800D3098);
                            value = (preset2 + 1) & 0xFF;
                            preset2 = (u8) value;
                        } while (value < 4);
                        break;
                    case 10:                            /* switch 1 */
                        func_151C9DE8((s32) D_800DBFF0, 0U, (s8) arg1, (u8) arg8, 1);
                        break;
                    case 11:                            /* switch 1 */
                        func_151C9ED4(D_800DBFF0);
                        break;
                    case 12:                            /* switch 1 */
                        func_150E0300();
                        break;
                    case 13:                            /* switch 1 */
                        func_150FAD28();
                        break;
                    case 14:                            /* switch 1 */
                        func_150F5340();
                        break;
                    case 15:                            /* switch 1 */
                        func_150FAA40(0xFFU, 1);
                        break;
                    case 16:                            /* switch 1 */
                        func_15169040(0, 0x4EU);
                        break;
                    case 17:                            /* switch 1 */
                        func_15169040(0, 0x4FU);
                        break;
                    case 18:                            /* switch 1 */
                        func_151CD394((s32) arg0->field_5);
                        break;
                    case 19:                            /* switch 1 */
                        func_1515F170(0xB, 0U);
                        break;
                    case 20:                            /* switch 1 */
                        if (arg5 != NULL) {
                            func_15190518(arg5);
                            func_1518F45C(0, 0x49U);
                        }
                        break;
                    case 21:                            /* switch 1 */
                        preset = 0x56;
                        if (arg0->field_5 != 0) {
                            preset = 0x55;
                        }
                        func_151494E0(NULL, preset & 0xFF);
                        break;
                    case 22:                            /* switch 1 */
                        if (arg5 != NULL) {
                            func_151937F4(arg5, 0xFF, 1);
                        }
                        break;
                    case 23:                            /* switch 1 */
                        if (arg5 != NULL) {
                            spDC = arg5;
                            spE0 = arg5->field_3B;
                            func_15191B8C(&spDC, 0x50U);
                        }
                        break;
                    }
                } else if (temp_s0_3 == 0x6E) {
                    result5 = func_1519003C((u8 *) arg5, &spD4);
                    if (result5 != NULL) {
                        amount = arg0->field_6.value;
                        if (amount < spD4) {
                            func_1518F51C(arg5, result5[amount], -1, -1, -1, -1, 0U, 0, 0xFFU, 1);
                        }
                    }
                } else if (temp_s0_3 == 5) {
                    (*(s32 *)((u8 *)(&spB8) + 0)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_8008412C)) + 0));
                    (*(s32 *)((u8 *)(&spB8) + 4)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_8008412C)) + 4));
                    (*(s32 *)((u8 *)(&spB8) + 0xC)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_8008412C)) + 0xC));
                    (*(s32 *)((u8 *)(&spB8) + 8)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_8008412C)) + 8));
                    if (arg0->field_4 == 0) {
                        slot = arg0->field_5;
                        value3 = slot;
                        if (slot >= 4) {
                            value3 = 3;
                        }
                        var_v1_2 = func_15023BB0((u32) arg0, (s32) arg0->field_0, arg1, &spCC, 1, (s32) arg0->field_2, 0, 0, 1, (s32) slot, arg4) - arg3;
                        if (arg0->field_6.value != 0) {
                            var_v1_2 = 0x3E7;
                            preset2 = 0xFF;
                        } else {
                            preset2 = (u8) arg8;
                        }
                        func_1518D1C0(arg5, (*(s16 *)((u8 *)(((u8 *) spB8 + (value3 * 4))) + 2)), var_v1_2, 0, (s32) preset2, 0, (u8 *) D_80096A30);
                    }
                } else if (temp_s0_3 == 0x36) {
                    flag = arg0->field_4;
                    if (flag == 0) {
                        func_1519D030(arg5, 0, 0x12C, 0U, (u8) arg8, 0);
                    } else if (flag == 1) {
                        spAC = arg5;
                        spB0 = arg5->field_3B;
                        func_15147D64((s32) &spAC, 7U);
                    }
                } else if (temp_s0_3 == 0x30) {
                    if (arg5 != NULL) {
                        flag = arg0->field_4;
                        switch (flag) {            /* switch 2; irregular */
                        default:                        /* switch 2 */
                            var_v0_8 = 0xC;
                            break;
                        case 0:                         /* switch 2 */
                            var_v0_8 = 0xC;
                            break;
                        case 1:                         /* switch 2 */
                            var_v0_8 = 4;
                            break;
                        case 2:                         /* switch 2 */
                            var_v0_8 = 7;
                            break;
                        case 3:                         /* switch 2 */
                            var_v0_8 = 0xA;
                            break;
                        }
                        func_1514D3B0(arg5, 0xD, var_v0_8, 0);
                    }
                } else if (temp_s0_3 == 0x46) {
                    if (arg0->field_4 != 0) {
                        func_150C5C74(arg5);
                    } else {
                        func_150C5C9C(arg5);
                    }
                } else if (temp_s0_3 == 0x25) {
                    flag = arg0->field_4;
                    if (flag != 0) {
                        D_800C364C = (f32) flag;
                    } else {
                        D_800C364C = D_800D9B20;
                    }
                    func_1510B458(0, D_800C364C, D_800C3650);
                } else if (temp_s0_3 == 0x58) {
                    amount = arg0->field_6.value;
                    if (amount != 0) {
                        D_800C3650 = (f32) (amount * 0xA);
                    } else {
                        D_800C3650 = D_800D9B1C;
                    }
                    func_1510B458(0, D_800C364C, D_800C3650);
                } else if (temp_s0_3 == 0x3C) {
                    if (arg5 != NULL) {
                        slot = arg0->field_5;
                        amount = (arg0->field_4 * 0x10000) | arg0->field_6.value;
                        if (slot == 0) {
                            arg5->field_94 = amount;
                        } else if (slot == 1) {
                            arg5->field_94 = (s32) (arg5->field_94 | amount);
                        } else {
                            arg5->field_94 = (s32) (arg5->field_94 & ~(amount | 1));
                        }
                    }
                } else if (temp_s0_3 == 0x3D) {
                    if (arg5 != NULL) {
                        if (arg0->field_4 == 0) {
                            result6 = func_15083FB0(arg0->field_6.bytes.low);
                            if (result6 != -1) {
                                arg5->field_65 = (s8) (result6 + 1);
                                arg5->field_101 = (u8) (arg5->field_101 | 4);
                                arg5->field_5C = (s32) arg0->field_5;
                            }
                        } else {
                            arg5->field_65 = 0;
                        }
                    }
                } else if (temp_s0_3 == 0x42) {
                    flag = arg0->field_4;
                    if (flag == 0) {
                        D_800D9890 = 1;
                    } else if (flag == 1) {
                        D_800D9890 = 4;
                    } else if (flag == 3) {
                        D_800D9890 = 2;
                    } else if (flag == 4) {
                        D_800D9890 = 5;
                    } else if (flag == 5) {
                        D_800D9890 = 6;
                    } else if (flag == 6) {
                        D_800D9890 = 7;
                    } else if (flag == 7) {
                        D_800D9890 = 8;
                    } else if (flag == 8) {
                        D_800D9890 = 9;
                    } else if (flag == 9) {
                        D_800D9890 = 0xA;
                    }
                } else if (temp_s0_3 == 0x43) {
                    if (arg0->field_4 == 0) {
                        ptr6 = &D_800C3958[arg4][arg1];
                        func_150B7220((s32) ((Game50D80DispatchView *)ptr6)->field_24, (s32) ((Game50D80DispatchView *)ptr6)->field_28, func_15023BB0((u32) arg0, (s32) temp_a1_3, arg1, &sp98, 1, (s32) temp_s0_3, 0, 0, 0, 0, arg4) - arg3, arg8);
                    }
                } else if (temp_s0_3 == 0x45) {
                    if (arg0->field_4 == 0) {
                        func_151A4FD0(0, func_15023BB0((u32) arg0, (s32) temp_a1_3, arg1, &sp90, 1, (s32) temp_s0_3, 0, 0, 0, 0, arg4) - arg3, 0xFF, 0, 0, D_800BE9E8, 0U, 0);
                    }
                } else if (temp_s0_3 == 0x49) {
                    if (arg5 != NULL) {
                        flag = arg0->field_4;
                        if (flag < 3) {
                            arg5->field_2E4[flag] = (s32) arg0->field_6.value;
                        }
                    }
                } else if (temp_s0_3 == 0x4B) {
                    if (arg5 != NULL) {
                        arg5->field_9C = (s32) ((arg0->field_6.value & 0xFFFF) | ((arg0->field_5 & 0xFF) << 0x10) | (arg0->field_4 * 0x01000000));
                    }
                } else if (temp_s0_3 == 0x4A) {
                    if (arg0->field_4 == 0) {
                        func_10011FB0(arg0->field_5, temp_a1_3, 1, 5);
                    } else {
                        func_10011FB0(0, temp_a1_3, 1, 5);
                    }
                } else if (temp_s0_3 == 0x54) {
                    D_800C3660[arg4] = ~arg0->field_4;
                } else if (temp_s0_3 == 0x55) {
                    func_150C851C((s32) arg0->field_4);
                } else if (temp_s0_3 == 0x59) {
                    D_800C3C8B = 1;
                } else if (temp_s0_3 == 0x5A) {
                    D_800C3E78 = (s8) ((s32) ((u8 *) arg5 - ((u8 *) D_800CC2D0)) / 812);
                    value = arg5->field_4;
                    if (value == 0x53) {
                        arg5->field_124 = 0;
                        func_15052F9C(arg5, 0x431C0000, 1, 4, 0, 0xA, 0xFF, 0, 1, 0);
                    } else if (value == 0x28) {
                        arg5->field_124 = 0;
                        func_15052F9C(arg5, 0x43340000, 5, 0x44, 1, 1, 0xFF, 0, 1, 0);
                    } else if (value == 0x21) {
                        arg5->field_124 = 0;
                        func_15052F9C(arg5, 0x431C0000, 0x19, 4, 0, 0xF, 0xFF, 0, 1, 0);
                    }
                } else if (temp_s0_3 == 0x71) {
                    ptr7 = ((Game50D80Actor *)D_800CC2D0)->field_31C;
                    ((Game50D80Actor *)D_800CC2D0)->field_CC = 0;
                    ptr7->field_4E = 0;
                    ptr7 = ((Game50D80Actor *)D_800CC2D0)->field_31C;
                    ((Game50D80Actor *)D_800CC2D0)->field_65 = 0;
                    ptr7->field_27 = 0;
                    ((Game50D80Actor *)D_800CC2D0)->field_F8 = (s32) (((Game50D80Actor *)D_800CC2D0)->field_F8 & 0xFEFFFFFF);
                    if (arg5 != NULL) {
                        arg5->field_13C = 0;
                    }
                } else if (temp_s0_3 == 0x37) {
                    (*(s32 *)((u8 *)(&sp78) + 0)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_8008413C)) + 0));
                    (*(s32 *)((u8 *)(&sp78) + 4)) = (s32) (*(s32 *)((u8 *)(((u8 *) D_8008413C)) + 4));
                    (*(u8 *)((u8 *)(&sp78) + 8)) = (u8) (*(u8 *)((u8 *)(((u8 *) D_8008413C)) + 8));
                    result6 = func_15023BB0((u32) arg0, (s32) arg0->field_0, arg1, &sp88, 1, (s32) arg0->field_2, 0, 0, 0, 0, arg4) - arg3;
                    if (arg0->field_4 == 0) {
                        amount = arg0->field_6.value;
                        var_a3 = 0x7F;
                        if (amount != 0) {
                            var_a3 = amount;
                        }
                        ptr5 = (u8 *) &sp78 + (arg0->field_5 * 3);
                        func_1517F488((s32) (*(u8 *)((u8 *)(ptr5) + 0)), (s32) (*(u8 *)((u8 *)(ptr5) + 1)), (s32) (*(u8 *)((u8 *)(ptr5) + 2)), (s32) var_a3, result6, 0);
                    } else {
                        D_800DDE10 = 0;
                    }
                } else if (temp_s0_3 == 0x38) {
                    result6 = func_15023BB0((u32) arg0, (s32) temp_a1_3, arg1, &sp70, 1, (s32) temp_s0_3, 0, 0, 0, 0, arg4) - arg3;
                    if (arg0->field_4 == 0) {
                        amount = arg0->field_6.value;
                        var_a2_2 = 4;
                        if (amount != 0) {
                            var_a2_2 = amount;
                        }
                        func_1517F720((s32) arg0->field_5, result6, (s32) var_a2_2, 0x7F, 1);
                    } else {
                        D_800DDE08 = 0;
                    }
                } else if (temp_s0_3 == 0x5C) {
                    if (arg0->field_4 == 0) {
                        result6 = func_15023BB0((u32) arg0, (s32) temp_a1_3, arg1, &sp68, 1, (s32) temp_s0_3, 1, 1, 1, (s32) arg0->field_5, arg4);
                        result7 = func_15023BB0((u32) arg0, (s32) arg0->field_0, arg1, &sp68, 1, (s32) arg0->field_2, 1, 2, 1, (s32) arg0->field_5, arg4) - arg3;
                        if (sp68 == NULL) {
                            result7 = 0;
                        }
                        value = result6 - func_15023BB0((u32) arg0, (s32) arg0->field_0, arg1, &sp68, 1, (s32) arg0->field_2, 1, 3, 1, (s32) arg0->field_5, arg4);
                        if (sp68 == NULL) {
                            value = 0;
                        }
                        if (D_800BE9F0 == 0x18) {
                            func_150F5420(result7, ((result6 - arg3) - value) - result7, value, (s32) arg0->field_5);
                        } else if (D_800BE9F0 == 0x21) {
                            func_1510A930(result7, ((result6 - arg3) - value) - result7, value);
                        }
                    }
                } else if (temp_s0_3 == 0x62) {
                    (*(s8 *)((u8 *)(D_800B0DF0) + 8)) = 0;
                } else if (temp_s0_3 == 0x7C) {
                    D_800C3681 = arg0->field_4 == 0;
                } else if (temp_s0_3 == 0x84) {
                    D_800C3682 = arg0->field_4 == 0;
                } else if (temp_s0_3 == 0x85) {
                    D_800C3683 = arg0->field_4 == 0;
                } else if (temp_s0_3 == 0x63) {
                    D_80041FDC = (s32) arg0->field_6.value;
                } else if (temp_s0_3 == 0x64) {
                    if (arg0->field_4 == 0) {
                        D_800DDE40 = 1;
                        ptr6 = &D_800C3958[arg4][arg1];
                        D_800DDE44 = &ptr6->unk_0C[0x1C];
                        D_800DDE48 = &ptr6->unk_0C[0x18];
                        D_800DDE4C = &ptr6->unk_0C[0x20];
                    } else {
                        D_800DDE40 = 0;
                    }
                } else if (temp_s0_3 == 0x66) {
                    if (arg0->field_4 == 0) {

                    }
                } else if (temp_s0_3 == 0x67) {
                    func_151DE7D4();
                } else if (temp_s0_3 == 0x73) {
                    func_151E53E8(0);
                } else if (temp_s0_3 == 0x69) {
                    if (arg5 != NULL) {
                        flag = arg0->field_4;
                        if (flag == 0) {
                            arg5->field_24 = 4.0f;
                            arg5->field_20 = 20.0f;
                        } else if (flag == 1) {
                            arg5->field_24 = 0.0f;
                            arg5->field_20 = 0.0f;
                        } else if (flag == 2) {
                            func_150836CC(arg5, 0x11);
                            arg5->field_A9 = 0;
                        } else if (flag == 3) {
                            value = (s32) ((u8 *) arg5 - ((u8 *) D_800CC2D0)) / 812;
                            ptr7 = ((Game50D80Actor *)D_800CC2D0)->field_31C;
                            D_800C3E78 = (s8) value;
                            ((Game50D80Actor *)D_800CC2D0)->field_13C = (s8) (value + 0x64);
                            ((Game50D80Actor *)D_800CC2D0)->field_3C = 0.0f;
                            ptr7->field_18 = 0;
                            func_1505959C(arg5, 0, &D_800C3E78);
                            arg5->field_5C = 9;
                            arg5->field_65 = 1;
                            arg5->field_101 = (u8) (arg5->field_101 | 4);
                        } else if (flag == 4) {
                            (*(s8 *)((u8 *)(((Game50D80Actor *)D_800CC2D0)->field_31C) + 0x17)) = 1;
                        } else if (flag == 5) {
                            D_800D154C = arg5;
                            func_15073F1C();
                        } else if (flag == 6) {
                            arg5->field_31C->field_4E = 0;
                        }
                    }
                } else if (temp_s0_3 == 0x6A) {
                    D_800C3674 = (f32) arg0->field_6.value;
                } else if (temp_s0_3 == 0x7A) {
                    D_800C367C = arg0->field_5 * 0x3C;
                    D_800C3678 = (f32) arg0->field_6.value;
                } else if (temp_s0_3 != 0x6B) {
                    if (temp_s0_3 == 0x6D) {
                        D_800C3662 = arg0->field_4 == 0;
                    } else if (temp_s0_3 == 0x74) {
                        D_800BEA0C = arg0->field_5;
                    } else if (temp_s0_3 == 0x6F) {
                        if (arg5 != NULL) {
                            arg5->field_68[arg0->field_4] = (s8) arg0->field_5;
                        }
                    } else if (temp_s0_3 == 0x70) {
                        D_800C3C8C = 1;
                    } else if (temp_s0_3 == 0x72) {
                        if (arg5 != NULL) {
                            ptr8 = D_800D1C90[arg5->field_4];
                            arg5->field_C8 = (f32) ptr8->field_6;
                        }
                    } else if (temp_s0_3 == 0x78) {
                        D_800C3C8D = 1;
                    } else if (temp_s0_3 == 0x79) {
                        if (arg6 != NULL) {
                            arg6->field_84 = 0;
                            arg6->field_80 = 0;
                            arg6->field_7C = 0;
                        }
                    } else if (temp_s0_3 == 0x7B) {
                        if (D_800BE9F0 == 0x1D) {
                            D_800C3680 = 1;
                        }
                    } else if (temp_s0_3 == 0x7D) {
                        if ((arg5 != NULL) && (arg0->field_4 == 0)) {
                            arg5->field_5 = 1;
                        }
                    } else if (temp_s0_3 == 0x7E) {
                        if (arg5 != NULL) {
                            D_800D18D0 = (s8) ((s32) ((u8 *) arg5 - ((u8 *) D_800CC2D0)) / 812);
                        }
                    } else if (temp_s0_3 == 0x7F) {
                        D_800DBEAC = 1;
                    } else if (temp_s0_3 == 0x80) {
                        D_800BE9ED = arg0->field_4;
                    } else if (temp_s0_3 == 0x81) {
                        func_15093818(arg0->field_4 ^ 1);
                        D_800D2450 = arg0->field_6.value * 0x1E;
                    } else if (temp_s0_3 == 0x82) {
                        flag = arg0->field_4;
                        D_800C3C9D = flag;
                        if ((flag & 0xFF) >= 0x65) {
                            D_800C3C9D = 0x64;
                        }
                    } else if (temp_s0_3 == 0x83) {
                        D_800C3C9E = arg0->field_6.value;
                    } else {
                        return 0;
                    }
                }
            }
        } else {
            return 0;
        }
    }
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1502460C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_1502460C.s")
#if 0 /* CONKER_DEFERRED_CANDIDATE func_150265CC CURRENT (199954) */
/*
 * TODO(func_150265CC draft): the ROM's stack homes descend in source order, so the original declared its locals
 * inside each case block; the draft now does the same, with staged call packets as Game50D80PacketXXX structs
 * (named by the ROM offset of their first field until their roles are known) and Game50D80Smoke for
 * func_151A6F00. Still m2c-shaped: temp_/var_ temporaries that the original did not have (they take -g3 homes and
 * shift every packet down; inlining the arg0 field-read ones costs ~35000, so the ROM keeps those reads in
 * locals), and spE0 (type, later arg8).
 * Game50D80ActorView/Game50D80DispatchView265 stand for fields inside struct127 pad2D4/pad2F0 and
 * Game50D80DispatchState.unk_0C (shared types; split them when this function is close). Own the rodata (4 jump
 * tables 0x80096BE4/C00/C90/CEC, literals 0x80096A3C-0x80096DD0, the local array initialisers).
 */
typedef struct Game50D80Smoke {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 unk_10;
    u8 unk_12[2];
    f32 unk_14;
    s16 unk_18, unk_1A, unk_1C, unk_1E;
    f32 unk_20, unk_24, unk_28, unk_2C;
    f32 unk_30, unk_34, unk_38, unk_3C;
    f32 unk_40, unk_44, unk_48, unk_4C, unk_50;
    s8 unk_54, unk_55;
    s16 unk_56, unk_58;
    u8 unk_5A[2];
} Game50D80Smoke;

typedef struct Game50D80CommandFields {
    s8 type;
    u8 pad1;
    s16 id;
    s8 mode;
    s8 variant;
    s16 value;
} Game50D80CommandFields;

typedef struct Game50D80LinkTarget {
    u8 pad0[0x30];
    void *effect;
} Game50D80LinkTarget;

typedef struct Game50D80Link {
    u8 pad0[0x10];
    Game50D80LinkTarget *target;
    struct Game50D80Link *next;
    u8 pad18[4];
    s16 kind;
} Game50D80Link;

typedef struct Game50D80KindInfo {
    u8 pad0[4];
    s16 group;
} Game50D80KindInfo;

/* struct127 view for the fields inside its pad2D4/pad2F0 */
typedef struct Game50D80ActorView {
    u8 pad0[0x2D8];
    f32 scale;
    f32 inverseScale;
    u8 pad2E0[0x14];
    Game50D80Link *links;
} Game50D80ActorView;

/* Game50D80DispatchState view for the fields inside unk_0C */
typedef struct Game50D80DispatchView265 {
    f32 x, y, z;
    f32 pitch;
    f32 yaw;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    Vec3f direction;
    u8 pad2C[4];
    Vec3f offset;
    u8 pad3C[8];
} Game50D80DispatchView265;

void func_1001263C(s32, s32, s32);
void * func_10022EC0(void *, const void *, u32);
s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
void * func_1503195C(void *, s32, s32);
void func_1507DE4C(void *);
void func_150AF738(s16, u8, void *);
void func_150B2494(void *, s32, s32);
void func_150BAA14(u8 *, u8, s32);
void func_150BEF7C(s32);
void func_150C1F60(u8);
void func_150C2290(u8);
void func_150C2424(u8);
void func_150C2804(s32, s32, s32, s16, u8, s32);
void func_150C4120(u8 *, s16, u8, s32);
void func_150C7020(u8 *, s16, s32, s32);
void func_150CA930(void *);
void func_150CF680(s16, u8, s32);
void func_150CFC38(f32);
void func_150D0134(u8, u8 *, s16, u8, s32);
void func_150D02B4(u8, u8 *, s16, u8, s32);
void func_150D04C4(u8, u8 *, s16, u8, s32);
void func_150DB518(s32, s32, s32, s32, s32, s16, u8, s32);
void func_150DB9E0(void *, s32, u8);
void func_150E06D8(void *, s32, u8, s32);
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s16, u16, s8, s16, s16, s32, u8, u8, s32, u8, u8, f32, f32, f32, f32, f32, f32);
void func_150E2DB4(s32, u8, s16, s32, f32, f32, f32, f32, f32, f32, s16, s16, u16, u8);
void func_150E3340(void *, void *, s32, s16);
s32 func_150E9FE0(void *, s16, s32, s32);
void func_150EA500(void *, s16, s32, s32);
void func_150F5C08(void *, s16, u8, s32);
void func_150F6890(void *, s16, s32, s32);
void func_150F802C(f32 *, s16, u8, s32);
void func_150F97EC(void *, u8, s32);
void func_150F9950(u8 *, u8, s32);
void func_150FAE18(s16, u8, s32);
void func_15107B78(void *, s16, s16, u8, s32);
void func_15108FFC(s32, s32, u8);
void func_151090DC(void);
void * func_15109410(void *, s16, s8, s8, f32, s32, u8, s32);
s32 func_15109ED4(s32, s16, s8, s8, f32, s32, u8, s32);
void * func_1510A344(void *, s16, u8, s32);
void * func_15131EE4(void *, f32, u8, s32);
void * func_15136698(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
void func_15136A50(s32, s32, s32, s16, u8, s32);
void func_15143134(f32 *, f32 *, s32);
void func_15148F1C(u8, f32, f32, f32, s32, s32, s32, f32, s16, f32, f32, u8);
s32 func_1514D4B8(s16, s16);
s32 func_151619A0(s32, s16, u8, s32);
void func_15167AD8(void *, u8, s32);
void func_1516D99C(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);
void func_1516E778(u32, s32, u8, u8, s32);
void func_1516ED68(s32, s32, u8, s32);
void func_1516F1C0(s32, s32, u8, s32);
void func_1516F2F8(u8, s32, s32, s32, u8, s32);
void func_1516F548(s32, s32, s32, s32, u8, s32, u8, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);
void func_15170B90(s32, s32, s32, s32, u8, s32);
void func_15170EC4(s32, u8, s32);
void func_151711C4(u8 *);
void func_15171600(void *, u8, s32);
void func_15171BF4(u8 *, u8);
void func_15177F90(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1518B264(void *, f32, f32, s32, u8);
void func_1518B2A8(f32 *, f32, f32, s32, u16, s32, u8);
void func_1518B6B0(f32, f32, f32, u8, s32);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
u8 * func_1519003C(u8 *, s32 *);
s32 func_151925C4(u8 *, s16, u8, s32);
s32 func_15192D48(void *, s16, u8, s32);
void * func_1519E970(s16, s32, u8, s32, s32, u8, s32);
void func_1519EB8C(f32 *, u16, s16, u8, s32);
void func_1519ED84(f32 *, s32, s16, u8, s32);
void func_151A0A10(u8 *, s16, u8, s32);
void func_151A3390(u8 *, u8);
void func_151A9390(u8, u8, void *, f32 *, f32, f32, s16, u8, s32);
void func_151AF4D0(void *, u8, u8, s32);
s32 func_151B5240(s16, u8, s32);
void func_151B9BF0(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s32, u8, s32);
void func_151C5588(s32, s32, s16, u8, s32);
void func_151C56A4(void *, u8, s32);
void func_151C970C(s32, void *);
void func_151CC290(s32);
void func_151D5648(f32 *, u8, s32);
void * func_151D8868(u8 *, s32, u8, s32);
void func_151DC8BC(void *, s16, u8, u8, u8, s32);
void func_151F2BA8(void);
void func_151F2BE8(void);
void func_151F2C4C(void);
void func_151F2D6C(s32, s32);

s32 func_15046C80(f32 *, s32, f32, f32 *);      /* extern */
s32 func_1504715C(f32 *, void *, s32);
f32 func_150ADA68();                                /* extern */
void func_150B0094(f32 *, f32 *, u8, s32);
s32 func_150CE150(void *, s16, u8, s32);
s32 func_150DAE70(void *, s32, u8, s32);
void func_150E0870(void *, u8, s32);
void func_150F16DC(void *, u8, u8, u8, s32);
s32 func_150FB324(void *, u8, s32);
void func_15107700(void *, s16, s16, s16, s32, f32, f32, s32, s32, s8 *, s32, s32);
void func_151356D4(f32 *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_15136404(void *, s32, u8, s32);
void func_15136C3C(void *, s32, s32, s32, s32, s32, s32, s32);
void func_15138C80(void *, u8, s32);
s32 func_1514654C(void *, void *, s32, s32 **, s32 **, s32); /* extern */
void func_15153F18(s16 *, f32 *, s32, u8, s32);
void func_1518D1C0(void *, s8, s16, s32, s32, s32, s32 *);
s32 func_15193660(void *, u8, s32);
void func_1519EA78(f32 *, s32, f32, u8, s32);
void func_151A6F00(s16 *, u8, u8, s32);
s32 func_151B09BC(void *, s32, s16, u8, s32);
void func_151BE850(f32 *, s32, s32, s32, s32, s32, s32);
void func_151C329C(f32 *, u8, s32);
void func_151C62D0(void *, s32, s32, void *, s32, s32, s32);
void func_151CFA4C(void *, u8, s32);
void func_151DBAA8(f32 *, s8, u8, u8, s32);
extern u8 D_80084148[];                             /* unknown layout; byte-addressed storage */
extern Game50D80KindInfo *D_8008ABE8[];                             /* unknown layout; byte-addressed storage */
extern s32 D_8008CA50;
extern u8 D_80096A3C[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096A48[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096A6C[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096A9C[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096AE4[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096AF0[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096B00[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096B18[];                             /* unknown layout; byte-addressed storage */
extern u8 D_80096B78[];                             /* unknown layout; byte-addressed storage */
extern f32 D_80096BF8;
extern f32 D_80096BFC;
extern f32 D_80096C68;
extern f32 D_80096C6C;
extern f32 D_80096C70;
extern f32 D_80096C74;
extern f32 D_80096C78;
extern f32 D_80096C7C;
extern f32 D_80096C80;
extern f32 D_80096C84;
extern f32 D_80096C88;
extern f32 D_80096C8C;
extern f32 D_80096D80;
extern f32 D_80096D84;
extern f32 D_80096D88;
extern f32 D_80096D8C;
extern f32 D_80096D90;
extern f32 D_80096D94;
extern f32 D_80096D98;
extern f32 D_80096D9C;
extern f32 D_80096DA0;
extern f32 D_80096DA4;
extern f32 D_80096DA8;
extern f32 D_80096DAC;
extern f32 D_80096DB0;
extern f32 D_80096DB4;
extern f32 D_80096DB8;
extern f32 D_80096DBC;
extern f32 D_80096DC0;
extern f32 D_80096DC4;
extern f32 D_80096DC8;
extern f32 D_80096DCC;
extern f32 D_80096DD0;
extern u8 D_800AAA90[];                             /* unknown layout; byte-addressed storage */
extern u8 **D_800C35E0[];                             /* unknown layout; byte-addressed storage */
extern s16 *D_800C3868[][30];                             /* unknown layout; byte-addressed storage */
extern s8 *D_800C3960[][30];                             /* unknown layout; byte-addressed storage */
extern u8 D_800CC2D0[];                             /* unknown layout; byte-addressed storage */
extern s32 D_800D3098;

typedef struct Game50D80Packet6D4 {
    s32 unk00;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s8 unk12;
    u8 pad13[0x1];
    s8 unk14;
    u8 pad15[0x3];
} Game50D80Packet6D4;

typedef struct Game50D80Packet6BC {
    f32 unk00;
    f32 unk04;
    f32 unk08;
} Game50D80Packet6BC;

typedef struct Game50D80Packet650 {
    f32 unk00;
    f32 unk04;
    f32 unk08;
} Game50D80Packet650;

typedef struct Game50D80Packet5E4 {
    f32 unk00;
    f32 unk04;
    f32 unk08;
} Game50D80Packet5E4;

typedef struct Game50D80Packet5D0 {
    u8 unk00;
    u8 pad01[0x1];
    s16 unk02;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    u8 pad07[0x1];
} Game50D80Packet5D0;

typedef struct Game50D80Packet584 {
    void * unk00;
    void * unk04;
    void * unk08;
    f32 unk0C;
    f32 unk10;
    s16 unk14;
    s8 unk16;
    s8 unk17;
} Game50D80Packet584;

typedef struct Game50D80Packet56C {
    f32 unk00;
    f32 unk04;
} Game50D80Packet56C;

typedef struct Game50D80Packet54C {
    void * unk00;
    s32 unk04;
} Game50D80Packet54C;


typedef struct Game50D80Packet4D4 {
    f32 unk00;
    f32 unk04;
    f32 unk08;
} Game50D80Packet4D4;

typedef struct Game50D80Packet4C4 {
    f32 unk00;
    f32 unk04;
    f32 unk08;
} Game50D80Packet4C4;

typedef struct Game50D80Packet3D0 {
    u8 unk00;
    u8 pad01[0x1];
    s16 unk02;
    s8 unk04;
    s8 unk05;
    s8 unk06;
    u8 pad07[0x1];
} Game50D80Packet3D0;

typedef struct Game50D80Packet194 {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s8 unk3C;
    u8 pad3D[0x3];
    f32 unk40;
    s16 unk44;
    s16 unk46;
    s32 unk48;
} Game50D80Packet194;

s32 func_150265CC(Game50D80CommandFields *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, struct127 *arg5, void *arg6, Vec3f *arg7, s32 arg8) {
    s32 spE0;
    s32 temp_t6;
    s32 id;

    temp_t6 = arg0->type;
    spE0 = (s32) temp_t6;
    if (temp_t6 == 0xB) {
        s32 temp_v0;
        temp_v0 = arg0->mode;
        if (temp_v0 == 0) {
            s32 temp_v1;
            s32 var_a1;
            temp_v1 = arg0->value;
            if (temp_v1 == 0) {
                var_a1 = 0x10000;
            } else {
                var_a1 = (s32) (temp_v1 << 0x10) / 255;
            }
            func_1001263C((s32) arg0->id, var_a1, 0x40);
        } else if (temp_v0 == 1) {
            s32 temp_a1;
            s32 temp_v1_2;
            s32 var_a0;
            void *sp740;
            temp_v1_2 = arg0->value;
            temp_a1 = func_15023BB0((u32) arg0, spE0, arg1, &sp740, 1, (s32) arg0->id, 1, 2, 0, 0, arg4) - arg3;
            if (temp_v1_2 == 0) {
                var_a0 = 0x10000;
            } else {
                var_a0 = (s32) (temp_v1_2 << 0x10) / 255;
            }
            func_151F2D6C(var_a0, (s32) (temp_a1 * 0x5604) / 60);
        } else if (temp_v0 == 3) {
            func_151F2BA8();
        } else if (temp_v0 == 4) {
            func_151F2BE8();
        } else if (temp_v0 == 5) {
            func_151F2C4C();
        }
        return 1;
    }
    if (spE0 == 0x11) {
        if (arg0->mode != 0) {
            D_800C3960[arg4][arg1][arg0->id] = arg2;
        } else {
            D_800C3960[arg4][arg1][arg0->id] = 0xFF;
        }
        return 1;
    }
    if (spE0 == 5) {
        id = arg0->id;
        if (id == 0x11) {
            s32 sp73C;
            void *handle;
            u8 colours[3][6] = {
                { 255, 255, 255, 0, 255, 255 },
                { 255, 255, 255, 0, 171, 255 },
                { 255, 255, 255, 255, 255, 255 },
            };

            sp73C = func_15023BB0((u32) arg0, (s32) arg0->type, arg1, &handle, 1, (s32) arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                s32 temp_t0;
                s32 temp_t6_2;
                s32 temp_v1_3;
                s32 temp_v1_4;
                s8 var_s0;
                u8 *temp_v0_3;
                s32 sp734;
                temp_v1_3 = arg0->value;
                if (temp_v1_3 == 0) {
                    sp734 = 0x1000;
                } else if (temp_v1_3 >= 0xC9) {
                    sp734 = (s32) temp_v1_3;
                } else {
                    sp734 = 0xC8;
                }
                temp_v1_4 = arg0->variant;
                if (temp_v1_4 >= 3) {
                    var_s0 = 0;
                } else {
                    var_s0 = temp_v1_4;
                }
                temp_v0_3 = colours[var_s0];
                temp_t6_2 = sp734 >> 3;
                temp_t0 = ((s32) (sp734 * 0x28) / 4096) & 0xFF;
                func_1516D99C((s16) ((s32) arg7 >> 0x10), (s16) arg7, 0, 0x1B, 0, (s32) temp_v0_3[0], (s32) temp_v0_3[1], (s32) temp_v0_3[2], (s32) temp_v0_3[3], (s32) temp_v0_3[4], (s32) temp_v0_3[5], 0, 1, 6, 0, 0, 0, 0, 0, temp_t6_2 >> 8, temp_t6_2 & 0xFF, 0, 0, 0xA, 0, 0, 0, 0, 0, 0, 0, sp73C, temp_t0, temp_t0, 0xFF, 0xE, 8, 8, 0x25, 0, 0xFF, 8U, 0, 0, arg4, 0, 0, (u8) arg8, 0);
            }
            return 1;
        }
        if (id == 0xA) {
            s32 temp_v1_5;
            void *sp6F4;
            temp_v1_5 = func_15023BB0((u32) arg0, spE0, arg1, &sp6F4, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_151B9BF0(3, 3, 0, 0, 0, 0x320, 0x4B0, 0x190, 0xC8, 0x66, 0x1C7, 2, (s16) temp_v1_5, (s32) arg7, (u8) arg8, 0);
            }
            return 1;
        }
        if (id == 0xB) {
            s32 temp_v1_6;
            void *sp6EC;
            temp_v1_6 = func_15023BB0((u32) arg0, spE0, arg1, &sp6EC, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_151B9BF0(0x2F, 1, 0, 0, 0, 0x7D0, 0x3E8, 0x190, 0xC8, 0x400, 0x400, 6, (s16) temp_v1_6, (s32) arg7, (u8) arg8, 0);
            }
            return 1;
        }
        if (id == 0xC) {
            {
                Game50D80Packet6D4 packet;

            packet.unk04 = 0;
            packet.unk06 = 0x100;
            packet.unk00 = D_8008CA50;
            packet.unk08 = (s16) (s32) arg7->x;
            packet.unk0A = (s16) (s32) (arg7->y + (f32) arg0->mode);
            packet.unk0E = 0x5DC;
            packet.unk10 = 0x5DC;
            packet.unk12 = -0xA;
            packet.unk14 = 0;
            packet.unk0C = (s16) (s32) arg7->z;
            func_15167AD8(&packet.unk00, (u8) arg8, 1);
            }
            return 1;
        }
        if (id == 0x19) {
            s32 temp_v1_7;
            void *sp6CC;
            temp_v1_7 = func_15023BB0((u32) arg0, spE0, arg1, &sp6CC, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                s8 var_v0;
                var_v0 = arg0->variant;
                if (var_v0 == 0) {
                    var_v0 = 0xC;
                }
                func_15177F90(var_v0 & 0xFF, (s32) arg7, 0xFFU, (s32) arg7->x, (s32) arg7->y, (s32) arg7->z, 0, temp_v1_7, arg8, 0, (s32) arg0->value);
            }
            return 1;
        }
        if (id == 0x1A) {
            s32 temp_v0_4;
            temp_v0_4 = arg0->mode;
            if ((temp_v0_4 != 0) && (temp_v0_4 == 1)) {
                {
                    Game50D80DispatchState *temp_v0_5;
                    s16 *temp_v1_8;
                    f32 sp6B8;
                    f32 sp6B4;
                    f32 sp6B0;
                    Game50D80Packet6BC packet;

                temp_v1_8 = D_800C3868[arg4][arg1];
                packet.unk00 = (f32) temp_v1_8[0];
                packet.unk04 = (f32) temp_v1_8[1];
                temp_v0_5 = &D_800C3958[arg4][arg1];
                packet.unk08 = (f32) temp_v1_8[2];
                sp6B0 = temp_v0_5->x;
                sp6B4 = temp_v0_5->unk_38 + temp_v0_5->y;
                sp6B8 = temp_v0_5->z;
                func_150B0094(&packet.unk00, &sp6B0, (u8) arg8, 1);
                }
            } else {
                Game50D80DispatchState *temp_v0_6;
                s16 *temp_v1_9;
                temp_v1_9 = D_800C3868[arg4][arg1];
                temp_v0_6 = &D_800C3958[arg4][arg1];
                func_150E1AB0(0, (f32) temp_v1_9[0], (f32) temp_v1_9[1], (f32) temp_v1_9[2], temp_v0_6->x, temp_v0_6->unk_38 + temp_v0_6->y, temp_v0_6->z, 40.0f, 0.0f, 8.0f, 60.0f, 0x258, 0x23U, 0, 0, 0, 0, 0U, 0U, 0, 0U, 0U, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            }
            return 1;
        }
        if (id == 0x1C) {
            if (arg5 != NULL) {
                s32 temp_v0_7;
                temp_v0_7 = arg0->mode;
                if (temp_v0_7 == 0 || temp_v0_7 == 1) {
                    s16 var_v0_2;
                    var_v0_2 = (temp_v0_7 == 0) ? 3 : 2;
                    func_150E2DB4((s32) arg5, arg5->unique_id, var_v0_2, -1, 0.0f, 0.0f, 156.0f, 0.0f, 0.0f, 636.0f, 3, 0xA, 0xF0U, 0U);
                }
            }
            return 1;
        }
        if (id == 0x1B) {
            s32 sp6A8;
            void *handle;
            sp6A8 = func_15023BB0((u32) arg0, spE0, arg1, &handle, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                switch (((u16) arg0->value)) {                  /* switch 2 */
                    f32 temp_ft5;
                    f32 temp_fv0;
                    s32 temp_ft1;
                    s32 temp_s0;
                    s32 unksp6AA;
                    f32 sp6A0;
                    f32 sp69C;
                    f32 sp698;
                    f32 sp684;
                    f32 sp680;
                case 0:                             /* switch 2 */
                    func_1516E778((u32) arg7, sp6A8, (u8) arg0->variant, (u8) arg8, 0);
                    break;
                case 1:                             /* switch 2 */
                    func_150BEF7C(sp6A8);
                    break;
                case 2:                             /* switch 2 */
                    temp_ft5 = arg5->x_position;
                    sp6A0 = temp_ft5;
                    sp69C = arg5->y_position;
                    sp698 = arg5->z_position;
                    temp_s0 = ((s32) arg5->unk7A >> 8) & 0xFF;
                    sp684 = func_15048A40(temp_s0 & 0xFF);
                    temp_fv0 = func_150489B0(temp_s0 & 0xFF);
                    temp_ft1 = (s32) sp698;
                    sp680 = temp_fv0;
                    spE0 = (s32) (u8) arg8;
                    func_1516F548((s32) (sp6A0 + 20.0f), (s32) (sp69C + D_80096BF8), temp_ft1, sp6A8, (u8) (s32) (14.0f * sp684), 0xB00, (u8) (s32) (14.0f * temp_fv0), 0xC8, 0x32, 0xAU, 6, 7, 0xBE, 0xBE, 0xBE, (u8) (s32) (u8) arg8, 0);
                    func_1516F548((s32) (temp_ft5 - 24.0f), (s32) (sp69C + 476.0f), temp_ft1, sp6A8, (u8) (s32) (-23.0f * sp684), 0x800, (u8) (s32) (-23.0f * sp680), 0xC8, 0x32, 0xAU, 6, 7, 0xBE, 0xBE, 0xBE, (u8) spE0, 0);
                    break;
                case 3:                             /* switch 2 */
                    func_151DC8BC(arg7, unksp6AA, 1U, 1U, (u8) arg8, 0);
                    break;
                case 4:                             /* switch 2 */
                    func_151DC8BC(arg7, unksp6AA, 0U, 0U, (u8) arg8, 0);
                    break;
                }
            }
            return 1;
        }
        if (id == 0x1F) {
            if (arg5 == NULL) {

            } else {
                func_150BA4C0(arg5, (u8) arg8, 1);
            }
            return 1;
        }
        if (id == 0) {
            if (arg5 == NULL) {

            } else {
                func_151A3390((u8 *) arg5, (u8) arg8);
            }
            return 1;
        }
        if (id == 0x20) {
            func_15165F80(-1, (s32) arg7->x, (s32) arg7->y, (s32) arg7->z, 0x14, 0x14, 1, (u8) arg8, 1);
            return 1;
        }
        if (id != 6) {
            s32 spF8;
            f32 spF0;
            f32 spEC;
            if (id == 7) {
                func_150B2494(arg5, 9, -1);
                return 1;
            }
            if (id == 0x21) {
                if (arg0->mode == 0) {
                    void *sp674;
                    func_15136A50((s32) arg7, (s32) ((u8 *) arg7 + 4), (s32) ((u8 *) arg7 + 8), (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp674, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x60) {
                if (arg0->mode == 0) {
                    void *sp66C;
                    func_150CE150(arg5, (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp66C, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x65) {
                if (arg0->mode == 2) {
                    s32 temp_v1_10;
                    temp_v1_10 = arg0->variant;
                    if (temp_v1_10 == 0x11 || temp_v1_10 == 0x12 || temp_v1_10 == 0x15) {
                        s8 sp668;
                        sp668 = (s8) arg0->value;
                        func_151494E0(&sp668, 0x51U);
                    } else if (temp_v1_10 == 0x13) {
                        func_150CFC38(((f32) arg0->value * D_80096BFC * 300.0f) - 150.0f);
                    }
                }
                if (arg0->mode == 0) {
                    s32 temp_v1_11;
                    s32 sp660;
                    void *sp65C;
                    temp_v1_11 = func_15023BB0((u32) arg0, (s32) arg0->type, arg1, &sp65C, 1, (s32) arg0->id, 1, 1, 1, (s32) arg0->variant, arg4) - arg3;
                    sp660 = temp_v1_11;
                    switch ((arg0->variant)) {            /* switch 3 */
                        Game50D80DispatchState *temp_v0_11;
                        s32 temp_v1_12;
                        s32 temp_v1_13;
                        s32 temp_v1_14;
                        s32 var_v0_3;
                        u16 var_a1_2;
                        u16 var_a1_3;
                        void *temp_v0_10;
                        s32 unksp662;
                        s8 sp64D;
                        s8 sp64C;
                        s16 sp64A;
                        u8 sp648;
                        void *sp644;
                        s16 sp642;
                        s16 sp640;
                        Vec3f target;
                        Vec3f probe;
                        u8 sp611;
                        f32 ground;
                    case 1:                         /* switch 3 */
                        func_15109410(arg5, unksp662, -1, 0, D_80096C68, 0, (u8) arg8, 1);
                        break;
                    case 2:                         /* switch 3 */
                        func_15109410(arg5, unksp662, -1, 1, D_80096C6C, 0, (u8) arg8, 1);
                        break;
                    case 3:                         /* switch 3 */
                        func_15109ED4((s32) arg6, unksp662, -1, 0, D_80096C70, 0, (u8) arg8, 1);
                        break;
                    case 4:                         /* switch 3 */
                        func_15109ED4((s32) arg6, unksp662, -1, 1, D_80096C74, 0, (u8) arg8, 1);
                        break;
                    case 5:                         /* switch 3 */
                        func_1510A344(arg5, unksp662, (u8) arg8, 1);
                        break;
                    case 6:                         /* switch 3 */
                        func_151619A0(arg1, unksp662, (u8) arg8, 1);
                        break;
                    case 7:                         /* switch 3 */
                        func_15108FFC(arg1, sp660, (u8) arg8);
                        break;
                    {
                        Game50D80DispatchState *temp_v0_8;
                        Game50D80Packet650 packet;

                    case 8:                         /* switch 3 */
                        temp_v0_8 = &D_800C3958[arg4][arg1];
                        packet.unk00 = temp_v0_8->x;
                        packet.unk04 = temp_v0_8->y;
                        packet.unk08 = temp_v0_8->z;
                        func_151A9390(5U, 1U, NULL, &packet.unk00, D_80096C78, 100.0f, (s16) sp660, (u8) arg8, 1);
                    }
                        break;
                    case 9:                         /* switch 3 */
                        sp644 = arg5;
                        sp64A = (s16) temp_v1_11;
                        sp64C = 1;
                        sp64D = 0;
                        sp648 = arg5->unique_id;
                        switch ((arg5->id)) {        /* switch 4; irregular */
                            s8 sp64E;
                        default:                    /* switch 4 */
                            sp64E = 0;
                            break;
                        case 0x57:                  /* switch 4 */
                        case 0x71:                  /* switch 4 */
                            sp64E = 1;
                            break;
                        case 0x96:                  /* switch 4 */
                            sp64E = 3;
                            break;
                        }
                        func_15190770(&sp644, 0, (u8) arg8, 1);
                        break;
                    case 10:                        /* switch 3 */
                        func_150F802C(&D_800C3958[arg4][arg1].x, unksp662, (u8) arg8, 1);
                        break;
                    case 11:                        /* switch 3 */
                        spE0 = (s32) (u8) arg8;
                        func_150AF738(unksp662, (u8) arg8, (void *)1);
                        sp640 = 0;
                        sp642 = 0;
                        temp_v0_10 = func_15149130(unksp662, -1, 0x4B, -1, 1U, 0U, 4, (u8) spE0, 1);
                        if (temp_v0_10 != NULL) {
                            func_10022EC0((u8 *) temp_v0_10 + 0x28, &sp640, 4U);
                        }
                        break;
                    case 12:                        /* switch 3 */
                        func_150F5C08(arg5, unksp662, (u8) arg8, 1);
                        break;
                    case 13:                        /* switch 3 */
                        var_a1_2 = (u16) arg0->value;
                        if ((s32) var_a1_2 >= 0xE9) {
                            var_a1_2 = 0;
                        }
                        func_1519EB8C(&D_800C3958[arg4][arg1].x, var_a1_2, unksp662, (u8) arg8, 1);
                        break;
                    case 15:                        /* switch 3 */
                        if ((arg5 != NULL) && (temp_v1_11 > 0)) {
                            f32 temp_fv0_2;
                            arg5->unk2EC = 1;
                            temp_fv0_2 = (f32) sp660 * 0.5f;
                            ((Game50D80ActorView *) arg5)->scale = temp_fv0_2;
                            ((Game50D80ActorView *) arg5)->inverseScale = (f32) (1.0f / temp_fv0_2);
                            func_150C4120((u8 *) arg5, unksp662, (u8) arg8, 1);
                        }
                        break;
                    case 16:                        /* switch 3 */
                        if ((arg5 != NULL) && (temp_v1_11 > 0)) {
                            func_150F6890(arg5, unksp662, (s32) (u8) arg8, 1);
                        }
                        break;
                    case 17:                        /* switch 3 */
                        temp_v1_12 = arg0->value;
                        func_150D0134(temp_v1_12 & 0xFF, *(&D_800C35E0[arg4][temp_v1_12]), unksp662, (u8) arg8, 1);
                        break;
                    case 18:                        /* switch 3 */
                        temp_v1_13 = arg0->value;
                        func_150D02B4(temp_v1_13 & 0xFF, *(&D_800C35E0[arg4][temp_v1_13]), unksp662, (u8) arg8, 1);
                        break;
                    case 19:                        /* switch 3 */
                        func_150CF680(unksp662, (u8) arg8, 1);
                        break;
                    case 20:                        /* switch 3 */
                        func_151925C4((u8 *) arg5, unksp662, (u8) arg8, 1);
                        break;
                    case 21:                        /* switch 3 */
                        temp_v1_14 = arg0->value;
                        func_150D04C4(temp_v1_14 & 0xFF, *(&D_800C35E0[arg4][temp_v1_14]), unksp662, (u8) arg8, 1);
                        break;
                    case 22:                        /* switch 3 */
                        var_a1_3 = (u16) arg0->value;
                        if ((s32) var_a1_3 >= 0xCF) {
                            var_a1_3 = 0;
                        }
                        func_1519ED84(&D_800C3958[arg4][arg1].x, (s32) var_a1_3, unksp662, (u8) arg8, 1);
                        break;
                    case 23:                        /* switch 3 */
                        func_150FAE18(unksp662, (u8) arg8, 1);
                        break;
                    case 24:                        /* switch 3 */
                        temp_v0_11 = &D_800C3958[arg4][arg1];
                        target.x = temp_v0_11->x;
                        target.y = temp_v0_11->y + 100.0f;
                        probe.x = target.x;
                        target.z = temp_v0_11->z;
                        probe.y = target.y + 100.0f;
                        probe.z = target.z;
                        if (func_15046C80(&probe.x, 0, target.y - 1000.0f, &ground) != 0 && sp611 != 3) {
                            var_v0_3 = 1;
                            target.y = ground;
                        } else {
                            var_v0_3 = 0;
                        }
                        if (var_v0_3 != 0) {
                            u8 sp5F8[0x20];
                            spEC = func_150ADA68();
                            spF0 = func_150ADA68();
                            func_15136698((spEC * D_80096C7C) + D_80096C80, (spF0 * D_80096C84) + D_80096C88, ((func_150ADA20() % 101U) + 0x9B) & 0xFF, 0xFFU, (s16) sp660, (s32) sp5F8, &target.x, (u8) (arg0->value == 0), 1U, (u8) arg8, 1);
                        }
                        break;
                    {
                        Game50D80DispatchState *temp_t0_2;
                        Game50D80DispatchState *temp_v0_12;
                        s16 *temp_v1_15;
                        s32 sp5E0;
                        s32 sp5DC;
                        s32 sp5D8;
                        Game50D80Packet5E4 packet;

                    case 25:                        /* switch 3 */
                        temp_v1_15 = D_800C3868[arg4][arg1];
                        temp_t0_2 = D_800C3958[arg4];
                        temp_v0_12 = &temp_t0_2[arg1];
                        packet.unk00 = (f32) temp_v1_15[0];
                        packet.unk04 = (f32) temp_v1_15[1];
                        packet.unk08 = (f32) temp_v1_15[2];
                        sp5D8 = (s32) temp_v0_12->x;
                        sp5DC = (s32) temp_v0_12->y;
                        sp5E0 = (s32) temp_v0_12->z;
                        func_150E3340(&packet.unk00, &sp5D8, (s32) &temp_t0_2[arg1], unksp662);
                    }
                        break;
                    {
                        Game50D80Packet5D0 packet;

                    case 26:                        /* switch 3 */
                        packet.unk00 = 1;
                        packet.unk04 = 8;
                        packet.unk05 = 1;
                        packet.unk06 = -1;
                        packet.unk02 = (s16) sp660;
                        func_151D8868(&packet.unk00, 0, (u8) arg8, 1);
                    }
                        break;
                    }
                }
                return 1;
            }
            if (id == 0x5B) {
                if (arg0->mode == 0) {
                    s32 temp_t8;
                    void *sp5C8;
                    s32 unkspFA;
                    temp_t8 = func_15023BB0((u32) arg0, spE0, arg1, &sp5C8, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                    if (arg0->mode != 0) {
                        spF8 = 0x1388;
                    } else {
                        spF8 = temp_t8;
                    }
                    func_151B5240(unkspFA, (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x5D) {
                if (arg0->mode == 0) {
                    void *sp5C0;
                    func_15192D48(arg5, (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp5C0, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x5E) {
                if (arg0->variant == 1) {
                    func_151B09BC(arg5, 0, 0x3E8, (u8) arg8, 0);
                } else if (arg0->mode == 0) {
                    void *sp5B8;
                    func_151B09BC(arg5, 0, (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp5B8, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x4C) {
                if (arg0->mode == 0) {
                    s16 temp_t0_3;
                    s32 temp_v1_16;
                    void *sp5B0;
                    temp_v1_16 = arg5->id;
                    temp_t0_3 = func_15023BB0((u32) arg0, spE0, arg1, &sp5B0, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                    if ((temp_v1_16 == 0x49) || (temp_v1_16 == 0x58)) {
                        u8 *temp_v0_13;
                        s32 sp5B4;
                        s32 sp5A8;
                        sp5B4 = (s32) temp_t0_3;
                        temp_v0_13 = func_1519003C((u8 *) arg5, &sp5A8);
                        if (temp_v0_13 != NULL) {
                            s32 temp_v1_17;
                            temp_v1_17 = arg0->value;
                            if (temp_v1_17 < sp5A8) {
                                func_1518F51C(arg5, temp_v0_13[temp_v1_17], (s16) sp5B4, -1, -1, -1, 0U, 0, (u8) arg8, 1);
                            }
                        }
                    } else {
                        func_1518D1C0(arg5, arg0->variant, temp_t0_3, 0, arg8, 1, (u8 *) D_80096A3C);
                    }
                }
                return 1;
            }
            if (id == 0x53) {
                if (arg0->mode == 0) {
                    {
                        s32 temp_v0_14;
                        void *sp5A0;
                        Game50D80Packet584 packet;

                    temp_v0_14 = func_15023BB0((u32) arg0, spE0, arg1, &sp5A0, 1, (s32) id, 0, 0, 0, 0, arg4);
                    packet.unk04 = (u8 *) arg7 + 4;
                    packet.unk08 = (u8 *) arg7 + 8;
                    packet.unk00 = arg7;
                    packet.unk14 = temp_v0_14 - arg3;
                    packet.unk16 = 1;
                    packet.unk17 = 2;
                    packet.unk0C = 2.0f;
                    packet.unk10 = 1.0f;
                    func_15134908(&packet.unk00, 0, (u8) arg8, 0);
                    }
                }
                return 1;
            }
            if (id == 0x50) {
                if (arg0->mode == 0) {
                    void *sp57C;
                    func_150E9FE0(arg5, (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp57C, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (s32) (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x51) {
                if (arg0->mode == 0) {
                    void *sp574;
                    func_150EA500(arg5, (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp574, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (s32) (u8) arg8, 0);
                }
                return 1;
            }
            if (id == 0x48) {
                if (arg0->mode == 0) {
                    {
                        s32 sp568;
                        void *handle;
                        f32 spE8;
                        Game50D80Packet56C packet;

                    sp568 = func_15023BB0((u32) arg0, spE0, arg1, &handle, 1, (s32) id, 0, 0, 1, (s32) arg0->variant, arg4) - arg3;
                    packet.unk00 = (func_150ADA68() * 200.0f) + -100.0f;
                    packet.unk04 = (func_150ADA68() * 300.0f) + -150.0f;
                    spE8 = func_150ADA68();
                    spEC = func_150ADA68();
                    spF0 = func_150ADA68();
                    func_151356D4(&packet.unk00, (spE8 * 20.0f) + 10.0f, ((spEC * 65.0f) + 35.0f) * D_80096C8C, ((spF0 * 160.0f) + 200.0f) * D_80096C8C, ((func_150ADA20()) % 101U) + 0x64, 0xFF, (func_150ADA20() % 3U) + 4, sp568, 4, 0x40, arg8, 1);
                    }
                }
                return 1;
            }
            if (id == 0xF) {
                s16 temp_v1_18;
                void *sp55C;
                temp_v1_18 = func_15023BB0((u32) arg0, spE0, arg1, &sp55C, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                if (arg0->mode == 0) {
                    func_150C7020((u8 *) arg5, temp_v1_18, (s32) (u8) arg8, 1);
                }
                return 1;
            }
            if ((id != 0x3E) && (id != 0x3F)) {
                if (id == 0x32) {
                    s32 temp_v1_19;
                    void *sp554;
                    temp_v1_19 = func_15023BB0((u32) arg0, spE0, arg1, &sp554, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                    if (arg0->mode == 0) {
                        Game50D80DispatchState *temp_v0_15;
                        temp_v0_15 = &D_800C3958[arg4][arg1];
                        func_150DB518((s32) arg7, (s32) &temp_v0_15->unk_0C[4], (s32) &temp_v0_15->unk_0C[0xC], (s32) &temp_v0_15->unk_0C[0x10], (s32) &temp_v0_15->unk_0C[0x14], (s16) temp_v1_19, (u8) arg8, 0);
                    }
                    return 1;
                }
                if (id == 0x34) {
                    {
                        Game50D80Packet54C packet;

                    packet.unk04 = func_15023BB0((u32) arg0, spE0, arg1, &packet.unk00, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                    }
                    if (arg0->mode == 0) {
                        s32 temp_v1_20;
                        s32 var_v0_4;
                        Game50D80Link *var_v1;
                        u8 sp54A;
                        temp_v1_20 = arg0->variant;
                        var_v0_4 = 0;
                        if (temp_v1_20 <= 0) {
                            var_v0_4 = temp_v1_20 & 0xFF;
                        }
                        if (var_v0_4 == 0) {
                            sp54A = 0xD;
                        }
                        var_v1 = ((Game50D80ActorView *) arg5)->links;
                        if (var_v1 != NULL) {
                            spE0 = (s32) sp54A;
                            do {
                                s32 temp_a1_2;
                                Game50D80KindInfo *temp_t9_4;
                                void *sp544;
                                temp_a1_2 = var_v1->kind;
                                if ((spE0 == temp_a1_2) || (temp_t9_4 = D_8008ABE8[sp54A], sp544 = var_v1, (func_1514D4B8(temp_t9_4->group, temp_a1_2) != 0))) {
                                    Game50D80DispatchView265 *temp_v0_16;
                                    s32 unksp552;
                                    temp_v0_16 = (Game50D80DispatchView265 *) &D_800C3958[arg4][arg1];
                                    sp544 = var_v1;
                                    var_v1->target->effect = (func_1519E970(unksp552, (s32) var_v1->target, 0U, (s32) &temp_v0_16->offset, (s32) &temp_v0_16->direction, (u8) arg8, 0));
                                }
                                var_v1 = var_v1->next;
                            } while (var_v1 != NULL);
                        }
                    }
                    return 1;
                }
                if (id == 0x23) {
                    if (arg5 == NULL) {

                    } else {
                        s32 temp_a1_3;
                        void *sp53C;
                        temp_a1_3 = func_15023BB0((u32) arg0, spE0, arg1, &sp53C, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                        if (arg0->mode == 0) {
                            func_1516F2F8((u8) ((s32) ((u8 *) arg5 - ((u8 *) D_800CC2D0)) / 812), temp_a1_3, temp_a1_3, 0, (u8) arg8, 0);
                        }
                    }
                    return 1;
                }
                if (id == 0x22) {
                    if (arg5 == NULL) {

                    } else {
                        s32 temp_a1_4;
                        void *sp534;
                        temp_a1_4 = func_15023BB0((u32) arg0, spE0, arg1, &sp534, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3;
                        if (arg0->mode == 0) {
                            func_1516F1C0((s32) ((u8 *) arg5 - ((u8 *) D_800CC2D0)) / 812, temp_a1_4, (u8) arg8, 0);
                        }
                    }
                    return 1;
                }
                if (id == 0x52) {
                    if (arg5 == NULL) {

                    } else {
                        func_15136404(arg5, 0x42B40000, (u8) arg8, 1);
                    }
                    return 1;
                }
                if (id == 0x5F) {
                    switch (((u8) arg0->mode)) {            /* switch 5 */
                        Game50D80DispatchState *temp_v0_21;
                        f32 temp_fv1;
                        f32 var_fa0;
                        f32 var_fv0;
                        s32 temp_t9_5;
                        s32 temp_v1_23;
                        s32 var_a1_4;
                        f32 sp3F4;
                        f32 sp3F0;
                        f32 sp3EC;
                        s8 sp3E3;
                        s8 sp3E2;
                        s8 sp3E1;
                        s8 sp3E0;
                        f32 sp3DC;
                        s16 sp2AC;
                        s16 sp2AA;
                        s16 sp2A8;
                        u8 sp298[0x10];
                        u32 spE4;
                    case 0:                         /* switch 5 */
                        if (arg5 != NULL) {
                            Vec3f probe;
                            f32 ground;
                            func_1504715C(&ground, arg5, 0x34);
                            probe.x = arg5->x_position;
                            probe.y = arg5->y_position + 100.0f;
                            probe.z = arg5->z_position;
                            if (func_15046C80(&probe.x, 0, arg5->y_position - 300.0f, &ground) != 0) {
                                Vec3f point;

                                point.x = probe.x;
                                point.y = ground;
                                point.z = probe.z;
                                func_150CA930(&point.x);
                            }
                        }
                        break;
                    case 1:                         /* switch 5 */
                        func_151090DC();
                        break;
                    case 2:                         /* switch 5 */
                        if (arg5 != NULL) {
                            s32 temp_v0_18;
                            temp_v0_18 = arg5->id;
                            if ((s32) temp_v0_18 >= 0x5B) {
                                switch (temp_v0_18) { /* switch 6 */
                                case 0x86:          /* switch 6 */
                                    func_150FB324(arg5, (u8) arg8, 1);
                                    break;
                                case 0x97:          /* switch 6 */
                                    func_150F97EC(arg5, (u8) arg8, 1);
                                    break;
                                case 0x98:          /* switch 6 */
                                    func_150F9950((u8 *) arg5, (u8) arg8, 1);
                                    break;
                                }
                            } else if (temp_v0_18 != 0x4A) {
                                if (temp_v0_18 == 0x5A) {
                                    void *temp_v0_19;
                                case 0x74:          /* switch 6 */
                                case 0x75:          /* switch 6 */
                                case 0x7A:          /* switch 6 */
                                    temp_v0_19 = func_1503195C(arg5, 0x46, 0);
                                    if (temp_v0_19 != NULL) {
                                        u8 sp4E8[0x10];
                                        void *sp4E4;
                                        void *sp4E0;
                                        sp4E4 = (u8 *) D_800AAA90;
                                        sp4E0 = sp4E8;
                                        if (func_1514654C(arg5, temp_v0_19, 0, &sp4E4, &sp4E0, 1) != 0) {
                                            s32 unkspE3;
                                            spE0 = (s32) (u8) arg8;
                                            func_151C5588((s32) arg5, (s32) sp4E8, 0x46, (u8) arg8, 1);
                                            func_151C56A4(sp4E8, unkspE3, 1);
                                        }
                                    }
                                }
                            } else {
                                func_150E06D8(arg5, (s32) (u8) arg0->variant, (u8) arg8, 1);
                            }
                        }
                        break;
                    {
                        Game50D80DispatchView265 *temp_v0_20;
                        Game50D80Packet4D4 packet;

                    case 3:                         /* switch 5 */
                        temp_v0_20 = (Game50D80DispatchView265 *) &D_800C3958[arg4][arg1];
                        packet.unk00 = temp_v0_20->x;
                        packet.unk04 = temp_v0_20->y;
                        packet.unk08 = temp_v0_20->z;
                        func_151BE850(&packet.unk00, temp_v0_20->yaw, 1, 0, 2, arg8, 1);
                    }
                        break;
                    case 4:                         /* switch 5 */
                        func_151CFA4C(arg5, (u8) arg8, 1);
                        break;
                    case 5:                         /* switch 5 */
                        if (arg5 != NULL) {
                            s32 temp_v1_21;
                            s32 var_v0_5;
                            void *var_a3;
                            var_a3 = NULL;
                            if (arg0->value != 0) {
                                if (arg0->variant != 0) {
                                    spF8 = 0xA4;
                                } else {
                                    spF8 = 0xA5;
                                }
                                var_a3 = func_1503195C(arg5, spF8, 0);
                            }
                            temp_v1_21 = arg0->variant;
                            if (temp_v1_21 != 0) {
                                var_v0_5 = 0xA4;
                            } else {
                                var_v0_5 = 0xA5;
                            }
                            func_151C62D0(arg5, temp_v1_21 & 0xFF, 1, var_a3, var_v0_5, arg8, 1);
                        }
                        break;
                    case 6:                         /* switch 5 */
                        func_150BAA14((u8 *) arg5, 9U, -1);
                        break;
                    case 7:                         /* switch 5 */
                        func_150E0870(arg5, (u8) arg8, 1);
                        break;
                    {
                        Game50D80Packet4C4 packet;

                    case 8:                         /* switch 5 */
                        packet.unk00 = arg7->x;
                        packet.unk04 = arg7->y;
                        packet.unk08 = arg7->z;
                        func_151D5648(&packet.unk00, (u8) arg8, 1);
                    }
                        break;
                    case 9:                         /* switch 5 */
                        func_15136C3C(arg5, 1, 1, 1, 1, 0, arg8, 1);
                        break;
                    case 10:                        /* switch 5 */
                        if (arg5->unk1D4 != 0) {
                            f32 *sp4C0;
                            f32 sp40C;
                            Vec3f small[3] = { { 73.0f, 14.0f, 0.0f }, { 68.0f, -10.0f, 8.0f }, { 62.0f, 1.0f, -5.0f } };
                            Vec3f medium[4] = { { -55.0f, -6.0f, -1.0f }, { -47.0f, -1.0f, -10.0f },
                                                { -53.0f, -14.0f, 6.0f }, { -57.0f, 10.0f, 6.0f } };
                            Vec3f large[6] = { { -1.0f, 123.0f, 10.0f }, { -10.0f, 116.0f, -1.0f }, { -36.0f, 88.0f, 6.0f },
                                               { 4.0f, 112.0f, 6.0f }, { -6.0f, 112.0f, -18.0f }, { -14.0f, 101.0f, 34.0f } };
                            s32 joints[3] = { 21, 32, 3 };

                            switch ((arg0->variant)) {   /* switch 7; irregular */
                            case 0:                 /* switch 7 */
                                sp4C0 = &small[func_150ADA20() % 3U];
                                break;
                            case 1:                 /* switch 7 */
                                sp4C0 = &medium[func_150ADA20() & 3];
                                break;
                            case 2:                 /* switch 7 */
                                sp4C0 = &large[func_150ADA20() % 6U];
                                break;
                            }
                            func_15143134(sp4C0, &sp40C, (joints[arg0->variant] << 6) + arg5->unk1D4);
                            func_151C329C(&sp40C, (u8) arg8, 1);
                        }
                        break;
                    case 11:                        /* switch 5 */
                    {
                        s32 temp_t8_3;
                        u8 var_v0_6;
                        s32 zones[4] = { 6, 7, 8, 9 };

                        var_v0_6 = 0;
                        do {
                            u8 sp40B;
                            sp40B = var_v0_6;
                            func_151C970C(1, zones[var_v0_6] * 0x34 + D_800D3098);
                            temp_t8_3 = (var_v0_6 + 1) & 0xFF;
                            var_v0_6 = (u8) temp_t8_3;
                        } while (temp_t8_3 < 4);
                        break;
                    }
                    case 12:                        /* switch 5 */
                        func_15107B78(arg5, (s16) ((func_150ADA20()) & 0xFF), (s16) ((func_150ADA20() & 0x7F) - 0x40), (u8) arg8, 1);
                        break;
                    case 13:                        /* switch 5 */
                        func_151CC290((s32)D_800DBFF0);
                        break;
                    case 14:                        /* switch 5 */
                        sp3EC = arg7->x;
                        sp3F0 = arg7->y;
                        sp3F4 = arg7->z;
                        temp_t9_5 = arg0->variant & 0xFFFF;
                        var_a1_4 = temp_t9_5;
                        if (temp_t9_5 >= 0xE9) {
                            var_a1_4 = 0;
                        }
                        temp_v1_23 = arg0->value;
                        if (temp_v1_23 != 0) {
                            var_fv0 = (f32) temp_v1_23 * D_80096D80;
                        } else {
                            var_fv0 = 1.0f;
                        }
                        func_1519EA78(&sp3EC, var_a1_4, var_fv0, (u8) arg8, 1);
                        break;
                    case 15:                        /* switch 5 */
                        sp3E0 = 0xAE;
                        sp3E1 = 0xD2;
                        sp3E2 = 0xFF;
                        sp3E3 = (func_150ADA20() % 61U) + 0x96;
                        temp_fv1 = (func_150ADA68() * 20.0f) + 25.0f;
                        var_fa0 = temp_fv1;
                        if (arg0->variant != 0) {
                            var_fa0 = temp_fv1 * D_80096D84;
                        }
                        sp3DC = var_fa0;
                        spE4 = func_150ADA20();
                        func_15107700(arg5, (s16) (spE4 & 0xFF), (s16) (((func_150ADA20()) % 129U) - 0x3F), (s16) ((func_150ADA20() % 21U) + 0xA), 4, 40.0f, sp3DC, 0, 2, &sp3E0, arg8, 1);
                        break;
                    case 16:                        /* switch 5 */
                        func_150F16DC(arg5, (u8) arg0->variant, ((u8) arg0->value), (u8) arg8, 1);
                        break;
                    {
                        Game50D80Packet3D0 packet;

                    case 17:                        /* switch 5 */
                        packet.unk00 = 1;
                        packet.unk02 = 0x32;
                        packet.unk04 = 8;
                        packet.unk05 = 1;
                        packet.unk06 = -1;
                        func_151D8868(&packet.unk00, 0, (u8) arg8, 1);
                    }
                        break;
                    case 18:                        /* switch 5 */
                        if (arg5->unk1D4 != 0) {
                            f32 sp3C4;
                            Vec3f offsets[2] = { { -65.0f, 172.0f, 9.0f }, { 15.0f, 63.0f, 9.0f } };

                            func_15143134(&offsets[arg0->variant], &sp3C4, arg5->unk1D4);
                            func_15131EE4(&sp3C4, 0.646f, (u8) arg8, 0);
                        }
                        break;
                    case 19:                        /* switch 5 */
                        if (arg5->unk1D4 != 0) {
                            s32 temp_v1_24;
                            f32 sp3A0;
                            Vec3f points[8] = { { 0.0f, -14.0f, 18.0f }, { 0.0f, -14.0f, 18.0f }, { 0.0f, -14.0f, 18.0f },
                                                { 0.0f, -14.0f, 18.0f }, { -5.0f, 25.0f, -7.0f }, { -11.0f, 28.0f, -5.0f },
                                                { -4.0f, 30.0f, -4.0f }, { 3.0f, 30.0f, -8.0f } };
                            u8 bones[8] = { 7, 8, 9, 10, 13, 14, 15, 16 };

                            temp_v1_24 = arg0->variant;
                            func_15143134(&points[temp_v1_24], &sp3A0, (bones[temp_v1_24] << 6) + arg5->unk1D4);
                            func_15131EE4(&sp3A0, 6.9900002f, (u8) arg8, 0);
                        }
                        break;
                    case 20:                        /* switch 5 */
                        temp_v0_21 = &D_800C3958[arg4][arg1];
                        sp2A8 = (s16) (s32) temp_v0_21->x;
                        sp2AA = (s16) (s32) (temp_v0_21->y + 50.0f);
                        sp2AC = (s16) (s32) temp_v0_21->z;
                        func_15170B90((s32) sp298, 1, 1, 2, (u8) arg8, 0);
                        break;
                    case 21:                        /* switch 5 */
                        if (arg5 != NULL) {
                            func_1507DE4C(arg5);
                            func_15138C80(arg5, (u8) arg8, 0);
                        }
                        break;
                    case 22:                        /* switch 5 */
                        if (arg5 != NULL) {
                            func_15193660(arg5, (u8) arg8, 0);
                        }
                        break;
                    }
                    return 1;
                }
                if (id == 0x40) {
                    func_151A0A10((u8 *) arg5, 0x28, (u8) arg8, 1);
                    return 1;
                }
                if (id == 0x4D) {
                    Game50D80Smoke smoke;

                    smoke.count = (func_150ADA20() % 5U) + 5;
                    smoke.position.x = arg7->x;
                    smoke.position.y = arg7->y;
                    smoke.position.z = arg7->z;
                    smoke.unk_14 = D_80096D88;
                    smoke.unk_24 = 15.5f;
                    smoke.unk_20 = D_80096D8C;
                    smoke.unk_3C = D_80096D90;
                    smoke.unk_10 = 0x5A;
                    smoke.unk_18 = -7;
                    smoke.unk_1A = 0x2D;
                    smoke.unk_1C = -0x34;
                    smoke.unk_1E = 0x20;
                    smoke.unk_54 = 0;
                    smoke.unk_55 = 0;
                    smoke.unk_56 = 0x32;
                    smoke.unk_58 = 0x19;
                    smoke.unk_40 = D_80096D94;
                    smoke.unk_44 = D_80096D98;
                    smoke.unk_30 = 0.0f;
                    smoke.unk_34 = 0.0f;
                    smoke.unk_38 = 0.0f;
                    smoke.unk_4C = -3.0f;
                    smoke.unk_48 = 0.0f;
                    smoke.unk_50 = 6.0f;
                    func_151A6F00(&smoke.count, 1, (u8) arg8, 1);
                    return 1;
                }
                if (id == 0x4E) {
                    Game50D80Smoke smoke;

                    smoke.count = (func_150ADA20() % 6U) + 6;
                    smoke.position.x = arg7->x;
                    smoke.position.y = arg7->y;
                    smoke.position.z = arg7->z;
                    smoke.unk_14 = D_80096D9C;
                    smoke.unk_24 = D_80096DA4;
                    smoke.unk_20 = D_80096DA0;
                    smoke.unk_3C = D_80096DA8;
                    smoke.unk_10 = 0x5A;
                    smoke.unk_1A = 0xFF;
                    smoke.unk_18 = 0;
                    smoke.unk_1C = -0x40;
                    smoke.unk_1E = 0x28;
                    smoke.unk_54 = 0;
                    smoke.unk_55 = 0;
                    smoke.unk_56 = 0x32;
                    smoke.unk_58 = 0x19;
                    smoke.unk_40 = D_80096DAC;
                    smoke.unk_44 = D_80096DB0;
                    smoke.unk_30 = 0.0f;
                    smoke.unk_34 = 0.0f;
                    smoke.unk_38 = 0.0f;
                    smoke.unk_4C = -4.0f;
                    smoke.unk_48 = 0.0f;
                    smoke.unk_50 = 8.0f;
                    func_151A6F00(&smoke.count, 1, (u8) arg8, 1);
                    return 1;
                }
                if (id == 0x4F) {
                    {
                        Game50D80Packet194 packet;

                    packet.unk08 = arg7->x;
                    packet.unk0C = arg7->y;
                    packet.unk10 = arg7->z;
                    packet.unk2C = 0xF;
                    packet.unk2E = 0xA;
                    packet.unk00 = -0x14;
                    packet.unk14 = D_80096DB4;
                    packet.unk02 = 0x31;
                    packet.unk04 = -0x34;
                    packet.unk06 = 0x2B;
                    packet.unk30 = 3;
                    packet.unk18 = 17.0f;
                    packet.unk32 = 4;
                    packet.unk34 = 0x28;
                    packet.unk36 = 0x1E;
                    packet.unk38 = 0x64;
                    packet.unk3A = 0x64;
                    packet.unk3C = 0;
                    packet.unk44 = 0x10;
                    packet.unk46 = 0xF;
                    packet.unk48 = 0;
                    packet.unk1C = 2.5f;
                    packet.unk20 = D_80096DB8;
                    packet.unk24 = 25.0f;
                    packet.unk28 = D_80096DBC;
                    packet.unk40 = 0.5f;
                    func_15153F18(&packet.unk00, &packet.unk08, 0, (u8) arg8, 1);
                    }
                    return 1;
                }
                if (id == 0x24) {
                    s32 temp_v0_22;
                    s8 var_a1_5;
                    u8 var_a2;
                    f32 sp190;
                    f32 sp18C;
                    f32 sp188;
                    var_a1_5 = 0xA;
                    sp188 = arg7->x;
                    sp18C = arg7->y;
                    sp190 = arg7->z;
                    temp_v0_22 = arg0->mode;
                    if (temp_v0_22 != 0) {
                        var_a1_5 = temp_v0_22;
                    }
                    var_a2 = (u8) arg0->variant;
                    if ((s32) var_a2 >= 0xD) {
                        var_a2 = 0;
                    }
                    func_151DBAA8(&sp188, var_a1_5, var_a2, (u8) arg8, 0);
                    return 1;
                }
                if (id == 0x10) {
                    u8 var_a1_6;
                    var_a1_6 = (u8) arg0->mode;
                    if ((s32) var_a1_6 >= 0x1B) {
                        var_a1_6 = 0;
                    }
                    func_151AF4D0(arg5, var_a1_6, (u8) arg8, 0);
                    return 1;
                }
                if (id == 0x47) {
                    func_151925C4((u8 *) arg5, 0x32, (u8) arg8, 0);
                    return 1;
                }
                if (id == 0x2E) {
                    spE0 = (s32) (u8) arg8;
                    func_150C1F60((u8) arg8);
                    func_150C2290(spE0 & 0xFF);
                    func_150C2424(spE0 & 0xFF);
                    return 1;
                }
                if (id == 0x31) {
                    func_150DAE70(arg5, 0, (u8) arg8, 0);
                    return 1;
                }
                if (id == 0x33) {
                    Game50D80DispatchView265 *temp_v0_24;
                    s16 var_t0;
                    s32 temp_v0_23;
                    s32 temp_v1_25;
                    u8 var_a0_2;
                    temp_v0_23 = arg0->mode;
                    if (temp_v0_23 >= 0x10) {
                        var_a0_2 = 0xF;
                    } else {
                        var_a0_2 = temp_v0_23 & 0xFF;
                    }
                    temp_v0_24 = (Game50D80DispatchView265 *) &D_800C3958[arg4][arg1];
                    temp_v1_25 = arg0->variant;
                    var_t0 = 0x64;
                    if (temp_v1_25 != 0) {
                        var_t0 = (s16) temp_v1_25;
                    }
                    func_15148F1C(var_a0_2, arg7->x, arg7->y, arg7->z, (s32) (temp_v0_24->direction.x * D_80096DC8), (s32) ((temp_v0_24->yaw + 180.0f) * D_80096DC0), (s32) (temp_v0_24->pitch * D_80096DC0), (temp_v0_24->offset.z * D_80096DC4) + 0.5f, (s16) (s32) var_t0, (temp_v0_24->unk18 * D_80096DC4) + 1.0f, temp_v0_24->unk1C * D_80096DC4, (u8) arg8);
                    return 1;
                }
                if (id == 0x35) {
                    s32 temp_v0_25;
                    s8 var_a1_7;
                    temp_v0_25 = arg0->mode;
                    var_a1_7 = temp_v0_25;
                    if (temp_v0_25 >= 2) {
                        var_a1_7 = 1;
                    }
                    func_150DB9E0(arg5, (s32) var_a1_7, (u8) arg8);
                    return 1;
                }
                if (id == 0x26) {
                    if (arg5 == NULL) {

                    } else {
                        s32 temp_v0_26;
                        void *sp158;
                        temp_v0_26 = func_15023BB0((u32) arg0, spE0, arg1, &sp158, 1, (s32) id, 0, 0, 0, 0, arg4);
                        if (arg0->mode == 0) {
                            arg5->unk276 = 1;
                            arg5->unk282 = (s16) (temp_v0_26 - arg3);
                        }
                    }
                    return 1;
                }
                if (id == 0x27) {
                    f32 var_fv0_2;
                    f32 var_fv1;
                    s32 temp_v0_27;
                    s32 temp_v1_26;
                    s32 temp_v1_27;
                    s8 var_a3_2;
                    temp_v0_27 = arg0->mode;
                    var_fv0_2 = 1.0f;
                    var_fv1 = 30.0f;
                    var_a3_2 = 1;
                    if (temp_v0_27 != 0) {
                        var_a3_2 = temp_v0_27;
                    }
                    temp_v1_26 = arg0->variant;
                    if (temp_v1_26 != 0) {
                        var_fv0_2 = (f32) temp_v1_26 * D_80096DCC;
                    }
                    temp_v1_27 = arg0->value;
                    if (temp_v1_27 >= 0) {
                        var_fv1 = (f32) temp_v1_27;
                    }
                    func_1518B264(arg7, var_fv1, var_fv0_2, (s32) var_a3_2, (u8) arg8);
                    return 1;
                }
                if (id == 2) {
                    f32 var_fv0_3;
                    f32 var_fv1_2;
                    s32 temp_v0_28;
                    s32 temp_v1_28;
                    s32 temp_v1_29;
                    s8 var_a3_3;
                    temp_v0_28 = arg0->mode;
                    var_fv0_3 = 1.0f;
                    var_fv1_2 = 30.0f;
                    var_a3_3 = 1;
                    if (temp_v0_28 != 0) {
                        var_a3_3 = temp_v0_28;
                    }
                    temp_v1_28 = arg0->variant;
                    if (temp_v1_28 != 0) {
                        var_fv0_3 = (f32) temp_v1_28 * D_80096DD0;
                    }
                    temp_v1_29 = arg0->value;
                    if (temp_v1_29 >= 0) {
                        var_fv1_2 = (f32) temp_v1_29;
                    }
                    func_1518B2A8((f32 *) arg7, var_fv1_2, var_fv0_3, (s32) var_a3_3, 0x1EU, 0x64, (u8) arg8);
                    return 1;
                }
                if (id == 0x28) {
                    if (arg6 != NULL) {
                        func_15171600(arg6, (u8) arg8, 0);
                    } else if (arg5 != NULL) {
                        func_15171BF4((u8 *) arg5, (u8) arg8);
                    }
                    return 1;
                }
                if (id == 0x29) {
                    if (arg6 != NULL) {
                        func_15170EC4((s32) arg6, (u8) arg8, 0);
                    } else if (arg5 != NULL) {
                        func_151711C4((u8 *) arg5);
                    }
                    return 1;
                }
                if (id != 0x2A) {
                    if (id == 0x2B) {
                        func_1518B6B0(arg7->x, arg7->y, arg7->z, (u8) arg8, 0);
                        return 1;
                    }
                    if (id == 0x2C) {
                        void *sp138;
                        func_15023BB0((u32) arg0, spE0, arg1, &sp138, 1, (s32) id, 0, 0, 0, 0, arg4);
                        if (arg0->mode == 0) {

                        }
                        return 1;
                    }
                    if (id == 0x2F) {
                        if (arg5 == NULL) {

                        } else if (arg0->mode == 0) {
                            void *sp114;
                            func_1516ED68((s32) ((u8 *) arg5 - ((u8 *) D_800CC2D0)) / 812, func_15023BB0((u32) arg0, spE0, arg1, &sp114, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3, (u8) arg8, 0);
                        }
                        return 1;
                    }
                    if (id == 0x39) {
                        if (arg0->mode == 0) {
                            void *sp10C;
                            func_150C2804((s32) arg7, (s32) ((u8 *) arg7 + 4), (s32) ((u8 *) arg7 + 8), (s16) (func_15023BB0((u32) arg0, spE0, arg1, &sp10C, 1, (s32) id, 0, 0, 0, 0, arg4) - arg3), (u8) arg8, 0);
                        }
                        return 1;
                    }
                    if (id == 0x3A) {
                        s32 temp_v0_29;
                        s8 var_a1_8;
                        f32 sp108;
                        f32 sp104;
                        f32 sp100;
                        var_a1_8 = 0xA;
                        sp100 = arg7->x;
                        sp104 = arg7->y;
                        sp108 = arg7->z;
                        temp_v0_29 = arg0->mode;
                        if (temp_v0_29 != 0) {
                            var_a1_8 = temp_v0_29;
                        }
                        func_151DBAA8(&sp100, var_a1_8, 6U, (u8) arg8, 0);
                        return 1;
                    }
                    return 0;
                }
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150265CC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_50D80/func_150265CC.s")
void *func_10003C40(s32, s32, s32, s32);
s32 func_1000E134(s32);
void func_1000D96C(s32, s32, s32);
s32 func_1000E588(s32, s32, s32);
void func_1000DF68(s32, s32, s32);
s32 func_1000E46C(s32, s32, s32, s32);
s32 func_1000E654(s32, s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_1505E650(void *, u16, f32, f32, f32, f32, s32);
void func_15060F28(u8 *, s32);
void func_150F5420(s32, s32, s32, s32);
void func_15178EFC(s32);
void func_151D66F0(s32, s32);
void func_1518894C(s32, s32, s32);
void func_15188810(u8 *, s32, s32);
void func_15188AD0(s32);
void func_151557FC(s32, s32, f32);
void func_15155F90(void);
extern u8 D_80084110[];
extern u8 D_800C3C8A;
extern u16 D_800C3C8E;
extern u8 D_800C3E78;
s32 func_150238D8(Game50D80FadeOwner *, s32, u32 *, s32, s32, s32, s16 *);
s32 func_15029BB8(Game50D80Record *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, struct127 *arg5, void *arg6, f32 *arg7, s32 arg8, s32 arg9) {
    s32 vol;
    s32 len;
    Game50D80Fade *snd;
    s32 t;
    Game50D80Record *ptr;
    s32 cents;
    s32 fadeOut;
    s32 fadeIn;
    s32 flags;
    s32 frame;
    s32 delay;
    Game50D80Record *rec8;
    f32 rate;
    f32 speed;
    f32 time;
    Game50D80Record *rec2;
    s32 flag;
    s32 id;
    Game50D80Record *rec5;
    s32 time5;

    if (arg0->kind == 6 || arg0->kind == 10) {
        ptr = NULL;
        flags = 0;
        if (arg0->field4 == 0 || arg0->kind == 6) {
            if (arg0->unk_6 == 0) {
                vol = 0xFF;
            } else {
                vol = arg0->unk_6 & 0xFF;
                vol = (vol < 0) ? 0 : ((vol > 0xFF) ? 0xFF : vol);
            }
            len = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&ptr, 1, arg0->value, 1, 1, 0, 0, arg4) - arg3;
            if (arg0->kind == 6) {
                len = 0xFFFF;
            } else if (ptr == NULL) {
                len = 0xFFFF;
            }
            if (arg9 != 0 && (arg0->kind != 10 || ptr != NULL)) {
                return 1;
            }
            cents = arg0->field5 * 50;
            fadeOut = 0;
            fadeIn = 0;
            if (arg0->kind == 10) {
                t = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&ptr, 1, arg0->value, 1, 2, 0, 0, arg4);
                if (ptr != NULL) {
                    t -= arg3;
                    if (t < len) {
                        fadeIn = t;
                    }
                }
                t = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&ptr, 1, arg0->value, 1, 3, 0, 0, arg4);
                if (ptr != NULL) {
                    t -= arg3;
                    if (t < len) {
                        fadeOut = len - t;
                    }
                }
            } else if (arg0->field4 == 2) {
                flags = 0x800;
            } else {
                flags = 0x400;
            }
            snd = func_10003C40(0x10, 1, 0, 0);
            if (snd != NULL) {
                snd->event = D_800C35E8[arg4];
                snd->owner = arg4;
                snd->index = arg1;
                snd->remaining = len;
                snd->total = len;
                snd->fadeIn = fadeIn;
                snd->fadeOut = fadeOut;
                snd->level = (vol * 0x7FFF) >> 8;
                snd->enabled = arg0->kind == 10;
                func_1000FA64(arg0->value, arg7[0], arg7[1], arg7[2], snd->level, 0x7D00, 0x7918, func_150238D8, (s32)snd, 0, flags, cents);
            }
        }
    } else if (arg0->kind == 8) {
        if (arg0->field4 == 0) {
            if (arg9 != 0 && func_1000E134(arg0->value) != 0) {
                return 1;
            }
            func_1000D96C(arg0->value, 0, 0);
            // RULE-EXCEPTION: empty test, the reference loads and tests the field with nothing guarded; without it scores 1985
            // rom-evidence: 0x15029F80 lh t8,6(s0); 0x15029F84 beqzl t8 to the common return
            if (arg0->unk_6 != 0) {
            }
        } else if (arg0->field4 == 1) {
            func_1000E588(arg0->value, arg0->unk_6 * 100, 1 << (arg0->field5 + 31));
        } else if (arg0->field4 == 2) {
            func_1000DF68(arg0->value, arg0->unk_6 * 328, 1);
        // RULE-EXCEPTION: empty test, the reference compares the field with 3 and guards nothing; without it scores 415
        } else if (arg0->field4 == 3) { // rom-evidence: 0x1502A008 li at,3; 0x1502A00C beq v0,at to the common return
        } else if (arg0->field4 == 4) {
            delay = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec8, 1, arg0->value, 1, 5, 1, arg0->field5, arg4) - arg3;
            if (arg9 != 0) {
                func_1000E588(arg0->value, arg0->unk_6, 1 << (arg0->field5 + 31));
            } else {
                func_1000E46C(arg0->value, arg0->unk_6, 1 << (arg0->field5 + 31), delay);
            }
        } else if (arg0->field4 == 6) {
            delay = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec8, 1, arg0->value, 1, 7, 0, 0, arg4) - arg3;
            if (delay < 2) {
                delay = 1;
            }
            func_1000DF68(arg0->value, arg0->unk_6 * 328, delay);
        } else if (arg0->field4 == 8) {
            func_1000E654(arg0->value, arg0->unk_6 + 1, 0, -1);
        } else if (arg0->field4 == 9) {
            func_1000DE1C(arg0->value, 0);
        }
    } else if (arg0->kind == 2) {
        if (arg5 == NULL) {
            return 1;
        }
        {
            time = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec2, 0, 0, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->field4 == 0) {
                if (arg5->unk2D0 == NULL) {
                    return 1;
                }
                speed = 5.0f;
                id = arg0->value;
                if (arg0->unk_6 > 0) {
                    speed = arg0->unk_6 - 1;
                }
                if (arg3 == D_800C3C8E) {
                    speed = 0.0f;
                }
                if (arg9 != 0) {
                    speed = 0.0f;
                }
                if (rec2 != NULL) {
                    flag = !rec2->field4;
                    if (rec2->field4 == 1 && rec2->field5 == 1) {
                        flag = 1;
                    }
                } else {
                    flag = 1;
                }
                if (id != arg5->unk84.uh) {
                    func_1505E650(arg5, id, 1.0f, speed, 0.0f, 0.0f, flag);
                }
                if (time > 0.0f) {
                    rate = 2.0f * (arg5->unk2D0->unk18 / time);
                } else {
                    rate = 0.0f;
                }
                if (arg0->field5 != 0) {
                    rate = 0.0f;
                }
                func_1505E650(arg5, id, rate, speed, 0.0f, 0.0f, flag);
            }
        }
    } else if (arg0->kind == 5) {
        if (arg0->value == 1) {
            if (arg0->field4 == 0) {
                time5 = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec5, 1, arg0->value, 0, 0, 0, 0, arg4) - arg3;
                if (arg9 != 0) {
                    time5 = 0;
                }
                func_1517EE40(D_80084110[arg0->field5 * 3 + 0], D_80084110[arg0->field5 * 3 + 1], D_80084110[arg0->field5 * 3 + 2], time5, !arg0->unk_6, 0);
                D_800C3C8A = !arg0->unk_6;
            } else if (arg9 != 0) {
                Game50D80Record *last;
                s32 lastTime;

                func_15023DE0((void **)&last, (void **)&rec5, NULL, &lastTime, arg1, arg0->kind, 1, arg0->value, 1, 0, D_800C35B0[arg4], arg4);
                if (last != NULL) {
                    func_1517EE40(D_80084110[last->field5 * 3 + 0], D_80084110[last->field5 * 3 + 1], D_80084110[last->field5 * 3 + 2], 0, !last->unk_6, 0);
                    D_800C3C8A = !last->unk_6;
                }
            }
        } else if (arg0->value == 4) {
            if (arg5 != NULL) {
                if (arg9 == 0) {
                    s32 anim;

                    anim = (arg5->id == 0x4B) ? 2 : -1;
                    if (anim != -1) {
                        if (arg0->field4 == 0) {
                            frame = -1;
                        } else {
                            frame = arg0->field4 - 1;
                        }
                        func_1503DE70(arg5, anim, frame);
                    }
                } else {
                    func_15060F28((u8 *)arg5, 1);
                }
            }
        } else if (arg0->value == 0x5C) {
            if (arg0->field4 == 0 && arg9 == 0) {
                Game50D80Record *rec5C;
                s32 start;
                s32 end;
                s32 total;

                total = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec5C, 1, arg0->value, 1, 1, 1, arg0->field5, arg4);
                start = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec5C, 1, arg0->value, 1, 2, 1, arg0->field5, arg4) - arg3;
                if (rec5C == NULL) {
                    start = 0;
                }
                end = total - func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec5C, 1, arg0->value, 1, 3, 1, arg0->field5, arg4);
                if (rec5C == NULL) {
                    end = 0;
                }
                func_150F5420(start, total - arg3 - end - start, end, arg0->field5);
            }
        } else if (arg0->value == 0x56) {
            if (arg0->field4 == 0) {
                if (arg9 == 0) {
                    func_15178EFC(3);
                }
            } else if (arg9 != 0) {
                func_15178EFC(2);
            } else if (arg0->field5 == 0) {
                func_15178EFC(0);
            } else {
                func_15178EFC(1);
            }
        } else if (arg0->value == 0x76) {
            s32 mode;

            if (arg0->field4 == 1) {
                mode = 0;
            } else if (arg0->field5 == 1) {
                mode = 2;
            } else {
                mode = 1;
            }
            func_151D66F0(arg0->unk_6, mode);
        } else if (arg0->value == 0x2D) {
            s32 time2D;
            Game50D80Record *rec2D;

            time2D = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec2D, 1, arg0->value, 0, 0, 0, 0, arg4) - arg3;
            if (arg6 != NULL) {
                if (arg0->field4 == 0) {
                    func_1518894C((s32)arg6, time2D, arg0->field5);
                // RULE-EXCEPTION: empty test, the reference tests arg9 and guards nothing; without it scores 1330
                } else if (arg9 != 0) { // rom-evidence: 0x1502A788 lw t6,0xF4(sp); 0x1502A7A4 beql t6,zero to the common return
                }
            } else if (arg5 != NULL) {
                if (arg0->field4 == 0) {
                    func_15188810((u8 *)arg5, time2D, arg0->field5);
                } else if (arg9 != 0) {
                    func_15188AD0((s32)arg5);
                }
            }
        } else if (arg0->value == 0x57) {
            if (arg0->field4 == 0) {
                s32 time57;
                Game50D80Record *rec57;

                time57 = func_15023BB0((u32)arg0, arg0->kind, arg1, (void **)&rec57, 1, arg0->value, 0, 0, 0, 0, arg4) - arg3;
                func_151557FC(0, time57, 0.0f);
            } else if (arg9 != 0) {
                D_800C3E78 = 0;
                func_15155F90();
            }
        }
    } else {
        return 0;
    }
    return 1;
}



extern u8 D_800C35E8[];
extern Game50D80DispatchEntry *D_800C35F0[];
extern Game50D80DispatchState *D_800C3958[];
extern u8 D_800C3C88;
void *func_15083E90(u8);
s32 func_1502460C(Game50D80Command *, s32, s32, s32, s32, Game50D80Actor *, Game50D80Target *, void *, s32);
s32 func_150265CC(void *, s32, s32, s32, s32, void *, void *, void *, s32);
s32 func_15029BB8(Game50D80Record *, s32, s32, s32, s32, struct127 *, void *, f32 *, s32, s32);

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

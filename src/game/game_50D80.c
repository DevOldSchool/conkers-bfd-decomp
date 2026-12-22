#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_50D80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * Original object compiled with a raised -Olimit. The limit that matters here is
 * as1's, not uopt's: uopt optimises both large functions at the default limit and
 * prints no warning, but as1 stops filling delay slots across blocks in a function
 * over its own, lower default. The ROM's func_1502460C has those fills. as1 emits
 * them from a limit between 520 and 530 for it, and between 630 and 640 for
 * func_150265CC. Approved 2026-12-22; evidence in the boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

void func_150238D0(void) {

}
typedef struct {
    f32 x, y, z;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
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

typedef struct Game50D80CommandFields {
    s8 type;
    u8 pad1;
    s16 id;
    s8 mode;
    s8 variant;
    s16 value;
} Game50D80CommandFields;

typedef struct Game50D80Colors {
    u8 rgb[3][3];
} Game50D80Colors;

typedef struct Game50D80Colors2 {
    u8 rgb[2][3];
} Game50D80Colors2;

typedef struct Game50D80Ids {
    s32 ids[4];
} Game50D80Ids;

typedef struct Game50D80Message {
    u8 pad0[4];
    s32 flags;
    u8 *text;
    u8 active;
    u8 padD[0xF];
    void *x;
    void *y;
    void *z;
    s16 unk_28;
    s16 unk_2A;
    u8 rgb[3];
    u8 unk_2F;
    u8 pad30[4];
    void *resource;
} Game50D80Message;

typedef struct Game50D80ActorLink {
    u8 pad0[0x17];
    u8 unk_17;
    s16 unk_18;
    u8 pad1A[0xD];
    s8 unk_27;
    u8 pad28[0x26];
    s8 unk_4E;
} Game50D80ActorLink;

typedef struct Game50D80Actor {
    u8 pad0[4];
    u8 type;
    u8 unk_5;
    u8 pad6[0x1A];
    f32 unk_20;
    f32 unk_24;
    u8 pad28[0x13];
    u8 unk_3B;
    f32 unk_3C;
    u8 pad40[0x1C];
    u32 unk_5C;
    u8 pad60[5];
    u8 unk_65;
    u8 pad66[2];
    s8 unk_68[4];
    s8 unk_6C[0x28];
    s32 unk_94;
    u8 pad98[4];
    s32 unk_9C;
    void *unk_A0;
    u8 unk_A4;
    u8 unk_A5[3];
    u8 padA8;
    s8 unk_A9;
    u8 padAA[0x1E];
    f32 unk_C8;
    s16 unk_CC;
    u8 padCE[0x2A];
    s32 unk_F8;
    u8 padFC[5];
    u8 unk_101;
    u8 pad102[0x22];
    s8 unk_124;
    u8 pad125[0xF];
    s8 unk_134;
    s8 unk_135;
    u8 pad136[6];
    s8 unk_13C;
    u8 pad13D[0x8C];
    s8 unk_1C9;
    u8 pad1CA[0x35];
    u8 unk_1FF;
    u8 pad200;
    s8 unk_201;
    u8 pad202[4];
    u8 unk_206;
    u8 pad207;
    s8 unk_208;
    u8 pad209[0xDB];
    s32 unk_2E4[3];
    u8 pad2F0[0x2C];
    Game50D80ActorLink *link;
    u8 pad320[0xC];
} Game50D80Actor;

typedef struct Game50D80Object {
    u8 pad0[0x6E];
    u8 unk_6E;
    u8 pad6F[4];
    u8 unk_73;
    u8 pad74[8];
    s32 unk_7C;
    s32 unk_80;
    s32 unk_84;
} Game50D80Object;

typedef struct Game50D80Bone {
    u8 pad0[0x18];
    s16 unk_18;
    s16 unk_1A;
} Game50D80Bone;

typedef struct Game50D80Pad8 {
    u8 pad0[8];
    s8 unk_8;
} Game50D80Pad8;

typedef struct Game50D80Model {
    u8 pad0[6];
    s16 unk_6;
} Game50D80Model;

typedef struct Game50D80ActorRef {
    Game50D80Actor *actor;
    u8 type;
} Game50D80ActorRef;

void func_10011FB0(s32);
void func_15023440(void *, s32);
void *func_150234A4(s32, s32);
void func_1501C730(s32, s32, s32, s32, s32);
void *func_1503195C(void *, s32, s32);
s32 func_15053430(u8 *);
void func_1505959C(void *, s32, void *);
void func_15060F28(u8 *, s32);
void func_15073F1C(void);
s32 func_15083568(s32, s32, f32, s32);
void func_150836CC(void *, s32);
void func_15093818(s32);
void func_150B648C(u8);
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
void *func_1516D378(void *);
void *func_1516D3C4(void *);
void func_1517F488(s32, s32, s32, s32, s32, s32);
void func_1517F720(s32, s32, s32, s32, s32);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
u8 *func_1519003C(u8 *, s32 *);
void func_15190518(void *);
void func_15191B8C(void *, u8);
s32 func_1519D030(void *, s32, s16, u8, u8, s32);
void func_151A9390(u8, u8, void *, f32 *, f32, f32, s16, u8, s32);
s32 func_151BE850(Vec3f *, f32, u8, u8, u8, s32, s32);
void func_151C970C(s32, void *);
void func_151C9DE8(s32, u8, s8, u8, s32);
void func_151C9ED4(void *);
void func_151CD35C(s32);
void func_151CD394(s32);
void func_151DE7D4(void);
void func_151E53E8(s32);
void func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1507E7E4(void *, u8, u8, u16, s32);
void func_1507EB4C(void *, s32);
void func_150B7220(s32, s32, s32, s32);
void *func_1516A7B0(s32, s32, s32, s32, void *, s32);
void *func_1518D1C0(void *, s16, s16, u8, u8, s32, void *);

extern s8 D_800E0BF4;
extern u8 D_800BEAAB;
extern s32 D_80090214[];
extern u8 **D_800C35E0[];
extern Game50D80DispatchEntry *D_800C35F0[];
extern u8 D_800C35F8;
extern u8 D_800DBFF4;
extern struct108 *D_800DBFF0;
extern Game50D80Pad8 *D_800B0DF0;
extern Game50D80Model *D_800D1C90[];
extern Game50D80Actor D_800CC2D0[];
extern s32 D_80041FDC;
extern s32 D_800BE9E8;
extern s8 D_800BE9ED;
extern s32 D_800BE9F0;
extern s8 D_800BEA0C;
extern s8 D_800C35C2;
extern s8 D_800C35C3;
extern f32 D_800C364C;
extern f32 D_800C3650;
extern u8 D_800C3654[];
extern u8 D_800C3656[];
extern u8 D_800C3658[];
extern u8 D_800C365A[];
extern u8 D_800C365C[];
extern u8 D_800C365E[];
extern u8 D_800C3660[];
extern s8 D_800C3662;
extern f32 D_800C3674;
extern f32 D_800C3678;
extern s32 D_800C367C;
extern u8 D_800C3680;
extern s8 D_800C3681;
extern s8 D_800C3682;
extern s8 D_800C3683;
extern u8 D_800C3C8B;
extern u8 D_800C3C8D;
extern u8 D_800C3C9D;
extern s16 D_800C3C9E;
extern u8 D_800C3E78;
extern void *D_800D154C;
extern s8 D_800D18D0;
extern s32 D_800D2450;
typedef struct Game50D80Entry34 {
    u8 pad0[0x34];
} Game50D80Entry34;
extern Game50D80Entry34 *D_800D3098;
extern u8 D_800D9890;
extern f32 D_800D9B1C;
extern f32 D_800D9B20;
extern u8 D_800DBEAC;
extern s16 D_800DDE08;
extern s16 D_800DDE10;
extern void *D_800DDE18;
extern u8 D_800DDE40;
extern void *D_800DDE44;
extern void *D_800DDE48;
extern void *D_800DDE4C;

/*
 * This unit's .data section runs from 0x80084110 to 0x8008415A plus end-of-object padding to
 * 0x80084160 (one end fixed): this table, func_1502460C's four local initialisers (0x80084118,
 * 0x80084124, 0x8008412C, 0x8008413C) and func_150265CC's colours (0x80084148).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80084110[6] = { 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF };

s32 func_1502460C(Game50D80Record *record, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                  Game50D80Actor *actor, Game50D80Object *object, void *state, s32 flag) {
    if (D_800E0BF4 != 0 && (record->kind == 7 || record->kind == 0xE || record->kind == 0xF ||
                            record->kind == 0x10 || record->kind == 0x12)) {
        s32 index;
        Game50D80Message *message;
        u8 *text;
        u8 colors[3][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xA0 }, { 0x3C, 0x3C, 0x3C } };
        s32 create;

        if ((record->kind == 7 && D_800BEAAB != 0) || (record->kind == 0xE && D_800BEAAB != 4) ||
            (record->kind == 0xF && D_800BEAAB != 2) || (record->kind == 0x10 && D_800BEAAB != 3) ||
            (record->kind == 0x12 && D_800BEAAB != 1)) {
            return 1;
        }
        if (record->field4 == 0) {
            create = 1;
        } else {
            create = 0;
        }
        message = func_150234A4(arg1, create);
        if (message != NULL) {
            if (record->field4 == 0) {
                if (message->active) {
                    func_1516D2E0(message->resource);
                }
                text = D_800C35E0[arg4][record->value];
                if (*text == 0xBE) {
                    message->flags = 0x8013;
                    text++;
                } else if (*text == 0xBF) {
                    message->flags = 0x8019;
                    text++;
                } else {
                    message->flags = 0x8011;
                }
                message->text = text;
                message->unk_2A = 100;
                message->active = 1;
                message->unk_28 = 0;
                message->x = &D_800C3958[arg4][arg1].unk_C;
                message->y = &D_800C3958[arg4][arg1].unk_10;
                message->unk_2F = 1;
                message->z = &D_800C3958[arg4][arg1].unk_14;
                message->rgb[0] = colors[record->field5][0];
                message->rgb[1] = colors[record->field5][1];
                message->rgb[2] = colors[record->field5][2];
                if (record->field5 == 2) {
                    message->flags |= 0x40000;
                }
                message->resource = func_1516A7B0(0, 0, 0, 0, &message->flags, flag);
            } else if (record->field4 == 1) {
                func_15023440(message, record->field5);
            } else {
                if (record->field5 == 0) {
                    message->resource = func_1516D378(message->resource);
                } else {
                    message->resource = func_1516D3C4(message->resource);
                }
                if (record->unk_6 != 0) {
                    index = record->unk_6 - 1;
                    message->rgb[0] = colors[index][0];
                    message->rgb[1] = colors[index][1];
                    message->rgb[2] = colors[index][2];
                    if (index == 2) {
                        message->flags |= 0x40000;
                    } else {
                        message->flags &= ~0x40000;
                    }
                }
            }
        }
    } else if (record->kind == 0xC) {
        void *event;
        s32 time;

        if (record->value != 0) {
            if (record->unk_6 != 0) {
                func_1507EB4C(actor, record->value);
            } else {
                if (record->field5 != 0) {
                    time = 0xFFFF;
                } else {
                    time = func_15023BB0((u32)record, record->kind, arg1, &event, 0, 0, 0, 0, 0, 0, arg4) - arg3;
                }
                func_1507E7E4(actor, record->value, 3, time, record->field4);
            }
        }
    } else if (record->kind == 0xD) {
        Game50D80Bone *bone;

        if (actor == NULL) {
            return 1;
        }
        if (record->field4 == 0) {
            func_15083568((s32)actor, record->value + 1, 1.0f, 0);
        } else if (record->field4 == 1) {
            func_150836CC(actor, record->value + 1);
        } else {
            bone = func_1503195C(actor, record->value + 1, 0);
            if (bone != NULL) {
                if (record->field4 == 2) {
                    bone->unk_18 = D_80090214[record->field5];
                } else if (record->field4 == 3) {
                    bone->unk_1A = D_80090214[record->field5];
                }
            }
        }
    } else if (record->kind == 4) {
        void *event;
        s32 rate;

        if (actor == NULL) {
            return 1;
        }
        rate = (func_15023BB0((u32)record, record->kind, arg1, &event, 0, 0, 0, 0, 0, 0, arg4) - arg3) / 2;
        if (rate >= 0x100) {
            rate = 0xFF;
        } else if (rate == 0) {
            rate = 1;
        }
        if (record->field4 == 0) {
            actor->unk_134 = record->value;
            actor->unk_135 = rate;
        }
    } else if (record->kind == 3) {
        if (record->value >= D_800C363A[arg4]) {
            return 1;
        }
        if (D_800C35F0[arg4][record->value].kind == 1 && D_800C35F8 != record->value) {
            D_800C35F8 = record->value;
            D_800DBFF4 = 4;
            D_800DBFF0->unk5F0 |= 4;
        }
    } else if (record->kind == 9) {
        if (actor == NULL) {
            return 1;
        }
        actor->unk_6C[record->field4] = record->value + 0xA;
    } else if (record->kind == 1) {
        s32 value;

        if (actor == NULL) {
            return 1;
        }
        value = record->value;
        if (value == 0) {
            value = 0xFF;
        }
        actor->unk_1C9 = value;
    } else if (record->kind == 5) {
        if (record->value == 0x3B) {
            if (record->field4 == 0) {
                D_800DDE18 = &D_800C3958[arg4][arg1].unk_28;
            } else {
                D_800DDE18 = NULL;
            }
        } else if (record->value == 8) {
            D_800C3656[arg4] = !record->field4;
        } else if (record->value == 9) {
            D_800C3658[arg4] = !record->field4;
        } else if (record->value == 0xD) {
            D_800C3654[arg4] = !record->field4;
        } else if (record->value == 0x12) {
            D_800C365A[arg4] = !record->field4;
        } else if (record->value == 0x13) {
            D_800C365C[arg4] = record->field4;
        } else if (record->value == 0x15) {
            D_800C365E[arg4] = !record->field4;
        } else if (record->value == 0x14) {
            if (actor == NULL) {
                return 1;
            }
            if (record->field4 == 0) {
                func_15053430((u8 *)actor);
            } else {
                func_15060F28((u8 *)actor, 0);
            }
        } else if (record->value == 0x41) {
            u8 tint[2][3] = { { 0xFF, 0x00, 0x00 }, { 0x00, 0x00, 0x00 } };

            if (actor == NULL) {
                return 1;
            }
            if (record->field4 == 0) {
                actor->unk_A5[0] = tint[record->field5][0];
                actor->unk_A5[1] = tint[record->field5][1];
                actor->unk_A5[2] = tint[record->field5][2];
                actor->unk_A4 = 1;
                actor->unk_A0 = &D_800C3958[arg4][arg1].unk_30;
            } else {
                actor->unk_A4 = 0;
                actor->unk_A0 = NULL;
            }
        } else if (record->value == 0x44) {
            s32 mode;
            s32 value;

            if (record->field5 != 0) {
                value = record->unk_6;
                mode = 2;
            } else {
                value = 0;
                mode = 1;
            }
            func_1501C730(mode, record->field4, value, 0, 0);
        } else if (record->value == 0x17) {
            if (actor == NULL) {
                return 1;
            }
            actor->unk_1FF = !record->field4;
            if (actor->unk_1FF) {
                actor->unk_1FF += record->field5;
            }
            if (record->field4 == 0) {
                actor->unk_201 = record->unk_6;
            }
        } else if (record->value == 0x16) {
            if (actor == NULL) {
                return 1;
            }
            actor->unk_206 = !record->field4;
            if (actor->unk_206) {
                actor->unk_206 += record->field5;
            }
            if (record->field4 == 0) {
                actor->unk_208 = record->unk_6;
            }
        // RULE-EXCEPTION: empty test, the reference compares the value with 0x18 and returns handled; without it scores 8898
        } else if (record->value == 0x18) { // rom-evidence: 0x15025004 li at,24; 0x15025008 beq s0,at to the common return
        } else if (record->value == 0x1D) {
            if (D_800C35F0[arg4][arg1].kind == 3 && object != NULL) {
                if (record->field4 == 0) {
                    object->unk_6E = 1;
                } else {
                    object->unk_6E = 0;
                }
            }
        } else if (record->value == 0x1E) {
            D_800C35C2 = record->field4 + 1;
            D_800C35C3 = D_800BE9F0;
        } else if (record->value == 3) {
            Game50D80Object *target;

            target = func_151149AC(record->unk_6);
            if (target == NULL) {
                return 1;
            }
            target->unk_73 &= ~3;
            if (record->field5 == 0) {
                target->unk_73 |= 2;
            } else {
                target->unk_73 |= 1;
            }
        } else if (record->value == 0x6C) {
            switch (record->field4) {
            case 0: {
                Vec3f position;

                position.x = D_800C3958[arg4][arg1].x;
                position.y = D_800C3958[arg4][arg1].y;
                position.z = D_800C3958[arg4][arg1].z;
                func_151BE850(&position, D_800C3958[arg4][arg1].unk_10, 1, 0, 2, 0xFF, 1);
            } break;
            case 1: {
                f32 position[3];

                position[0] = D_800C3958[arg4][arg1].x;
                position[1] = D_800C3958[arg4][arg1].y;
                position[2] = D_800C3958[arg4][arg1].z;
                func_151A9390(5, 1, NULL, position, -10000.0f, 100.0f, -1, flag, 1);
            } break;
            case 2:
                func_151494E0(NULL, record->field5 ? 0x2B : 0x2C);
                break;
            case 3:
                if (record->field5) {
                    func_1515F170(1, 0);
                    func_1515F170(2, 1);
                } else {
                    func_1515F170(1, 1);
                    func_1515F170(2, 0);
                } break;
            case 4:
                func_151645C4(record->field5);
                break;
            case 5:
                func_151616D0(0x28, 0x17, 0);
                break;
            case 6:
                func_151CD35C(record->field5);
                break;
            case 7:
                func_1515F170(3, record->field5 ? 0 : 1);
                break;
            case 8:
                func_150B648C(record->field5);
                break;
            case 9: {
                u8 i;
                const s32 ids[4] = { 0x12, 0x13, 0x14, 0x15 };

                for (i = 0; i < 4; i++) {
                    func_151C970C(2, &D_800D3098[ids[i]]);
                }
            } break;
            case 10:
                func_151C9DE8((s32)D_800DBFF0, 0, arg1, flag, 1);
                break;
            case 11:
                func_151C9ED4(D_800DBFF0);
                break;
            case 12:
                func_150E0300();
                break;
            case 13:
                func_150FAD28();
                break;
            case 14:
                func_150F5340();
                break;
            case 15:
                func_150FAA40(0xFF, 1);
                break;
            case 16:
                func_15169040(0, 0x4E);
                break;
            case 17:
                func_15169040(0, 0x4F);
                break;
            case 18:
                func_151CD394(record->field5);
                break;
            case 19:
                func_1515F170(0xB, 0);
                break;
            case 20:
                if (actor != NULL) {
                    func_15190518(actor);
                    func_1518F45C(0, 0x49);
                } break;
            case 21:
                func_151494E0(NULL, record->field5 ? 0x55 : 0x56);
                break;
            case 22:
                if (actor != NULL) {
                    func_151937F4(actor, 0xFF, 1);
                } break;
            case 23:
                if (actor != NULL) {
                    Game50D80ActorRef ref;

                    ref.actor = actor;
                    ref.type = actor->unk_3B;
                    func_15191B8C(&ref, 0x50);
                } break;
            }
        } else if (record->value == 0x6E) {
            u8 *list;
            s32 count;

            list = func_1519003C((u8 *)actor, &count);
            if (list != NULL && record->unk_6 < count) {
                func_1518F51C(actor, list[record->unk_6], -1, -1, -1, -1, 0, 0, 0xFF, 1);
            }
        } else if (record->value == 5) {
            s32 slot;
            void *event;
            s32 time;
            s32 sounds[4] = { 13, 14, 15, 16 };
            u8 volume;

            if (record->field4 == 0) {
                slot = record->field5;
                if (slot >= 4) {
                    slot = 3;
                }
                time = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 0, 0, 1,
                                     record->field5, arg4) - arg3;
                if (record->unk_6 != 0) {
                    time = 0x3E7;
                    volume = 0xFF;
                } else {
                    volume = flag;
                }
                func_1518D1C0(actor, sounds[slot], time, 0, volume, 0, "Cutscene 1");
            }
        } else if (record->value == 0x36) {
            if (record->field4 == 0) {
                func_1519D030(actor, 0, 0x12C, 0, flag, 0);
            } else if (record->field4 == 1) {
                Game50D80ActorRef ref;

                ref.actor = actor;
                ref.type = actor->unk_3B;
                func_15147D64((s32)&ref, 7);
            }
        } else if (record->value == 0x30) {
            u8 anim;

            if (actor == NULL) {
                return 1;
            }
            switch (record->field4) {
            case 0:
                anim = 0xC;
                break;
            case 1:
                anim = 4;
                break;
            case 2:
                anim = 7;
                break;
            case 3:
                anim = 0xA;
                break;
            default:
                anim = 0xC;
                break;
            }
            func_1514D3B0(actor, 0xD, anim, 0);
        } else if (record->value == 0x46) {
            if (record->field4 != 0) {
                func_150C5C74(actor);
            } else {
                func_150C5C9C(actor);
            }
        } else if (record->value == 0x25) {
            if (record->field4 != 0) {
                D_800C364C = record->field4;
            } else {
                D_800C364C = D_800D9B20;
            }
            func_1510B458(0, D_800C364C, D_800C3650);
        } else if (record->value == 0x58) {
            if (record->unk_6 != 0) {
                D_800C3650 = record->unk_6 * 10;
            } else {
                D_800C3650 = D_800D9B1C;
            }
            func_1510B458(0, D_800C364C, D_800C3650);
        } else if (record->value == 0x3C) {
            s32 mask;

            if (actor != NULL) {
                mask = record->field4;
                mask <<= 16;
                mask |= record->unk_6;
                if (record->field5 == 0) {
                    actor->unk_94 = mask;
                } else if (record->field5 == 1) {
                    actor->unk_94 |= mask;
                } else {
                    actor->unk_94 &= ~(mask | 1);
                }
            }
        } else if (record->value == 0x3D) {
            s32 slot;

            if (actor != NULL) {
                if (record->field4 == 0) {
                    slot = func_15083FB0(record->unk_6);
                    if (slot != -1) {
                        actor->unk_101 |= 4;
                        actor->unk_65 = slot + 1;
                        actor->unk_5C = record->field5;
                    }
                } else {
                    actor->unk_65 = 0;
                }
            }
        } else if (record->value == 0x42) {
            if (record->field4 == 0) {
                D_800D9890 = 1;
            } else if (record->field4 == 1) {
                D_800D9890 = 4;
            } else if (record->field4 == 3) {
                D_800D9890 = 2;
            } else if (record->field4 == 4) {
                D_800D9890 = 5;
            } else if (record->field4 == 5) {
                D_800D9890 = 6;
            } else if (record->field4 == 6) {
                D_800D9890 = 7;
            } else if (record->field4 == 7) {
                D_800D9890 = 8;
            } else if (record->field4 == 8) {
                D_800D9890 = 9;
            } else if (record->field4 == 9) {
                D_800D9890 = 10;
            }
        } else if (record->value == 0x43) {
            if (record->field4 == 0) {
                s32 time;
                void *event;

                time = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 0, 0, 0, 0, arg4) - arg3;
                func_150B7220(D_800C3958[arg4][arg1].unk_24, D_800C3958[arg4][arg1].unk_28, time, flag);
            }
        } else if (record->value == 0x45) {
            s32 time;
            void *event;

            if (record->field4 == 0) {
                time = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 0, 0, 0, 0, arg4) - arg3;
                func_151A4FD0(0, time, 0xFF, 0, 0, D_800BE9E8, 0, 0);
            }
        } else if (record->value == 0x49) {
            if (actor != NULL) {
                if (record->field4 < 3) {
                    actor->unk_2E4[record->field4] = record->unk_6;
                }
            }
        } else if (record->value == 0x4B) {
            if (actor != NULL) {
                actor->unk_9C = (record->unk_6 & 0xFFFF) | ((record->field5 & 0xFF) << 16) | ((record->field4 & 0xFF) << 24);
            }
        } else if (record->value == 0x4A) {
            if (record->field4 == 0) {
                func_10011FB0(record->field5);
            } else {
                func_10011FB0(0);
            }
        } else if (record->value == 0x54) {
            D_800C3660[arg4] = ~record->field4;
        } else if (record->value == 0x55) {
            func_150C851C(record->field4);
        } else if (record->value == 0x59) {
            D_800C3C8B = 1;
        } else if (record->value == 0x5A) {
            D_800C3E78 = actor - D_800CC2D0;
            if (actor->type == 0x53) {
                actor->unk_124 = 0;
                func_15052F9C(actor, 156.0f, 1, 4, 0, 0xA, 0xFF, 0, 1, 0);
            } else if (actor->type == 0x28) {
                actor->unk_124 = 0;
                func_15052F9C(actor, 180.0f, 5, 0x44, 1, 1, 0xFF, 0, 1, 0);
            } else if (actor->type == 0x21) {
                actor->unk_124 = 0;
                func_15052F9C(actor, 156.0f, 0x19, 4, 0, 0xF, 0xFF, 0, 1, 0);
            }
        } else if (record->value == 0x71) {
            D_800CC2D0[0].unk_CC = 0;
            D_800CC2D0[0].link->unk_4E = 0;
            D_800CC2D0[0].unk_65 = 0;
            D_800CC2D0[0].link->unk_27 = 0;
            D_800CC2D0[0].unk_F8 &= ~0x01000000;
            if (actor != NULL) {
                actor->unk_13C = 0;
            }
        } else if (record->value == 0x37) {
            s32 time;
            void *event;
            s32 alpha;
            u8 glow[3][3] = { { 0xFF, 0x00, 0x00 }, { 0x00, 0x35, 0x46 }, { 0xFF, 0xFF, 0xFF } };

            time = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 0, 0, 0, 0, arg4) - arg3;
            if (record->field4 == 0) {
                if (record->unk_6 != 0) {
                    alpha = record->unk_6;
                } else {
                    alpha = 0x7F;
                }
                func_1517F488(glow[record->field5][0], glow[record->field5][1], glow[record->field5][2],
                              alpha, time, 0);
            } else {
                D_800DDE10 = 0;
            }
        } else if (record->value == 0x38) {
            s32 time;
            void *event;
            s32 speed;

            time = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 0, 0, 0, 0, arg4) - arg3;
            if (record->field4 == 0) {
                if (record->unk_6 != 0) {
                    speed = record->unk_6;
                } else {
                    speed = 4;
                }
                func_1517F720(record->field5, time, speed, 0x7F, 1);
            } else {
                D_800DDE08 = 0;
            }
        } else if (record->value == 0x5C) {
            if (record->field4 == 0) {
                void *event;
                s32 end;
                s32 start;
                s32 fade;

                end = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 1, 1, 1, record->field5, arg4);
                start = func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 1, 2, 1, record->field5, arg4) - arg3;
                if (event == NULL) {
                    start = 0;
                }
                fade = end - func_15023BB0((u32)record, record->kind, arg1, &event, 1, record->value, 1, 3, 1, record->field5, arg4);
                if (event == NULL) {
                    fade = 0;
                }
                if (D_800BE9F0 == 0x18) {
                    func_150F5420(start, end - arg3 - fade - start, fade, record->field5);
                } else if (D_800BE9F0 == 0x21) {
                    func_1510A930(start, end - arg3 - fade - start, fade);
                }
            }
        } else if (record->value == 0x62) {
            D_800B0DF0->unk_8 = 0;
        } else if (record->value == 0x7C) {
            D_800C3681 = !record->field4;
        } else if (record->value == 0x84) {
            D_800C3682 = !record->field4;
        } else if (record->value == 0x85) {
            D_800C3683 = !record->field4;
        } else if (record->value == 0x63) {
            D_80041FDC = record->unk_6;
        } else if (record->value == 0x64) {
            if (record->field4 == 0) {
                D_800DDE40 = 1;
                D_800DDE44 = &D_800C3958[arg4][arg1].unk_28;
                D_800DDE48 = &D_800C3958[arg4][arg1].unk_24;
                D_800DDE4C = &D_800C3958[arg4][arg1].unk_2C;
            } else {
                D_800DDE40 = 0;
            }
        } else if (record->value == 0x66) {
            // RULE-EXCEPTION: empty test, the reference loads and tests the field with nothing guarded; without it scores 1780
            // rom-evidence: 0x15026170 lb t7,4(s2); 0x15026174 bnel t7,zero to the common return
            if (record->field4 == 0) {
            }
        } else if (record->value == 0x67) {
            func_151DE7D4();
        } else if (record->value == 0x73) {
            func_151E53E8(0);
        } else if (record->value == 0x69) {
            if (actor != NULL) {
                if (record->field4 == 0) {
                    actor->unk_24 = 4.0f;
                    actor->unk_20 = 20.0f;
                } else if (record->field4 == 1) {
                    actor->unk_24 = 0.0f;
                    actor->unk_20 = 0.0f;
                } else if (record->field4 == 2) {
                    func_150836CC(actor, 0x11);
                    actor->unk_A9 = 0;
                } else if (record->field4 == 3) {
                    D_800C3E78 = actor - D_800CC2D0;
                    D_800CC2D0[0].unk_13C = D_800C3E78 + 100;
                    D_800CC2D0[0].unk_3C = 0.0f;
                    D_800CC2D0[0].link->unk_18 = 0;
                    func_1505959C(actor, 0, &D_800C3E78);
                    actor->unk_5C = 9;
                    actor->unk_65 = 1;
                    actor->unk_101 |= 4;
                } else if (record->field4 == 4) {
                    D_800CC2D0[0].link->unk_17 = 1;
                } else if (record->field4 == 5) {
                    D_800D154C = actor;
                    func_15073F1C();
                } else if (record->field4 == 6) {
                    actor->link->unk_4E = 0;
                }
            }
        } else if (record->value == 0x6A) {
            D_800C3674 = record->unk_6;
        } else if (record->value == 0x7A) {
            D_800C367C = record->field5 * 60;
            D_800C3678 = record->unk_6;
        // RULE-EXCEPTION: empty test, the reference compares the value with 0x6B and returns handled; without it scores 415
        } else if (record->value == 0x6B) { // rom-evidence: 0x1502634C li at,107; 0x15026350 beq s0,at to the common return
        } else if (record->value == 0x6D) {
            D_800C3662 = !record->field4;
        } else if (record->value == 0x74) {
            D_800BEA0C = record->field5;
        } else if (record->value == 0x6F) {
            if (actor != NULL) {
                actor->unk_68[record->field4] = record->field5;
            }
        } else if (record->value == 0x70) {
            D_800C3C8C = 1;
        } else if (record->value == 0x72) {
            if (actor != NULL) {
                actor->unk_C8 = D_800D1C90[actor->type]->unk_6;
            }
        } else if (record->value == 0x78) {
            D_800C3C8D = 1;
        } else if (record->value == 0x79) {
            if (object != NULL) {
                object->unk_84 = 0;
                object->unk_80 = 0;
                object->unk_7C = 0;
            }
        } else if (record->value == 0x7B) {
            if (D_800BE9F0 == 0x1D) {
                D_800C3680 = 1;
            }
        } else if (record->value == 0x7D) {
            if (actor != NULL) {
                if (record->field4 == 0) {
                    actor->unk_5 = 1;
                }
            }
        } else if (record->value == 0x7E) {
            if (actor != NULL) {
                D_800D18D0 = actor - D_800CC2D0;
            }
        } else if (record->value == 0x7F) {
            D_800DBEAC = 1;
        } else if (record->value == 0x80) {
            D_800BE9ED = record->field4;
        } else if (record->value == 0x81) {
            func_15093818(record->field4 ^ 1);
            D_800D2450 = record->unk_6 * 30;
        } else if (record->value == 0x82) {
            D_800C3C9D = record->field4;
            if (D_800C3C9D > 100) {
                D_800C3C9D = 100;
            }
        } else if (record->value == 0x83) {
            D_800C3C9E = record->unk_6;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
typedef struct Game50D80Effect {
    u8 unk_0[0x28];
    s16 counters[2];
} Game50D80Effect;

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

void func_1001263C(s32, s32, s32);
void * func_10022EC0(void *, const void *, u32);
s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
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
void func_1516E778(u32, s32, s32, u8, s32);
void func_1516ED68(s32, s32, u8, s32);
void func_1516F1C0(s32, s32, u8, s32);
void func_1516F2F8(s32, s32, s32, s32, u8, s32);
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
s32 func_151925C4(u8 *, s16, u8, s32);
s32 func_15192D48(void *, s16, u8, s32);
void * func_1519E970(s16, s32, u8, s32, s32, u8, s32);
void func_1519EB8C(f32 *, u16, s16, u8, s32);
void func_1519ED84(f32 *, s32, s16, u8, s32);
void func_151A0A10(u8 *, s16, u8, s32);
void func_151A3390(u8 *, u8);
void func_151AF4D0(void *, u8, u8, s32);
s32 func_151B5240(s16, u8, s32);
void func_151B9BF0(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s32, u8, s32);
void func_151C5588(s32, s32, s16, u8, s32);
void func_151C56A4(void *, u8, s32);
void func_151CC290(s32);
void func_151D5648(f32 *, u8, s32);
void * func_151D8868(u8 *, s32, u8, s32);
void func_151DC8BC(void *, s16, u8, u8, u8, s32);
void func_151F2BA8(void);
void func_151F2BE8(void);
void func_151F2C4C(void);
void func_151F2D6C(s32, s32);

s32 func_15046C80(Vec3f *, u16, f32, Game71820Hit *);      /* extern */
void func_1504715C(Game71820Hit *, void *);
f32 func_150ADA68();                                /* extern */
void func_150B0094(Vec3f *, Vec3f *, u8, s32);
void *func_150CE150(void *, s16, u8, s32);
void func_150DAE70(void *, s32, u8, s32);
void func_150E0870(void *, u8, s32);
void func_150F16DC(void *, u8, u8, u8, s32);
void func_150FB324(void *, s32, s32);
void *func_15107700(void *, s16, s16, s16, s32, f32, f32, s16, s16, s8 *, u8, s32);
void *func_151356D4(f32 *, f32, f32, f32, u8, u8, s16, s16, s16, s16, u8, s32);
void func_15136404(void *, f32, u8, s32);
void func_15136C3C(void *, u8, u8, u8, u8, u8, u8, s32);
void func_15138C80(void *, u8, s32);
s32 func_1514654C(void *, void *, s32, f32 **, f32 **, s32); /* extern */
void func_15153F18(s16 *, f32 *, s32, u8, s32);
void func_15193660(void *, u8, s32);
void func_1519EA78(f32 *, u16, f32, u8, s32);
void func_151A6F00(Game50D80Smoke *, u8, u8, s32);
void *func_151B09BC(void *, u8 *, s16, u8, s32);
void func_151C329C(f32 *, u8, s32);
void *func_151C62D0(void *, u8, u8, void *, s16, u8, s32);
void func_151CFA4C(void *, u8, s32);
void func_151DBAA8(f32 *, s32, u8, u8, s32);
extern Game50D80KindInfo *D_8008ABE8[];                             /* unknown layout; byte-addressed storage */
extern s32 D_8008CA50;
extern u8 D_800AAA90[];                             /* unknown layout; byte-addressed storage */
extern s16 *D_800C3868[][30];                             /* unknown layout; byte-addressed storage */
extern u8 *D_800C3960[][30];                             /* unknown layout; byte-addressed storage */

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
    u8 unk_18;
    s8 unk_19;
} Game50D80Packet584;

/* object read by func_15170B90: s16 origin at 0x10, flag written at 0x6E */
typedef struct Game50D80ShardOrigin {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x86];
} Game50D80ShardOrigin;

typedef struct Game50D80Packet644 {
    void *unk00;
    u8 unk04;
    u8 pad05[0x1];
    s16 unk06;
    s8 unk08;
    s8 unk09;
    s8 unk0A;
    u8 pad0B[0x1];
} Game50D80Packet644;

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
    if (arg0->type == 0xB) {
        s32 volume;
        s32 level;
        s32 delta;
        void *handle;

        if (arg0->mode == 0) {
            if (arg0->value == 0) {
                volume = 0x10000;
            } else {
                volume = (arg0->value << 16) / 255;
            }
            func_1001263C(arg0->id, volume, 0x40);
        } else if (arg0->mode == 1) {
            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 1, 2, 0, 0, arg4) - arg3;
            if (arg0->value == 0) {
                level = 0x10000;
            } else {
                level = (arg0->value << 16) / 255;
            }
            delta = (delta * 0x5604) / 60;
            func_151F2D6C(level, delta);
        } else if (arg0->mode == 3) {
            func_151F2BA8();
        } else if (arg0->mode == 4) {
            func_151F2BE8();
        } else if (arg0->mode == 5) {
            func_151F2C4C();
        }
    } else if (arg0->type == 0x11) {
        if (arg0->mode != 0) {
            D_800C3960[arg4][arg1][arg0->id] = arg2;
        } else {
            D_800C3960[arg4][arg1][arg0->id] = 0xFF;
        }
    } else if (arg0->type == 5) {
        if (arg0->id == 0x11) {
            s32 delta;
            void *handle;
            s32 volume;
            s32 index;
            s32 r1;
            s32 g1;
            s32 b1;
            s32 r2;
            s32 g2;
            s32 b2;
            s32 scale;
            s32 fade;
            u8 colours[3][6] = {
                { 255, 255, 255, 0, 255, 255 },
                { 255, 255, 255, 0, 171, 255 },
                { 255, 255, 255, 255, 255, 255 },
            };

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                if (arg0->value == 0) {
                    volume = 0x1000;
                } else if (arg0->value > 200) {
                    volume = arg0->value;
                } else {
                    volume = 200;
                }
                if (arg0->variant >= 3) {
                    index = 0;
                } else {
                    index = arg0->variant;
                }
                r1 = colours[index][0];
                g1 = colours[index][1];
                b1 = colours[index][2];
                r2 = colours[index][3];
                g2 = colours[index][4];
                b2 = colours[index][5];
                scale = volume >> 3;
                fade = ((volume * 40) / 4096) & 0xFF;
                func_1516D99C((s16) ((s32) arg7 >> 16), (s16) ((s32) arg7 & 0xFFFF), 0, 0x1B, 0, r1, g1, b1, r2, g2, b2, 0, 1, 6, 0, 0, 0, 0, 0, scale >> 8, scale & 0xFF, 0, 0, 0xA, 0, 0, 0, 0, 0, 0, 0, delta, fade, fade, 0xFF, 0xE, 8, 8, 0x25, 0, 0xFF, 8, 0, 0, arg4, 0, 0, arg8, 0);
            }
        } else if (arg0->id == 0xA) {
            s32 delta;
            void *handle;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_151B9BF0(3, 3, 0, 0, 0, 0x320, 0x4B0, 0x190, 0xC8, 0x66, 0x1C7, 2, delta, (s32) arg7, arg8, 0);
            }
        } else if (arg0->id == 0xB) {
            s32 delta;
            void *handle;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_151B9BF0(0x2F, 1, 0, 0, 0, 0x7D0, 0x3E8, 0x190, 0xC8, 0x400, 0x400, 6, delta, (s32) arg7, arg8, 0);
            }
        } else if (arg0->id == 0xC) {
            Game50D80Packet6D4 packet;

            packet.unk00 = D_8008CA50;
            packet.unk04 = 0;
            packet.unk06 = 0x100;
            packet.unk08 = arg7->x;
            packet.unk0A = arg7->y + arg0->mode;
            packet.unk0C = arg7->z;
            packet.unk0E = 0x5DC;
            packet.unk10 = 0x5DC;
            packet.unk12 = -0xA;
            packet.unk14 = 0;
            func_15167AD8(&packet, arg8, 1);
        } else if (arg0->id == 0x19) {
            s32 delta;
            void *handle;
            s32 count;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                count = arg0->variant;
                if (count == 0) {
                    count = 0xC;
                }
                func_15177F90(count, (s32) arg7, 0xFF, arg7->x, arg7->y, arg7->z, 0, delta, arg8, 0, arg0->value);
            }
        } else if (arg0->id == 0x1A) {
            switch (arg0->mode) {
            case 1:
            {
                Vec3f from;
                Vec3f to;

                from.x = D_800C3868[arg4][arg1][0];
                from.y = D_800C3868[arg4][arg1][1];
                from.z = D_800C3868[arg4][arg1][2];
                to.x = D_800C3958[arg4][arg1].x;
                to.y = D_800C3958[arg4][arg1].y + D_800C3958[arg4][arg1].unk_38;
                to.z = D_800C3958[arg4][arg1].z;
                func_150B0094(&from, &to, arg8, 1);
            }
                break;
            case 0:
            default:
                func_150E1AB0(0, D_800C3868[arg4][arg1][0], D_800C3868[arg4][arg1][1], D_800C3868[arg4][arg1][2], D_800C3958[arg4][arg1].x, D_800C3958[arg4][arg1].y + D_800C3958[arg4][arg1].unk_38, D_800C3958[arg4][arg1].z, 40.0f, 0.0f, 8.0f, 60.0f, 0x258, 0x23, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                break;
            }
        } else if (arg0->id == 0x1C) {
            s32 kind;

            if (arg5 == NULL) {
                return 1;
            }
            switch (arg0->mode) {
            case 0:
                kind = 3;
                break;
            case 1:
                kind = 2;
                break;
            default:
                return 1;
            }
            func_150E2DB4((s32) arg5, arg5->unique_id, kind, -1, 0.0f, 0.0f, 156.0f, 0.0f, 0.0f, 636.0f, 3, 0xA, 0xF0, 0);
        } else if (arg0->id == 0x1B) {
            s32 delta;
            void *handle;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                switch (arg0->value) {
                case 0:
                    func_1516E778((u32) arg7, delta, arg0->variant, arg8, 0);
                    break;
                case 1:
                    func_150BEF7C(delta);
                    break;
                case 2:
                {
                    // The ROM keeps unused frame words for heading (sp+0x688) and the velocities (sp+0x68C..0x694);
                    // passing the values directly scores 7115 for heading and 1430 for velocityY.
                    f32 x;
                    f32 y;
                    f32 z;
                    s32 velocityX;
                    s32 velocityY;
                    s32 velocityZ;
                    s32 heading;
                    f32 sine;
                    f32 cosine;
                    u8 angle;

                    x = arg5->x_position;
                    y = arg5->y_position;
                    z = arg5->z_position;
                    heading = arg5->unk7A >> 8;
                    angle = heading;
                    sine = func_15048A40(angle);
                    cosine = func_150489B0(angle);
                    velocityX = 14.0f * sine;
                    velocityY = 0xB00;
                    velocityZ = 14.0f * cosine;
                    func_1516F548(x + 20.0f, y + 475.0f, z, delta, velocityX, velocityY, velocityZ, 0xC8, 0x32, 0xA, 6, 7, 0xBE, 0xBE, 0xBE, arg8, 0);
                    velocityX = -23.0f * sine;
                    velocityY = 0x800;
                    velocityZ = -23.0f * cosine;
                    func_1516F548(x - 24.0f, y + 476.0f, z, delta, velocityX, velocityY, velocityZ, 0xC8, 0x32, 0xA, 6, 7, 0xBE, 0xBE, 0xBE, arg8, 0);
                    break;
                }
                case 3:
                    func_151DC8BC(arg7, delta, 1, 1, arg8, 0);
                    break;
                case 4:
                    func_151DC8BC(arg7, delta, 0, 0, arg8, 0);
                    break;
                }
            }
        } else if (arg0->id == 0x1F) {
            if (arg5 == NULL) {
                return 1;
            }
            func_150BA4C0(arg5, arg8, 1);
        } else if (arg0->id == 0) {
            if (arg5 == NULL) {
                return 1;
            }
            func_151A3390((u8 *) arg5, arg8);
        } else if (arg0->id == 0x20) {
            func_15165F80(-1, arg7->x, arg7->y, arg7->z, 0x14, 0x14, 1, arg8, 1);
        // RULE-EXCEPTION: empty test, the reference compares id with 6 and returns handled; without it scores 405
        } else if (arg0->id == 6) { // rom-evidence: 0x15027350 li at,6; 0x15027354 beq v0,at to the common return
        } else if (arg0->id == 7) {
            func_150B2494(arg5, 9, -1);
        } else if (arg0->id == 0x21) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_15136A50((s32) &arg7->x, (s32) &arg7->y, (s32) &arg7->z, delta, arg8, 0);
            }
        } else if (arg0->id == 0x60) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_150CE150(arg5, delta, arg8, 0);
            }
        } else if (arg0->id == 0x65) {
            s8 value[4];  // only element 0 is used; the length is a guess
            f32 offset;   // the ROM keeps an unused frame word for it (sp+0x664); without the local it scores 1391
            s32 delta;
            void *handle;

            if (arg0->mode == 2) {
                switch (arg0->variant) {
                case 0x11:
                case 0x12:
                case 0x15:
                    value[0] = arg0->value;
                    func_151494E0(value, 0x51);
                    break;
                case 0x13:
                    offset = ((f32) arg0->value * 0.01f * 300.0f) - 150.0f;
                    func_150CFC38(offset);
                    break;
                }
            }
            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 1, 1, 1, arg0->variant, arg4) - arg3;
                switch (arg0->variant) {
                case 1:
                    func_15109410(arg5, delta, -1, 0, 0.00071f, 0, arg8, 1);
                    break;
                case 2:
                    func_15109410(arg5, delta, -1, 1, 0.006125f, 0, arg8, 1);
                    break;
                case 3:
                    func_15109ED4((s32) arg6, delta, -1, 0, 0.006125f, 0, arg8, 1);
                    break;
                case 4:
                    func_15109ED4((s32) arg6, delta, -1, 1, 0.006125f, 0, arg8, 1);
                    break;
                case 5:
                    func_1510A344(arg5, delta, arg8, 1);
                    break;
                case 6:
                    func_151619A0(arg1, delta, arg8, 1);
                    break;
                case 7:
                    func_15108FFC(arg1, delta, arg8);
                    break;
                case 8:
                {
                    Vec3f pos;

                    pos.x = D_800C3958[arg4][arg1].x;
                    pos.y = D_800C3958[arg4][arg1].y;
                    pos.z = D_800C3958[arg4][arg1].z;
                    func_151A9390(5, 1, NULL, &pos.x, -10000.0f, 100.0f, delta, arg8, 1);
                    break;
                }
                case 9:
                {
                    Game50D80Packet644 packet;

                    packet.unk00 = arg5;
                    packet.unk04 = arg5->unique_id;
                    packet.unk06 = delta;
                    packet.unk08 = 1;
                    packet.unk09 = 0;
                    switch (arg5->id) {
                    default:
                        packet.unk0A = 0;
                        break;
                    case 0x57:
                    case 0x71:
                        packet.unk0A = 1;
                        break;
                    case 0x96:
                        packet.unk0A = 3;
                        break;
                    }
                    func_15190770(&packet, 0, arg8, 1);
                    break;
                }
                case 10:
                    func_150F802C(&D_800C3958[arg4][arg1].x, delta, arg8, 1);
                    break;
                case 11:
                {
                    s16 counters[2];
                    Game50D80Effect *object;

                    func_150AF738(delta, arg8, (void *) 1);
                    counters[0] = 0;
                    counters[1] = 0;
                    object = func_15149130(delta, -1, 0x4B, -1, 1, 0, 4, arg8, 1);
                    if (object != NULL) {
                        func_10022EC0(object->counters, counters, 4);
                    }
                    break;
                }
                case 12:
                    func_150F5C08(arg5, delta, arg8, 1);
                    break;
                case 13:
                {
                    u16 sound;

                    sound = arg0->value;
                    if (sound >= 0xE9) {
                        sound = 0;
                    }
                    func_1519EB8C(&D_800C3958[arg4][arg1].x, sound, delta, arg8, 1);
                    break;
                }
                case 15:
                    if (arg5 != NULL && delta > 0) {
                        f32 scale;

                        arg5->unk2EC = 1;
                        scale = delta * 0.5f;
                        ((Game50D80ActorView *) arg5)->scale = scale;
                        ((Game50D80ActorView *) arg5)->inverseScale = 1.0f / scale;
                        func_150C4120((u8 *) arg5, delta, arg8, 1);
                    }
                    break;
                case 16:
                    if (arg5 != NULL && delta > 0) {
                        func_150F6890(arg5, delta, (u8) arg8, 1);
                    }
                    break;
                case 17:
                    func_150D0134(arg0->value, D_800C35E0[arg4][arg0->value], delta, arg8, 1);
                    break;
                case 18:
                    func_150D02B4(arg0->value, D_800C35E0[arg4][arg0->value], delta, arg8, 1);
                    break;
                case 19:
                    func_150CF680(delta, arg8, 1);
                    break;
                case 20:
                    func_151925C4((u8 *) arg5, delta, arg8, 1);
                    break;
                case 21:
                    func_150D04C4(arg0->value, D_800C35E0[arg4][arg0->value], delta, arg8, 1);
                    break;
                case 22:
                {
                    u16 sound;

                    sound = arg0->value;
                    if (sound >= 0xCF) {
                        sound = 0;
                    }
                    func_1519ED84(&D_800C3958[arg4][arg1].x, sound, delta, arg8, 1);
                    break;
                }
                case 23:
                    func_150FAE18(delta, arg8, 1);
                    break;
                case 24:
                {
                    Vec3f target;
                    Vec3f probe;
                    Game71820Hit hit;
                    s32 found;

                    target.x = D_800C3958[arg4][arg1].x;
                    target.y = D_800C3958[arg4][arg1].y + 100.0f;
                    target.z = D_800C3958[arg4][arg1].z;
                    probe.x = target.x;
                    probe.y = target.y + 100.0f;
                    probe.z = target.z;
                    if (func_15046C80(&probe, 0, target.y - 1000.0f, &hit) != 0) {
                        if (hit.active != 3) {
                            found = 1;
                            target.y = hit.height;
                        } else {
                            found = 0;
                        }
                    } else {
                        found = 0;
                    }
                    if (found) {
                        func_15136698((func_150ADA68() * 0.020000001f) + 0.09f, (func_150ADA68() * 0.00043999997f) + 0.00087999995f, (func_150ADA20() % 101) + 0x9B, 0xFF, delta, (s32) hit.points, &target, !arg0->value, 1, arg8, 1);
                    }
                    break;
                }
                case 25:
                {
                    Vec3f from;
                    Vec3i to;

                    from.x = D_800C3868[arg4][arg1][0];
                    from.y = D_800C3868[arg4][arg1][1];
                    from.z = D_800C3868[arg4][arg1][2];
                    to.x = D_800C3958[arg4][arg1].x;
                    to.y = D_800C3958[arg4][arg1].y;
                    to.z = D_800C3958[arg4][arg1].z;
                    func_150E3340(&from, &to, (s32) &D_800C3958[arg4][arg1], delta);
                    break;
                }
                case 26:
                {
                    Game50D80Packet5D0 packet;

                    packet.unk00 = 1;
                    packet.unk02 = delta;
                    packet.unk04 = 8;
                    packet.unk05 = 1;
                    packet.unk06 = -1;
                    func_151D8868(&packet.unk00, 0, arg8, 1);
                    break;
                }
                }
            }
        } else if (arg0->id == 0x5B) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_151B5240((arg0->mode != 0) ? 0x1388 : delta, arg8, 0);
            }
        } else if (arg0->id == 0x5D) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_15192D48(arg5, delta, arg8, 0);
            }
        } else if (arg0->id == 0x5E) {
            s32 delta;
            void *handle;

            if (arg0->variant == 1) {
                func_151B09BC(arg5, 0, 0x3E8, arg8, 0);
            } else if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_151B09BC(arg5, 0, delta, arg8, 0);
            }
        } else if (arg0->id == 0x4C) {
            s32 delta;
            void *handle;
            u8 *list;
            s32 count;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                if (arg5->id == 0x49 || arg5->id == 0x58) {
                    list = func_1519003C((u8 *) arg5, &count);
                    if (list != NULL && arg0->value < count) {
                        func_1518F51C(arg5, list[arg0->value], delta, -1, -1, -1, 0, 0, arg8, 1);
                    }
                } else {
                    func_1518D1C0(arg5, arg0->variant, delta, 0, arg8, 1, "Cutscene 2");
                }
            }
        } else if (arg0->id == 0x53) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                {
                    // The packet lies below delta and handle, so it is declared in its own block (scores 120 beside them).
                    Game50D80Packet584 packet;

                    packet.unk00 = &arg7->x;
                    packet.unk04 = &arg7->y;
                    packet.unk08 = &arg7->z;
                    packet.unk0C = 2.0f;
                    packet.unk10 = 1.0f;
                    packet.unk14 = delta;
                    packet.unk16 = 1;
                    packet.unk17 = 2;
                    func_15134908(&packet, 0, arg8, 0);
                }
            }
        } else if (arg0->id == 0x50) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_150E9FE0(arg5, delta, (u8) arg8, 0);
            }
        } else if (arg0->id == 0x51) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_150EA500(arg5, delta, (u8) arg8, 0);
            }
        } else if (arg0->id == 0x48) {
            f32 offset[2];
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 1, arg0->variant, arg4) - arg3;
                offset[0] = (func_150ADA68() * 200.0f) + -100.0f;
                offset[1] = (func_150ADA68() * 300.0f) + -150.0f;
                func_151356D4(offset, (func_150ADA68() * 20.0f) + 10.0f, ((func_150ADA68() * 65.0f) + 35.0f) * 0.001f, ((func_150ADA68() * 160.0f) + 200.0f) * 0.001f, (func_150ADA20() % 101) + 0x64, 0xFF, (func_150ADA20() % 3) + 4, delta, 4, 0x40, arg8, 1);
            }
        } else if (arg0->id == 0xF) {
            s32 delta;
            void *handle;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_150C7020((u8 *) arg5, delta, (u8) arg8, 1);
            }
        // RULE-EXCEPTION: empty test, the reference compares id with 0x3E and returns handled; without it scores 410
        } else if (arg0->id == 0x3E) { // rom-evidence: 0x150283DC li at,62; 0x150283E0 beq v0,at to the common return
        // RULE-EXCEPTION: empty test, the reference compares id with 0x3F and returns handled; without it scores 405
        } else if (arg0->id == 0x3F) { // rom-evidence: 0x150283E4 li at,63; 0x150283E8 beq v0,at to the common return
        } else if (arg0->id == 0x32) {
            s32 delta;
            void *handle;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_150DB518((s32) arg7, (s32) &D_800C3958[arg4][arg1].unk_10, (s32) &D_800C3958[arg4][arg1].unk_18, (s32) &D_800C3958[arg4][arg1].unk_1C, (s32) &D_800C3958[arg4][arg1].unk_20, delta, arg8, 0);
            }
        } else if (arg0->id == 0x34) {
            s32 delta;
            void *handle;
            u8 mode;
            u8 kind;
            Game50D80Link *link;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                if (arg0->variant <= 0) {
                    mode = arg0->variant;
                } else {
                    mode = 0;
                }
                // The ROM stores kind only when mode is 0 (0x15028518) and always reads it (0x15028520), so a negative
                // variant reads it uninitialised.
                if (mode == 0) {
                    kind = 0xD;
                }
                for (link = ((Game50D80ActorView *) arg5)->links; link != NULL; link = link->next) {
                    if (link->kind == kind || func_1514D4B8(D_8008ABE8[kind]->group, link->kind) != 0) {
                        link->target->effect = func_1519E970(delta, (s32) link->target, 0, (s32) &D_800C3958[arg4][arg1].unk_30, (s32) &D_800C3958[arg4][arg1].unk_20, arg8, 0);
                    }
                }
            }
        } else if (arg0->id == 0x23) {
            s32 delta;
            void *handle;

            if (arg5 == NULL) {
                return 1;
            }
            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_1516F2F8((Game50D80Actor *) arg5 - D_800CC2D0, delta, delta, 0, arg8, 0);
            }
        } else if (arg0->id == 0x22) {
            s32 delta;
            void *handle;

            if (arg5 == NULL) {
                return 1;
            }
            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                func_1516F1C0((Game50D80Actor *) arg5 - D_800CC2D0, delta, arg8, 0);
            }
        } else if (arg0->id == 0x52) {
            if (arg5 == NULL) {
                return 1;
            }
            func_15136404(arg5, 90.0f, arg8, 1);
        } else if (arg0->id == 0x5F) {
            switch (arg0->mode) {
            case 0:
                if (arg5 != NULL) {
                    Vec3f probe;
                    Game71820Hit hit;

                    func_1504715C(&hit, arg5);
                    probe.x = arg5->x_position;
                    probe.y = arg5->y_position + 100.0f;
                    probe.z = arg5->z_position;
                    if (func_15046C80(&probe, 0, arg5->y_position - 300.0f, &hit) != 0) {
                        Vec3f point;

                        point.x = probe.x;
                        point.y = hit.height;
                        point.z = probe.z;
                        func_150CA930(&point);
                    }
                }
                break;
            case 1:
                func_151090DC();
                break;
            case 2:
                if (arg5 != NULL) {
                    switch (arg5->id) {
                    case 0x5A:
                    case 0x74:
                    case 0x75:
                    case 0x7A:
                    {
                        void *node;
                        Vec3f pos;

                        node = func_1503195C(arg5, 0x46, 0);
                        if (node != NULL) {
                            f32 *source;
                            f32 *dest;

                            source = (f32 *) D_800AAA90;
                            dest = &pos.x;
                            if (func_1514654C(arg5, node, 0, &source, &dest, 1) != 0) {
                                func_151C5588((s32) arg5, (s32) &pos, 0x46, arg8, 1);
                                func_151C56A4(&pos, arg8, 1);
                            }
                        }
                        break;
                    }
                    case 0x86:
                        func_150FB324(arg5, (u8) arg8, 1);
                        break;
                    case 0x4A:
                        func_150E06D8(arg5, (u8) arg0->variant, arg8, 1);
                        break;
                    case 0x97:
                        func_150F97EC(arg5, arg8, 1);
                        break;
                    case 0x98:
                        func_150F9950((u8 *) arg5, arg8, 1);
                        break;
                    }
                }
                break;
            case 3:
            {
                Vec3f pos;

                pos.x = D_800C3958[arg4][arg1].x;
                pos.y = D_800C3958[arg4][arg1].y;
                pos.z = D_800C3958[arg4][arg1].z;
                func_151BE850(&pos, D_800C3958[arg4][arg1].unk_10, 1, 0, 2, arg8, 1);
                break;
            }
            case 4:
                func_151CFA4C(arg5, arg8, 1);
                break;
            case 5:
                if (arg5 != NULL) {
                    void *node;

                    node = NULL;
                    if (arg0->value != 0) {
                        node = func_1503195C(arg5, (arg0->variant != 0) ? 0xA4 : 0xA5, 0);
                    }
                    func_151C62D0(arg5, arg0->variant, 1, node, (arg0->variant != 0) ? 0xA4 : 0xA5, arg8, 1);
                }
                break;
            case 6:
                func_150BAA14((u8 *) arg5, 9, -1);
                break;
            case 7:
                func_150E0870(arg5, arg8, 1);
                break;
            case 8:
            {
                Vec3f pos;

                pos.x = arg7->x;
                pos.y = arg7->y;
                pos.z = arg7->z;
                func_151D5648(&pos.x, arg8, 1);
                break;
            }
            case 9:
                func_15136C3C(arg5, 1, 1, 1, 1, 0, arg8, 1);
                break;
            case 10:
                if (arg5->unk1D4) {
                    const Vec3f *offset;
                    const Vec3f small[3] = { { 73.0f, 14.0f, 0.0f }, { 68.0f, -10.0f, 8.0f }, { 62.0f, 1.0f, -5.0f } };
                    const Vec3f medium[4] = { { -55.0f, -6.0f, -1.0f }, { -47.0f, -1.0f, -10.0f },
                                        { -53.0f, -14.0f, 6.0f }, { -57.0f, 10.0f, 6.0f } };
                    const Vec3f large[6] = { { -1.0f, 123.0f, 10.0f }, { -10.0f, 116.0f, -1.0f }, { -36.0f, 88.0f, 6.0f },
                                       { 4.0f, 112.0f, 6.0f }, { -6.0f, 112.0f, -18.0f }, { -14.0f, 101.0f, 34.0f } };
                    const s32 joints[3] = { 21, 32, 3 };
                    Vec3f pos;

                    switch (arg0->variant) {
                    case 0:
                        offset = &small[func_150ADA20() % 3];
                        break;
                    case 1:
                        offset = &medium[func_150ADA20() % 4];
                        break;
                    case 2:
                        offset = &large[func_150ADA20() % 6];
                        break;
                    }
                    func_15143134((f32 *) offset, &pos.x, (joints[arg0->variant] << 6) + (s32) arg5->unk1D4);
                    func_151C329C(&pos.x, arg8, 1);
                }
                break;
            case 11:
            {
                u8 i;
                const s32 zones[4] = { 6, 7, 8, 9 };

                for (i = 0; i < 4; i++) {
                    func_151C970C(1, &D_800D3098[zones[i]]);
                }
                break;
            }
            case 12:
                func_15107B78(arg5, func_150ADA20() & 0xFF, (func_150ADA20() & 0x7F) - 0x40, arg8, 1);
                break;
            case 13:
                func_151CC290((s32) D_800DBFF0);
                break;
            case 14:
            {
                Vec3f pos;
                u16 sound;
                f32 scale;

                pos.x = arg7->x;
                pos.y = arg7->y;
                pos.z = arg7->z;
                sound = arg0->variant;
                if (sound >= 0xE9) {
                    sound = 0;
                }
                if (arg0->value != 0) {
                    scale = arg0->value * 0.01f;
                } else {
                    scale = 1.0f;
                }
                func_1519EA78(&pos.x, sound, scale, arg8, 1);
                break;
            }
            case 15:
            {
                u8 colour[4];
                f32 size;
                f32 base;

                colour[0] = 0xAE;
                colour[1] = 0xD2;
                colour[2] = 0xFF;
                colour[3] = (func_150ADA20() % 61) + 0x96;
                base = (func_150ADA68() * 20.0f) + 25.0f;
                size = base;
                if (arg0->variant != 0) {
                    size = base * 0.35f;
                }
                func_15107700(arg5, func_150ADA20() & 0xFF, (func_150ADA20() % 129) - 0x3F, (func_150ADA20() % 21) + 0xA, 4, 40.0f, size, 0, 2, (s8 *) colour, arg8, 1);
                break;
            }
            case 16:
                func_150F16DC(arg5, arg0->variant, arg0->value, arg8, 1);
                break;
            case 17:
            {
                Game50D80Packet5D0 packet;

                packet.unk00 = 1;
                packet.unk02 = 0x32;
                packet.unk04 = 8;
                packet.unk05 = 1;
                packet.unk06 = -1;
                func_151D8868(&packet.unk00, 0, arg8, 1);
                break;
            }
            case 18:
                if (arg5->unk1D4) {
                    Vec3f pos;
                    const Vec3f offsets[2] = { { -65.0f, 172.0f, 9.0f }, { 15.0f, 63.0f, 9.0f } };

                    func_15143134((f32 *) &offsets[arg0->variant], &pos.x, (s32) arg5->unk1D4);
                    func_15131EE4(&pos, 0.646f, arg8, 0);
                }
                break;
            case 19:
                if (arg5->unk1D4) {
                    Vec3f pos;
                    const Vec3f points[8] = { { 0.0f, -14.0f, 18.0f }, { 0.0f, -14.0f, 18.0f }, { 0.0f, -14.0f, 18.0f },
                                        { 0.0f, -14.0f, 18.0f }, { -5.0f, 25.0f, -7.0f }, { -11.0f, 28.0f, -5.0f },
                                        { -4.0f, 30.0f, -4.0f }, { 3.0f, 30.0f, -8.0f } };
                    const u8 bones[8] = { 7, 8, 9, 10, 13, 14, 15, 16 };
                    const Vec3f *point;  // the ROM keeps an unused frame word for it (sp+0x334); without it scores 619

                    point = &points[arg0->variant];
                    func_15143134((f32 *) point, &pos.x, (bones[arg0->variant] << 6) + (s32) arg5->unk1D4);
                    func_15131EE4(&pos, 6.9900002f, arg8, 0);
                }
                break;
            case 20:
            {
                Game50D80ShardOrigin origin;

                origin.x = D_800C3958[arg4][arg1].x;
                origin.y = D_800C3958[arg4][arg1].y + 50.0f;
                origin.z = D_800C3958[arg4][arg1].z;
                func_15170B90((s32) &origin, 1, 1, 2, arg8, 0);
                break;
            }
            case 21:
                if (arg5 != NULL) {
                    func_1507DE4C(arg5);
                    func_15138C80(arg5, arg8, 0);
                }
                break;
            case 22:
                if (arg5 != NULL) {
                    func_15193660(arg5, arg8, 0);
                }
                break;
            }
        } else if (arg0->id == 0x40) {
            func_151A0A10((u8 *) arg5, 0x28, arg8, 1);
        } else if (arg0->id == 0x4D) {
            Game50D80Smoke smoke;

            smoke.count = (func_150ADA20() % 5) + 5;
            smoke.position.x = arg7->x;
            smoke.position.y = arg7->y;
            smoke.position.z = arg7->z;
            smoke.unk_10 = 0x5A;
            smoke.unk_14 = 4.7000003f;
            smoke.unk_18 = -7;
            smoke.unk_1A = 0x2D;
            smoke.unk_1C = -0x34;
            smoke.unk_1E = 0x20;
            smoke.unk_20 = 24.800001f;
            smoke.unk_24 = 15.5f;
            smoke.unk_54 = 0;
            smoke.unk_55 = 0;
            smoke.unk_56 = 0x32;
            smoke.unk_58 = 0x19;
            smoke.unk_3C = 0.26700002f;
            smoke.unk_40 = 0.24300002f;
            smoke.unk_44 = -2.0410001f;
            smoke.unk_30 = 0.0f;
            smoke.unk_34 = 0.0f;
            smoke.unk_38 = 0.0f;
            smoke.unk_48 = 0;
            smoke.unk_4C = -3.0f;
            smoke.unk_50 = 6.0f;
            func_151A6F00(&smoke, 1, arg8, 1);
        } else if (arg0->id == 0x4E) {
            Game50D80Smoke smoke;

            smoke.count = (func_150ADA20() % 6) + 6;
            smoke.position.x = arg7->x;
            smoke.position.y = arg7->y;
            smoke.position.z = arg7->z;
            smoke.unk_10 = 0x5A;
            smoke.unk_14 = 151.5f;
            smoke.unk_18 = 0;
            smoke.unk_1A = 0xFF;
            smoke.unk_1C = -0x40;
            smoke.unk_1E = 0x28;
            smoke.unk_20 = 15.1f;
            smoke.unk_24 = 25.2f;
            smoke.unk_54 = 0;
            smoke.unk_55 = 0;
            smoke.unk_56 = 0x32;
            smoke.unk_58 = 0x19;
            smoke.unk_3C = 0.388f;
            smoke.unk_40 = 0.24300002f;
            smoke.unk_44 = -1.0200001f;
            smoke.unk_30 = 0.0f;
            smoke.unk_34 = 0.0f;
            smoke.unk_38 = 0.0f;
            smoke.unk_48 = 0;
            smoke.unk_4C = -4.0f;
            smoke.unk_50 = 8.0f;
            func_151A6F00(&smoke, 1, arg8, 1);
        } else if (arg0->id == 0x4F) {
            Game50D80Packet194 packet;

            packet.unk08 = arg7->x;
            packet.unk0C = arg7->y;
            packet.unk10 = arg7->z;
            packet.unk14 = 2.9f;
            packet.unk18 = 17.0f;
            packet.unk1C = 2.5f;
            packet.unk20 = 0.577f;
            packet.unk24 = 25.0f;
            packet.unk28 = 20.2f;
            packet.unk2C = 0xF;
            packet.unk2E = 0xA;
            packet.unk00 = -0x14;
            packet.unk02 = 0x31;
            packet.unk04 = -0x34;
            packet.unk06 = 0x2B;
            packet.unk30 = 3;
            packet.unk32 = 4;
            packet.unk34 = 0x28;
            packet.unk36 = 0x1E;
            packet.unk38 = 0x64;
            packet.unk3A = 0x64;
            packet.unk3C = 0;
            packet.unk40 = 0.5f;
            packet.unk44 = 0x10;
            packet.unk46 = 0xF;
            packet.unk48 = 0;
            func_15153F18(&packet.unk00, &packet.unk08, 0, arg8, 1);
        } else if (arg0->id == 0x24) {
            Vec3f pos;
            s32 count;
            u8 kind;

            pos.x = arg7->x;
            pos.y = arg7->y;
            pos.z = arg7->z;
            if (arg0->mode != 0) {
                count = arg0->mode;
            } else {
                count = 0xA;
            }
            kind = arg0->variant;
            if (kind >= 0xD) {
                kind = 0;
            }
            func_151DBAA8(&pos.x, count, kind, arg8, 0);
        } else if (arg0->id == 0x10) {
            u8 kind;

            kind = arg0->mode;
            if (kind >= 0x1B) {
                kind = 0;
            }
            func_151AF4D0(arg5, kind, arg8, 0);
        } else if (arg0->id == 0x47) {
            func_151925C4((u8 *) arg5, 0x32, arg8, 0);
        } else if (arg0->id == 0x2E) {
            func_150C1F60(arg8);
            func_150C2290(arg8);
            func_150C2424(arg8);
        } else if (arg0->id == 0x31) {
            func_150DAE70(arg5, 0, arg8, 0);
        } else if (arg0->id == 0x33) {
            s32 speed;
            s32 yaw;
            s32 pitch;
            f32 height;
            f32 width;
            f32 depth;
            u8 count;
            s16 range;

            if (arg0->mode >= 0x10) {
                count = 0xF;
            } else {
                count = arg0->mode;
            }
            speed = D_800C3958[arg4][arg1].unk_20 * 0.05f;
            yaw = (D_800C3958[arg4][arg1].unk_10 + 180.0f) * 0.7111111f;
            pitch = D_800C3958[arg4][arg1].unk_C * 0.7111111f;
            height = (D_800C3958[arg4][arg1].unk_38 * 0.1f) + 0.5f;
            width = (D_800C3958[arg4][arg1].unk_18 * 0.1f) + 1.0f;
            depth = D_800C3958[arg4][arg1].unk_1C * 0.1f;
            if (arg0->variant != 0) {
                range = arg0->variant;
            } else {
                range = 0x64;
            }
            func_15148F1C(count, arg7->x, arg7->y, arg7->z, speed, yaw, pitch, height, range, width, depth, arg8);
        } else if (arg0->id == 0x35) {
            s32 kind;

            if (arg0->mode >= 2) {
                kind = 1;
            } else {
                kind = arg0->mode;
            }
            func_150DB9E0(arg5, kind, arg8);
        } else if (arg0->id == 0x26) {
            s32 delta;
            void *handle;

            if (arg5 == NULL) {
                return 1;
            }
            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            if (arg0->mode == 0) {
                arg5->unk276 = 1;
                arg5->unk282 = delta;
            }
        } else if (arg0->id == 0x27) {
            f32 scale;
            f32 time;
            s32 kind;

            kind = 1;
            scale = 1.0f;
            time = 30.0f;
            if (arg0->mode != 0) {
                kind = arg0->mode;
            }
            if (arg0->variant != 0) {
                scale = arg0->variant * 0.1f;
            }
            if (arg0->value >= 0) {
                time = arg0->value;
            }
            func_1518B264(arg7, time, scale, kind, arg8);
        } else if (arg0->id == 2) {
            f32 scale;
            f32 time;
            s32 kind;

            kind = 1;
            scale = 1.0f;
            time = 30.0f;
            if (arg0->mode != 0) {
                kind = arg0->mode;
            }
            if (arg0->variant != 0) {
                scale = arg0->variant * 0.1f;
            }
            if (arg0->value >= 0) {
                time = arg0->value;
            }
            func_1518B2A8(&arg7->x, time, scale, kind, 0x1E, 0x64, arg8);
        } else if (arg0->id == 0x28) {
            if (arg6 != NULL) {
                func_15171600(arg6, arg8, 0);
            } else if (arg5 != NULL) {
                func_15171BF4((u8 *) arg5, arg8);
            }
        } else if (arg0->id == 0x29) {
            if (arg6 != NULL) {
                func_15170EC4((s32) arg6, arg8, 0);
            } else if (arg5 != NULL) {
                func_151711C4((u8 *) arg5);
            }
        // RULE-EXCEPTION: empty test, the reference compares id with 0x2A and returns handled; without it scores 405
        } else if (arg0->id == 0x2A) { // rom-evidence: 0x15029994 li at,42; 0x15029998 beq v0,at to the common return
        } else if (arg0->id == 0x2B) {
            func_1518B6B0(arg7->x, arg7->y, arg7->z, arg8, 0);
        } else if (arg0->id == 0x2C) {
            s32 delta;
            void *handle;

            delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
            // RULE-EXCEPTION: empty test, the reference tests mode after the call and guards nothing; without it and the packet
            // scores 14620. rom-evidence: 0x15029A08 lb t9,4(s0); 0x15029A0C bnel t9,zero to the common return
            // RULE-EXCEPTION: unused local (maintainer ruling 2026-12-22, MATCH-PENDING, not flagged by the checker): the ROM
            // leaves 0x1C bytes at sp+0x11C untouched, the size of the packet func_15134908 copies and id 0x53 fills, but
            // does not show their type: an f32[7] also scores 0; without it the frame is 0x738 and scores 13875.
            if (arg0->mode == 0) {
                Game50D80Packet584 packet;
            }
        } else if (arg0->id == 0x2F) {
            s32 delta;
            void *handle;

            if (arg5 == NULL) {
                return 1;
            }
            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_1516ED68((Game50D80Actor *) arg5 - D_800CC2D0, delta, arg8, 0);
            }
        } else if (arg0->id == 0x39) {
            s32 delta;
            void *handle;

            if (arg0->mode == 0) {
                delta = func_15023BB0((u32) arg0, arg0->type, arg1, &handle, 1, arg0->id, 0, 0, 0, 0, arg4) - arg3;
                func_150C2804((s32) &arg7->x, (s32) &arg7->y, (s32) &arg7->z, delta, arg8, 0);
            }
        } else if (arg0->id == 0x3A) {
            Vec3f pos;
            s32 count;

            pos.x = arg7->x;
            pos.y = arg7->y;
            pos.z = arg7->z;
            count = (arg0->mode != 0) ? arg0->mode : 0xA;
            func_151DBAA8(&pos.x, count, 6, arg8, 0);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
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
s32 func_150265CC(Game50D80CommandFields *, s32, s32, s32, s32, struct127 *, void *, Vec3f *, s32);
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

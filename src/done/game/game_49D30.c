#include "types.h"
#include "game_functions.h"
#include <PR/gbi.h>
#include <PR/sptask.h>
#include <PR/os_message.h>

/*
 * Reviewed source unit: src/game/game_49D30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

typedef struct Game49D30Resource Game49D30Resource;

typedef struct Game49D30Record {
    s16 active;
    u8 pad2[0xA];
    u8 flagC;
    u8 padD[0x27];
    Game49D30Resource *resource34;
} Game49D30Record;

void func_1516D328(Game49D30Resource *);
extern s32 D_800C3960[];
extern u8 D_800C363A[];
extern s32 D_800C3640[];

typedef struct Game1C880Task {
    struct Game1C880Task *next;
    u8 pad4[8];
    u32 flags;
    void *framebuffer;
    u8 pad14[4];
    OSTask task;
    OSMesgQueue *queue;
    OSMesg message;
} Game1C880Task;
void func_10024F10(void);
void func_1501A39C(void);
s32 func_10023580(OSMesgQueue *, OSMesg, s32);
extern u8 D_100290D0[], D_100291A0[];
extern void *D_8002AAE8[];
extern u64 *D_80038090, *D_80038094;
extern u8 D_8003A5E8[];
extern OSMesgQueue D_8003B1E8;
extern s32 D_80082FA0;
extern u8 D_800BE617, D_800BE9C0, D_800BEBA0;
extern Gfx *D_800BE9C8[], *D_800BE9D8[];
extern Gfx *D_800BE9D0;
extern OSMesgQueue D_800BEA10;
extern u8 D_800BEA68[][0x20];
extern s16 D_800BEAA8;
extern Game1C880Task *D_800BEAD4, D_800BEAD8[];
extern u8 D_800CBE10[];
extern u8 *D_800BEB9C;
extern u8 *D_800BEAD0;
extern u8 D_800BEBB0[];
extern u8 D_800C1060[];

void func_1501CC3C(void);

void func_1501C880(s32 arg0, s32 arg1) {
    s32 capacity;
    s32 used;
    s32 limit;
    Gfx *base;

    capacity = D_800BE9C8[1] - D_800BE9C8[0];
    D_800BEAD4 = D_800BEAD8 + D_800BE9C0;
    D_800BEAD4->next = NULL;
    base = *(D_800BE9C8 + D_800BE9C0);
    used = D_800BE9D0 - base;
    if (used < 0 || capacity < used) {
        func_1501A39C();
        D_800BE9D0 = *(D_800BE9D8 + D_800BE9C0);
        { Gfx *packet = D_800BE9D0++; packet->words.w0 = 0xE9000000; packet->words.w1 = 0; }
        { Gfx *packet = D_800BE9D0++; packet->words.w0 = 0xDF000000; packet->words.w1 = 0; }
        base = *(D_800BE9C8 + D_800BE9C0);
        used = D_800BE9D0 - base;
    }
    limit = capacity - 0x190;
    if (used < 0 || limit < used) {
        D_800BE9D0 = (Gfx *)((s32)base + (limit << 3));
        { Gfx *packet = D_800BE9D0++; packet->words.w0 = 0xE9000000; packet->words.w1 = 0; }
        { Gfx *packet = D_800BE9D0++; packet->words.w0 = 0xDF000000; packet->words.w1 = 0; }
        base = *(D_800BE9C8 + D_800BE9C0);
    }
    D_800BEAD4->task.t.data_ptr = (u64 *)base;
    D_800BEAD4->task.t.data_size = (D_800BE9D0 - *(D_800BE9C8 + D_800BE9C0)) * 8;
    func_1501CC3C();
    D_800BEAD4->task.t.type = 1;
    D_800BEAD4->task.t.flags = 4;
    D_800BEAD4->task.t.ucode_boot = (u64 *)D_100290D0;
    D_800BEAD4->task.t.ucode_boot_size = D_100291A0 - D_100290D0;
    if (D_800BEBA0 != 0) {
        D_800BEAD4->task.t.ucode = (u64 *)D_800C1060;
        D_800BEAD4->task.t.ucode_data = (u64 *)D_800BEB9C;
    } else {
        D_800BEAD4->task.t.ucode = (u64 *)D_800BEBB0;
        D_800BEAD4->task.t.ucode_data = (u64 *)D_800BEAD0;
    }
    D_800BEAD4->task.t.ucode_data_size = 0x800;
    D_800BEAD4->task.t.dram_stack = (u64 *)D_800CBE10;
    D_800BEAD4->task.t.dram_stack_size = 0x400;
    D_800BEAD4->task.t.output_buff = D_80038090;
    D_800BEAD4->task.t.output_buff_size = D_80038094;
    D_800BEAD4->task.t.yield_data_ptr = (u64 *)D_8003A5E8;
    D_800BEAD4->task.t.yield_data_size = 0xC00;
    D_800BEAD4->flags = 0x23;
    if (arg1 != 0) D_800BEAD4->flags |= 0x40;
    if (D_800BE617 != 0) {
        D_800BEAD4->flags |= (D_80082FA0 + 1) << 16;
        D_800BE617 = 0;
    }
    D_800BEAD4->queue = &D_800BEA10;
    D_800BEAD4->message = *(D_800BEA68 + D_800BE9C0);
    D_800BEAD4->framebuffer = *(D_8002AAE8 + D_800BE9C0);
    func_10024F10();
    func_10023580(&D_8003B1E8, D_800BEAD4, 1);
    if (arg1 != 0) D_800BE9C0 ^= 1;
    D_800BEAA8++;
}
typedef struct Game1CC3CEntry {
    s32 start0;
    s32 end0;
    s32 start1;
    s32 end1;
} Game1CC3CEntry;

void func_10004514(s32, s32, s32, s32);
extern u8 D_2D4B0[];
extern s8 D_80084070;
extern s8 D_80084074;
extern Game1CC3CEntry D_80084078[];
extern u8 *D_800B0DF0;
extern s32 D_800BEB98;

void func_1501CC3C(void) {
    s32 index = D_800B0DF0[0x2B];
    s32 adjustment;
    s32 total;

    if (index >= 2) {
        index -= 2;
        adjustment = 0;
    } else {
        adjustment = 4;
    }
    if (D_800BEB98 == 1) {
        index += 2;
    }
    if (index == D_80084070 && adjustment == D_80084074) {
        return;
    }
    func_10004514(D_80084078[index].start0 + (s32)D_2D4B0, (s32)D_800C1060, D_80084078[index].end0 - D_80084078[index].start0, 1);
    D_800BEB9C = (D_80084078[index].end0 - D_80084078[index].start0) + D_800C1060;
    func_10004514(D_80084078[index].start1 + (s32)D_2D4B0, (s32)D_800BEB9C, D_80084078[index].end1 - D_80084078[index].start1, 1);
    D_80084070 = index;
    total = index + adjustment;
    D_80084074 = adjustment;
    func_10004514(D_80084078[total].start0 + (s32)D_2D4B0, (s32)D_800BEBB0, D_80084078[total].end0 - D_80084078[total].start0, 1);
    D_800BEAD0 = (D_80084078[total].end0 - D_80084078[total].start0) + D_800BEBB0;
    func_10004514(D_80084078[total].start1 + (s32)D_2D4B0, (s32)D_800BEAD0, D_80084078[total].end1 - D_80084078[total].start1, 1);
}
void func_1501CDC0(s32 arg0) {
    s32 i;
    s32 j;
    u8 **rows;

    rows = (u8 **)((u8 *)D_800C3960 + arg0 * 0x78);
    for (i = 0; i < D_800C363A[arg0]; i++) {
        for (j = 0; j < 16; j++) {
            rows[i][j] = 0xFF;
        }
    }
}
extern u16 *D_800C35D8[];
extern void *D_800C35C8[];
extern s32 D_800C35D0;
extern u8 D_800C3688[];
extern u8 D_800C3778[];

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[6];
    s16 unk12;
    u8 unk_14[0xC];
    s8 unk_20;
} Func1501CE54Entry;

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Func1501CE54Pair;

void func_1501CE54(s32 arg0) {
    u16 *codes;
    s32 i;
    s32 found;
    s16 value;

    D_800C3640[arg0] = 0;
    if (D_800C363A[arg0] == 0) {
        return;
    }
    codes = D_800C35D8[arg0];
    if (codes[0] >= 4) {
        if (((Func1501CE54Entry *(*)[30])D_800C3688)[arg0][0]->unk12 != -0x270F) {
            D_800C3640[arg0] = ((Func1501CE54Entry *(*)[30])D_800C3688)[arg0][0]->unk12;
            return;
        }
    }
    found = 0;
    for (i = 0; i < D_800C363A[arg0]; i++) {
        if (((u16 *)D_800C35C8[arg0])[i] != 0 && codes[i] != 0) {
            s16 score = ((Func1501CE54Entry *(*)[30])D_800C3688)[arg0][i]->unkA;
            if (D_800C3640[arg0] < score) {
                D_800C3640[arg0] = score;
                found = 1;
            }
        }
    }
    if (found != 0) {
        return;
    }
    for (i = 0; i < D_800C363A[arg0]; i++) {
        if (((u16 *)D_800C35C8[arg0])[i] != 0 && ((u16 **)&D_800C35D0)[arg0][i] != 0) {
            value = ((Func1501CE54Pair *(*)[30])D_800C3778)[arg0][i][((u16 **)&D_800C35D0)[arg0][i] - 1].unk6;
            if (D_800C3640[arg0] < value) {
                D_800C3640[arg0] = value;
            }
        }
    }
}

s32 func_1501CFF8(s32 arg0) {
    s32 i;
    s32 sum;
    u16 *entry;

    sum = 0;
    i = 0;
    if (D_800C363A[arg0] > 0) {
        entry = D_800C35D8[arg0];
        do {
            sum += *entry;
            i++;
            entry++;
        } while (i < D_800C363A[arg0]);
    }
    return sum;
}
extern s32 D_800C35B8[];
extern s32 D_800C35B0[];
extern u8 D_800C35C0[];
extern u16 D_800C3C8E;
extern u8 D_800C35EA[];
extern s32 D_800C3D50;
extern u8 D_800C35F8;
extern f32 D_800C3648;
extern f32 D_800C364C;
extern f32 D_800C3650;
extern u8 D_800C3654;
extern u8 D_800C3656[];
extern u8 D_800C3658[];
extern u8 D_800C365A[];
extern u8 D_800C365C[];
extern u8 D_800C365E[];
extern u8 D_800C3660[];
extern u8 D_800C3638;
extern u8 D_800C3662;
extern u8 D_800C3C8C;
extern u8 D_800C3C8D;
extern u8 D_800C35C2;
extern u8 D_800C3A58;
extern f32 D_800C35A4;
extern s8 D_800C3C8A;
extern u8 D_800C3C8B;
extern f32 D_800C3674;
extern f32 D_800C3678;
extern s32 D_800C367C;
extern u8 D_800C3680;
extern u8 D_800C3672;
extern u8 D_800C3C9D;
extern s16 D_800C3C9E;
extern s8 D_8008FD84;
extern u8 D_800C3670;
void func_150233BC(void);

void func_1501D044(s32 arg0) {
    f32 zero = 0.0f;
    f32 initial_value = 999.0f;

    D_800C35B8[arg0] = -0x64;
    D_800C35B0[arg0] = 0;
    D_800C35C0[arg0] = 0;
    D_800C3C8E = 0;
    D_800C363A[arg0] = 0;
    D_800C35EA[arg0] = 0;
    D_800C3D50 = 0;
    D_800C35F8 = 0xFF;
    D_800C3648 = zero;
    D_800C364C = zero;
    D_800C3650 = zero;
    (&D_800C3654)[arg0] = 0;
    D_800C3656[arg0] = 0;
    D_800C3658[arg0] = 1;
    D_800C365A[arg0] = 0;
    D_800C365C[arg0] = 0;
    D_800C365E[arg0] = 0;
    D_800C3660[arg0] = 0;
    D_800C3638 = 0;
    D_800C3662 = 0;
    D_800C3C8C = 0;
    D_800C3C8D = 0;
    D_800C35C2 = 0;
    D_800C3A58 = 0;
    D_800C35A4 = zero;
    D_800C3C8A = -1;
    D_800C3C8B = 0;
    D_800C3674 = initial_value;
    D_800C3678 = initial_value;
    D_800C367C = 0;
    D_800C3680 = 0;
    D_800C3672 = 0;
    D_800C3C9D = 0x64;
    D_800C3C9E = -1;
    func_150233BC();
    D_8008FD84 = 0;
    D_800C3670 = 0;
}
extern s32 D_800C3668[];
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);

s32 func_1501D1D4(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp34;
    u32 sp30;
    s32 temp_v0;

    temp_v0 = func_1502B6BC(&sp30, 0, &sp34, 3, 6, arg0, arg1);
    if (temp_v0 != 0) {
        D_800C3668[arg2] = temp_v0;
    } else {
        D_800C3668[arg2] = 0;
    }
    return temp_v0;
}
u64 func_100268A4(u64, u64); /* __ll_lshift */
extern u8 D_800C3670;
extern u64 D_800C3A60[];

void func_1501D258(s32 arg0, s32 arg1) {
    if (D_800C3670 == 0) {
        D_800C3A60[arg0] |= func_100268A4(1, arg1);
    }
}
extern s32 D_800C3A64;

s32 func_1501D2C4(s32 arg0, s32 arg1) {
    if (D_800C3670 != 0) {
        return 1;
    }
    if (D_800C3A60[arg0] & func_100268A4(1, arg1)) {
        return 1;
    }
    return 0;
}
typedef struct Game49D30LoadEntry {
    s32 value;
    u32 packed;
} Game49D30LoadEntry;

void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *arg0, s32 arg1);
void func_1501C730(s32, s32, s32, s32, s32);
void func_1501DAAC(s32);
void func_1501E81C(s32, s32);
void func_1501EC38(s32);
void func_15020388(s32, s32);
void func_15020EC4(s32);
void func_15022234(s32);
void func_15022248(s32);
void func_15022528(s32);
void func_15022754(s32);
void func_15022848(s32);
void func_15022BA4(s32);
void func_150238D0(void);
void func_150242F8(s32, s32);
extern u8 D_800C35C4;
extern u8 D_800C35C5;
extern u8 D_800C35A8;
extern u8 D_800C3C98;
extern u16 D_800C3C9A;
extern u8 D_800DBFF4;
extern s32 D_800BE9F0;
extern u8 D_800C35E8;
extern s32 D_800C35E0[];
extern void *D_800C3A50[];
extern u8 *D_800C3958[];
extern void *D_800C35F0[];
extern u8 D_800C3C90;
extern s32 D_800C3C94;
extern u8 D_800C3868[];
extern void (*D_800840FC[])(s32, s32, s32, s32);
typedef struct Game49D30Curve {
    f32 unk_0;
    f32 *unk_4;
    f32 unk_8[4][3];
    f32 *unk_38;
    u8 unk_3C[4];
} Game49D30Curve;

void func_1501D348(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 prev;
    Game49D30LoadEntry *keys;
    u16 *counts;
    s32 i;
    s32 k;
    s32 size;

    prev = D_800C35EA[arg2];
    if (prev == 1 || D_800C35C4 != 0) {
        return;
    }
    D_800C3C90 = arg3;
    D_800C3C94 = arg4;
    if (arg0 != D_800BE9F0) {
        D_800C35C4 = arg1 + 1;
        func_1501C730(1, arg0, 0, 0, 0);
        if (D_800C35EA[arg2] != 0) {
            D_800C35C5 = 0;
        } else {
            D_800C35C5 = 1;
        }
        return;
    }
    (&D_800C35E8)[arg2] = arg1;
    if (prev != 2) {
        D_800C35A8 = D_800BE9F0;
        D_800C3C98 = arg1;
    }
    func_1501D044(arg2);
    if (func_1501D1D4(arg0, arg1, arg2) == 0) {
        return;
    }
    keys = (Game49D30LoadEntry *)D_800C3668[arg2];
    counts = (u16 *)keys[0].value;
    D_800C35C8[arg2] = func_10003C40(counts[0] * 2, 1, 0, 0);
    k = 1;
    for (i = 0; i < counts[0]; i++, k++) {
        ((u16 *)D_800C35C8[arg2])[i] = keys[k].packed >> 3;
    }
    size = counts[1];
    if (size < counts[0]) {
        size = counts[0];
    }
    ((u16 **)&D_800C35D0)[arg2] = func_10003C40(size * 2, 1, 0, 0);
    func_100226F0(((u16 **)&D_800C35D0)[arg2], size * 2);
    size = counts[2];
    if (size < counts[0]) {
        size = counts[0];
    }
    D_800C35D8[arg2] = func_10003C40(size * 2, 1, 0, 0);
    func_100226F0(D_800C35D8[arg2], size * 2);
    D_800C35E0[arg2] = (s32)func_10003C40(counts[3] * 4, 1, 0, 0);
    D_800C3A50[arg2] = func_10003C40(counts[0] * sizeof(Game49D30Curve), 1, 0, 0);
    for (i = 0; i < counts[0]; i++) {
        if (((u16 *)D_800C35C8[arg2])[i] != 0) {
            ((Game49D30Curve *)D_800C3A50[arg2])[i].unk_4 = func_10003C40(((u16 *)D_800C35C8[arg2])[i] * 4, 1, 0, 0);
            ((Game49D30Curve *)D_800C3A50[arg2])[i].unk_38 = func_10003C40(0x194, 1, 0, 0);
        }
    }
    D_800C3958[arg2] = func_10003C40(counts[0] * 0x44, 1, 0, 0);
    for (i = 0; i < counts[0]; i++) {
        ((u8 *(*)[30])D_800C3960)[arg2][i] = func_10003C40(0x10, 1, 0, 0);
    }
    for (i = 0; i < counts[0]; i++) {
        D_800C35D8[arg2][i] = 0;
        ((u16 **)&D_800C35D0)[arg2][i] = 0;
        ((u16 *)D_800C35C8[arg2])[i] = 0;
    }
    D_800C363A[arg2] = counts[0];
    k = 1;
    for (i = 0; i < counts[0]; i++) {
        ((u16 *)D_800C35C8[arg2])[i] = keys[k].packed >> 3;
        ((s32 (*)[30])D_800C3868)[arg2][i] = keys[k].value;
        k++;
    }
    D_800C35F0[arg2] = (void *)keys[k].value;
    k += counts[0];
    for (i = 0; i < counts[1]; i++) {
        ((u16 **)&D_800C35D0)[arg2][i] = keys[k].packed >> 3;
        ((s32 (*)[30])D_800C3778)[arg2][i] = keys[k].value;
        k++;
    }
    for (i = 0; i < counts[2]; i++) {
        D_800C35D8[arg2][i] = keys[k].packed >> 3;
        ((s32 (*)[30])D_800C3688)[arg2][i] = keys[k].value;
        k++;
    }
    for (i = 0; i < counts[3]; i++) {
        ((s32 *)D_800C35E0[arg2])[i] = keys[k].value;
        k++;
    }
    if (arg3 != 0) {
        D_800840FC[arg3](arg0, arg1, arg2, arg4);
    }
    D_800C3C9A = func_1501CFF8(arg2);
    D_800C3D50 = (s32)func_10003C40(D_800C3C9A * 12, 1, 0, 0);
    D_800C35B0[arg2] = 0;
    func_1501CDC0(arg2);
    func_1501CE54(arg2);
    func_15022BA4(arg2);
    for (i = 0; i < D_800C363A[arg2]; i++) {
        func_15020388(i, arg2);
    }
    func_150238D0();
    D_800C35EA[arg2] = 1;
    D_800C3638 = 1;
    func_15022234(arg2);
    func_15022248(arg2);
    if (D_800C363A[arg2] == 0) {
        func_1501E81C(0, arg2);
    }
    func_150242F8(1, arg2);
    func_1501EC38(arg2);
    func_15022848(arg2);
    func_15022754(arg2);
    func_15022528(arg2);
    func_15020EC4(arg2);
    D_800DBFF4 = 4;
    func_1501DAAC(arg2);
}
typedef struct Game49D30ColorEvent {
    u8 pad0[5];
    s8 color;
    s16 mode;
} Game49D30ColorEvent;

s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_80084110[];
extern u8 D_800C3C99;
extern u8 D_800C35A9;
extern u8 D_800C3C9C;
extern u8 D_800C35AA;

void func_1501DAAC(s32 arg0) {
    s32 i;
    s32 best;
    Game49D30ColorEvent *event;
    s32 result;
    u32 obj;

    D_800C3C99 = 0;
    D_800C35A9 = 0;
    D_800C3C9C = 0;
    D_800C35AA = 0;
    D_800C3C8E = 0;
    best = -1;
    for (i = 0; i < D_800C363A[arg0]; i++) {
        obj = ((s32 *)(D_800C3688 + arg0 * 0x78))[i];
        if (obj != 0) {
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, (void **)&event, 1, 0x1E, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C3C99 = 1;
            }
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, (void **)&event, 1, 0xE, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C3C9C = 1;
            }
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, (void **)&event, 1, 0x68, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C35AA = 1;
            }
            event = NULL;
            func_15023BB0(obj + 0x18, 5, i, (void **)&event, 1, 0x44, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C35A9 = 1;
            }
            event = NULL;
            result = func_15023BB0(obj + 0x18, 5, i, (void **)&event, 1, 0x77, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C3C8E = result;
            }
            event = NULL;
            result = func_15023BB0(obj + 0x18, 5, i, (void **)&event, 1, 1, 1, 0, 0, 0, arg0);
            if ((event != NULL) && ((best == -1) || (result < best))) {
                best = result;
                if (event->mode == 1) {
                    func_1517EE40(D_80084110[event->color * 3 + 0], D_80084110[event->color * 3 + 1], D_80084110[event->color * 3 + 2], 0, 1, 0);
                } else {
                    func_1517EE40(D_80084110[event->color * 3 + 0], D_80084110[event->color * 3 + 1], D_80084110[event->color * 3 + 2], 0, 0, 0);
                }
            }
        }
    }
    D_800C35B0[arg0] = D_800C3C8E;
}
void func_150242F8(s32, s32);
void func_1501EC38(s32);
void func_15020EC4(s32);
void func_1501E81C(s32, s32);
s32 func_150229E4(void *);
void func_1502178C(void *, s32, s32);
extern s32 D_800BEA08;
extern s32 D_800C35B0[];
extern u8 D_800C3E78;
extern u8 D_800CC2D0;

void func_1501DE18(s32 arg0) {
    s32 i;

    D_800C35B0[arg0] = D_800C3640[arg0] + D_800BEA08;
    func_150242F8(1, 0);
    func_1501EC38(0);
    func_150242F8(0, 0);
    func_15020EC4(0);
    for (i = 0; i < 25; i++) {
        if (*(s32 *)((u8 (*)[0x32C])&D_800CC2D0)[i] == 0) {
            continue;
        }
        D_800C3E78 = i;
        if (func_150229E4(((u8 (*)[0x32C])&D_800CC2D0)[i]) != 0) {
            func_1502178C(((u8 (*)[0x32C])&D_800CC2D0)[i], arg0, -1);
        }
    }
    func_1501E81C(1, arg0);
}
void func_1501DE18(s32);
s32 func_100127D0(void);
void func_151F2BA8(void);
void *func_15072208(void *, s32);
void func_15060F28(u8 *, s32);
void func_1000E17C(void);
extern u8 D_800C35A9;
extern u8 D_800C35C4;
extern s8 D_800C3C8A;
extern u8 D_800C3C8D;
extern u8 D_800C3C99;
extern u8 D_800D121C;
extern u8 D_800DBFF4;
extern u8 D_800C3663;
extern u8 D_800C3672;

void func_1501DF04(s32 arg0) {
    u8 *temp_v0;
    u8 *var_v0;
    u8 *end_v1;
    u8 temp_s0;
    u8 temp_s0_2;

    if (func_100127D0() != 0) {
        func_151F2BA8();
    }
    temp_v0 = func_15072208(&D_800CC2D0, 0);
    if (temp_v0 != 0) {
        func_15060F28(temp_v0, 0);
    }
    temp_s0 = D_800C3C99;
    func_1501DE18(arg0);
    if ((temp_s0 != 0) && (D_800C35C4 == 0)) {
        do {
            temp_s0_2 = D_800C3C99;
            func_1501DE18(arg0);
        } while ((temp_s0_2 != 0) && (D_800C35C4 == 0));
    }
    if ((D_800C35A9 == 0) && (D_800C3C8A != 1) && (D_800C3C8D == 0)) {
        func_1517EE40(0, 0, 0, 0x1E, 0, 0);
    }
    end_v1 = (var_v0 = &D_800CC2D0, &D_800D121C);
    do {
        if (*(s32 *)var_v0 != 0) {
            *(s8 *)(var_v0 + 0xA4) = 0;
        }
        var_v0 += 0x32C;
    } while (var_v0 != end_v1);
    D_800C3663 = 0;
    func_1000E17C();
    D_800DBFF4 = 4;
    D_800C3672 = 1;
}
extern s32 D_8000030C;
extern u16 D_800BE710;
extern s32 D_800BE9F0;
extern u8 D_800C35E8;
extern u8 D_800C3C9C;
extern u8 D_800D2E40;
extern s8 D_8008FD84;
s32 func_1501D2C4(s32, s32);

s32 func_1501E05C(s32 arg0) {
    if (D_800BE9F0 == 0x1D) {
        if (D_8008FD84 != 0) {
            D_8008FD84 = 0;
            return 1;
        }
        if (D_800C35E8 != 5) {
            return 0;
        }
    }
    if (D_800BE9F0 == 0x21) {
        if ((D_800BE710 & 0x1000) && (D_8000030C == 1) && (D_800C35B0[0] >= 0x12D)) {
            return 1;
        }
        return 0;
    }
    if ((D_800BE710 & 0x20) && (D_800C3C9C == 0)) {
        if (D_800D2E40 != 0) {
            return 1;
        }
        if ((func_1501D2C4(D_800BE9F0, *(u8 *)((u32)&D_800C35E8 + (u32)arg0)) != 0) &&
            ((D_800C3C99 != 0) || ((s32)(*(u32 *)((u32)D_800C35B0 + ((u32)arg0 << 2)) + 0x1EU) < *(s32 *)((u32)D_800C3640 + ((u32)arg0 << 2))))) {
            return 1;
        }
    }
    return 0;
}
void func_1000E17C(void);
void func_1501DF04(s32);
s32 func_1501E05C(s32);
void func_151F2D6C(s32, s32);
extern s8 D_8008FD84;
extern u8 D_800C3C88;
extern u8 D_800C3C89;
extern u8 D_800C35EA[];

s32 func_151F2CDC(void);

void func_1501E1B4(s32 arg0) {
    if (D_800C3C88 == 0) {
        if (D_800C35EA[arg0] != 1) {
            return;
        }
        if (func_1501E05C(arg0) == 0) {
            return;
        }
        D_8008FD84 = 0;
        if (D_800C3640[arg0] - D_800C35B0[arg0] < 0x5B) {
            return;
        }
        D_800C3C88 = 1;
        D_800C3C89 = 0x1E;
        func_1517EE40(0, 0, 0, 0x1E, 1, 0);
        func_1000E17C();
        if ((func_151F2CDC() == 1) || (func_151F2CDC() == 2)) {
            func_151F2D6C(0, 0x2B02);
        }
    } else if (D_800C3C88 == 1) {
        if (D_800BEA08 < D_800C3C89) {
            D_800C3C89 -= D_800BEA08;
            return;
        }
        D_800C3C89 = 0;
        D_800C3C88 = 2;
        func_1501DF04(arg0);
        D_800C3C88 = 0;
    }
}
void func_1501E400(s32);
extern u8 D_800C3C8C;

void func_1501E2F8(s32 arg0) {
    if ((D_800C35EA[arg0] == 1) && (D_800C35B0[arg0] >= D_800C3640[arg0])) {
        if (D_800C3C8C == 0) {
            func_1501E81C(0, arg0);
            if (D_800C35EA[arg0] == 1) {
                func_1501E400(0);
                func_150242F8(1, 0);
                func_1501EC38(0);
                func_150242F8(0, 0);
                func_15020EC4(0);
                func_1501E2F8(0);
            }
        } else {
            D_800C3C8C = 2;
        }
    }
}
void func_15080228(void);
void func_1501E1B4(s32);
s32 func_151F2CDC(void);
extern u8 D_800BEAC0;
extern s32 D_800C35B8[];
extern u8 D_800C35C0[];
extern u8 D_800C3A58;
extern u16 D_800C3C8E;

void func_1501E400(s32 arg0) {
    if (D_800C3A58 != 0) {
        D_800C3A58 -= 1;
    }
    D_800C35B8[arg0] = D_800C35B0[arg0];
    if (D_800C35EA[arg0] == 1) {
        func_1501E1B4(arg0);
        if ((arg0 != 0) || (D_800BEAC0 == 0)) {
            D_800C35B0[arg0] += D_800BEA08;
        }
        if ((D_800C35C0[arg0] == 0) &&
            (D_800C3C8E == D_800C35B8[arg0]) &&
            (D_800C3C8E != D_800C35B0[arg0])) {
            D_800C35B8[arg0] = -1;
        }
        if (func_151F2CDC() == 1) {
            func_15080228();
        }
        if (D_800C35B0[arg0] >= D_800C3640[arg0]) {
            D_800C35B0[arg0] = D_800C3640[arg0];
        }
    }
}
void func_10004074(s32);
extern s32 D_800C35E0[];
extern void *D_800C3A50[];
extern u8 *D_800C3958[];

void func_1501E540(s32 arg0) {
    s32 index;
    u16 *count;

    if (D_800C3668[arg0] != 0) {
        count = *(u16 **)D_800C3668[arg0];
        index = 0;
        if ((s32)*count > 0) {
            do {
                if (((u16 *)D_800C35C8[arg0])[index] != 0) {
                    func_10004074(*(s32 *)((u8 *)D_800C3A50[arg0] + (index << 6) + 4));
                    func_10004074(*(s32 *)((u8 *)D_800C3A50[arg0] + (index << 6) + 0x38));
                }
                index++;
            } while (index < (s32)*count);
            index = 0;
        }
        func_10004074((s32)D_800C3A50[arg0]);
        D_800C3A50[arg0] = 0;
        func_10004074((s32)D_800C3958[arg0]);
        D_800C3958[arg0] = 0;
        if ((s32)*count > 0) {
            s32 *cursor;

            cursor = (s32 *)((u8 *)D_800C3960 + arg0 * 0x78);
            do {
                func_10004074(*cursor);
                *cursor = 0;
                index++;
                cursor++;
            } while (index < (s32)*count);
        }
        func_10004074((s32)D_800C35C8[arg0]);
        func_10004074(*(s32 *)((u8 *)&D_800C35D0 + arg0 * 4));
        func_10004074((s32)D_800C35D8[arg0]);
        func_10004074(D_800C35E0[arg0]);
        D_800C35C8[arg0] = 0;
        *(s32 *)((u8 *)&D_800C35D0 + arg0 * 4) = 0;
        D_800C35D8[arg0] = 0;
        D_800C35E0[arg0] = 0;
        func_10004074(D_800C3D50);
        D_800C3D50 = 0;
        func_10004074(D_800C3668[arg0]);
        D_800C3668[arg0] = 0;
    }
}
void *func_15083E90(u8);
extern void *D_800C35F0[];

void func_1501E73C(s32 arg0) {
    s32 i;
    u8 *entry;
    u8 *obj;

    for (i = 0; i < D_800C363A[arg0]; i++) {
        entry = (u8 *)D_800C35F0[arg0] + i * 8;
        if (*(u16 *)entry == 2) {
            obj = func_15083E90(entry[2]);
            if (obj == NULL) {
                continue;
            }
            if (obj[0x6C] >= 0xA) {
                obj[0x6C] = 0;
                obj[0x6A] = 0;
            }
            if (obj[0x6D] >= 0xA) {
                obj[0x6D] = 0;
                obj[0x6B] = 0;
            }
            func_1507EABC((struct GameAB760State *)obj);
        }
    }
}
typedef struct Game49D30TransitionView {
    u8 pad0[0x19C];
    f32 field19C;
    f32 field1A0;
} Game49D30TransitionView;

void func_1501D348(s32, s32, s32, s32, s32);
void func_1501EA18(s32);
void func_150233E4(void);
void func_1510B32C(s32, f32, f32, f32);
void func_15169040(s32, u8);
extern u8 D_800C35C3;
extern u8 D_800C3671;
extern u8 D_800C3683;
extern u8 D_800C3C90;
extern s32 D_800C3C94;
extern void *D_800DBFF0;

void func_150235DC(s32);
void func_1501E81C(s32 arg0, s32 arg1) {
    Game49D30TransitionView *view;

    view = D_800DBFF0;
    if (D_800C35EA[arg1] != 0) {
        {
            // RULE-EXCEPTION: one-byte buffer, the reference stores the event byte at word-aligned 0x40($sp) (0x1501E870 addiu $a0,$sp,0x40); a scalar u8 sits at 0x43 and scores 8
            u8 event[1];
            s32 code;

            event[0] = (&D_800C35E8)[arg1];
            code = arg0 != 0 ? 0xF : 0x10;
            func_15169040((s32)event, code);
        }
        D_800C35B8[arg1] = -0x64;
        D_800C35B0[arg1] = D_800C3C8E;
        func_1501D258(D_800BE9F0, (&D_800C35E8)[arg1]);
        D_800C35EA[arg1] = 0;
        D_800C3638 = 0;
        func_1501E73C(arg1);
        func_150233E4();
        D_800C3662 = 0;
        D_800C3683 = 0;
        func_150235DC(arg1);
        func_1501EA18(arg1);
        func_1501E540(arg1);
        D_800C3648 = 0.0f;
        D_800C364C = 0.0f;
        D_800C3650 = 0.0f;
        func_1510B32C(0, view->field19C, view->field1A0, 1.0f);
        if (D_800C35C2 != 0) {
            // RULE-EXCEPTION: uninitialised read on the non-0x25 path, the reference stores 0x38($sp) only at 0x1501E984 yet loads it at 0x1501E9B0; initialising it scores 645
            s32 previousMode;
            s32 mode;

            D_800C35EA[arg1] = 2;
            mode = D_800C35C3;
            if (D_800C35C3 == 0x25) {
                previousMode = D_800BE9F0;
                D_800BE9F0 = 0x25;
                // RULE-EXCEPTION: same-value store, the reference copies 0x25 into $a0 at 0x1501E980 (move a0,t0); without it scores 200
                mode = 0x25;
            }
            D_800C3671 = 0;
            func_1501D348(mode, D_800C35C2 - 1, arg1, D_800C3C90, D_800C3C94);
            if (D_800C35C3 == 0x25) {
                D_800BE9F0 = previousMode;
            }
            return;
        }
        if (D_800C3C8B != 0) {
            func_1517EE40(0, 0, 0, 0x1E, 0, 0);
        }
        D_8008FD84 = 0;
        D_800C3670 = 0;
        D_800C3671 = 0;
    }
}
typedef struct {
    s16 field_0;
    s16 field_2;
    s16 field_4;
} Game49D30Position;

extern Game49D30Position D_800C358C;
extern f32 D_800C3594;
extern s16 D_800C3598[];
extern f32 D_800C35A0;

typedef struct Game49D30Event {
    s32 field0, field4;
    f32 field8;
    f32 fieldC;
    s32 field10;
    f32 field14, field18, field1C;
    f32 field20, field24, field28;
    f32 field2C, field30, field34;
} Game49D30Event;

Game49D30Event D_800C3600;
extern f32 D_800969C4, D_800969C8;
void func_1512D560(void *, s32, void *);
void func_150228E4(s32);
void func_150227BC(s32);

typedef struct Game49D30ResetActor {
    s32 unk_00;
    u8 unk_04[0xA0];
    u8 unk_A4;
    u8 unk_A5[0x13];
    f32 unk_B8;
    u8 unk_BC[8];
    f32 unk_C4;
    u8 unk_C8[0x264];
} Game49D30ResetActor;

void func_1501EA18(s32 arg0) {
    struct108 *owner = D_800DBFF0;
    Game49D30ResetActor *actor;

    D_800C3600.field0 = 1;
    D_800C3600.field4 = arg0;
    D_800C3600.field14 = owner->unk2F8;
    D_800C3600.field18 = owner->unk2FC;
    D_800C3600.field1C = owner->unk300;
    D_800C3600.field20 = 0.0f;
    D_800C3600.field24 = owner->unk388;
    D_800C3600.field28 = owner->unk37C;
    if (D_800C3671 == 0) {
        func_1512D560(owner, 7, &D_800C3600);
        if (D_800C3674 != D_800969C4) {
            D_800C3600.fieldC = D_800C3674;
            func_1512D560(owner, 8, &D_800C3600);
        }
        if (D_800C3678 != D_800969C8) {
            D_800C3600.fieldC = D_800C3678;
            D_800C3600.field10 = D_800C367C;
            func_1512D560(owner, 0xA, &D_800C3600);
        }
    }
    if (D_800C35C2 == 0 && D_800C3671 == 0) {
        if (D_800C3680 == 0) {
            func_1512D560(owner, 6, (void *)arg0);
        } else {
            D_800C3680 = 0;
        }
    }
    if (D_800C365A[arg0] == 0) {
        func_150228E4(arg0);
    }
    func_150227BC(arg0);
    // RULE-EXCEPTION: layout, the assignment and `do` must share a line (30 when split; same shape as game_58F80.c).
    actor = (Game49D30ResetActor *)&D_800CC2D0; do {
        if (actor->unk_00 != 0 && func_150229E4(actor) != 0) {
            actor->unk_A4 = 0;
            actor->unk_B8 = 0.0f;
            actor->unk_C4 = 0.0f;
        }
        actor++;
    } while (actor != (Game49D30ResetActor *)&D_800D121C);
    if (D_800C35C2 == 0) {
        D_800C3A58 = 2;
        D_800C3663 = 0;
        D_800C3594 = D_800C35A0;
        D_800C358C.field_0 = D_800C3598[0];
        D_800C358C.field_2 = D_800C3598[1];
        D_800C358C.field_4 = D_800C3598[2];
    }
}

typedef struct Game49D30Track {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
} Game49D30Track;

typedef struct Game49D30Key {
    f32 value;
    u8 unk4;
    u8 channel;
    s16 time;
} Game49D30Key;

typedef struct Game49D30Channel {
    u16 type;
    u8 actor;
    s8 target;
    s16 offsetY;
    u8 pad6[2];
} Game49D30Channel;

#define ARRAY_COUNT(array) (s32)(sizeof(array) / sizeof((array)[0]))
#define TRACK(set, track) (((Game49D30Track *)D_800C3958[set])[track])
#define KEYS(set, track) (((Game49D30Key *(*)[30])D_800C3778)[set][track])
#define KEY_COUNT(set, track) (((u16 **)&D_800C35D0)[set][track])
#define ORIGIN(set, track) (((s16 *(*)[30])D_800C3868)[set][track])
#define CHANNEL_TYPE(set, track) (((Game49D30Channel *)D_800C35F0[set])[track].type)

void func_1501FC8C(s32, f32, f32 *, f32 *, f32 *, s32);
void func_1501FE68(s32, f32, f32 *, s32);
f32 func_150497E0(f32 *, s32, f32);
extern u8 D_800C3868[];

void func_1501EC38(s32 arg0) {
    s32 start[15];
    s32 end[15];
    s32 index[15];
    s32 mode[15];
    f32 first[15];
    f32 last[15];
    s32 count[15];
    f32 values[15];
    s32 j;
    s32 k;
    s32 i;
    f32 t;
    s32 flags;
    s32 need;
    s32 skip;
    f32 points[4];
    s32 slot;
    s32 lo;
    Game49D30Key *key;
    s32 ch;
    s32 seen;
    s32 hi;
    s32 m;

    if (D_800C35EA[arg0] != 1) {
        return;
    }
    D_800C3638 = 0;
    for (i = 0; i < D_800C363A[arg0]; i++) {
        if (((u16 *)D_800C35C8[arg0])[i] != 0) {
            TRACK(arg0, i).unk0 = ORIGIN(arg0, i)[0];
            TRACK(arg0, i).unk4 = ORIGIN(arg0, i)[1];
            TRACK(arg0, i).unk8 = ORIGIN(arg0, i)[2];
        } else {
            TRACK(arg0, i).unk0 = 0.0f;
            TRACK(arg0, i).unk4 = 0.0f;
            TRACK(arg0, i).unk8 = 0.0f;
        }
        if (CHANNEL_TYPE(arg0, i) == 4) {
            TRACK(arg0, i).unkC = 64.0f;
            TRACK(arg0, i).unk10 = 0.0f;
            TRACK(arg0, i).unk14 = 20.0f;
            TRACK(arg0, i).unk18 = 255.0f;
            TRACK(arg0, i).unk1C = 62.5f;
            TRACK(arg0, i).unk20 = 50.0f;
            TRACK(arg0, i).unk24 = 0.0f;
            TRACK(arg0, i).unk28 = 0.0f;
            TRACK(arg0, i).unk2C = 0.0f;
            TRACK(arg0, i).unk34 = 0.0f;
        } else {
            TRACK(arg0, i).unkC = 0.0f;
            TRACK(arg0, i).unk10 = D_800C35A4;
            TRACK(arg0, i).unk14 = 0.0f;
            TRACK(arg0, i).unk18 = -9999.0f;
            TRACK(arg0, i).unk1C = -9999.0f;
            TRACK(arg0, i).unk20 = -9999.0f;
            TRACK(arg0, i).unk24 = 0.0f;
            TRACK(arg0, i).unk28 = 0.0f;
            TRACK(arg0, i).unk2C = 0.0f;
            TRACK(arg0, i).unk3C = -9999.0f;
            TRACK(arg0, i).unk40 = -9999.0f;
            TRACK(arg0, i).unk30 = -9999.0f;
        }
        TRACK(arg0, i).unk38 = 0.0f;
        if (CHANNEL_TYPE(arg0, i) == 1) {
            TRACK(arg0, i).unk34 = -9999.0f;
        } else if (CHANNEL_TYPE(arg0, i) == 2) {
            TRACK(arg0, i).unk34 = 255.0f;
        } else if (CHANNEL_TYPE(arg0, i) == 5) {
            TRACK(arg0, i).unk18 = 32.0f;
            TRACK(arg0, i).unk1C = 32.0f;
            TRACK(arg0, i).unk34 = 1.0f;
        } else if (CHANNEL_TYPE(arg0, i) == 3) {
            TRACK(arg0, i).unk18 = -9999.0f;
            TRACK(arg0, i).unk1C = -9999.0f;
            TRACK(arg0, i).unk20 = -9999.0f;
            TRACK(arg0, i).unk34 = 255.0f;
        }
        if (KEYS(arg0, i) != NULL) {
            for (k = 0; k < ARRAY_COUNT(start); k++) {
                end[k] = -9999;
                start[k] = -9999;
                index[k] = -9999;
                mode[k] = 1;
                count[k] = 0;
                first[k] = -9999.0f;
                last[k] = -9999.0f;
            }
            for (k = 0; k < KEY_COUNT(arg0, i); k++) {
                key = &KEYS(arg0, i)[k];
                ch = key->channel;
                if (index[ch] == -9999) {
                    if (key->time >= D_800C35B0[arg0]) {
                        index[ch] = count[ch];
                        end[ch] = key->time;
                    } else {
                        mode[ch] = key->unk4;
                        start[ch] = key->time;
                    }
                }
                last[ch] = key->value;
                if (-9999.0f == first[ch]) {
                    first[ch] = key->value;
                }
                count[ch]++;
            }
            for (k = 0; k < ARRAY_COUNT(values); k++) {
                values[k] = -9999.0f;
                if (start[k] == -9999 && end[k] == -9999) {
                    continue;
                }
                if (start[k] == -9999) {
                    values[k] = first[k];
                } else if (end[k] == -9999) {
                    values[k] = last[k];
                } else {
                    t = (f32)(D_800C35B0[arg0] - start[k]) / (f32)(end[k] - start[k]);
                    flags = 6;
                    lo = -1;
                    if (mode[k] == 0) {
                        s32 found;
                        if (index[k] - 2 >= 0) {
                            flags = 7;
                            skip = index[k] - 2;
                            need = 3;
                            slot = 0;
                        } else {
                            skip = index[k] - 1;
                            need = 2;
                            slot = 1;
                        }
                        if (index[k] + 1 < count[k]) {
                            flags |= 8;
                            need++;
                        }
                        found = 0;
                        for (j = 0; j < KEY_COUNT(arg0, i); j++) {
                            if (need == 0) {
                                break;
                            }
                            key = &KEYS(arg0, i)[j];
                            if (k == key->channel) {
                                if (found == skip) {
                                    points[slot++] = key->value;
                                    need--;
                                } else {
                                    found++;
                                }
                            }
                        }
                        if (!(flags & 1)) {
                            points[0] = points[1];
                        }
                        if (!(flags & 8)) {
                            points[3] = points[2];
                        }
                        values[k] = func_150497E0(points, 0, t);
                    } else {
                        seen = 0;
                        for (m = 0; m < KEY_COUNT(arg0, i); m++) {
                            key = &KEYS(arg0, i)[m];
                            if (k == key->channel) {
                                if (lo == -1) {
                                    if (seen == index[k] - 1) {
                                        lo = m;
                                    } else {
                                        seen++;
                                    }
                                } else {
                                    hi = m;
                                    break;
                                }
                            }
                        }
                        values[k] = KEYS(arg0, i)[hi].value - KEYS(arg0, i)[lo].value;
                        values[k] *= t;
                        values[k] += KEYS(arg0, i)[lo].value;
                    }
                }
            }
            if (-9999.0f == values[10]) {
                values[10] = 0.0f;
            }
            if (*((u8 *(*)[30])D_800C3960)[arg0][i] != 0xFF) {
                func_1501FE68(i, values[10], &TRACK(arg0, i).unk10, arg0);
            } else if (-9999.0f != values[7]) {
                TRACK(arg0, i).unk10 = values[7];
            }
            if (-9999.0f != values[8]) {
                TRACK(arg0, i).unkC = values[8];
            }
            if (-9999.0f != values[6]) {
                TRACK(arg0, i).unk14 = values[6];
            }
            if (-9999.0f != values[5]) {
                TRACK(arg0, i).unk18 = values[5];
            }
            if (-9999.0f != values[4]) {
                TRACK(arg0, i).unk1C = values[4];
            }
            if (-9999.0f != values[3]) {
                TRACK(arg0, i).unk20 = values[3];
            }
            if (-9999.0f != values[1]) {
                TRACK(arg0, i).unk24 = values[1];
            }
            if (-9999.0f != values[2]) {
                TRACK(arg0, i).unk28 = values[2];
            }
            if (-9999.0f != values[0]) {
                TRACK(arg0, i).unk2C = values[0];
            }
            if (-9999.0f != values[14]) {
                TRACK(arg0, i).unk30 = values[14];
            }
            if (-9999.0f != values[9]) {
                TRACK(arg0, i).unk34 = values[9];
            }
            if (-9999.0f != values[11]) {
                TRACK(arg0, i).unk38 = values[11];
            }
            if (-9999.0f != values[13]) {
                TRACK(arg0, i).unk3C = values[13];
            }
            if (-9999.0f != values[12]) {
                TRACK(arg0, i).unk40 = values[12];
            }
            func_1501FC8C(i, values[10], &TRACK(arg0, i).unk0,
                          &TRACK(arg0, i).unk4,
                          &TRACK(arg0, i).unk8, arg0);
        }
    }
    D_800C3638 = 1;
}
void func_15020878(s32, s32, s32);
void func_1501FFE8(void *, void *, s32, s32);
extern void *D_800C35C8[];
extern u8 D_800C3868[];
extern void *D_800C3A50[];

s32 func_1501F72C(s32 arg0, f32 arg1, f32 *arg2, s32 arg3, s32 *arg4) {
    s32 key;
    s32 lo;
    s32 hi;
    s32 sample;
    Vec3f points[4];
    f32 *times;
    s32 i;
    u8 j;
    s32 interp;
    f32 t;

    lo = 0;
    hi = *(u16 *)((u8 *)D_800C35C8[arg3] + arg0 * 2) - 1;
    if (hi >= 0) {
        times = *(f32 **)((u8 *)D_800C3A50[arg3] + (arg0 << 6) + 4);
        do {
            key = (lo + hi) / 2;
            if (arg1 < times[key]) {
                hi = key - 1;
            } else {
                lo = key + 1;
            }
            if (times[key] <= arg1 && arg1 <= times[key + 1]) {
                break;
            }
        } while (hi >= lo);
    }
    *arg4 = key;
    if (key != *((u8 *)D_800C3A50[arg3] + (arg0 << 6) + 0x3C)) {
        func_15020878(arg0, key, arg3);
    }
    interp = *(u16 *)(*(u8 **)(D_800C3868 + arg3 * 0x78 + arg0 * 4) + key * 8 + 6);
    func_1501FFE8(points, *(void **)(D_800C3868 + arg3 * 0x78 + arg0 * 4), key,
                  *(u16 *)((u8 *)D_800C35C8[arg3] + arg0 * 2));
    if (interp == 0) {
        hi = 100;
        lo = 0;
        times = *(f32 **)((u8 *)D_800C3A50[arg3] + (arg0 << 6) + 0x38);
        do {
            sample = (lo + hi) / 2;
            if (arg1 < times[sample]) {
                hi = sample - 1;
            } else {
                lo = sample + 1;
            }
            if (times[sample] <= arg1 && arg1 <= times[sample + 1]) {
                break;
            }
        } while (hi >= lo);
        j = 0;
        for (i = 0; i < 2; i++) {
            t = (f32)(sample + i) * 0.01f;
            ((Vec3f *)arg2)[j].x = ((((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[11] * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[8]) * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[5]) * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[2];
            ((Vec3f *)arg2)[j].y = ((((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[12] * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[9]) * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[6]) * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[3];
            ((Vec3f *)arg2)[j].z = ((((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[13] * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[10]) * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[7]) * t + ((f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)))[4];
            j ^= 1;
        }
    } else {
        t = (*(f32 **)((u8 *)D_800C3A50[arg3] + (arg0 << 6) + 4))[key + 1] - (*(f32 **)((u8 *)D_800C3A50[arg3] + (arg0 << 6) + 4))[key];
        arg1 = arg1 - (*(f32 **)((u8 *)D_800C3A50[arg3] + (arg0 << 6) + 4))[key];
        if (t != 0) {
            arg1 = arg1 / t;
        } else {
            arg1 = 0.0f;
        }
        j = 0;
        for (i = 0; i < 2; i++) {
            ((Vec3f *)arg2)[j].x = (points[2].x - points[1].x) * arg1 + points[1].x;
            ((Vec3f *)arg2)[j].y = (points[2].y - points[1].y) * arg1 + points[1].y;
            ((Vec3f *)arg2)[j].z = (points[2].z - points[1].z) * arg1 + points[1].z;
            j ^= 1;
        }
    }
    return sample;
}
s32 func_1501F72C(s32, f32, f32 *, s32, s32 *);
extern void *D_800C35C8[];
extern u8 D_800C3868[];
extern void *D_800C3A50[];
extern f32 D_800969D4;

void func_1501FC8C(s32 arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    f32 time;
    s32 key_index;
    s32 sample_index;
    f32 positions[6];
    f32 *times;
    f32 numerator;
    f32 ratio;

    if (*(u16 *)((u8 *)D_800C35C8[arg5] + (u32)arg0 * 2U) >= 2) {
        if (arg1 > 100.0f) {
            arg1 = 100.0f;
        }
        if (arg1 < 0.0f) {
            arg1 = 0.0f;
        }
        time = *(f32 *)((u8 *)D_800C3A50[arg5] + ((u32)arg0 << 6)) * arg1 * D_800969D4;
        sample_index = func_1501F72C(arg0, time, positions, arg5, &key_index);
        if (*(u16 *)(*(u8 **)(D_800C3868 + (u32)arg5 * 0x78U + (u32)arg0 * 4U) + (u32)key_index * 8U + 6) == 0) {
            times = *(f32 **)((u8 *)D_800C3A50[arg5] + ((u32)arg0 << 6) + 0x38) + sample_index;
            arg1 = times[1] - times[0];
            numerator = time - times[0];
            if (arg1 != 0) {
                ratio = numerator / arg1;
            } else {
                ratio = 0.0f;
            }
            *arg2 = positions[0] + (positions[3] - positions[0]) * ratio;
            *arg3 = positions[1] + (positions[4] - positions[1]) * ratio;
            *arg4 = positions[2] + (positions[5] - positions[2]) * ratio;
            return;
        }
        *arg2 = positions[0];
        *arg3 = positions[1];
        *arg4 = positions[2];
    }
}
f32 func_150484A0(f32, f32);
s32 func_1501F72C(s32, f32, f32 *, s32, s32 *);
void func_1501FFE8(void *, void *, s32, s32);
extern f32 D_800969D8;
extern f32 D_800969DC;
extern void *D_800C35C8[];
extern u8 D_800C3868[];
extern void *D_800C3A50[];

void func_1501FE68(s32 arg0, f32 arg1, f32 *arg2, s32 arg3) {
    f32 t;
    Vec3f pos[2];
    f32 dx;
    f32 dz;
    s32 key;
    Vec3f points[4];

    if (*(u16 *)((u8 *)D_800C35C8[arg3] + arg0 * 2) < 2) {
        return;
    }
    if (arg1 > 100.0f) {
        arg1 = 100.0f;
    }
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
    }
    t = *(f32 *)((u8 *)D_800C3A50[arg3] + (arg0 << 6)) * arg1 * D_800969D8;
    func_1501F72C(arg0, t, (f32 *)pos, arg3, &key);
    if (*(u16 *)(*(u8 **)(D_800C3868 + arg3 * 0x78 + arg0 * 4) + key * 8 + 6) == 0) {
        dx = pos[0].x - pos[1].x;
        dz = pos[0].z - pos[1].z;
    } else {
        func_1501FFE8(points, *(void **)(D_800C3868 + arg3 * 0x78 + arg0 * 4), key,
                      *(u16 *)((u8 *)D_800C35C8[arg3] + arg0 * 2));
        dx = points[2].x - points[1].x;
        dz = points[2].z - points[1].z;
    }
    *arg2 = func_150484A0(dx, dz) * D_800969DC;
}

typedef struct {
    s16 x, y, z;
    u16 flags;
} Game1FFE8Key;

void func_1501FFE8(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 flags;
    s32 index;
    s32 first;
    s32 count;
    s32 output;

    flags = 6;
    if (arg2 - 1 >= 0) {
        flags = 7;
        first = arg2 - 1;
        count = 3;
        output = 0;
    } else {
        first = arg2;
        count = 2;
        output = 1;
    }
    if (arg2 + 2 < arg3) {
        flags |= 8;
        count++;
    }
    for (index = first; index < first + count; index++) {
        ((Vec3f *)arg0)[output].x = ((Game1FFE8Key *)arg1)[index].x;
        ((Vec3f *)arg0)[output].y = ((Game1FFE8Key *)arg1)[index].y;
        ((Vec3f *)arg0)[output].z = ((Game1FFE8Key *)arg1)[index].z;
        output++;
    }
    if (!(flags & 1)) {
        ((Vec3f *)arg0)[0].x = ((Vec3f *)arg0)[1].x;
        ((Vec3f *)arg0)[0].y = ((Vec3f *)arg0)[1].y;
        ((Vec3f *)arg0)[0].z = ((Vec3f *)arg0)[1].z;
    }
    if (!(flags & 8)) {
        ((Vec3f *)arg0)[3].x = ((Vec3f *)arg0)[2].x;
        ((Vec3f *)arg0)[3].y = ((Vec3f *)arg0)[2].y;
        ((Vec3f *)arg0)[3].z = ((Vec3f *)arg0)[2].z;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15020388(s32 arg0, s32 arg1) {
    s32 i;
    s32 k;
    f32 pts[4][3];
    f32 buf[2][3];
    f32 t;
    f32 d[3];
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 total;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 kind;
    u8 cur;

    if (((u16 *)D_800C35C8[arg1])[arg0] >= 2) {
        ((Game49D30Curve *)D_800C3A50[arg1])[arg0].unk_3C[0] = 0xFF;
        total = 0.0f;
        cur = 0;
        for (i = 0; i < ((u16 *)D_800C35C8[arg1])[arg0] - 1; i++) {
            kind = ((Game1FFE8Key *(*)[30])D_800C3868)[arg1][arg0][i].flags;
            func_1501FFE8(pts, ((Game1FFE8Key *(*)[30])D_800C3868)[arg1][arg0], i, ((u16 *)D_800C35C8[arg1])[arg0]);
            ((Game49D30Curve *)D_800C3A50[arg1])[arg0].unk_4[i] = total;
            if (kind == 0) {
                for (k = 0; k < 3; k++) {
                    a[k] = -0.5f * pts[0][k] + 1.5f * pts[1][k] + -1.5f * pts[2][k] + 0.5f * pts[3][k];
                    b[k] = pts[0][k] + -2.5f * pts[1][k] + 2.0f * pts[2][k] + pts[3][k] * -0.5f;
                    c[k] = -0.5f * pts[0][k] + pts[2][k] * 0.5f;
                    d[k] = pts[1][k];
                }
                for (k = 0; k < 3; k++) {
                    buf[!cur][k] = d[k];
                }
                for (t = 0.01f; t <= 1.0f; t += 0.01f) {
                    buf[cur][0] = ((a[0] * t + b[0]) * t + c[0]) * t + d[0];
                    buf[cur][1] = ((a[1] * t + b[1]) * t + c[1]) * t + d[1];
                    buf[cur][2] = ((a[2] * t + b[2]) * t + c[2]) * t + d[2];
                    dist = buf[cur][0] - buf[!cur][0];
                    dist *= dist;
                    dy = buf[cur][1] - buf[!cur][1];
                    dy *= dy;
                    dz = buf[cur][2] - buf[!cur][2];
                    dz *= dz;
                    dist += dy + dz;
                    if (dist != 0.0f) {
                        total += sqrtf(dist);
                    }
                    cur ^= 1;
                }
            } else {
                total += sqrtf((pts[2][0] - pts[1][0]) * (pts[2][0] - pts[1][0]) + (pts[2][1] - pts[1][1]) * (pts[2][1] - pts[1][1]) + (pts[2][2] - pts[1][2]) * (pts[2][2] - pts[1][2]));
            }
        }
        ((Game49D30Curve *)D_800C3A50[arg1])[arg0].unk_4[i] = total;
        ((Game49D30Curve *)D_800C3A50[arg1])[arg0].unk_0 = total;
        ((Game49D30Curve *)D_800C3A50[arg1])[arg0].unk_3C[0] = 0xFF;
    }
}
#define CURVE(set, track) (((Game49D30Curve *)D_800C3A50[set])[track])

void func_15020878(s32 arg0, s32 arg1, s32 arg2) {
    // RULE-EXCEPTION: frame, the reference keeps one named home at the top of the frame that the code never touches;
    // without this local the homes below it move up 4 bytes (151)
    s32 count;
    s32 i;
    f32 points[4][3];
    f32 pos[2][3];
    u8 j;
    f32 c0[3];
    f32 c1[3];
    f32 c2[3];
    f32 c3[3];
    f32 total;
    s32 k;
    f32 t;
    f32 dx;
    f32 dy;
    s32 interp;
    f32 dz;

    if (arg1 >= ((u16 *)D_800C35C8[arg2])[arg0] - 1) {
        return;
    }
    total = CURVE(arg2, arg0).unk_4[arg1];
    interp = ((Game1FFE8Key *(*)[30])D_800C3868)[arg2][arg0][arg1].flags;
    j = 0;
    func_1501FFE8(points, ((Game1FFE8Key *(*)[30])D_800C3868)[arg2][arg0], arg1, ((u16 *)D_800C35C8[arg2])[arg0]);
    if (interp == 0) {
        for (i = 0; i < 3; i++) {
            c3[i] = -0.5f * points[0][i] + 1.5f * points[1][i] + -1.5f * points[2][i] + points[3][i] * 0.5f;
            c2[i] = points[0][i] + -2.5f * points[1][i] + 2.0f * points[2][i] + points[3][i] * -0.5f;
            c1[i] = -0.5f * points[0][i] + points[2][i] * 0.5f;
            c0[i] = points[1][i];
            CURVE(arg2, arg0).unk_8[0][i] = c0[i];
            CURVE(arg2, arg0).unk_8[1][i] = c1[i];
            CURVE(arg2, arg0).unk_8[2][i] = c2[i];
            CURVE(arg2, arg0).unk_8[3][i] = c3[i];
        }
        CURVE(arg2, arg0).unk_38[0] = total;
        for (i = 0; i < 3; i++) {
            pos[!j][i] = c0[i];
        }
        k = 1;
        for (t = 0.01f; t <= 1.0f; t += 0.01f) {
            pos[j][0] = ((c3[0] * t + c2[0]) * t + c1[0]) * t + c0[0];
            pos[j][1] = ((c3[1] * t + c2[1]) * t + c1[1]) * t + c0[1];
            pos[j][2] = ((c3[2] * t + c2[2]) * t + c1[2]) * t + c0[2];
            dx = pos[j][0] - pos[!j][0];
            dx *= dx;
            dy = pos[j][1] - pos[!j][1];
            dy *= dy;
            dz = pos[j][2] - pos[!j][2];
            dz *= dz;
            dx += dy + dz;
            if (dx != 0.0f) {
                dx = sqrtf(dx);
                total += dx;
            }
            CURVE(arg2, arg0).unk_38[k] = total;
            k++;
            j ^= 1;
        }
    } else {
        total = CURVE(arg2, arg0).unk_4[arg1 + 1] - total;
        for (k = 0; k < 101; k++) {
            CURVE(arg2, arg0).unk_38[k] = (f32)k * total / 101.0f;
        }
    }
    CURVE(arg2, arg0).unk_3C[0] = arg1;
}
typedef struct Game49D30Prop {
    f32 unk_00[3];
    u8 unk_0C[4];
    s16 position[3];
    u8 unk_16[0x16];
    f32 unk_2C[3];
    u8 unk_38[0x16];
    u8 unk_4E;
    u8 unk_4F[0x20];
    u8 unk_6F;
    u8 unk_70[0x1A];
    u8 unk_8A;
} Game49D30Prop;

s32 func_15023264(s32, s32);
void func_15128CB0(void *);
void func_1517D5FC(s16, s16, s16, s32, s32, s32);

void func_15020EC4(s32 arg0) {
    s32 i;
    s32 pass;
    struct108 *owner;
    f32 field3C;
    f32 field40;
    Game49D30Prop *model;
    f32 limited;
    s32 alpha;

    if (D_800C35EA[arg0] != 1) {
        return;
    }
    D_800C3638 = 0;
    if (D_800C35F8 == 0xFF) {
        D_800C35F8 = func_15023264(arg0, D_800C35B0[arg0]);
    }
    for (pass = 0; pass != 2; pass++) {
        for (i = 0; i < D_800C363A[arg0]; i++) {
            if (((u16 **)&D_800C35D0)[arg0][i] == 0) {
                continue;
            }
            if (((u16 *)D_800C35C8[arg0])[i] == 0) {
                continue;
            }
            if (pass == 0) {
                if (((Game49D30Channel *)D_800C35F0[arg0])[i].type == 1) {
                    continue;
                }
            } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].type != 1) {
                continue;
            }
            if (((Game49D30Channel *)D_800C35F0[arg0])[i].type == 1) {
                owner = D_800DBFF0;
                if (i != D_800C35F8) {
                    continue;
                }
                if (!(owner->unk2C & 0x40000)) {
                    if (D_800C3671 == 0) {
                        func_1512D560(owner, 5, (void *)arg0);
                    }
                    func_15128CB0(owner);
                }
                if (-9999.0f == TRACK(arg0, i).unk34) {
                    D_800C3600.field8 = 0.0f;
                } else {
                    if (TRACK(arg0, i).unk34 < -20.0f) {
                        TRACK(arg0, i).unk34 = -20.0f;
                    } else {
                        if (TRACK(arg0, i).unk34 > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(arg0, i).unk34;
                        }
                        TRACK(arg0, i).unk34 = limited;
                    }
                    D_800C3600.field8 = TRACK(arg0, i).unk34;
                }
                if (-9999.0f == TRACK(arg0, i).unk3C) {
                    field3C = 0.0f;
                } else {
                    if (TRACK(arg0, i).unk3C < -20.0f) {
                        TRACK(arg0, i).unk3C = -20.0f;
                    } else {
                        if (TRACK(arg0, i).unk3C > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(arg0, i).unk3C;
                        }
                        TRACK(arg0, i).unk3C = limited;
                    }
                    field3C = TRACK(arg0, i).unk3C;
                }
                if (-9999.0f == TRACK(arg0, i).unk40) {
                    field40 = 0.0f;
                } else {
                    if (TRACK(arg0, i).unk40 < -20.0f) {
                        TRACK(arg0, i).unk40 = -20.0f;
                    } else {
                        if (TRACK(arg0, i).unk40 > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(arg0, i).unk40;
                        }
                        TRACK(arg0, i).unk40 = limited;
                    }
                    field40 = TRACK(arg0, i).unk40;
                }
                D_800C3600.field4 = arg0;
                D_800C3600.field14 = TRACK(arg0, i).unk0;
                D_800C3600.field18 = TRACK(arg0, i).unk4;
                D_800C3600.field1C = TRACK(arg0, i).unk8;
                if (((Game49D30Channel *)D_800C35F0[arg0])[i].actor == 1) {
                    D_800C3600.field0 = 0;
                    D_800C3600.field20 = TRACK(arg0, ((Game49D30Channel *)D_800C35F0[arg0])[i].target).unk0;
                    D_800C3600.field24 = (TRACK(arg0, ((Game49D30Channel *)D_800C35F0[arg0])[i].target).unk4 + ((Game49D30Channel *)D_800C35F0[arg0])[i].offsetY) + TRACK(arg0, i).unk38;
                    D_800C3600.field28 = TRACK(arg0, ((Game49D30Channel *)D_800C35F0[arg0])[i].target).unk8;
                    D_800C3600.field2C = -TRACK(arg0, i).unk14;
                    D_800C3600.field30 = field3C;
                    D_800C3600.field34 = field40;
                } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].actor == 2) {
                    struct127 *actor = func_15083E90(((Game49D30Channel *)D_800C35F0[arg0])[i].target);
                    if (actor == NULL) {
                        continue;
                    }
                    D_800C3600.field0 = 0;
                    D_800C3600.field20 = actor->x_position;
                    D_800C3600.field24 = (actor->y_position + ((Game49D30Channel *)D_800C35F0[arg0])[i].offsetY) + TRACK(arg0, i).unk38;
                    D_800C3600.field28 = actor->z_position;
                    D_800C3600.field2C = -TRACK(arg0, i).unk14;
                    D_800C3600.field30 = field3C;
                    D_800C3600.field34 = field40;
                } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].actor == 3) {
                    Game49D30Prop *target = func_151149AC(((Game49D30Channel *)D_800C35F0[arg0])[i].target);
                    if (target == NULL) {
                        continue;
                    }
                    D_800C3600.field0 = 0;
                    D_800C3600.field20 = target->position[0];
                    D_800C3600.field24 = (target->position[1] + ((Game49D30Channel *)D_800C35F0[arg0])[i].offsetY) + TRACK(arg0, i).unk38;
                    D_800C3600.field28 = target->position[2];
                    D_800C3600.field2C = -TRACK(arg0, i).unk14;
                    D_800C3600.field30 = field3C;
                    D_800C3600.field34 = field40;
                } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].actor == 0) {
                    D_800C3600.field0 = 1;
                    D_800C3600.field20 = -TRACK(arg0, i).unk14;
                    D_800C3600.field24 = TRACK(arg0, i).unkC;
                    D_800C3600.field28 = TRACK(arg0, i).unk10;
                    D_800C3600.field18 += TRACK(arg0, i).unk38;
                    D_800C3600.field2C = field3C;
                    D_800C3600.field30 = field40;
                }
                if (D_800C3671 == 0) {
                    func_1512D560(owner, 7, &D_800C3600);
                }
            } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].type == 3) {
                model = func_151149AC(((Game49D30Channel *)D_800C35F0[arg0])[i].actor);
                if (model == NULL) {
                    continue;
                }
                model->unk_4E = 0;
                // RULE-EXCEPTION: same-value store, the reference stores the cleared byte twice (sb $t0,0x6F($v0) at 0x15021498 and 0x1502149C); a single `&=` scores 650
                model->unk_6F = model->unk_6F &= ~0x80;
                model->position[0] = TRACK(arg0, i).unk0;
                model->position[1] = TRACK(arg0, i).unk4 + TRACK(arg0, i).unk38;
                model->position[2] = TRACK(arg0, i).unk8;
                model->unk_00[0] = TRACK(arg0, i).unkC;
                model->unk_00[1] = TRACK(arg0, i).unk10;
                model->unk_00[2] = TRACK(arg0, i).unk14;
                if (-9999.0f != TRACK(arg0, i).unk18) {
                    model->unk_2C[0] = TRACK(arg0, i).unk18 * 0.01f;
                }
                if (-9999.0f != TRACK(arg0, i).unk1C) {
                    model->unk_2C[1] = TRACK(arg0, i).unk1C * 0.01f;
                }
                if (-9999.0f != TRACK(arg0, i).unk20) {
                    model->unk_2C[2] = TRACK(arg0, i).unk20 * 0.01f;
                }
                alpha = TRACK(arg0, i).unk34;
                if (alpha >= 0x100) {
                    model->unk_8A = 0xFF;
                } else if (alpha < 0) {
                    model->unk_8A = 0;
                } else {
                    model->unk_8A = alpha;
                }
            } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].type == 2) {
                func_1502178C(func_15083E90(((Game49D30Channel *)D_800C35F0[arg0])[i].actor), arg0, i);
            } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].type == 4) {
                // RULE-EXCEPTION: write-only stores, the reference stores the byte to 0x94/0x98/0x9C($sp) (sw at 0x15021648, 0x15021650, 0x15021658) and never reads them; without the array the frame is 0xB8 not 0xC8 (score 2457)
                s32 color[3];

                color[0] = ((Game49D30Channel *)D_800C35F0[arg0])[i].actor;
                color[1] = ((Game49D30Channel *)D_800C35F0[arg0])[i].actor;
                color[2] = ((Game49D30Channel *)D_800C35F0[arg0])[i].actor;
            } else if (((Game49D30Channel *)D_800C35F0[arg0])[i].type == 5) {
                if (TRACK(arg0, i).unk34 >= 1.0f) {
                    func_1517D5FC(TRACK(arg0, i).unk0, TRACK(arg0, i).unk4,
                                  TRACK(arg0, i).unk8, 0, TRACK(arg0, i).unk18,
                                  TRACK(arg0, i).unk1C);
                }
            }
        }
    }
    D_800C3638 = 1;
}
typedef struct {
    u16 kind;
    u8 actor, pad3[2];
    s8 index;
    s16 height;
} Game49D30Selection;


typedef struct Game49D30PlacedActor {
    s32 kind;
    u8 unk_4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x8];
    f32 field28;
    f32 prevX;
    f32 prevY;
    f32 prevZ;
    u8 unk_38[0x4];
    f32 speed;
    f32 yaw;
    u8 unk_44[0x10];
    f32 field54;
    u8 unk_58[0x1E];
    u16 rotY;
    u16 rotX;
    u16 rotZ;
    u8 unk_7C[0x31];
    u8 fieldAD;
    u8 unk_AE[0x4];
    s16 fieldB2;
    u8 unk_B4[0x4];
    f32 fieldB8;
    u8 unk_BC[0x8];
    f32 fieldC4;
    u8 unk_C8[0x4];
    s16 fieldCC;
    u8 unk_CE[0x2];
    u8 fieldD0;
    u8 unk_D1[0x47];
    f32 floorY;
    u8 unk_11C[0x30];
    f32 scaleX;
    f32 scaleZ;
    f32 scaleX2;
    f32 scaleZ2;
    u8 unk_15C[0x24];
    f32 groundY;
    u8 field184[4];
    u8 field188[4];
    u8 field18C[0x16];
    u8 field1A2[0x2A];
    f32 field1CC;
    u8 unk_1D0[0x14C];
    f32 *speedOut;
} Game49D30PlacedActor;

typedef struct Game49D30Placement {
    f32 x;
    f32 y;
    f32 z;
    f32 fieldC;
    f32 yaw;
    f32 field14;
    f32 scaleX;
    f32 scaleZ;
    u8 unk_20[0x14];
    f32 alpha;
    f32 height;
    u8 unk_3C[0x8];
} Game49D30Placement;

void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_1506160C(u8 *, u8, u8, u8, u8);
extern u8 D_800D35DC;

void func_1502178C(void *arg0, s32 arg1, s32 arg2) {
    s32 i;
    f32 ground;
    s32 start;
    s32 end;
    Game49D30PlacedActor *actor;
    s16 angle;
    f32 old[3];
    s32 slot;
    s32 scaled;
    f32 yaw;

    if (D_800C35EA[arg1] == 1) {
        D_800C3638 = 0;
        if (arg2 != -1) {
            start = arg2;
            end = arg2 + 1;
        } else {
            start = 0;
            end = D_800C363A[arg1];
        }
        for (i = start; i < end; i++) {
            if (((u16 *)D_800C35C8[arg1])[i] == 0) {
                continue;
            }
            if (((Game49D30Selection *)D_800C35F0[arg1])[i].kind != 2) {
                continue;
            }
            actor = func_15083E90(((Game49D30Selection *)D_800C35F0[arg1])[i].actor);
            if (actor == NULL || actor != arg0) {
                continue;
            }
            slot = ((u8 *)arg0 - &D_800CC2D0) / 0x32C;
            old[0] = actor->x;
            old[1] = actor->y;
            old[2] = actor->z;
            actor->x = ((Game49D30Placement *)D_800C3958[arg1])[i].x;
            actor->y = ((Game49D30Placement *)D_800C3958[arg1])[i].y + ((Game49D30Placement *)D_800C3958[arg1])[i].height;
            actor->z = ((Game49D30Placement *)D_800C3958[arg1])[i].z;
            actor->field1CC = actor->y;
            if (D_800C3C88 == 0) {
                actor->speed = (actor->x - old[0]) * (actor->x - old[0]) + (actor->z - old[2]) * (actor->z - old[2]);
                if (actor->speed != 0) {
                    actor->speed = sqrtf(actor->speed) * 2.0f;
                }
            } else {
                actor->speed = 0.0f;
            }
            if (actor->speedOut != NULL) {
                *actor->speedOut = actor->speed + actor->speed;
            }
            actor->field54 = 0.0f;
            actor->fieldCC = 0;
            D_800D35DC = slot + 1;
            func_1510E7A4((s32)actor->field188, (s32)actor->field18C, &ground, (s32)&actor->floorY,
                          (s32)actor->field184, (s32)actor->field1A2, actor->x, actor->y, actor->z, actor->y, 0,
                          (s32)actor, -10000.0f, ((Game49D30PlacedActor *)arg0)->y);
            D_800D35DC = 0;
            actor->groundY = ground;
            actor->fieldD0 = 0;
            actor->field28 = actor->y - actor->groundY;
            if (actor->kind == 1) {
                if (actor->floorY != -10000.0f && actor->y < actor->floorY) {
                    actor->fieldAD = 1;
                } else {
                    actor->fieldAD = 0;
                    actor->fieldB2 = 0;
                }
            }
            scaled = 0;
            if (((Game49D30Placement *)D_800C3958[arg1])[i].scaleX != -9999.0f) {
                actor->scaleX = ((Game49D30Placement *)D_800C3958[arg1])[i].scaleX * 0.01f;
                actor->scaleX2 = ((Game49D30Placement *)D_800C3958[arg1])[i].scaleX * 0.01f;
                scaled = 1;
            }
            if (((Game49D30Placement *)D_800C3958[arg1])[i].scaleZ != -9999.0f) {
                actor->scaleZ = ((Game49D30Placement *)D_800C3958[arg1])[i].scaleZ * 0.01f;
                actor->scaleZ2 = ((Game49D30Placement *)D_800C3958[arg1])[i].scaleZ * 0.01f;
                scaled = 1;
            }
            if (scaled) {
                func_15062BDC((u8 *)actor, actor->scaleX, actor->scaleZ);
            }
            actor->fieldB8 = ((Game49D30Placement *)D_800C3958[arg1])[i].fieldC;
            yaw = ((Game49D30Placement *)D_800C3958[arg1])[i].yaw + 180.0f;
            while (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            while (yaw < 0.0f) {
                yaw += 360.0f;
            }
            angle = (u32)(yaw * 182.04445f) - 0x4000;
            actor->rotX = angle;
            actor->rotZ = angle;
            actor->rotY = angle;
            actor->yaw = yaw;
            actor->fieldC4 = ((Game49D30Placement *)D_800C3958[arg1])[i].field14;
            ((Game49D30Placement *)D_800C3958[arg1])[i].alpha =
                ((Game49D30Placement *)D_800C3958[arg1])[i].alpha < 0.0f ? 0.0f
                : ((Game49D30Placement *)D_800C3958[arg1])[i].alpha > 255.0f ? 255.0f
                : ((Game49D30Placement *)D_800C3958[arg1])[i].alpha;
            func_1506160C((u8 *)actor, 1, (u8)((Game49D30Placement *)D_800C3958[arg1])[i].alpha, 0, 0);
            actor->prevX = actor->x;
            actor->prevY = actor->y;
            actor->prevZ = actor->z;
        }
        D_800C3638 = 1;
    }
}


extern u8 D_800C35EA[];
extern void *D_800C35F0[];
extern u8 *D_800C3958[];
extern f32 D_80096A10;

s32 func_15021DB8(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4, s32 arg5) {
    s32 index;
    u8 *choices;
    s32 matrixOffset;
    u8 *camera;
    f32 sentinel;

    if (D_800C35EA[arg5] != 1) {
        return 0;
    }
    for (index = 0; index < D_800C363A[arg5]; index++) {
        if (((u16 *)D_800C35C8[arg5])[index] == 0) {
            continue;
        }
        if (((Game49D30Selection *)D_800C35F0[arg5])[index].kind != 2 ||
            ((u8 (*)[0x32C])&D_800CC2D0)[arg4][0x3B] != ((Game49D30Selection *)D_800C35F0[arg5])[index].actor) {
            continue;
        }
        choices = ((u8 *(*)[30])D_800C3960)[arg5][index];
        if (choices[2] != 0xFF) {
            Game49D30Selection *selection;
            s32 slot;

            selection = (Game49D30Selection *)(((u8 *(*)[30])D_800C3688)[arg5][index] + choices[2] * 8);
            slot = selection->index;
            matrixOffset = slot * 0x44;
            arg3[0] = *(f32 *)(D_800C3958[arg5] + matrixOffset);
            arg3[1] = *(f32 *)(D_800C3958[arg5] + matrixOffset + 4) + (f32)selection->height;
            arg3[2] = *(f32 *)(D_800C3958[arg5] + matrixOffset + 8);
            return 0;
        }
        if (choices[1] != 0xFF) {
            Game49D30Selection *selection;

            selection = (Game49D30Selection *)(((u8 *(*)[30])D_800C3688)[arg5][index] + choices[1] * 8);
            if (selection->index == 0) {
                matrixOffset = index * 0x44;
                *arg0 = *(f32 *)(D_800C3958[arg5] + matrixOffset + 0x28);
                *arg1 = *(f32 *)(D_800C3958[arg5] + matrixOffset + 0x24);
                *arg2 = *(f32 *)(D_800C3958[arg5] + matrixOffset + 0x2C);
                return 1;
            }
            camera = D_800DBFF0;
            arg3[0] = *(f32 *)(camera + 0x2F8);
            arg3[1] = *(f32 *)(camera + 0x2FC) + (f32)selection->height;
            arg3[2] = *(f32 *)(camera + 0x300);
            return 0;
        }
        sentinel = D_80096A10;
        arg3[0] = sentinel;
        arg3[1] = sentinel;
        arg3[2] = sentinel;
        return 0;
    }
    return 0;
}
extern void *D_800C35C8[];
extern u8 *D_800C3958[];

s32 func_15022024(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    s32 index;

    if (D_800C35EA[arg3] != 1) {
        return 0;
    }
    for (index = 0; index < D_800C363A[arg3]; index++) {
        if (((u16 *)D_800C35C8[arg3])[index] == 0) {
            continue;
        }
        if (((Game49D30Selection *)D_800C35F0[arg3])[index].kind != 2 ||
            ((u8 (*)[0x32C])&D_800CC2D0)[arg2][0x3B] != ((Game49D30Selection *)D_800C35F0[arg3])[index].actor) {
            continue;
        }
        arg0[1] = 0.0f;
        arg1[1] = 0.0f;
        arg0[0] = 0.0f;
        arg1[0] = 0.0f;
        if (*(f32 *)(D_800C3958[arg3] + index * 0x44 + 0x3C) != -9999.0f) {
            arg1[0] = *(f32 *)(D_800C3958[arg3] + index * 0x44 + 0x3C);
            arg1[1] = arg1[0];
        }
        if (*(f32 *)(D_800C3958[arg3] + index * 0x44 + 0x40) != -9999.0f) {
            arg0[0] = *(f32 *)(D_800C3958[arg3] + index * 0x44 + 0x40);
            arg0[1] = arg0[0];
        }
        return 1;
    }
    return 0;
}
extern u8 D_800C3663;

void func_15022190(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    D_800C3594 = arg3;
    D_800C358C.field_0 = arg0;
    D_800C358C.field_2 = arg1;
    D_800C358C.field_4 = arg2;
    D_800C3663 = 1;
}
extern s16 D_800C3598[];
extern f32 D_800C35A0;

void func_150221E8(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    D_800C35A0 = arg3;
    D_800C3598[0] = arg0;
    D_800C3598[1] = arg1;
    D_800C3598[2] = arg2;
}
extern u8 D_800C3510[];

void func_15022234(s32 arg0) {
    D_800C3510[arg0] = 0;
}
extern u8 D_800C354A[];

void func_15022248(s32 arg0) {
    D_800C354A[arg0] = 0;
}
extern u8 D_800C3518[];

void func_1502225C(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < D_800C3510[arg1]; i++) {
        if (arg0 == *(arg1 * 0x19 + D_800C3518 + i)) {
            return;
        }
    }
    *(arg1 * 0x19 + D_800C3518 + D_800C3510[arg1]) = arg0;
    D_800C3510[arg1]++;
}
typedef struct Game49D30Entry {
    u16 field_0;
    u8 field_2;
    s8 unk_3;
    u8 unk_4[4];
} Game49D30Entry;

typedef struct Game49D30Object {
    u8 pad0[0x6A];
    u8 field_6A;
    u8 field_6B;
    u8 field_6C;
    u8 field_6D;
    u8 pad6E[2];
    u8 field_70;
    u8 field_71;
    u8 pad72[0x208];
    u16 field_27A;
    u16 field_27C;
    u16 field_27E;
    u16 field_280;
    u16 field_282;
} Game49D30Object;

void func_1507E7E4(void *, u8, u8, u16, s32);
void *func_15083E90(u8);
extern void *D_800C35C8[];
extern void *D_800C35F0[];

void func_150222E0(s32 arg0, s32 arg1) {
    Game49D30Object *temp_v0;
    Game49D30Object *sp24;
    Game49D30Entry *temp_v1;

    if (*(u16 *)((u8 *)D_800C35C8[arg1] + (arg0 * 2)) != 0) {
        temp_v1 = (Game49D30Entry *)((u8 *)D_800C35F0[arg1] + (arg0 * 8));
        if (temp_v1->field_0 == 2) {
            temp_v0 = (Game49D30Object *)func_15083E90(temp_v1->field_2);
            if (temp_v0 != 0) {
                temp_v0->field_6C = 0;
                temp_v0->field_6D = 0;
                temp_v0->field_6A = 0;
                temp_v0->field_6B = 0;
                temp_v0->field_282 = 0;
                temp_v0->field_27A = 0;
                temp_v0->field_27C = 0;
                temp_v0->field_27E = 0;
                temp_v0->field_280 = 0;
                sp24 = temp_v0;
                func_1507E7E4(temp_v0, 0, 3, 0xFFFF, 0xA);
                sp24->field_71 = 0;
            }
        }
    }
}
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
u8 *func_1505EEF4(s32);
s32 func_15082A44(void *, s32, s32, s32, s32);
s32 func_15083E0C(u8);
void func_1502225C(s32, s32);
extern u8 D_800CC2D0;
extern u8 *D_800D20FC;
extern u8 D_800D2100;

void func_15022398(s32 arg0, s32 arg1) {
    u8 *actor;
    s32 id;
    s32 kind;

    if (((u16 *)D_800C35C8[arg1])[arg0] != 0) {
        if (((Game49D30Selection *)D_800C35F0[arg1])[arg0].kind == 2) {
            kind = ((Game49D30Selection *)D_800C35F0[arg1])[arg0].actor;
            id = func_15083E0C(kind);
            if (id != -1) {
                actor = func_1505EEF4(id);
                if (actor != NULL) {
                    if (actor[5] == 3) {
                        if (D_800C35F0 != &D_800C35F0[arg1]) {
                            actor[5] = 4;
                        } else {
                            actor[5] = 0;
                        }
                    }
                    if (kind == 1) {
                        *(s32 *)(actor + 0xF4) &= ~0x2A;
                    }
                } else if (id < D_800D2100) {
                    func_15082A44(D_800D20FC + id * 0x30, id, 0, arg1, 0);
                    actor = func_1505EEF4(id);
                    if (actor != NULL) {
                        func_1505E650(actor, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1);
                        func_1502225C((actor - &D_800CC2D0) / 0x32C, arg1);
                    }
                }
            }
        }
    }
}
void func_1502178C(void *, s32, s32);
void *func_15083E90(u8);
extern s32 D_800C35D0;
extern void *D_800C35C8[];
extern void *D_800C35F0[];

void func_15022528(s32 arg0) {
    s32 i;
    s32 count;
    u8 *countPtr;
    void *actor;

    countPtr = &D_800C363A[arg0];
    count = *countPtr;
    for (i = 0; i < count; i++) {
        if (((u16 **)&D_800C35D0)[arg0][i] == 0 || ((u16 *)D_800C35C8[arg0])[i] == 0) {
            continue;
        }
        if (((Game49D30Selection *)D_800C35F0[arg0])[i].kind == 2) {
            actor = func_15083E90(((Game49D30Selection *)D_800C35F0[arg0])[i].actor);
            if (actor != NULL) {
                func_1502178C(actor, arg0, i);
            }
        }
        count = *countPtr;
    }
}

extern u8 D_800C3550[][0x1E];

void func_15022640(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < D_800C354A[arg1]; i++) {
        if (arg0 == D_800C3550[arg1][i]) {
            return;
        }
    }
    D_800C3550[arg1][D_800C354A[arg1]] = arg0;
    D_800C354A[arg1]++;
}

void func_15022640(s32, s32);

void func_150226BC(s32 arg0, s32 arg1) {
    void *temp_v0;
    void *sp1C;
    void *temp_v1;

    if (*(u16 *)((u8 *)D_800C35C8[arg1] + (arg0 * 2)) != 0) {
        temp_v1 = (void *)((u8 *)D_800C35F0[arg1] + (arg0 * 8));
        if (*(u16 *)((u8 *)temp_v1 + 0) == 3) {
            temp_v0 = func_151149AC(*(u8 *)((u8 *)temp_v1 + 2));
            if ((temp_v0 != 0) && (*(u8 *)((u8 *)temp_v0 + 0x6E) == 1)) {
                sp1C = temp_v0;
                func_15022640(*(u8 *)((u8 *)temp_v0 + 0x72), arg1);
                *(s8 *)((u8 *)sp1C + 0x6E) = 0;
            }
        }
    }
}
void func_150226BC(s32, s32);

void func_15022754(s32 arg0) {
    s32 var_s0;
    u8 *temp_s1;

    temp_s1 = &D_800C363A[arg0];
    var_s0 = 0;
    if (*temp_s1 > 0) {
        do {
            func_150226BC(var_s0, arg0);
            var_s0++;
        } while (var_s0 < *temp_s1);
    }
}
void func_150227BC(s32 arg0) {
    s32 i;
    u8 *count;

    count = &D_800C354A[arg0];
    for (i = 0; i < *count; i++) {
        *(s8 *)((u8 *)func_151149AC(D_800C3550[arg0][i]) + 0x6E) = 1;
    }
}
void func_15022398(s32, s32);
extern u8 D_800C35EA[];
extern u8 D_800C3638;

void func_15022848(s32 arg0) {
    s32 var_s0;
    u8 *temp_s2;

    if (D_800C35EA[arg0] == 1) {
        D_800C3638 = 0;
        temp_s2 = &D_800C363A[arg0];
        var_s0 = 0;
        if ((s32)*temp_s2 > 0) {
            do {
                func_15022398(var_s0, arg0);
                func_150222E0(var_s0, arg0);
                var_s0 += 1;
            } while (var_s0 < (s32)*temp_s2);
        }
        D_800C3638 = 1;
    }
}
void func_15060F28(u8 *, s32);

void func_150228E4(s32 arg0) {
    s32 i;
    s32 count;
    u8 *actor;
    u8 *countp;

    countp = &D_800C3510[arg0];
    count = *countp;
    for (i = 0; i < count; i++) {
        actor = ((u8 (*)[0x32C])&D_800CC2D0)[*(arg0 * 0x19 + D_800C3518 + i)];
        if (*(s32 *)actor != 0) {
            func_15060F28(actor, 0);
            count = *countp;
        }
    }
}
extern void (*D_80086014[])(void *);

void func_15022998(s32 *arg0) {
    void (*temp_v1)(void);
    s32 temp_v0;

    temp_v0 = *arg0;
    if ((temp_v0 == 0x1B) || (temp_v0 == 4)) {
        temp_v1 = *(void (**)(void))((u8 *)D_80086014 + (temp_v0 * 4));
        if (temp_v1 != 0) {
            temp_v1();
        }
    }
}
extern u8 D_800CBFDF;

s32 func_150229E4(void *arg0) {
    s32 set;
    s32 i;
    s32 owner;
    u8 team;

    set = 0;
    if (arg0 == NULL) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (D_800C35C8[set] == NULL) {
        return 0;
    }
    if (((u8 *)arg0)[5] == 4) {
        set = 1;
    }
    owner = ((u8 *)arg0)[0x65];
    if (owner != 0) {
        team = *(u8 *)((u32)&D_800CBFDF + owner * 0x32C);
    } else {
        team = ((u8 *)arg0)[0x3B];
    }
    for (i = 0; i < D_800C363A[set]; i++) {
        if ((((u16 *)D_800C35C8[set])[i] != 0) &&
            (*(u16 *)((u8 *)D_800C35F0[set] + i * 8) == 2) &&
            (((u8 *)D_800C35F0[set])[i * 8 + 2] == team)) {
            if (owner == 0) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}
extern s32 D_800DBEF4;

s32 func_15022B08(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < D_800C363A[arg1]; i++) {
        if ((((u16 *)D_800C35C8[arg1])[i] != 0) &&
            (((u8 *)D_800C35F0[arg1])[i * 8 + 2] == ((u8 *)D_800DBEF4)[arg0 * 0xA0 + 0x72])) {
            return 1;
        }
    }
    return 0;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);

void func_15022BA4(s32 arg0) {
    s32 i;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 rx;
    f32 rz;
    f32 nx;
    s8 id;
    f32 sine;
    f32 cosine;
    f32 angle;
    s32 skip;
    Game1FFE8Key *origin;

    for (i = 0; i < D_800C363A[arg0]; i++) {
        if (((u16 *)D_800C35C8[arg0])[i] == 0) {
            continue;
        }
        if (((Game49D30Entry *)D_800C35F0[arg0])[i].field_0 == 6) {
            if (D_800C3663 == 0) {
                origin = ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][i];
                func_15022190(origin->x, origin->y, origin->z, 0.0f);
            }
            if (((Game49D30Entry *)D_800C35F0[arg0])[i].field_2 == 0) {
                Game49D30PlacedActor *character = func_15083E90(((Game49D30Entry *)D_800C35F0[arg0])[i].unk_3);
                if (character == NULL) {
                    return;
                }
                x = character->x;
                y = character->y;
                z = character->z;
            } else if (((Game49D30Entry *)D_800C35F0[arg0])[i].field_2 == 1) {
                Game49D30Prop *prop;

                // RULE-EXCEPTION: once-used copy, the reference loads the id with lb into $v0 at 0x15022CF8 and narrows it with andi into $a0; passing the field directly emits lbu $a0 and scores 838 (frame 0xB0)
                id = ((Game49D30Entry *)D_800C35F0[arg0])[i].unk_3;
                prop = func_151149AC(id);
                if (prop == NULL) {
                    return;
                }
                x = prop->position[0];
                y = prop->position[1];
                z = prop->position[2];
            } else {
                return;
            }
            origin = ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][i];
            dx = x - origin->x;
            dy = y - origin->y;
            dz = z - origin->z;
            for (j = 0; j < D_800C363A[arg0]; j++) {
                for (k = 0; k < ((u16 *)D_800C35C8[arg0])[j]; k++) {
                    ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].x += dx;
                    ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].y += dy;
                    ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].z += dz;
                }
            }
            return;
        }
        if (((Game49D30Entry *)D_800C35F0[arg0])[i].field_0 == 7) {
            f32 value;
            Game49D30Key *key;

            value = 0.0f;
            for (j = 0; j < KEY_COUNT(arg0, i); j++) {
                key = &KEYS(arg0, i)[j];
                if (key->channel == 7) {
                    value = key->value;
                    break;
                }
            }
            if (D_800C3663 == 0) {
                origin = ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][i];
                func_15022190(origin->x, origin->y, origin->z, value);
            }
            angle = D_800C3594 - value;
            D_800C35A4 = angle;
            origin = ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][i];
            x = origin->x;
            y = origin->y;
            z = origin->z;
            sine = func_15047C00(angle * 0.017453292f);
            cosine = func_15047D60(angle * 0.017453292f);
            dy = D_800C358C.field_2 - y;
            for (j = 0; j < D_800C363A[arg0]; j++) {
                // RULE-EXCEPTION: loop form, skip resets after k = 0 (move $t4,zero at 0x15023070); a separate skip = 0; before the loop scores 265
                for (k = 0, skip = 0; k < ((u16 *)D_800C35C8[arg0])[j]; k++) {
                    rx = ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].x - x;
                    rz = ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].z - z;
                    nx = rx * sine + rz * cosine;
                    // RULE-EXCEPTION: reuse, rz holds the rotated z: the reference computes it into rz's $f12 (0x150230CC) before the first sh at 0x150230E0; a separate nz local is sunk past the stores and scores 7218 (frame 0xB0)
                    rz = -rx * cosine + rz * sine;
                    ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].x = D_800C358C.field_0 + nx;
                    ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].y += dy;
                    ((Game1FFE8Key *(*)[30])D_800C3868)[arg0][j][k].z = D_800C358C.field_4 + rz;
                }
                if (D_800C35D8[arg0][j] != 0 && ((Func1501CE54Entry *(*)[30])D_800C3688)[arg0][j]->unk_20 == 7) {
                    skip = 1;
                }
                if (skip == 0) {
                    for (k = 0; k < KEY_COUNT(arg0, j); k++) {
                        key = &KEYS(arg0, j)[k];
                        if (key->channel == 7) {
                            key->value += angle;
                        }
                    }
                }
            }
            return;
        }
    }
}
s32 func_15023BB0(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_800C3688[];

s32 func_15023264(s32 arg0, s32 arg1) {
    s32 best;
    s32 bestDist;
    s32 i;
    void **entries;
    void *found;
    s32 dist;
    s32 count;
    void *entry;
    u16 *kind;

    count = D_800C363A[arg0];
    best = -1;
    bestDist = 99999;
    i = 0;
    if (count > 0) {
        entries = (void **)(D_800C3688 + arg0 * 0x78);
        do {
            entry = *entries;
            if (entry != 0) {
                found = 0;
                dist = func_15023BB0((u32)entry + 0x18, 3, i, &found, 0, 0, 0, 0, 0, 0, arg0);
                if (found != 0 && dist < bestDist) {
                    bestDist = dist;
                    best = *(s16 *)((u8 *)found + 2);
                }
            }
            count = D_800C363A[arg0];
            i++;
            entries++;
        } while (i < count);
    }
    if (best == -1) {
        best = 0;
        i = 0;
        if (count > 0) {
            kind = D_800C35F0[arg0];
            do {
                if (*kind == 1) {
                    best = i;
                } else {
                    i++;
                    kind += 4;
                    if (i < count) {
                        continue;
                    }
                }
                break;
            } while (1);
        }
    }
    return best;
}
void func_100226F0(void *arg0, s32 arg1);
extern u8 D_800C3CA0;

void func_150233BC(void) {
    func_100226F0(&D_800C3CA0, 0xA8);
}
extern u8 D_800C3D48;

void func_150233E4(void) {
    u8 *var_s0;
    u8 *var_s1;

    var_s1 = (var_s0 = &D_800C3CA0, &D_800C3D48);
    do {
        if (*(s16 *)var_s0 != 0) {
            func_1516D2E0(*(void **)(var_s0 + 0x34));
            *(void **)(var_s0 + 0x34) = 0;
            *(s16 *)var_s0 = 0;
        }
        var_s0 += 0x38;
    } while (var_s0 != var_s1);
}
void func_15023440(Game49D30Record *arg0, s32 arg1) {
    if (arg1 != 0) {
        func_1516D2E0(arg0->resource34);
        arg0->resource34 = 0;
    } else if (arg0->flagC != 0) {
        func_1516D328(arg0->resource34);
    } else {
        arg0->resource34 = 0;
    }
    arg0->active = 0;
}
Game49D30Record *func_150234A4(s32 arg0, s32 arg1) {
    s32 i;
    Game49D30Record *found;
    Game49D30Record *slot;

    arg0++;
    found = NULL;
    slot = NULL;
    for (i = 0; i < 3; i++) {
        if ((((Game49D30Record *)&D_800C3CA0) + i)->active == arg0) {
            if (arg1 != 0 && (((Game49D30Record *)&D_800C3CA0) + i)->flagC != 0) {
                slot = (Game49D30Record *)&D_800C3CA0;
                func_15023440(slot, 1);
            } else {
                found = ((Game49D30Record *)&D_800C3CA0) + i;
            }
            break;
        }
        if ((((Game49D30Record *)&D_800C3CA0) + i)->active == 0) {
            slot = ((Game49D30Record *)&D_800C3CA0) + i;
            if (arg1 != 0 && slot->flagC != 0) {
                func_15023440(slot, 1);
            }
            break;
        }
    }
    if (i == 3) {
        slot = (Game49D30Record *)&D_800C3CA0;
        func_15023440(slot, 1);
    }
    if (found != NULL) {
        return found;
    }
    if (slot != NULL) {
        slot->active = arg0;
    }
    return slot;
}
typedef struct Game49D30Inner235DC {
    f32 field0;
    u8 pad4[0x1C];
    u8 field20;
    u8 pad21[2];
    u8 field23;
} Game49D30Inner235DC;

typedef struct Game49D30Actor235DC {
    u8 pad0[0x18];
    f32 field18;
    u8 pad1C[4];
    f32 field20;
    f32 field24;
    f32 field28;
    u8 pad2C[0x10];
    f32 field3C;
    u8 pad40[0x14];
    f32 field54;
    u8 pad58[0x29];
    s8 field81;
    u8 pad82[1];
    s8 field83;
    u8 pad84[5];
    s8 field89;
    s8 field8A;
    u8 pad8B[0x22];
    s8 fieldAD;
    u8 padAE[4];
    s16 fieldB2;
    u8 padB4[0x18];
    s16 fieldCC;
    u8 padCE[2];
    s8 fieldD0;
    u8 padD1[0x33];
    s8 field104;
    u8 pad105[0x13];
    f32 field118;
    u8 pad11C[0x64];
    f32 field180;
    u8 pad184[0x22];
    s16 field1A6;
    u8 pad1A8[0x24];
    f32 field1CC;
    u8 pad1D0[0xA6];
    s8 field276;
    u8 pad277[1];
    s16 field278;
    u8 pad27A[8];
    s16 field282;
    s8 field284;
    s8 field285;
    s8 field286;
    s8 field287;
    u8 pad288[0x94];
    Game49D30Inner235DC *field31C;
} Game49D30Actor235DC;

void func_1507F640(void);
void *func_15083E90(u8);
void func_1508F060(void *, u8 *);
extern f32 D_80096A1C;
extern u8 D_800C35AA;
extern u8 D_800C3E78;
extern void *D_800D154C;

void func_150235DC(s32 arg0) {
    Game49D30Actor235DC *temp_v0;
    Game49D30Inner235DC *temp_a0;
    f32 temp_fv0_2;
    s8 temp_v0_2;

    *(s32 *)((u8 *)&D_800CC2D0 + 0x25C) &= ~0x200;
    if (D_800C35AA == 0) {
        temp_v0 = (Game49D30Actor235DC *)func_15083E90(1);
        if (temp_v0 != 0) {
            D_800C3E78 = (s8)(((u8 *)temp_v0 - &D_800CC2D0) / 0x32C);
            temp_a0 = temp_v0->field31C;
            temp_v0->field3C = 0.0f;
            if (temp_a0 != 0) {
                temp_a0->field0 = 0.0f;
            }
            temp_v0->field54 = 0.0f;
            temp_v0->fieldCC = 0;
            temp_v0->fieldD0 = 0;
            if ((D_80096A1C != temp_v0->field118) && (temp_v0->field18 < temp_v0->field118)) {
                temp_v0->fieldAD = 1;
                temp_v0->field20 = 0.0f;
                temp_v0->field24 = 0.0f;
                if (((temp_v0->field118 - 50.0f) < (f32)temp_v0->field1A6) || (temp_v0->field31C->field20 & 1)) {
                    temp_v0->fieldB2 = 0;
                    func_1508F060(temp_a0, &D_800CC2D0);
                }
            } else {
                temp_fv0_2 = temp_v0->field180;
                temp_v0->fieldAD = 0;
                temp_v0->fieldB2 = 0;
                temp_v0->field20 = -4.0f;
                temp_v0->field18 = temp_fv0_2;
                temp_v0->field1CC = temp_fv0_2;
                temp_v0->field24 = 5.0f;
            }
            temp_v0->field81 = 0;
            temp_v0->field83 = 0;
            temp_v0->field89 = 0;
            temp_v0->field8A = 0;
            temp_v0->field104 = 0;
            temp_v0->field28 = temp_v0->field18 - temp_v0->field180;
            D_800D154C = temp_v0;
            func_1507F640();
            temp_v0->field31C->field23 = 0;
            temp_v0->field287 = 0;
            temp_v0_2 = temp_v0->field287;
            temp_v0->field276 = 0;
            temp_v0->field282 = 0;
            temp_v0->field278 = 0;
            temp_v0->field286 = temp_v0_2;
            temp_v0->field285 = temp_v0_2;
            temp_v0->field284 = temp_v0_2;
        }
    }
}
void func_1504A730(void);
void func_15061B4C(void);
void func_1507E73C(s32 *);
void func_1507FEA0(s32 *);
void func_150627D4(void *);
s32 func_150229E4(void *);
extern u8 D_800C3654;

void func_1502378C(void) {
    u8 *actor = (u8 *)&D_800CC2D0;
    s32 i;

    if (D_800C3654 != 0) {
        func_1504A730();
        return;
    }
    for (i = 0; i < 25; i++, actor += 0x32C) {
        if (*(s32 *)actor == 0) {
            continue;
        }
        D_800C3E78 = i;
        func_15022998((s32 *)actor);
        func_1507E73C((s32 *)actor);
        if (func_150229E4(actor) != 0) {
            func_1502178C(actor, 0, -1);
            func_150627D4(actor);
            func_1507FEA0((s32 *)actor);
            *(s8 *)(actor + 0x2FF) = 1;
        }
    }
    func_15061B4C();
}

/*
 * This unit's .data section from 0x80084070 to 0x80084100 (one end fixed): the last
 * overlay index and adjustment func_1501CC3C loaded, and the ROM ranges it loads
 * for each index (offsets from D_2D4B0).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s8 D_80084070 = -1;
s8 D_80084074 = -1;
Game1CC3CEntry D_80084078[] = {
    { 0x4560, 0x5A70, 0x10460, 0x10B20 }, { 0x6F80, 0x84B0, 0x111E0, 0x118A0 },
    { 0x5A70, 0x6F80, 0x10B20, 0x111E0 }, { 0x84B0, 0x99E0, 0x118A0, 0x11F60 },
    { 0x99E0, 0xAE80, 0x11F60, 0x12620 }, { 0xC320, 0xD7C0, 0x12CE0, 0x133A0 },
    { 0xAE80, 0xC320, 0x12620, 0x12CE0 }, { 0xD7C0, 0xEC60, 0x133A0, 0x13A60 },
};
/*
 * Two zero words. The first is not referenced by native code; the second is
 * D_800840FC[0], which func_1501D348 never reads (it calls D_800840FC[arg3] only
 * for a non-zero arg3). The word at 0x80084100 stays outside this placement.
 */
u8 D_800840F8[8] = { 0 };

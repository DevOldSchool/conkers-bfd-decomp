#include "types.h"
#include "game_functions.h"
#include "../lib/ultralib/include/compiler/ido/stdarg.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_C8950.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void func_15096970(void);
void func_1509C120(void);
void func_1509C3A0(void);
EventScript *func_1509B5AC(s32, s32);
s32 func_1509CBD4(s32);

void func_1509B4A0(s16 arg0, s32 arg1) {
    s32 context;
    s32 index;

    context = arg1;
    D_8003C8E0 = 0x05000000;
    func_1509C120();
    func_15096970();
    for (index = 0; index < D_800D2F3C; index++) {
        if (func_1509CBD4(D_800D2F40[index]) == 0) {
            continue;
        }
        func_1509B5AC(D_800D2F40[index], context);
    }
    func_1509C3A0();
    D_8003C8E0 = 0;
}
EventScript *func_1509B704(s16);                  /* extern */

void *func_1509B570(s32 arg0) {
    EventScript *node;

    node = func_1509B704((s16)arg0);
    if (node != NULL) {
        return (u8 *)node + node->BssOffset;
    }
    return NULL;
}
EventScript *func_1509B8FC(s16);
void func_1509B810(EventScript *);
void func_150ADAF0(u16 *, s32);
void func_100226F0(void *, u16);

EventScript *func_1509B5AC(s32 arg0, s32 arg1) {
    EventScript *node;

    node = func_1509B704((s16)arg0);
    if ((arg1 == 0) && (D_800D2E4C[arg0 >> 3] & (1 << (arg0 & 7)))) {
        return NULL;
    }
    if (node == NULL) {
        node = func_1509B8FC((s16)arg0);
        func_1509B810(node);
        if (!(D_800D2E4C[(s32)(node->key & 0xFFFF03FF) >> 3] & (1 << ((node->key & 0xFFFF03FF) & 7)))) {
            D_8003C8E0 = 0x06000000;
            func_150ADAF0(&node->key, 0);
            D_8003C8E0 = 0;
        }
        if ((arg1 == 0) || (node->key & RUN_INIT_ONCE_ONLY)) {
            node->key |= INIT_BIT_MASK;
        }
    } else if (arg1 != 0) {
        if ((node->key & PURGE_BETWEEN_SECTIONS) && !(node->key & DO_NOT_CLEAR_BSS)) {
            func_100226F0((u8 *)node + node->BssOffset, node->BSSSize);
        }
    }
    return node;
}
EventScript *func_1509B704(s16 arg0) {
    s32 index;
    s32 mask;
    EventScript *node;

    node = D_800D2F48.head;
    mask = 0xFFFF03FF;
    for (index = 0; index < (s32) D_800D2F48.count; index++) {
        if (arg0 == (node->key & mask)) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
void func_10004074(s32);

void func_1509B764(EventScript *arg0) {
    if (D_800D2F48.count == 1) {
        D_800D2F48.head = 0;
        D_800D2F48.tail = 0;
    } else {
        if (arg0 == D_800D2F48.head) {
            D_800D2F48.head = arg0->next;
            arg0->next->prev = 0;
        } else {
            arg0->prev->next = arg0->next;
        }
        if (arg0 == D_800D2F48.tail) {
            D_800D2F48.tail = arg0->prev;
            arg0->prev->next = 0;
        } else {
            arg0->next->prev = arg0->prev;
        }
    }
    func_10004074((s32)arg0);
    D_800D2F48.count -= 1;
}
void func_1509B810(EventScript *arg0) {
    EventScript *temp_v0;
    EventScript *var_v0;
    s32 var_a3;
    s32 mask;
    s32 key;

    mask = 0xFFFF03FF;
    var_v0 = D_800D2F48.tail;
    key = arg0->key & mask;
    if (D_800D2F48.count == 0) {
        D_800D2F48.head = arg0;
        D_800D2F48.tail = arg0;
        arg0->next = 0;
        arg0->prev = 0;
        D_800D2F48.count += 1;
        return;
    }
    var_a3 = 0;
    if ((s32) D_800D2F48.count > 0) {
        do {
        var_a3 += 1;
        if ((var_v0->key & mask) < key) {
            if (var_v0 == D_800D2F48.tail) {
                arg0->prev = var_v0;
                arg0->next = 0;
                var_v0->next = arg0;
                D_800D2F48.tail = arg0;
                D_800D2F48.count += 1;
                return;
            }
            arg0->prev = var_v0;
            arg0->next = var_v0->next;
            var_v0->next->prev = arg0;
            var_v0->next = arg0;
            D_800D2F48.count += 1;
            return;
        }
        var_v0 = var_v0->prev;
        } while (var_a3 < (s32)D_800D2F48.count);
    }
    temp_v0 = D_800D2F48.head;
    D_800D2F48.head = arg0;
    arg0->prev = 0;
    arg0->next = temp_v0;
    temp_v0->prev = arg0;
    D_800D2F48.count += 1;
}
EventScript *func_1502B5C8(void *, s32, ...);
void *func_1509B950(void *);

EventScript *func_1509B8FC(s16 arg0) {
    EventScript *temp_v0;
    s32 sp18;

    temp_v0 = func_1502B5C8(&sp18, 2, 0x14, arg0);
    temp_v0->key |= arg0;
    temp_v0->scene = D_800BE9F0;
    return func_1509B950(temp_v0);
}
void *func_10003C40(s32, s32, s32, s32);
void func_10023A10(void *, void *, s32);
void func_100226F0(void *, u16);

void *func_1509B950(void *arg) {
    EventScript *arg0 = arg;
    EventScript *new;
    s32 align;

    align = 8 - (((s32)arg0 + arg0->size) & 7);
    arg0->BssOffset = arg0->size + align;
    arg0->size = arg0->BssOffset + arg0->BSSSize;
    arg0->size = (arg0->size - (((s32)arg0 + arg0->size) & 7)) + 8;
    new = func_10003C40(arg0->size, 0xFF, 2, 0);
    if (new == NULL) {
        for (;;) {
        }
    }
    func_10023A10(arg0, new, arg0->size);
    func_100226F0((u8 *)new + new->BssOffset, new->BSSSize);
    func_10004074((s32)arg0);
    return new;
}
void func_1509C228(void);

void func_1509BA04(s32 arg0) {
    EventScript *node;
    EventScript *next;
    s32 count;
    s32 i;
    s32 key;
    s32 index;
    s32 mask;
    s32 original;

    count = D_800D2F48.count;
    node = D_800D2F48.head;
    if (D_800D2E69 != 0) {
        func_1509C228();
        D_800D2E69 = 0;
    }
    i = 0;
    if (count > 0) {
        do {
            original = node->key;
            key = original & 0xFFFF03FF;
            index = key >> 3;
            mask = 1 << (key & 7);
            next = node->next;
            if ((*(index + D_800D2E4C) & mask) && arg0 == 0) {
                func_1509B764(node);
                D_800D2E70[key] = 3;
            } else if (arg0 != 0 || (original & PURGE_BIT_MASK) ||
                       ((original & PURGE_BETWEEN_SECTIONS) && D_800BE9F0 != node->scene)) {
                D_8003C8E0 = 0x06000001;
                func_150ADAF0(&node->key, 3);
                D_8003C8E0 = 0;
                func_1509B764(node);
                if (!(*(index + D_800D2E4C) & mask)) {
                    D_800D2E70[key] = 0;
                } else {
                    D_800D2E70[key] = 3;
                }
            }
            i++;
            node = next;
        } while (i != count);
    }
}
void func_15096D08(void);
void func_1509B4A0(s16, s32);
s32 func_1509BE40(s32, s32, s32, ...);

void func_1509BBA0(s32 mode) {
    EventScript *node;
    u16 key;
    s32 marked;
    s32 index;
    s32 flags;

    node = D_800D2F48.head;
    func_15096D08();
    if ((D_800BE616 == 0) && (D_800BE9F0 != D_BACKGROUNDS_W1_VOLCANO_RACE) &&
        (func_1509BE40(0, 0x2000, 0x93) == 0) && (mode == 2)) {
        return;
    }
    func_1509C228();
    index = 0;
    if ((s32)D_800D2F48.count > 0) {
        do {
            key = node->key & 0x3FF;
            D_800D2E48 = key;
            flags = node->key;
            marked = flags & PURGE_BIT_MASK;
            if (marked != 0) {
                node = node->next;
                goto loop_tail;
            }
            if (mode == 4) {
                if (D_800D2E4C[key >> 3] & (1 << (key & 7))) {
                    D_8003C8E0 = 0x06000002;
                    func_150ADAF0(&node->key, 4);
                    D_8003C8E0 = 0;
                    D_800D2E70[key] = 3;
                    node->key |= PURGE_BIT_MASK;
                    node = node->next;
                    goto loop_tail;
                }
            } else if (!(D_800D2E4C[key >> 3] & (1 << (key & 7)))) {
                if (flags & INIT_BIT_MASK) {
                    D_8003C8E0 = 0x06000003;
                    func_150ADAF0(&node->key, 1);
                    D_8003C8E0 = 0;
                    marked = (flags = node->key &= 0xBFFF) & PURGE_BIT_MASK;
                }
                if (marked != 0) {
                    node = node->next;
                    goto loop_tail;
                }
                if (!(flags & SUSPEND_BETWEEN_SECTIONS) || (D_800BE9F0 == node->scene)) {
                    if (mode == 2 || ((mode == 1) && !(flags & RUN_INIT_ONCE_ONLY))) {
                        D_8003C8E0 = 0x06000004;
                        func_150ADAF0(&node->key, mode);
                        D_8003C8E0 = 0;
                    }
                    if (mode == 2) {
                        D_800D2E70[key] = 1;
                    }
                } else {
                    D_800D2E70[key] = 2;
                }
            } else {
                D_800D2E70[key] = 3;
            }
            node = node->next;
loop_tail:
            index++;
        } while (index < (s32)D_800D2F48.count);
    }
    if (D_800D2F58 != 0) {
        D_800D2F58 = 0;
        func_1509B4A0(D_800BE9F2, 0);
    }
    D_800D3858 = 0;
}
s32 D_800D2F60[20];

// descriptor and first are named parameters: the reference re-reads both with va_arg
// and keeps first in the a2 home (sw t4,0x38(sp) at 0x1509BEA8, lw a1,0x38(sp) at 0x1509BF8C).
s32 func_1509BE40(s32 count, s32 descriptor, s32 first, ...) {
    s32 result;
    va_list args;
    s32 type;
    s32 index;
    s32 old_count;

    va_start(args, count); // RULE-EXCEPTION: va_start, the reference walks the list from count's home (addiu t6,sp,0x37 at 0x1509BE64); va_start(args, first) scores 2480, 3811 without the va_arg re-reads
    // RULE-EXCEPTION: reuse, the reference reads descriptor through the va_list (lw a3,0(v0) at 0x1509BE6C); a separate local scores 13
    descriptor = va_arg(args, s32);
    old_count = D_800D3840;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    // RULE-EXCEPTION: reuse, the reference stores the value read here into the a2 home (sw t4,0x38(sp) at 0x1509BEA8); a separate local scores 45
    first = va_arg(args, s32);
    D_800D2F60[0] = descriptor;
    D_800D2F60[1] = first;
    for (index = 0; index < count; index++) {
        D_800D2F60[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    D_800D3840 = count + 2;
    result = D_80088498[type](descriptor, first, D_800D2F60);
    D_800D3840 = old_count;
    return result;
}

// descriptor and first are named parameters: the reference re-reads both with va_arg
// and keeps first in the a2 home (sw t4,0x38(sp) at 0x1509C018, lw a1,0x38(sp) at 0x1509C0FC).
// Returns the handler's result: the frame keeps its home at 0x2C, and callers func_150C7E00 and
// func_150E0D90 reproduce the ROM only with an s32 return (void changes 0x150C7E84 and 0x150E0E70).
s32 func_1509BFB0(s32 count, s32 descriptor, s32 first, ...) {
    s32 result;
    va_list args;
    s32 type;
    s32 index;
    s32 old_count;

    va_start(args, count); // RULE-EXCEPTION: va_start, the reference walks the list from count's home (addiu t6,sp,0x37 at 0x1509BFD4); va_start(args, first) scores 2480
    // RULE-EXCEPTION: reuse, the reference reads descriptor through the va_list (lw a3,0(v0) at 0x1509BFDC); a separate local scores 13
    descriptor = va_arg(args, s32);
    old_count = D_800D3840;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    // RULE-EXCEPTION: reuse, the reference stores the value read here into the a2 home (sw t4,0x38(sp) at 0x1509C018); a separate local scores 45
    first = va_arg(args, s32);
    D_800D2F60[0] = descriptor;
    D_800D2F60[1] = first;
    for (index = 0; index < count; index++) {
        D_800D2F60[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    D_800D3840 = count + 2;
    result = D_800884D4[type](descriptor, first, D_800D2F60);
    D_800D3840 = old_count;
    return result;
}

typedef struct {
    void *old;
    void *entries[4];
} GameC8950SwapLocals;

void func_1509C120(void) {
    s32 n;
    s32 i;
    void *entries[4];
    void *old;

    n = func_150ADA20() & 3;
    old = D_800D2E4C;
    if (old == NULL || (func_150ADA20() & 4)) {
        for (i = 0; i <= n; i++) {
            entries[i] = func_10003C40(0x1B, 0xFF, 2, 0);
        }
        for (i = 0; i <= n; i++) {
            if (i != n) {
                func_10004074((s32)entries[i]);
            }
        }
        D_800D2E4C = entries[n];
        if (old != NULL) {
            func_10023A10(old, D_800D2E4C, 0x1B);
            func_10004074((s32)old);
        }
    }
}

s32 func_1509BFB0(s32, s32, s32, ...);

void func_1509C228(void) {
    if ((D_800D2E68 & 8) ||
        (D_800D2E4C[D_TASKS_LEAVE_POO_CABIN >> 3] & (1 << (D_TASKS_LEAVE_POO_CABIN & 7)))) {
        func_1509BFB0(2, 0x2000, 0x36, 0, 1);
        return;
    }
    func_1509BFB0(2, 0x2000, 0x36, 1, 1);
}

s32 func_1509C2A4(void) {
    if ((D_800BE9F0 == D_BACKGROUNDS__W2_MOLEHOLE) || (D_800BE9F0 == D_BACKGROUNDS_INTRO_CUTSCENE) || (D_800BE9F0 == D_BACKGROUNDS__HITS_TEST) || (D_800BE9F0 == D_BACKGROUNDS__W2_WARZONE) || (D_800BE9F0 == D_BACKGROUNDS__W2_MISSILE_SILO) || (D_800BE9F0 == D_BACKGROUNDS__W1_DOG_FISH_NURSERY) || (D_800BE9F0 == D_BACKGROUNDS__W3_ED_TEST) || (D_800BE9F0 == D_BACKGROUNDS__MARK_TEST) || (D_800BE9F0 == D_BACKGROUNDS_W5_THRONE_ROOM) || (D_800BE9F0 == D_BACKGROUNDS_WMP_HEIST) || (D_800BE9F0 == D_BACKGROUNDS_FRONTEND) || (D_800BE9F0 == D_BACKGROUNDS__PRESENT_CUTSCENE) || (D_800BE9F0 == D_BACKGROUNDS_FRONTEND_CUTSCENE) || (D_800BE9F0 == D_BACKGROUNDS_WFRONTEND_TABLE) || (D_800BE9F0 == D_BACKGROUNDS_WFRONTEND_HELL) || (D_800BE9F0 == D_BACKGROUNDS_WMP_TANK) || (D_800BE9F0 == D_BACKGROUNDS_GENERIC_CUTSCENES) || (D_800BE9F0 == D_BACKGROUNDS_WMP_ARENA) || (D_800BE9F0 == D_BACKGROUNDS_WMP_BEACH) || (D_800BE9F0 == D_BACKGROUNDS_WMP_MAIN_WAR) || (D_800BE9F0 == D_BACKGROUNDS_WMP_BEACH_WAR) || (D_800BE9F0 == D_BACKGROUNDS_WMP_VOLCANO_RACE) || (D_800BE9F0 == D_BACKGROUNDS_WMP_TUNNELS) || (D_800BE9F0 == D_BACKGROUNDS_W5_BLADE_BOARDROOM) || (D_800BE9F0 == D_BACKGROUNDS__WMP_HAUNTED_HOUSE) || (D_800BE9F0 == D_BACKGROUNDS_WMP_RAPTOR) || (D_800D2E44 != 0)) {
        return 0;
    }
    return 1;
}

void func_1509C3A0(void) {
    if ((D_800D2E43 != 0) && (D_800D2E44 == 0) &&
        (func_1509C2A4() != 0)) {
        D_800BE3DF = D_800BE9F4;
        if (D_800C35C4 == 0) {
            func_15007718(D_8008FDA8);
        }
        D_800D2E43 = 0;
    }
}
s32 func_1509C414(s32 arg0) {
    return ((D_800D2E4C[D_TASKS_GAS_MASK >> 3] & (1 << (D_TASKS_GAS_MASK & 7))) << 0xA) + arg0 + 0x1400;
}

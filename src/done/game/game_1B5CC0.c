#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B5CC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

extern void *D_800DF7C8;
void *func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
void func_100226F0(void *, s32);
void func_15188A58(void *, void **);
void func_10023A10(void *, void *, s32);
extern void *D_800DF7CC;
extern u8 D_800BE9C0;

void func_15188810(void *arg0, s32 arg1, s32 arg2) {
    u8 *var_s0;
    s32 count;
    s32 size;
    void *buffer;
    s32 sp24;

    for (var_s0 = D_800DF7C8; var_s0 != 0; var_s0 = *(u8 **)(var_s0 + 0xC)) {
        if (arg0 == *(void **)(var_s0 + 0x10)) {
            if (*(s16 *)(var_s0 + 6) < arg1) {
                *(s16 *)(var_s0 + 6) = arg1;
            }
            *(s8 *)(var_s0 + 4) = arg2;
            return;
        }
    }

    var_s0 = func_10003C40(0x18, 1, 0, 0);
    if (var_s0 != 0) {
        count = func_1502DB20(*(u8 *)((u8 *)arg0 + 4));
        if (count == 0) {
            func_10004074((s32)var_s0);
            return;
        }
        size = (count * 3) << 7;
        buffer = func_10003C40(size, 1, 1, 1);
        if (buffer == 0) {
            func_10004074((s32)var_s0);
            return;
        }
        var_s0[0] = 0;
        var_s0[1] = 3;
        var_s0[2] = 0;
        var_s0[3] = 0x14;
        *(s8 *)(var_s0 + 4) = arg2;
        *(s16 *)(var_s0 + 6) = arg1;
        *(void **)(var_s0 + 8) = buffer;
        *(void **)(var_s0 + 0x10) = arg0;
        *(s32 *)(var_s0 + 0x14) = 0;
        func_100226F0(buffer, size);
        func_15188A58(var_s0, &D_800DF7C8);
    }
}
void func_1518894C(s32 arg0, s32 arg1, s32 arg2) {
    u8 *node;
    void *buffer;

    for (node = D_800DF7CC; node != 0; node = *(u8 **)(node + 0xC)) {
        if (arg0 == *(s32 *)(node + 0x10)) {
            if (*(s16 *)(node + 6) < arg1) {
                *(s16 *)(node + 6) = arg1;
            }
            *(s8 *)(node + 4) = arg2;
            return;
        }
    }
    node = func_10003C40(0x14, 1, 0, 0);
    if (node != 0) {
        buffer = func_10003C40(0x180, 1, 1, 0);
        if (buffer == 0) {
            func_10004074((s32)node);
            return;
        }
        *(s8 *)node = 1;
        *(s8 *)(node + 1) = 3;
        *(s8 *)(node + 2) = 0;
        *(s8 *)(node + 3) = 0x14;
        *(s8 *)(node + 4) = arg2;
        *(s16 *)(node + 6) = arg1;
        *(void **)(node + 8) = buffer;
        *(s32 *)(node + 0x10) = arg0;
        func_100226F0(buffer, 0x180);
        func_15188A58(node, &D_800DF7CC);
    }
}
void func_15188A58(void *arg0, void **arg1) {
    void *temp_v0;
    void *var_v1;
    void *var_a1;

    *(s32 *)((u8 *)arg0 + 0xC) = 0;
    temp_v0 = *arg1;
    if (temp_v0 != 0) {
        var_v1 = temp_v0;
        var_a1 = *(void **)((u8 *)temp_v0 + 0xC);
        if (var_a1 != 0) {
            do {
                var_v1 = var_a1;
                var_a1 = *(void **)((u8 *)var_a1 + 0xC);
            } while (var_a1 != 0);
        }
        *(void **)((u8 *)var_v1 + 0xC) = arg0;
        return;
    }
    *arg1 = arg0;
}
extern void *D_800DF7C8;

void func_15188A9C(s32 arg0) {
    void *var_v0;

    var_v0 = D_800DF7C8;
    if (var_v0 != 0) {
        do {
            if (arg0 == *(s32 *)((u8 *)var_v0 + 0x10)) {
                *(s16 *)((u8 *)var_v0 + 6) = 0;
            }
            var_v0 = *(void **)((u8 *)var_v0 + 0xC);
        } while (var_v0 != 0);
    }
}
typedef struct Game1B5CC0Node {
    u8 pad0[8];
    s32 resource;
    struct Game1B5CC0Node *next;
    s32 key;
} Game1B5CC0Node;

void func_10004074(s32);
void func_100043B4();

void func_15188AD0(s32 arg0) {
    Game1B5CC0Node *temp_s0;
    Game1B5CC0Node *var_s1;
    Game1B5CC0Node *var_s2;
    s32 var_s3;
    Game1B5CC0Node *var_s4;

    var_s3 = arg0;
    var_s4 = (Game1B5CC0Node *)D_800DF7C8;
    var_s2 = 0;
    var_s1 = var_s4;
    if (var_s1 != 0) {
        do {
            temp_s0 = var_s1->next;
            if (var_s3 == var_s1->key) {
                if (var_s2 == 0) {
                    D_800DF7C8 = temp_s0;
                } else {
                    var_s2->next = temp_s0;
                }
                func_100043B4(var_s1->resource, 2);
                func_10004074((s32)var_s1);
            } else {
                var_s2 = var_s1;
            }
            var_s1 = temp_s0;
        } while (temp_s0 != 0);
    }
}
typedef struct Game1B5CC0Model {
    u8 unk_0[0x8A];
    u8 unk_8A;
    u8 unk_8B[0x15];
} Game1B5CC0Model;

typedef struct Game1B5CC0Item {
    u8 type;
    u8 length;
    u8 filled;
    u8 fade;
    u8 unk_4;
    u8 unk_5;
    s16 timer;
    s32 buffer;
    struct Game1B5CC0Item *next;
    Game1B5CC0Model *owner;
    s32 unk_14;
} Game1B5CC0Item;

extern void (*D_8008D580[])(Game1B5CC0Item *);
extern void (*D_8008D588[])(Game1B5CC0Item *);
extern s32 D_800BE9E4;

void func_15188B74(s32 arg0) {
    Game1B5CC0Item **head;
    Game1B5CC0Item *node;
    Game1B5CC0Item *next;
    Game1B5CC0Item *previous;
    s32 fade;

    head = (Game1B5CC0Item **)&D_800DF7C8 + arg0;
    node = *head;
    previous = 0;
    if (node != 0) {
        do {
            next = node->next;
            if (node->timer != 0) {
                node->timer -= D_800BE9E4;
            }
            if (node->timer < 0) {
                node->timer = 0;
            }
            D_8008D580[node->type](node);
            fade = node->fade;
            if (node->timer != 0) {
                if (fade != 0xFF) {
                    fade += D_800BE9E4 * 0x10;
                    if (fade >= 0x100) {
                        fade = 0xFF;
                    }
                    node->fade = fade;
                }
                previous = node;
            } else if (fade != 0) {
                fade -= D_800BE9E4 * 8;
                if (fade < 0) {
                    fade = 0;
                }
                if (fade == 0) {
                    if (previous == 0) {
                        *head = next;
                    } else {
                        previous->next = next;
                    }
                    D_8008D588[node->type](node);
                    func_10004074((s32)node);
                } else {
                    node->fade = fade;
                    previous = node;
                }
            }
            node = next;
        } while (next != 0);
    }
}
extern Mtx D_80089470;
extern void *(*D_8008D590[])(void *, void *, s16);

typedef struct Game1B5CC0Command {
    u32 w0;
    u32 w1;
} Game1B5CC0Command;

Game1B5CC0Command *func_15188D00(Game1B5CC0Command *arg0, s32 arg1, s16 arg2) {
    u8 *node;

    node = ((u8 **)&D_800DF7C8)[arg1];
    if (node == 0) {
        return arg0;
    }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)&D_80089470; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x200004; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xD9EEFFFF; command->w1 = 0; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xE2001E01; command->w1 = 0; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xEC000000; command->w1 = 0xFF; }
    while (node != 0) {
        arg0 = D_8008D590[*node](arg0, node, arg2);
        node = *(u8 **)(node + 0xC);
    }
    return arg0;
}
void func_15188E48(u8 *arg0) {
    s32 n;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    s32 count;
    s32 size;
    u8 *src;
    u8 *dst;

    count = arg0[1];
    n = func_1502DB20((*(u8 **)(arg0 + 0x10))[4]);
    cur = D_800BE9C0 * (n * count);
    other = (D_800BE9C0 ^ 1) * (n * count);
    for (i = 0; i < count; i++) {
        size = n << 6;
        j = i + 1;
        if (count == j) {
            src = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x1D4);
            if (src == NULL) {
                arg0[2] = 0;
                return;
            }
            dst = src;
        } else {
            dst = *(u8 **)(arg0 + 8) + ((j * n + other) << 6);
        }
        src = *(u8 **)(arg0 + 8) + ((i * n + cur) << 6);
        func_10023A10(dst, src, size);
    }
    if (arg0[1] != arg0[2]) {
        arg0[2]++;
    }
}
typedef struct Game1B5CC0Entry {
    u16 index;
    u16 unk_2;
} Game1B5CC0Entry;

extern Game1B5CC0Entry **D_80089240[];
extern u8 **D_80089250[];
extern u16 D_800DBEE8[];
extern Game1B5CC0Model *D_800DBEF4;

void func_15188F84(u8 *arg0) {
    // RULE-EXCEPTION: once-used copy, the handler views its u8 * argument as the item; a Game1B5CC0Item * parameter used directly scores 113 (the reference keeps the item in $s2 from 0x15188F94 or $s2,$a0,$zero and count in $s3; the typed parameter swaps them; an unused declaration also 113)
    Game1B5CC0Item *item = (Game1B5CC0Item *)arg0;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    s32 count;
    u8 *last;
    u8 *dst;
    u8 *src;
    // RULE-EXCEPTION: constant-only local, the reference indexes D_800DBEE8 by a register cleared to 0 (0x15188FC0 or $a1,$zero,$zero; 0x15189010 sll $t6,$a1,1); literal [0] indices score 3125
    s32 view = 0;

    count = item->length;
    cur = D_800BE9C0 * count;
    other = (D_800BE9C0 ^ 1) * count;
    for (i = 0; i < D_800DBEE8[view]; i++) {
        if (item->owner == &D_800DBEF4[(*D_80089240[view])[i].index]) {
            break;
        }
    }
    if (i == D_800DBEE8[view]) {
        item->filled = 0;
        return;
    }
    last = *D_80089250[D_800BE9C0] + ((*D_80089240[view])[i].index << 6);
    for (i = 0; i < count; i++) {
        // RULE-EXCEPTION: once-used local, j is i + 1 in its own register (0x1518909C addiu $s0,$v1,1, reused as the next i at 0x151890D4); i + 1 inline scores 2133 (frame 0x38)
        j = i + 1;
        if (count == j) {
            dst = last;
        } else {
            dst = (u8 *)item->buffer + ((i + other + 1) << 6);
        }
        src = (u8 *)item->buffer + ((i + cur) << 6);
        func_10023A10(dst, src, 0x40);
    }
    if (item->filled != item->length) {
        item->filled++;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct Game1B5CC0Bone {
    u8 unk_0[0x18];
    s16 hi[3];
    u8 unk_1E[0x1A];
    s16 lo[3];
    u8 unk_3E[2];
} Game1B5CC0Bone;

void func_15189118(s32 arg0) {
    Game1B5CC0Item *node;
    Game1B5CC0Bone *cur;
    Game1B5CC0Bone *prev;
    s32 scale;
    s32 rate;
    s32 base;
    s32 i;
    s32 j;
    f32 length;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
    f32 z2;
    f32 dist;
    f32 ratio;

    node = ((Game1B5CC0Item **)&D_800DF7C8)[arg0];
    while (node != NULL) {
        if (node->unk_4 != 0) {
            scale = node->length;
            rate = func_1502DB20(((struct127 *)node->owner)->id);
            base = D_800BE9C0 * rate * scale;
            length = node->unk_4;
            for (i = node->filled - 1; i >= 0; i--) {
                cur = (Game1B5CC0Bone *)node->buffer + (i * rate + base);
                if (i + 1 == node->filled) {
                    if (((struct127 *)node->owner)->unk1D4 == NULL) {
                        node->filled = 0;
                        break;
                    }
                    prev = (Game1B5CC0Bone *)((struct127 *)node->owner)->unk1D4;
                } else {
                    prev = (Game1B5CC0Bone *)node->buffer + ((i + 1) * rate + base);
                }
                x1 = (f32)((cur->hi[0] << 16) + cur->lo[0]) * (1.0f / 65536.0f);
                y1 = (f32)((cur->hi[1] << 16) + cur->lo[1]) * (1.0f / 65536.0f);
                z1 = (f32)((cur->hi[2] << 16) + cur->lo[2]) * (1.0f / 65536.0f);
                x2 = (f32)((prev->hi[0] << 16) + prev->lo[0]) * (1.0f / 65536.0f);
                y2 = (f32)((prev->hi[1] << 16) + prev->lo[1]) * (1.0f / 65536.0f);
                z2 = (f32)((prev->hi[2] << 16) + prev->lo[2]) * (1.0f / 65536.0f);
                dist = sqrtf((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) + (z1 - z2) * (z1 - z2));
                if (length < dist && dist != 0.0f) {
                    ratio = length / dist;
                    for (j = 0; j < rate; j++) {
                        x1 = (f32)((cur->hi[0] << 16) + cur->lo[0]) * (1.0f / 65536.0f);
                        y1 = (f32)((cur->hi[1] << 16) + cur->lo[1]) * (1.0f / 65536.0f);
                        z1 = (f32)((cur->hi[2] << 16) + cur->lo[2]) * (1.0f / 65536.0f);
                        x2 = (f32)((prev->hi[0] << 16) + prev->lo[0]) * (1.0f / 65536.0f);
                        y2 = (f32)((prev->hi[1] << 16) + prev->lo[1]) * (1.0f / 65536.0f);
                        z2 = (f32)((prev->hi[2] << 16) + prev->lo[2]) * (1.0f / 65536.0f);
                        x1 = (x1 - x2) * ratio + x2;
                        y1 = (y1 - y2) * ratio + y2;
                        z1 = (z1 - z2) * ratio + z2;
                        cur->lo[0] = 0;
                        cur->lo[1] = 0;
                        cur->lo[2] = 0;
                        cur->hi[0] = x1;
                        cur->hi[1] = y1;
                        cur->hi[2] = z1;
                        cur++;
                        prev++;
                    }
                }
            }
        }
        node = node->next;
    }
}
void func_100043B4(s32 arg0, s32 arg1, void *arg2);

void func_151895A4(u8 *arg0) {
    func_100043B4(*(s32 *)(arg0 + 8), 2, arg0);
}
void func_151895CC(u8 *arg0) {
    func_100043B4(*(s32 *)(arg0 + 8), 2, arg0);
}
s32 func_1502C974(s32, s32, s32, s32, s32);
s32 func_1503DA9C(void *, s32, s32, s32);
u8 func_150849CC(void *, s32 *);
extern struct127 D_800CC2D0[26];
extern s32 D_800DF7C0;
extern u8 D_800DF7C4;

s32 func_151895F4(s32 arg0, void *arg1, s16 arg2) {
    // RULE-EXCEPTION: once-used copy, the handler views its void * argument as the item; using the parameter directly, typed or cast, scores 1853 (the reference stores D_800DF7C0 through $at at 0x15189720 and keeps &D_800DF7C4 in $s5; the direct parameter hoists &D_800DF7C0 into $s5)
    Game1B5CC0Item *item = arg1;
    s32 filled;
    s32 total;
    s32 rate;
    s32 stride;
    struct127 *actor;
    s32 step;
    s32 phase;
    s32 model;
    s32 actor_index;
    s32 output;
    s32 count;
    s32 scale;
    s32 previous;

    // RULE-EXCEPTION: once-used local, the reference loads the tested filled count into $v0 (0x1518962C lbu $v0,2($s4)); a direct item->filled test scores 210
    filled = item->filled;
    if (filled == 0) {
        return arg0;
    }
    model = func_150849CC(item->owner, &output);
    func_1503DA9C(item->owner, model, output, 1);
    scale = item->length;
    step = item->fade;
    rate = func_1502DB20(((struct127 *)item->owner)->id);
    actor = (struct127 *)item->owner;
    stride = D_800BE9C0 * rate * scale;
    actor_index = actor - D_800CC2D0;
    total = item->filled;
    if ((actor_index < 0) || (actor_index >= 25)) {
        return arg0;
    }
    previous = actor->unk94;
    actor->unk94 = item->unk_14;
    for (count = 0; count < total; count++) {
        phase = step * (count * 0x20 + 0x60);
        D_800DF7C0 = item->buffer + ((stride + count * rate) << 6);
        D_800DF7C4 = phase >> 8;
        arg0 = func_1502C974(arg0, actor_index, arg2, 4, 1);
    }
    ((struct127 *)item->owner)->unk94 = previous;
    return arg0;
}
s32 func_151137D4(s32, void *, s32, s32, s32, s32);

s32 func_151897A4(s32 arg0, Game1B5CC0Item *arg1, s16 arg2) {
    s32 stride;
    s32 phase;
    s32 count;
    s32 channel;
    s32 total;
    s32 scale;
    s32 step;
    Game1B5CC0Model *actor;
    s32 previous;

    if (arg1->filled == 0) {
        return arg0;
    }
    scale = arg1->length;
    step = arg1->fade;
    actor = arg1->owner;
    stride = D_800BE9C0 * scale;
    total = arg1->filled;
    previous = actor->unk_8A;
    for (count = 0, phase = step * 0x60; count < total; phase += step << 5, count++) {
        channel = stride + count;
        arg1->owner->unk_8A = phase >> 8;
        arg0 = func_151137D4(arg0, arg1->owner, arg1->buffer + (channel << 6), arg2, 0, 0);
    }
    actor = arg1->owner;
    actor->unk_8A = previous;
    return arg0;
}
void func_151898C0(s32 arg0, s32 arg1) {
    void *node;

    for (node = D_800DF7C8; node != 0; node = *(void **)((u8 *)node + 0xC)) {
        if (arg0 == *(s32 *)((u8 *)node + 0x10)) {
            *(s32 *)((u8 *)node + 0x14) = arg1;
            return;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008D580-0x8008D598 plus end-of-object padding to 0x8008D5A0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void func_15188F84(u8 *);
s32 func_151895F4(s32, void *, s16);
s32 func_151897A4(s32, Game1B5CC0Item *, s16);

void (*D_8008D580[])(Game1B5CC0Item *) = {
    (void (*)(Game1B5CC0Item *))func_15188E48,
    (void (*)(Game1B5CC0Item *))func_15188F84,
};
void (*D_8008D588[])(Game1B5CC0Item *) = {
    (void (*)(Game1B5CC0Item *))func_151895A4,
    (void (*)(Game1B5CC0Item *))func_151895CC,
};
void *(*D_8008D590[])(void *, void *, s16) = {
    (void *(*)(void *, void *, s16))func_151895F4,
    (void *(*)(void *, void *, s16))func_151897A4,
};

#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1B5CC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

void *memory_alloc(s32, s32, s32, s32);
void memory_free(s32);
void bzero(void *, s32);
void func_15188A58(MotionTrail *, MotionTrail **);
void bcopy(void *, void *, s32);

void motion_trail_start(Actor *actor, s32 timer, s32 maxStep) {
    MotionTrail *var_s0;
    s32 count;
    s32 size;
    void *buffer;
    s32 sp24;

    for (var_s0 = gMotionTrails[0]; var_s0 != 0; var_s0 = var_s0->next) {
        if (actor == var_s0->owner.actor) {
            if (var_s0->timer < timer) {
                var_s0->timer = timer;
            }
            var_s0->maxStep = maxStep;
            return;
        }
    }

    var_s0 = memory_alloc(0x18, 1, 0, 0);
    if (var_s0 != 0) {
        count = model_get_joint_count(actor->id);
        if (count == 0) {
            memory_free((s32)var_s0);
            return;
        }
        size = (count * 3) << 7;
        buffer = memory_alloc(size, 1, 1, 1);
        if (buffer == 0) {
            memory_free((s32)var_s0);
            return;
        }
        var_s0->type = 0;
        var_s0->length = 3;
        var_s0->filled = 0;
        var_s0->fade = 0x14;
        var_s0->maxStep = maxStep;
        var_s0->timer = timer;
        var_s0->buffer = (s32)buffer;
        var_s0->owner.actor = actor;
        var_s0->hiddenParts = 0;
        bzero(buffer, size);
        func_15188A58(var_s0, &gMotionTrails[0]);
    }
}
void func_1518894C(s32 arg0, s32 timer, s32 maxStep) {
    MotionTrail *node;
    void *buffer;

    for (node = gMotionTrails[1]; node != 0; node = node->next) {
        if (arg0 == (s32)node->owner.object) {
            if (node->timer < timer) {
                node->timer = timer;
            }
            node->maxStep = maxStep;
            return;
        }
    }
    node = memory_alloc(0x14, 1, 0, 0);
    if (node != 0) {
        buffer = memory_alloc(0x180, 1, 1, 0);
        if (buffer == 0) {
            memory_free((s32)node);
            return;
        }
        node->type = 1;
        node->length = 3;
        node->filled = 0;
        node->fade = 0x14;
        node->maxStep = maxStep;
        node->timer = timer;
        node->buffer = (s32)buffer;
        node->owner.object = (PlacedObject *)arg0;
        bzero(buffer, 0x180);
        func_15188A58(node, &gMotionTrails[1]);
    }
}
void func_15188A58(MotionTrail *arg0, MotionTrail **arg1) {
    MotionTrail *temp_v0;
    MotionTrail *var_v1;
    MotionTrail *var_a1;

    arg0->next = NULL;
    temp_v0 = *arg1;
    if (temp_v0 != 0) {
        var_v1 = temp_v0;
        var_a1 = temp_v0->next;
        if (var_a1 != 0) {
            do {
                var_v1 = var_a1;
                var_a1 = var_a1->next;
            } while (var_a1 != 0);
        }
        var_v1->next = arg0;
        return;
    }
    *arg1 = arg0;
}
void motion_trail_stop(s32 arg0) {
    MotionTrail *var_v0;

    var_v0 = gMotionTrails[0];
    if (var_v0 != 0) {
        do {
            if (arg0 == (s32)var_v0->owner.actor) {
                var_v0->timer = 0;
            }
            var_v0 = var_v0->next;
        } while (var_v0 != 0);
    }
}
void memory_free(s32);
void memory_set_tag();

void func_15188AD0(s32 arg0) {
    MotionTrail *temp_s0;
    MotionTrail *var_s1;
    MotionTrail *var_s2;
    s32 var_s3;
    MotionTrail *var_s4;

    var_s3 = arg0;
    var_s4 = gMotionTrails[0];
    var_s2 = 0;
    var_s1 = var_s4;
    if (var_s1 != 0) {
        do {
            temp_s0 = var_s1->next;
            if (var_s3 == (s32)var_s1->owner.actor) {
                if (var_s2 == 0) {
                    gMotionTrails[0] = temp_s0;
                } else {
                    var_s2->next = temp_s0;
                }
                memory_set_tag(var_s1->buffer, 2);
                memory_free((s32)var_s1);
            } else {
                var_s2 = var_s1;
            }
            var_s1 = temp_s0;
        } while (temp_s0 != 0);
    }
}

void motion_trails_update(s32 arg0) {
    MotionTrail **head;
    MotionTrail *node;
    MotionTrail *next;
    MotionTrail *previous;
    s32 fade;

    head = &gMotionTrails[arg0];
    node = *head;
    previous = 0;
    if (node != 0) {
        do {
            next = node->next;
            if (node->timer != 0) {
                node->timer -= gFrameTicks;
            }
            if (node->timer < 0) {
                node->timer = 0;
            }
            D_8008D580[node->type](node);
            fade = node->fade;
            if (node->timer != 0) {
                if (fade != 0xFF) {
                    fade += gFrameTicks * 0x10;
                    if (fade >= 0x100) {
                        fade = 0xFF;
                    }
                    node->fade = fade;
                }
                previous = node;
            } else if (fade != 0) {
                fade -= gFrameTicks * 8;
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
                    memory_free((s32)node);
                } else {
                    node->fade = fade;
                    previous = node;
                }
            }
            node = next;
        } while (next != 0);
    }
}

typedef struct Game1B5CC0Command {
    u32 w0;
    u32 w1;
} Game1B5CC0Command;

Game1B5CC0Command *motion_trails_draw(Game1B5CC0Command *arg0, s32 arg1, s16 arg2) {
    MotionTrail *node;

    node = gMotionTrails[arg1];
    if (node == 0) {
        return arg0;
    }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentity; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x200004; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xD9EEFFFF; command->w1 = 0; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xE2001E01; command->w1 = 0; }
    { Game1B5CC0Command *command = arg0++; command->w0 = 0xEC000000; command->w1 = 0xFF; }
    while (node != 0) {
        arg0 = gMotionTrailDrawCallbacks[node->type](arg0, node, arg2);
        node = node->next;
    }
    return arg0;
}
void func_15188E48(MotionTrail *arg0) {
    s32 n;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    s32 count;
    s32 size;
    u8 *src;
    u8 *dst;

    count = arg0->length;
    n = model_get_joint_count(arg0->owner.actor->id);
    cur = gFrameBufferIndex * (n * count);
    other = (gFrameBufferIndex ^ 1) * (n * count);
    for (i = 0; i < count; i++) {
        size = n << 6;
        j = i + 1;
        if (count == j) {
            src = (u8 *)arg0->owner.actor->jointMatrices;
            if (src == NULL) {
                arg0->filled = 0;
                return;
            }
            dst = src;
        } else {
            dst = (u8 *)arg0->buffer + ((j * n + other) << 6);
        }
        src = (u8 *)arg0->buffer + ((i * n + cur) << 6);
        bcopy(dst, src, size);
    }
    if (arg0->filled != arg0->length) {
        arg0->filled++;
    }
}
void func_15188F84(u8 *arg0) {
    // RULE-EXCEPTION: once-used copy, the handler views its u8 * argument as the item; a MotionTrail * parameter used directly scores 113 (the reference keeps the item in $s2 from 0x15188F94 or $s2,$a0,$zero and count in $s3; the typed parameter swaps them; an unused declaration also 113)
    MotionTrail *item = (MotionTrail *)arg0;
    s32 cur;
    s32 other;
    s32 i;
    s32 j;
    s32 count;
    u8 *last;
    u8 *dst;
    u8 *src;
    // RULE-EXCEPTION: constant-only local, the reference indexes gPlacedObjectDrawCounts by a register cleared to 0 (0x15188FC0 or $a1,$zero,$zero; 0x15189010 sll $t6,$a1,1); literal [0] indices score 3125
    s32 view = 0;

    count = item->length;
    cur = gFrameBufferIndex * count;
    other = (gFrameBufferIndex ^ 1) * count;
    for (i = 0; i < gPlacedObjectDrawCounts[view]; i++) {
        if (item->owner.object == &gPlacedObjects[(*D_80089240[view])[i].index]) {
            break;
        }
    }
    if (i == gPlacedObjectDrawCounts[view]) {
        item->filled = 0;
        return;
    }
    last = *D_80089250[gFrameBufferIndex] + ((*D_80089240[view])[i].index << 6);
    for (i = 0; i < count; i++) {
        // RULE-EXCEPTION: once-used local, j is i + 1 in its own register (0x1518909C addiu $s0,$v1,1, reused as the next i at 0x151890D4); i + 1 inline scores 2133 (frame 0x38)
        j = i + 1;
        if (count == j) {
            dst = last;
        } else {
            dst = (u8 *)item->buffer + ((i + other + 1) << 6);
        }
        src = (u8 *)item->buffer + ((i + cur) << 6);
        bcopy(dst, src, 0x40);
    }
    if (item->filled != item->length) {
        item->filled++;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

// A joint matrix as fixed-point Mtx (matrix_array_to_fixed converts them in place): integer and fraction halves of the translation.
typedef struct Game1B5CC0Bone {
    u8 unk_0[0x18];
    s16 hi[3];
    u8 unk_1E[0x1A];
    s16 lo[3];
    u8 unk_3E[2];
} Game1B5CC0Bone;

void func_15189118(s32 arg0) {
    MotionTrail *node;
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

    node = gMotionTrails[arg0];
    while (node != NULL) {
        if (node->maxStep != 0) {
            scale = node->length;
            rate = model_get_joint_count(node->owner.actor->id);
            base = gFrameBufferIndex * rate * scale;
            length = node->maxStep;
            for (i = node->filled - 1; i >= 0; i--) {
                cur = (Game1B5CC0Bone *)node->buffer + (i * rate + base);
                if (i + 1 == node->filled) {
                    if (node->owner.actor->jointMatrices == NULL) {
                        node->filled = 0;
                        break;
                    }
                    prev = (Game1B5CC0Bone *)node->owner.actor->jointMatrices;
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
void memory_set_tag(s32 arg0, s32 arg1, void *arg2);

void func_151895A4(MotionTrail *arg0) {
    memory_set_tag(arg0->buffer, 2, arg0);
}
void func_151895CC(MotionTrail *arg0) {
    memory_set_tag(arg0->buffer, 2, arg0);
}
s32 actor_draw(s32, s32, s32, s32, s32);
s32 actor_prepare_representation_model(void *, s32, s32, s32);
u8 actor_get_override_or_last_automatic_model(void *, s32 *);

s32 func_151895F4(s32 gdl, void *arg1, s16 viewport) {
    // RULE-EXCEPTION: once-used copy, the handler views its void * argument as the item; using the parameter directly, typed or cast, scores 1853 (the reference stores D_800DF7C0 through $at at 0x15189720 and keeps &D_800DF7C4 in $s5; the direct parameter hoists &D_800DF7C0 into $s5)
    MotionTrail *item = arg1;
    s32 filled;
    s32 total;
    s32 rate;
    s32 stride;
    Actor *actor;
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
        return gdl;
    }
    model = actor_get_override_or_last_automatic_model(item->owner.actor, &output);
    actor_prepare_representation_model(item->owner.actor, model, output, 1);
    scale = item->length;
    step = item->fade;
    rate = model_get_joint_count(item->owner.actor->id);
    actor = item->owner.actor;
    stride = gFrameBufferIndex * rate * scale;
    actor_index = actor - gActors;
    total = item->filled;
    if ((actor_index < 0) || (actor_index >= 25)) {
        return gdl;
    }
    previous = actor->hiddenParts;
    actor->hiddenParts = item->hiddenParts;
    for (count = 0; count < total; count++) {
        phase = step * (count * 0x20 + 0x60);
        D_800DF7C0 = item->buffer + ((stride + count * rate) << 6);
        D_800DF7C4 = phase >> 8;
        gdl = actor_draw(gdl, actor_index, viewport, 4, 1);
    }
    item->owner.actor->hiddenParts = previous;
    return gdl;
}
s32 placed_object_draw(s32, PlacedObject *, s32, s32, s32, s32);

s32 func_151897A4(s32 arg0, MotionTrail *arg1, s16 arg2) {
    s32 stride;
    s32 phase;
    s32 count;
    s32 channel;
    s32 total;
    s32 scale;
    s32 step;
    PlacedObject *actor;
    s32 previous;

    if (arg1->filled == 0) {
        return arg0;
    }
    scale = arg1->length;
    step = arg1->fade;
    actor = arg1->owner.object;
    stride = gFrameBufferIndex * scale;
    total = arg1->filled;
    previous = actor->alpha;
    for (count = 0, phase = step * 0x60; count < total; phase += step << 5, count++) {
        channel = stride + count;
        arg1->owner.object->alpha = phase >> 8;
        arg0 = placed_object_draw(arg0, arg1->owner.object, arg1->buffer + (channel << 6), arg2, 0, 0);
    }
    actor = arg1->owner.object;
    actor->alpha = previous;
    return arg0;
}
void motion_trail_set_hidden_parts(s32 arg0, s32 hiddenParts) {
    MotionTrail *node;

    for (node = gMotionTrails[0]; node != 0; node = node->next) {
        if (arg0 == (s32)node->owner.actor) {
            node->hiddenParts = hiddenParts;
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
s32 func_151897A4(s32, MotionTrail *, s16);

void (*D_8008D580[])(MotionTrail *) = {
    func_15188E48,
    (void (*)(MotionTrail *))func_15188F84,
};
void (*D_8008D588[])(MotionTrail *) = {
    func_151895A4,
    func_151895CC,
};
void *(*gMotionTrailDrawCallbacks[])(void *, void *, s16) = {
    (void *(*)(void *, void *, s16))func_151895F4,
    (void *(*)(void *, void *, s16))func_151897A4,
};

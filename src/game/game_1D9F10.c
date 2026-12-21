#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D9F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_point_lifecycle.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151AD174
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1D9F10Record {
    u8 pad0[0x10];
    s32 field10;
    s32 field14;
    u8 pad18[4];
    void *field1C;
    u8 field20;
    u8 pad21[3];
    s32 field24;
    f32 field28;
} Game1D9F10Record;

s32 func_151ACB38(void *, s8 *);
extern u8 D_800CC2D0;

Game1D9F10Record *func_151ACA60(void *arg0, f32 arg1, s32 arg2) {
    Game1D9F10Record *record;

    if (arg0 == 0) {
        return 0;
    }
    record = func_15167A68(0x30, 0, arg2 + 0x30, 1, 0xFF, 1);
    if (record == 0) {
        return 0;
    }
    if (func_151ACB38(arg0, (s8 *)record + 0x18) == 0) {
        func_1516979C((u8 *)record);
        return 0;
    }
    *(void **)((u8 *)record + 0x1C) = arg0;
    *(u8 *)((u8 *)record + 0x20) = *(u8 *)((u8 *)arg0 + 0x3B);
    *(s32 *)((u8 *)record + 0x24) = ((s32)arg0 - (s32)&D_800CC2D0) / 0x32C;
    *(f32 *)((u8 *)record + 0x28) = arg1;
    *(s32 *)((u8 *)record + 0x10) = 1;
    *(s32 *)((u8 *)record + 0x14) = 0;
    return record;
}
s32 func_151ACB38(void *arg0, s8 *arg1) {
    u8 result;

    result = 0;
    if (*(u8 *)((u8 *)arg0 + 0x3B) == 1) {
        *(u8 *)arg1 = 1;
        result = 1;
    }
    return result;
}
void func_151AE3A8(s32 arg0);

typedef struct Game1D9F10ModelState {
    u8 pad0[0x9C];
    void *model;
} Game1D9F10ModelState;

typedef struct Game1D9F10ModelHolder {
    u8 pad0[0x31C];
    Game1D9F10ModelState *nested;
} Game1D9F10ModelHolder;

typedef struct Game1D9F10Owner {
    u8 pad0[0x1C];
    Game1D9F10ModelHolder *actor;
} Game1D9F10Owner;

void func_151ACB60(Game1D9F10Owner *record) {
    void *model = record->actor->nested->model;

    if (model != NULL) {
        func_151AE3A8((s32)record);
    }
    // RULE-EXCEPTION: empty test, the test itself emits no instruction; it keeps record live past the call, which only the reference's $a0 home spill to 0x18($sp) in the jal delay slot at 0x151ACB80 shows; without it the score is 200, a volatile record parameter scores 485
    if (record != NULL) {
    }
}
void func_151ACB94(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, arg0 + 0x1C, arg0 + 0x20, arg0);
}
typedef struct Game1D9F10LinePoint {
    f32 x, y, z;
    f32 vx, vy, vz;
} Game1D9F10LinePoint;

typedef struct Game1D9F10LineVertex {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 color[4];
} Game1D9F10LineVertex;

typedef struct Game1D9F10LineTexture {
    u8 pad0[6];
    u16 width;
    u16 height;
    u8 padA[2];
} Game1D9F10LineTexture;

typedef struct Game1D9F10Line {
    u8 pad0[0x10];
    s32 unk_10;
    f32 x;
    f32 top;
    f32 z;
    u8 pad20[4];
    f32 bottom;
    u8 pad28[4];
    f32 length;
    u8 pad30[4];
    f32 inverseLength;
    Game1D9F10LinePoint *points;
    f32 step;
    u16 texture;
    u8 count;
    u8 pad43;
    s32 field44;
    Game1D9F10LineVertex *vertices;
    f32 field4C;
    u8 pad50[2];
    s16 field52;
} Game1D9F10Line;

void *func_10022EC0(void *, const void *, u32);
void *func_10003C40(s32, s32, s32, s32);
extern Game1D9F10LineTexture D_80090B60[];
extern s32 D_800BE9F0;

Game1D9F10Line *func_151ACBD4(void *arg0, s32 arg1) {
    Game1D9F10Line *line;
    s32 i;
    s32 x;
    s32 top;
    s32 z;
    s32 bottom;
    s32 shift;
    s32 r, g, b;
    Game1D9F10LineTexture *texture;
    s32 quarter;
    s32 buffer;
    s32 t;
    s32 height;
    s32 count;
    s32 index;

    line = func_15167A68(D_800BE9F0 == 0x2C ? 0x4E : 0x2F, 0, arg1 + 0x58, 1, 0xFF, 1);
    if (line == NULL) {
        return NULL;
    }
    count = 20;
    func_10022EC0(&line->unk_10, arg0, 0x24);
    line->field44 = 0;
    line->inverseLength = 1.0f / line->length;
    line->field52 = 0;
    line->points = func_10003C40(0x1E0, 1, 0, 0);
    x = line->x;
    z = line->z;
    top = line->top;
    line->count = count;
    bottom = line->bottom;
    for (i = 0; i < count; i++) {
        line->points[i].x = x;
        line->points[i].y = (top - bottom) * i / (count - 1) + bottom;
        line->points[i].z = z;
        line->points[i].vx = 0;
        line->points[i].vy = 0;
        line->points[i].vz = 0;
    }
    line->step = (f32)(top - bottom) / (count - 1);
    line->vertices = func_10003C40(0xA00, 1, 2, 0);
    if (D_800BE9F0 == 0xB) {
        line->texture = 0x37;
        shift = 4;
    } else {
        line->texture = 0x36;
        shift = 5;
    }
    r = 0xFF;
    g = 0xFF;
    if (D_800BE9F0 == 0x39) {
        r = 0x58;
        g = 0x4B;
        b = 0x2C;
    } else {
        b = 0xFF;
    }
    texture = &D_80090B60[line->texture];
    quarter = texture->width >> 2;
    height = texture->height - 1;
    for (buffer = 0; buffer < 2; buffer++) {
        for (i = 0, t = 0x100; i < count; i++) {
            // RULE-EXCEPTION: compiler-deleted, index is never read; with this dead store uopt propagates the constant count into the inner loop test and one li $s2,20 at 0x151ACC94 serves the count store, both point-loop tests and bne $t2,$s2 at 0x151AD134; without it count is loaded into $s2 before the copy call and again into $t4 (score 225); other dead copies in this body (index = count, index = i) also score 0
            index = buffer * count + i;
            line->vertices[(buffer * count + i) * 4].flag = 0;
            line->vertices[(buffer * count + i) * 4].tc[0] = 0x100 << 5;
            line->vertices[(buffer * count + i) * 4].tc[1] = t << shift;
            line->vertices[(buffer * count + i) * 4].color[0] = r;
            line->vertices[(buffer * count + i) * 4].color[1] = g;
            line->vertices[(buffer * count + i) * 4].color[2] = b;
            line->vertices[(buffer * count + i) * 4].color[3] = 0xFF;
            line->vertices[(buffer * count + i) * 4 + 1].flag = 0;
            line->vertices[(buffer * count + i) * 4 + 1].tc[0] = (quarter + 0x100) << 5;
            line->vertices[(buffer * count + i) * 4 + 1].tc[1] = t << shift;
            line->vertices[(buffer * count + i) * 4 + 1].color[0] = r;
            line->vertices[(buffer * count + i) * 4 + 1].color[1] = g;
            line->vertices[(buffer * count + i) * 4 + 1].color[2] = b;
            line->vertices[(buffer * count + i) * 4 + 1].color[3] = 0xFF;
            line->vertices[(buffer * count + i) * 4 + 2].flag = 0;
            line->vertices[(buffer * count + i) * 4 + 2].tc[0] = (quarter * 2 + 0x100) << 5;
            line->vertices[(buffer * count + i) * 4 + 2].tc[1] = t << shift;
            line->vertices[(buffer * count + i) * 4 + 2].color[0] = r;
            line->vertices[(buffer * count + i) * 4 + 2].color[1] = g;
            line->vertices[(buffer * count + i) * 4 + 2].color[2] = b;
            line->vertices[(buffer * count + i) * 4 + 2].color[3] = 0xFF;
            line->vertices[(buffer * count + i) * 4 + 3].flag = 0;
            line->vertices[(buffer * count + i) * 4 + 3].tc[0] = (quarter * 3 + 0x100) << 5;
            line->vertices[(buffer * count + i) * 4 + 3].tc[1] = t << shift;
            line->vertices[(buffer * count + i) * 4 + 3].color[0] = r;
            line->vertices[(buffer * count + i) * 4 + 3].color[1] = g;
            line->vertices[(buffer * count + i) * 4 + 3].color[2] = b;
            line->vertices[(buffer * count + i) * 4 + 3].color[3] = 0xFF;
            t += height;
        }
    }
    line->field4C = 0.0f;
    return line;
}
typedef struct Game1D9F10RopeNode {
    f32 position[3];
    f32 velocity[3];
} Game1D9F10RopeNode;

typedef struct Game1D9F10RopeAim {
    u8 unk_0[0xA8];
    f32 force;
    u8 angle;
    u8 frames;
    u8 node;
} Game1D9F10RopeAim;

typedef struct Game1D9F10RopeOwner {
    u8 unk_0[0x3C];
    f32 speed;
    u8 unk_40[0x36];
    u16 heading;
    u8 unk_78[0x2A4];
    Game1D9F10RopeAim *aim;
} Game1D9F10RopeOwner;

typedef struct Game1D9F10Rope {
    u8 unk_0[0x38];
    Game1D9F10RopeNode *nodes;
    f32 segmentLength;
    u8 unk_40[0x2];
    u8 count;
    u8 unk_43;
    Game1D9F10RopeOwner *owner;
    u8 unk_48[0x4];
    f32 impulse;
    u8 impulseAngle;
    u8 impulseNode;
    s16 timer;
    u16 sound;
} Game1D9F10Rope;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 func_1000F3D0(u16);
u16 func_10010E78(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A9278;
extern f32 D_800A927C;
extern f32 D_800A9280;
extern f32 D_800A9284;
extern f64 D_800A9288;
extern s32 D_800BE9E4;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151AD174 CURRENT (15705) */
void func_151AD174(void *arg0) {
    Game1D9F10Rope *rope = arg0;
    s32 i;
    s32 j;
    f32 scale;
    s32 last;
    s32 node;
    f32 position[3];
    f32 velocity[3];
    f32 oldPosition[20][3];
    f32 oldVelocity[20][3];
    f32 force;
    f32 slack;
    f32 pull[3];
    f32 push[3];
    f32 total;
    s32 angle;
    s32 frames;
    f32 radius;
    f32 length;
    f32 flat;
    f32 dx;
    f32 dy;
    f32 dz;

    total = 0.0f;
    if (rope->timer != 0) {
        rope->timer -= D_800BE9E4;
        if (rope->timer < 0) {
            rope->timer = 0;
        }
    }
    last = rope->count - 1;
    if (rope->owner != NULL) {
        node = rope->owner->aim->node;
        angle = (rope->owner->aim->angle + (rope->owner->heading >> 8)) & 0xFF;
        force = rope->owner->aim->force * D_800A9278;
        rope->nodes[node].velocity[0] += force * func_150489B0(angle);
        rope->nodes[node].velocity[2] -= force * func_15048A40(angle);
        angle = (rope->owner->heading >> 8) & 0xFF;
        force = rope->owner->speed * 19.0f;
        rope->nodes[node].velocity[0] += force * func_150489B0(angle);
        rope->nodes[node].velocity[2] -= force * func_15048A40(angle);
        rope->nodes[node].velocity[1] -= 1000.0f;
        frames = rope->owner->aim->frames - 1;
        if (frames <= 0) {
            rope->owner->aim->force = 0.0f;
            frames = 0;
        }
        rope->owner->aim->frames = frames;
    }
    if (rope->impulse != 0.0f) {
        rope->nodes[rope->impulseNode].velocity[0] -= rope->impulse * func_150489B0(rope->impulseAngle);
        rope->nodes[rope->impulseNode].velocity[2] += rope->impulse * func_15048A40(rope->impulseAngle);
        rope->impulse *= D_800A927C;
    }
    for (i = 0; i < last + 1; i++) {
        for (j = 0; j < 3; j++) {
            oldPosition[i][j] = rope->nodes[i].position[j];
            oldVelocity[i][j] = rope->nodes[i].velocity[j];
        }
    }
    radius = 9.0f;
    for (i = last - 1; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            position[j] = oldPosition[i][j];
            push[j] = position[j] - oldPosition[i + 1][j];
            velocity[j] = rope->nodes[i].velocity[j];
        }
        dx = position[0] - oldPosition[i + 1][0];
        dy = position[1] - oldPosition[i + 1][1];
        dz = position[2] - oldPosition[i + 1][2];
        length = sqrtf(dx * dx + dy * dy + dz * dz);
        flat = sqrtf(dx * dx + dz * dz);
        if (length == 0.0f) {
            length = 1.0f;
        }
        flat = radius * (flat / length);
        if (flat * flat <= radius * radius) {
            slack = sqrtf(radius * radius - flat * flat);
        } else {
            slack = 0.0f;
        }
        slack /= length;
        push[0] = 0.0f - dx * slack;
        push[1] = -radius - dy * slack;
        push[2] = 0.0f - dz * slack;
        for (j = 0; j < 3; j++) {
            velocity[j] += push[j];
            velocity[j] *= D_800A9280;
            if (i != 0) {
                pull[j] = (oldPosition[i - 1][j] + oldPosition[i + 1][j]) * 0.5f - position[j];
                velocity[j] += pull[j] * D_800A9288;
            }
            position[j] += velocity[j];
            if (D_800BE9F0 == 0x39 && D_800A9284 < position[0]) {
                position[0] = D_800A9284;
            }
        }
        dx = position[0] - rope->nodes[i + 1].position[0];
        dy = position[1] - rope->nodes[i + 1].position[1];
        dz = position[2] - rope->nodes[i + 1].position[2];
        total = total + fabsf(velocity[0]) + fabsf(velocity[2]);
        length = sqrtf(dx * dx + dy * dy + dz * dz);
        if (length != 0.0f) {
            scale = rope->segmentLength / length;
        } else {
            scale = 1.0f;
        }
        for (j = 0; j < 3; j++) {
            rope->nodes[i].position[j] = (position[j] - rope->nodes[i + 1].position[j]) * scale + rope->nodes[i + 1].position[j];
            rope->nodes[i].velocity[j] = rope->nodes[i].position[j] - oldPosition[i][j];
        }
    }
    if (total > 250.0f && (rope->sound == 0 || func_1000F3D0(rope->sound) == 0)) {
        rope->sound = func_10010E78(0, func_150ADA20() % 9 + 0x507, 0x7530, 0, 0, 0, position[0], position[1], position[2], 0xFA,
                                    -0x7E0C);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151AD174 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1D9F10/func_151AD174.s")
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_15094FE8(s32, void *, s32, void *, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_800BE9C0;
extern s32 D_800D2C9C;

Gfx *func_151AD92C(Gfx *gdl, Game1D9F10Line *line, s32 arg2) {
    u16 index;
    s32 i;
    s32 count;
    s32 width;
    s32 step;
    s32 shift;
    s32 s;

    index = line->texture;
    count = line->count;
    width = D_80090B60[index].width;
    step = D_80090B60[index].height - 1;
    if (index == 0x36) {
        shift = 5;
    } else {
        shift = 4;
    }
    for (i = 0; i < count; i++) {
        Game1D9F10LinePoint *point;
        f32 length;
        f32 x, y, z;
        // RULE-EXCEPTION: compiler-deleted initialiser, dy = 0.0f is dead but its first appearance before the y load
        // gives dy the f2 tie-break over the point->y/z CSE (ref 0x151AD9FC lwc1 $f12,4(v0)); without it 45 (y in f2); dy = 1.0f also 0
        f32 dx, dy = 0.0f, dz;
        f32 inverse;
        f32 ox, oy, oz;

        point = &line->points[i];
        x = point->x;
        y = point->y;
        z = point->z;
        if (i != count - 1) {
            dx = point[1].x - point->x;
            dy = point[1].y - point->y;
            dz = point[1].z - point->z;
        } else {
            dy = 1.0f;
            dx = 0.0f;
            dz = 0.0f;
        }
        length = sqrtf(dz * dz + -dy * -dy);
        if (length != 0.0f) {
            ox = 0.0f;
            inverse = 1.0f / length;
            oy = dz * inverse;
            oz = -dy * inverse;
        } else {
            ox = 100.0f;
            oy = 0.0f;
            oz = 0.0f;
        }
        ox *= 4.0f;
        oy *= 4.0f;
        oz *= 4.0f;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 0].ob[0] = x + ox;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 0].ob[1] = y + oy;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 0].ob[2] = z + oz;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 2].ob[0] = x - ox;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 2].ob[1] = y - oy;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 2].ob[2] = z - oz;
        length = sqrtf(-dy * -dy + dx * dx);
        if (length != 0.0f) {
            oz = 0.0f;
            inverse = 1.0f / length;
            ox = -dy * inverse;
            oy = dx * inverse;
        } else {
            ox = 1.0f;
            oz = 1.0f;
            oy = 0.0f;
        }
        ox *= 4.0f;
        oy *= 4.0f;
        oz *= 4.0f;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 1].ob[0] = x + ox;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 1].ob[1] = y + oy;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 1].ob[2] = z + oz;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 3].ob[0] = x - ox;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 3].ob[1] = y - oy;
        line->vertices[(D_800BE9C0 * count + i) * 4 + 3].ob[2] = z - oz;
    }
    gSPSetGeometryMode(gdl++, G_CULL_BACK);
    gSPClearGeometryMode(gdl++, G_CULL_FRONT);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gdl++);
    gdl = (Gfx *)func_15094FE8((s32)gdl, &D_80090B60[line->texture], 0, NULL, 0, 0, 0, 0, 0x100, 0x100, 0x3E);
    gDPSetCombineMode(gdl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetOtherMode(gdl++, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0xF, 0x552078);
    s = (width + 0x100) << 5;
    for (i = 0; i < count - 1; i++) {
        gSPVertex(gdl++, &line->vertices[(D_800BE9C0 * count + i) * 4], 8, 0);
        gSP1Triangle(gdl++, 0, 1, 4, 0);
        gSP1Triangle(gdl++, 1, 5, 4, 0);
        gSP1Triangle(gdl++, 1, 2, 5, 0);
        gSP1Triangle(gdl++, 2, 6, 5, 0);
        gSP1Triangle(gdl++, 2, 3, 7, 0);
        gSP1Triangle(gdl++, 2, 7, 6, 0);
        gSPModifyVertex(gdl++, 0, G_MWO_POINT_ST, (s << 16) | ((i * step + 0x100) << shift));
        gSPModifyVertex(gdl++, 4, G_MWO_POINT_ST, (s << 16) | (((i + 1) * step + 0x100) << shift));
        gSP1Triangle(gdl++, 3, 0, 7, 0);
        gSP1Triangle(gdl++, 0, 4, 7, 0);
        if (i == 0) {
            gSP1Triangle(gdl++, 2, 1, 0, 0);
            gSP1Triangle(gdl++, 3, 2, 0, 0);
        }
    }
    return gdl;
}
typedef struct Game1D9F10MotionKey {
    f32 x, y, z;
    u8 other[12];
} Game1D9F10MotionKey;
typedef struct Game1D9F10MotionModel {
    u8 pad00[0x38];
    Game1D9F10MotionKey *keys;
    f32 spacing;
    u8 pad40[2];
    u8 count;
} Game1D9F10MotionModel;
typedef struct {
    u8 pad0[0x98];
    u8 active_type;
    u8 pad99[3];
    Game1D9F10MotionModel *model;
    f32 progress;
    u8 padA4[0xA];
    u8 frame;
} Game1D9F10NestedState;

typedef struct {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad20[0x2FC];
    Game1D9F10NestedState *nested;
} Game1D9F10Actor;

typedef struct {
    u8 pad0[0x1B];
    u8 type;
} Game1D9F10Event;

s32 func_151ACB38(void *, s8 *);
void func_151AE0E4(void *, u8);
void func_151AE264(void *);

void func_151AE06C(Game1D9F10Actor *arg0, Game1D9F10Event *arg1) {
    s8 matched;
    u8 type;
    s32 active_type;

    if (func_151ACB38(arg0, &matched) != 0) {
        type = arg1->type;
        active_type = arg0->nested->active_type;
        if (active_type == 0) {
            func_151AE0E4(arg0, type);
            return;
        }
        if ((type - active_type) == 0) {
            return;
        }
        func_151AE264(arg0);
        func_151AE0E4(arg0, type);
    }
}
void *func_151AE590(u8);
void func_151AE2BC(void *, void *, f32, f32, f32);
extern f32 D_800A9290;

void func_151AE0E4(void *arg0, u8 arg1) {
    u8 *record;
    f32 point[3];
    u32 point_index;
    f32 dist;
    s32 count;
    s32 index;

    record = func_151AE590(arg1);
    if (record == 0) {
        for (;;) {
        }
    }
    if (*(s16 *)(record + 0x52) != 0 ||
        *(u8 *)((u8 *)arg0 + 0x1CA) == 0 ||
        *(u8 *)((u8 *)arg0 + 0x104) != 0) {
        return;
    }
    func_151AE2BC(*(u8 **)((u8 *)arg0 + 0x31C) + 0xA0, record,
                   *(f32 *)((u8 *)arg0 + 0x14),
                   *(f32 *)((u8 *)arg0 + 0x18),
                   *(f32 *)((u8 *)arg0 + 0x1C));
    count = 140.0f / *(f32 *)(record + 0x3C);
    index = *(f32 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0xA0) *
            (f32)(record[0x42] - count - 1);
    point_index = index * 0x18;
    point[0] = *(f32 *)((u32)*(u8 **)(record + 0x38) + point_index);
    point[1] = *(f32 *)((u32)*(u8 **)(record + 0x38) + point_index + 4U);
    point[2] = *(f32 *)((u32)*(u8 **)(record + 0x38) + point_index + 8U);
    dist = (point[0] - *(f32 *)((u8 *)arg0 + 0x14)) * (point[0] - *(f32 *)((u8 *)arg0 + 0x14)) +
           (point[1] - *(f32 *)((u8 *)arg0 + 0x18)) * (point[1] - *(f32 *)((u8 *)arg0 + 0x18)) +
           (point[2] - *(f32 *)((u8 *)arg0 + 0x1C)) * (point[2] - *(f32 *)((u8 *)arg0 + 0x1C));
    if (D_800A9290 < dist) {
        return;
    }
    (*(u8 **)((u8 *)arg0 + 0x31C))[0x98] = arg1;
    *(s8 *)((u8 *)arg0 + 0x8A) = 0x12;
    *(u8 **)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x9C) = record;
    *(void **)(record + 0x44) = arg0;
}
extern f32 D_800A9294;

void func_151AE264(void *arg0) {
    f32 temp_fv0;
    void *temp_v0;

    temp_v0 = *(void **)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x9C);
    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x3C) * D_800A9294;
    *(f32 *)((u8 *)temp_v0 + 0x4C) = temp_fv0;
    *(s8 *)((u8 *)temp_v0 + 0x50) = *(u16 *)((u8 *)arg0 + 0x76) >> 8;
    *(u8 *)((u8 *)temp_v0 + 0x51) = *(u8 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0xAE);
    *(s16 *)((u8 *)temp_v0 + 0x52) = 0x14;
    *(s32 *)((u8 *)temp_v0 + 0x44) = 0;
    *(s8 *)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x98) = 0;
    *(void **)(*(u8 **)((u8 *)arg0 + 0x31C) + 0x9C) = 0;
}
typedef struct {
    f32 field_0;
    f32 field_4;
    u8 pad_8[0x10];
} Game1D9F10CurvePoint;

typedef struct {
    u8 pad_0[0x38];
    Game1D9F10CurvePoint *points;
    u8 pad_3C[6];
    u8 count;
} Game1D9F10Curve;

void func_151AE2BC(void *arg0, void *arg1, f32 x, f32 y, f32 z) {
    Game1D9F10Curve *curve = arg1;
    s32 count;
    s32 last;
    s32 upper;
    s32 i;

    count = curve->count;
    i = 0;
    last = count - 1;
    upper = count - 2;
    if (last > 0) {
        Game1D9F10CurvePoint *point = curve->points;

        for (;;) {
            if (y <= point->field_4) {
                break;
            }
            i++;
            point++;
            if (i == last) {
                break;
            }
        }
    }
    if (i >= upper) {
        *(f32 *)arg0 = 1.0f;
        return;
    }
    if (i == 0) {
        *(f32 *)arg0 = 0.0f;
        return;
    }
    {
        Game1D9F10CurvePoint *point = &curve->points[i];
        f32 span = point->field_4 - point[-1].field_4;

        if (span != 0.0f) {
            span = (y - point[-1].field_4) / span;
        } else {
            span = 0.0f;
        }
        *(f32 *)arg0 = (f32)(i - 1) / (f32)(count - 3) + span / (f32)last;
    }
}
s32 func_15143E08(u16 *);

void func_151AE3A8(s32 arg0) {
    f32 oldZ;
    f32 oldY;
    f32 oldX;
    f32 radius;
    f32 interpY;
    f32 interpX;
    f32 interpZ;
    f32 progress;
    f32 fraction;
    Game1D9F10Actor *actor;
    Game1D9F10MotionModel *model;
    u8 angle;
    f32 cosine;
    f32 sine;
    s32 reserve;
    Game1D9F10NestedState *state;
    Game1D9F10Record *record = (Game1D9F10Record *)arg0;

    actor = record->field1C;
    model = actor->nested->model;
    angle = func_15143E08((u16 *)actor) - 0x80;
    cosine = func_151423D8(angle - 0x40);
    sine = func_151423D8(angle);
    state = actor->nested;
    radius = record->field28;
    oldX = actor->x;
    progress = state->progress;
    oldY = actor->y;
    oldZ = actor->z;
    reserve = (s32)(140.0f / model->spacing);
    {
        s32 frame;
        f32 first[3];
        f32 next[3];

        frame = (s32)((f32)(model->count - reserve - 1) * progress);
        state->frame = frame;
        fraction = (f32)(model->count - reserve - 1) * progress - (f32)frame;
        first[0] = model->keys[frame].x;
        first[1] = model->keys[frame].y;
        first[2] = model->keys[frame].z;
        next[0] = model->keys[frame + 1].x;
        next[1] = model->keys[frame + 1].y;
        next[2] = model->keys[frame + 1].z;
        interpX = first[0] + (next[0] - first[0]) * fraction;
        interpY = first[1] + (next[1] - first[1]) * fraction;
        interpZ = first[2] + (next[2] - first[2]) * fraction;
        interpX += radius * cosine;
        interpZ += radius * sine;
    }
    actor->x = (interpX - oldX) + oldX;
    actor->y = (interpY - oldY) + oldY;
    actor->z = (interpZ - oldZ) + oldZ;
}
extern s32 D_800A9270[];
extern void *D_800DCE50[][104];

void *func_151AE590(u8 arg0) {
    u8 i;
    void *node;

    for (i = 0; i < 2; i++) {
        u8 j;

        for (j = 0; j < 2; j++) {
            node = D_800DCE50[j][D_800A9270[i]];
            while (node != 0) {
                void *next;

                next = *(void **)((u8 *)node + 8);
                if (arg0 == *(u8 *)((u8 *)node + 0x10)) {
                    return node;
                }
                node = next;
            }
        }
    }
    return 0;
}
void func_151AE640(void *arg0, void *arg1, u8 arg2) {
    if (arg2 == 0) {
        s32 id = *(s32 *)arg1;

        if (id == *(s32 *)((u8 *)arg0 + 0x44)) {
            *(s32 *)((u8 *)arg0 + 0x44) = 0;
        }
    } else if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)((u8 *)arg0 + 0x44)) {
            *(s32 *)((u8 *)arg0 + 0x44) = *(s32 *)((u8 *)arg1 + 4);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)arg0 + 0x44)) {
            *(s32 *)((u8 *)arg0 + 0x44) = *(s32 *)arg1;
        }
    }
}

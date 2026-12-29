#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1D9F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_point_lifecycle.md
 *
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

s32 func_151ACB38(Actor *, s8 *);

Game1D9F10Record *func_151ACA60(void *arg0, f32 arg1, s32 arg2) {
    Game1D9F10Record *record;

    if (arg0 == 0) {
        return 0;
    }
    record = effect_create(0x30, 0, arg2 + 0x30, 1, 0xFF, 1);
    if (record == 0) {
        return 0;
    }
    if (func_151ACB38(arg0, (s8 *)record->pad18) == 0) {
        effect_free_now((u8 *)record);
        return 0;
    }
    record->field1C = arg0;
    record->field20 = ((Actor *)arg0)->unique_id;
    record->field24 = ((s32)arg0 - (s32)gActors) / 0x32C;
    record->field28 = arg1;
    record->field10 = 1;
    record->field14 = 0;
    return record;
}
s32 func_151ACB38(Actor *arg0, s8 *arg1) {
    u8 result;

    result = 0;
    if (arg0->unique_id == 1) {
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
    // RULE-EXCEPTION: empty test (ruling of 2026-12-25), its wording is a guess; it keeps record live past the call. Without it the
    // score is 200, a volatile record parameter scores 485.
    // rom-leftover: 0x151ACB80 sw $a0,0x18($sp) in the jal delay slot saves record to its home, which nothing reads
    if (record != NULL) {
    }
}
void func_151ACB94(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, arg2, arg0 + 0x1C, arg0 + 0x20, arg0);
}
typedef struct Game1D9F10LinePoint {
    f32 position[3];
    f32 velocity[3];
} Game1D9F10LinePoint;

typedef struct Game1D9F10LineVertex {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 color[4];
} Game1D9F10LineVertex;

typedef struct {
    u8 pad0[0x98];
    u8 active_type;
    u8 pad99[3];
    struct Game1D9F10Line *model;
    f32 progress;
    u8 padA4[4];
    f32 swingSpeed;
    u8 swingAngle;
    u8 swingTimer;
    u8 frame;
} Game1D9F10NestedState;

typedef struct Game1D9F10Actor {
    u8 pad0[0x14];
    f32 x, y, z;
    u8 pad20[0x1C];
    f32 speed;
    u8 pad40[0x36];
    u16 heading;
    u8 pad78[0x2A4];
    Game1D9F10NestedState *nested;
} Game1D9F10Actor;

typedef struct Game1D9F10Line {
    EffectLink link;
    u8 padC[4];
    u8 unk_10;
    u8 pad11[3];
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
    Game1D9F10Actor *rider;
    Game1D9F10LineVertex *vertices;
    f32 field4C;
    u8 unk_50;
    u8 frame;
    s16 field52;
    u16 sound;
} Game1D9F10Line;

void *memcpy(void *, const void *, u32);
void *memory_alloc(s32, s32, s32, s32);

Game1D9F10Line *func_151ACBD4(void *arg0, s32 arg1) {
    Game1D9F10Line *line;
    s32 i;
    s32 x;
    s32 top;
    s32 z;
    s32 bottom;
    s32 shift;
    s32 r, g, b;
    TextureSource *texture;
    s32 quarter;
    s32 buffer;
    s32 t;
    s32 height;
    s32 count;
    s32 index;

    line = effect_create(gLevel == LEVEL_W1_POO_CABIN ? 0x4E : 0x2F, 0, arg1 + 0x58, 1, 0xFF, 1);
    if (line == NULL) {
        return NULL;
    }
    count = 20;
    memcpy(&line->unk_10, arg0, 0x24);
    line->rider = NULL;
    line->inverseLength = 1.0f / line->length;
    line->field52 = 0;
    line->points = memory_alloc(0x1E0, 1, 0, 0);
    x = line->x;
    z = line->z;
    top = line->top;
    line->count = count;
    bottom = line->bottom;
    for (i = 0; i < count; i++) {
        line->points[i].position[0] = x;
        line->points[i].position[1] = (top - bottom) * i / (count - 1) + bottom;
        line->points[i].position[2] = z;
        line->points[i].velocity[0] = 0;
        line->points[i].velocity[1] = 0;
        line->points[i].velocity[2] = 0;
    }
    line->step = (f32)(top - bottom) / (count - 1);
    line->vertices = memory_alloc(0xA00, 1, 2, 0);
    if (gLevel == LEVEL_W1_COG_LAND) {
        line->texture = 0x37;
        shift = 4;
    } else {
        line->texture = 0x36;
        shift = 5;
    }
    r = 0xFF;
    g = 0xFF;
    if (gLevel == LEVEL_W5_BANK_ENTRANCE) {
        r = 0x58;
        g = 0x4B;
        b = 0x2C;
    } else {
        b = 0xFF;
    }
    texture = &gTextureSources[line->texture];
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
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 sound_is_playing(u16);
u16 sound_start_at_position(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151AD174(void *arg0) {
    Game1D9F10Line *line = arg0;
    s32 i;
    s32 j;
    s32 last;
    s32 index;
    f32 position[3];
    f32 velocity[3];
    f32 oldPosition[20][3];
    f32 oldVelocity[20][3];
    s32 angle;
    f32 force;
    f32 pull[3];
    f32 push[3];
    f32 total;
    f32 ratio;
    f32 distance;
    f32 scale;
    f32 length;
    f32 side;
    f32 height;
    f32 segment;

    total = 0.0f;
    if (line->field52 != 0) {
        line->field52 -= gFrameTicks;
        if (line->field52 < 0) {
            line->field52 = 0;
        }
    }
    last = line->count - 1;
    if (line->rider != NULL) {
        s32 timer;

        index = line->rider->nested->frame;
        angle = (line->rider->nested->swingAngle + (line->rider->heading >> 8)) & 0xFF;
        force = line->rider->nested->swingSpeed * 1.9f;
        line->points[index].velocity[0] += force * math_cos_byte(angle);
        line->points[index].velocity[2] -= force * math_sin_byte(angle);
        angle = line->rider->heading >> 8;
        force = line->rider->speed * 19.0f;
        line->points[index].velocity[0] += force * math_cos_byte(angle);
        line->points[index].velocity[2] -= force * math_sin_byte(angle);
        line->points[index].velocity[1] -= 1000.0f;
        timer = line->rider->nested->swingTimer - 1;
        if (timer <= 0) {
            line->rider->nested->swingSpeed = 0.0f;
            timer = 0;
        }
        line->rider->nested->swingTimer = timer;
    }
    if (line->field4C != 0.0f) {
        line->points[line->frame].velocity[0] -= line->field4C * math_cos_byte(line->unk_50);
        line->points[line->frame].velocity[2] += line->field4C * math_sin_byte(line->unk_50);
        line->field4C *= 0.9f;
    }
    for (i = 0; i < last + 1; i++) {
        for (j = 0; j < 3; j++) {
            oldPosition[i][j] = line->points[i].position[j];
            oldVelocity[i][j] = line->points[i].velocity[j];
        }
    }
    for (i = last - 1; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            position[j] = oldPosition[i][j];
            velocity[j] = line->points[i].velocity[j];
            push[j] = position[j] - oldPosition[i + 1][j];
        }
        {
            f32 dx;
            f32 dy;
            f32 dz;

            dx = position[0] - oldPosition[i + 1][0];
            dy = position[1] - oldPosition[i + 1][1];
            dz = position[2] - oldPosition[i + 1][2];
            length = sqrtf(dx * dx + dy * dy + dz * dz);
            if (length == 0.0f) {
                length = 1.0f;
            }
            ratio = sqrtf(dx * dx + dz * dz) / length;
            segment = 9.0f;
            side = segment * ratio * (segment * ratio);
            height = segment * segment - side;
            if (side <= segment * segment) {
                height = sqrtf(height);
            } else {
                height = 0.0f;
            }
            // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): length holds the distance to the
            // next point, then the push factor: div.s $f14,$f20,$f14 at 0x151AD5E4 overwrites the distance register, and
            // a separate factor local grows the 0x308 frame to 0x310; that or an inline quotient scores 2454 or more
            length = height / length;
            push[0] = dx * length;
            push[1] = dy * length;
            push[2] = dz * length;
            push[0] = 0.0f - push[0];
            push[1] = -segment - push[1];
            push[2] = 0.0f - push[2];
        }
        for (j = 0; j < 3; j++) {
            velocity[j] += push[j];
            velocity[j] *= 0.96f;
            if (i != 0) {
                pull[j] = (oldPosition[i - 1][j] + oldPosition[i + 1][j]) * 0.5f - position[j];
                velocity[j] += pull[j] * 1.24;
            }
            position[j] += velocity[j];
            if (gLevel == LEVEL_W5_BANK_ENTRANCE && position[0] > 1150.0f) {
                position[0] = 1150.0f;
            }
        }
        total += fabsf(velocity[0]);
        total += fabsf(velocity[2]);
        distance = sqrtf((position[0] - line->points[i + 1].position[0]) * (position[0] - line->points[i + 1].position[0]) +
                         (position[1] - line->points[i + 1].position[1]) * (position[1] - line->points[i + 1].position[1]) +
                         (position[2] - line->points[i + 1].position[2]) * (position[2] - line->points[i + 1].position[2]));
        if (distance != 0.0f) {
            scale = line->step / distance;
        } else {
            scale = 1.0f;
        }
        for (j = 0; j < 3; j++) {
            line->points[i].position[j] = line->points[i + 1].position[j] + (position[j] - line->points[i + 1].position[j]) * scale;
            line->points[i].velocity[j] = line->points[i].position[j] - oldPosition[i][j];
        }
    }
    if (total > 250.0f) {
        if (line->sound == 0 || sound_is_playing(line->sound) == 0) {
            line->sound = sound_start_at_position(0, random_u32() % 9 + 0x507, 30000, 0, 0, 0, position[0], position[1], position[2], 250, -0x7E0C);
        }
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 texture_source_load_with_offset(s32, TextureSource *, s32, void *, s32, s32, s32, s32, s32, s32, s32);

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
    width = gTextureSources[index].width;
    step = gTextureSources[index].height - 1;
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
        x = point->position[0];
        y = point->position[1];
        z = point->position[2];
        if (i != count - 1) {
            dx = point[1].position[0] - point->position[0];
            dy = point[1].position[1] - point->position[1];
            dz = point[1].position[2] - point->position[2];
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
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 0].ob[0] = x + ox;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 0].ob[1] = y + oy;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 0].ob[2] = z + oz;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 2].ob[0] = x - ox;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 2].ob[1] = y - oy;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 2].ob[2] = z - oz;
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
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 1].ob[0] = x + ox;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 1].ob[1] = y + oy;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 1].ob[2] = z + oz;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 3].ob[0] = x - ox;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 3].ob[1] = y - oy;
        line->vertices[(gFrameBufferIndex * count + i) * 4 + 3].ob[2] = z - oz;
    }
    gSPSetGeometryMode(gdl++, G_CULL_BACK);
    gSPClearGeometryMode(gdl++, G_CULL_FRONT);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPPipeSync(gdl++);
    gdl = (Gfx *)texture_source_load_with_offset((s32)gdl, &gTextureSources[line->texture], 0, NULL, 0, 0, 0, 0,
           0x100, 0x100, 0x3E);
    gDPSetCombineMode(gdl++, G_CC_MODULATEIA, G_CC_MODULATEIA);
    gDPSetOtherMode(gdl++, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0xF, 0x552078);
    s = (width + 0x100) << 5;
    for (i = 0; i < count - 1; i++) {
        gSPVertex(gdl++, &line->vertices[(gFrameBufferIndex * count + i) * 4], 8, 0);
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
typedef struct Game1D9F10Event {
    u8 pad0[0x1B];
    u8 type;
} Game1D9F10Event;

s32 func_151ACB38(Actor *, s8 *);
void func_151AE0E4(void *, u8);
void func_151AE264(void *);

void func_151AE06C(Game1D9F10Actor *rider, Game1D9F10Event *arg1) {
    s8 matched;
    u8 type;
    s32 active_type;

    if (func_151ACB38((Actor *)rider, &matched) != 0) {
        type = arg1->type;
        active_type = rider->nested->active_type;
        if (active_type == 0) {
            func_151AE0E4(rider, type);
            return;
        }
        if ((type - active_type) == 0) {
            return;
        }
        func_151AE264(rider);
        func_151AE0E4(rider, type);
    }
}
void *func_151AE590(u8);
void func_151AE2BC(void *, void *, f32, f32, f32);

void func_151AE0E4(void *rider, u8 arg1) {
    Game1D9F10Line *record;
    f32 point[3];
    f32 dist;
    s32 count;
    s32 index;

    record = func_151AE590(arg1);
    if (record == 0) {
        for (;;) {
        }
    }
    if (record->field52 != 0 ||
        ((Actor *)rider)->health == 0 ||
        ((Actor *)rider)->stunned != 0) {
        return;
    }
    func_151AE2BC(&((Game1D9F10Actor *)rider)->nested->progress, record,
                   ((Actor *)rider)->x_position,
                   ((Actor *)rider)->y_position,
                   ((Actor *)rider)->z_position);
    count = 140.0f / record->step;
    index = (f32)(record->count - count - 1) * ((Game1D9F10Actor *)rider)->nested->progress;
    point[0] = record->points[index].position[0];
    point[1] = record->points[index].position[1];
    point[2] = record->points[index].position[2];
    dist = (point[0] - ((Actor *)rider)->x_position) * (point[0] - ((Actor *)rider)->x_position) +
           (point[1] - ((Actor *)rider)->y_position) * (point[1] - ((Actor *)rider)->y_position) +
           (point[2] - ((Actor *)rider)->z_position) * (point[2] - ((Actor *)rider)->z_position);
    if (dist > 10000.0f) {
        return;
    }
    ((Game1D9F10Actor *)rider)->nested->active_type = arg1;
    ((Actor *)rider)->disable_jump = 0x12;
    ((Game1D9F10Actor *)rider)->nested->model = record;
    record->rider = rider;
}

void func_151AE264(void *arg0) {
    f32 temp_fv0;
    Game1D9F10Line *model;

    model = ((Game1D9F10Actor *)arg0)->nested->model;
    temp_fv0 = ((Actor *)arg0)->xz_velocity * 0.89f;
    model->field4C = temp_fv0;
    model->unk_50 = ((Actor *)arg0)->moveAngle >> 8;
    model->frame = ((Game1D9F10Actor *)arg0)->nested->frame;
    model->field52 = 0x14;
    model->rider = 0;
    ((Game1D9F10Actor *)arg0)->nested->active_type = 0;
    ((Game1D9F10Actor *)arg0)->nested->model = 0;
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
s32 actor_facing_byte_plus_quarter_turn(u16 *);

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
    Game1D9F10Line *model;
    u8 angle;
    f32 cosine;
    f32 sine;
    s32 reserve;
    Game1D9F10NestedState *state;
    Game1D9F10Record *record = (Game1D9F10Record *)arg0;

    actor = record->field1C;
    model = actor->nested->model;
    angle = actor_facing_byte_plus_quarter_turn((u16 *)actor) - 0x80;
    cosine = effect_cos_byte(angle - 0x40);
    sine = effect_cos_byte(angle);
    state = actor->nested;
    radius = record->field28;
    oldX = actor->x;
    progress = state->progress;
    oldY = actor->y;
    oldZ = actor->z;
    reserve = (s32)(140.0f / model->step);
    {
        s32 frame;
        f32 first[3];
        f32 next[3];

        frame = (s32)((f32)(model->count - reserve - 1) * progress);
        state->frame = frame;
        fraction = (f32)(model->count - reserve - 1) * progress - (f32)frame;
        first[0] = model->points[frame].position[0];
        first[1] = model->points[frame].position[1];
        first[2] = model->points[frame].position[2];
        next[0] = model->points[frame + 1].position[0];
        next[1] = model->points[frame + 1].position[1];
        next[2] = model->points[frame + 1].position[2];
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
const s32 D_800A9270[2] = { 0x2F, 0x4E };

void *func_151AE590(u8 arg0) {
    u8 i;
    EffectLink *node;

    for (i = 0; i < 2; i++) {
        u8 j;

        for (j = 0; j < 2; j++) {
            node = gEffectLists[j][D_800A9270[i]];
            while (node != 0) {
                EffectLink *next;

                next = node->next;
                if (((Game1D9F10Line *)node)->unk_10 == arg0) {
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
        s32 id = ((EffectEvent *)arg1)->subject.address;

        if (id == (s32)((Game1D9F10Line *)arg0)->rider) {
            ((Game1D9F10Line *)arg0)->rider = 0;
        }
    } else if (arg2 == 0x2D) {
        if ((s32)((Game1D9F10Line *)arg0)->rider == ((EffectEvent *)arg1)->subject.address) {
            ((Game1D9F10Line *)arg0)->rider = (Game1D9F10Actor *)((EffectEvent *)arg1)->unk_04.address;
        } else if ((s32)((Game1D9F10Line *)arg0)->rider == ((EffectEvent *)arg1)->unk_04.address) {
            ((Game1D9F10Line *)arg0)->rider = (Game1D9F10Actor *)((EffectEvent *)arg1)->subject.address;
        }
    }
}

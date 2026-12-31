#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actors/climb_rope_and_rider.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_point_lifecycle.md
 *
 */

typedef struct RopeRiderEffect {
    u8 unk_0[0x10];
    s32 unk_10;
    s32 unk_14;
    u8 unk_18[4];
    void *actor;
    u8 actorKey;
    u8 unk_21[3];
    s32 actorIndex;
    f32 radius;
} RopeRiderEffect;

s32 rope_rider_is_eligible(Actor *, s8 *);

RopeRiderEffect *rope_rider_create(void *actor, f32 radius, s32 extraSize) {
    RopeRiderEffect *record;

    if (actor == 0) {
        return 0;
    }
    record = effect_create(0x30, 0, extraSize + 0x30, 1, 0xFF, 1);
    if (record == 0) {
        return 0;
    }
    if (rope_rider_is_eligible(actor, (s8 *)record->unk_18) == 0) {
        effect_free_now((u8 *)record);
        return 0;
    }
    record->actor = actor;
    record->actorKey = ((Actor *)actor)->unique_id;
    record->actorIndex = ((s32)actor - (s32)gActors) / 0x32C;
    record->radius = radius;
    record->unk_10 = 1;
    record->unk_14 = 0;
    return record;
}
s32 rope_rider_is_eligible(Actor *actor, s8 *matched) {
    u8 result;

    result = 0;
    if (actor->unique_id == 1) {
        *(u8 *)matched = 1;
        result = 1;
    }
    return result;
}
void rope_rider_place(s32 arg0);

typedef struct RopeRiderLink {
    u8 unk_0[0x9C];
    void *rope;
} RopeRiderLink;

typedef struct RopeRiderLinkActor {
    u8 unk_0[0x31C];
    RopeRiderLink *extension;
} RopeRiderLinkActor;

typedef struct RopeRiderOwner {
    u8 unk_0[0x1C];
    RopeRiderLinkActor *actor;
} RopeRiderOwner;

void rope_rider_update(RopeRiderOwner *record) {
    void *rope = record->actor->extension->rope;

    if (rope != NULL) {
        rope_rider_place((s32)record);
    }
    // RULE-EXCEPTION: empty test (ruling of 2026-12-25), its wording is a guess; it keeps record live past the call. Without it the
    // score is 200, a volatile record parameter scores 485.
    // rom-leftover: 0x151ACB80 sw $a0,0x18($sp) in the jal delay slot saves record to its home, which nothing reads
    if (record != NULL) {
    }
}
void rope_rider_event(s32 effect, s32 event, u8 code) {
    effect_follow_owner_event(event, code, effect + 0x1C, effect + 0x20, effect);
}
typedef struct ClimbRopePoint {
    f32 position[3];
    f32 velocity[3];
} ClimbRopePoint;

typedef struct ClimbRopeVertex {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 color[4];
} ClimbRopeVertex;

typedef struct {
    u8 unk_0[0x98];
    u8 activeRopeId;
    u8 unk_99[3];
    struct ClimbRope *rope;
    f32 progress;
    u8 unk_A4[4];
    f32 swingSpeed;
    u8 swingAngle;
    u8 swingTimer;
    u8 pointIndex;
} RopeRiderState;

typedef struct RopeRider {
    u8 unk_0[0x14];
    f32 x, y, z;
    u8 unk_20[0x1C];
    f32 xzVelocity;
    u8 unk_40[0x36];
    u16 moveAngle;
    u8 unk_78[0x2A4];
    RopeRiderState *extension;
} RopeRider;

typedef struct ClimbRope {
    EffectLink link;
    u8 unk_C[4];
    u8 id;
    u8 unk_11[3];
    f32 x;
    f32 top;
    f32 z;
    u8 unk_20[4];
    f32 bottom;
    u8 unk_28[4];
    f32 length;
    u8 unk_30[4];
    f32 inverseLength;
    ClimbRopePoint *points;
    f32 step;
    u16 texture;
    u8 count;
    u8 unk_43;
    RopeRider *rider;
    ClimbRopeVertex *vertices;
    f32 releaseSpeed;
    u8 releaseAngle;
    u8 pointIndex;
    s16 grabDelay;
    u16 sound;
} ClimbRope;

void *memcpy(void *, const void *, u32);
void *memory_alloc(s32, s32, s32, s32);

ClimbRope *climb_rope_create(void *request, s32 extraSize) {
    ClimbRope *line;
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

    line = effect_create(gLevel == LEVEL_W1_POO_CABIN ? 0x4E : 0x2F, 0, extraSize + 0x58, 1, 0xFF, 1);
    if (line == NULL) {
        return NULL;
    }
    count = 20;
    memcpy(&line->id, request, 0x24);
    line->rider = NULL;
    line->inverseLength = 1.0f / line->length;
    line->grabDelay = 0;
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
    line->releaseSpeed = 0.0f;
    return line;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 sound_is_playing(u16);
u16 sound_start_at_position(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void climb_rope_update(void *effect) {
    ClimbRope *line = effect;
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
    if (line->grabDelay != 0) {
        line->grabDelay -= gFrameTicks;
        if (line->grabDelay < 0) {
            line->grabDelay = 0;
        }
    }
    last = line->count - 1;
    if (line->rider != NULL) {
        s32 timer;

        index = line->rider->extension->pointIndex;
        angle = (line->rider->extension->swingAngle + (line->rider->moveAngle >> 8)) & 0xFF;
        force = line->rider->extension->swingSpeed * 1.9f;
        line->points[index].velocity[0] += force * math_cos_byte(angle);
        line->points[index].velocity[2] -= force * math_sin_byte(angle);
        angle = line->rider->moveAngle >> 8;
        force = line->rider->xzVelocity * 19.0f;
        line->points[index].velocity[0] += force * math_cos_byte(angle);
        line->points[index].velocity[2] -= force * math_sin_byte(angle);
        line->points[index].velocity[1] -= 1000.0f;
        timer = line->rider->extension->swingTimer - 1;
        if (timer <= 0) {
            line->rider->extension->swingSpeed = 0.0f;
            timer = 0;
        }
        line->rider->extension->swingTimer = timer;
    }
    if (line->releaseSpeed != 0.0f) {
        line->points[line->pointIndex].velocity[0] -= line->releaseSpeed * math_cos_byte(line->releaseAngle);
        line->points[line->pointIndex].velocity[2] += line->releaseSpeed * math_sin_byte(line->releaseAngle);
        line->releaseSpeed *= 0.9f;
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

Gfx *climb_rope_draw(Gfx *gdl, ClimbRope *line, s32 view) {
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
        ClimbRopePoint *point;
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
typedef struct ClimbRopeZone {
    u8 unk_0[0x1B];
    u8 ropeId;
} ClimbRopeZone;

s32 rope_rider_is_eligible(Actor *, s8 *);
void rope_rider_try_grab(void *, u8);
void rope_rider_release(void *);

void rope_rider_enter_zone(RopeRider *rider, ClimbRopeZone *zone) {
    s8 matched;
    u8 ropeId;
    s32 activeRopeId;

    if (rope_rider_is_eligible((Actor *)rider, &matched) != 0) {
        ropeId = zone->ropeId;
        activeRopeId = rider->extension->activeRopeId;
        if (activeRopeId == 0) {
            rope_rider_try_grab(rider, ropeId);
            return;
        }
        if ((ropeId - activeRopeId) == 0) {
            return;
        }
        rope_rider_release(rider);
        rope_rider_try_grab(rider, ropeId);
    }
}
void *climb_rope_find(u8);
void rope_rider_progress_at_y(void *, void *, f32, f32, f32);

void rope_rider_try_grab(void *rider, u8 id) {
    ClimbRope *rope;
    f32 point[3];
    f32 distanceSq;
    s32 reservedSteps;
    s32 index;

    rope = climb_rope_find(id);
    if (rope == 0) {
        for (;;) {
        }
    }
    if (rope->grabDelay != 0 ||
        ((Actor *)rider)->health == 0 ||
        ((Actor *)rider)->stunned != 0) {
        return;
    }
    rope_rider_progress_at_y(&((RopeRider *)rider)->extension->progress, rope,
                   ((Actor *)rider)->x_position,
                   ((Actor *)rider)->y_position,
                   ((Actor *)rider)->z_position);
    reservedSteps = 140.0f / rope->step;
    index = (f32)(rope->count - reservedSteps - 1) * ((RopeRider *)rider)->extension->progress;
    point[0] = rope->points[index].position[0];
    point[1] = rope->points[index].position[1];
    point[2] = rope->points[index].position[2];
    distanceSq = (point[0] - ((Actor *)rider)->x_position) * (point[0] - ((Actor *)rider)->x_position) +
           (point[1] - ((Actor *)rider)->y_position) * (point[1] - ((Actor *)rider)->y_position) +
           (point[2] - ((Actor *)rider)->z_position) * (point[2] - ((Actor *)rider)->z_position);
    if (distanceSq > 10000.0f) {
        return;
    }
    ((RopeRider *)rider)->extension->activeRopeId = id;
    ((Actor *)rider)->disable_jump = 0x12;
    ((RopeRider *)rider)->extension->rope = rope;
    rope->rider = rider;
}

void rope_rider_release(void *actor) {
    f32 releaseSpeed;
    ClimbRope *rope;

    rope = ((RopeRider *)actor)->extension->rope;
    releaseSpeed = ((Actor *)actor)->xz_velocity * 0.89f;
    rope->releaseSpeed = releaseSpeed;
    rope->releaseAngle = ((Actor *)actor)->moveAngle >> 8;
    rope->pointIndex = ((RopeRider *)actor)->extension->pointIndex;
    rope->grabDelay = 0x14;
    rope->rider = 0;
    ((RopeRider *)actor)->extension->activeRopeId = 0;
    ((RopeRider *)actor)->extension->rope = 0;
}
typedef struct {
    f32 x;
    f32 y;
    u8 unk_8[0x10];
} ClimbRopeHeightPoint;

typedef struct {
    u8 unk_0[0x38];
    ClimbRopeHeightPoint *points;
    u8 unk_3C[6];
    u8 count;
} ClimbRopeCurve;

void rope_rider_progress_at_y(void *progress, void *rope, f32 x, f32 y, f32 z) {
    ClimbRopeCurve *curve = rope;
    s32 count;
    s32 last;
    s32 upper;
    s32 i;

    count = curve->count;
    i = 0;
    last = count - 1;
    upper = count - 2;
    if (last > 0) {
        ClimbRopeHeightPoint *point = curve->points;

        for (;;) {
            if (y <= point->y) {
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
        *(f32 *)progress = 1.0f;
        return;
    }
    if (i == 0) {
        *(f32 *)progress = 0.0f;
        return;
    }
    {
        ClimbRopeHeightPoint *point = &curve->points[i];
        f32 span = point->y - point[-1].y;

        if (span != 0.0f) {
            span = (y - point[-1].y) / span;
        } else {
            span = 0.0f;
        }
        *(f32 *)progress = (f32)(i - 1) / (f32)(count - 3) + span / (f32)last;
    }
}
s32 actor_facing_byte_plus_quarter_turn(u16 *);

void rope_rider_place(s32 effect) {
    f32 oldZ;
    f32 oldY;
    f32 oldX;
    f32 radius;
    f32 interpY;
    f32 interpX;
    f32 interpZ;
    f32 progress;
    f32 fraction;
    RopeRider *actor;
    ClimbRope *rope;
    u8 angle;
    f32 cosine;
    f32 sine;
    s32 reserve;
    RopeRiderState *state;
    RopeRiderEffect *record = (RopeRiderEffect *)effect;

    actor = record->actor;
    rope = actor->extension->rope;
    angle = actor_facing_byte_plus_quarter_turn((u16 *)actor) - 0x80;
    cosine = effect_cos_byte(angle - 0x40);
    sine = effect_cos_byte(angle);
    state = actor->extension;
    radius = record->radius;
    oldX = actor->x;
    progress = state->progress;
    oldY = actor->y;
    oldZ = actor->z;
    reserve = (s32)(140.0f / rope->step);
    {
        s32 pointIndex;
        f32 first[3];
        f32 next[3];

        pointIndex = (s32)((f32)(rope->count - reserve - 1) * progress);
        state->pointIndex = pointIndex;
        fraction = (f32)(rope->count - reserve - 1) * progress - (f32)pointIndex;
        first[0] = rope->points[pointIndex].position[0];
        first[1] = rope->points[pointIndex].position[1];
        first[2] = rope->points[pointIndex].position[2];
        next[0] = rope->points[pointIndex + 1].position[0];
        next[1] = rope->points[pointIndex + 1].position[1];
        next[2] = rope->points[pointIndex + 1].position[2];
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
const s32 gClimbRopeEffectTypes[2] = { 0x2F, 0x4E };

void *climb_rope_find(u8 id) {
    u8 typeIndex;
    EffectLink *node;

    for (typeIndex = 0; typeIndex < 2; typeIndex++) {
        u8 group;

        for (group = 0; group < 2; group++) {
            node = gEffectLists[group][gClimbRopeEffectTypes[typeIndex]];
            while (node != 0) {
                EffectLink *next;

                next = node->next;
                if (((ClimbRope *)node)->id == id) {
                    return node;
                }
                node = next;
            }
        }
    }
    return 0;
}
void climb_rope_event(void *rope, void *event, u8 code) {
    if (code == 0) {
        s32 id = ((EffectEvent *)event)->subject.address;

        if (id == (s32)((ClimbRope *)rope)->rider) {
            ((ClimbRope *)rope)->rider = 0;
        }
    } else if (code == 0x2D) {
        if ((s32)((ClimbRope *)rope)->rider == ((EffectEvent *)event)->subject.address) {
            ((ClimbRope *)rope)->rider = (RopeRider *)((EffectEvent *)event)->unk_04.address;
        } else if ((s32)((ClimbRope *)rope)->rider == ((EffectEvent *)event)->unk_04.address) {
            ((ClimbRope *)rope)->rider = (RopeRider *)((EffectEvent *)event)->subject.address;
        }
    }
}

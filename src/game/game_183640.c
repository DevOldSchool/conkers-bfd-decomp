#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_view.h"
#include "game_vec.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_183640.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game183640Copy3 { s32 words[3]; } Game183640Copy3;
void bzero(void *, s32);

typedef struct Game183640Color {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Game183640Color;

typedef struct Game183640Spawn {
    Vec3f position;
    Vec3f direction;
    f32 speed;
    f32 size;
    Game183640Color colors[2];
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    s16 fadeStart;
    s16 fadeRate;
} Game183640Spawn;

typedef struct Game183640ParticleColors {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    Game183640Color color0;
    u8 unk_A[6];
    s16 unk_10;
    u8 unk_12[4];
    Game183640Color color1;
    u8 unk_1A[6];
    s16 unk_20;
    u8 unk_22[4];
    Game183640Color color2;
} Game183640ParticleColors;

typedef struct Game183640Particle {
    u8 unk_0[0x10];
    Vec3f position;
    Vec3f velocity;
    Vec3f origin;
    Vec3f growth;
    u8 flags;
    s16 lifetime;
    u16 variant;
    f32 scale;
    u8 mode;
    s16 fadeStart;
    s16 fadeRate;
    u8 unk_52[0xC];
    Game183640ParticleColors colors;
    u8 unk_88[0x10];
} Game183640Particle;


void *line_effect_create(Game183640Spawn *arg0, u8 arg1, s32 arg2, u8 arg3, s32 group) {
    Game183640Particle *particle;
    s32 var_a0;
    Game183640ParticleColors *colors;
    Vec3f position;

    switch (arg1) {
        case 0:
            var_a0 = 0x2C;
            break;
        case 1:
            var_a0 = 0x53;
            break;
        default:
            var_a0 = 0x2C;
            break;
    }
    particle = effect_create(var_a0, group, arg2 + 0x98, 1, arg3, 1);
    if (particle == NULL) {
        return NULL;
    }
    // RULE-EXCEPTION: pointer local, colors holds the record being filled; with direct particle->colors stores the copy at 0x151561FC move $v1,$v0 becomes move $a2,$v0 (score 340); a plain Game183640Particle alias also scores 0
    colors = &particle->colors;
    colors->unk_0 = 0;
    colors->color0.red = arg0->colors[1].red;
    colors->color0.green = arg0->colors[1].green;
    colors->color0.blue = arg0->colors[1].blue;
    colors->color0.alpha = arg0->colors[1].alpha;
    colors->unk_2 = 0;
    colors->unk_4 = 0;
    colors->unk_10 = 0;
    colors->color1.red = arg0->colors[0].red;
    colors->color1.green = arg0->colors[0].green;
    colors->color1.blue = arg0->colors[0].blue;
    colors->color1.alpha = arg0->colors[0].alpha;
    colors->unk_20 = 0;
    colors->color2.red = arg0->colors[0].red;
    colors->color2.green = arg0->colors[0].green;
    colors->color2.blue = arg0->colors[0].blue;
    colors->color2.alpha = arg0->colors[0].alpha;
    position = arg0->position;
    particle->origin = position;
    particle->position = position;
    particle->velocity.x = arg0->direction.x * arg0->speed;
    particle->velocity.y = arg0->direction.y * arg0->speed;
    particle->velocity.z = arg0->direction.z * arg0->speed;
    particle->growth.x = arg0->direction.x * arg0->size;
    particle->growth.y = arg0->direction.y * arg0->size;
    particle->growth.z = arg0->direction.z * arg0->size;
    particle->flags = arg0->flags;
    particle->lifetime = arg0->lifetime;
    particle->variant = arg0->variant;
    particle->scale = arg0->scale;
    particle->mode = arg0->mode;
    particle->fadeStart = arg0->fadeStart;
    particle->fadeRate = arg0->fadeRate;
    bzero(particle->unk_88, 0x10);
    return particle;
}

void func_15156388(s32 arg0, u8 arg1, s32 arg2) {
    line_effect_create((Game183640Spawn *)arg0, arg1, arg2, 0xFF, 0);
}

void line_effect_update(Game183640Particle *arg0) {
    s32 lifetime;
    s16 product;
    s32 expired;

    expired = 0;
    if (arg0->flags & 1) {
        arg0->lifetime = arg0->lifetime - gFrameTicks;
        if (arg0->lifetime < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        arg0->position.x += arg0->velocity.x * gFrameTimeStep;
        arg0->position.y += arg0->velocity.y * gFrameTimeStep;
        arg0->position.z += arg0->velocity.z * gFrameTimeStep;
        arg0->origin.x += arg0->growth.x * gFrameTimeStep;
        arg0->origin.y += arg0->growth.y * gFrameTimeStep;
        arg0->origin.z += arg0->growth.z * gFrameTimeStep;
        if (arg0->flags & 8) {
            lifetime = arg0->lifetime;
            if (lifetime < arg0->fadeStart) {
                product = arg0->lifetime * arg0->fadeRate;
                if (product < arg0->mode) {
                    arg0->mode = product;
                }
            }
        }
    }
    if (expired != 0) {
        effect_destroy(arg0);
    }
}
typedef struct Game183640Gfx {
    u32 w0;
    u32 w1;
} Game183640Gfx;

typedef struct Game183640BeamVertex {
    s16 x, y, z;
    u8 unk_6[10];
} Game183640BeamVertex;

typedef struct Game183640Beam {
    u8 unk_0[0x10];
    Vec3f start;
    u8 unk_1C[0xC];
    Vec3f end;
    u8 unk_34[0xC];
    u8 flags;
    u8 unk_41[3];
    u16 mode;
    u8 unk_46[2];
    f32 width;
    u8 alpha;
    u8 unk_4D[0xB];
    u8 vertexTemplate[0x30];
    u8 *buffers[1];
} Game183640Beam;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
Game183640Gfx *render_set_combine_mode(Game183640Gfx *, u8, u8 *);
Game183640Gfx *render_set_geometry_mode(Game183640Gfx *, s32, s32);
Game183640Gfx *render_set_env_color(Game183640Gfx *, s32, s32, s32, s32, u8 *);
Game183640Gfx *render_set_prim_color(Game183640Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Game183640Gfx *render_set_other_mode(Game183640Gfx *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Game183640Gfx *line_effect_draw(Game183640Gfx *gdl, void *arg1, s16 viewport) {
    f32 scale;
    f32 dz, dy, dx;
    f32 ez, ey, ex;
    f32 nz, ny, nx;
    Vec3f *eye;
    f32 lengthSq;
    u8 changed;
    s16 flags;
    Game183640Beam *beam;
    Game183640BeamVertex *vertices;
    u8 blend;
    u8 combine;
    u8 fresh;
    s32 geometry;

    beam = arg1;
    double_buffer_get(beam->buffers, viewport, 0x30, (void **)&vertices, &fresh);
    if (fresh != 0) {
        memcpy(beam->buffers[viewport], beam->vertexTemplate, 0x30);
        memcpy(beam->buffers[viewport] + 0x30, beam->vertexTemplate, 0x30);
    }
    eye = &gCameras[viewport].position;
    changed = 1;
    flags = beam->flags & 6;
    geometry = 0;
    blend = beam->mode & 0xFF;
    combine = (beam->mode & 0xFF00) >> 8;
    if (flags & 2) {
        geometry = 0x200;
    }
    if (flags & 4) {
        geometry |= 0x400;
    }
    gdl = render_set_geometry_mode(gdl, geometry | 1 | 4 | 0x200000, 0x1F0600);
    gdl = render_set_env_color(gdl, 0, 0, 0, beam->alpha, &changed);
    gdl = render_set_prim_color(gdl, 0, 0, 0, 0, 0, 0, &changed);
    gdl = render_set_combine_mode(gdl, combine, &changed);
    gdl = render_set_other_mode(gdl, 0x82CA0, gRenderModes[blend][0] | gRenderModes[blend][1], &changed);
    dx = beam->start.x - beam->end.x;
    dy = beam->start.y - beam->end.y;
    dz = beam->start.z - beam->end.z;
    ex = beam->start.x - eye->x;
    ey = beam->start.y - eye->y;
    ez = beam->start.z - eye->z;
    nx = dy * ez - ey * dz;
    ny = dz * ex - ez * dx;
    nz = dx * ey - ex * dy;
    lengthSq = nx * nx + ny * ny + nz * nz;
    if (lengthSq == 0.0f) {
        nz = ny = nx = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSq);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices[0].x = beam->end.x;
    vertices[0].y = beam->end.y;
    vertices[0].z = beam->end.z;
    vertices[1].x = beam->start.x + nx;
    vertices[1].y = beam->start.y + ny;
    vertices[1].z = beam->start.z + nz;
    vertices[2].x = beam->start.x - nx;
    vertices[2].y = beam->start.y - ny;
    vertices[2].z = beam->start.z - nz;
    {
        Game183640Gfx *packet = gdl++;

        packet->w0 = 0x01003006;
        packet->w1 = (u32)vertices;
    }
    {
        Game183640Gfx *packet = gdl++;

        packet->w0 = 0x05000204;
        packet->w1 = 0;
    }
    return gdl;
}
typedef struct { f32 first, second; } Game183640Pair;

typedef struct Game183640CombinedRecord {
    Vec3f position;
    s16 field_0C, field_0E, field_10, field_12, field_14, field_16;
    f32 field_18, field_1C, field_20, field_24;
    u8 field_28, field_29, field_2A, field_2B, field_2C;
    u8 field_2D, field_2E, field_2F, field_30;
    u8 pad31;
    s16 field_32, field_34;
    u16 field_36;
    f32 field_38, field_3C;
    u8 field_40, field_41;
    s16 field_42, field_44;
    u8 field_46, field_47;
    u16 field_48;
    u8 pad4A[2];
    s32 field_4C, field_50;
    s16 field_54;
    u8 pad56[2];
    s32 field_58, field_5C;
    u8 field_60, field_61, field_62, field_63, field_64;
    u8 field_65, field_66, field_67, field_68;
    u8 pad69[3];
    Game183640Pair pair_6C;
    s16 field_74, field_76, field_78;
    u8 pad7A[2];
    f32 field_7C;
    s32 field_80;
    u8 field_84, field_85;
    s8 field_86, field_87;
    u8 field_88, field_89, field_8A, field_8B, field_8C;
} Game183640CombinedRecord;

typedef struct {
    s16 field_00, field_02;
    Vec3f position;
    s16 field_10, field_12, field_14, field_16;
    f32 field_18, field_1C, field_20, field_24;
    u8 field_28, field_29, field_2A, field_2B, field_2C;
    u8 field_2D, field_2E, field_2F, field_30;
    u8 pad31;
    s16 field_32, field_34;
    u16 field_36;
    f32 field_38, field_3C;
    u8 field_40, field_41;
    s16 field_42, field_44;
    u8 field_46;
} Game183640BurstDescriptor;

typedef struct {
    s32 geometrySet, geometryClear;
    u16 modes;
    s16 timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha, red2;
    u8 green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, unk_22;
    f32 unk_24;
    Game183640Pair pair_28;
    Vec3f position;
    u8 unused_3C[0xC];
    f32 field_48, field_4C, field_50, gravity;
    s32 flags;
    u8 unused_5C[4];
    u8 unk_60, unk_61;
    s8 updateCallback, expiredCallback;
    u8 unused_64[0xC];
} Game183640SpriteDescriptor;

void line_effect_emit(void *, u8);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void func_151568F8(Game183640CombinedRecord *arg0, u8 arg1) {
    Game183640BurstDescriptor burst;
    Game183640SpriteDescriptor sprite;

    burst.field_00 = arg0->field_0C;
    burst.field_02 = arg0->field_0E;
    burst.position = arg0->position;
    burst.field_10 = arg0->field_10;
    burst.field_14 = arg0->field_14;
    burst.field_12 = arg0->field_12;
    burst.field_16 = arg0->field_16;
    burst.field_18 = arg0->field_18;
    burst.field_1C = arg0->field_1C;
    burst.field_20 = arg0->field_20;
    burst.field_24 = arg0->field_24;
    burst.field_28 = arg0->field_28;
    burst.field_29 = arg0->field_29;
    burst.field_2A = arg0->field_2A;
    burst.field_2B = arg0->field_2B;
    burst.field_2C = arg0->field_2C;
    burst.field_2D = arg0->field_2D;
    burst.field_2E = arg0->field_2E;
    burst.field_2F = arg0->field_2F;
    burst.field_30 = arg0->field_30;
    burst.field_32 = arg0->field_32;
    burst.field_34 = arg0->field_34;
    burst.field_36 = arg0->field_36;
    burst.field_38 = arg0->field_38;
    burst.field_3C = arg0->field_3C;
    burst.field_40 = arg0->field_40;
    burst.field_41 = arg0->field_41;
    burst.field_42 = arg0->field_42;
    burst.field_44 = arg0->field_44;
    burst.field_46 = arg0->field_46;
    line_effect_emit(&burst, arg1);
    sprite.texture = arg0->field_47;
    sprite.modes = arg0->field_48;
    sprite.geometryClear = arg0->field_50;
    sprite.geometrySet = arg0->field_4C;
    sprite.frame = arg0->field_58;
    sprite.frameSpeed = arg0->field_5C;
    sprite.red = arg0->field_60;
    sprite.green = arg0->field_61;
    sprite.blue = arg0->field_62;
    sprite.colorAlpha = arg0->field_63;
    sprite.red2 = arg0->field_64;
    sprite.green2 = arg0->field_65;
    sprite.blue2 = arg0->field_66;
    sprite.position = arg0->position;
    sprite.flags = arg0->field_80;
    sprite.alpha = arg0->field_67;
    sprite.intensity = arg0->field_68;
    sprite.updateCallback = arg0->field_86;
    sprite.expiredCallback = arg0->field_87;
    sprite.fadeTime = arg0->field_74;
    sprite.fadeRate = arg0->field_76;
    sprite.unk_60 = arg0->field_84;
    sprite.unk_61 = arg0->field_85;
    sprite.unk_22 = arg0->field_78;
    sprite.unk_24 = arg0->field_7C;
    sprite.timer = arg0->field_54;
    sprite.pair_28 = arg0->pair_6C;
    sprite.field_48 = 0.0f;
    sprite.field_4C = 0.0f;
    sprite.field_50 = 0.0f;
    sprite.gravity = 0.0f;
    sprite_effect_create((SpriteEffectParams *)&sprite, arg0->field_88, 0, arg1, 0);
}
void func_15156D24(void *, u8);

/* The payload of the timed effect that places lights at random points. */
typedef struct Game183640Timers {
    s16 minimum;
    s16 range;
    s16 left;
} Game183640Timers;

void sparking_walls_update(TimedEffect *arg0) {
    u32 index;
    u32 row;
    Game183640Timers *timers;
    LightSettings light;
    s32 position[3];
    ((Game183640Timers *)(arg0 + 1))->left -= gFrameTicks;
    if (((Game183640Timers *)(arg0 + 1))->left < 0) {
        row = random_u32() % 3U;
        index = random_u32() % 10U;
        if (gSparkingWallPoints[row][index].x != 0.0f && gSparkingWallPoints[row][index].y != 0.0f && gSparkingWallPoints[row][index].z != 0.0f) {
            func_15156D24(&gSparkingWallPoints[row][index], arg0->unk_0C);
            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 11U + 5;
            light.callbackSet = 0;
            position[0] = gSparkingWallPoints[row][index].x;
            position[1] = gSparkingWallPoints[row][index].y;
            position[2] = gSparkingWallPoints[row][index].z;
            light_effect_create(&light, position, random_u32() % 156U + 0x64,
                         0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0->unk_0C, arg0->link.group);
        }
        timers = (Game183640Timers *)(arg0 + 1);
        timers->left = timers->minimum + random_u32() % (timers->range + 1);
    }
}
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void func_151568F8(Game183640CombinedRecord *, u8);

void func_15156D24(void *arg0, u8 arg1) {
    Game183640CombinedRecord record;

    memcpy(&record.position, arg0, 0xC);
    record.field_0C = 10;
    record.field_0E = 30;
    record.field_12 = -63;
    record.field_14 = 255;
    record.field_16 = 128;
    record.field_8A = record.field_28 = record.field_64 = 255;
    record.field_8B = record.field_29 = record.field_65 = 255;
    record.field_8C = record.field_2A = record.field_66 = 255;
    record.field_2B = 255;
    record.field_2C = 255;
    record.field_2D = 255;
    record.field_2E = 255;
    record.field_2F = 255;
    record.field_30 = 9;
    record.field_10 = 0;
    record.field_32 = 5;
    record.field_34 = 10;
    record.field_36 = 0x1601;
    record.field_40 = 100;
    record.field_41 = 155;
    record.field_42 = 4;
    record.field_44 = 63;
    record.field_46 = 0;
    record.field_47 = 43;
    record.field_48 = 0x1A01;
    record.field_4C = 0x200005;
    record.field_50 = 0;
    record.field_20 = 1.6899999f;
    record.field_24 = 1.6899999f;
    record.field_18 = 6.97f;
    record.field_1C = 3.37f;
    record.field_38 = 2.01f;
    record.field_3C = 3.02f;
    record.field_54 = (random_u32() % 3U) + 7;
    record.field_58 = 0;
    record.field_5C = 0;
    record.field_60 = 255;
    record.field_61 = 255;
    record.field_62 = 255;
    record.field_63 = 255;
    random_u32();
    record.field_67 = 255;
    record.field_68 = 255;
    record.pair_6C.first = record.pair_6C.second = (random_fraction() * 150.0f) + 196.0f;
    record.field_74 = 4;
    record.field_76 = 63;
    record.field_78 = 22;
    record.field_80 = 0xE01;
    record.field_7C = 1.25f;
    if (random_u32() & 1) {
        record.field_80 |= 0x40;
    }
    if (random_u32() & 1) {
        record.field_80 |= 0x80;
    }
    record.field_84 = 4;
    record.field_85 = 4;
    record.field_86 = -1;
    record.field_87 = -1;
    record.field_88 = 1;
    record.field_89 = 1;
    func_151568F8(&record, arg1);
}
void line_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x88, arg0);
}

void line_effect_free_later(void *arg0) {
    line_effect_release_slots(arg0);
    effect_free_later(arg0);
}

void line_effect_free(void *arg0) {
    line_effect_release_slots(arg0);
    effect_free(arg0);
}

/*
 * This unit's complete .data section, one display list at
 * 0x8008AD40-0x8008AD58 plus end-of-object padding to 0x8008AD60. Native code
 * does not reference it; the records at 0x8008BD94 and 0x8008C580, which carry
 * this unit's callbacks, point at it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008AD40[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};

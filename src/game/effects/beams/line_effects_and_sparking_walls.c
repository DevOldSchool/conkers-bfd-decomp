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
 * Reviewed source unit: src/game/effects/beams/line_effects_and_sparking_walls.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game183640Copy3 { s32 words[3]; } Game183640Copy3;
void bzero(void *, s32);

typedef struct LineEffectColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} LineEffectColor;

typedef struct LineEffectParams {
    Vec3f position;
    Vec3f direction;
    f32 startSpeed;
    f32 endSpeed;
    LineEffectColor colors[2];
    u8 flags;
    s16 lifetime;
    u16 modes;
    f32 width;
    u8 alpha;
    s16 fadeStart;
    s16 fadeRate;
} LineEffectParams;

typedef struct LineVertexColors {
    s16 endFlags;
    s16 endU;
    s16 endV;
    LineEffectColor endColor;
    u8 unk_A[6];
    s16 startFlags1;
    u8 unk_12[4];
    LineEffectColor startColor1;
    u8 unk_1A[6];
    s16 startFlags2;
    u8 unk_22[4];
    LineEffectColor startColor2;
} LineVertexColors;

typedef struct LineEffect {
    u8 unk_0[0x10];
    Vec3f start;
    Vec3f startVelocity;
    Vec3f end;
    Vec3f endVelocity;
    u8 flags;
    s16 lifetime;
    u16 modes;
    f32 width;
    u8 alpha;
    s16 fadeStart;
    s16 fadeRate;
    u8 unk_52[0xC];
    LineVertexColors colors;
    u8 buffers[0x10];
} LineEffect;


void *line_effect_create(LineEffectParams *params, u8 kind, s32 extraSize, u8 eventKey, s32 group) {
    LineEffect *particle;
    s32 type;
    LineVertexColors *colors;
    Vec3f position;

    switch (kind) {
        case 0:
            type = 0x2C;
            break;
        case 1:
            type = 0x53;
            break;
        default:
            type = 0x2C;
            break;
    }
    particle = effect_create(type, group, extraSize + 0x98, 1, eventKey, 1);
    if (particle == NULL) {
        return NULL;
    }
    // RULE-EXCEPTION: pointer local, colors holds the record being filled; with direct particle->colors stores the copy at 0x151561FC move $v1,$v0 becomes move $a2,$v0 (score 340); a plain LineEffect alias also scores 0
    colors = &particle->colors;
    colors->endFlags = 0;
    colors->endColor.red = params->colors[1].red;
    colors->endColor.green = params->colors[1].green;
    colors->endColor.blue = params->colors[1].blue;
    colors->endColor.alpha = params->colors[1].alpha;
    colors->endU = 0;
    colors->endV = 0;
    colors->startFlags1 = 0;
    colors->startColor1.red = params->colors[0].red;
    colors->startColor1.green = params->colors[0].green;
    colors->startColor1.blue = params->colors[0].blue;
    colors->startColor1.alpha = params->colors[0].alpha;
    colors->startFlags2 = 0;
    colors->startColor2.red = params->colors[0].red;
    colors->startColor2.green = params->colors[0].green;
    colors->startColor2.blue = params->colors[0].blue;
    colors->startColor2.alpha = params->colors[0].alpha;
    position = params->position;
    particle->end = position;
    particle->start = position;
    particle->startVelocity.x = params->direction.x * params->startSpeed;
    particle->startVelocity.y = params->direction.y * params->startSpeed;
    particle->startVelocity.z = params->direction.z * params->startSpeed;
    particle->endVelocity.x = params->direction.x * params->endSpeed;
    particle->endVelocity.y = params->direction.y * params->endSpeed;
    particle->endVelocity.z = params->direction.z * params->endSpeed;
    particle->flags = params->flags;
    particle->lifetime = params->lifetime;
    particle->modes = params->modes;
    particle->width = params->width;
    particle->alpha = params->alpha;
    particle->fadeStart = params->fadeStart;
    particle->fadeRate = params->fadeRate;
    bzero(particle->buffers, 0x10);
    return particle;
}

void line_effect_create_default(s32 params, u8 kind, s32 extraSize) {
    line_effect_create((LineEffectParams *)params, kind, extraSize, 0xFF, 0);
}

void line_effect_update(LineEffect *line) {
    s32 lifetime;
    s16 product;
    s32 expired;

    expired = 0;
    if (line->flags & 1) {
        line->lifetime = line->lifetime - gFrameTicks;
        if (line->lifetime < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        line->start.x += line->startVelocity.x * gFrameTimeStep;
        line->start.y += line->startVelocity.y * gFrameTimeStep;
        line->start.z += line->startVelocity.z * gFrameTimeStep;
        line->end.x += line->endVelocity.x * gFrameTimeStep;
        line->end.y += line->endVelocity.y * gFrameTimeStep;
        line->end.z += line->endVelocity.z * gFrameTimeStep;
        if (line->flags & 8) {
            lifetime = line->lifetime;
            if (lifetime < line->fadeStart) {
                product = line->lifetime * line->fadeRate;
                if (product < line->alpha) {
                    line->alpha = product;
                }
            }
        }
    }
    if (expired != 0) {
        effect_destroy(line);
    }
}
typedef struct LineDisplayCommand {
    u32 w0;
    u32 w1;
} LineDisplayCommand;

typedef struct LineVertex {
    s16 x, y, z;
    u8 unk_6[10];
} LineVertex;

typedef struct LineDrawState {
    u8 unk_0[0x10];
    Vec3f start;
    u8 unk_1C[0xC];
    Vec3f end;
    u8 unk_34[0xC];
    u8 flags;
    u8 unk_41[3];
    u16 modes;
    u8 unk_46[2];
    f32 width;
    u8 alpha;
    u8 unk_4D[0xB];
    u8 vertexTemplate[0x30];
    u8 *buffers[1];
} LineDrawState;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
LineDisplayCommand *render_set_combine_mode(LineDisplayCommand *, u8, u8 *);
LineDisplayCommand *render_set_geometry_mode(LineDisplayCommand *, s32, s32);
LineDisplayCommand *render_set_env_color(LineDisplayCommand *, s32, s32, s32, s32, u8 *);
LineDisplayCommand *render_set_prim_color(LineDisplayCommand *, s32, s32, s32, s32, s32, s32, u8 *);
LineDisplayCommand *render_set_other_mode(LineDisplayCommand *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

LineDisplayCommand *line_effect_draw(LineDisplayCommand *gdl, void *node, s16 viewport) {
    f32 scale;
    f32 dz, dy, dx;
    f32 ez, ey, ex;
    f32 nz, ny, nx;
    Vec3f *eye;
    f32 lengthSq;
    u8 changed;
    s16 flags;
    LineDrawState *beam;
    LineVertex *vertices;
    u8 blend;
    u8 combine;
    u8 fresh;
    s32 geometry;

    beam = node;
    double_buffer_get(beam->buffers, viewport, 0x30, (void **)&vertices, &fresh);
    if (fresh != 0) {
        memcpy(beam->buffers[viewport], beam->vertexTemplate, 0x30);
        memcpy(beam->buffers[viewport] + 0x30, beam->vertexTemplate, 0x30);
    }
    eye = &gCameras[viewport].position;
    changed = 1;
    flags = beam->flags & 6;
    geometry = 0;
    blend = beam->modes & 0xFF;
    combine = (beam->modes & 0xFF00) >> 8;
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
        LineDisplayCommand *packet = gdl++;

        packet->w0 = 0x01003006;
        packet->w1 = (u32)vertices;
    }
    {
        LineDisplayCommand *packet = gdl++;

        packet->w0 = 0x05000204;
        packet->w1 = 0;
    }
    return gdl;
}
typedef struct { f32 halfWidth, halfHeight; } SparkSpriteSize;

typedef struct SparkingWallBurst {
    Vec3f position;
    s16 lineCountBase, lineCountRange, lineYawBase, linePitchBase, lineYawRange, linePitchRange;
    f32 lineStartSpeedBase, lineStartSpeedRange, lineEndSpeedBase, lineEndSpeedRange;
    u8 lineStartRed, lineStartGreen, lineStartBlue, lineStartAlpha, lineEndRed;
    u8 lineEndGreen, lineEndBlue, lineEndAlpha, lineFlags;
    u8 unk_31;
    s16 lineLifeBase, lineLifeRange;
    u16 lineModes;
    f32 lineWidthBase, lineWidthRange;
    u8 lineAlphaBase, lineAlphaRange;
    s16 lineFadeStart, lineFadeRate;
    u8 lineKind, spriteTexture;
    u16 spriteModes;
    u8 unk_4A[2];
    s32 geometrySet, geometryClear;
    s16 spriteTimer;
    u8 unk_56[2];
    s32 frame, frameSpeed;
    u8 spriteRed, spriteGreen, spriteBlue, spriteColorAlpha, spriteRed2;
    u8 spriteGreen2, spriteBlue2, spriteAlpha, spriteIntensity;
    u8 unk_69[3];
    SparkSpriteSize spriteSize;
    s16 spriteFadeTime, spriteFadeRate, unk_78;
    u8 unk_7A[2];
    f32 unk_7C;
    s32 spriteFlags;
    u8 unk_84, unk_85;
    s8 updateCallback, expiredCallback;
    u8 spriteKind, unk_89, unk_8A, unk_8B, unk_8C;
} SparkingWallBurst;

typedef struct {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 startSpeedBase, startSpeedRange, endSpeedBase, endSpeedRange;
    u8 startRed, startGreen, startBlue, startAlpha, endRed;
    u8 endGreen, endBlue, endAlpha, flags;
    u8 unk_31;
    s16 lifeBase, lifeRange;
    u16 modes;
    f32 widthBase, widthRange;
    u8 alphaBase, alphaRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} SparkingWallLines;

typedef struct {
    s32 geometrySet, geometryClear;
    u16 modes;
    s16 timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha, red2;
    u8 green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, unk_22;
    f32 unk_24;
    SparkSpriteSize size;
    Vec3f position;
    u8 unk_3C[0xC];
    f32 velocityX, velocityY, velocityZ, gravity;
    s32 flags;
    u8 unk_5C[4];
    u8 unk_60, unk_61;
    s8 updateCallback, expiredCallback;
    u8 unk_64[0xC];
} SparkingWallSprite;

void line_effect_emit(void *, u8);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void sparking_wall_emit_burst(SparkingWallBurst *source, u8 eventKey) {
    SparkingWallLines burst;
    SparkingWallSprite sprite;

    burst.countBase = source->lineCountBase;
    burst.countRange = source->lineCountRange;
    burst.position = source->position;
    burst.yawBase = source->lineYawBase;
    burst.yawRange = source->lineYawRange;
    burst.pitchBase = source->linePitchBase;
    burst.pitchRange = source->linePitchRange;
    burst.startSpeedBase = source->lineStartSpeedBase;
    burst.startSpeedRange = source->lineStartSpeedRange;
    burst.endSpeedBase = source->lineEndSpeedBase;
    burst.endSpeedRange = source->lineEndSpeedRange;
    burst.startRed = source->lineStartRed;
    burst.startGreen = source->lineStartGreen;
    burst.startBlue = source->lineStartBlue;
    burst.startAlpha = source->lineStartAlpha;
    burst.endRed = source->lineEndRed;
    burst.endGreen = source->lineEndGreen;
    burst.endBlue = source->lineEndBlue;
    burst.endAlpha = source->lineEndAlpha;
    burst.flags = source->lineFlags;
    burst.lifeBase = source->lineLifeBase;
    burst.lifeRange = source->lineLifeRange;
    burst.modes = source->lineModes;
    burst.widthBase = source->lineWidthBase;
    burst.widthRange = source->lineWidthRange;
    burst.alphaBase = source->lineAlphaBase;
    burst.alphaRange = source->lineAlphaRange;
    burst.fadeStart = source->lineFadeStart;
    burst.fadeRate = source->lineFadeRate;
    burst.kind = source->lineKind;
    line_effect_emit(&burst, eventKey);
    sprite.texture = source->spriteTexture;
    sprite.modes = source->spriteModes;
    sprite.geometryClear = source->geometryClear;
    sprite.geometrySet = source->geometrySet;
    sprite.frame = source->frame;
    sprite.frameSpeed = source->frameSpeed;
    sprite.red = source->spriteRed;
    sprite.green = source->spriteGreen;
    sprite.blue = source->spriteBlue;
    sprite.colorAlpha = source->spriteColorAlpha;
    sprite.red2 = source->spriteRed2;
    sprite.green2 = source->spriteGreen2;
    sprite.blue2 = source->spriteBlue2;
    sprite.position = source->position;
    sprite.flags = source->spriteFlags;
    sprite.alpha = source->spriteAlpha;
    sprite.intensity = source->spriteIntensity;
    sprite.updateCallback = source->updateCallback;
    sprite.expiredCallback = source->expiredCallback;
    sprite.fadeTime = source->spriteFadeTime;
    sprite.fadeRate = source->spriteFadeRate;
    sprite.unk_60 = source->unk_84;
    sprite.unk_61 = source->unk_85;
    sprite.unk_22 = source->unk_78;
    sprite.unk_24 = source->unk_7C;
    sprite.timer = source->spriteTimer;
    sprite.size = source->spriteSize;
    sprite.velocityX = 0.0f;
    sprite.velocityY = 0.0f;
    sprite.velocityZ = 0.0f;
    sprite.gravity = 0.0f;
    sprite_effect_create((SpriteEffectParams *)&sprite, source->spriteKind, 0, eventKey, 0);
}
void sparking_wall_create_burst(void *, u8);

/* The payload of the timed effect that places lights at random points. */
typedef struct SparkingWallTimer {
    s16 minimum;
    s16 range;
    s16 left;
} SparkingWallTimer;

void sparking_walls_update(TimedEffect *effect) {
    u32 index;
    u32 row;
    SparkingWallTimer *timers;
    LightSettings light;
    s32 position[3];
    ((SparkingWallTimer *)(effect + 1))->left -= gFrameTicks;
    if (((SparkingWallTimer *)(effect + 1))->left < 0) {
        row = random_u32() % 3U;
        index = random_u32() % 10U;
        if (gSparkingWallPoints[row][index].x != 0.0f && gSparkingWallPoints[row][index].y != 0.0f && gSparkingWallPoints[row][index].z != 0.0f) {
            sparking_wall_create_burst(&gSparkingWallPoints[row][index], effect->eventKey);
            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 11U + 5;
            light.callbackSet = 0;
            position[0] = gSparkingWallPoints[row][index].x;
            position[1] = gSparkingWallPoints[row][index].y;
            position[2] = gSparkingWallPoints[row][index].z;
            light_effect_create(&light, position, random_u32() % 156U + 0x64,
                         0xFF, 0xFF, 0xFF, 0xFF, 0, 0, effect->eventKey, effect->link.group);
        }
        timers = (SparkingWallTimer *)(effect + 1);
        timers->left = timers->minimum + random_u32() % (timers->range + 1);
    }
}
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void sparking_wall_emit_burst(SparkingWallBurst *, u8);

void sparking_wall_create_burst(void *position, u8 eventKey) {
    SparkingWallBurst record;

    memcpy(&record.position, position, 0xC);
    record.lineCountBase = 10;
    record.lineCountRange = 30;
    record.linePitchBase = -63;
    record.lineYawRange = 255;
    record.linePitchRange = 128;
    record.unk_8A = record.lineStartRed = record.spriteRed2 = 255;
    record.unk_8B = record.lineStartGreen = record.spriteGreen2 = 255;
    record.unk_8C = record.lineStartBlue = record.spriteBlue2 = 255;
    record.lineStartAlpha = 255;
    record.lineEndRed = 255;
    record.lineEndGreen = 255;
    record.lineEndBlue = 255;
    record.lineEndAlpha = 255;
    record.lineFlags = 9;
    record.lineYawBase = 0;
    record.lineLifeBase = 5;
    record.lineLifeRange = 10;
    record.lineModes = 0x1601;
    record.lineAlphaBase = 100;
    record.lineAlphaRange = 155;
    record.lineFadeStart = 4;
    record.lineFadeRate = 63;
    record.lineKind = 0;
    record.spriteTexture = 43;
    record.spriteModes = 0x1A01;
    record.geometrySet = 0x200005;
    record.geometryClear = 0;
    record.lineEndSpeedBase = 1.6899999f;
    record.lineEndSpeedRange = 1.6899999f;
    record.lineStartSpeedBase = 6.97f;
    record.lineStartSpeedRange = 3.37f;
    record.lineWidthBase = 2.01f;
    record.lineWidthRange = 3.02f;
    record.spriteTimer = (random_u32() % 3U) + 7;
    record.frame = 0;
    record.frameSpeed = 0;
    record.spriteRed = 255;
    record.spriteGreen = 255;
    record.spriteBlue = 255;
    record.spriteColorAlpha = 255;
    random_u32();
    record.spriteAlpha = 255;
    record.spriteIntensity = 255;
    record.spriteSize.halfWidth = record.spriteSize.halfHeight = (random_fraction() * 150.0f) + 196.0f;
    record.spriteFadeTime = 4;
    record.spriteFadeRate = 63;
    record.unk_78 = 22;
    record.spriteFlags = 0xE01;
    record.unk_7C = 1.25f;
    if (random_u32() & 1) {
        record.spriteFlags |= 0x40;
    }
    if (random_u32() & 1) {
        record.spriteFlags |= 0x80;
    }
    record.unk_84 = 4;
    record.unk_85 = 4;
    record.updateCallback = -1;
    record.expiredCallback = -1;
    record.spriteKind = 1;
    record.unk_89 = 1;
    sparking_wall_emit_burst(&record, eventKey);
}
void line_effect_release_slots(u8 *line) {
    effect_release_slots(line + 0x88, line);
}

void line_effect_free_later(void *line) {
    line_effect_release_slots(line);
    effect_free_later(line);
}

void line_effect_free(void *line) {
    line_effect_release_slots(line);
    effect_free(line);
}

/*
 * This unit's complete .data section, one display list at
 * 0x8008AD40-0x8008AD58 plus end-of-object padding to 0x8008AD60. Native code
 * does not reference it; the records at 0x8008BD94 and 0x8008C580, which carry
 * this unit's callbacks, point at it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gLineEffectSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};

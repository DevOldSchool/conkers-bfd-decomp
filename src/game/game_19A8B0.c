#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_19A8B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

/* Colour fade of a sprite effect in particle_sprite_update_color_ramp, two ramps of thresholds that each end at 0, with a colour per threshold. Then the start and end offsets, and a random mask for the end z, of six emitters on a model joint (particle_emitter_update).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gParticleSpriteColorThresholds[11] = { 255, 40, 35, 30, 25, 20, 15, 0, 255, 40, 0 };
const u8 gParticleSpriteColorKeys[11][3] = {
    { 255, 255, 0 },
    { 255, 255, 0 },
    { 255, 128, 0 },
    { 255, 128, 0 },
    { 255, 0, 0 },
    { 255, 0, 0 },
    { 192, 0, 0 },
    { 128, 0, 0 },
    { 90, 90, 90 },
    { 90, 90, 90 },
    { 0, 0, 0 },
};
const s16 gParticleEmitterJointOffsets[6][7] = {
    { 0, 0, 34, 0, 0, 96, 0 },
    { 0, 0, 190, 0, 0, 0, 0 },
    { 0, 10, 20, 0, 10, 120, 0 },
    { 0, 0, -20, 0, 0, -128, 0 },
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 50, -30, 0, -260, 390, 127 },
};

void particle_emitter_create(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);

void particle_sprite_create(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8,
                            u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17,
                            u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, s16 arg23, s16 arg24, u8 arg25,
                            s16 arg26, s32 arg27, s32 arg28, u8 arg29, s32 arg30);

s32 guRandom();

void particle_emitter_advance_cooldowns(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 4; i++) {
        if (gParticleEmitterElapsedSteps[i] < 0xFF) {
            v = gParticleEmitterElapsedSteps[i] + gFrameSteps;
            if (v >= 0x100) {
                v = 0xFF;
            }
            gParticleEmitterElapsedSteps[i] = v;
        }
    }
}

TriggerVolume *trigger_volume_create_following(s32, s32, s32, s32, s32, s32, s32, s16 *, s16 *);

void particle_sprite_create(s16 x, s16 y, s16 z, u8 textureIndex, u8 frame, u8 red, u8 green, u8 blue, u8 alpha,
                            u8 envRed, u8 envGreen, u8 envBlue, u8 updateIndex, u8 velocityXHigh, u8 velocityXLow,
                            u8 velocityZHigh, u8 velocityZLow, u8 xFraction, u8 zFraction, u8 sizeHigh, u8 sizeLow,
                            u8 arg21, u8 arg22, s16 scaleX, s16 scaleY, u8 active, s16 velocityY, s32 alternate,
                            s32 action, u8 arg29, s32 group) {
    ParticleSprite *result;
    s32 kind;

    kind = alternate ? 0x67 : 0x12;
    result = effect_create(kind, group, 0x34, 0, arg29, 1);
    if (result != 0) {
        result->x = x;
        result->y = y;
        result->z = z;
        result->imageAndColor[0] = textureIndex;
        result->imageAndColor[1] = frame;
        result->imageAndColor[2] = red;
        result->imageAndColor[3] = green;
        result->imageAndColor[4] = blue;
        result->alpha = alpha;
        result->environmentRgb[0] = envRed;
        result->environmentRgb[1] = envGreen;
        result->environmentRgb[2] = envBlue;
        result->kind = updateIndex;
        result->scaleX = scaleX;
        result->scaleY = scaleY;
        result->active = active;
        result->velocityY = velocityY;
        result->yFraction = 0;
        result->velocityXHigh = velocityXHigh;
        result->velocityXLow = velocityXLow;
        result->velocityZHigh = velocityZHigh;
        result->velocityZLow = velocityZLow;
        result->xFraction = xFraction;
        result->zFraction = zFraction;
        result->sizeHigh = sizeHigh;
        result->sizeLow = sizeLow;
        result->unk_2E = arg21;
        result->unk_2F = arg22;
        if (action != 0) {
            result->link = trigger_volume_create_following(-1, 0, action, 0x14, 0x14, 0x14, 0, &result->x, &result->scaleX);
            return;
        }
        result->link = 0;
    }
}


void particle_sprite_update(ParticleSprite *sprite) {
    s32 value;
    TriggerVolume *link;

    value = sprite->active;
    if (value != 0) {
        value -= gFrameTicks;
        if (value < 0) {
            value = 0;
        }
        sprite->active = value;
    }
    if (gParticleSpriteUpdates[sprite->kind](sprite) == 1) {
        link = sprite->link;
        if (link != 0) {
            link->timer = 0;
        }
        effect_destroy(sprite);
        return;
    }
    value = sprite->y;
    value <<= 8;
    value += sprite->yFraction;
    value += sprite->velocityY * gFrameTicks;
    sprite->y = value >> 8;
    value = (u8)value;
    sprite->yFraction = value;
}
typedef struct ParticleSpriteCommand {
    u32 word0;
    u32 word1;
} ParticleSpriteCommand;

typedef struct ParticleSpriteDrawParams {
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 padB[2];
    u8 flags;
    u8 unk_E[2];
    s32 unk_10;
} ParticleSpriteDrawParams;

s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void *render_set_other_mode(void *, s32, s32, u8 *);
void *sprite_draw_projected(void *, ParticleSpriteDrawParams *);

ParticleSpriteCommand *particle_sprite_draw(ParticleSpriteCommand *gdl, ParticleSprite *particle, s32 view) {
    ParticleSpriteDrawParams sprite;
    TextureSource *resources[2];
    s32 sync;
    s32 frame;
    TextureSource *resource;
    s32 mode;
    s32 red;
    s32 green;
    s32 blue;
    s32 renderFlags;
    u32 image;

    sync = 0;
    gSpriteSkipPrimColor = 0;
    resource = gEffectTextureSources[particle->imageAndColor[0]];
    resources[0] = resource;
    frame = particle->imageAndColor[1];
    // RULE-EXCEPTION: dead image lookup (ruling of 2026-12-26): nothing reads image, so the compiler deletes the
    // lookup. decal_draw in game_19F150.c runs the same lookup before it draws, to compare the image with the last one
    // drawn. Without it frame loses $t0 (0x1516D77C lbu $t0,0x1B($s0)) and the stack frame is 0x90 instead of 0x98
    // (score 854).
    image = resource->image.id;
    if (image >= 0x10000000U) {
        image = resource->image.table[frame];
    }
    gdl = (ParticleSpriteCommand *)render_load_texture((s32)gdl, (s32)resources[0], frame << 8,
        2, 0x100, 0x100, 0, 6, (s32)&sprite, (u8 *)&sync, 3);
    mode = resources[0]->format == 5 ? 2 : 1;
    if (mode != gEffectBlendMode) {
        if (sync == 0) {
            { ParticleSpriteCommand *command = gdl++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
            sync = 1;
        }
        gEffectBlendMode = mode;
        if (mode == 1) {
            renderFlags = 0;
            { ParticleSpriteCommand *command = gdl++; command->word0 = 0xFC30B261; command->word1 = 0x5566FF7F; }
        } else {
            renderFlags = 0x100000;
            { ParticleSpriteCommand *command = gdl++; command->word0 = 0xFC30B5FF; command->word1 = 0x5FFEFE38; }
        }
    }
    gdl = render_set_other_mode(gdl, renderFlags | gTextureLutMode | 0x2000 | 0xC00, 0x5049DC, (u8 *)&sync);
    sprite.x = particle->x;
    sprite.y = particle->y;
    sprite.z = particle->z;
    sprite.scaleX = particle->scaleX;
    sprite.scaleY = particle->scaleY;
    sprite.alpha = particle->alpha;
    sprite.flags = 0;
    gSpritePrimRed = particle->imageAndColor[2];
    gSpritePrimGreen = particle->imageAndColor[3];
    gSpritePrimBlue = particle->imageAndColor[4];
    red = particle->environmentRgb[0];
    green = particle->environmentRgb[1];
    blue = particle->environmentRgb[2];
    if (red != gRenderEnvRed || green != gRenderEnvGreen || blue != gRenderEnvBlue) {
        gRenderEnvRed = red;
        gRenderEnvGreen = green;
        gRenderEnvBlue = blue;
        if (sync == 0) {
            { ParticleSpriteCommand *command = gdl++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
        }
        { ParticleSpriteCommand *command = gdl++; command->word0 = 0xFB000000; command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(0, 0, 8); }
    }
    return sprite_draw_projected(gdl, &sprite);
}

// arg41 is a u8: lbu 0xC7($sp) + slti 4 at 0x1516DB40 and sb 3 to its home at 0x1516DB54; particle_emitter_create_impact_pair stores it as its own li 1 at 0x1516FF30.
void particle_emitter_create(s16 x, s16 y, s16 z, s32 textureIndex, s32 frame, s32 red, s32 green, s32 blue,
                             s32 alpha, s32 envRed, s32 envGreen, s32 envBlue, s32 updateIndex, s32 arg13,
                             s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21,
                             s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 scaleX, s32 scaleY,
                             s32 scaleTargetX, s32 scaleTargetY, s32 lifetime, s32 arg32, s32 arg33, s32 actorIndex,
                             s32 arg35, s32 angle, s32 spread, s32 flags, s32 interval, s32 probability,
                             u8 burstSize, s32 arg42, s32 arg43, s32 alternate, s32 arg45, s32 arg46, u8 arg47,
                             s32 group) {
    s32 type;
    u16 timer;
    ParticleSpriteEmitter *emitter;

    if (alternate != 0) {
        type = 0x66;
    } else {
        type = 0x11;
    }
    emitter = effect_create(type, group, 0x4C, 0, (u8) (s32) arg47, 1U);
    if (emitter != 0) {
        emitter->x = x;
        emitter->y = y;
        emitter->z = z;
        emitter->scaleX = ((s16 *)&scaleX)[1];
        emitter->scaleY = ((s16 *)&scaleY)[1];
        emitter->scaleTargetX = ((s16 *)&scaleTargetX)[1];
        emitter->scaleTargetY = ((s16 *)&scaleTargetY)[1];
        emitter->data[0x0] = ((u8 *)&textureIndex)[3];
        emitter->data[0x1] = ((u8 *)&frame)[3];
        emitter->data[0x2] = ((u8 *)&red)[3];
        emitter->data[0x3] = ((u8 *)&green)[3];
        emitter->data[0x4] = ((u8 *)&blue)[3];
        emitter->data[0x6] = ((u8 *)&envRed)[3];
        emitter->data[0x7] = ((u8 *)&envGreen)[3];
        emitter->data[0x8] = ((u8 *)&envBlue)[3];
        emitter->data[0x5] = ((u8 *)&alpha)[3];
        emitter->data[0x9] = ((u8 *)&updateIndex)[3];
        emitter->data[0xA] = ((u8 *)&arg13)[3];
        emitter->data[0xB] = ((u8 *)&arg14)[3];
        emitter->data[0xC] = ((u8 *)&arg15)[3];
        emitter->data[0xD] = ((u8 *)&arg16)[3];
        emitter->data[0xE] = ((u8 *)&arg17)[3];
        emitter->data[0xF] = ((u8 *)&arg18)[3];
        emitter->data[0x10] = ((u8 *)&arg19)[3];
        emitter->data[0x11] = ((u8 *)&arg20)[3];
        emitter->data[0x12] = ((u8 *)&arg21)[3];
        emitter->data[0x13] = ((u8 *)&arg22)[3];
        emitter->data[0x14] = ((u8 *)&arg23)[3];
        emitter->data[0x15] = ((u8 *)&arg24)[3];
        emitter->data[0x16] = ((u8 *)&arg25)[3];
        timer = ((u16 *)&lifetime)[1];
        emitter->data[0x17] = ((u8 *)&arg26)[3];
        emitter->timer = timer;
        emitter->data[0x18] = timer;
        emitter->data[0x19] = ((u8 *)&arg32)[3];
        emitter->data[0x1A] = ((u8 *)&arg33)[3];
        emitter->data[0x1B] = ((u8 *)&actorIndex)[3];
        emitter->data[0x1C] = ((u8 *)&arg35)[3];
        emitter->angle = ((s16 *)&angle)[1];
        emitter->spread = ((u16 *)&spread)[1];
        emitter->flags = ((u16 *)&flags)[1];
        emitter->data[0x1D] = ((u8 *)&interval)[3];
        emitter->data[0x1E] = 0;
        emitter->data[0x1F] = ((u8 *)&probability)[3];
        if ((alternate != 0) && (burstSize >= 4)) {
            burstSize = 3;
        }
        emitter->data[0x20] = burstSize;
        emitter->data[0x21] = ((u8 *)&arg42)[3];
        emitter->data[0x22] = ((u8 *)&arg43)[3];
        emitter->data[0x23] = ((u8 *)&arg45)[3];
        emitter->data[0x24] = ((u8 *)&arg46)[3];
    }
}

typedef union ParticleSpriteVelocity {
    s32 word;
    u8 bytes[4];
} ParticleSpriteVelocity;

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void particle_emitter_random_direction(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3);

void particle_emitter_update(void *effect) {
    ParticleSpriteEmitter *emitter;
    s32 i;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x17C that no instruction touches; without this local the frame is 0x180 not 0x188 (score 474)
    s32 offset;
    s32 velocityY;
    f32 distance;
    ParticleSpriteVelocity velocity;
    s32 velocityXHigh;
    s32 velocityXLow;
    s32 velocityZHigh;
    s32 velocityZLow;
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x150 that no instruction touches; without this local the frame keeps 0x188 only by alignment and the homes below shift (score 275)
    f32 headingCos;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x14C that no instruction touches; without this local the frame keeps 0x188 only by alignment and the homes below shift (score 275)
    f32 headingSin;
    f32 sine;
    // RULE-EXCEPTION: reuse, magnitude holds the flag-8 speed scale and the random radius of the 0x19/0x1A offsets in one saved float register; a separate speed local drops a saved float register (frame 0x188 -> 0x180) and scores 1752
    f32 magnitude;
    f32 cosine;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 dx;
    f32 dy;
    f32 dz;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha2;
    u8 red1;
    u8 green1;
    u8 blue1;
    u8 red0;
    u8 green0;
    u8 blue0;
    u32 random;
    u8 heading;
    u8 angle;
    u8 chance;
    s32 threshold;
    s32 timer;
    s32 alternate;
    s32 counter;

    emitter = effect;
    if (emitter->type == 0x11) {
        alternate = 0;
    } else {
        alternate = 1;
    }
    counter = emitter->data[0x1E];
    counter -= gFrameTicks;
    while (counter < 0) {
        if (emitter->data[0x1D] != 0) {
            counter += emitter->data[0x1D];
        } else {
            counter = 0;
        }
        for (i = 0; i < emitter->data[0x20]; i++) {
            if (emitter->data[0x1F] != 0) {
                chance = random_u32() & 0xFF;
                if (emitter->flags & 4) {
                    // RULE-EXCEPTION: in-place update, the reference stores the raw count to the home before scaling it (0x1516DC98 sw $v0,0x104($sp); 0x1516DCC0 sw $t9,0x104($sp)); one expression scores 2425
                    threshold = emitter->data[0x1F];
                    threshold = emitter->timer * threshold / emitter->data[0x18];
                } else {
                    threshold = emitter->data[0x1F];
                }
            }
            if (emitter->data[0x1F] == 0 || chance < threshold) {
                if (emitter->data[0x1B] == 0xFF) {
                    if (emitter->flags & 0x10) {
                        s16 *shortPosition = (s16 *)((u16)emitter->y | (emitter->x << 16));

                        x = shortPosition[0];
                        y = shortPosition[1] + emitter->z;
                        z = shortPosition[2];
                    } else if (emitter->flags & 0x20) {
                        f32 *floatPosition = (f32 *)((u16)emitter->y | (emitter->x << 16));

                        x = floatPosition[0];
                        y = floatPosition[1] + emitter->z;
                        z = floatPosition[2];
                    } else {
                        x = emitter->x;
                        y = emitter->y;
                        z = emitter->z;
                    }
                } else {
                    if (gActors[emitter->data[0x1B]].jointMatrices == NULL) {
                        continue;
                    }
                    startX = gParticleEmitterJointOffsets[emitter->x][0];
                    startY = gParticleEmitterJointOffsets[emitter->x][1];
                    startZ = gParticleEmitterJointOffsets[emitter->x][2];
                    endX = gParticleEmitterJointOffsets[emitter->x][3];
                    endY = gParticleEmitterJointOffsets[emitter->x][4];
                    endZ = gParticleEmitterJointOffsets[emitter->x][5];
                    if (gParticleEmitterJointOffsets[emitter->x][6] != 0) {
                        endZ += random_u32() & gParticleEmitterJointOffsets[emitter->x][6];
                    }
                    matrix_transform_point(gActors[emitter->data[0x1B]].jointMatrices[emitter->data[0x23]], startX, startY, startZ, &startX, &startY, &startZ);
                    matrix_transform_point(gActors[emitter->data[0x1B]].jointMatrices[emitter->data[0x23]], endX, endY, endZ, &endX, &endY, &endZ);
                    dx = (endX - startX) * 8.0f;
                    dy = (endY - startY) * 8.0f;
                    dz = (endZ - startZ) * 8.0f;
                    velocityY = dy;
                    heading = 0x40 - gActors[emitter->data[0x1B]].moveAngle;
                    headingCos = math_sin_byte(heading);
                    dx -= gActors[emitter->data[0x1B]].xz_velocity * headingCos * 64.0f;
                    headingSin = math_cos_byte(heading);
                    dz -= gActors[emitter->data[0x1B]].xz_velocity * headingSin * 64.0f;
                    velocity.word = dx;
                    velocityXHigh = velocity.bytes[2];
                    velocityXLow = velocity.bytes[3];
                    velocity.word = dz;
                    velocityZHigh = velocity.bytes[2];
                    velocityZLow = velocity.bytes[3];
                    x = startX;
                    y = startY;
                    z = startZ;
                }
                if (emitter->flags & 8) {
                    particle_emitter_random_direction(emitter->flags, &dx, &dy, &dz);
                    magnitude = emitter->data[0x21] * 16;
                    distance = emitter->data[0x22];
                    // RULE-EXCEPTION: operand order, distance is multiplied first here but second for x/z (0x1516E1B0 mul.s $f10,$f22,$f18; 0x1516E1F4 mul.s $f18,$f0,$f22); dy * distance scores 20
                    y = y + distance * dy;
                    // RULE-EXCEPTION: operand order, dy = magnitude * dy against dx *= magnitude below; dy *= magnitude scores 1225 (0x1516E18C lui $at,0x4F80 moves), magnitude * dx below scores 30 (0x1516E214 mul.s $f0,$f0,$f20)
                    dy = magnitude * dy;
                    velocityY = dy;
                    random_u32();
                    x = x + dx * distance;
                    z = z + dz * distance;
                    dx *= magnitude;
                    dz *= magnitude;
                    velocity.word = dx;
                    velocityXHigh = velocity.bytes[2];
                    velocityXLow = velocity.bytes[3];
                    velocity.word = dz;
                    velocityZHigh = velocity.bytes[2];
                    velocityZLow = velocity.bytes[3];
                }
                if (emitter->data[0x19] != 0) {
                    angle = random_u32();
                    cosine = math_sin_byte(angle);
                    sine = math_cos_byte(angle);
                    magnitude = (u32)(emitter->data[0x19] * (random_u32() & 0xFFFF)) * (1.0f / 65536.0f);
                    x = x + magnitude * cosine;
                    z = z + magnitude * sine;
                }
                if (emitter->data[0x1A] != 0) {
                    angle = random_u32() & 0xFF;
                    cosine = math_sin_byte(angle);
                    magnitude = (u32)(emitter->data[0x1A] * (random_u32() & 0xFFFF)) * (1.0f / 65536.0f);
                    offset = magnitude * cosine;
                    y += offset;
                }
                scaleX = emitter->scaleX;
                scaleY = emitter->scaleY;
                if (emitter->scaleTargetX != 0) {
                    random = random_u32() % emitter->scaleTargetX;
                } else {
                    random = 0;
                }
                if (emitter->flags & 1) {
                    scaleX += random;
                    scaleY += random;
                } else {
                    scaleX += random;
                    if (emitter->scaleTargetY != 0) {
                        scaleY += random_u32() % emitter->scaleTargetY;
                    }
                }
                if (!(emitter->flags & 8) && !(emitter->flags & 0x80)) {
                    velocityY = emitter->angle;
                    if (emitter->spread != 0) {
                        velocityY += random_u32() % emitter->spread;
                    }
                    velocityXHigh = emitter->data[0xA];
                    if (emitter->data[0x14] != 0) {
                        velocityXHigh += random_u32() % emitter->data[0x14];
                        if (velocityXHigh >= 0x100) {
                            velocityXHigh = 0xFF;
                        }
                    }
                    velocityXLow = emitter->data[0xB];
                    if (emitter->data[0x15] != 0) {
                        velocityXLow += random_u32() % emitter->data[0x15];
                        if (velocityXLow >= 0x100) {
                            velocityXLow = 0xFF;
                        }
                    }
                    velocityZHigh = emitter->data[0xC];
                    if (emitter->data[0x16] != 0) {
                        velocityZHigh += random_u32() % emitter->data[0x16];
                        if (velocityZHigh >= 0x100) {
                            velocityZHigh = 0xFF;
                        }
                    }
                    velocityZLow = emitter->data[0xD];
                    if (emitter->data[0x17] != 0) {
                        velocityZLow += random_u32() % emitter->data[0x17];
                        if (velocityZLow >= 0x100) {
                            velocityZLow = 0xFF;
                        }
                    }
                }
                // RULE-EXCEPTION: once-used copies, the reference preloads the ten colour bytes into v0,v1,t0-t5,ra,s1 before the argument stores (0x1516E5C8-0x1516E5EC lbu); passing the fields directly scores 28753
                red2 = emitter->data[0xE];
                green2 = emitter->data[0xF];
                blue2 = emitter->data[0x10];
                alpha2 = emitter->data[0x11];
                red1 = emitter->data[6];
                green1 = emitter->data[7];
                blue1 = emitter->data[8];
                red0 = emitter->data[2];
                green0 = emitter->data[3];
                blue0 = emitter->data[4];
                particle_sprite_create(x, y, z, emitter->data[0], emitter->data[1], red0, green0, blue0,
                    emitter->data[5], red1, green1, blue1, emitter->data[9],
                    velocityXHigh, velocityXLow, velocityZHigh, velocityZLow, red2, green2,
                    blue2, alpha2, emitter->data[0x12], emitter->data[0x13], scaleX, scaleY,
                    emitter->data[0x1C], velocityY, alternate, emitter->data[0x24], emitter->unk_C, emitter->owner);
            }
        }
    }
    emitter->data[0x1E] = counter;
    timer = emitter->timer;
    if (timer != 0xFFFF) {
        timer -= gFrameTicks;
        if (timer > 0) {
            emitter->timer = timer;
            return;
        }
        effect_destroy(emitter);
    }
}
void particle_emitter_create_at_track_position(u32 position, s32 duration, s32 textureIndex, u8 arg3, s32 group) {
    particle_emitter_create((s16)(position >> 16), (s16)(position & 0xFFFF), 0, (u8) textureIndex,
        0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0,
        8, 8, 1, 0, 0, 0, 0, 0x155, 0x155, 0x155, 0x155, duration,
        0x1E, 0, 0xFF, 0x28, 0x168, 0x18, 0x21, 4, 0, 1,
        0, 0, 0, 0, 0, arg3, group);
}

s32 particle_sprite_update_color_ramp(ParticleSprite *sprite) {
    s32 value;
    s32 progress;
    s32 index;
    u8 *threshold;
    u8 *color;
    void *cursor;
    f32 amount;
    f32 remaining;

    cursor = sprite;
    value = sprite->alpha;
    if (sprite->active != 0) {
        if (value != 0xFF) {
            value += gFrameTicks << 5;
            if (value >= 0x100) {
                value = 0xFF;
            }
            sprite->alpha = value;
        }
    } else if (value != 0) {
        value -= gFrameTicks * 0x10;
        if (value < 0) {
            value = 0;
        }
        sprite->alpha = value;
    }
    if (sprite->active == 0 && value == 0) {
        return 1;
    }
    value = sprite->scaleX;
    value += gFrameTicks * 0xA;
    sprite->scaleY = value;
    sprite->scaleX = value;
    progress = sprite->active;
    if (sprite->active == 0) {
        progress = sprite->active + (sprite->alpha >> 5);
    } else {
        progress += 8;
    }
    index = (u8)sprite->velocityXHigh;
    if (index < (u8)sprite->velocityXHigh + 8) {
        threshold = gParticleSpriteColorThresholds + index;
        do {
            if (progress >= *threshold) {
                amount = (f32)(progress - *threshold) / (f32)(threshold[-1] - *threshold);
                cursor = gParticleSpriteColorKeys[index];
                color = cursor;
                remaining = 1.0f - amount;
                sprite->imageAndColor[2] = (u32)((f32)(u32)color[0] * remaining + (f32)(u32)color[-3] * amount);
                sprite->imageAndColor[3] = (u32)((f32)(u32)color[1] * remaining + (f32)(u32)color[-2] * amount);
                sprite->imageAndColor[4] = (u32)((f32)(u32)color[2] * remaining + (f32)(u32)color[-1] * amount);
                break;
            }
            index++;
            threshold++;
        } while (index < (u8)((ParticleSprite *)cursor)->velocityXHigh + 8);
    }
    return 0;
}

void particle_sprite_unassigned_noop(void) {
}

s32 particle_sprite_update_scaled_fade(ParticleSprite *sprite) {
    s32 size;
    s32 product;
    s32 var_v1;

    var_v1 = sprite->alpha;
    if (sprite->active != 0) {
        if (var_v1 != 0xFF) {
            var_v1 += gFrameTicks << 7;
            if ((s32) var_v1 >= 0x100) {
                var_v1 = 0xFF;
            }
            sprite->alpha = var_v1;
        }
    } else if (var_v1 != 0) {
        var_v1 -= gFrameTicks * (u8)sprite->velocityXHigh;
        if ((s32) var_v1 < 0) {
            var_v1 = 0;
        }
        sprite->alpha = var_v1;
    }
    if ((sprite->active == 0) && (var_v1 == 0)) {
        return 1;
    }
    size = (sprite->sizeHigh << 8) | sprite->sizeLow;
    product = size * var_v1;
    sprite->scaleY = product >> 7;
    sprite->scaleX = product >> 7;
    return 0;
}

void particle_emitter_create_for_model_58(s32 actorIndex, s32 duration, u8 arg2, s32 group) {
    s32 modelId;

    modelId = (&gFirstActorModelId)[actorIndex * 0x32C];
    if (modelId != 0x3A) {
        return;
    }
    particle_emitter_create(5, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 8,
        0, 0, 0, 0, 0, 0, 0, 0x124, 0x124, 0, 0, duration,
        0, 0, actorIndex, 0xC, 0, 0, 0x81, 2, 0, 1,
        0, 0, 0, 5, 0, arg2, group);
}
void particle_emitter_create_if_ready(s32 actorIndex, s32 interval, u8 arg2, s32 group) {
    if (actorIndex < 4 && gParticleEmitterElapsedSteps[actorIndex] >= interval) {
        gParticleEmitterElapsedSteps[actorIndex] = 0;
        particle_emitter_create(0, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
            0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0x200, 0x200, 0, 0, 0x1E,
            0, 0, actorIndex, 0x14, 0, 0, 0x81, 8, 0, 1,
            0, 0, 0, 0xC, 0, arg2, group);
    }
}
typedef struct ParticleSpriteProfileTable {
    u8 value[11];
} ParticleSpriteProfileTable;

extern ParticleSpriteProfileTable gParticleSpriteVelocityFactors;
extern ParticleSpriteProfileTable gParticleSpriteGrowthRates;
extern ParticleSpriteProfileTable gParticleSpriteAlphaLimits;
extern ParticleSpriteProfileTable gParticleSpriteFadeRates;
void particle_sprite_scale_velocity_xz(s32, s32);

s32 particle_sprite_update_profile(ParticleSprite *sprite) {
    s32 unused[2];
    s32 alpha;
    s32 limit;
    s32 mode;
    ParticleSpriteProfileTable damping;
    ParticleSpriteProfileTable growth;
    ParticleSpriteProfileTable maximum;
    ParticleSpriteProfileTable fade;
    s32 size;

    damping = gParticleSpriteVelocityFactors;
    growth = gParticleSpriteGrowthRates;
    maximum = gParticleSpriteAlphaLimits;
    fade = gParticleSpriteFadeRates;
    mode = sprite->sizeHigh;
    alpha = sprite->alpha;
    if (sprite->active != 0) {
        limit = maximum.value[mode];
        if (alpha != limit) {
            alpha += gFrameTicks * 0x10;
            if (limit < alpha) {
                alpha = limit;
            }
            sprite->alpha = alpha;
        }
    } else if (alpha != 0) {
        alpha -= gFrameTicks * fade.value[mode];
        if (alpha < 0) {
            alpha = 0;
        }
        sprite->alpha = alpha;
    }
    if (sprite->active == 0 && alpha == 0) {
        return 1;
    }
    particle_sprite_advance_xz(sprite);
    size = sprite->scaleX;
    size += gFrameTicks * growth.value[mode];
    sprite->scaleY = size;
    sprite->scaleX = size;
    if (mode == 3) {
        sprite->velocityY = 0x64;
    }
    particle_sprite_scale_velocity_xz((s32)sprite, damping.value[mode]);
    return 0;
}

void particle_emitter_create_ground_single(s32 actorIndex, s32 duration, u8 arg2, s32 group) {
    particle_emitter_create(2, 0, 0, 0x2D, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, duration,
        0xA, 0xA, actorIndex, 0x3C, 0, 0, 0x81, 4, 0, 1,
        0, 0, 0, 4, 2, arg2, group);
}
void particle_emitter_create_ground_pair(s32 actorIndex, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 group) {
    particle_emitter_create(3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 2,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        4, 4, (u8) actorIndex, 0x10, 0, 0, 0x81, 4, 0, 1,
        0, 0, 0, 1, 0, arg4, group);
    particle_emitter_create(3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 3,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, 7,
        4, 4, (u8) actorIndex, arg2, 0, 0, 0x81, 5, 0, 1,
        0, 0, 0, 1, arg3, arg4, group);
}

void particle_emitter_create_with_sound(s32 x, s32 y, s32 z, s32 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7,
                                        s32 arg8, u8 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14,
                                        u8 arg15, s32 group) {
    particle_emitter_create(x, y, z, 0xD, 0, 0x67, 0x17, 0xD,
        0, 0, 0x12, 0, 2, arg4, 0, arg6, 0, 0, 0, arg10,
        0, 0, 0, 0, 0, 0, 0, (s16)((arg7 << 12) / 4096), (s16)((arg7 << 12) / 4096),
        (s16)((arg8 << 12) / 4096), (s16)((arg8 << 12) / 4096), (u16)arg3, arg9,
        0x14, 0xFF, 0x10, (s16)arg5, 0xC8, 1, 0, 0, 1,
        0, 0, 0, 0, 0, arg15, group);
    particle_emitter_create(x, y, z,
        0xD, 0, 0x67, 0x17, 0xD, 0, 0, 0x12, 0, 2,
        arg4, 0, arg6, 0, 0, 0, arg11, 0, 0, 0, 0, 0, 0, 0,
        (s16)((arg7 << 12) / 4096), (s16)((arg7 << 12) / 4096), (s16)((arg8 << 12) / 4096), (s16)((arg8 << 12) / 4096),
        (u16)arg3, arg9, 0x14, 0xFF, 0x10, (s16)arg5,
        0xC8, 1, 6, 0, 1, 0, 0, 0, 0, 0, arg15, group);
    sound_start_dynamic(7, x, y, z,
        0x36B0, 0x3E8, 0x64, &sound_callback_fade_out_runtime, arg3, 0, 0, 0);
}

void particle_sprite_advance_xz(ParticleSprite *sprite) {
    s32 x;
    s32 velocity;
    s32 z;

    x = sprite->x;
    x <<= 8;
    x += sprite->xFraction;
    velocity = sprite->velocityXHigh;
    velocity <<= 8;
    velocity += sprite->velocityXLow;
    x += velocity * gFrameTicks;
    sprite->x = x >> 8;
    x = (u8)x;
    sprite->xFraction = x;
    z = sprite->z;
    z <<= 8;
    z += sprite->zFraction;
    velocity = sprite->velocityZHigh;
    velocity <<= 8;
    velocity += sprite->velocityZLow;
    z += velocity * gFrameTicks;
    sprite->z = z >> 8;
    z = (u8)z;
    sprite->zFraction = z;
}

void particle_sprite_scale_velocity_x(ParticleSprite *sprite, s32 factor) {
    s32 temp_v0;

    temp_v0 = sprite->velocityXHigh;
    temp_v0 <<= 8;
    temp_v0 += sprite->velocityXLow;
    temp_v0 *= factor;
    temp_v0 >>= 8;
    sprite->velocityXHigh = (s8)(temp_v0 >> 8);
    temp_v0 = (u8)temp_v0;
    sprite->velocityXLow = temp_v0;
}
void particle_sprite_scale_velocity_z(ParticleSprite *sprite, s32 factor) {
    s32 temp_v0;

    temp_v0 = sprite->velocityZHigh;
    temp_v0 <<= 8;
    temp_v0 += sprite->velocityZLow;
    temp_v0 *= factor;
    temp_v0 >>= 8;
    sprite->velocityZHigh = (s8)(temp_v0 >> 8);
    temp_v0 = (u8)temp_v0;
    sprite->velocityZLow = temp_v0;
}
void particle_sprite_scale_velocity_xz(s32 sprite, s32 factor) {
    particle_sprite_scale_velocity_x((void *)sprite, factor);
    particle_sprite_scale_velocity_z((void *)sprite, factor);
}
void particle_sprite_scale_velocity(ParticleSprite *sprite, s32 factor) {
    s32 temp_t6;
    s32 velocityY;

    particle_sprite_scale_velocity_xz((s32)sprite, factor);
    temp_t6 = factor;
    velocityY = sprite->velocityY;
    velocityY = (velocityY * temp_t6) >> 8;
    sprite->velocityY = (s16)velocityY;
}
s32 particle_sprite_update_damped(ParticleSprite *sprite) {
    s32 alpha;
    s32 scale;

    alpha = sprite->alpha;
    if (sprite->active != 0) {
        if (alpha != 0xFF) {
            alpha += gFrameTicks * 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            sprite->alpha = alpha;
        }
    } else {
        if (alpha != 0) {
            alpha -= gFrameTicks * 8;
            if (alpha < 0) {
                alpha = 0;
            }
            sprite->alpha = alpha;
        }
        scale = alpha << 9;
        sprite->scaleY = scale >> 8;
        sprite->scaleX = scale >> 8;
    }
    if (sprite->active == 0 && alpha == 0) {
        return 1;
    }
    particle_sprite_advance_xz(sprite);
    particle_sprite_scale_velocity(sprite, 0xF0);
    return 0;
}
void particle_emitter_create_damped_burst(s16 x, s16 y, s16 z, s32 arg3, u8 arg4, s32 group) {
    particle_emitter_create(x, y, z, 0x1B, 0, 0xFF, 0xFF, 0xFF,
        0, 0xFF, 0xFF, 0xFF, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0x400, 0x400, 0, 0, 2,
        0, 0, 0xFF, 0xF, 0, 0, 9, 0, 0xFF, 0xA, 0x5A,
        5, arg3, 0, 0, arg4, group);
}
typedef struct ParticleSpriteColorState {
    u8 pad0[0x14];
    s16 scaleX;
    s16 scaleY;
    u8 pad18[4];
    u8 red, green, blue, alpha;
    u8 pad20[4];
    u8 active;
    u8 pad25;
    u8 fromRed, fromGreen, fromBlue;
    u8 toRed, toGreen, toBlue;
    u8 phase;
    s8 scaleXStep, scaleYStep;
    u8 fadeShift;
} ParticleSpriteColorState;

s32 particle_sprite_update_scale_steps(ParticleSpriteColorState *sprite) {
    s32 value;
    s16 scale;
    s32 color;
    s32 target;

    value = sprite->alpha;
    if (sprite->active != 0) {
        if (value != 0xFF) {
            value += gFrameTicks * 0x10;
            if (value >= 0x100) {
                value = 0xFF;
            }
            sprite->alpha = value;
        }
    } else if (value != 0) {
        value -= gFrameTicks << sprite->fadeShift;
        if (value < 0) {
            value = 0;
        }
        sprite->alpha = value;
    }
    if (sprite->active == 0 && value == 0) {
        return 1;
    }
    value = sprite->scaleXStep;
    value *= gFrameTicks;
    sprite->scaleX += value;
    value = sprite->scaleYStep;
    value *= gFrameTicks;
    scale = sprite->scaleX;
    sprite->scaleY += value;
    if (scale <= 0 || scale <= 0) {
        sprite->scaleY = 0;
        sprite->scaleX = sprite->scaleY;
        return 1;
    }
    value = sprite->phase;
    value += gFrameTicks;
    if (value >= 0x80) {
        value = 0x7F;
    }
    color = sprite->fromRed;
    sprite->phase = value;
    value *= 2;
    target = sprite->toRed;
    sprite->red = (((target - color) * value) >> 8) + color;
    color = sprite->fromGreen;
    target = sprite->toGreen;
    sprite->green = (((target - color) * value) >> 8) + color;
    color = sprite->fromBlue;
    target = sprite->toBlue;
    sprite->blue = (((target - color) * value) >> 8) + color;
    return 0;
}
s32 particle_sprite_update_vertical_acceleration(ParticleSprite *sprite) {
    s32 alpha;
    s32 scale;

    alpha = sprite->alpha;
    if (sprite->active != 0) {
        if (alpha != 0xFF) {
            alpha += gFrameTicks * 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            sprite->alpha = alpha;
        }
    } else {
        if (alpha != 0) {
            alpha -= gFrameTicks * 8;
            if (alpha < 0) {
                alpha = 0;
            }
            sprite->alpha = alpha;
        }
        scale = alpha << 9;
        sprite->scaleY = scale >> 8;
        sprite->scaleX = scale >> 8;
    }
    if (sprite->active == 0 && alpha == 0) {
        return 1;
    }
    particle_sprite_advance_xz(sprite);
    sprite->velocityY += (s8)sprite->sizeHigh;
    return 0;
}

void particle_emitter_create_impact_pair(s32 actorIndex, s32 duration, u8 arg2, s32 group) {
    s32 kind;
    s16 upper;
    s16 lower;
    Actor *actor;
    s32 mode;
    s32 index;
    s32 flags;

    actor = &gActors[actorIndex];
    flags = 0;
    index = 0;
    if (actor->interaction_state == 1) {
        upper = 4;
        lower = 0;
        kind = 0x19;
        mode = 1;
    } else {
        upper = (s32)&actor->x_position >> 16;
        lower = (s32)&actor->x_position & 0xFFFF;
        // RULE-EXCEPTION: reuse, the value stays in $a0 (li a0,255 at 0x1516FEC8, andi s4,a0,0xff at 0x1516FED4); a separate local scores 1039
        actorIndex = 0xFF;
        mode = 0x21;
        // RULE-EXCEPTION: uninitialised read, kind is never stored on this path (lw s2,0xFC(sp) at 0x1516FED0); initialising it scores 272
    }
    do {
        if (index == 1) {
            kind = 0x1B;
            flags = 8;
        }
        particle_emitter_create(upper, lower, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, flags, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0xAA, 0xAA, 0xAA, 0xAA, duration & 0xFFFF, 0x1E, 0,
            actorIndex & 0xFF, 0x1E, 0x168, 0x18, mode & 0xFFFF, 4,
            0, 1, 0, 0, 0, kind, 0, arg2, group);
        index++;
    } while (index != 2);
}

void particle_emitter_random_direction(s32 flags, f32 *outX, f32 *outY, f32 *outZ) {
    s32 mask;
    f32 other;
    f32 sine;
    f32 cosine;
    s32 angle;

    mask = (flags & 0x40) ? 0x3F : 0x7F;
    angle = random_u32() & mask;
    *outY = math_cos_byte(angle);
    cosine = math_sin_byte(angle);
    angle = random_u32() & 0xFF;
    sine = math_cos_byte(angle);
    other = math_sin_byte(angle);
    *outX = cosine * other;
    *outZ = cosine * sine;
}
typedef struct ParticleSquareValues {
    f32 value[3];
} ParticleSquareValues;

typedef struct ParticleSquarePalette {
    u8 value[3][3];
} ParticleSquarePalette;

extern ParticleSquareValues gParticleSquareUnusedValues;
extern ParticleSquareValues gParticleSquareSizeRanges;
extern ParticleSquarePalette gParticleSquareColors;

void particle_sprite_scatter_on_square(f32 (*vertices)[3], f32 arg1, f32 arg2, s32 arg3, f32 scale, s32 paletteIndex,
                   s32 arg6, s32 arg7, u8 arg8, s32 group) {
    s32 i;
    s32 j;
    s32 k;
    f32 (*vertex)[3];
    s32 mx;
    f32 startZ;
    s32 mz;
    s32 baseLife;
    s32 lifeRange;
    s32 sizeBase;
    s32 life;
    s32 size;
    f32 t;
    f32 x;
    u8 mxHi;
    u8 mxLo;
    u8 mzHi;
    u8 mzLo;
    s32 sizeRange;
    f32 *next;
    f32 y;
    f32 z;
    u32 rnd;
    u32 rnd0;
    s32 count;
    // The ROM also copies these three values (0x15170130-0x1517015C) and never reads the copy.
    ParticleSquareValues base = gParticleSquareUnusedValues;
    ParticleSquareValues range = gParticleSquareSizeRanges;
    ParticleSquarePalette colors = gParticleSquareColors;

    baseLife = 731.0f * scale;
    lifeRange = 836.0f * scale;
    sizeBase = 143.0f * scale;
    sizeRange = range.value[paletteIndex] * scale;
    vertex = vertices;
    for (i = 0; i < 4; i++, vertex++) {
        if (i != 3) {
            j = i + 1;
        } else {
            j = 0;
        }
        if (i == 0 || i == 2) {
            count = arg6;
        } else {
            count = arg7;
        }
        next = vertices[j];
        mx = ((((*vertex)[0] + next[0]) * 0.5f) - arg1) * 2.0f;
        mz = ((((*vertex)[2] + next[2]) * 0.5f) - arg2) * 2.0f;
        mxHi = (mx >> 8) & 0xFF;
        mxLo = mx & 0xFF;
        mzHi = (mz >> 8) & 0xFF;
        mzLo = mz & 0xFF;
        for (k = 0; k < count; k++) {
            t = k * (1.0f / (f32)(count - 1));
            x = (*vertex)[0] + (next[0] - (*vertex)[0]) * t;
            y = (*vertex)[1] + (next[1] - (*vertex)[1]) * t;
            startZ = (*vertex)[2];
            z = startZ + (next[2] - startZ) * t;
            // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
            // here, so its wording and position are a guess; the opposite test, or a deleted store guarded by either,
            // gives the same bytes. Without it 0x15170130 addiu $v0,$sp,0x120 writes $v1, i
            // stays in $v0 instead of $a1, and the reload and save of i at 0x15170334 and 0x15170348 disappear
            // (score 6867).
            if (i) {
            }
            rnd0 = random_u32();
            size = (rnd0 & 0x1F) + 0xF;
            rnd = random_u32();
            life = rnd % lifeRange + baseLife;
            rnd0 = random_u32();
            particle_sprite_create((s16)x, (s16)y, (s16)z, 0xD, 0, colors.value[paletteIndex][0],
                                   colors.value[paletteIndex][1],
                colors.value[paletteIndex][2], 0, 0, 0, 0,
                2, mxHi, mxLo, mzHi, mzLo, 0, 0, arg3, 0, 0, 0, (s16)life, (s16)life, size,
                rnd0 % sizeRange + sizeBase, 0, 0, arg8, group);
        }
    }
}

void particle_sprite_create_ground_scatter(s32 originX, s32 originY, s32 originZ, s32 facingAngle, s32 arg4,
                                           u8 arg5, s32 group) {
    f32 x;
    f32 y;
    f32 z;
    u8 angle;
    f32 factor;
    f32 cosine;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 random;

    if (arg4 == 0) {
        facingAngle = gFirstActorFacingAngle;
    }
    random = guRandom() % 50;
    angle = facingAngle;
    x = math_cos_byte(angle);
    cosine = math_sin_byte(angle);
    z = -cosine;
    y = 0.0f;
    factor = math_cos_byte((u8)random);
    x *= factor;
    z *= factor;
    y += y;
    x += x;
    z += z;
    if (arg4 != 0) {
        vx = (s32) (x * 256.0f);
        vz = (s32) (z * 256.0f);
        vy = (s32) (y * 256.0f);
        particle_sprite_create((s16) originX, (s16) originY, (s16) originZ, 0x2A, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0,
                               6, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 1, 0x200, 0x166, 0xFF,
                               vy - 0x32, 0, 0, (u8) (s32) arg5, group);
        return;
    }
    vx = (s32) (x * 256.0f);
    vz = (s32) (z * 256.0f);
    vy = (s32) (y * 256.0f);
    particle_emitter_create((s16) originX, (s16) originY, (s16) originZ, 0x2A, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 6,
                            vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x200, 0x166, 0,
                            0, 0x14, 0, 0, 0xFF, 0xFF, vy - 0x32, 0xC8, 9, 1, 0, 1, 0x32, 0x14, 0, 0, 0,
                            (u8) (s32) arg5, group);
}


s32 particle_sprite_update_random_drag(ParticleSprite *sprite) {
    s32 unused;
    s32 guRandom(void);
    s32 value;
    s32 x;
    s32 z;

    value = sprite->alpha;
    if (sprite->active != 0) {
        if (value == 0) {
            sprite->active = (random_u32() % 25U) + 0xC8;
        }
        if (value != 0xFE) {
            value += (u32)gFrameTicks << 6;
            if (value >= 0xFF) {
                value = 0xFE;
            }
            sprite->alpha = value;
        }
    } else if (value != 0) {
        value -= (u32)gFrameTicks * 0x10;
        if (value < 0) {
            value = 0;
        }
        sprite->alpha = value;
    }
    if (sprite->active == 0 && value == 0) {
        return 1;
    }
    particle_sprite_advance_xz(sprite);
    if (sprite->unk_2F != 0) {
        particle_sprite_scale_velocity_x(sprite, (guRandom() % 32) + 0xE6);
        particle_sprite_scale_velocity_z(sprite, (guRandom() % 32) + 0xE6);
    } else {
        x = sprite->velocityXHigh;
        x *= 256;
        x += sprite->velocityXLow;
        z = sprite->velocityXHigh;
        z *= 256;
        z += sprite->velocityXLow;
        if (x * x + z * z >= 0x7D1) {
            particle_sprite_scale_velocity_x(sprite, (guRandom() % 32) + 0xDC);
            particle_sprite_scale_velocity_z(sprite, (guRandom() % 32) + 0xDC);
        }
    }
    sprite->velocityY = 0;
    return 0;
}


void particle_sprite_scatter_upward(s32 originX, s32 originY, s32 originZ, s32 count, f32 speed, u8 arg5, s32 group) {
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    s16 sx = originX;
    s16 sy = originY;
    s16 sz = originZ;

    for (i = 0; i < count; i++) {
        particle_emitter_random_direction(0x40, &x, &y, &z);
        x *= speed;
        y *= 2.0f * speed;
        z *= speed;
        vx = (s32)x;
        vz = (s32)z;
        vy = (s32)y;
        particle_sprite_create(sx, sy, sz, 0x2F, 0, 0xFF, 0xFF, 0xFF, 0, 0xFF, 0, 0, 7, vx >> 8, vx & 0xFF, vz >> 8,
                               vz & 0xFF, 0, 0, 0, 0, 0, 0, 0x200, 0x200, 0x28, vy, 0, 0, arg5, group);
    }
}

/*
 * This unit's complete .data section, 0x8008CB70-0x8008CC15 plus end-of-object padding to 0x8008CC20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * The two display lists are the start and end lists of this unit's entries in game_1944C0's table.
 * The byte tables and vectors after the callback table are copied whole into the frames of
 * particle_sprite_update_profile and particle_sprite_scatter_on_square, the code IDO emits for local initializers.
 */

Gfx gParticleSpriteSetupDL[] = {
    gsSPDisplayList(gSpriteDrawSetupDL),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0,
                       PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsSPEndDisplayList(),
};

Gfx gParticleSpriteEndDL[] = {
    gsSPDisplayList(gSpriteDrawEndDL),
    gsSPEndDisplayList(),
};
s32 (*gParticleSpriteUpdates[])(ParticleSprite *) = {
    particle_sprite_update_color_ramp,
    particle_sprite_update_scaled_fade,
    particle_sprite_update_profile,
    particle_sprite_update_damped,
    (s32 (*)(ParticleSprite *))particle_sprite_update_scale_steps,
    particle_sprite_update_vertical_acceleration,
    particle_sprite_update_random_drag,
    (s32 (*)(ParticleSprite *))particle_sprite_update_bounce,
    (s32 (*)(ParticleSprite *))particle_sprite_update_alpha_steps,
};
ParticleSpriteProfileTable gParticleSpriteVelocityFactors = { { 250, 250, 235, 235, 250, 250, 220, 210, 210, 220,
    210 } };
ParticleSpriteProfileTable gParticleSpriteGrowthRates = { { 16, 7, 7, 7, 20, 8, 40, 40, 40, 20, 20 } };
ParticleSpriteProfileTable gParticleSpriteAlphaLimits = { { 255, 255, 255, 255, 190, 170, 120, 200, 60, 120, 200 } };
ParticleSpriteProfileTable gParticleSpriteFadeRates = { { 8, 2, 10, 1, 8, 10, 255, 10, 2, 255, 10 } };
ParticleSquareValues gParticleSquareUnusedValues = { { 143.0f, 30.0f, 30.0f } };
ParticleSquareValues gParticleSquareSizeRanges = { { 571.0f, 130.0f, 130.0f } };
ParticleSquarePalette gParticleSquareColors = { { { 134, 106, 60 }, { 200, 190, 180 }, { 255, 210, 128 } } };

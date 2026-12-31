#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/radial_sprites.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

f32 sinf(f32);
f32 cosf(f32);

void radial_sprite_create(s32 textureIndex, s32 mode, s16 x, s16 y, s16 z, s32 arg5, f32 heading, s16 spread,
                   s16 verticalSpeed, s16 verticalRange, s16 baseSpeed, s16 speedRange, s16 startRadius,
                       s16 targetScale, s16 initialScale, u8 key,
                   s32 group) {
    MovingEffectParams packet;
    s32 initialHeight;
    f32 deltaX;
    f32 deltaZ;
    f32 radius;
    s32 initialVelocityY;
    f32 sine;
    f32 cosine;
    f32 angle;
    f32 speed;
    f32 magnitude;
    u8 red;
    u8 green;
    u8 blue;

    initialHeight = y;
    heading += 180.0f;
    heading += (s32)(random_u32() % spread - (spread >> 1));
    angle = heading * 0.017453292f;
    sine = sinf(angle);
    cosine = cosf(angle);
    speed = baseSpeed;
    if (speedRange == 0) {
        speedRange = 1;
    }
    speed += (s32)(random_u32() % speedRange - (speedRange >> 1));
    // RULE-EXCEPTION: once-used copy, magnitude holds its own slot of the reference frame (addiu sp,sp,-144); using speed directly gives frame 0x88 and scores 3981; an unused local in its place restores the frame but scores 3206; `magnitude = speed + (s32)(...)` scores 3194
    magnitude = speed;
    radius = startRadius;
    deltaX = x + radius * sine;
    deltaZ = z + radius * cosine;
    // RULE-EXCEPTION: parameter reuse, the reference stores the new position into the arg homes (sh $t9,0x9A at 0x151B97C8; sh $t4,0xA2 at 0x151B97D4) and reloads them; storing deltaX/deltaZ directly scores 8676
    x = deltaX;
    z = deltaZ;
    y++;
    initialVelocityY = verticalSpeed;
    initialVelocityY += (s32)(random_u32() % verticalRange - (verticalRange >> 1));
    switch (mode) {
        case 2:
            red = 0x68;
            green = 0x38;
            blue = 0x10;
            break;
        // RULE-EXCEPTION: redundant case labels, the reference tests 0, 1, 2 and 3 in turn (0x151B9808, 0x151B9814, 0x151B981C, 0x151B9828); without the labels scores 2075
        case 0:
        case 1:
        case 3:
        default:
            red = green = blue = 0xFF;
            break;
    }
    packet.source = gEffectTextureSources[textureIndex];
    packet.unk_04 = (targetScale << 16) | (initialHeight & 0xFFFF);
    packet.unk_08 = mode;
    packet.frame = 0;
    packet.step = 0x100;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.vx = magnitude * sine;
    packet.vz = magnitude * cosine;
    packet.unk_1A = initialScale;
    packet.callback = 0;
    packet.vy = initialVelocityY;
    packet.gravity = -0xA0;
    packet.scaleX = initialScale;
    packet.scaleY = initialScale;
    packet.lifetime = 0x190;
    packet.fade = 0;
    packet.unk_2B = random_u32();
    packet.red = red;
    packet.green = green;
    packet.blue = blue;
    packet.alpha = 0xFF;
    packet.flags = 0;
    moving_effect_create(&packet, 0, 0, -1, key, group);
}

typedef struct RadialSprite {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 key;
    u8 unk_D[7];
    s32 scaleAndHeight;
    s32 mode;
    u8 unk_1C[4];
    s16 x, y, z;
    u8 unk_26[4];
    s16 decay;
    u8 unk_2C[4];
    s16 verticalSpeed;
    u8 unk_32[2];
    s16 scaleX, scaleY, lifetime;
    u8 unk_3A;
    u8 phase;
    u8 unk_3C[3];
    u8 alpha;
} RadialSprite;

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void decal_create(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);

void radial_sprite_update(RadialSprite *sprite) {
    s32 target;
    s32 value;
    s32 diff;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x60 that no instruction touches; without this local the frame is 0x68 not 0x70 (score 50); other named call-result locals also score 0
    s32 chance;
    f32 decay;
    s16 height;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x54 that no instruction touches; without this local the frame is 0x68 not 0x70 (score 74); other named call-result locals also score 0
    s32 rnd;
    s32 mode;
    u8 phase;
    s32 scale;

    mode = sprite->mode;
    if (mode == 1) {
        // RULE-EXCEPTION: in-place update, the reference loads the phase byte into the variable's register (lbu $a0,0x3B($s0) at 0x151B9990) before adding; `phase = sprite->phase + ...` scores 350
        phase = sprite->phase;
        phase += gFrameTicks * 4 + gFrameTicks * 2;
        sprite->phase = phase;
        sprite->decay = sprite->decay * 0.99f;
        decay = sprite->decay;
        sprite->scaleX = (math_sin_byte(phase) + 3.0f) * decay * 0.33333334f;
        sprite->scaleY = (math_cos_byte(phase) + 3.0f) * decay * 0.33333334f;
    } else {
        scale = sprite->scaleX;
        target = sprite->scaleAndHeight >> 16;
        if (target != scale) {
            value = scale - gFrameTicks * 4;
            if (value < target) {
                value = target;
            }
            sprite->scaleY = value;
            sprite->scaleX = value;
        }
    }
    // RULE-EXCEPTION: value-neutral mask, the reference copies the word before narrowing it (move $a0,$v1 at 0x151B9AAC); `height = sprite->scaleAndHeight` scores 420
    height = (s16)(sprite->scaleAndHeight & 0xFFFF);
    // RULE-EXCEPTION: reuse, value holds the height limit (lh $v0,0x22($s0) at 0x151B9A7C/0x151B9AA8 loads into the clamp's register); reading sprite->y directly scores 95, a separate y local 95
    value = sprite->y;
    if (height >= value) {
        sprite->lifetime = 0;
        if (mode == 0) {
            rnd = random_u32() & 0xFF;
            if (rnd < 0x40) {
                decal_create((f32)sprite->x, (f32)height, (f32)sprite->z,
                    0xA, 0, 0x13, 0.0f, 0, 0x32, 0xF, 0x100, 0,
                    sprite->key, sprite->group);
            }
            chance = random_u32() & 0xFF;
            if (chance < 0xF) {
                random_u32();
                sound_play(0x70, 0x1388, 0, 0, 0, sprite->x, height, sprite->z, 0x1F4, 0x7D0);
            }
        }
    } else {
        diff = value - height;
        if (sprite->verticalSpeed < 0 && diff < 0x40) {
            sprite->alpha = diff * 4;
        }
    }
}

/* Type 7, made by radial_sprite_emitter_create: starts `count` packets of radial_sprite_create every frame, and four more
 * with 1.5 times the verticalSpeed and twice its range. */
typedef struct RadialSpriteEmitter {
    EffectLink link;
    u8 key;
    u8 unk_0D[3];
    f32 *position;          // x, y and z; NULL to use the three below
    u8 textureIndex;            // the first argument of radial_sprite_create
    u8 mode;                // the second
    s16 x, y, z;
    s16 verticalSpeed, verticalRange;
    s16 speed, speedRange;
    s16 targetScale, scale;
    s16 count;
    s16 lifetime;
} RadialSpriteEmitter;     // size 0x2C

void radial_sprite_emitter_create(s32 textureIndex, s32 mode, s16 x, s16 y, s16 z,
    s16 verticalSpeed, s16 verticalRange, s16 speed, s16 speedRange, s16 targetScale, s16 scale, s16 count,
    s16 lifetime, s32 position, u8 key, s32 group) {
    RadialSpriteEmitter *emitter;

    emitter = effect_create(7, group, 0x2C, 0, (s32)key, 1);
    if (emitter != 0) {
        emitter->textureIndex = textureIndex;
        emitter->mode = mode;
        emitter->x = x;
        emitter->y = y;
        emitter->z = z;
        emitter->verticalSpeed = verticalSpeed;
        emitter->verticalRange = verticalRange;
        emitter->speed = speed;
        emitter->speedRange = speedRange;
        emitter->targetScale = targetScale;
        emitter->scale = scale;
        emitter->count = count;
        emitter->lifetime = lifetime;
        emitter->position = (f32 *)position;
    }
}
void radial_sprite_create(s32, s32, s16, s16, s16, s32, f32, s16, s16, s16, s16, s16, s16, s16, s16, u8, s32);

void radial_sprite_emitter_update(u8 *data) {
    s32 remaining;
    s16 x, y, z;
    const RadialSpriteEmitter *controller;
    s32 i;
    f32 *position;

    position = ((RadialSpriteEmitter *)data)->position;
    controller = (const RadialSpriteEmitter *)data;
    if (position == 0) {
        x = ((RadialSpriteEmitter *)data)->x;
        y = ((RadialSpriteEmitter *)data)->y;
        z = ((RadialSpriteEmitter *)data)->z;
    } else {
        x = (s16)(s32)position[0];
        y = (s16)(s32)position[1];
        z = (s16)(s32)position[2];
    }
    i = 0;
    if (controller->count > 0) {
        do {
            radial_sprite_create(((RadialSpriteEmitter *)data)->textureIndex, ((RadialSpriteEmitter *)data)->mode,
                                 x, y, z, -0x50,
                0.0f, 0x168, ((RadialSpriteEmitter *)data)->verticalSpeed,
                              ((RadialSpriteEmitter *)data)->verticalRange,
                ((RadialSpriteEmitter *)data)->speed, ((RadialSpriteEmitter *)data)->speedRange, 0xF,
                ((RadialSpriteEmitter *)data)->targetScale, ((RadialSpriteEmitter *)data)->scale,
                 ((RadialSpriteEmitter *)data)->key, ((RadialSpriteEmitter *)data)->link.group);
            i++;
        } while (i < controller->count);
        i = 0;
    }
    do {
        radial_sprite_create(((RadialSpriteEmitter *)data)->textureIndex, ((RadialSpriteEmitter *)data)->mode, x, y,
                             z, -0x50,
            0.0f, 0x168, (((RadialSpriteEmitter *)data)->verticalSpeed * 3) / 2,
            ((RadialSpriteEmitter *)data)->verticalRange * 2, ((RadialSpriteEmitter *)data)->speed,
            ((RadialSpriteEmitter *)data)->speedRange, 0xF, ((RadialSpriteEmitter *)data)->targetScale,
            ((RadialSpriteEmitter *)data)->scale, ((RadialSpriteEmitter *)data)->key,
             ((RadialSpriteEmitter *)data)->link.group);
        i++;
    } while (i != 4);
    remaining = controller->lifetime;
    remaining -= gFrameTicks;
    if (remaining < 0) {
        effect_destroy(data);
        return;
    }
    ((RadialSpriteEmitter *)data)->lifetime = remaining;
}

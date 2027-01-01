#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/players/life_pickup_and_lives_display.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct LifePickupModelPrefix {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    Vec3f position;
    f32 velocitySpinGravity[7];
    s32 flags;
    s16 timer;
    s16 modelIndex;
    u8 callbackSet;
    u8 unk_59[3];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 unk_64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 unk_67;
    u8 matrixCallback;
    u8 drawCallback;
    u8 unk_6A;
    u8 unk_6B;
    s32 actor;
    u8 actorKey;
    u8 unk_71;
    s16 fadeTime;
    s16 fadeRate;
} LifePickupModelPrefix;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void *life_pickup_create_model(f32 rotationY, Vec3f *position, s32 maxLights,
                   u8 lightMask, u8 variant, u8 alternate, s32 visibility,
                   u8 eventKey, s32 group) {
    f32 scale;
    ThreeByteIndices callbackSets;
    u8 *object;
    LifePickupModelPrefix spawn;

    callbackSets = gLifePickupModelCallbackSets;
    if (variant >= 3) {
        return 0;
    }
    scale = 0.92300004f;
    {
        s32 flags;
        u8 *transform;
        s32 i;

        spawn.unk_00 = 1.0f;
        spawn.unk_04 = 1.0f;
        spawn.unk_0C = scale;
        spawn.unk_08 = scale;
        spawn.rotationX = 0.0f;
        spawn.rotationY = rotationY;
        spawn.rotationZ = 0.0f;
        spawn.scaleX = 1.0f;
        spawn.scaleY = 1.0f;
        spawn.scaleZ = 1.0f;
        spawn.position = *position;
        spawn.velocitySpinGravity[0] = 0.0f;
        spawn.velocitySpinGravity[1] = 0.0f;
        spawn.velocitySpinGravity[2] = 0.0f;
        spawn.velocitySpinGravity[3] = 0.0f;
        spawn.velocitySpinGravity[4] = 0.0f;
        spawn.velocitySpinGravity[5] = 0.0f;
        spawn.velocitySpinGravity[6] = 0.0f;
        if (alternate != 0) {
            flags = 0x4000;
        } else {
            flags = 0;
        }
        spawn.flags = flags | 0x1D00 | 0x80000 | 0x40000;
        spawn.timer = 0x12C;
        spawn.modelIndex = 0x26;
        spawn.callbackSet = callbackSets.values[variant];
        spawn.visibility = visibility;
        spawn.alpha = 0xFF;
        if (gLevel == LEVEL_W1_DOG_FISH) {
            spawn.updateCallback = 0x18;
        } else {
            spawn.updateCallback = 0;
        }
        spawn.updateCallback2 = 0;
        spawn.groundCallback = 0;
        spawn.unk_64 = 0;
        spawn.wallCallback = 0;
        spawn.expiredCallback = 0;
        spawn.unk_67 = 0;
        spawn.matrixCallback = 2;
        spawn.unk_6A = 0;
        spawn.actor = 0;
        spawn.actorKey = 0;
        spawn.fadeTime = 1;
        spawn.fadeRate = 0xFF;
        object = model_effect_create((ModelEffectParams *)&spawn, maxLights, lightMask, 0, eventKey, group);
        if (object != 0) {
            for (i = 0; i < 2; i++) {
                transform = object + 0x90 + i * 0x40;
                model_effect_build_matrix((s32)transform, object);
            }
        }
    }
    return object;
}
typedef struct {
    s16 countBase, countRange;
    u8 texture, unk_5;
    u16 renderModes;
    s32 geometrySet, geometryClear;
    s16 lifeBase, lifeRange;
    s32 frameSpeedBase, frameSpeedRange;
    u8 red, green, blue, colorAlpha, red2;
    u8 green2, blue2, alphaBase, alphaRange, intensity;
    s16 fadeTime, fadeRate, unk_2A;
    f32 unk_2C, sizeBase, sizeRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s32 spriteFlags;
    u8 updateCallback;
    s8 expiredCallback;
    u8 unk_62, unk_63, spawnKind;
    u8 unk_65[3];
    f32 extra;
} LifePickupSpriteBurst;
void display_list_debris_emit(ParticleBurstConfig *, u8, u8, s32);
void sprite_effect_emit(LifePickupSpriteBurst *, u8, u8, s32);

void life_pickup_emit_burst(f32 *position) {
    ParticleBurstConfig debris;
    LifePickupSpriteBurst sprites;

    debris.countBase = 24;
    debris.countRange = 10;
    debris.position = *(Vec3f *)position;
    debris.angleBase = 0;
    debris.angleRange = 255;
    debris.pitchBase = -50;
    debris.pitchRange = 60;
    debris.speedBase = 13.0f;
    debris.speedRange = 13.0f;
    debris.kind = 3;
    debris.lifeBase = 65;
    debris.lifeRange = 30;
    debris.scaleBase = 0.0626f;
    debris.scaleRange = 0.0581f;
    debris.spin = 10.376f;
    debris.gravityBase = -1.0480001f;
    debris.gravityRange = 0.99500006f;
    debris.damping = 0.942411f;
    display_list_debris_emit(&debris, 1, 255, 1);
    sprites.countBase = 20;
    sprites.countRange = 8;
    sprites.texture = 108;
    sprites.renderModes = 0x5103;
    sprites.geometrySet = 0x200005;
    sprites.lifeBase = 40;
    sprites.lifeRange = 40;
    sprites.colorAlpha = 255;
    sprites.red = 255;
    sprites.geometryClear = 0;
    sprites.frameSpeedBase = 0;
    sprites.frameSpeedRange = 0;
    sprites.green = 145;
    sprites.blue = 6;
    sprites.red2 = 255;
    sprites.green2 = 255;
    sprites.blue2 = 0;
    sprites.alphaBase = 20;
    sprites.alphaRange = 200;
    sprites.intensity = 255;
    sprites.fadeTime = 50;
    sprites.fadeRate = 5;
    sprites.unk_2A = 50;
    sprites.unk_2C = 1.017731f;
    sprites.sizeBase = 175.0f;
    sprites.sizeRange = 160.0f;
    sprites.position = *(Vec3f *)position;
    sprites.yawBase = 0;
    sprites.pitchBase = -51;
    sprites.yawRange = 255;
    sprites.pitchRange = 80;
    sprites.spriteFlags = 0x840E07;
    sprites.updateCallback = 16;
    sprites.expiredCallback = -1;
    sprites.unk_62 = 8;
    sprites.unk_63 = 6;
    sprites.spawnKind = 1;
    sprites.speedBase = 4.0f;
    sprites.speedRange = 13.0f;
    sprites.gravityBase = -0.007f;
    sprites.gravityRange = -0.006f;
    sprites.extra = 0.941177f;
    sprite_effect_emit(&sprites, 255, 255, 1);
}

typedef struct LivesDisplayState {
    AnimatedModelEffect *icon;
    ScreenEffect *digitSprites[2];
    f32 timer;
    f32 amount;
    u8 flags;
} LivesDisplayState;

typedef struct LivesDisplay {
    u8 unk_0[0x28];
    LivesDisplayState animation;
} LivesDisplay;

typedef struct LivesIconParams {
    u8 flags;
    s8 updateCallback;
    u8 updateCallback2, preCallback, postCallback, unk_5;
    s16 timer;
    s32 modelId, animationSet, state, geometrySet, geometryClear;
    s32 presetIndex, combineWord, modeBits1, modeBits2;
    u8 primColorMode, envColorMode, unk_2E[2];
    u8 colors[8];
    u8 unk_38, unk_39[3];
    s32 actor;
    u8 actorKey, attachmentMode, unk_42[2];
    Vec3f position;
    s32 visibility;
    s16 fadeTime, fadeRate;
} LivesIconParams;

typedef struct LivesIconTransform {
    Vec3f angles;
    f32 scaleXZ;
    f32 scaleY;
} LivesIconTransform;

typedef struct LivesIconEffect {
    u8 unk_0[0x120];
    LivesIconTransform placement;
} LivesIconEffect;

s32 player_get_stat(s16, s16);
void bzero(void *, s32);
void *memcpy(void *, const void *, u32);
s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);
f32 sinf(f32);

void lives_display_create(u8 eventKey, s32 group) {
    LivesDisplayState animation;
    s32 count;
    LivesDisplay *object;
    s32 digits[2];
    LivesDisplayState *resources;

    timed_effect_send_event(NULL, 0x57);
    count = player_get_stat(0, 3);
    if (count != 0) {
        count--;
    }
    if (count >= 100) {
        count = 99;
    }
    digits[0] = count / 10;
    digits[1] = count % 10;
    animation.icon = NULL;
    bzero(animation.digitSprites, 8);
    animation.timer = 110.0f;
    animation.amount = sinf(1.9050001f);
    animation.flags = 0;
    object = timer_callback_object_create(300, -1, 0x60, -1, 0, 0x49, 0x18, eventKey, group);
    if (object == NULL) {
        return;
    }
    resources = &object->animation;
    memcpy(resources, &animation, 0x18);
    {
        LivesIconParams model;
        LivesIconTransform placement;

        model.flags = 0xC0;
        model.updateCallback = -1;
        model.updateCallback2 = 5;
        model.preCallback = 3;
        model.timer = 300;
        model.modelId = 0xA3;
        model.animationSet = 8;
        model.state = 0x100000;
        model.geometryClear = 0x60601;
        model.envColorMode = 8;
        model.presetIndex = 1;
        model.combineWord = 0x38;
        model.modeBits1 = 0x80;
        model.unk_38 = 0;
        model.postCallback = 0;
        model.geometrySet = 0x200004;
        model.primColorMode = 0;
        model.modeBits2 = 0x20;
        model.colors[0] = 0xFF;
        model.colors[1] = 0xFF;
        model.colors[2] = 0xFF;
        model.colors[3] = 0xFF;
        model.colors[4] = 0xFF;
        model.colors[5] = 0xFF;
        model.colors[6] = 0xFF;
        model.colors[7] = 0xFF;
        model.actor = 0;
        model.actorKey = 0;
        model.attachmentMode = 1;
        model.fadeTime = 1;
        model.fadeRate = 0xFF;
        model.position.x = 300.0f;
        if (gTimerDisplayEnabled != 0) {
            model.position.y = 32.0f;
        } else {
            model.position.y = 79.0f;
        }
        model.position.z = 0.0f;
        placement.angles = gVectorZero;
        placement.scaleXZ = 0.30100003f;
        placement.scaleY = 0.30100003f;
        resources->icon = (void *)animated_model_effect_create((s32)&model, 0, 1, 0, 0, 0x14, eventKey, group);
        if (resources->icon != NULL) {
            memcpy(&((LivesIconEffect *)resources->icon)->placement, &placement, 0x14);
        }
        {
            u8 i;
            ScreenEffectParams sprite;
            LivesDigitTextures textures;

            textures = gLivesDigitTextures;
            sprite.x = -500.0f;
            if (gTimerDisplayEnabled != 0) {
                sprite.y = -15.0f;
            } else {
                sprite.y = -62.0f;
            }
            sprite.timer = 300;
            sprite.flags = 0x20;
            sprite.fadeTime = 1;
            sprite.fadeRate = 0xFF;
            sprite.env[0] = 0xFF;
            sprite.env[1] = 0xFF;
            sprite.env[2] = 0xFF;
            sprite.env[3] = 0xFF;
            sprite.eventCallback = 0;
            sprite.prim[0] = 0xFF;
            sprite.prim[1] = 0xFF;
            sprite.prim[2] = 0xFF;
            sprite.prim[3] = 0xFF;
            sprite.intensity = 0xFF;
            sprite.renderFlags = 0;
            sprite.geometrySet = 0x200004;
            sprite.geometryClear = 0x9F0601;
            sprite.primMode = 0;
            sprite.envMode = 0;
            sprite.renderMode = 0x19;
            sprite.combineMode = 0x13;
            sprite.renderFlags2 = 0x80;
            sprite.renderFlags3 = 0x20;
            sprite.view = 0;
            sprite.offsetS = 0.0f;
            sprite.offsetT = 0.0f;
            sprite.halfHeight = 16.0f;
            sprite.halfWidth = 16.0f;
            sprite.scaleS = 1.0f;
            sprite.scaleT = 1.0f;
            if (digits[0] == 0) {
                sprite.texture = textures.values[digits[1]];
                resources->digitSprites[0] = screen_effect_create(&sprite, 0, 0, 0, 0, eventKey, group);
                resources->digitSprites[1] = NULL;
                return;
            }
            for (i = 0; i < 2; i++) {
                sprite.texture = textures.values[digits[i]];
                resources->digitSprites[i] = screen_effect_create(&sprite, 0, 0, 0, 0, eventKey, group);
            }
        }
    }
}

s32 fade_get_opacity(s32);
s32 wipe_is_open(s32);

void lives_display_update(TimedEffect *effect) {
    f32 amount;
    LivesDisplayState *animation;

    if (gPauseRequested != 0 || (animation = (LivesDisplayState *)(effect + 1), gPaused != 0)) {
        effect->timer = -1;
        effect->flags |= 1;
        return;
    }
    if (!(animation->flags & 1)) {
        if (gCutsceneState[0] == 1) return;
        if (wipe_is_open(0) == 0) return;
        if (fade_get_opacity(0) != 0 || gLevelStartKind != 0) return;
        animation->flags |= 1;
    }
    if (animation->timer < 20.570002f) {
        amount = sinf(animation->timer * 0.048614483f * 1.9050001f);
    } else if (89.42999f < animation->timer) {
        amount = sinf((110.0f - animation->timer) * 0.048614483f * 1.9050001f);
    } else {
        amount = animation->amount;
    }
    if (animation->icon != NULL) {
        animation->icon->position.x = amount * -85.0f + 150.0f;
        if (gTimerDisplayEnabled != 0) animation->icon->position.y = 32.0f;
        else animation->icon->position.y = 79.0f;
    }
    if (animation->digitSprites[0] != NULL) {
        animation->digitSprites[0]->x = ((amount * -85.0f + 150.0f) / 1.0f + 48.0f) - 12.0f;
        if (gTimerDisplayEnabled != 0) animation->digitSprites[0]->y = -15.0f;
        else animation->digitSprites[0]->y = -62.0f;
    }
    if (animation->digitSprites[1] != NULL) {
        animation->digitSprites[1]->x = ((amount * -85.0f + 150.0f) / 1.0f + 48.0f) + 12.0f;
        if (gTimerDisplayEnabled != 0) animation->digitSprites[1]->y = -15.0f;
        else animation->digitSprites[1]->y = -62.0f;
    }
    animation->timer -= gFrameTimeStep;
    if (animation->timer < 0.0f) {
        effect->timer = -1;
        effect->flags |= 1;
    }
}

typedef struct LivesDisplayParts {
    AnimatedModelEffect *icon;
    ScreenEffect *digitSprites[2];
} LivesDisplayParts;

typedef struct LivesDisplayOwner {
    u8 unk_0[0x28];
    LivesDisplayParts resources;
} LivesDisplayOwner;

void lives_display_destroy_parts(LivesDisplayOwner *effect) {
    u8 i;
    LivesDisplayParts *resources = &effect->resources;

    if (resources->icon != NULL) {
        effect_destroy(resources->icon);
    }
    for (i = 0; i < 2; i++) {
        if (resources->digitSprites[i] != NULL) {
            effect_destroy(resources->digitSprites[i]);
        }
    }
}

void lives_display_free_later(void *effect) {
    lives_display_destroy_parts(effect);
    timed_effect_free_later(effect);
}

/*
 * This unit's complete .data section, 0x8008FBC0-0x8008FBC3 plus end-of-object
 * padding to 0x8008FBD0: the three selector bytes life_pickup_create_model copies whole.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
ThreeByteIndices gLifePickupModelCallbackSets = { { 4, 2, 3 } };

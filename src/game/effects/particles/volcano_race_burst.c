#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/volcano_race_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 */

typedef struct {
    void *owner;
    u8 ownerKey;
    f32 damping;
} VolcanoRaceSmoke;

typedef struct {
    void *owner;
    u8 ownerKey;
    f32 elapsed, duration, scale, brightness, decay;
} VolcanoRaceFlash;

typedef struct VolcanoRaceOwner {
    u8 unk_00[0x3B];
    u8 uniqueId;
} VolcanoRaceOwner;

typedef struct {
    u8 unk_00[0xA8];
    VolcanoRaceFlash payload;
} VolcanoRaceSprite;

f32 random_fraction(void);
void volcano_race_burst_get_position(Actor *, Vec3f *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *memcpy(void *, const void *, u32);

void actor_create_volcano_race_burst(VolcanoRaceOwner *owner, u8 eventKey, s32 group) {
    s32 count;
    SpriteEffectParams smoke;
    VolcanoRaceSmoke smokeMotion;
    VolcanoRaceSprite *smokeSprite;
    SpriteEffectParams flash;
    VolcanoRaceFlash flashFade;
    u32 random1;
    u32 random0;

    count = random_u32() % 11U + 15;
    smokeMotion.owner = owner;
    smokeMotion.ownerKey = owner->uniqueId;
    smokeMotion.damping = 0.871118f;
    smoke.texture = 0x6C;
    smoke.modes = 0x5103;
    smoke.geometrySet = 0x200005;
    smoke.geometryClear = 0;
    smoke.frame = 0;
    smoke.frameSpeed = 0;
    smoke.red2 = 0x14;
    smoke.green2 = 0x14;
    smoke.blue2 = 0x14;
    smoke.colorAlpha = 0xFF;
    smoke.red = 0x4B;
    smoke.green = 0x4B;
    smoke.blue = 0x4B;
    smoke.intensity = 0xFF;
    volcano_race_burst_get_position((Actor *)owner, &smoke.position);
    smoke.fadeTime = 0xF;
    smoke.fadeRate = 0x11;
    smoke.flags = 0x84DE01;
    smoke.primMode = 8;
    smoke.envMode = 6;
    smoke.updateCallback = 0x1E;
    smoke.expiredCallback = -1;
    smoke.drawCallback = -1;
    smoke.callbackSet = 8;
    smoke.visibility = 0;
    smoke.viewMask = 0xFF;
    smoke.offset.x = 0.0f;
    smoke.offset.y = 0.0f;
    smoke.offset.z = 0.0f;
    smoke.resizeRate = 1.062733f;
    do {
        smoke.alpha = random_u32() % 156U + 100;
        smoke.resizeTime = smoke.timer = random_u32() % 14U + 8;
        smoke.halfWidth = smoke.halfHeight = random_fraction() * 207.0f + 238.0f;
        random1 = random_u32();
        random0 = random_u32();
        math_spherical_to_vector((s16)(random1 & 0xFF), (s16)(random0 % 36U - 25),
                      random_fraction() * 30.0f + 25.0f, &smoke.velocity);
        smoke.gravity = random_fraction() * 0;
        smoke.flags &= ~0xC0;
        random1 = (random_u32() & 1) ? 0x80 : 0;
        random0 = (random_u32() & 1) ? 0x40 : 0;
        smoke.flags |= (s32)(random0 | random1);
        smokeSprite = sprite_effect_create_with_ground(&smoke, 1, 0, 0xC, eventKey, group);
        if (smokeSprite != 0) {
            memcpy(&smokeSprite->payload, &smokeMotion, 0xC);
        }
        count--;
    } while (count > 0);
    {
        VolcanoRaceSprite *flashSprite;

        flashFade.owner = owner;
        flashFade.ownerKey = owner->uniqueId;
        flashFade.elapsed = 0.0f;
        flashFade.scale = 2392.16f;
        flashFade.duration = random_fraction() * 3.0f + 9.0f;
        flashFade.brightness = random_fraction() * 80.0f + 100.0f;
        flashFade.decay = flashFade.brightness / (flashFade.duration * flashFade.duration);
        flash.alpha = flashFade.brightness;
        flash.texture = 0x79;
        flash.modes = 0x4403;
        flash.geometrySet = 0x200005;
        flash.geometryClear = 0;
        flash.frame = 0;
        flash.frameSpeed = 0;
        flash.red2 = 0xFF;
        flash.green2 = 0xFF;
        flash.blue2 = 0xDF;
        flash.colorAlpha = 0xFF;
        flash.red = 0xFF;
        flash.green = 0xFF;
        flash.blue = 0xFF;
        flash.intensity = 0xFF;
        volcano_race_burst_get_position((Actor *)owner, &flash.position);
        flash.offset = gVectorZero;
        flash.fadeTime = 1;
        flash.fadeRate = 0xFF;
        flash.resizeTime = 1;
        flash.resizeRate = 1.0f;
        random1 = (random_u32() & 1) ? 0x40 : 0;
        random0 = (random_u32() & 1) ? 0x80 : 0;
        flash.flags = random0 | 0x4C000 | random1;
        flash.primMode = 6;
        flash.envMode = 6;
        flash.updateCallback = 0x1F;
        flash.expiredCallback = -1;
        flash.drawCallback = -1;
        flash.callbackSet = 9;
        flash.visibility = 0;
        flash.viewMask = 0xFF;
        flash.velocity = gVectorZero;
        flash.timer = 0x12C;
        flash.halfHeight = 0.0f;
        flash.halfWidth = 0.0f;
        flash.gravity = 0.0f;
        flashSprite = sprite_effect_create_with_ground(&flash, 1, 0, 0x1C, eventKey, group);
        if (flashSprite != 0) {
            memcpy(&flashSprite->payload, &flashFade, 0x1C);
        }
    }
}

void volcano_race_burst_get_position(Actor *owner, Vec3f *position) {
    position->x = owner->x_position;
    position->y = (owner->y_position + 60.0f);
    position->z = owner->z_position;
}

void vector_damp(void *, f32);

s32 volcano_race_smoke_update(SpriteEffect *sprite, s32 previousPosition) {
    VolcanoRaceSmoke *motion;
    Actor *owner;

    motion = (VolcanoRaceSmoke *)(sprite + 1);
    owner = motion->owner;
    if (owner->interaction_state == 0 || owner->unique_id != motion->ownerKey) {
        return 0;
    }
    volcano_race_burst_get_position(owner, &sprite->position);
    {
        Vec3f previous = sprite->velocity;
        f32 changeX;
        f32 changeY;
        f32 changeZ;

        sprite->velocity.y += sprite->gravity * gFrameTimeStep;
        vector_damp(&sprite->velocity, motion->damping);
        changeX = (sprite->velocity.x - previous.x) * gFrameTimeStepInverse;
        changeY = (sprite->velocity.y - previous.y) * gFrameTimeStepInverse;
        changeZ = (sprite->velocity.z - previous.z) * gFrameTimeStepInverse;
        sprite->offset.x += previous.x * gFrameTimeStep +
            changeX * gFrameTimeStep * gFrameTimeStep * 0.5f;
        sprite->offset.y += previous.y * gFrameTimeStep +
            changeY * gFrameTimeStep * gFrameTimeStep * 0.5f;
        sprite->offset.z += previous.z * gFrameTimeStep +
            changeZ * gFrameTimeStep * gFrameTimeStep * 0.5f;
    }
    return 1;
}

void volcano_race_smoke_event(SpriteEffect *sprite, EffectEvent *event, u8 code) {
    s32 eventCode;
    EffectOwner *owner;

    eventCode = code;
    owner = (EffectOwner *)(sprite + 1);
    if (eventCode == 0x2D) {
        if ((s32)owner->actor == event->subject.address) {
            owner->actor = (struct Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
        } else if ((s32)owner->actor == event->unk_04.address) {
            EffectOwner *swapped = owner;

            swapped->actor = (struct Actor *)event->subject.address;
            swapped->actorKey = event->unk_08;
        }
    } else if (eventCode == 0) {
        s32 subject = event->subject.address;

        if ((subject == (s32)owner->actor) ||
            (event->unk_04.key == owner->actorKey)) {
            effect_destroy(sprite);
        }
    }
}
/* Call context: volcano_race_burst_get_position: unique active project prototype */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 volcano_race_flash_update(SpriteEffect *sprite, s32 previousPosition) {
    Actor *owner;
    VolcanoRaceFlash *fade;

    owner = ((VolcanoRaceFlash *)(sprite + 1))->owner;
    fade = (VolcanoRaceFlash *)(sprite + 1);
    if ((owner->interaction_state == 0) || (owner->unique_id != fade->ownerKey)) {
        return 0;
    }
    volcano_race_burst_get_position(owner, &sprite->position);
    sprite->halfWidth =
        sprite->halfHeight =
        fade->scale * sqrtf(fade->elapsed);
    sprite->alpha = (s8) (u32) (fade->brightness - ((fade->decay * fade->elapsed) * fade->elapsed));
    fade->elapsed = (f32) (fade->elapsed + gFrameTimeStep);
    if (fade->duration < fade->elapsed) {
        return 0;
    }
    return 1;
}
void volcano_race_flash_event(SpriteEffect *sprite, EffectEvent *event, u8 code) {
    s32 eventCode;
    EffectOwner *owner;

    eventCode = code;
    owner = (EffectOwner *)(sprite + 1);
    if (eventCode == 0x2D) {
        if ((s32)owner->actor == event->subject.address) {
            owner->actor = (struct Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
        } else if ((s32)owner->actor == event->unk_04.address) {
            EffectOwner *swapped = owner;

            swapped->actor = (struct Actor *)event->subject.address;
            swapped->actorKey = event->unk_08;
        }
    } else if (eventCode == 0) {
        s32 subject = event->subject.address;

        if ((subject == (s32)owner->actor) ||
            (event->unk_04.key == owner->actorKey)) {
            effect_destroy(sprite);
        }
    }
}

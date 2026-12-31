#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_command.h"

/*
 * Reviewed source unit: src/game/effects/effects_sfx_w1_bee_cavern.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 */

/*
 * The drops of view_drops_update: each starts above the screen at a random place, falls at its own speed and ends when
 * view_drop_update finds it below the screen. A _BASE and a _RANGE give a random value.
 * A _COUNT the number of whole ones.
 */
#define DROP_X_BASE -135.0f
#define DROP_X_RANGE 270.0f
#define DROP_START_Y -120.0f
#define DROP_END_Y 120.0f
#define DROP_HALF_WIDTH_BASE 3.0f
#define DROP_HALF_WIDTH_RANGE 10.0f
#define DROP_HALF_HEIGHT_BASE 9.0f
#define DROP_HALF_HEIGHT_RANGE 17.0f
#define DROP_ALPHA_BASE 100
#define DROP_ALPHA_COUNT 156U
#define DROP_SPEED_BASE 2.513f
#define DROP_SPEED_RANGE 4.064f
#define DROP_DELAY_BASE 25
#define DROP_DELAY_COUNT 151U

typedef struct {
    s32 owner;
    s16 delay;
} ViewDropEmitterState;

void *memcpy(void *, const void *, u32);

void view_drops_create(s32 camera, u8 eventKey, s32 group) {
    ViewDropEmitterState packet;
    u8 *effect;

    packet.delay = 0;
    packet.owner = camera;
    effect = timer_callback_object_create(0x12C, -1, 0x4F, -1, 0, 0x3C, 8, eventKey, group);
    if (effect != 0) {
        memcpy(effect + 0x28, &packet, sizeof(packet));
    }
}
typedef struct {
    void *owner;
    u8 unk_4[8];
    u8 flags, selector, unk_E[2];
    f32 speed;
    u8 unk_14[0x44];
} ViewDropMotion;

f32 random_fraction(void);

void view_drops_update(TimedEffect *emitter) {
    ViewDropEmitterState *state = (ViewDropEmitterState *)(emitter + 1);
    ScreenEffectParams spawn;
    ScreenEffect *effect;
    ViewDropMotion payload;

    ((ViewDropEmitterState *)(emitter + 1))->delay -= gFrameTicks;
    if (((ViewDropEmitterState *)(emitter + 1))->delay < 0) {
        spawn.x = random_fraction() * DROP_X_RANGE + DROP_X_BASE;
        spawn.y = DROP_START_Y;
        spawn.halfWidth = random_fraction() * DROP_HALF_WIDTH_RANGE + DROP_HALF_WIDTH_BASE;
        spawn.halfHeight = random_fraction() * DROP_HALF_HEIGHT_RANGE + DROP_HALF_HEIGHT_BASE;
        spawn.texture = 0xAB;
        spawn.timer = 1000;
        spawn.flags = 0x31;
        spawn.fadeTime = 1;
        spawn.fadeRate = 0xFF;
        spawn.eventCallback = 7;
        spawn.env[0] = 0xFF;
        spawn.env[1] = 0xFF;
        spawn.env[2] = 0xFF;
        spawn.env[3] = (u32)random_u32() % DROP_ALPHA_COUNT + DROP_ALPHA_BASE;
        spawn.prim[0] = 0xFF;
        spawn.prim[1] = 0xFF;
        spawn.prim[2] = 0xFF;
        spawn.prim[3] = 0xFF;
        spawn.intensity = 0xFF;
        spawn.renderFlags = 0;
        spawn.geometrySet = 0x200004;
        spawn.geometryClear = 0x1F0601;
        spawn.renderMode = 3;
        spawn.combineMode = 0x22;
        spawn.renderFlags2 = 0x80;
        spawn.renderFlags3 = 0x20;
        spawn.primMode = 0;
        spawn.envMode = 7;
        /* sight_create_full passes a Camera. Byte 0x23D here is its viewIndex. */
        spawn.view = ((Actor *)state->owner)->sightRange;
        spawn.scaleS = 1.0f;
        spawn.scaleT = 1.0f;
        spawn.offsetS = 0.0f;
        spawn.offsetT = 0.0f;
        payload.owner = (void *)state->owner;
        payload.selector = 0;
        payload.flags = 0;
        payload.speed = random_fraction() * DROP_SPEED_RANGE + DROP_SPEED_BASE;
        effect = screen_effect_create(&spawn, 10, 0, 0, 0x58, emitter->eventKey, 0);
        if (effect != 0) {
            memcpy(effect + 1, &payload, 0x58);
        }
        state->delay = (u32)random_u32() % DROP_DELAY_COUNT + DROP_DELAY_BASE;
    }
}

typedef struct ViewDropActor {
    u8 unk_0[0x318];
    void *camera;
} ViewDropActor;

typedef struct ViewDropEmitter {
    u8 unk_0[0x28];
    ViewDropActor *camera;
} ViewDropEmitter;

typedef struct ViewDropEvent {
    ViewDropActor *actor;
} ViewDropEvent;

void view_drops_event(ViewDropEmitter *emitter, ViewDropEvent *event, u8 code) {
    if (code == 0x21) {
        if (event->actor == emitter->camera) {
            effect_destroy(emitter);
        }
    } else if (code == 0) {
        ViewDropActor *actor = event->actor;

        if (actor->camera == emitter->camera) {
            effect_destroy(emitter);
        }
    }
}

s32 view_drop_update(void *drop) {
    ((ScreenEffect *)drop)->y = (f32) (((ScreenEffect *)drop)->y +
        (((ViewDropMotion *)((ScreenEffect *)drop + 1))->speed * gFrameTimeStep));
    if (((ScreenEffect *)drop)->y > DROP_END_Y) {
        return 0;
    }
    return 1;
}
void placed_object_update_spinner(void *, s32, s32, f32);
void sound_stop(u16);

void placed_object_update_paddock_spinner(PlacedObject *object) {

    if ((object->state & 3) != 3) {
        placed_object_update_spinner(object, 1, 0x62C, 500.0f);
        if (object->flags & 4) {
            object->unk_84.f += object->spinY;
        } else if (object->unk_84.f > 270.0f) {
            object->unk_84.f = 270.0f;
        }
        if (object->unk_84.f > 360.0f) {
            object->state &= 0xFFFC;
            object->state |= 3;
            object->spinY = 0.0f;
            sound_stop(object->sound);
            object->sound = 0;
        }
    }
}

void placed_object_interpolate_packed_path(PlacedObject *object) {
    f32 startZ;
    f32 speed;
    f32 startX;
    f32 startY;
    f32 progress;
    f32 destX;
    f32 destY;
    f32 destZ;
    f32 x;
    f32 y;
    f32 z;

    startX = (f32) object->unk_7C.h[0];
    startY = (f32) object->unk_7C.h[1];
    startZ = (f32) object->unk_80.h[0];
    destX = (f32) object->unk_80.h[1];
    destY = (f32) object->unk_84.h[0];
    destZ = (f32) object->unk_84.h[1];
    speed = (f32) object->settings.h[0] * 0.000061035156f;
    progress = (f32) object->settings.h[1] * 0.000061035156f;
    speed -= speed * 0.128f;
    progress += speed * (f32) gFrameTicks;
    x = ((destX - startX) * progress) + startX;
    y = ((destY - startY) * progress) + startY;
    z = ((destZ - startZ) * progress) + startZ;
    object->x = (s16) (s32) x;
    object->y = (s16) (s32) y;
    object->z = (s16) (s32) z;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
    object->settings.h[0] = (s16) (s32) (speed * 16384.0f);
    object->settings.h[1] = (s16) (s32) (progress * 16384.0f);
}

void *model_21_append_joint_angles(void *commands, s32 actorIndex) {
    Actor *actor;

    *(s16 *)commands = 0x68;
    actor = &gActors[actorIndex];
    ((GameCommand *)commands)[0].value = actor->unk2E8;
    ((GameCommand *)commands)[1].opcode = 0xE;
    ((GameCommand *)commands)[1].value = actor->unk2E4.w;
    return (GameCommand *)commands + 2;
}
typedef struct BeeCavernBounds {
    u8 pad0[0x14C];
    f32 lower, upper;
} BeeCavernBounds;
typedef struct BeeCavernHit {
    f32 height;
    s16 vertices[9];
    u8 pad16[2];
    s32 field18;
    u8 field1C, field1D, pad1E[2];
    void *field20;
} BeeCavernHit;
void collision_get_actor_ground(void *, void *);
void model_effect_emit_each(ModelListBurst *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, void *, f32,
                            u8, u8, u8, s32);
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);

void actor_death_model_79_burst(void *actor, u8 eventKey, s32 group) {
    Vec3f position;
    f32 upper;
    f32 lower;
    f32 radius;
    BeeCavernHit hit;
    ModelListBurst primary;
    RandomModelBurst secondary;

    if (actor != NULL) {
        radius = (((BeeCavernBounds *)actor)->lower + ((BeeCavernBounds *)actor)->upper) * 0.5f;
        actor_get_collision_cylinder(actor, &position, &upper, &lower);
        collision_get_actor_ground(&hit, actor);
        primary.countBase = 10;
        primary.countRange = 0;
        primary.position = position;
        primary.yawBase = 0;
        primary.yawRange = 0xFF;
        primary.pitchBase = -0x40;
        primary.pitchRange = 0x32;
        primary.speedBase = 13.0f;
        primary.speedRange = 9.0f;
        primary.gravityBase = -1.3260001f;
        primary.gravityRange = 0.441f;
        primary.lifeBase = 0x4B;
        primary.lifeRange = 0x28;
        primary.sizeBase = radius;
        primary.sizeRange = 0.0f;
        primary.spinRange = 14.098001f;
        primary.chance = 1.0f;
        primary.groundCallback = 0xB;
        model_effect_emit_each(&primary, gModel79DeathPieceModels, gModel79DeathPieceScales, 10, NULL, 0, 0, 1, -1,
                               &hit, 55.0f, 0, 0, eventKey, group);
        secondary.countBase = 0x11;
        secondary.countRange = 9;
        secondary.position = position;
        secondary.speedBase = 14.0f;
        secondary.speedRange = 11.0f;
        secondary.yawBase = 0;
        secondary.yawRange = 0xFF;
        secondary.pitchBase = -0x3F;
        secondary.pitchRange = 0x4B;
        secondary.lifeBase = 0x28;
        secondary.lifeRange = 0x14;
        secondary.gravityBase = -0.8f;
        secondary.gravityRange = 0.303f;
        secondary.sizeBase = 0.15100001f;
        secondary.sizeRange = 0.15900001f;
        secondary.spinRange = 29.787f;
        model_effect_emit(&secondary, gModel79DeathDebrisModels, gModel79DeathDebrisScales, 1, 10.0f, 0, eventKey,
                          group);
        {
            LiquidTrailEmission particles;
            LiquidTrailAngles angles;

            particles.position = position;
            particles.widthBase = 6.9f;
            particles.countBase = 4;
            particles.countRange = 3;
            angles.yawBase = 0;
            angles.yawRange = 0xFF;
            angles.pitchBase = -0x2B;
            angles.pitchRange = 0x1A;
            particles.capacityBase = 3;
            particles.capacityRange = 3;
            particles.lifeBase = 0x1E;
            particles.lifeRange = 0x14;
            particles.alphaBase = 0x9B;
            particles.alphaRange = 0x64;
            particles.fadeOutStart = 0x10;
            particles.fadeOutRate = 0xF;
            particles.groundMaterial = 0;
            particles.kind = 0;
            particles.widthRange = 14.900001f;
            particles.gravityBase = 1.281f;
            particles.gravityRange = 0.54300004f;
            particles.speedBase = 15.7f;
            particles.speedRange = 18.9f;
            particles.chance = 0.5f;
            liquid_trail_emit(&angles, &particles, &hit, eventKey, group);
            particles.kind = 2;
            liquid_trail_emit(&angles, &particles, &hit, eventKey, group);
            particles.kind = 0xA;
            liquid_trail_emit(&angles, &particles, &hit, eventKey, group);
        }
    }
}

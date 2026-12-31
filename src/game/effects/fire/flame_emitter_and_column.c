#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/flame_emitter_and_column.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 halfWidth;
    s16 height;
    s16 halfDepth;
    u8 unk_C[4];
    f32 yaw;
    u8 disabled;
    u8 kindAndShape;
} FlameEmitterZone;

typedef struct {
    FlameEmitterZone *zone;
    f32 area;
    f32 density;
    f32 pending;
    f32 ceilingY;
    f32 xScaleBase;
    f32 xScaleRange;
    f32 yScaleBase;
    f32 yScaleRange;
    s16 timerBase;
    s16 timerRange;
    f32 accelerationYBase;
    f32 accelerationYRange;
    f32 shrinkRateBase;
    f32 shrinkRateRange;
    f32 growthRateBase;
    f32 growthRateRange;
    u8 useGround;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_43[5];
    f32 groundY;
    u8 unk_4C[0x20];
    s16 *visibility;
} FlameEmitter;

typedef struct {
    Vec3f position;
    f32 maxWidth;
    f32 maxHeight;
    f32 minWidth;
    f32 minHeight;
    f32 peakHeight;
    s16 maxFrameSpeed;
    s16 minFrameSpeed;
    s16 timer;
    u8 color[4];
    s16 flags;
    u8 alpha;
    u8 intensity;
    u8 updateCallback;
    u8 expiredCallback;
    s32 extraSize;
    u8 finalUpdate;
    u8 unk_35[3];
    f32 accelerationY;
    f32 ceilingY;
    f32 shrinkRate;
    f32 growthRate;
} EmitterFlameParams;

void *flame_create(f32 *, u8, u8, u8, u8, s32);
f32 random_fraction(void);
s32 collision_find_ground(f32 *, u16, f32, void *);

void flame_emitter_update(TimedEffect *effect) {
    FlameEmitter *emitter;
    EmitterFlameParams particle;
    f32 low;
    f32 high;
    f32 xScale;
    f32 yScale;

    emitter = (FlameEmitter *)(effect + 1);
    if (emitter->zone == NULL) {
        effect->timer = -1;
        return;
    }
    if (emitter->zone->disabled == 1) {
        return;
    }
    if (emitter->visibility != NULL && view_mask_is_hidden(emitter->visibility) != 0) {
        return;
    }
    emitter->pending += emitter->density * emitter->area * gFrameTimeStep;
    if (emitter->pending > 1.0f) {
        particle.maxFrameSpeed = 0x6231;
        particle.minFrameSpeed = 0x1A4D;
        particle.color[0] = 0;
        particle.color[1] = 0;
        particle.color[2] = 0;
        particle.color[3] = 0xFF;
        particle.flags = 1;
        particle.intensity = 0xFF;
        particle.extraSize = 0;
        particle.updateCallback = 0;
        particle.expiredCallback = 0;
        particle.finalUpdate = 0x10;
        particle.ceilingY = emitter->ceilingY;
        do {
            switch (emitter->zone->kindAndShape & 3) {
            case 2: {
                u8 angle;
                f32 cosine;
                f32 sine;
                f32 x;
                f32 z;

                angle = emitter->zone->yaw * 0.7111111f;
                cosine = effect_cos_byte(angle - 0x40);
                sine = effect_cos_byte(angle);
                x = random_fraction() * (2.0f * emitter->zone->halfWidth) + -emitter->zone->halfWidth;
                z = random_fraction() * (2.0f * emitter->zone->halfDepth) + -emitter->zone->halfDepth;
                particle.position.x = emitter->zone->x + (x * sine + z * cosine);
                particle.position.z = emitter->zone->z + (z * sine - x * cosine);
                high = emitter->zone->y + emitter->zone->height;
                low = emitter->zone->y - emitter->zone->height;
            } break;
            case 0: {
                u8 angle;
                f32 cosine;
                f32 sine;
                f32 x;

                angle = random_u32() & 0xFF;
                cosine = effect_cos_byte(angle - 0x40);
                sine = effect_cos_byte(angle);
                x = random_fraction() * emitter->zone->halfWidth;
                particle.position.x = emitter->zone->x + x * sine;
                particle.position.z = emitter->zone->z - x * cosine;
                high = emitter->zone->y + emitter->zone->height;
                low = emitter->zone->y;
            } break;
            case 1: {
                u8 angle;
                f32 cosine;
                f32 sine;
                f32 x;

                angle = random_u32() & 0xFF;
                cosine = effect_cos_byte(angle - 0x40);
                sine = effect_cos_byte(angle);
                x = random_fraction() * emitter->zone->halfWidth;
                particle.position.x = emitter->zone->x + x * sine;
                particle.position.z = emitter->zone->z - x * cosine;
                high = emitter->zone->y + emitter->zone->height;
                low = emitter->zone->y - emitter->zone->height;
            } break;
            default:
                particle.position.x = emitter->zone->x;
                particle.position.z = emitter->zone->z;
                high = emitter->zone->y + emitter->zone->height;
                low = emitter->zone->y - emitter->zone->height;
                break;
            }
            if (emitter->useGround != 0) {
                Vec3f probe;

                probe.x = particle.position.x;
                probe.y = high;
                probe.z = particle.position.z;
                if (collision_find_ground(&probe.x, 0, low, &emitter->groundY) != 0) {
                    particle.position.y = emitter->groundY;
                } else {
                    particle.position.y = low;
                }
            } else {
                particle.position.y = low;
            }
            xScale = random_fraction() * emitter->xScaleRange + emitter->xScaleBase;
            yScale = random_fraction() * emitter->yScaleRange + emitter->yScaleBase;
            particle.maxWidth = 22.6f * xScale;
            particle.minWidth = 13.786f * xScale;
            particle.maxHeight = 57.969f * yScale;
            particle.minHeight = 42.714f * yScale;
            particle.peakHeight = 118.763f * yScale;
            particle.timer = random_u32() % (emitter->timerRange + 1) + emitter->timerBase;
            particle.accelerationY = random_fraction() * emitter->accelerationYRange + emitter->accelerationYBase;
            particle.shrinkRate = random_fraction() * emitter->shrinkRateRange + emitter->shrinkRateBase;
            particle.growthRate = random_fraction() * emitter->growthRateRange + emitter->growthRateBase;
            particle.alpha = random_u32() % (emitter->alphaRange + 1) + emitter->alphaBase;
            flame_create(&particle.position.x, 10, 0, 0, effect->eventKey, effect->link.group);
            emitter->pending -= 1.0f;
        } while (emitter->pending > 1.0f);
    }
}
/* Call context: timed_effect_free_later: unique active project prototype */

extern void flame_emitter_stop_sound(u16 arg0, void *arg1);

/* The payload of the timed effect that flame_emitter_free_later ends. */
typedef struct FlameEmitterSound {
    u8 unk_00[0x14];
    u16 handle;
} FlameEmitterSound;

typedef struct FlameEmitterSoundPayload {
    u8 unk_00[0x30];
    FlameEmitterSound sound;
} FlameEmitterSoundPayload;

void flame_emitter_free_later(TimedEffect *effect) {
    FlameEmitterSound *state;

    state = &((FlameEmitterSoundPayload *)(effect + 1))->sound;
    if (((FlameEmitterSoundPayload *)(effect + 1))->sound.handle != 0) {
        flame_emitter_stop_sound(state->handle, effect);
    }
    timed_effect_free_later(effect);
}

void flame_emitter_free(TimedEffect *effect) {
    FlameEmitterSound *state;

    state = &((FlameEmitterSoundPayload *)(effect + 1))->sound;
    if (((FlameEmitterSoundPayload *)(effect + 1))->sound.handle != 0) {
        flame_emitter_stop_sound(state->handle, effect);
    }
    timed_effect_free(effect);
}
/* Call context: sound_stop: unique active project prototype */
void sound_stop(u16, void *);

void flame_emitter_stop_sound(u16 handle, void *effect) {
    sound_stop(handle, effect);
}
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);

void *ground_glow_create(f32 size, u8 alpha, s32 triangle, f32 *position, s16 lifetime, u8 arg5, u8 arg6,
                         u8 eventKey, s32 group) {
    s32 visible;
    QuadEffectParams effect;

    if (lifetime <= 0) {
        return 0;
    }
    effect.fadeTime = 0x14;
    effect.fadeRate = 0xC;
    effect.texture = 0x38;
    effect.callbackSet = 0;
    visible = (lifetime == -1) ? 0 : 1;
    effect.flags = (arg5 ? 0x400 : 0) | visible | 0x1000 | 0x200 | 0x100 | 0x2000 | 0x8000 | 0x20000;
    effect.timer = (lifetime == -1) ? 0x12C : lifetime + 0x14;
    effect.frame = 0;
    effect.frameSpeed = (lifetime == -1) ? 0 : 0x140000 / (lifetime + 0x14);
    effect.alpha = alpha;
    effect.intensity = 0xFF;
    effect.red = 0xFF;
    effect.green = 0x83;
    effect.blue = 0x1E;
    effect.colorAlpha = 0xFF;
    effect.unk_18 = (arg6 ? 2 : 3) + 0x440000;
    effect.unk_16 = 0;
    effect.unk_17 = 6;
    effect.viewMask = 0xFF;
    return quad_effect_create_on_triangle_with_lights(&effect, 0, 0, triangle, position[0], position[1],
        position[2], size, size, random_u32() & 0xFF,
                         (random_u32() & 1) + (random_u32() & 1) * 2, arg5 ? 3 : 0, arg5 ? 0xFF : 0, 0, eventKey,
                          group);
}

typedef struct FlameColumnZone {
    s16 position[3];
    s16 radius;
    s16 height;
    u8 unk_A[0xA];
    u8 disabled;
} FlameColumnZone;

void flame_column_create(FlameColumnZone *, s32, u8, u8, u8, s32);

typedef struct FlameColumnEvent {
    s32 count;
    u8 *ids;
    s32 sourceActor;
} FlameColumnEvent;

typedef struct FlameColumnTrigger {
    FlameColumnZone *object;
    u8 id;
    u8 unk_5[3];
    s32 visibility;
    u8 flags;
    u8 unk_D[3];
    s32 sourceActor;
} FlameColumnTrigger;

void flame_column_event(TimedEffect *effect, void *message, u8 eventType) {
    FlameColumnEvent *msg = message;
    s32 i;
    s32 found;
    FlameColumnTrigger *target;

    if (eventType == 0x35) {
        target = (FlameColumnTrigger *)(effect + 1);
        i = 0;
        found = 0;
        while (i < msg->count && found == 0) {
            if (target->id == msg->ids[i]) {
                found = 1;
            } else {
                i++;
            }
        }
        if (found != 0) {
            if (target->object->disabled == 1) {
                flame_column_create(target->object, target->visibility, target->flags & 1, target->flags & 2,
                                    effect->eventKey, effect->link.group);
                target->object->disabled = 0;
                target->sourceActor = msg->sourceActor;
            }
        }
    }
}
typedef struct FlameColumnMotion {
    void *owner;
    f32 textureStart, scrollSpeed, textureLength;
    LightEffect *light;
    u8 phase, step, alpha, botDanger;
    f32 pending;
} FlameColumnMotion;

typedef struct FlameColumn {
    u8 unk_0[0x110];
    FlameColumnMotion extension;
} FlameColumn;

void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

#define RANDOM_U8() ((u8)random_u32())
#define RAND_RANGE(min, range) (random_fraction() * (range) + (min))

void flame_column_create(FlameColumnZone *owner, s32 visibility, u8 lightAndSound, u8 enabled, u8 eventKey,
                         s32 group) {
    BeamEffectParams spawn;
    FlameColumnMotion extension;
    FlameColumn *result;

    extension.owner = owner;
    extension.textureStart = 0.0f;
    extension.scrollSpeed = RAND_RANGE(-380.0f, 80.0f);
    extension.textureLength = RAND_RANGE(2700.0f, 1300.0f);
    extension.light = 0;
    extension.phase = RANDOM_U8();
    extension.step = (RANDOM_U8() & 3) + 4;
    extension.alpha = 255;
    extension.pending = 0.0f;
    extension.botDanger = enabled;
    spawn.texture = 0x6B;
    spawn.callbackSet = 10;
    spawn.modes = 0x4C03;
    spawn.timer = 240;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 255;
    spawn.green = 255;
    spawn.blue = 255;
    spawn.colorAlpha = 255;
    spawn.width = owner->radius;
    spawn.height = owner->height;
    spawn.position.x = owner->position[0];
    spawn.position.y = owner->position[1];
    spawn.position.z = owner->position[2];
    spawn.flags = 0x01EC0009;
    spawn.alpha = 255;
    spawn.intensity = 255;
    spawn.unk_46 = 0;
    spawn.unk_47 = 0;
    spawn.visibility = (s16 *)visibility;
    spawn.viewMask = 255;
    spawn.unk_28.x = 0.0f;
    spawn.unk_28.y = 0.0f;
    spawn.unk_28.z = 0.0f;
    spawn.unk_34.x = 1.0f;
    spawn.unk_34.y = 1.0f;
    spawn.unk_34.z = 1.0f;
    result = beam_effect_create_with_colors(&spawn, (s32)gBeamDefaultColors,
        0, 0x28, 0, 0x20, 0, 0, 0, 0x1C, eventKey, group);
    if (result != NULL) {
        FlameColumnMotion *payload = &result->extension;

        memcpy(payload, &extension, 0x1C);
        if (lightAndSound != 0) {
            LightSettings light;
            s32 position[3];

            position[0] = owner->position[0];
            position[1] = (owner->height >> 1) + owner->position[1];
            position[2] = owner->position[2];
            light.flags = 2;
            light.updateCallback = 2;
            light.timer = 300;
            light.callbackSet = 6;
            payload->light = light_effect_create_flicker_at(&light, position,
                255, 0x79, 0, 255, 0, 0, 14, eventKey, group);
        }
    }
    if (lightAndSound != 0) {
        sound_start_dynamic(0x1AA, owner->position[0], owner->position[1],
            owner->position[2], 0x4000, 1000, 750, sound_callback_stop_when_silent_runtime,
            (s32)owner, 0, 8, random_u32() & 0x300);
    }
}

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 color[3], alpha;
} FlameColumnVertex;
typedef struct FlameColumnQuad {
    u8 unk_0[0x2C];
    f32 width, height, x, y, z;
    u8 unk_40[0x80];
    FlameColumnVertex template[4];
    FlameColumnVertex *buffers[4];
    u8 unk_110[4];
    f32 textureStart;
    u8 unk_118[4];
    f32 textureLength;
    u8 unk_120[6];
    u8 alpha;
} FlameColumnQuad;
void double_buffer_get(void *, s16, s32, void **, u8 *);

FlameColumnVertex *flame_column_build_vertices(FlameColumnQuad *owner, s16 view) {
    FlameColumnVertex *vertices;
    FlameColumnVertex *result;
    f32 offsetZ;
    f32 offsetX;
    s32 firstS;
    s32 lastS;
    u8 fresh;

    double_buffer_get(owner->buffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh) {
            memcpy(owner->buffers[view], owner->template, 0x40);
            memcpy(owner->buffers[view] + 4, owner->template, 0x40);
        }
    } else {
        return NULL;
    }
    {
        // Texture t of the bottom edge.
        // RULE-EXCEPTION: block, the ROM loads 0x7C0 into $a1 at 0x151A63D4, before the gViewYawSin address; with the literal at both uses the load moves down to the trunc.w.s at 0x151A6420 (score 60)
        s16 edge = 0x7C0;

        // RULE-EXCEPTION: value-neutral cast, the s16 casts emit no code, but without them mfc1 $t3,$ft0 at 0x151A6428 uses $v1 and the temporaries after it shift (score 415); as s16 locals the frame is 0x48, not 0x50 (score 240)
        firstS = (s16)owner->textureStart;
        lastS = (s16)(owner->textureStart + owner->textureLength);
        offsetZ = gViewYawSin[view] * owner->width;
        offsetX = gViewYawCos[view] * owner->width;
        vertices->x = owner->x + offsetX;
        vertices->y = owner->y;
        vertices->z = owner->z - offsetZ;
        vertices->s = firstS;
        vertices->t = edge;
        vertices->alpha = owner->alpha;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x - offsetX;
        vertices->y = owner->y;
        vertices->z = owner->z + offsetZ;
        vertices->s = firstS;
        vertices->t = 0;
        vertices->alpha = owner->alpha;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x - offsetX;
        vertices->y = owner->y + owner->height;
        vertices->z = owner->z + offsetZ;
        vertices->s = lastS;
        vertices->t = 0;
        vertices->alpha = 0;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x + offsetX;
        vertices->y = owner->y + owner->height;
        vertices->z = owner->z - offsetZ;
        vertices->s = lastS;
        vertices->t = edge;
        vertices->alpha = 0;
        vertices->flag = 0;
        return result;
    }
}

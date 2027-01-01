#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/green_vapor_and_actor_tint.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void zone_random_ground_point(void *, f32 *, f32 *, f32 *, f32 *);
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

typedef struct GreenVaporVentInit {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GreenVaporVentInit;
typedef struct GreenVaporEmitterState {
    void *shape;
    f32 rate;
    s16 *owner;
    f32 accumulator;
} GreenVaporEmitterState;

void green_vapor_emitter_update(TimedEffect *emitter) {
    GreenVaporEmitterState *state;
    GreenVaporVentInit point;
    f32 upper;

    if (view_mask_is_hidden(((GreenVaporEmitterState *)(emitter + 1))->owner) == 0) {
        state = (GreenVaporEmitterState *)(emitter + 1);
        state->accumulator += (9.04e-08f + random_fraction() * 9.87e-08f) * state->rate * gFrameTimeStep;
        if (state->accumulator > 1.0f) {
            point.w = 0.0f;
            do {
                TimedEffect *spawned;
                zone_random_ground_point(state->shape, &point.x, &point.z, &upper, &point.y);
                spawned = timer_callback_object_create(random_u32() % 131U + 0x50, -1, 0x5A, -1,
                    1, 0, 0x10, emitter->eventKey, emitter->link.group);
                if (spawned != NULL) {
                    memcpy(spawned + 1, &point, 0x10);
                }
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}
typedef struct GreenVaporSpriteExtra {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} GreenVaporSpriteExtra;
typedef struct GreenVaporVentState {
    Vec3f position;
    f32 counter;
} GreenVaporVentState;

void green_vapor_vent_update(TimedEffect *vent) {
    GreenVaporVentState *state;
    SpriteEffectParams packet;

    state = (GreenVaporVentState *)(vent + 1);
    state->counter += (1352.0f + random_fraction() * 1698.0f) * 0.0001f * gFrameTimeStep;
    if (state->counter > 1.0f) {
        GreenVaporSpriteExtra extension;
        extension.z = 0.97047f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x46;
        packet.fadeRate = 3;
        packet.flags = 0x80DE07;
        packet.primMode = 8;
        packet.envMode = 6;
        extension.field0 = 0;
        extension.field1 = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.updateCallback = 0x16;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 0x46;
        packet.red = 0x47;
        packet.green = 0xC2;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0xC0;
        packet.green2 = 0x49;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.resizeRate = 1.021029f;
        packet.position = state->position;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.velocity.x = 0.0f;
        packet.velocity.y = 0.0f;
        packet.velocity.z = 0.0f;
        do {
            SpriteEffect *result;
            extension.field2 = random_u32() % 5U + 4;
            extension.field3 = random_u32() % 5U + 4;
            extension.x = random_fraction() * 11.0f;
            extension.y = random_fraction() * 11.0f;
            packet.gravity = random_fraction() * 0.172f + 0.098000005f;
            packet.flags &= ~0xC0;
            packet.flags |= (random_u32() & 1 ? 0x40 : 0) | (random_u32() & 1 ? 0x80 : 0);
            packet.alpha = random_u32() % 101U + 0x64;
            packet.timer = random_u32() % 51U + 0x50;
            packet.halfWidth = packet.halfHeight = random_fraction() * 80.0f + 92.0f;
            result = sprite_effect_create_with_ground(&packet, 0, NULL, 0x10, vent->eventKey, vent->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}
void *memcpy(void *, const void *, u32);

typedef struct Game1199D0SpawnParams {
    void *actor;
    u8 field_4;
    s8 field_5;
    s8 field_6;
    s8 field_7;
    u8 field_8;
    u8 field_9;
    u8 padA[2];
} Game1199D0SpawnParams;

void actor_tint_effect_create(Actor *actor, u8 arg1, u8 arg2, u8 arg3,
                   u8 arg4, u8 arg5, s16 arg6, u8 arg7, s32 group) {
    Game1199D0SpawnParams params;
    TimedEffect *result;

    params.actor = actor;
    params.field_4 = actor->unique_id;
    params.field_5 = arg1;
    params.field_6 = arg2;
    params.field_7 = arg3;
    params.field_8 = arg4;
    params.field_9 = arg5;
    result = (TimedEffect *)timer_callback_object_create((arg6 == -1) ? 0x12C : arg6, -1, 0x5D, -1,
                           (arg6 == -1) ? 0 : 1, 0x45, 0xC, arg7, group);
    if (result != 0) {
        memcpy(result + 1, &params, 0xC);
    }
}
void actor_tint_effect_event(s32 effect, s32 payload, u8 eventId) {
    effect_follow_owner_event(payload, eventId, effect + 0x28, effect + 0x2C, effect);
}

typedef struct Game1199D0Params {
    Actor *actor;
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
    u8 field_8;
    u8 field_9;
} Game1199D0Params;

typedef struct Game1199D0State {
    u8 pad0[0xE];
    s16 field_E;
    u8 pad10[0x18];
    Game1199D0Params params;
} Game1199D0State;

void actor_tint_effect_update(Game1199D0State *arg0) {
    Game1199D0Params *params = &arg0->params;
    Actor *actor = arg0->params.actor;

    if ((actor->interaction_state == 0) || (actor->unique_id != params->field_4)) {
        arg0->field_E = -1;
        return;
    }
    actor_request_tint(actor, params->field_5, params->field_6, params->field_7,
                  params->field_8, 0, params->field_9);
}
void actor_tint_effect_create(Actor *, u8, u8, u8, u8, u8, s16, u8, s32);

void actor_splash_and_tint_green(void *actor, u8 arg1, s32 group) {
    actor_create_water_splash(actor, arg1, group);
    actor_tint_effect_create(actor, 0, 0xFF, 0, 0xFF, 4, -1, arg1, group);
}
typedef struct WarbossZoneCamera {
    u8 unk_0[0x84];
    s32 availableModes;
    u8 unk_88[0xAC];
    s32 angleOffsetPreset;
    u8 unk_138[0x58];
    f32 targetVerticalOffset;
    u8 unk_194[0x620];
    f32 timeStep;
} WarbossZoneCamera;

/* Call context: math_spring_to_target: unique active project prototype */
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
/* This unit's complete .data section, 0x80088AD0-0x80088AF4 plus end-of-object
 * padding to 0x80088B00.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gWarbossObjectF3Alpha = 255.0f;
f32 gWarbossObjectF4Alpha = 255.0f;
f32 gWarbossObjectF5Alpha = 255.0f;
f32 gWarbossObjectF3AlphaTarget = 255.0f;
f32 gWarbossObjectF4AlphaTarget = 255.0f;
f32 gWarbossObjectF5AlphaTarget = 255.0f;
f32 gWarbossObjectF3AlphaVelocity = 0.0f;
f32 gWarbossObjectF4AlphaVelocity = 0.0f;
f32 gWarbossObjectF5AlphaVelocity = 0.0f;

void level_w2_warboss_camera_update(WarbossZoneCamera *camera) {
    s32 heading;
    s32 distance;
    s32 height;

    if (event_script_query(1, 0x403B, 6, 0x2000) != 0) {
        s32 actorDescriptor;

        event_script_command(0, 0x4031, 1);
        event_script_command(0, 0x4032, 1);
        event_script_command(0, 0x4033, 1);
        camera->availableModes = (s32) (camera->availableModes | 0x80021200);
        if (event_script_query(1, 0x4038, 6, 0x2000) != 0) {
            gWarbossObjectF3AlphaTarget = 128.0f;
            gWarbossObjectF4AlphaTarget = 255.0f;
            gWarbossObjectF5AlphaTarget = 255.0f;
        } else if (event_script_query(1, 0x4039, 6, 0x2000) != 0) {
            gWarbossObjectF3AlphaTarget = 255.0f;
            gWarbossObjectF4AlphaTarget = 128.0f;
            gWarbossObjectF5AlphaTarget = 255.0f;
        } else if (event_script_query(1, 0x403A, 6, 0x2000) != 0) {
            gWarbossObjectF3AlphaTarget = 255.0f;
            gWarbossObjectF4AlphaTarget = 255.0f;
            gWarbossObjectF5AlphaTarget = 128.0f;
        } else {
            gWarbossObjectF3AlphaTarget = 255.0f;
            gWarbossObjectF4AlphaTarget = 255.0f;
            gWarbossObjectF5AlphaTarget = 255.0f;
        }
        actorDescriptor = event_script_query(0, 0x2007, 0xB7) | 0x2000;
        if (event_script_query(1, 0x4010, 6, 0x2000) == 0) {
            camera->angleOffsetPreset = 0;
            camera->targetVerticalOffset = 0.0f;
            return;
        }
        if (actorDescriptor == 0) {
            return;
        }
        camera->angleOffsetPreset = 1;
        heading = event_script_query(1, actorDescriptor, 0x9C, 0x2000);
        event_script_command(1, 0x9000, 0x17, heading);
        distance = event_script_query(1, actorDescriptor, 0x9A, 0x2000);
        height = distance >> 1;
        if (distance < 900) {
            distance = 900;
        } else if (distance > 1190) {
            distance = 1190;
        }
        if (height < 180) {
            height = 180;
        } else if (height > 231) {
            height = 231;
        }
        event_script_command(2, 0x9000, 8, distance, height);
        camera->targetVerticalOffset = 220.0f;
    } else {
        gWarbossObjectF3AlphaTarget = 255.0f;
        gWarbossObjectF4AlphaTarget = 255.0f;
        gWarbossObjectF5AlphaTarget = 255.0f;
        event_script_command(0, 0x4031, 0);
        event_script_command(0, 0x4032, 0);
        event_script_command(0, 0x4033, 0);
        camera->availableModes &= 0x7FFDEDFF;
        camera->availableModes |= 8;
    }
    math_spring_to_target(&gWarbossObjectF3Alpha, gWarbossObjectF3AlphaTarget, &gWarbossObjectF3AlphaVelocity, 4.0f,
                          6.0f, camera->timeStep);
    math_spring_to_target(&gWarbossObjectF4Alpha, gWarbossObjectF4AlphaTarget, &gWarbossObjectF4AlphaVelocity, 4.0f,
                          6.0f, camera->timeStep);
    math_spring_to_target(&gWarbossObjectF5Alpha, gWarbossObjectF5AlphaTarget, &gWarbossObjectF5AlphaVelocity, 4.0f,
                          6.0f, camera->timeStep);
    event_script_command(1, 0x30F3, 0x12, (u32) gWarbossObjectF3Alpha & 0xFF);
    event_script_command(1, 0x30F4, 0x12, (u32) gWarbossObjectF4Alpha & 0xFF);
    event_script_command(1, 0x30F5, 0x12, (u32) gWarbossObjectF5Alpha & 0xFF);
}

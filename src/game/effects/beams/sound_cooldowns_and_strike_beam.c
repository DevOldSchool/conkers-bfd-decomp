#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/sound_cooldowns_and_strike_beam.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void level_update_actor_sound_cooldowns(s32 arg0) {
    event_sound_tick_actor_cooldowns();
}
typedef struct {
    /* 0x00 */ Actor *actor;
    /* 0x04 */ u8 actorKey;
    /* 0x08 */ f32 width;
    /* 0x0C */ f32 remaining;
    /* 0x10 */ f32 alphaPhase;
    /* 0x14 */ f32 opaqueS;
    /* 0x18 */ f32 transparentS;
    /* 0x1C */ f32 opaquePhase;
    /* 0x20 */ f32 transparentPhase;
    /* 0x24 */ LightEffect *light;
    /* 0x28 */ BeamEffect *glow;
    /* 0x2C */ f32 pendingSparks;
    /* 0x30 */ CollisionSurfaceHit hit;
    /* 0x54 */ s16 soundHandle;
    /* 0x56 */ u8 unk_56[2];
    /* 0x58 */ u8 impactStarted;
    /* 0x59 */ u8 grounded;
} ActorStrikeBeamState;

void collision_get_actor_ground(CollisionSurfaceHit *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
s32 actor_take_hit(void *, s32, u16, s32);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *beam_effect_create_on_ground_with_lights(BeamEffectParams *, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);

void actor_strike_beam_create(Actor *actor, u8 eventKey, s32 group) {
    CollisionSurfaceHit hit;
    Vec3f pos;
    u8 grounded;
    s8 groundFlag;
    Vec3f top;
    BeamEffectParams params;
    ActorStrikeBeamState state;
    BeamEffect *beam;

    if (actor->opacity >= 0xFF) {
        pos.x = actor->x_position;
        top.x = pos.x;
        top.y = actor->y_position + 100.0f;
        pos.z = actor->z_position;
        top.z = pos.z;
        collision_get_actor_ground(&hit, actor);
        if (collision_find_ground(&top, 0, -10000.0f, &hit) != 0) {
            pos.y = hit.height;
            grounded = 1;
        } else {
            pos.y = actor->y_position;
            grounded = 0;
        }
        actor_take_hit(actor, 0x39, actor->facingAngle, -1);
        state.actor = actor;
        state.actorKey = actor->unique_id;
        state.width = 60.0f;
        state.remaining = 50.0f;
        state.alphaPhase = random_fraction() * 6.2831855f;
        state.impactStarted = 0;
        state.opaqueS = -2048.0f;
        state.transparentS = -2048.0f;
        state.opaquePhase = random_fraction() * 6.2831855f;
        state.transparentPhase = random_fraction() * 6.2831855f;
        state.light = NULL;
        state.glow = NULL;
        state.pendingSparks = 0.0f;
        state.hit = hit;
        state.soundHandle = sound_start_dynamic(0x69E, pos.x, pos.y, pos.z, 0x7D00, 0xBB8, 0x1F4, 0, 0, 0, 0, 0);
        if (grounded) {
            groundFlag = 1;
        } else {
            groundFlag = 0;
        }
        state.grounded = groundFlag;
        params.texture = 0x59;
        params.callbackSet = 0xB;
        params.modes = 0x5B1A;
        params.timer = 0x12C;
        params.frame = 0;
        params.frameSpeed = 0;
        params.red = 0xFF;
        params.green = 0;
        params.blue = 0;
        params.colorAlpha = 0xFF;
        params.alpha = 0xFF;
        params.width = 0.0f;
        params.height = 1500.0f;
        params.position = pos;
        params.unk_28 = gVectorZero;
        params.unk_34.y = 0.0f;
        params.flags = 0x24EC0008;
        params.intensity = 0xFF;
        params.unk_46 = 0;
        params.unk_47 = 6;
        params.visibility = 0;
        params.viewMask = 0xFF;
        params.groundMaterial = 0;
        params.fadeTime = 1;
        params.fadeRate = 0xFF;
        params.unk_34.x = 1.0f;
        params.unk_34.z = 1.0f;
        beam = beam_effect_create_with_colors(&params, (s32)&gActorStrikeBeamColors, 0, 0x2B, 0, 0x24, 0, 0, 0,
            0x5C, eventKey, group);
        if (beam != NULL) {
            ActorStrikeBeamState *data = (ActorStrikeBeamState *)(beam + 1);

            memcpy(data, &state, sizeof(state));
            {
                LightSettings light;
                s32 coords[3];

                light.flags = 2;
                light.updateCallback = 2;
                light.timer = 0x12C;
                light.callbackSet = 6;
                coords[0] = pos.x;
                coords[1] = pos.y;
                coords[2] = pos.z;
                data->light = light_effect_create_flicker_at(&light, coords, 0xFF, 0, 0, 0xFF, 0, 0, 0x17, eventKey,
                    group);
            }
            if (grounded) {
                BeamEffectParams glow;

                glow.texture = 3;
                glow.callbackSet = 0;
                glow.modes = 0x3103;
                glow.timer = 0x12C;
                glow.frame = 0;
                glow.frameSpeed = 0;
                glow.red = 0xFF;
                glow.green = 0;
                glow.blue = 0;
                glow.colorAlpha = 0xFF;
                glow.alpha = 0xFF;
                glow.width = 1.0f;
                glow.height = 1.0f;
                glow.position.x = pos.x;
                glow.position.y = pos.y + 5.0f;
                glow.position.z = pos.z;
                glow.unk_28 = gVectorZero;
                glow.unk_34.x = 1.0f;
                glow.unk_34.y = 1.0f;
                glow.unk_34.z = 1.0f;
                glow.flags = 0x04EC0008;
                glow.intensity = 0xFF;
                glow.unk_46 = 0;
                glow.unk_47 = 6;
                glow.visibility = 0;
                glow.viewMask = 0xFF;
                glow.groundMaterial = 0;
                glow.fadeTime = 1;
                glow.fadeRate = 0xFF;
                data->glow = beam_effect_create_on_ground_with_lights(&glow, (s32)&gBeamDefaultColors, 0, 0, 0, 0,
                    0, 50.0f, 50.0f, 0, (s32)hit.points, 0, 0, 0, 0, eventKey, group);
            }
        }
    }
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sinf(f32);
f32 math_sin(f32);
void *scorch_mark_create(f32, s32, void *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);
void actor_spark_burst_create(void *, s16, s16, u8, s32);
f32 math_wrap_two_pi(f32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);

s32 actor_strike_beam_update(BeamEffect *beam) {
    Actor *actor;
    ActorStrikeBeamState *state;
    f32 z;
    f32 x;
    f32 groundPosition[3];

    actor = *(Actor **)(beam + 1);
    if (actor != NULL) {
        state = (ActorStrikeBeamState *)(beam + 1);
        if (actor->interaction_state == 0 || actor->unique_id != state->actorKey) {
            state->actor = NULL;
            actor = NULL;
        }
        x = actor->x_position;
        z = actor->z_position;
    } else {
        state = (ActorStrikeBeamState *)(beam + 1);
        x = beam->position.x;
        z = beam->position.z;
    }
    if (actor != NULL) {
        actor_request_tint(actor, 0xFF, 0, 0, 0xFF, 0, 4);
        state->pendingSparks += (0.091000006f + random_fraction() * 0.07f) * gFrameTimeStep;
        while (state->pendingSparks > 1.0f) {
            actor_spark_burst_create(actor, random_u32() & 0xFF, random_u32() % 101 - 0x3F, beam->eventKey,
                                     beam->link.group);
            state->pendingSparks -= 1.0f;
        }
    }
    if (state->remaining > 20.0f) {
        beam->width = (50.0f - state->remaining) * 0.033333335f * state->width;
    } else if (state->remaining > 10.0f) {
        beam->width = state->width;
    } else {
        beam->width = state->remaining * 0.1f * state->width;
        if (state->impactStarted == 0) {
            if (actor != NULL) {
                actor_take_hit(actor, 0x16, actor->facingAngle, -1);
                sound_play(0x69D, 0x7D00, 0, 0, 0, beam->position.x, beam->position.y, beam->position.z, 500, 3000);
            }
            state->impactStarted = 1;
            explosion_rumble_create(&beam->position, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, beam->eventKey,
                                    beam->link.group);
            explosion_shake_views(&beam->position, 506.0f, 1013.0f, 0.0009871669f, 5, beam->eventKey, beam->link.group);
            if (state->grounded & 1) {
                groundPosition[0] = beam->position.x;
                groundPosition[1] = state->hit.height;
                groundPosition[2] = beam->position.z;
                scorch_mark_create(random_fraction() * 78.0f + 125.0f, (random_u32() % 76 + 0xB4) & 0xFF,
                                   state->hit.points, groundPosition, random_u32() % 207 + 0x12E, 0, 1, 0, 0, 0,
                                   beam->eventKey, 0);
                smoke_column_create(groundPosition, random_u32() % 80 + 0xF3, beam->eventKey, beam->link.group);
            }
        }
    }
    beam->alpha = sinf(state->alphaPhase) * 57.0f + 198.0f;
    state->alphaPhase += 0.28500003f * gFrameTimeStep;
    state->alphaPhase = math_wrap_two_pi(state->alphaPhase);
    state->opaquePhase += 0.10700001f * gFrameTimeStep;
    state->transparentPhase += -0.086f * gFrameTimeStep;
    state->opaquePhase = math_wrap_two_pi(state->opaquePhase);
    state->transparentPhase = math_wrap_two_pi(state->transparentPhase);
    state->opaqueS = math_sin(state->opaquePhase) * 1666.0f + -4633.0f;
    state->transparentS = math_sin(state->transparentPhase) * 1192.0f + 1242.0f;
    if (state->glow != NULL) {
        state->glow->width = state->glow->height = beam->width * 0.02f;
        state->glow->alpha = beam->alpha;
        state->glow->position.x = x;
        state->glow->position.z = z;
    }
    beam->position.x = x;
    beam->position.z = z;
    state->remaining -= gFrameTimeStep;
    if (state->remaining < 0.0f) {
        return 0;
    }
    return 1;
}
void actor_strike_beam_owner_event(BeamEffect *beam, EffectEvent *event, u8 code) {
    EffectOwner *owner;

    owner = (EffectOwner *)(beam + 1);
    if (code == 0x2D) {
        if ((s32)owner->actor == event->subject.address) {
            owner->actor = (struct Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
        } else if ((s32)owner->actor == event->unk_04.address) {
            EffectOwner *dst = owner;

            dst->actor = (struct Actor *)event->subject.address;
            dst->actorKey = event->unk_08;
        }
    } else if (code == 0) {
        s32 subject = event->subject.address;

        if ((subject == (s32)owner->actor) || (event->unk_04.key == owner->actorKey)) {
            owner->actor = 0;
        }
    }
}

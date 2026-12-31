#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_splashes_and_wakes.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

/* The joint of the actor that actor_create_foot_ripple takes the impact position from, for each of its four kinds.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gActorFootRippleJoints[4] = { 5, 10, 19, 23 };

s32 collision_find_second_list_ground(Vec3f *, u16, f32, void *);
void surface_splash_create(Vec3f *, void *, s32, s32, s32);

void actor_state_splash_ground_to_shallow(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;

        position.x = object->x_position;
        if (-9500.0f < object->waterY) {
            position.y = object->waterY + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 3, effect->eventKey,
                          effect->link.group);
        }
    }
}
void sound_start_at_actor(s32, s32, s32, s32, s32, void *);
void body_drip_stop_for_actor(void *);

void actor_state_splash_ground_to_deep(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;
        f32 height;

        position.x = object->x_position;
        height = object->waterY;
        if (-9500.0f < height) {
            position.y = height + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 3, effect->eventKey,
                          effect->link.group);
            sound_start_at_actor(0, 0x11, 0x5208, 0, 0, object);
        }
    }
    body_drip_stop_for_actor(object);
}

void actor_state_splash_air_to_shallow(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;
        f32 height;

        position.x = object->x_position;
        height = object->waterY;
        if (-9500.0f < height) {
            position.y = height + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 1, effect->eventKey,
                          effect->link.group);
            sound_start_at_actor(0, 0x11, 0x5208, 0, 0, object);
        }
    }
}
/* What the state effects of this unit keep for an actor. */
typedef struct ActorSurfaceEffects {
    u8 pad00[0x14];
    u8 *neckSpray;
    u8 *surfaceMark;            // a QuadEffect
    u8 *submergedDrips;
} ActorSurfaceEffects;

void actor_state_create_drip_on_ground_flag(Actor *, CollisionSurfaceHit *);

void actor_state_splash_air_to_deep(ActorStateEffect *effect) {
    Actor *object;
    Vec3f position;

    object = effect->actor;
    if ((object->extension == 0) || (object->extension->climbZone == 0)) {
        position.x = object->x_position;
        if (-9500.0f < object->waterY) {
            position.y = object->waterY + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 1,
                          effect->eventKey,
                          effect->link.group);
            sound_start_at_actor(0, 8, 0x6978, 0, 0, object);
        }
        actor_state_create_drip_on_ground_flag(object, &effect->ground);
        body_drip_stop_for_actor(object);
    }
}

void actor_state_splash_animation_to_shallow(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;
        f32 height;

        position.x = object->x_position;
        height = object->waterY;
        if (-9500.0f < height) {
            position.y = height + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 2, effect->eventKey,
                          effect->link.group);
            sound_start_at_actor(0, 0x11, 0x5208, 0, 0, object);
        }
    }
}
void actor_state_create_drip_on_ground_flag(Actor *, CollisionSurfaceHit *);

void actor_state_splash_animation_to_deep(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;
        f32 height;

        position.x = object->x_position;
        height = object->waterY;
        if (-9500.0f < height) {
            position.y = height + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 2, effect->eventKey,
                          effect->link.group);
            sound_start_at_actor(0, 8, 0x6978, 0, 0, object);
        }
    }
    actor_state_create_drip_on_ground_flag(object, &effect->ground);
    body_drip_stop_for_actor(object);
}

void actor_state_splash_leave_shallow(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;

        position.x = object->x_position;
        if (-9500.0f < object->waterY) {
            position.y = object->waterY + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 4, effect->eventKey,
                          effect->link.group);
        }
    }
}

void actor_state_splash_leave_deep(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;

        position.x = object->x_position;
        if (-9500.0f < object->waterY) {
            position.y = object->waterY + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 4, effect->eventKey,
                          effect->link.group);
        }
    }
}
void actor_state_effect_noop_8(s32 effect) {

}
void trail_effect_send_event(void *, u8);
void wake_trails_start(void *);

void actor_state_start_wake_at_surface(ActorStateEffect *effect) {
    Actor *actor;
    struct { Actor *actor; u8 key; } message;

    actor = effect->actor;
    message.actor = actor;
    message.key = effect->actorKey;
    trail_effect_send_event((s32 *)(s32)&message, 0xA);
    timed_effect_send_event((s32 *)(s32)&message, 0xA);
    wake_trails_start(effect);
}
void actor_state_stop_wake_off_surface(void) {
    wake_trails_stop();
}
void actor_state_stop_wake_when_still(void) {
    wake_trails_stop();
}
void actor_state_start_wake_on_motion(ActorStateEffect *effect) {
    Actor *actor;
    struct { Actor *actor; u8 key; } message;

    actor = effect->actor;
    message.actor = actor;
    message.key = effect->actorKey;
    trail_effect_send_event((s32 *)(s32)&message, 0xA);
    timed_effect_send_event((s32 *)(s32)&message, 0xA);
    wake_trails_start(effect);
}

void actor_state_create_drip_on_ground_flag(Actor *actor, CollisionSurfaceHit *ground) {
    struct {
        s32 field00;
        s32 field04;
        u8 field08;
        void *owner;
        s8 field10;
        Vec3f vector14;
        f32 field20;
        f32 field24;
        s16 field28;
        s8 field2A;
        s8 field2B;
        s8 field2C;
        s8 field2D;
    } packet;

    if (ground->flags & 1) {
        packet.field00 = 0;
        packet.field04 = 0;
        packet.field08 = actor->unique_id;
        packet.owner = actor;
        packet.field10 = 1;
        packet.vector14.x = 0.0f;
        packet.vector14.y = 0.0f;
        packet.vector14.z = 0.0f;
        packet.field20 = 25.0f;
        packet.field24 = 1.21244f;
        packet.field28 = 0x1E;
        packet.field2A = 0xE;
        packet.field2B = 2;
        packet.field2C = -1;
        packet.field2D = 0;
        blood_drip_create(&packet, 0, 0xFFU, 0);
    }
}
void *bubble_create_with_ground(f32 *, f32 *, f32, s32, s32, f32, s32, s32, s32, s32, s32);
f32 random_fraction();

void blood_drip_emit_in_water(f32 arg0, f32 arg1, f32 arg2, s32 arg3,
                   f32 arg4, s32 arg5, BloodDripEffect *arg6) {
    f32 position[3];
    f32 velocity[3];
    Actor *object;
    s32 reference;

    object = arg6->actor;
    if (object->waterY < arg1) {
        return;
    }
    if (actor_state_effect_get_ground(object, &reference) == 0) {
        reference = 0;
    }
    velocity[0] = 0.0f;
    velocity[1] = -(((random_fraction() * 196.0f) + 199.0f) * 0.001f * arg4);
    velocity[2] = 0.0f;
    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    bubble_create_with_ground(position, velocity, ((random_fraction() * 311.0f) + 454.0f) * 0.001f, 0x3F7901C1,
                   reference, (random_fraction() * 101.0f) + 101.0f,
                   (random_u32() % 31U) + 0x32,
                   (random_u32() % 101U) + 0x64, 1,
                   arg6->eventKey, arg6->link.group);
}
typedef struct {
    void *link;
    u8 active;
    u8 pad05[3];
    u32 angle;              // 1/256 turn in the top 16 bits
    u32 angleSpeed;
    f32 base;
    f32 amplitude;
} Game1D6E80SpawnLocals;

typedef struct {
    u8 id;
    u8 pad01[3];
    void *object;
    s8 field08;
    u8 pad09[3];
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s8 field24;
    u8 pad25;
    s16 field26;
    s16 field28;
    s16 field2A;
    u8 pad2C[2];
    s8 field2E;
    s8 field2F;
    s8 field30;
    u8 pad31[3];
    f32 field34;
    s8 field38;
    s8 field39;
} Game1D6E80SpawnDesc;


void *memcpy(void *, const void *, u32);
void *blood_spray_create(void *, s32);

void *actor_create_neck_blood_spray(Actor *arg0, ActorStateEffect *effect) {
    Game1D6E80SpawnDesc desc;
    BloodSprayEffect *result;
    Game1D6E80SpawnLocals link;

    link.link = effect;
    link.active = 1;
    desc.id = arg0->unique_id;
    desc.object = arg0;
    desc.field08 = 0xF;
    desc.field0C = -11.0f;
    desc.field10 = -2.0f;
    desc.field18 = -11.0f;
    desc.field1C = -2.0f;
    desc.field24 = 0;
    desc.field26 = 0x3C;
    desc.field28 = 0x3C;
    desc.field2A = 0x12C;
    desc.field2E = 1;
    desc.field2F = 0;
    desc.field30 = 1;
    desc.field38 = 1;
    desc.field39 = 0;
    link.angle = 0;
    link.angleSpeed = 0x11111;
    desc.field14 = 8.0f;
    desc.field20 = 20.0f;
    desc.field34 = 0.5f;
    link.base = 0.2f;
    link.amplitude = 0.3f;
    result = blood_spray_create(&desc, 0x18);
    if (result != 0) {
        memcpy(result + 1, &link, 0x18);
    }
    return result;
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 guRandom(void);

s32 blood_spray_update_with_sound(void *effect) {
    register BloodSprayEffect *object;

    object = effect;
    ((Game1D6E80SpawnLocals *)(object + 1))->angle = 0;
    if (random_u32() & 1) {
        sound_play(0xA, 0x55F0,
                      (s16)((guRandom() % 1200) - 0x258), 0, 0,
                      (s32)object->points[0].x,
                      (s32)object->points[0].y,
                      (s32)object->points[0].z, 0x1F4, 0x9C4);
    } else {
        sound_play(0xB, 0x55F0,
                      (s16)((guRandom() % 1200) - 0x258), 0, 0,
                      (s32)object->points[0].x,
                      (s32)object->points[0].y,
                      (s32)object->points[0].z, 0x1F4, 0x9C4);
    }
    return 1;
}
typedef struct {
    f32 scale;
    u8 modes0[4];
    f32 values0[4];
    u8 modes1[4];
    f32 values1[2];
    u8 pad24[4];
} Game1D6E80Extra;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);
f32 random_fraction(void);

typedef struct Game1D6E80Emitter { u8 pad00[0x74]; f32 speed; } Game1D6E80Emitter;
void blood_spray_emit_cloud(Vec3f *arg0, Vec3f *arg1,
                   s32 arg2, s32 arg3, f32 arg4, Game1D6E80Emitter *arg5) {
    SpriteEffectParams particle;
    SpriteEffect *result;
    Game1D6E80Extra extra;

    particle.texture = 0x2F;
    particle.modes = 0xC01;
    particle.geometrySet = 0x200005;
    particle.geometryClear = 0;
    particle.blue2 = 0;
    particle.green2 = 0;
    particle.red2 = 0;
    particle.colorAlpha = 0;
    particle.blue = 0;
    particle.green = 0;
    particle.red = 0;
    particle.frameSpeed = 0;
    particle.frame = 0;
    particle.intensity = 0xFF;
    particle.resizeTime = 0;
    particle.resizeRate = 0.0f;
    particle.flags = 0x1207;
    particle.primMode = 5;
    particle.envMode = 5;
    particle.updateCallback = 4;
    particle.expiredCallback = -1;
    particle.offset.x = 0.0f;
    particle.offset.y = 0.0f;
    particle.offset.z = 0.0f;
    particle.fadeTime = 0x14;
    particle.fadeRate = 0xC;
    extra.modes0[0] = 0;
    extra.modes0[1] = 0;
    extra.modes1[0] = 0;
    extra.modes1[1] = 0;
    extra.values0[2] = 3.5f;
    extra.values0[3] = 0.2857143f;
    particle.velocity.x = (arg1->x - arg0->x) * arg5->speed;
    particle.velocity.y = (arg1->y - arg0->y) * arg5->speed;
    particle.velocity.z = (arg1->z - arg0->z) * arg5->speed;
    particle.position = *arg0;
    particle.position.x += particle.velocity.x * arg4;
    particle.position.y += particle.velocity.y * arg4;
    particle.position.z += particle.velocity.z * arg4;
    if (random_u32() & 1) particle.flags |= 0x40;
    if (random_u32() & 1) particle.flags |= 0x80;
    particle.timer = (random_u32() % 51U) + 0x32;
    particle.alpha = (random_u32() % 101U) + 0x64;
    extra.scale = particle.halfWidth = particle.halfHeight = random_fraction() * 39.0f + 31.0f;
    extra.modes0[2] = (random_u32() % 5U) + 4;
    extra.modes0[3] = (random_u32() % 5U) + 4;
    extra.values0[0] = (random_fraction() * 0.25f + 0.15f) * extra.scale;
    extra.values0[1] = (random_fraction() * 0.25f + 0.15f) * extra.scale;
    extra.modes1[2] = (random_u32() % 5U) + 4;
    extra.modes1[3] = (random_u32() % 5U) + 4;
    extra.values1[0] = (random_fraction() * 0.1f + 0.08f) * extra.scale;
    extra.values1[1] = (random_fraction() * 0.1f + 0.08f) * extra.scale;
    particle.gravity = (random_fraction() * 70.0f + 73.0f) * 0.001f;
    result = sprite_effect_create_default(&particle, 2U, 0x28);
    if (result != 0) {
        memcpy(result + 1, &extra, 0x28U);
    }
}
/* Call context: effect_cos_byte: unique active project prototype */

f32 blood_spray_power_cosine(u8 *arg0) {
    Game1D6E80SpawnLocals *state = (Game1D6E80SpawnLocals *)((BloodSprayEffect *)arg0 + 1);
    f32 result;

    result = state->base + (state->amplitude * effect_cos_byte((state->angle >> 16) - 0x40));
    state->angle += state->angleSpeed * (u32)gFrameTicks;
    return result;
}
void *actor_create_neck_blood_spray(Actor *, struct ActorStateEffect *);
s32 actor_state_create_submerged_drips(s32, struct ActorStateEffect *);

void actor_state_request_submerged_effects(ActorStateEffect *stateEffect) {
    s32 actorAddress;
    ActorSurfaceEffects *slot;

    actorAddress = (s32)stateEffect->actor;
    slot = (ActorSurfaceEffects *)(stateEffect + 1);
    if (slot->neckSpray != NULL) {
        Game1D6E80SpawnLocals *spawn = (Game1D6E80SpawnLocals *)(slot->neckSpray + 0x80);

        spawn->active = 1;
    } else {
        slot->neckSpray = actor_create_neck_blood_spray((Actor *)actorAddress, stateEffect);
    }
    if (slot->submergedDrips != NULL) {
        Game1D6E80SpawnLocals *effect = (Game1D6E80SpawnLocals *)(slot->submergedDrips + 0x58);

        effect->active = 1;
    } else {
        slot->submergedDrips = (u8 *)actor_state_create_submerged_drips(actorAddress, stateEffect);
    }
}

void blood_spray_free_later_owned(BloodSprayEffect *effect) {
    ActorSurfaceEffects *surfaceEffects;

    surfaceEffects = (ActorSurfaceEffects *)(*(ActorStateEffect **)(effect + 1) + 1);
    surfaceEffects->neckSpray = 0;
    blood_spray_free_later(effect);
}

void blood_spray_free_owned(BloodSprayEffect *effect) {
    ActorSurfaceEffects *surfaceEffects;

    surfaceEffects = (ActorSurfaceEffects *)(*(ActorStateEffect **)(effect + 1) + 1);
    surfaceEffects->neckSpray = 0;
    blood_spray_free(effect);
}
s32 blood_spray_check_active(BloodSprayEffect *arg0) {
    s32 var_v1;

    var_v1 = 1;
    if (((Game1D6E80SpawnLocals *)(arg0 + 1))->active == 0) {
        var_v1 = 0;
    }
    ((Game1D6E80SpawnLocals *)(arg0 + 1))->active = 0U;
    return var_v1;
}
typedef struct Game1D6E80ImpactHit {
    f32 height;
    u8 geometry[0x20];
} Game1D6E80ImpactHit;

void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);
u8 liquid_get_level_kind(void);
s32 collision_search_ground(void *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);

void actor_create_foot_ripple(Actor *actor, s32 footIndex) {
    Vec3f joint;
    Game1D6E80ImpactHit hit;
    f32 height;
    Vec3f query;
    u8 color;
    Vec3f position;

    if (actor != 0 && actor->jointMatrices != NULL) {
        color = liquid_get_level_kind();
        matrix_get_position(actor->jointMatrices, gActorFootRippleJoints[(u8)footIndex], &joint);
        collision_get_actor_ground(&hit, actor);
        query.x = joint.x;
        height = joint.y + 50.0f;
        query.y = height;
        query.z = joint.z;
        if (collision_search_ground(&query, 0, height - 100.0f, &hit) != 0) {
            position.x = joint.x;
            position.y = hit.height;
            position.z = joint.z;
            liquid_ripple_create(color, 40.0f, 150, (s32)hit.geometry, &position.x, 255, 1);
            {
                LiquidTrailEmission config;
                LiquidTrailAngles angles;

                config.position = position;
                config.widthBase = 2.5f;
                config.widthRange = 1.55f;
                config.gravityBase = 0.791f;
                config.gravityRange = 0.20300001f;
                config.speedBase = 8.04f;
                config.speedRange = 3.4499998f;
                config.countBase = 3;
                config.countRange = 3;
                angles.yawRange = 255;
                angles.pitchBase = -64;
                angles.pitchRange = 26;
                angles.yawBase = 0;
                config.capacityBase = 3;
                config.capacityRange = 1;
                config.lifeBase = 30;
                config.lifeRange = 20;
                config.alphaBase = 155;
                config.alphaRange = 100;
                config.kind = color;
                config.chance = 0.0f;
                config.fadeOutStart = 16;
                config.fadeOutRate = 15;
                config.groundMaterial = 0;
                liquid_trail_emit(&angles, &config, &hit, 255, 1);
            }
        }
    }
}

s32 trail_motion_fade_by_sixteen(TrailEffect *trail) {
    s32 alphaLimit;
    TrailMotion *motion;

    motion = trail->data;
    alphaLimit = trail->timer;
    alphaLimit *= 0x10;
    if (alphaLimit >= 0x100) {
        alphaLimit = 0xFF;
    }
    if (alphaLimit < motion->alpha) {
        motion->alpha = alphaLimit;
    }
    return 1;
}
typedef struct ActorMark7State {
    void *owner;
    u8 request;
    f32 base;
    f32 range;
    f32 current;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    f32 interpolation;
} ActorMark7State;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void actor_state_request_surface_mark(ActorStateEffect *effect) {
    Actor *object;
    ActorSurfaceEffects *sub;

    object = effect->actor;
    sub = (ActorSurfaceEffects *)(effect + 1);
    if (sub->surfaceMark != NULL) {
        ActorMark7State *glow = (ActorMark7State *)((QuadEffect *)sub->surfaceMark + 1);

        glow->request = 1;
    } else {
        Vec3f position;
        QuadEffectParams descriptor;
        ActorMark7State state;
        f32 scale;
        u8 color;
        u32 thirdRandom;
        u32 secondRandom;
        u32 firstRandom;

        position.x = object->x_position;
        if (-9500.0f < object->waterY) {
            position.y = object->waterY + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            color = liquid_get_level_kind();
            position.y = effect->ground.height;
            scale = random_fraction() * 30.0f + 50.0f;
            state.owner = effect;
            state.request = 1;
            state.base = 26214.4f;
            state.range = 32768.0f;
            state.current = 0.0f;
            state.timer = 0;
            state.basePeriod = 10;
            state.periodRange = 10;
            state.interpolation = 0.231f;
            descriptor.frameSpeed = (s32)(state.base + state.range * 0.5f);
            descriptor.texture = 0x38;
            descriptor.flags = 0x60300;
            descriptor.timer = 0x12C;
            descriptor.frame = 0;
            descriptor.alpha = 0x96;
            descriptor.intensity = 0xFF;
            descriptor.red = gLiquidRippleColors[color][0];
            descriptor.green = gLiquidRippleColors[color][1];
            descriptor.blue = gLiquidRippleColors[color][2];
            descriptor.colorAlpha = 0xFF;
            descriptor.unk_18 = 0x440001;
            descriptor.unk_16 = 0;
            descriptor.unk_17 = 6;
            firstRandom = random_u32();
            secondRandom = random_u32();
            thirdRandom = random_u32();
            sub->surfaceMark = quad_effect_create_on_triangle(&descriptor, 7, 1, (s32)effect->ground.points,
                                     position.x, position.y, position.z, scale, scale,
                                     (u8)(firstRandom & 0xFF), (u8)(((thirdRandom & 1) * 2) + (secondRandom & 1)),
                                     0x20, 0xFF, 1);
            if (sub->surfaceMark != NULL) {
                memcpy((QuadEffect *)sub->surfaceMark + 1, &state, 0x20);
            }
        }
    }
}
f32 random_fraction();                                /* extern */

typedef struct {
    u8 pad0[4];
    u8 request;
    u8 pad5[3];
    f32 base;
    f32 range;
    f32 targetSpeed;
    s16 timer;
    s16 basePeriod;
    s16 periodRange;
    u8 pad1A[2];
    f32 interpolation;
} ActorMark7Timer;

s8 actor_state_update_surface_mark(QuadEffect *mark) {
    s8 requested;
    ActorMark7Timer *timer;

    requested = 1;
    timer = (ActorMark7Timer *)(mark + 1);
    if (timer->request == 0) {
        requested = 0;
    }
    timer->request = 0;
    timer->timer = timer->timer - gFrameTicks;
    if (timer->timer < 0) {
        timer->timer = timer->basePeriod + (random_u32() % (u32) (timer->periodRange + 1));
        timer->targetSpeed = timer->base + (timer->range * random_fraction());
    }
    mark->frameSpeed += (s32)((timer->targetSpeed - (f32)mark->frameSpeed) * timer->interpolation);
    return requested;
}

s32 actor_state_detach_surface_mark(QuadEffect *mark) {
    u8 (*owner)[0x58];

    owner = *(void **)(mark + 1);
    *(s32 *)((++owner)[0] + 0x18) = 0;
    *(void **)(mark + 1) = 0;
    mark->flags |= 2;
    quad_effect_set_callbacks(mark, 0, 0);
    return 0;
}

void actor_state_splash_submerge(ActorStateEffect *effect) {
    Actor *object;

    object = effect->actor;
    {
        Vec3f position;
        f32 height;

        position.x = object->x_position;
        height = object->waterY;
        if (-9500.0f < height) {
            position.y = height + 100.0f;
        } else {
            position.y = object->y_position + 150.0f;
        }
        position.z = object->z_position;
        if (collision_find_second_list_ground(&position, 0, position.y - 300.0f, &effect->ground) != 0) {
            position.y = effect->ground.height;
            surface_splash_create(&position, &effect->ground, 3, effect->eventKey,
                          effect->link.group);
            sound_start_at_actor(0, 0x11, 0x5208, 0, 0, object);
        }
    }
    actor_state_create_drip_on_ground_flag(object, &effect->ground);
}
void *memcpy(void *, const void *, u32);

typedef struct Game1D6E80SpawnPacket {
    void *field_00;
    s8 field_04;
    u8 pad05;
    s16 field_06;
    f32 field_08;
    s32 field_0C;
    s32 field_10;
    u8 field_14;
    u8 pad15[3];
    s32 field_18;
    s8 field_1C;
    u8 pad1D[3];
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    s16 field_34;
    s8 field_36;
    s8 field_37;
    s8 field_38;
    s8 field_39;
} Game1D6E80SpawnPacket;

s32 actor_state_create_submerged_drips(s32 actorAddress, ActorStateEffect *stateEffect) {
    Game1D6E80SpawnPacket packet;
    BloodDripEffect *result;

    packet.field_00 = stateEffect;
    packet.field_06 = 0;
    packet.field_04 = 1;
    packet.field_08 = *(f32 *)(actorAddress + 0x118);
    packet.field_0C = 0;
    packet.field_10 = 0;
    packet.field_14 = *(u8 *)(actorAddress + 0x3B);
    packet.field_18 = actorAddress;
    packet.field_1C = 1;
    packet.field_20 = 0.0f;
    packet.field_24 = 0.0f;
    packet.field_28 = 0.0f;
    packet.field_2C = 25.0f;
    packet.field_30 = 0.26497f;
    packet.field_34 = 0x12C;
    packet.field_36 = 0xA;
    packet.field_37 = 3;
    packet.field_38 = 0;
    packet.field_39 = 1;
    result = blood_drip_create(&packet.field_0C, 0xC, 0xFFU, 0);
    if (result != NULL) {
        memcpy(result + 1, &packet, 0xC);
    }
    return (s32)result;
}
typedef struct Game1D6E80BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} Game1D6E80BurstMotion;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);

/* The payload that actor_state_create_submerged_drips gives a drop. */
typedef struct SubmergedDripPayload {
    ActorStateEffect *state;
    u8 active;
    u8 unk_05;
    u16 sound;              // 0 for none
    f32 waterY;
} SubmergedDripPayload;

void blood_drip_emit_submerged_bubbles(f32 x, f32 y, f32 z, f32 arg3,
                  f32 arg4, f32 arg5, BloodDripEffect *drip) {
    SpriteEffectParams burst;
    SpriteEffect *spawned;
    Game1D6E80BurstMotion motion;
    burst.texture = 0x2F;
    burst.modes = 0xC01;
    burst.geometrySet = 0x200005;
    burst.geometryClear = 0;
    burst.blue2 = 0;
    burst.green2 = 0;
    burst.red2 = 0;
    burst.colorAlpha = 0;
    burst.blue = 0;
    burst.green = 0;
    burst.red = 0;
    burst.frameSpeed = 0;
    burst.frame = 0;
    burst.intensity = 0xFF;
    burst.resizeTime = 0;
    burst.resizeRate = 0.0f;
    burst.flags = 0x3207;
    burst.primMode = 5;
    burst.envMode = 5;
    burst.updateCallback = 4;
    burst.expiredCallback = -1;
    burst.position.x = x;
    burst.position.y = y;
    burst.offset.x = 0.0f;
    burst.offset.y = 0.0f;
    burst.offset.z = 0.0f;
    burst.fadeTime = 30;
    burst.fadeRate = 8;
    burst.position.z = z;
    motion.sourceScale = ((SubmergedDripPayload *)(drip + 1))->waterY;
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    motion.mode0 = 0;
    motion.mode1 = 0;
    motion.mode2 = 0;
    motion.mode3 = 0;
    burst.velocity.x = -arg3 * 0.2f;
    burst.velocity.y = 0.0f;
    burst.velocity.z = -arg5 * 0.2f;
    if (random_u32() & 1) burst.flags |= 0x40;
    if (random_u32() & 1) burst.flags |= 0x80;
    burst.timer = random_u32() % 51U + 106;
    burst.alpha = random_u32() % 101U + 100;
    motion.size = burst.halfWidth = burst.halfHeight = random_fraction() * 62.0f + 41.0f;
    motion.count0 = random_u32() % 5U + 4;
    motion.count1 = random_u32() % 5U + 4;
    motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.amount1 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.count2 = random_u32() % 5U + 4;
    motion.count3 = random_u32() % 5U + 4;
    motion.amount2 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    burst.gravity = (random_fraction() * 60.0f + 21.0f) * 0.001f;
    spawned = sprite_effect_create_default(&burst, 2, 0x28);
    if (spawned != NULL) memcpy(spawned + 1, &motion, 0x28);
}
s32 sound_play_with_pan(s32, s32, s32, s32, s32);
void sound_stop(s32, void *);

u8 blood_drip_update_submerged(BloodDripEffect *drip) {
    u8 result;
    SubmergedDripPayload *state;

    result = 1;
    state = (SubmergedDripPayload *)(drip + 1);
    if ((((SubmergedDripPayload *)(drip + 1))->sound != 0) &&
        ((gCameras->specialFlags & 1) == 0)) {
        sound_stop(state->sound, drip);
        state->sound = 0;
    } else if ((state->sound == 0) &&
               (gCameras->specialFlags & 1)) {
        state->sound = (s16)sound_play_with_pan(0x355, 0x7D00, 0x40, 0, 0);
    }
    if (state->active == 0) {
        result = 0;
    }
    state->active = 0;
    return result;
}
/* Call context: sound_stop: unique active project prototype */
/* Call context: blood_drip_free_later: unique active project prototype */
void sound_stop(s32, void *);

void blood_drip_free_later_submerged(void *drip) {
    SubmergedDripPayload *state;
    ActorSurfaceEffects *data;

    state = (SubmergedDripPayload *)((BloodDripEffect *)drip + 1);
    data = (ActorSurfaceEffects *)((ActorStateEffect *)*(void **)state + 1);
    if (((SubmergedDripPayload *)((BloodDripEffect *)drip + 1))->sound != 0) {
        sound_stop(state->sound, drip);
    }
    data->submergedDrips = 0;
    blood_drip_free_later(drip);
}
/* Call context: sound_stop: unique active project prototype */
/* Call context: blood_drip_free: unique active project prototype */

void blood_drip_free_submerged(void *drip) {
    SubmergedDripPayload *state;
    ActorSurfaceEffects *data;

    state = (SubmergedDripPayload *)((BloodDripEffect *)drip + 1);
    data = (ActorSurfaceEffects *)((ActorStateEffect *)*(void **)state + 1);
    if (((SubmergedDripPayload *)((BloodDripEffect *)drip + 1))->sound != 0) {
        sound_stop(state->sound, drip);
    }
    data->submergedDrips = 0;
    blood_drip_free(drip);
}
void actor_request_timed_effect_handler();

void actor_state_request_exit_timer(ActorStateEffect *effect) {
    actor_request_timed_effect_handler(effect->actor, 0, 4, effect);
}
typedef struct BodyDripEventParams {
    void *object;
    u8 value4;
    u8 pad5;
    s16 value6;
    s8 value8;
    s8 value9;
    s8 valueA;
} BodyDripEventParams;

void actor_state_create_body_drip(ActorStateEffect *effect) {
    Actor *object;
    BodyDripEventParams event;
    s32 actorId;

    object = effect->actor;
    actorId = object->id;
    if ((actorId == 0) || (actorId == 1) || (actorId == 2) || (actorId == 3) ||
        (actorId == 4) || (actorId == 0x96)) {
        event.object = object;
        event.value4 = object->unique_id;
        event.value6 = 0x12C;
        event.value8 = 0;
        event.value9 = 0;
        if (object->id == 0x96) {
            event.valueA = 3;
        } else {
            event.valueA = 0;
        }
        if (object->playerIndex != 0xFF) {
            object->extension->bodyDripTicks = 0x1F4;
        }
        body_drip_create(&event, 0, effect->eventKey, effect->link.group);
    }
}
void actor_callback_41_42_noop(s32 actor, s32 selector) {
}

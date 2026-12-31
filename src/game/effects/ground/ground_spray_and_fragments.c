#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/ground_spray_and_fragments.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct ExplosionFragmentModels {
    s32 kinds[3];
} ExplosionFragmentModels;

/* The three model ids of the fragments that actor_explode_into_fragments spawns, one of each.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ExplosionFragmentModels gExplosionFragmentModels = { { 108, 109, 110 } };

void *memcpy(void *, const void *, u32);
typedef struct Game1028F0D5440Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1028F0D5440Packet;

void actor_ground_spray_create(Actor *owner, u8 arg1, s32 group) {
    Game1028F0D5440Packet packet;
    TimedEffect *temp_v0;

    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.value = 0.0f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x38, -1, 0, 0x28, 0xC, (s32)arg1, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0xC);
    }
}
typedef struct Game1028F0Effect {
    u8 unk_00;
    u8 group;
    u8 unk_02[0xA];
    u8 unk_0C;
    u8 unk_0D;
    s16 unk_0E;
    u8 unk_10[0x18];
    Game1028F0D5440Packet state;
} Game1028F0Effect;

f32 random_fraction(void);
#define RAND_RANGE(min, range) ((min) + random_fraction() * (range))
void math_polar_to_xz(f32, f32, f32 *, f32 *);

void actor_ground_spray_update(Game1028F0Effect *arg0) {
    Game1028F0D5440Packet *state;
    Actor *owner;
    SpriteEffectParams particle;
    f32 cosA;
    f32 sinA;
    f32 px;
    f32 pz;
    const Vec3f *wind;
    u8 side;
    f32 t;
    f32 dir;
    f32 speed;
    s32 flags2;
    s32 flags1;

    owner = arg0->state.owner;
    state = &arg0->state;
    if (owner->interaction_state == 0 || owner->unique_id != state->type) {
        arg0->unk_0E = -1;
        return;
    }
    if (owner->heightAboveGround < 8.0f && (owner->groundMaterial & 0x1F) == 0xE) {
        state->value += RAND_RANGE(3.0000002f, 1) * gFrameTimeStep;
        if (state->value > 1.0f) {
            if (actor_get_reverse_velocity((struct ActorVelocityOwner *)owner, (u8 **)&wind) == 0) {
                wind = &gVectorZero;
            }
            math_polar_to_xz(owner->yaw * 0.017453292f, 1.0f, &sinA, &cosA);
            px = cosA;
            pz = -sinA;
            particle.texture = 0x28;
            particle.modes = 0x2203;
            particle.geometrySet = 0x200005;
            particle.red = 0xFF;
            particle.green = 0xFF;
            particle.blue = 0xFF;
            particle.colorAlpha = 0xFF;
            particle.red2 = 0xFF;
            particle.green2 = 0xFF;
            particle.blue2 = 0xFF;
            particle.geometryClear = 0;
            particle.frame = 0;
            particle.frameSpeed = 0;
            particle.intensity = 0xFF;
            particle.fadeTime = 5;
            particle.fadeRate = 0x33;
            particle.resizeTime = 1;
            particle.flags = 0x84C207;
            particle.primMode = 6;
            particle.envMode = 8;
            particle.updateCallback = -1;
            particle.expiredCallback = -1;
            particle.drawCallback = -1;
            particle.callbackSet = 0;
            particle.visibility = 0;
            particle.viewMask = 0xFF;
            particle.resizeRate = 1.0f;
            particle.offset.x = 0.0f;
            particle.offset.y = 0.0f;
            particle.offset.z = 0.0f;
            for (;;) {
                side = random_u32() & 1;
                t = random_fraction();
                speed = RAND_RANGE(6.0000005f, 2.907f);
                if (side) {
                    dir = 35.0f;
                } else {
                    dir = -35.0f;
                }
                particle.position.x = owner->x_position + px * dir - sinA * 180.0f * 0.5f + sinA * 180.0f * t;
                particle.position.y = owner->groundY;
                particle.position.z = owner->z_position + pz * dir - cosA * 180.0f * 0.5f + cosA * 180.0f * t;
                particle.velocity.x = (side ? speed : -speed) * px - wind->x * 0.564f;
                particle.velocity.y = 3.1560001f * speed;
                particle.velocity.z = (side ? speed : -speed) * pz - wind->z * 0.564f;
                particle.timer = random_u32() % 10U + 0x1F;
                particle.alpha = random_u32() % 76U + 0xB4;
                particle.halfWidth = particle.halfHeight = RAND_RANGE(111.0f, 364.0f);
                particle.gravity = RAND_RANGE(-2.111f, 0.157f);
                particle.flags &= ~0xC0;
                flags2 = (random_u32() & 1) ? 0x80 : 0;
                flags1 = (random_u32() & 1) ? 0x40 : 0;
                particle.flags |= flags1 | flags2;
                sprite_effect_create_with_ground(&particle, 1, NULL, 0, arg0->unk_0C, arg0->group);
                state->value -= 1.0f;
                if (!(state->value > 1.0f)) {
                    break;
                }
            }
        }
    }
}
void actor_ground_spray_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    Game1028F0D5440Packet *state;
    Actor *other;

    state = (Game1028F0D5440Packet *)(effect + 1);
    if ((eventId == 0) || (eventId == 0x2F) || (eventId == 3)) {
        other = payload->subject.actor;
        if ((other == state->owner) || (payload->unk_04.key == state->type)) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        if (state->owner == payload->subject.actor) {
            state->owner = payload->unk_04.actor;
            state->type = payload->unk_09;
        } else if (state->owner == payload->unk_04.actor) {
            state->owner = payload->subject.actor;
            state->type = payload->unk_08;
        }
    }
}
void actor_ground_spray_free_later(void *effect) {
    timed_effect_free_later(effect);
}
void actor_ground_spray_free(void *effect) {
    timed_effect_free(effect);
}
typedef struct FragmentRayHit {
    s16 unk_00;
    u8 unk_02[0x11];
    u8 hit;
} FragmentRayHit;

s32 actor_get_fragment_effect_profile_index(void *);
void sound_play_at_actor_overlap(u16, void *, s32, s32, s32);
void actor_hide_body(u8 *);
s32 vector_normalize(Vec3f *, Vec3f *, f32 *, f32 *);
s32 triangle_get_normal(void *, void *, void *, void *);
s32 vector_get_perpendiculars(f32 *, Vec3f *, Vec3f *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void explosion_scorch_create(s32, s32, u8, s32);
void fragment_explosion_create_expansion(f32 *, u8, s32);
void fragment_explosion_create_pulse(s32, u8, s32);
void ground_glow_create_random(s32, s32, u8, s32);
void fragment_explosion_flash_view(u8, u8, s32);

void actor_explode_into_fragments(Actor *owner, u8 eventKey, s32 group) {
    Vec3f center;
    Vec3f delta;
    Vec3f hitPos;
    FragmentRayHit info;
    f32 magnitude;
    f32 inverse;
    s32 surface;
    s32 profile;
    f32 dist;
    Vec3f normal;
    Vec3f axisA;
    Vec3f axisB;
    s32 found;
    ModelEffectParams spawn;
    f32 magnitudeA;
    f32 inverseA;
    f32 magnitudeB;
    f32 inverseB;
    f32 magnitudeN;
    f32 inverseN;
    ExplosionFragmentModels fragments;

    info.hit = 0;
    center.x = owner->x_position;
    center.y = owner->y_position + 50.0f;
    center.z = owner->z_position;
    delta.x = owner->x_position - owner->old_x_position;
    delta.y = owner->y_position - owner->old_y_position;
    delta.z = owner->z_position - owner->old_z_position;
    profile = actor_get_fragment_effect_profile_index(owner);
    if (profile == 0x63) {
        return;
    }
    if ((owner->groundMaterial & 0x1F) == 0xE) {
        sound_play_at_actor_overlap(0x434, owner, 0x7D00, 0x2BC, 0x7D0);
    } else {
        sound_play_at_actor_overlap(0x4C8, owner, -0x7D00, 0x2BC, 0x7D0);
    }
    sound_play_at_actor_overlap((random_u32() & 1) + 0x2B6, owner, 0x7D00, 0x3E8, 0xBB8);
    sound_play_at_actor_overlap((random_u32() & 3) + 0x2B1, owner, 0x7D00, 0x2BC, 0x7D0);
    explosion_large_shake(&center.x, eventKey, group);
    explosion_large_rumble(&center.x, eventKey, group);
    actor_hide_body((u8 *)owner);
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    found = vector_normalize(&delta, &delta, &magnitude, &inverse) ? 1 : 0;
    if (found != 0) {
        // RULE-EXCEPTION: block, declaring collision_cast_ray here opens a -g3 block that keeps mtc1 $zero,$f20 at 0x150D5C34 ahead of the call; the file-scope prototype scores 589
        s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

        if (collision_cast_ray(owner->old_x_position, owner->old_y_position, owner->old_z_position,
                          delta.x, delta.y, delta.z, NULL, &info.unk_00, &hitPos.x, &hitPos.y,
                          &hitPos.z, &dist, NULL, &surface, 0.0f) != 0 && dist < 397.0f) {
            info.hit = 1;
        }
    }
    // RULE-EXCEPTION: block, fallback is block-scoped from here; a function-scope fallback scores 815 (0x150D5C30 mtc1 $zero,$f20 becomes lbu $t4,0x19B($sp))
    {
        s32 fallback;

        fallback = 1;
        if (info.hit != 0) {
            fallback = 0;
            if (triangle_get_normal(&info, &axisA, &axisB, &normal) != 0) {
                // RULE-EXCEPTION: block, declaring vec3f_dot here closes a -g3 block after the negation, leaving the nop in the delay slot of b at 0x150D5D68; the file-scope prototype scores 265
                f32 vec3f_dot(Vec3f *, Vec3f *);

                vector_normalize(&axisA, &axisA, &magnitudeA, &inverseA);
                vector_normalize(&axisB, &axisB, &magnitudeB, &inverseB);
                vector_normalize(&normal, &normal, &magnitudeN, &inverseN);
                if (vec3f_dot(&normal, &delta) > 0.0f) {
                    normal.x = -normal.x;
                    normal.y = -normal.y;
                    normal.z = -normal.z;
                }
            } else {
                fallback = 1;
            }
        }
        if (fallback != 0) {
            if (found != 0) {
                normal.x = -delta.x;
                normal.y = -delta.y;
                normal.z = -delta.z;
                vector_get_perpendiculars(&normal.x, &axisA, &axisB);
            } else {
                normal.x = 0.0f;
                normal.z = 0.0f;
                axisA.y = 0.0f;
                axisA.z = 0.0f;
                axisB.x = 0.0f;
                axisB.y = 0.0f;
                normal.y = 1.0f;
                axisA.x = 1.0f;
                axisB.z = 1.0f;
            }
        }
        spawn.groundOffset = 1.0f;
        spawn.bounce = 1.0f;
        normal.x *= 1000.0f;
        normal.y *= 1000.0f;
        normal.z *= 1000.0f;
        spawn.xzScale = owner->xz_scale;
        spawn.yScale = owner->y_scale;
        spawn.scale.x = 1.0f;
        spawn.scale.y = 1.0f;
        spawn.scale.z = 1.0f;
        spawn.position = center;
        spawn.flags = 0x21E8;
        spawn.callbackSet = 0;
        spawn.visibility = 0;
        spawn.alpha = 0xFF;
        spawn.updateCallback = 8;
        spawn.updateCallback2 = 0;
        spawn.groundCallback = 0;
        spawn.secondListCallback = 0;
        spawn.wallCallback = 0;
        spawn.expiredCallback = 0;
        spawn.impactCallback = 0;
        spawn.matrixCallback = 2;
        spawn.lightMode = 1;
        spawn.actor = owner;
        spawn.actorKey = owner->unique_id;
        spawn.soundHandle = 0;
        spawn.rotationSpeed.y = 0.0f;
        // RULE-EXCEPTION: block, the loop locals' block starts at the copy at 0x150D5EC8 after sb $t8,0x140($sp).
        // Starting at fallback = 1 scores 120, at spawn.fadeTime 180 and at the first loop 300
        {
            f32 second;
            f32 first;
            s32 j;
            f32 speed;
            f32 second2;
            f32 first2;
            s32 i;
            fragments = gExplosionFragmentModels;
            spawn.fadeTime = 12;
            spawn.fadeRate = 21;
            for (j = 0; j < 3; j++) {
                speed = random_fraction() * 0.0132f + 0.0298f;
                math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 759.0f, &first, &second);
                spawn.velocity.x = (axisA.x * first + axisB.x * second + normal.x) * speed;
                spawn.velocity.y = (axisA.y * first + axisB.y * second + normal.y) * speed;
                spawn.velocity.z = (axisA.z * first + axisB.z * second + normal.z) * speed;
                spawn.rotation.x = random_fraction() * 360.0f;
                spawn.rotation.y = random_fraction() * 360.0f;
                spawn.rotation.z = random_fraction() * 360.0f;
                spawn.rotationSpeed.x = random_fraction() * 38.444f + -19.222f;
                spawn.rotationSpeed.z = random_fraction() * 38.444f + -19.222f;
                spawn.gravity = random_fraction() * 0.648f + -1.3970001f;
                spawn.timer = random_u32() % 21 + 30;
                spawn.modelIndex = fragments.kinds[j];
                model_effect_create(&spawn, 0, 0, 0, eventKey, group);
            }
            spawn.fadeTime = 12;
            spawn.fadeRate = 21;
            for (i = 2; i < gFragmentModelCounts[profile]; i++) {
                speed = random_fraction() * 0.02f + 0.0052f;
                math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 723.0f, &first2, &second2);
                spawn.velocity.x = (axisA.x * first2 + axisB.x * second2 + normal.x) * speed;
                spawn.velocity.y = (axisA.y * first2 + axisB.y * second2 + normal.y) * speed;
                spawn.velocity.z = (axisA.z * first2 + axisB.z * second2 + normal.z) * speed;
                spawn.rotation.x = random_fraction() * 360.0f;
                spawn.rotation.y = random_fraction() * 360.0f;
                spawn.rotation.z = random_fraction() * 360.0f;
                spawn.rotationSpeed.x = random_fraction() * 40.45f + -20.225f;
                spawn.rotationSpeed.z = random_fraction() * 40.45f + -20.225f;
                spawn.gravity = random_fraction() * 0.62600005f + -1.0890001f;
                spawn.timer = random_u32() % 41 + 40;
                spawn.modelIndex = gFragmentModelsByProfile[profile][i];
                model_effect_create(&spawn, 0, 0, 0, eventKey, group);
            }
            if (owner->camera != NULL && gViewLastIndex <= 0) {
                fragment_explosion_flash_view(owner->camera->viewIndex, eventKey, group);
            }
            if (info.hit != 0 && owner->camera != NULL) {
                if ((surface & 0x1F) == 0xE) {
                    ground_glow_create_random((s32)&info, (s32)&hitPos, eventKey, group);
                } else {
                    explosion_scorch_create((s32)&info, (s32)&hitPos, eventKey, group);
                }
            }
            fragment_explosion_create_pulse((s32)&center, eventKey, group);
            fragment_explosion_create_expansion(&center.x, eventKey, group);
        }
    }
}
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
f32 random_fraction();

void fragment_explosion_create_expansion(f32 *position, u8 eventKey, s32 group) {
    struct {
        f32 value;
        u32 random;
    } locals;

    locals.value = random_fraction();
    locals.random = random_u32();
    model_effect_create_expanding(position, (locals.value * 4.0f) + 15.0f, 1.37457f,
                 (f32)((locals.random % 56U) + 0xC8), 0.0f, eventKey, group);
}
void *model_effect_create_pulse(void *, f32, f32, f32, u8, s32);

void fragment_explosion_create_pulse(s32 position, u8 eventKey, s32 group) {
    f32 rand3;
    f32 rand2;
    f32 rand1;

    rand1 = random_fraction();
    rand2 = random_fraction();
    rand3 = random_fraction();
    model_effect_create_pulse((void *)position, (rand1 * 3.0f) + 8.0f,
                  (rand2 * 0.40300003f) + 1.3050001f,
                  (rand3 * 50.0f) + 100.0f, eventKey, group);
}

void particle_spread_init_six_stream_base(ParticleSpreadConfig *config, f32 *spread) {
    config->streamCountBase = 6;
    config->streamCountRange = 3;
    *spread = 1263.0f;
    config->speedBase = (f32) 0.089999996f;
    config->speedRange = (f32) 0.030299999f;
    config->sizeBase = 150.0f;
    config->sizeRange = 105.0f;
    config->growthBase = 396.0f;
    config->growthRange = 612.0f;
    config->countBase = 4;
    config->countRange = 3;
    config->scatterRadius = 25.0f;
    config->damping = (f32) 0.81200004f;
    config->gravityBase = -2.0f;
    config->gravityRange = (f32) 1.618f;
    config->lifeBase = 0x14;
    config->lifeRange = 0x1E;
    config->alphaBase = 0x64;
    config->alphaRange = 0x64;
    config->fadeSteps = 0xC;
    config->trackSteps = 0x14;
    if ((gViewLastIndex >= 2) || (gPlayerCountWithBots >= 8)) {
        config->callbackIndex = -1;
        return;
    }
    config->callbackIndex = 0;
}
void *ground_glow_create(f32, u8, s32, f32 *, s16, u8, u8, u8, s32);

void ground_glow_create_random(s32 triangle, s32 position, u8 eventKey, s32 group) {
    struct {
        f32 value;
        u32 random_value;
        u32 final_random;
    } locals;

    locals.value = random_fraction();
    locals.random_value = random_u32();
    locals.final_random = random_u32();
    ground_glow_create((locals.value * 100.0f) + 150.0f,
                  (locals.random_value % 71U) + 0x82,
                  triangle, (f32 *)position, (locals.final_random % 31U) + 0x32,
                  0, 1, (u32)eventKey, group);
}
void view_color_flash_create(u8, u8, u8, s32, s16, u8, u8, s32);

void fragment_explosion_flash_view(u8 view, u8 eventKey, s32 group) {
    u32 time;
    u32 value;

    value = random_u32();
    time = random_u32();
    view_color_flash_create(0xFF, 0xFF, 0xFF, ((value % 56U) + 0xC8) & 0xFF, (time % 6U) + 0x19, (s32) view,
                            (s32) eventKey, group);
}

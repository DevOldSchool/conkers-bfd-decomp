#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/actor_gunfire.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct GunfireScreenTarget {
    u8 side;
    Camera *camera;
} GunfireScreenTarget;

s32 *actor_find_rider(s32);
f32 random_fraction(void);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void vec3f_cross(void *, void *, void *);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8,
                    u8, s8, s32, f32, u8, s8, s32, u8, s32);
void *muzzle_flash_create(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void screen_effect_send_event(s32, u8);

void actor_gunfire_shoot(Actor *gun, u8 side, f32 initialTicks, u8 skipRider, u8 eventKey, s32 group) {
    static const u8 sOffsetGunJoints[2] = { 5, 7 };
    static const Vec3f sOffsetGunMuzzles[2] = { { 13.0f, 0.0f, 200.0f }, { -13.0f, 0.0f, 200.0f } };
    static const Vec3f sOffsetGunTargets[2] = { { 13.0f, 0.0f, 300.0f }, { -13.0f, 0.0f, 300.0f } };
    static const Vec3f sOffsetGunPlaneSides[2] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const Vec3f sOffsetGunPlaneTops[2] = { { 13.0f, 50.0f, 220.0f }, { -13.0f, 50.0f, 220.0f } };
    static const u8 sCenteredGunJoints[2] = { 3, 2 };
    static const Vec3f sCenteredGunMuzzles[2] = { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, 200.0f } };
    static const Vec3f sCenteredGunTargets[2] = { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 300.0f } };
    static const Vec3f sCenteredGunPlaneSides[2] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const Vec3f sCenteredGunPlaneTops[2] = { { 0.0f, 50.0f, 220.0f }, { 0.0f, 50.0f, 220.0f } };
    Actor *rider;
    u8 aiming;
    Vec3f position;
    Vec3f target;
    Vec3f hit;
    Vec3f direction;
    Vec3f planeSide;
    Vec3f planeTop;
    f32 *inputs[3];
    f32 *outputs[3];
    s32 transform;
    Vec3f offset;

    // RULE-EXCEPTION: always-false test, the reference compares the u8 side with zero (bltz $v0 at 0x150FB8F0);
    // without it the score is 2365
    if (gun == NULL || side < 0 || side >= 2) {
        return;
    }
    if (skipRider) {
        rider = NULL;
        aiming = 0;
    } else {
        rider = (Actor *)actor_find_rider((s32)gun);
        if (rider == NULL || rider->extension == NULL) {
            return;
        }
        if (rider->extension->firstPersonView) {
            aiming = 1;
        } else {
            aiming = 0;
        }
    }
    if (gun->jointMatrices == NULL) {
        return;
    }
    if (gun->id == 0x23) {
        inputs[0] = (f32 *)&sCenteredGunMuzzles[side];
        if (aiming) {
            inputs[1] = (f32 *)&sCenteredGunPlaneSides[side];
        } else {
            inputs[1] = (f32 *)&sCenteredGunTargets[side];
        }
        inputs[2] = (f32 *)&sCenteredGunPlaneTops[side];
        transform = (s32)&gun->jointMatrices[sCenteredGunJoints[side]];
    } else {
        offset.x = (13.0f - (1.0f + random_fraction() * 6.0f)) * (side ? -1 : 1);
        offset.y = sOffsetGunTargets[side].y;
        offset.z = sOffsetGunTargets[side].z;
        inputs[0] = (f32 *)&sOffsetGunMuzzles[side];
        if (aiming) {
            inputs[1] = (f32 *)&sOffsetGunPlaneSides[side];
        } else {
            inputs[1] = &offset.x;
        }
        inputs[2] = (f32 *)&sOffsetGunPlaneTops[side];
        transform = (s32)&gun->jointMatrices[sOffsetGunJoints[side]];
    }
    outputs[0] = &position.x;
    if (aiming) {
        outputs[1] = &planeSide.x;
    } else {
        outputs[1] = &target.x;
    }
    outputs[2] = &planeTop.x;
    matrix_transform_offsets(inputs, outputs, transform, aiming ? 3 : 2);
    if (aiming) {
        Vec3f normal;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 t;
        Vec3f *point;

        point = &rider->extension->viewOrigin;
        planeSide.x -= position.x;
        planeSide.y -= position.y;
        planeSide.z -= position.z;
        planeTop.x -= position.x;
        planeTop.y -= position.y;
        planeTop.z -= position.z;
        vec3f_cross(&planeSide, &planeTop, &normal);
        dx = position.x - point->x;
        dy = position.y - point->y;
        dz = position.z - point->z;
        t = (normal.x * dx + normal.y * dy + normal.z * dz) /
            (normal.x * rider->extension->viewDirection.x + normal.y * rider->extension->viewDirection.y +
             normal.z * rider->extension->viewDirection.z);
        hit.x = point->x + t * rider->extension->viewDirection.x;
        hit.y = point->y + t * rider->extension->viewDirection.y;
        hit.z = point->z + t * rider->extension->viewDirection.z;
        direction.x = rider->extension->viewDirection.x;
        direction.y = rider->extension->viewDirection.y;
        direction.z = rider->extension->viewDirection.z;
    } else {
        target.x -= position.x;
        target.y -= position.y;
        target.z -= position.z;
    }
    // RULE-EXCEPTION: block scope, mask and endSlot have homes (0x12F, 0x12E) just below the locals of the aiming arm
    // above, so they are declared after them; declared at the top of the function the frame is 0x1D0 instead of 0x1C8
    {
        u8 mask;
        s8 endSlot;

        if (!aiming || rider->camera == NULL) {
            mask = 0xFF;
        } else {
            // RULE-EXCEPTION: compiler-deleted & 0xFF (as in bullet_end_impact_except_owner_view), without it here and for flashMask below
            // the temporaries are renumbered and the score is 1695
            mask = ~(1U << rider->camera->viewIndex) & 0xFF;
        }
        if (gLevel == LEVEL_WMP_TUNNELS || gLevel == LEVEL_W2_MACHINEGUNNEST) {
            endSlot = 5;
        } else {
            endSlot = 4;
        }
        bullet_create(&position, aiming ? NULL : &target, aiming ? (s32)&hit : 0,
                      aiming ? &direction : NULL, aiming ? 1 : 0, 0, 252.0f, 0.003968254f,
                      random_fraction() * 20.0f + 75.0f, random_fraction() * 250.0f + 502.0f, 50.0f,
                      random_u32() % 31U + 0xE1, rider != NULL ? (u8 *)rider : (u8 *)gun, 1, 1,
                      gMultiplayer ? 0 : 1, 0x32, 0, 1, endSlot, 0x2C, initialTicks, mask, 0, 0, eventKey, group);
    }
    if ((gun->hiddenViews & 0xF) != 0xF) {
        if (!(random_u32() & 7)) {
            LightSettings light;
            s32 lightPosition[3];

            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 5U + 4;
            light.callbackSet = 0;
            lightPosition[0] = position.x;
            lightPosition[1] = position.y;
            lightPosition[2] = position.z;
            light_effect_create(&light, lightPosition, random_u32() % 31U + 0x46, 0xFF, 0xFF, 0xFF,
                          0xFF, 0, 0, eventKey, group);
        }
        if (!(random_u32() & 1)) {
            f32 values[2];
            u8 flashMask;

            values[1] = random_fraction() * 2.4350002f + 3.5340002f;
            values[0] = random_fraction() * 43.4f + 48.4f;
            if (!aiming || rider->camera == NULL) {
                flashMask = 0xFF;
            } else {
                flashMask = ~(1U << rider->camera->viewIndex) & 0xFF;
            }
            muzzle_flash_create((s32)gun,
                          gun->id == 0x23 ? sCenteredGunJoints[side] : sOffsetGunJoints[side],
                          (Vec3f *)(gun->id == 0x23 ? &sCenteredGunMuzzles[side] : &sOffsetGunMuzzles[side]),
                          (Vec3f *)(gun->id == 0x23 ? &sCenteredGunTargets[side] : &sOffsetGunTargets[side]),
                          values, random_u32() % 3U + 4, random_u32() % 101U + 0x9B,
                          random_fraction() * 1012.0f + 1497.0f, (s32)&position, flashMask, 0, -1,
                          eventKey, group);
        }
    }
    if (aiming && rider->camera != NULL) {
        ScreenEffectParams sprite;
        GunfireScreenTarget pair;

        if (side) {
            sprite.x = -59.0f;
        } else {
            sprite.x = 59.0f;
        }
        sprite.y = 68.0f;
        sprite.halfWidth = random_fraction() * 20.0f + 40.0f;
        sprite.halfHeight = random_fraction() * 20.0f + 80.0f;
        sprite.texture = 0x80;
        sprite.timer = (random_u32() & 3) + 5;
        // RULE-EXCEPTION: flag spelling, | 0x39 renumbers the temporaries (ori $t4,$v1,0x39 at 0x150FC248) and scores
        // 2020; | 1 | 0x38 and | 1 | 8 | 0x30 also 2020; the reverse order of the four bits also scores 0
        sprite.flags = (side ? 2 : 0) | 1 | 8 | 0x10 | 0x20;
        sprite.fadeTime = 3;
        sprite.fadeRate = 0x55;
        sprite.eventCallback = 0;
        sprite.env[0] = 0xFF;
        sprite.env[1] = 0xFF;
        sprite.env[2] = 0xFF;
        sprite.env[3] = random_u32() % 56U + 0xC8;
        sprite.prim[0] = 0xFF;
        sprite.prim[1] = 0xFF;
        sprite.prim[2] = 0xFF;
        sprite.prim[3] = 0xFF;
        sprite.intensity = 0xFF;
        sprite.renderFlags = 0;
        sprite.geometrySet = 0x200004;
        sprite.geometryClear = 0x1F0601;
        sprite.renderMode = 3;
        sprite.combineMode = 0x22;
        sprite.renderFlags2 = 0x80;
        sprite.renderFlags3 = 0x20;
        sprite.primMode = 0;
        sprite.envMode = 7;
        sprite.view = rider->camera->viewIndex;
        screen_effect_create(&sprite, 0, 0, 0, 0, 0, group);
        pair.side = side;
        pair.camera = rider->camera;
        screen_effect_send_event((s32)&pair, 0x37);
    }
}

/* Call context: bullet_create_surface_effects: unique active project prototype */
void bullet_create_surface_effects(void *, f32, f32, f32, f32, u8, u8, u8);

/* What bullet_create (bullet_motion_and_hits) puts behind its beam, 0xB0 bytes, as far as it is used here. */
typedef struct BulletOwnerState {
    u8 unk_00[0x90];
    Actor *owner;       // who fired it
    u8 ownerId;             // the unique_id of owner
} BulletOwnerState;

void bullet_end_impact_except_owner_view(BeamEffect *bullet) {
    u8 beamMask;
    Actor *owner;
    ActorExtension *extension;
    Camera *camera;

    owner = ((BulletOwnerState *)(bullet + 1))->owner;
    if ((owner == 0) || (owner->interaction_state == 0) || (owner->id == 0xFF) ||
         (owner->unique_id != ((BulletOwnerState *)(bullet + 1))->ownerId) ||
         (extension = owner->extension, (extension == 0)) || (extension->computerControlled != 0) ||
         (owner->playerIndex == 0xFF) || (camera = owner->camera, (camera == 0))) {
        beamMask = 0xFF;
    } else {
        beamMask = ~(1U << camera->viewIndex) & 0xFF;
    }
    bullet_create_surface_effects(bullet, 1.0f, 1.0f, 0.6f, 0.0f, 0xFF, 0xFF, beamMask);
}

typedef struct GunfireState {
    Actor *gun;
    u8 gunId;
    u8 unk_5[3];
    f32 shotCountdown;
    u8 side;
    u8 skipRider;
    u8 unk_E[2];
    void *cameraShake;
    s16 rumbleCountdown;
    s8 viewIndex;
    u8 unk_17;
    Actor *rider;
    u8 riderId;
    u8 animationId;
    u8 unk_1E[2];
} GunfireState;

typedef struct GunfireShakeParams {
    u8 flags;
    s8 updateCallback;
    s8 scaleCallback;
    u8 unk_3;
    s16 lifetime;
    u8 view;
    u8 unk_7;
    f32 offsetX, offsetY, offsetZ, pitch, yaw, roll;
    f32 offsetRateX, offsetRateY, offsetRateZ, pitchRate, yawRate, rollRate;
} GunfireShakeParams;

void *memcpy(void *, const void *, u32);
void *camera_shake_effect_allocate(u8 *, s32, u8, s32);

void actor_gunfire_create(Actor *gun, Actor *rider, u8 skipRider, u8 animationId) {
    GunfireState fire;
    u8 *object;
    Camera *camera;
    GunfireShakeParams effect;
    GunfireState *result;

    fire.gun = gun;
    fire.gunId = gun->unique_id;
    fire.shotCountdown = 0.0f;
    fire.side = 0;
    fire.skipRider = skipRider;
    fire.cameraShake = 0;
    fire.rumbleCountdown = 0;
    fire.animationId = animationId;
    if (rider != 0 && (camera = rider->camera) != 0) {
        fire.viewIndex = camera->viewIndex;
    } else {
        fire.viewIndex = -1;
    }
    fire.rider = rider;
    if (rider != 0) {
        fire.riderId = rider->unique_id;
    } else {
        fire.riderId = 0xFF;
    }
    object = timer_callback_object_create(0x12C, -1, 0x27, -1, 0, 0x25, 0x20, 0xFF, 1);
    result = (GunfireState *)((u32)object + 0x28U);
    if (object != 0) {
        memcpy(result, &fire, 0x20);
        if (rider != 0 && rider->camera != 0) {
            effect.flags = 4;
            effect.updateCallback = -1;
            effect.scaleCallback = -1;
            effect.lifetime = 0x12C;
            effect.view = rider->camera->viewIndex;
            effect.offsetX = 12.0f;
            effect.offsetY = 20.0f;
            effect.offsetZ = 19.0f;
            effect.pitch = 0.1977f;
            effect.yaw = 0.2346f;
            effect.roll = 0.1586f;
            effect.offsetRateX = 0.569f;
            effect.offsetRateY = 0.72f;
            effect.offsetRateZ = 1.149f;
            effect.pitchRate = 1.8865999f;
            effect.yawRate = 1.9912f;
            effect.rollRate = 1.2549f;
            result->cameraShake = camera_shake_effect_allocate((u8 *)&effect, 0, 0xFF, 1);
        }
    }
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void actor_gunfire_update(TimedEffect *effect) {
    Actor *gun;
    GunfireState *fire;
    RumbleEffectParams event;
    ActorExtension *riderExtension;

    gun = *(Actor **)(effect + 1);
    if (gun->interaction_state == 0 ||
        (fire = (GunfireState *)(effect + 1), gun->id == 0xFF) ||
        gun->unique_id != fire->gunId || gCutsceneState[0] == 1) {
        effect->timer = -1;
        return;
    }
    if (gun->animationId.uh != fire->animationId) {
        effect->timer = -1;
        return;
    }
    fire->shotCountdown -= gFrameTimeStep;
    if (fire->shotCountdown < 0.0f) {
        do {
            actor_gunfire_shoot(gun, fire->side, -fire->shotCountdown, fire->skipRider,
                           effect->eventKey, effect->link.group);
            fire->side ^= 1;
            if (fire->rider != 0) {
                riderExtension = fire->rider->extension;
                if (riderExtension != 0) {
                    riderExtension->attackCount += 1;
                }
            }
            fire->shotCountdown += 4.0f + random_fraction() * 4.0f;
        } while (fire->shotCountdown < 0.0f);
    }
    if (fire->viewIndex != -1) {
        fire->rumbleCountdown -= gFrameTicks;
        if (fire->rumbleCountdown < 0) {
            event.flags = 1;
            random_u32();
            event.timer = 0x1E;
            event.viewMask = 1 << fire->viewIndex;
            event.strength = (random_u32() % 6U) + 3;
            event.updateCallback = -1;
            rumble_effect_create(&event, 0, effect->eventKey, effect->link.group);
            random_u32();
            fire->rumbleCountdown = 0xFA;
        }
    }
}

void actor_gunfire_event(TimedEffect *effect, EffectEvent *event, u8 eventId) {
    GunfireState *state = (GunfireState *)(effect + 1);
    s32 current;

    if (eventId == 0) {
        s32 first;
        s32 uniqueId;

        first = event->subject.address;
        current = (s32)state->gun;
        if ((current == first) ||
            ((uniqueId = event->unk_04.key) == state->gunId)) {
            effect_destroy(effect);
            return;
        }
        current = (s32)state->rider;
        if ((current != 0) &&
            ((first == current) || (uniqueId == state->riderId))) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        s32 first;
        s32 second;

        first = event->subject.address;
        current = (s32)state->gun;
        if (first == current) {
            state->gun = (Actor *)event->unk_04.address;
            state->gunId = event->unk_09;
            return;
        }
        second = event->unk_04.address;
        if (second == current) {
            state->gun = (Actor *)first;
            state->gunId = event->unk_08;
            return;
        }
        current = (s32)state->rider;
        if (current != 0) {
            if (first == current) {
                state->rider = (Actor *)second;
                state->riderId = event->unk_09;
                return;
            }
            if (second == current) {
                state->rider = (Actor *)first;
                state->riderId = event->unk_08;
            }
        }
    }
}

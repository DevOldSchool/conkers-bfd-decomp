#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/gunfire_and_explosion_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct Game200930ResourceSlots {
    s32 entries[4];
} Game200930ResourceSlots;

void memory_set_tag(void *, s32);

u16 sound_start_at_position(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 random_fraction(void);
void *bullet_hole_create(f32, u8, void *, f32 *, s16, u8, u8, s32, u8, s32);
void * model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void vector_to_yaw_pitch(void *, f32 *, f32 *);
s32 placed_object_allows_surface_mark(s32);

void colored_trail_emit(ColoredTrailEmission *, u8, s32);
s32 sound_callback_play_delayed_runtime(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

typedef struct ShotModelParams {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    Vec3f rotation;
    f32 scale[3];
    Vec3i position;
    f32 velocity[3];
    Vec3f rotationSpeed;
    f32 gravity;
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
    void *actor;
    u8 actorKey;
    u8 unk_71;
    s16 fadeTime;
    s16 fadeRate;
} ShotModelParams;

typedef struct ShotImpactSurface {
    s16 words[9];
} ShotImpactSurface;
typedef struct ShotImpactMotion {
    s16 timer;
    u8 unk_2[2];
    f32 angle;
    f32 rate;
    f32 amplitude;
} ShotImpactMotion;

typedef struct ShotImpactModel {
    u8 unk_0[0x170];
    ShotImpactMotion motion;
} ShotImpactModel;

void shot_create_surface_impact(f32 *origin, f32 *direction, void *triangle, u8 kind, u8 eventKey, s32 group) {
    Vec3f position;
    ShotImpactSurface surface;
    u8 hasSurface;
    s32 objectIndex;
    u8 allowMark;
    s32 modelIndex;
    s32 scatter;

    if (kind >= 6) {
        return;
    }
    switch (kind) {
    case 4:
        modelIndex = 0xC;
        break;
    case 2:
        modelIndex = 0x57;
        break;
    case 3:
        modelIndex = 0x58;
        break;
    case 0:
        modelIndex = 0x34;
        break;
    case 1:
        modelIndex = 0x4D;
        break;
    case 5:
    default:
        modelIndex = 0;
        break;
    }
    if (triangle == 0) {
        void *hitObject;
        f32 hitDistance;

        if (collision_cast_ray(origin[0] - direction[0], origin[1] - direction[1], origin[2] - direction[2],
             direction[0], direction[1], direction[2], &hitObject, &surface.words[0], &position.x, &position.y,
             &position.z, &hitDistance, &objectIndex, 0, 0.0f) != 0) {
            hasSurface = 1;
        } else {
            hasSurface = 0;
            objectIndex = -1;
        }
    } else {
        objectIndex = -1;
        position = *(Vec3f *)origin;
        surface = *(ShotImpactSurface *)triangle;
        hasSurface = 1;
    }
    allowMark = placed_object_allows_surface_mark(objectIndex);
    if ((random_u32() & 1) || (allowMark == 0)) {
        scatter = 1;
    } else {
        scatter = 0;
    }
    if (kind == 1) {
        s32 sound;

        if (scatter != 0) {
            sound = (random_u32() % 3U) + 0x459;
            if (gViewLastIndex == 0) {
                sound_start_dynamic(sound, (s16)origin[0], (s16)origin[1], (s16)origin[2], 0x4000, 0x4B0, 0x320,
                                    sound_callback_play_delayed_runtime, 0x28, 0, 0, 0);
                sound = 0x106;
            }
        } else {
            sound = 0xB0;
        }
        sound_start_at_position(0, sound, 0x6590U, (s16)((random_u32() % 500U) - 0xFA), 0, 0, (s32)origin[0],
                                (s32)origin[1], (s32)origin[2], 0x1F4, 0x320);
    }
    if (random_fraction() < gEffectViewScale) {
        ColoredTrailEmission emitter;
        s32 detail;

        detail = gEffectViewShift;
        emitter.countBase = 5 >> detail;
        emitter.countRange = 4 >> detail;
        emitter.position = *(Vec3f *)origin;
        emitter.widthBase = 8.25f;
        emitter.widthRange = 5.8599997f;
        emitter.gravityBase = 0;
        emitter.gravityRange = 0;
        emitter.speedBase = 7.0f;
        emitter.speedRange = 16.0f;
        emitter.yawBase = 0;
        emitter.yawRange = 0xFF;
        emitter.pitchBase = -0x3D;
        emitter.pitchRange = 0x50;
        emitter.capacityBase = 3;
        emitter.capacityRange = 1;
        emitter.lifeBase = 0xC;
        emitter.lifeRange = 0xA;
        emitter.trailFlags = 1;
        emitter.motionFlags = 4;
        emitter.primMode = 2;
        emitter.envMode = 3;
        emitter.secondColorBase[0] = 0xFF;
        emitter.secondColorBase[1] = 0xFF;
        emitter.secondColorBase[2] = 0xFF;
        emitter.secondColorBase[3] = 0xFF;
        emitter.secondColorRange[0] = 0;
        emitter.secondColorRange[1] = 0;
        emitter.secondColorRange[2] = 0;
        emitter.secondColorRange[3] = 0;
        emitter.colorBase[0] = 0xFF;
        emitter.colorBase[1] = 0xFF;
        emitter.colorBase[2] = 0xFF;
        emitter.colorBase[3] = 0xFF;
        emitter.colorRange[0] = 0;
        emitter.colorRange[1] = 0;
        emitter.colorRange[2] = 0;
        emitter.colorRange[3] = 0;
        emitter.intensityBase = 0xFF;
        emitter.intensityRange = 0;
        emitter.renderMode = 1;
        emitter.combineMode = 0x24;
        emitter.geometrySet = 0x200005;
        emitter.geometryClear = 0x60600;
        emitter.fadeOutStart = 0xA;
        emitter.fadeOutRate = 0x19;
        emitter.widthDecayStart = 1;
        emitter.widthDecayPaused = 0;
        emitter.widthDecayFactor = 1.0f;
        emitter.pointCallback = -1;
        emitter.lengthCallback = 0;
        emitter.unk_72 = -1;
        emitter.unk_73 = -1;
        colored_trail_emit(&emitter, eventKey, group);
    }
    if ((modelIndex != 0) && (gViewLastIndex < 2)) {
        ShotModelParams packet;

        packet.position = *(Vec3i *)origin;
        vector_to_yaw_pitch(direction, &packet.rotation.y, &packet.rotation.x);
        packet.unk_00 = 1.0f;
        packet.unk_04 = 1.0f;
        packet.unk_08 = packet.unk_0C = 0.65f;
        packet.rotation.z = 0;
        packet.scale[0] = 1.0f;
        packet.scale[1] = 1.0f;
        packet.scale[2] = 1.0f;
        packet.modelIndex = modelIndex;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.groundCallback = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.matrixCallback = 2;
        packet.unk_6A = 0;
        packet.actor = NULL;
        packet.actorKey = 0;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        if (scatter != 0) {
            Vec3f normal;
            f32 sp80;
            f32 sp7C;
            f32 speed;

            if (vector_normalize(direction, &normal.x, &sp80, &sp7C) != 0) {
                speed = (random_fraction() * 12.0f) + 3.0f;
                packet.timer = (random_u32() % 11U) + 0x1E;
                packet.velocity[0] = -normal.x * speed;
                packet.velocity[1] = -normal.y * speed;
                packet.velocity[2] = -normal.z * speed;
                packet.rotationSpeed.x = ((random_fraction() * 203280.0f) + -101640.0f) * 0.0001f;
                packet.rotationSpeed.y = ((random_fraction() * 203280.0f) + -101640.0f) * 0.0001f;
                packet.rotationSpeed.z = ((random_fraction() * 203280.0f) + -101640.0f) * 0.0001f;
                packet.gravity = ((random_fraction() * 449.0f) + -744.0f) * 0.001f;
                packet.flags = 0x39E8;
                packet.updateCallback = 8;
                model_effect_create((ModelEffectParams *)&packet, 3, 0xFF, 0, eventKey, group);
            }
        } else {
            ShotImpactMotion aux;
            ShotImpactModel *effect;

            aux.timer = (random_u32() & 0xF) + 0x14;
            aux.angle = 0;
            aux.rate = ((random_fraction() * 10000.0f) + 10000.0f) * 0.0001f;
            aux.amplitude = ((random_fraction() * 21000.0f) + 4000.0f) * 0.0001f;
            packet.timer = 0x12C;
            packet.velocity[0] = 0;
            packet.velocity[1] = 0;
            packet.velocity[2] = 0;
            packet.rotationSpeed = packet.rotation;
            packet.flags = 0x3980;
            packet.updateCallback = 0xC;
            packet.gravity = 0;
            effect = model_effect_create((ModelEffectParams *)&packet, 3, 0xFF, 0x10, eventKey, group);
            if (effect != NULL) {
                memcpy(&effect->motion, &aux, sizeof(aux));
            }
        }
    }
    if ((hasSurface != 0) && (allowMark != 0)) {
        bullet_hole_create((random_fraction() * 20.0f) + 15.0f, 0xFF, &surface.words[0], &position.x, 0x12C, 1, 1,
                           0, eventKey, group);
    }
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 shot_impact_model_swing(u8 *model) {
    typedef struct {
        s16 timer;
        u8 unk_2[2];
        f32 angle;
        f32 rate;
        f32 amplitude;
    } ShotImpactSwing;
    ShotImpactSwing *motion;

    motion = (ShotImpactSwing *)((ModelEffect *)model + 1);
    if (motion->timer > 0) {
        motion->angle += motion->rate * gFrameTimeStep;
        motion->angle = math_wrap_two_pi(motion->angle);
        ((ModelEffect *)model)->rotation.y =
            ((ModelEffect *)model)->rotationSpeed.y + (sinf(motion->angle) * motion->amplitude);
        motion->timer = (s16) (motion->timer - gFrameTicks);
    } else {
        ((ModelEffect *)model)->rotation = ((ModelEffect *)model)->rotationSpeed;
    }
    return 1;
}
/* Call context: matrix_transform_offset: unique active project prototype */
void matrix_transform_offset(const f32 *, f32 *, s32);

void gun_get_joint_position(Actor *actor, Vec3f *position, f32 *offset, u8 joint, f32 height) {
    f32 (*jointMatrices)[4][4];

    jointMatrices = actor->jointMatrices;
    if (jointMatrices != NULL) {
        matrix_transform_offset(offset, (f32 *)position, (s32)jointMatrices[joint]);
        return;
    }
    position->x = actor->x_position;
    position->y = (actor->y_position + height);
    position->z = actor->z_position;
}
void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

void gun_blast_hit_actors(Actor *arg0, Vec3f *arg1, Vec3f *arg2, s32 arg3) {
    f32 x;
    f32 y;
    f32 z;

    x = (arg1->x + arg2->x) * 0.5f;
    y = (arg1->y + arg2->y) * 0.5f;
    z = (arg1->z + arg2->z) * 0.5f;
    {
        s32 index = arg0 - gActors;
        u16 moveAngle;

        if (arg0->extension != NULL) {
            moveAngle = arg0->moveAngle - arg0->extension->aimYawOffset;
        } else {
            moveAngle = arg0->moveAngle;
        }
        area_attack_apply(x, y, z, arg3, index, moveAngle, 0, 0);
    }
}

void muzzle_flash_light_create(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (random_u32() % 3U) + 4;
    particle.callbackSet = 0;
    position.x = (s32)arg0->x;
    position.y = (s32)arg0->y;
    position.z = (s32)arg0->z;
    light_effect_create(&particle, &position.x,
                   (random_u32() % 13U) + 0x14,
                   0xFF, 0xE8, 0xAB, 0xFF, 0, 0, arg1, group);
}
void explosion_light_create(f32 *arg0, u8 arg1, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (random_u32() % 11U) + 0x14;
    particle.callbackSet = 0;
    position.x = (s32)arg0[0];
    position.y = (s32)arg0[1];
    position.z = (s32)arg0[2];
    light_effect_create(&particle, &position.x,
                   (random_u32() % 24U) + 0x22,
                   0xFF, 0xA1, 0xA2, 0xFF, 0, 0, arg1, group);
}
f32 math_atan2(f32, f32);
void actor_get_size(void *, s16 *, s16 *, s16 *);

void explosion_hit_actors(Vec3f *position, Vec3f *direction, Actor *attackOwner, void *actor,
                          s32 unused, s32 firstAttack, s32 secondAttack, s32 carrier) {
    u16 angle;
    Vec3f rayOrigin;
    s16 height;

    if (direction != NULL) {
        angle = math_atan2(direction->x, direction->z) * 10430.378f;
        angle = (angle - 0x4000) | 1;
        rayOrigin.x = position->x + direction->x * -90.0f;
        rayOrigin.y = position->y + direction->y * -90.0f;
        rayOrigin.z = position->z + direction->z * -90.0f;
    } else {
        rayOrigin = *position;
        if (actor != NULL) {
            actor_get_size(actor, &height, NULL, NULL);
            rayOrigin.y += height >> 1;
        }
        angle = 0;
    }
    area_attack_apply(position->x, position->y, position->z, firstAttack,
                      attackOwner - gActors, angle, carrier, (s32)&rayOrigin);
    area_attack_apply(position->x, position->y, position->z, secondAttack,
                      attackOwner - gActors, angle, carrier, (s32)&rayOrigin);
}

f32 math_atan2(f32, f32);

void explosion_hit_actors_once(Vec3f *position, void *direction, s32 attackOwner,
                               s32 unused, s32 attackFlags) {
    f32 radians;
    u16 angle;

    if (direction != 0) {
        radians = math_atan2(((Vec3f *)direction)->x, ((Vec3f *)direction)->z);
        angle = (u16)(radians * 10430.378f) - 0x4000 | 1;
    } else {
        angle = 0;
    }
    area_attack_apply(position->x, position->y, position->z, attackFlags,
                  (attackOwner - (s32)gActors) / 0x32C, angle, 0, 0);
}
void actor_matrix_decompose(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 random_fraction(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void shell_casing_create(void *arg0, Vec3f *arg1, s32 arg2, Actor *owner,
                   f32 arg4, s32 arg5, s32 group) {
    f32 random;
    ShotModelParams packet;
    f32 speed;

    {
    f32 first[3];
    f32 second[3];
    actor_matrix_decompose(arg2, (s32)&first[0], (s32)&first[1], (s32)&first[2],
                  (s32)&packet.rotation.x, (s32)&packet.rotation.y,
                  (s32)&packet.rotation.z, (s32)&second[0],
                  (s32)&second[1], (s32)&second[2]);
    packet.rotation.x += 180.0f;
    }
    random = random_fraction();
    packet.unk_00 = 1.0f;
    packet.unk_04 = 1.0f;
    packet.unk_0C = 0.042000003f * arg4;
    packet.unk_08 = packet.unk_0C;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position = *(Vec3i *)arg0;
    speed = ((random * 105.0f) + 199.0f) * 0.001f;
    packet.velocity[0] = arg1->x * speed;
    packet.velocity[1] = arg1->y * speed;
    packet.velocity[2] = arg1->z * speed;
    packet.rotationSpeed.x = ((random_fraction() * 6378.0f) + -3189.0f) * 0.001f;
    packet.rotationSpeed.y = 0.0f;
    packet.rotationSpeed.z = ((random_fraction() * 6378.0f) + -3189.0f) * 0.001f;
    packet.gravity = ((random_fraction() * 320.0f) + -707.0f) * 0.001f;
    packet.flags = 0x29E8;
    packet.timer = (random_u32() & 7) + 0x1C;
    packet.modelIndex = 0x25;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = 0xFF;
    packet.updateCallback = 8;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.unk_64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.unk_67 = 0;
    packet.matrixCallback = 2;
    packet.unk_6A = 1;
    packet.actor = owner;
    packet.actorKey = owner->unique_id;
    packet.fadeTime = 6;
    packet.fadeRate = 0x2A;
    model_effect_create((ModelEffectParams *)&packet, 3, 0xFF, 0, ((u8 *)&arg5)[3], group);
}

void gun_smoke_stop(Actor *owner) {
    struct {
        void *actor;
        u8 actorKey;
    } message;

    message.actor = owner;
    message.actorKey = owner->unique_id;
    timed_effect_send_event(&message, 0x3C);
}
void *memcpy(void *, const void *, u32);

/* This unit's complete .data section, 0x8008FC70-0x8008FC9C plus end-of-object
 * padding to 0x8008FCA0. shotgun also reads the first entries of
 * gGunAimOffsets and gGunAimJoints.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef void (*GunSmokePositionCallback)(Actor *, s16, void *);
void gun_smoke_get_left_hand_position(s32, s32, s32);
void gun_smoke_get_right_hand_position(s32, s32, s32);
void gun_smoke_get_position_2(s32, s32, s32);
void gun_smoke_get_position_3(s32, s32, s32);
void gun_smoke_get_shotgun_position(void *, s32, s32);
void gun_smoke_get_position_5(void *, s32, s32);
void gun_smoke_get_carried_gun_position(void *, s16, void *);

void (*gGunSmokePositionCallbacks[])(Actor *, s16, void *) = {
    (GunSmokePositionCallback)gun_smoke_get_left_hand_position,
    (GunSmokePositionCallback)gun_smoke_get_right_hand_position,
    (GunSmokePositionCallback)gun_smoke_get_position_2,
    (GunSmokePositionCallback)gun_smoke_get_position_3,
    (GunSmokePositionCallback)gun_smoke_get_shotgun_position,
    (GunSmokePositionCallback)gun_smoke_get_position_5,
    gun_smoke_get_carried_gun_position,
};
s32 gGunAimOffsets[] = { (s32)&gShotgunMuzzleOffset, (s32)&gGunAimOffset1 };
u8 *gGunAimJoints[] = { &gShotgunJoint, &gGunAimJoint1 };

typedef struct GunSmokeState {
    Actor *owner;
    u8 actorKey;
    u8 unk_5;
    s16 attachmentId;
    u8 subtype;
    u8 unk_9[3];
    f32 pending;
    u8 flags;
    u8 unk_11[3];
    s32 position[3];
} GunSmokeState;

void gun_smoke_create(Actor *owner, u8 subtype, s16 initialTimer, u8 eventKey, s32 group) {
    GunSmokeState packet;
    TimedEffect *result;

    packet.owner = owner;
    packet.actorKey = owner->unique_id;
    packet.subtype = subtype;
    packet.pending = 0.0f;
    packet.attachmentId = -1;
    packet.flags = 0;
    if (subtype == 6) {
        packet.attachmentId = 0x82;
    }
    if ((owner->jointMatrices != NULL) &&
        ((owner->hiddenViews & 0xF) != 0xF)) {
        gGunSmokePositionCallbacks[subtype](owner, packet.attachmentId, packet.position);
        packet.flags |= 1;
    }
    result = timer_callback_object_create(initialTimer, -1, 0x41, -1, 1, 0x35, 0x20, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0x20U);
    }
}

typedef struct GunSmokeMotion {
    s8 phaseX, phaseZ, phaseStepX, phaseStepZ;
    f32 amplitudeX, amplitudeZ, damping;
} GunSmokeMotion;

typedef struct GunSmokeEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 flags;
    s16 timer;
    u8 unk_10[0x18];
    GunSmokeState packet;
} GunSmokeEmitter;

typedef struct GunSmokeSprite {
    u8 unk_0[0xA8];
    GunSmokeMotion motion;
} GunSmokeSprite;

void gun_smoke_update(GunSmokeEmitter *emitter) {
    GunSmokeState *state;
    Actor *owner;
    Vec3f old;
    u8 havePrevious;
    Vec3f delta;
    SpriteEffectParams packet;

    owner = (Actor *)emitter->packet.owner;
    old = *(Vec3f *)emitter->packet.position;
    state = &emitter->packet;
    havePrevious = emitter->packet.flags & 1;
    if (owner->interaction_state == 0 || owner->unique_id != state->actorKey) {
        emitter->timer = -1;
        return;
    }
    if (owner->jointMatrices != NULL && (owner->hiddenViews & 0xF) != 0xF) {
        gGunSmokePositionCallbacks[state->subtype](owner, state->attachmentId, state->position);
        state->flags |= 1;
    }
    if (havePrevious == 0) {
        return;
    }
    delta.x = ((f32 *)state->position)[0] - old.x;
    delta.y = ((f32 *)state->position)[1] - old.y;
    delta.z = ((f32 *)state->position)[2] - old.z;
    if (vector_length(&delta) > 5.0f) {
        return;
    }
    state->pending += (0.2f + random_fraction() * 0.209f) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        GunSmokeMotion motion;

        motion.damping = 0.915686f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x46;
        packet.fadeRate = 3;
        packet.flags = 0x90DE07;
        packet.primMode = 8;
        packet.envMode = 6;
        packet.updateCallback = 0x20;
        packet.expiredCallback = -1;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 0x46;
        packet.red = 0xDD;
        packet.green = 0xD3;
        packet.blue = 0xCD;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x57;
        packet.green2 = 0x55;
        packet.blue2 = 0x5A;
        packet.intensity = 0xFF;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.resizeRate = 1.02555f;
        do {
            GunSmokeSprite *result;

            {
                f32 t = random_fraction();
                packet.position.x = delta.x * t + old.x;
                packet.position.y = delta.y * t + old.y;
                packet.position.z = delta.z * t + old.z;
            }
            packet.velocity.x = delta.x * gFrameTimeStepInverse * 0.298f;
            packet.velocity.y = delta.y * gFrameTimeStepInverse * 0.298f;
            packet.velocity.z = delta.z * gFrameTimeStepInverse * 0.298f;
            motion.phaseX = random_u32() & 0xFF;
            motion.phaseZ = random_u32() & 0xFF;
            motion.phaseStepX = random_u32() % 5 + 4;
            motion.phaseStepZ = random_u32() % 5 + 4;
            motion.amplitudeX = random_fraction() * 6.0f;
            motion.amplitudeZ = random_fraction() * 6.0f;
            packet.gravity = random_fraction() * 0.18f + 0.13000001f;
            packet.flags &= ~0xC0;
            packet.flags |= ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0);
            packet.alpha = random_u32() % 61 + 0x3C;
            packet.timer = random_u32() % 11 + 0x46;
            packet.halfWidth = packet.halfHeight = random_fraction() * 40.0f + 40.0f;
            result = sprite_effect_create_with_ground(&packet, 1, NULL, 0x10, emitter->eventKey, emitter->group);
            if (result != NULL) {
                memcpy(&result->motion, &motion, 0x10);
            }
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}

void effect_forward_owner_event(s32, u8, s32, s32, s32);

void gun_smoke_event(TimedEffect *emitter, EffectEvent *event, u8 eventId) {
    GunSmokeState *state = (GunSmokeState *)(emitter + 1);

    if (eventId == 0x3C) {
        if ((event->subject.address == (s32)state->owner) || (event->unk_04.key == state->actorKey)) {
            effect_destroy(emitter);
        }
    } else if (eventId == 4) {
        if ((event->subject.address == (s32)state->owner) || (event->unk_04.key == state->actorKey)) {
            u8 *flags = &state->flags;
            *flags = *flags & 0xFFFE;
        }
    } else {
        effect_forward_owner_event((s32)event, eventId, (s32)state, (s32)&state->actorKey, (s32)emitter);
    }
}
void sprite_apply_horizontal_sway(s32, s32, s32, s32);
void vector_damp(void *, f32, s32);

s32 gun_smoke_sprite_update(s32 sprite, s32 arg1) {
    SpriteSway *savedMotion;
    SpriteSway *motion;

    motion = (SpriteSway *)((SpriteEffect *)sprite + 1);
    savedMotion = motion;
    sprite_apply_horizontal_sway(sprite, (s32)((SpriteSway *)((SpriteEffect *)sprite + 1))->amplitude, (s32)motion,
                                 (s32)((SpriteSway *)((SpriteEffect *)sprite + 1))->phaseStep);
    vector_damp(&((SpriteEffect *)sprite)->velocity, motion->damping,
                  (s32)motion);
    return 1;
}
/* Call context: gun_smoke_create: unique active project prototype */
void gun_smoke_create(Actor *, u8, s16, u8, s32);

void gun_smoke_create_both_hands(Actor *owner) {
    gun_smoke_create(owner, 0, 0x50, 0xFF, 1);
    gun_smoke_create(owner, 1, 0x50, 0xFF, 1);
}
void actor_hide_head(void *);
void actor_create_hit_effects(void *, void *, void *, s32, u8, s32);
s32 actor_take_hit(void *, s32, s32, s32);
void actor_create_head_burst(void *, u8, s32);
struct Game1C2050Owner;
struct Game1EF500EmitterVector;
void bullet_post_hit_cue(struct Game1C2050Owner *, struct Game1EF500EmitterVector *, struct Game1EF500EmitterVector *, s32, f32);

void bullet_damage_actor(void *actor, s32 arg1, void *arg2, void *arg3, void *arg4, s32 hitFlags, s32 arg6,
                         s32 eventKey, s32 group) {
    s32 sp24;
    s32 temp_v0_3;

    if ((((Actor *)actor)->id == 9) || (((Actor *)actor)->id == 0xF) || (((Actor *)actor)->id == 0x10) || (((Actor *)actor)->id == 0x12) || (((Actor *)actor)->id == 0x17) || (((Actor *)actor)->id == 0x1B) || (((Actor *)actor)->id == 0x1E) || (((Actor *)actor)->id == 0x28) || (((Actor *)actor)->id == 0x29) || (((Actor *)actor)->id == 0x2A) || (((Actor *)actor)->id == 0x2B) || (((Actor *)actor)->id == 0x2C) || (((Actor *)actor)->id == 0x2E) || (((Actor *)actor)->id == 0x38) || (((Actor *)actor)->id == 0x41) || (((Actor *)actor)->id == 0x42) || (((Actor *)actor)->id == 0x4B) || (((Actor *)actor)->id == 0x46) || (((Actor *)actor)->id == 0x47) || (((Actor *)actor)->id == 0x49) || (((Actor *)actor)->id == 0x4A) || (((Actor *)actor)->id == 0x4C) || (((Actor *)actor)->id == 0x4D) || (((Actor *)actor)->id == 0x4E) || (((Actor *)actor)->id == 0x4F) || (((Actor *)actor)->id == 0x52) || (((Actor *)actor)->id == 0x5D) || (((Actor *)actor)->id == 0x60) || (((Actor *)actor)->id == 0x61) || (((Actor *)actor)->id == 0x66) || (((Actor *)actor)->id == 0x67) || (((Actor *)actor)->id == 0x70) || (((Actor *)actor)->id == 0x73) || (((Actor *)actor)->id == 0x77) || (((Actor *)actor)->id == 0x7B) || (((Actor *)actor)->id == 0x89) || (((Actor *)actor)->id == 0x8C) || (((Actor *)actor)->id == 0x8E) || (((Actor *)actor)->id == 0x8F) || (((Actor *)actor)->id == 0x91) || (((Actor *)actor)->id == 0x9E) || (((Actor *)actor)->id == 0xA6) || (((Actor *)actor)->id == 0xAB) || (((Actor *)actor)->id == 0xAC) || (((Actor *)actor)->id == 0xB2) || (((Actor *)actor)->id == 0xB4) || (((Actor *)actor)->id == 0x5B)) {
        bullet_post_hit_cue(arg1, arg2, arg6, 9,
                      arg4 != 0 ? ((ShotPath *)arg4)->dist : 0.0f);
    }
    if (((Actor *)actor)->health == 0) {
        sp24 = 1;
    } else {
        sp24 = 0;
    }
    hitFlags = hitFlags | 0x60000;
    if ((arg4 != 0) && (((ShotPath *)arg4)->type == 3) && (((ShotPath *)arg4)->priority == 0xA)) {
        if ((s32)((Actor *)actor)->health >= 3) {
            ((Actor *)actor)->health--;
        } else {
            ((Actor *)actor)->health = 0U;
            actor_hide_head(actor);
            actor_create_head_burst(actor, 0xFF, 1);
            hitFlags = 0x100020;
        }
    }
    actor_create_hit_effects(actor, arg2, arg3, arg6, (s32)(u8)eventKey, group);
    if (sp24 == 0) {
        temp_v0_3 = (u32) (math_atan2(((Vec3f *)arg6)->x, ((Vec3f *)arg6)->z) * 10430.378f) & 0xFFFF;
        actor_take_hit(actor, hitFlags | 0x80000, ((temp_v0_3 - 0x4000) | 1) & 0xFFFF,
                       arg1 != 0 ? (arg1 - (s32)gActors) / 812 : -1);
    }
}

void actor_use_round(Actor *arg0) {
    ActorExtension *extension;
    s16 temp_v1;

    extension = arg0->extension;
    temp_v1 = extension->gunBeforeReload;
    if (temp_v1 > 0) {
        extension->gunBeforeReload = (s16) (temp_v1 - 1);
        extension = arg0->extension;
    }
    extension->attackCount = (s16)(extension->attackCount + 1);
}
void vec3f_cross(void *, void *, void *);

void gun_project_view_aim(void *shooter, void *muzzle, void *direction, void *pitchAxis, void *tiltedAxis,
                   void *projectedOrigin, void *projectedDirection, void **outOrigin, void **outDirection,
                       void *reference) {
    if (((Actor *)shooter)->jointMatrices != 0 && ((Actor *)shooter)->extension != 0 &&
        (((Actor *)shooter)->extension->aimState == 2 || ((Actor *)shooter)->extension->computerControlled != 0)) {
        Vec3f *viewOrigin;
        Vec3f side;
        Vec3f planeNormal;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 scale;

        viewOrigin = &((Actor *)shooter)->extension->viewOrigin;
        vec3f_cross(direction, pitchAxis, &side);
        vec3f_cross(&side, tiltedAxis, &planeNormal);
        if (reference != 0) {
            dx = ((Vec3f *)reference)->x - viewOrigin->x;
            dy = ((Vec3f *)reference)->y - viewOrigin->y;
            dz = ((Vec3f *)reference)->z - viewOrigin->z;
        } else {
            dx = ((Vec3f *)muzzle)->x - viewOrigin->x;
            dy = ((Vec3f *)muzzle)->y - viewOrigin->y;
            dz = ((Vec3f *)muzzle)->z - viewOrigin->z;
        }
        scale = (planeNormal.x * dx + planeNormal.y * dy + planeNormal.z * dz) /
                (planeNormal.x * ((Actor *)shooter)->extension->viewDirection.x +
                 planeNormal.y * ((Actor *)shooter)->extension->viewDirection.y +
                 planeNormal.z * ((Actor *)shooter)->extension->viewDirection.z);
        ((Vec3f *)projectedOrigin)->x = viewOrigin->x + scale * ((Actor *)shooter)->extension->viewDirection.x;
        ((Vec3f *)projectedOrigin)->y = viewOrigin->y + scale * ((Actor *)shooter)->extension->viewDirection.y;
        ((Vec3f *)projectedOrigin)->z = viewOrigin->z + scale * ((Actor *)shooter)->extension->viewDirection.z;
        ((Vec3f *)projectedDirection)->x = ((Actor *)shooter)->extension->viewDirection.x;
        ((Vec3f *)projectedDirection)->y = ((Actor *)shooter)->extension->viewDirection.y;
        ((Vec3f *)projectedDirection)->z = ((Actor *)shooter)->extension->viewDirection.z;
        *outOrigin = projectedOrigin;
        *outDirection = projectedDirection;
    } else {
        *outOrigin = 0;
        *outDirection = 0;
    }
}
void *camera_shake_effect_create(u8, u8, void *, u8, s32);

typedef struct Game200930Spawn {
    Vec3f position;
    f32 value1;
    f32 value2;
    f32 value3;
} Game200930Spawn;

void explosion_shake_views(Vec3f *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4,
                   u8 arg5, s32 group) {
    s32 i;
    Game200930Spawn data;

    data.position = *arg0;
    data.value1 = arg1;
    data.value2 = arg2;
    data.value3 = arg3;
    for (i = 0; i < gViewLastIndex + 1; i++) {
        // RULE-EXCEPTION: value-neutral cast, the (s32) round trip keeps the copy on its own address (0x151D536C addiu t6,sp,0x3C) apart from the call's (0x151D537C addiu s1,sp,0x3C); plain &data scores 928, the cast on the copy target 728, (u32) also 0
        camera_shake_effect_create(arg4, i, (void *)(s32)&data, arg5, group);
    }
}
u8 *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void explosion_rumble_create(void *position, f32 fullDistance, f32 falloffDistance, f32 falloffPerUnit,
                             s16 durationBase,
                   s16 durationRange, s32 arg6, s32 arg7) {
    struct {
        RumbleEffectParams descriptor;
        RumbleDistance payload;
        u32 pad54;
    } locals;
    u8 *effect;
    s32 view;

    locals.payload.position = *(Vec3f *)position;
    locals.payload.fullDistance = fullDistance;
    locals.payload.falloffDistance = falloffDistance;
    locals.descriptor.flags = 1;
    locals.payload.falloffPerUnit = falloffPerUnit;
    locals.descriptor.timer =
        (s16)((random_u32() % (u32)(durationRange + 1)) + durationBase);
    locals.descriptor.strength = 0;
    locals.descriptor.updateCallback = 0;
    view = 0;
    if ((gViewLastIndex + 1) > 0) {
        do {
            locals.descriptor.viewMask = 1 << view;
            locals.payload.view = view;
            effect = rumble_effect_create(&locals.descriptor, 0x1C, 0xFF, 0);
            if (effect != 0) {
                memcpy(effect + 0x18, &locals.payload, 0x1CU);
            }
            view += 1;
        } while (gViewLastIndex >= view);
    }
}
typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    s32 field08;
    s32 field0C;
    Vec3i position;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    s32 field34;
    s32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s8 field58;
    u8 pad59[3];
} Game200930Effect;

void particle_spread_create(s16 *, u8, s32);

void explosion_sparks_create(f32 *arg0, u8 arg1, s32 arg2) {
    Game200930Effect effect;

    effect.field00 = 0;
    effect.field02 = 0xFF;
    effect.field04 = -0x40;
    effect.field06 = 0x4A;
    effect.field08 = 9;
    effect.field0C = 3;
    effect.position = *(Vec3i *)arg0;
    effect.field1C = 323.0f;
    effect.field20 = 214.0f;
    effect.field24 = 203.0f;
    effect.field28 = 263.0f;
    effect.field34 = 7;
    effect.field38 = 3;
    effect.field4C = 0xF;
    effect.field4E = 0xF;
    effect.field50 = 0x64;
    effect.field52 = 0x64;
    effect.field54 = 0xC;
    effect.field56 = 0x14;
    effect.field58 = 0;
    effect.field2C = 677.0f;
    effect.field30 = 895.0f;
    effect.field3C = 45.0f;
    effect.field40 = 0.60200006f;
    effect.field44 = -1.7320001f;
    effect.field48 = 1.5120001f;
    particle_spread_create(&effect.field00, arg1, arg2);
}
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
f32 random_fraction(void);
void explosion_sparks_create(f32 *, u8, s32);

void cutscene_create_explosion_flash(f32 *position, u8 eventKey, s32 group) {
    u32 random;
    f32 lifetimeRoll;
    u32 alpha;

    explosion_sparks_create(position, eventKey, group);
    explosion_light_create(position, eventKey, group);
    lifetimeRoll = random_fraction();
    random = random_u32();
    alpha = (random % 56U) + 0xC8;
    model_effect_create_expanding(position, (lifetimeRoll * 4.0f) + 12.0f, 1.6409999f,
                  (f32)alpha, 0.0f, eventKey, group);
}
void matrix_transform_offsets(s32 *, s32 *, s32, s32);
void shell_casing_create(void *, Vec3f *, s32, Actor *, f32, s32, s32);

typedef struct Game200930RayLocals {
    Vec3f *second_ptr;
    Vec3f *first_ptr;
    s32 input[2];
    s32 transform;
    Vec3f first;
    Vec3f second;
} Game200930RayLocals;

void shell_casing_create_at_joint(Actor *owner, s32 arg1, s32 arg2, u8 arg3,
                   f32 arg4, u8 arg5, s32 group) {
    Game200930RayLocals locals;

    {
        f32 (*transforms)[4][4] = owner->jointMatrices;

        if ((transforms == NULL) || ((owner->hiddenViews & 0xF) == 0xF)) {
            return;
        }
        locals.transform = (s32)transforms[arg3];
        locals.input[0] = arg1;
        locals.input[1] = arg2;
        locals.second_ptr = &locals.second;
        locals.first_ptr = &locals.first;
        matrix_transform_offsets(locals.input, (s32 *)&locals.second_ptr, locals.transform, 2);
        locals.first.x -= locals.second.x;
        locals.first.y -= locals.second.y;
        locals.first.z -= locals.second.z;
    }
    shell_casing_create(&locals.second, &locals.first, locals.transform, owner, arg4, arg5, group);
}
void gun_project_view_aim(void *, void *, void *, void *, void *, void *, void *, void **, void **, void *);
void gun_get_muzzle_and_aim(Actor *, s32, void *, void *, void *, s32, u8);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void gun_trace_muzzle_aim(void *shooter, s32 variant) {
    Vec3f position;
    Vec3f direction;
    Vec3f pitchAxis;
    Vec3f tiltedAxis;
    Vec3f projectedOrigin;
    Vec3f projectedDirection;
    Vec3f *aimOrigin;
    Vec3f *aimDirection;

    gun_get_muzzle_and_aim(shooter, (s32)&position, &direction, &pitchAxis, &tiltedAxis,
                  gGunAimOffsets[(u8)variant], *gGunAimJoints[(u8)variant]);
    gun_project_view_aim(shooter, &position, &direction, &pitchAxis, &tiltedAxis,
                  &projectedOrigin, &projectedDirection, (void **)&aimOrigin,
                  (void **)&aimDirection, 0);
    ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->type = 1;
    if (aimOrigin == 0) {
        aimOrigin = &position;
    }
    if (aimDirection == 0) {
        aimDirection = &direction;
    }
    ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->hit.x = aimOrigin->x + aimDirection->x * 9999.0f;
    ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->hit.y = aimOrigin->y + aimDirection->y * 9999.0f;
    ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->hit.z = aimOrigin->z + aimDirection->z * 9999.0f;
    if (((ShotPath *)((Actor *)shooter)->extension->unk_B0)->type != 0) {
        Vec3f delta;
        f32 length;

        delta.x = ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->hit.x - position.x;
        delta.y = ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->hit.y - position.y;
        delta.z = ((ShotPath *)((Actor *)shooter)->extension->unk_B0)->hit.z - position.z;
        if (vector_normalize(&delta.x, &delta.x, &length, 0) != 0) {
            shot_cast_ray(shooter, position.x, position.y, position.z,
                          delta.x, delta.y, delta.z,
                          ((Actor *)shooter)->extension->unk_B0,
                          length * 1.01f, 0, 0, 0, -1, 0, 0);
        }
    }
    actor_mark_snipe_target(shooter);
}

/* Call context: matrix_transform_offsets: unique active project prototype */
void actor_get_aim_vectors(Actor *, void *, void *, void *, f32);
void matrix_transform_offsets(s32 *, s32 *, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void gun_get_muzzle_and_aim(Actor *shooter, s32 muzzle, void *direction, void *pitchAxis, void *tiltedAxis,
                            s32 offset, u8 joint) {
    s32 input;
    s32 output;
    f32 directionX;
    f32 directionZ;

    actor_get_aim_vectors(shooter, direction, pitchAxis, tiltedAxis, 0.81100005f);
    if (shooter->jointMatrices != NULL) {
        output = muzzle;
        input = offset;
        matrix_transform_offsets(&input, &output, (s32)&shooter->jointMatrices[joint], 1);
    } else {
        f32 x;

        x = ((f32 *)direction)[0];
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(((f32 *)direction)[2])) {
            f32 z;
            f32 length;
            z = ((f32 *)direction)[2];
            length = 1.0f / sqrtf((x * x) + (z * z));
            directionX = z * length;
            directionZ = -x * length;
        } else {
            directionX = 1.0f;
            directionZ = 0.0f;
        }
        ((f32 *)muzzle)[0] = shooter->x_position + (34.0f * directionZ);
        ((f32 *)muzzle)[1] = shooter->y_position + 49.0f;
        ((f32 *)muzzle)[2] = shooter->z_position + (34.0f * directionX);
    }
}
s32 ray_intersect_sphere(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 shot_get_excluded_actors(void *origin, void *direction, void *shooter, s8 filterIndex, s32 filterArg) {
    s32 index;
    s32 result;
    Actor *actor;

    result = -1;
    for (index = 0; index < 25; index = (index + 1) & 0xFF) {
        actor = &gActors[index];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->drawType == 3) {
            continue;
        }
        if (gLevel != LEVEL_W2_WARBOSS && actor->id == 0xFF) {
            continue;
        }
        if (actor == shooter) {
            continue;
        }
        if (!(actor->noShoveFlags & 0x40)) {
            continue;
        }
        if (filterIndex != -1 && gShotFilterCallbacks[filterIndex](actor, shooter, filterArg) == 0) {
            continue;
        }
        {
            Vec3f position;
            Vec3f first;
            Vec3f second;
            f32 near_distance;
            f32 far_distance;
            f32 radius;
            s16 width;
            s16 depth;

            width = actor->hitRadius;
            depth = actor->hitHalfHeight;
            if (width < depth) {
                radius = depth;
            } else {
                radius = width;
            }
            position.x = actor->x_position;
            position.y = actor->y_position + actor->hitCenterY;
            position.z = actor->z_position;
            if (ray_intersect_sphere(origin, direction, &position, 2.0f * radius, &first, &second, &near_distance,
                              &far_distance) != 0) {
                result &= ~(1 << index);
            }
        }
    }
    return result;
}
s32 memory_alloc(s32, s32, s32, s32);

void double_buffer_get(void **arg0, s16 arg1, s32 arg2, void **arg3, u8 *arg4) {
    u8 fallback;

    if (arg4 == NULL) {
        arg4 = &fallback;
    }
    *arg4 = 0;
    if (arg0[arg1] == NULL) {
        arg0[arg1] = (void *)memory_alloc(arg2 * 2, 1, 2, 1);
        if (arg0[arg1] == NULL) {
            *arg3 = NULL;
            return;
        }
        *arg4 = 1;
    }
    *arg3 = (u8 *)arg0[arg1] + ((gFrameBufferIndex != 0) ? 0 : arg2);
}
void effect_release_slots(Game200930ResourceSlots *arg0) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (arg0->entries[i] != 0) {
            memory_set_tag((void *)arg0->entries[i], 3);
        }
    }
}

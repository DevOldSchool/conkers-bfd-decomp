#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/vehicle_and_projectile_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 */

/* Positions, velocities, angles and scales of the attachment effects in
 * actor_emit_death_model_fragments's order.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gDeathFragment27Origin = { 0.0f, 131.0f, 0.0f };
const Vec3f gDeathFragment27Target = { 0.0f, 210.0f, 0.0f };
const Vec3f gDeathFragment28Origin = { 0.0f, 116.0f, 200.0f };
const Vec3f gDeathFragment28Targets[2] = {
    { 90.0f, 189.0f, 201.0f },
    { -75.0f, 192.0f, 183.0f },
};
const Vec3f gDeathFragment29Origins[4] = {
    { 128.0f, -29.0f, -67.0f },
    { -128.0f, -29.0f, -67.0f },
    { -128.0f, -29.0f, 62.0f },
    { 128.0f, -29.0f, 62.0f },
};
const Vec3f gDeathFragment29Targets[4] = {
    { 223.0f, 24.0f, -93.0f },
    { -223.0f, 24.0f, -93.0f },
    { -205.0f, 8.0f, 119.0f },
    { 205.0f, 8.0f, 119.0f },
};
const f32 gDeathFragment29Sizes[4] = { 0.6f, 0.6f, 0.5f, 0.5f };
const Vec3f gDeathFragment2BOrigin = { 0.0f, 132.0f, 0.0f };
const Vec3f gDeathFragment2BTargets[2] = {
    { 95.0f, 125.0f, 32.0f },
    { -95.0f, 125.0f, 32.0f },
};
const Vec3f gDeathFragment2BAngles[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 180.0f, 0.0f },
};
const Vec3f gDeathFragment2COrigins[4] = {
    { 114.0f, -17.0f, 45.0f },
    { -114.0f, -17.0f, 45.0f },
    { 114.0f, -17.0f, -58.0f },
    { -114.0f, -17.0f, -58.0f },
};
const Vec3f gDeathFragment2CTargets[4] = {
    { 198.0f, 20.0f, 104.0f },
    { -198.0f, 20.0f, 104.0f },
    { 189.0f, 50.0f, -108.0f },
    { -189.0f, 50.0f, -108.0f },
};
const Vec3f gDeathFragment2CAngles[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { -21.0f, 179.0f, 0.0f },
    { -21.0f, 179.0f, 0.0f },
};
const f32 gDeathFragment2CSizes[4] = { 0.48900002f, 0.48900002f, 0.62f, 0.62f };


void *mesh_effect_create(MeshEffectParams *, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct VehicleMeshOwner {
    Actor *actor;
    u8 actorKey;            // the unique_id of the actor
} VehicleMeshOwner;
void *vehicle_create_mesh(Actor *actor, u8 eventKey, s32 group) {
    MeshEffect *result;
    MeshEffectParams request;
    VehicleMeshOwner owner;

    if (actor == 0) {
        return 0;
    }
    owner.actor = actor;
    owner.actorKey = actor->unique_id;
    request.flags = 2;
    request.updateCallback = -1;
    request.renderCallback = 3;
    request.timer = 0x12C;
    request.unk_30 = 9;
    request.unk_34 = 0x1AD;
    request.viewMask = 0xFF;
    {
        s32 actorIndex = actor - gActors;

        if (actorIndex < 2 && gMatchPartnerSlots[actorIndex] != 0) {
            if (gPlayerCount == 2) {
                request.viewMask = 0xFD;
            } else if (gPlayerCount == 4) {
                if (actorIndex == 0) {
                    request.viewMask = 0xFB;
                } else {
                    request.viewMask = 0xF7;
                }
            }
        }
    }
    request.unk_08 = 1;
    request.unk_0C = 0x200205;
    request.unk_10 = 0x60600;
    request.unk_24 = 0;
    request.unk_25 = 0;
    request.unk_14 = 1;
    request.unk_18 = 0x36;
    request.unk_1C = 0x80;
    request.unk_20 = 0x20;
    request.kind = 2;
    result = mesh_effect_create(&request, 1, 8, eventKey, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1) + result->verticesSize,
                      &owner, 8);
    }
    return result;
}
void matrix_to_fixed(void *, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void guMtxL2F(void *, s32);

typedef struct VehicleMeshVertex {
    s16 x;
    s16 y;
    s16 z;
    s16 unk_6;
    s16 u;
    s16 v;
    u8 unk_C[4];
} VehicleMeshVertex;
s32 vehicle_mesh_project_texture(MeshEffect *mesh, s16 viewport) {
    VehicleMeshOwner *owner;
    Actor *source;
    f32 (*transforms)[4][4];
    f32 matrix[4][4];
    s32 i;
    f32 camera[4][4];

    owner = (VehicleMeshOwner *)((s32)mesh + mesh->verticesSize + sizeof(MeshEffect));
    source = owner->actor;
    if (source->interaction_state == 0 || source->unique_id != owner->actorKey) {
        effect_destroy(mesh);
    }
    transforms = source->jointMatrices;
    if (transforms == NULL) {
        return 0;
    }
    if ((source->hiddenViews & 0xF) == 0xF) {
        return 0;
    }
    if (gMultiplayer != 0) {
        if (source->camera != NULL && source->extension != NULL && source->extension->firstPersonView != 0 &&
            viewport == source->camera->viewIndex) {
            return 0;
        }
    } else {
        Actor *player = gActors;

        if (player->camera != NULL && player->extension != NULL && player->extension->firstPersonView != 0 &&
            viewport == player->camera->viewIndex) {
            return 0;
        }
    }
    if (gActorMatricesFixed != 0) {
        guMtxL2F(matrix, (s32)&transforms[1]);
    } else {
        memcpy(matrix, &transforms[1], sizeof(matrix));
    }
    matrix[0][3] = 0.0f;
    matrix[1][3] = 0.0f;
    matrix[2][3] = 0.0f;
    matrix[3][3] = 1.0f;
    matrix_to_fixed(matrix, (s32)mesh->matrices[gFrameBufferIndex]);
    memcpy(camera, gViewProjectionMatrices[viewport], sizeof(camera));
    camera[0][3] = 0.0f;
    camera[1][3] = 0.0f;
    camera[2][3] = 0.0f;
    camera[3][3] = 1.0f;
    {
        f32 originX;
        Vec3f view;
        Vec3f world;
        f32 originY;

        matrix_transform_point(matrix, 0.0f, 67.0f, 159.0f, &world.x, &world.y, &world.z);
        matrix_transform_point(camera, world.x, world.y, world.z, &view.x, &view.y, &view.z);
        view.x *= 2.002f;
        view.y *= 2.002f;
        originX = (s32)(view.x / 1024.0f) * 1024.0f;
        originY = (s32)(view.y / 1024.0f) * 1024.0f;
        {
            f32 x;
            f32 y;
            f32 z;

            for (i = 0; i != 20; i++) {
                Vec3f in;
                Vec3f out;
                VehicleMeshVertex *point;

                point = &((VehicleMeshVertex *)mesh->vertices[gFrameBufferIndex][viewport])[i];
                x = point->x;
                y = point->y;
                z = point->z;
                matrix_transform_point(matrix, x, y, z, &in.x, &in.y, &in.z);
                matrix_transform_point(camera, in.x, in.y, in.z, &out.x, &out.y, &out.z);
                out.x *= 2.002f;
                out.y *= 2.002f;
                point->u = out.x - originX;
                point->v = out.y - originY;
            }
        }
    }
    return 1;
}

void vehicle_mesh_event(MeshEffect *mesh, EffectEvent *event, u8 kind) {
    VehicleMeshOwner *slot;
    Actor *owner;

    slot = (VehicleMeshOwner *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    owner = slot->actor;
    if (kind == 0) {
        if ((owner == event->subject.actor) ||
            (event->unk_04.key == owner->unique_id)) {
            effect_destroy(mesh);
        }
    } else if (kind == 0x2D) {
        Actor *first = event->subject.actor;

        if (first == slot->actor) {
            slot->actor = event->unk_04.actor;
            slot->actorKey = event->unk_09;
            return;
        }
        if (slot->actor == event->unk_04.actor) {
            slot->actor = first;
            slot->actorKey = event->unk_08;
        }
    }
}
typedef struct DeathFragmentSpread {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 streamCountBase;
    s32 streamCountRange;
    Vec3f position;
    f32 speedBase;
    f32 speedRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 growthBase;
    f32 growthRange;
    s32 countBase;
    s32 countRange;
    f32 scatterRadius;
    f32 damping;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 alphaBase;
    s16 alphaRange;
    s16 fadeSteps;
    s16 trackSteps;
    s8 callbackIndex;
    u8 unk_59[3];
} DeathFragmentSpread;
typedef struct DeathFragmentParams {
    f32 heightOffset, bounce, scaleXZ, scaleY;
    Vec3f rotation, scale, position, velocity, rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer, modelIndex;
    u8 callbackSet, unk_59[3];
    s32 visibility;
    u8 alpha, updateCallback, updateCallback2, groundCallback;
    u8 unk_64, wallCallback, expiredCallback, unk_67;
    u8 matrixCallback, unk_69, unk_6A, unk_6B;
    void *owner;
    u8 actorKey, unk_71;
    s16 fadeTime, fadeRate;
    u8 unk_76[2];
    s32 soundHandle;
    s32 unk_7C;
} DeathFragmentParams;

void actor_matrix_decompose(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void collision_get_actor_ground(void *, void *);
f32 random_fraction(void);
void matrix_transform_offset(const f32 *, f32 *, s32);
void particle_spread_create(s16 *, u8, s32);
void *model_effect_create_with_params(void *, s32, s32, void *, s32, u8, s32);

void actor_emit_death_model_fragments(Actor *actor, u8 eventKey, s32 group) {
    DeathFragmentSpread effect;
    CollisionSurfaceHit hit;
    Vec3f rotation;
    DeathFragmentParams packet;
    Vec3f origin;
    Vec3f size;
    s32 streamShift;
    s32 countShift;
    s32 jointMatrix;

    effect.yawBase = 0;
    effect.yawRange = 0xFF;
    effect.pitchBase = -0x3F;
    effect.pitchRange = 0x34;
    effect.streamCountBase = 6;
    if (gViewLastIndex >= 2) {
        streamShift = 1;
    } else {
        streamShift = 0;
    }
    effect.streamCountRange = 5 >> streamShift;
    effect.position.x = actor->x_position;
    effect.position.y = actor->y_position + 25.0f;
    effect.position.z = actor->z_position;
    effect.countBase = 6;
    effect.speedBase = 50.0f;
    effect.speedRange = 42.0f;
    effect.sizeBase = 98.0f;
    effect.sizeRange = 68.0f;
    effect.growthBase = 609.0f;
    effect.growthRange = 271.0f;
    if (gViewLastIndex >= 2 || gPlayerCountWithBots >= 8) {
        countShift = 1;
    } else {
        countShift = 0;
    }
    effect.countRange = 3 >> countShift;
    effect.lifeBase = 0x19;
    effect.lifeRange = 0xF;
    effect.alphaBase = 0x64;
    effect.alphaRange = 0x64;
    effect.fadeSteps = 0xC;
    effect.trackSteps = 0x14;
    effect.scatterRadius = 18.0f;
    effect.damping = 0.76900005f;
    effect.gravityBase = -0.16900001f;
    effect.gravityRange = 0;
    if (gViewLastIndex >= 2 || gPlayerCountWithBots >= 8) {
        effect.callbackIndex = -1;
    } else {
        effect.callbackIndex = 0;
    }
    particle_spread_create(&effect.yawBase, eventKey, group);
    if (actor->jointMatrices != NULL && (actor->hiddenViews & 0xF) != 0xF) {
        collision_get_actor_ground(&hit, actor);
        jointMatrix = (s32)&actor->jointMatrices[1];
        {
            f32 unit;

            actor_matrix_decompose(jointMatrix, (s32)&origin.x, (s32)&origin.y, (s32)&origin.z,
                          (s32)&rotation.x, (s32)&rotation.y, (s32)&rotation.z,
                          (s32)&size.x, (s32)&size.y, (s32)&size.z);
            {
                f32 speed;
                f32 gravity;

                packet.heightOffset = 1.0f;
                packet.bounce = 0.7f;
                packet.scale.x = 1.0f;
                packet.scale.y = 1.0f;
                packet.scale.z = 1.0f;
                packet.rotationSpeed.y = 0.0f;
                packet.flags = 0x39E9;
                packet.callbackSet = 0;
                packet.visibility = 0;
                packet.alpha = 0xFF;
                packet.updateCallback = 0xD;
                packet.updateCallback2 = 0;
                packet.groundCallback = 0xC;
                packet.unk_64 = 0;
                packet.wallCallback = 0;
                packet.expiredCallback = 0;
                packet.unk_67 = 0;
                packet.matrixCallback = 2;
                packet.unk_6A = 0;
                packet.owner = actor;
                packet.actorKey = actor->unique_id;
                packet.fadeTime = 0xC;
                packet.fadeRate = 0x15;
                {
                    s32 i;
                    s32 j;
                    s32 k;

                    // Each particle block sets unit again. The reference keeps -488.0f * unit in one
                    // named float (saved register $f28, one more named stack word, one fewer spill
                    // slot); the compiler only does that when unit is assigned after gravity is.
                    unit = 0.001f;
                    speed = ((random_fraction() * 200.0f) + 83.0f) * unit;
                    packet.timer = (random_u32() % 36) + 30;
                    packet.modelIndex = 0x27;
                    packet.scaleXZ = packet.scaleY = 0.75f;
                    random_fraction();
                    gravity = -488.0f * unit;
                    packet.gravity = gravity;
                    matrix_transform_offset((f32 *)&gDeathFragment27Origin.x, &packet.position.x, jointMatrix);
                    matrix_transform_offset((f32 *)&gDeathFragment27Target.x, &packet.velocity.x, jointMatrix);
                    packet.velocity.x -= packet.position.x;
                    packet.velocity.y -= packet.position.y;
                    packet.velocity.z -= packet.position.z;
                    packet.velocity.x *= speed;
                    packet.velocity.y *= speed;
                    packet.velocity.z *= speed;
                    packet.rotation = rotation;
                    packet.rotation.x += 109.0f;
                    packet.rotationSpeed.x = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                    packet.rotationSpeed.z = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                    model_effect_create_with_params(&packet, 3, 0xFF, &hit, 0, eventKey, group);

                    unit = 0.001f;

                    speed = ((random_fraction() * 200.0f) + 83.0f) * unit;
                    packet.timer = (random_u32() % 36) + 30;
                    packet.modelIndex = 0x28;
                    packet.scaleXZ = packet.scaleY = 0.5f;
                    random_fraction();
                    packet.gravity = gravity;
                    matrix_transform_offset((f32 *)&gDeathFragment28Origin.x, &packet.position.x, jointMatrix);
                    matrix_transform_offset((f32 *)&gDeathFragment28Targets[random_u32() & 1].x, &packet.velocity.x,
                                            jointMatrix);
                    packet.velocity.x -= packet.position.x;
                    packet.velocity.y -= packet.position.y;
                    packet.velocity.z -= packet.position.z;
                    packet.velocity.x *= speed;
                    packet.velocity.y *= speed;
                    packet.velocity.z *= speed;
                    packet.rotation = rotation;
                    packet.rotationSpeed.x = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                    packet.rotationSpeed.z = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                    model_effect_create_with_params(&packet, 3, 0xFF, &hit, 0, eventKey, group);

                    packet.modelIndex = 0x29;
                    for (i = 0; i != 4; i++) {
                        if (random_u32() & 1) {
                            unit = 0.001f;
                            speed = ((random_fraction() * 200.0f) + 83.0f) * unit;
                            packet.timer = (random_u32() % 36) + 30;
                            packet.scaleXZ = packet.scaleY = gDeathFragment29Sizes[i];
                            random_fraction();
                            packet.gravity = gravity;
                            matrix_transform_offset((f32 *)&gDeathFragment29Origins[i].x, &packet.position.x,
                                jointMatrix);
                            matrix_transform_offset((f32 *)&gDeathFragment29Targets[i].x, &packet.velocity.x,
                                jointMatrix);
                            packet.velocity.x -= packet.position.x;
                            packet.velocity.y -= packet.position.y;
                            packet.velocity.z -= packet.position.z;
                            packet.velocity.x *= speed;
                            packet.velocity.y *= speed;
                            packet.velocity.z *= speed;
                            packet.rotation = rotation;
                            packet.rotationSpeed.x = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                            packet.rotationSpeed.z = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                            model_effect_create_with_params(&packet, 3, 0xFF, &hit, 0, eventKey, group);
                        }
                    }

                    packet.modelIndex = 0x2B;
                    matrix_transform_offset((f32 *)&gDeathFragment2BOrigin.x, &packet.position.x, jointMatrix);
                    packet.scaleXZ = packet.scaleY = 0.551f;
                    for (j = 0; j != 2; j++) {
                        if (random_u32() & 1) {
                            unit = 0.001f;
                            speed = ((random_fraction() * 200.0f) + 83.0f) * unit;
                            packet.timer = (random_u32() % 36) + 30;
                            random_fraction();
                            packet.gravity = gravity;
                            matrix_transform_offset((f32 *)&gDeathFragment2BTargets[j].x, &packet.velocity.x,
                                jointMatrix);
                            packet.velocity.x -= packet.position.x;
                            packet.velocity.y -= packet.position.y;
                            packet.velocity.z -= packet.position.z;
                            packet.velocity.x *= speed;
                            packet.velocity.y *= speed;
                            packet.velocity.z *= speed;
                            packet.rotation = rotation;
                            packet.rotation.x += gDeathFragment2BAngles[j].x;
                            packet.rotation.y += gDeathFragment2BAngles[j].y;
                            packet.rotation.z += gDeathFragment2BAngles[j].z;
                            packet.rotationSpeed.x = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                            packet.rotationSpeed.z = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                            model_effect_create_with_params(&packet, 3, 0xFF, &hit, 0, eventKey, group);
                        }
                    }

                    packet.modelIndex = 0x2C;
                    for (k = 0; k != 4; k++) {
                        if (random_u32() & 1) {
                            unit = 0.001f;
                            speed = ((random_fraction() * 200.0f) + 83.0f) * unit;
                            packet.timer = (random_u32() % 36) + 30;
                            packet.scaleXZ = packet.scaleY = gDeathFragment2CSizes[k];
                            random_fraction();
                            packet.gravity = gravity;
                            matrix_transform_offset((f32 *)&gDeathFragment2COrigins[k].x, &packet.position.x,
                                jointMatrix);
                            matrix_transform_offset((f32 *)&gDeathFragment2CTargets[k].x, &packet.velocity.x,
                                jointMatrix);
                            packet.velocity.x -= packet.position.x;
                            packet.velocity.y -= packet.position.y;
                            packet.velocity.z -= packet.position.z;
                            packet.velocity.x *= speed;
                            packet.velocity.y *= speed;
                            packet.velocity.z *= speed;
                            packet.rotation = rotation;
                            packet.rotation.x += gDeathFragment2CAngles[k].x;
                            packet.rotation.y += gDeathFragment2CAngles[k].y;
                            packet.rotation.z += gDeathFragment2CAngles[k].z;
                            packet.rotationSpeed.x = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                            packet.rotationSpeed.z = ((random_fraction() * 28864.0f) + -14432.0f) * unit;
                            model_effect_create_with_params(&packet, 3, 0xFF, &hit, 0, eventKey, group);
                        }
                    }
                }
            }
        }
    }
}
s32 vehicle_update_engine_sound(void *arg0, s32 *active, u32 *volume,
                  s32 *pan, s32 *cents, s32 *mix, u16 *sound);

void vehicle_start_engine_sound(Actor *actor) {
    sound_start_dynamic(0x4A7,
                  (s16)(s32)actor->x_position,
                  (s16)(s32)actor->y_position,
                  (s16)(s32)actor->z_position,
                  0x2000, 0x320, 0xC8, (void *)&vehicle_update_engine_sound,
                  (s32)actor, 0, 8, 0);
}
s32 sound_pick_variant(s32, s32);
s32 sound_play_at_actor_channel2(u16, Actor *, s32, s16, u16);
s32 sound_actor_is_playing(Actor *);
void sound_stop(u16);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 vehicle_update_engine_sound(void *source, s32 *active, u32 *volume,
                  s32 *pan, s32 *cents, s32 *mix, u16 *sound) {
    Actor *owner = ((SoundSource *)source)->owner;
    u32 state;
    u32 previous;
    s32 next;
    s32 loudness;
    s32 level;
    s32 remaining;
    s32 rising;

    if ((owner != NULL) && (owner->health != 0)) {
        SoundSource *record = source;
        s32 changed;

        state = record->key;
        level = state >> 8;
        remaining = state >> 16;
        previous = state & 0x7F;
        state = 0;
        next = 0;
        level &= 0xFF;
        remaining &= 0xFFF;
        rising = (record->key >> 7) & 1;
        record->x = owner->x_position;
        record->y = owner->y_position;
        record->z = owner->z_position;
        if (((owner->xz_velocity > 1.0f) && (owner->stickSpeed > 0.0f)) ||
            ((owner->xz_velocity < -1.0f) && (owner->stickSpeed < 0.0f))) {
            state = 1;
        } else if (((owner->xz_velocity > 5.0f) && (owner->stickSpeed <= 0.0f)) ||
                   ((owner->xz_velocity < -5.0f) && (owner->stickSpeed >= 0.0f))) {
            state = 2;
        }
        changed = (state ^ previous) & 0x7F;
        if (changed != 0) {
            if ((changed & 2) && (state & 2)) {
                next = 0x4A5;
            } else {
                next = sound_pick_variant(0x4A3, 4);
            }
            if (sound_actor_is_playing(owner) == 0) {
                sound_play_at_actor_channel2(next, owner, 0x6D60, 0x12C, 0x708);
            }
            next = 0;
        }
        if ((state != 0) && (*sound == 0x4A7)) {
            next = 0x4A8;
            loudness = 0x2EE0;
        } else if ((state == 0) && ((*sound == 0x4A9) || (*sound == 0x4A8))) {
            next = 0x4A7;
            if (*sound == 0x4A9) {
                return 1;
            }
            loudness = 0x2000;
        }
        if (next != 0) {
            sound_start_dynamic(next, owner->x_position, owner->y_position,
                          owner->z_position, loudness, 0x320, 0xC8,
                          (void *)&vehicle_update_engine_sound, (s32) owner,
                          state | 0x012CFF00, 8, 0);
            return 1;
        }
        if (*sound != 0x4A7) {
            if (remaining == 0) {
                *volume = (*volume * level) >> 8;
                if (rising) {
                    level += 8;
                    if (level >= 0x100) {
                        level = 0xFF;
                        remaining = (random_u32() & 0x200) + 0x12C;
                        rising = 0;
                    }
                } else {
                    level -= 8;
                    if (level <= 0) {
                        return 1;
                    }
                }
            } else {
                remaining -= gFrameTicks;
                if (remaining <= 0) {
                    remaining = 0;
                    if (*sound == 0x4A8) {
                        sound_start_dynamic(0x4A9, owner->x_position,
                                      owner->y_position, owner->z_position,
                                      0x2EE0, 0x320, 0xC8,
                                      (void *)&vehicle_update_engine_sound, (s32) owner,
                                      state | 0x880, 8, 0);
                        remaining = (random_u32() & 0x200) + 0x384;
                    }
                }
            }
            *cents = fabsf(owner->xz_velocity) * owner->pitch * 0.5f;
        }
        record->key = (rising << 7) | state | (level << 8) | (remaining << 16);
        if ((*volume == 0) || (record->flags & 0x80)) {
            if (record->handle != 0) {
                sound_stop(record->handle);
                record->handle = 0;
            }
            *sound = 0;
            record->flags &= ~0x80;
            *volume = 0;
        }
        return 0;
    }
    return 1;
}
typedef struct ExplosionSurfaceBurst {
    s32 countBase;
    s32 countRange;
    Vec3f position;
    Vec3f direction;
    ParticleTriangle surface;
    f32 spread;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
} ExplosionSurfaceBurst;

s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 placed_object_allows_surface_mark(s32);
void particle_streams_emit_from_triangle(ParticleSurfaceEmitter *, u8, s32);
void model_effect_emit_from_surface(void *, void *, void *, u32, u8, s32);
void explosion_play_sound(s32, f32, f32, f32, s32);
s32 triangle_get_normal(void *, void *, void *, void *);
void explosion_create_orange_light(Vec3f *, u8, s32);
void explosion_create_large_scorch(s32, s32, u8, s32);
void explosion_smoke_create(void *, u8, s32);

void explosion_create_along_segment(s32 actor, f32 *start, f32 *end, u8 eventKey, s32 group) {
    ParticleTriangle surface;
    Vec3f hit;
    Vec3f delta;
    s32 id;
    Vec3f normal;
    Vec3f tangent;
    Vec3f facing;
    ParticleSurfaceEmitter burst;

    if (actor != 0) {
        explosion_play_sound(0, start[0], start[1], start[2], 0);
        delta.x = end[0] - start[0];
        delta.y = end[1] - start[1];
        delta.z = end[2] - start[2];
        explosion_large_shake(start, eventKey, group);
        explosion_large_rumble(start, eventKey, group);
        explosion_fireball_create(start, eventKey, group);
        explosion_create_orange_light((Vec3f *)start, eventKey, group);
        if (collision_cast_ray(start[0], start[1], start[2], delta.x, delta.y, delta.z, NULL, surface.values,
                          &hit.x, &hit.y, &hit.z, NULL, &id, NULL, 0.0f) != 0) {
            if (placed_object_allows_surface_mark(id) != 0) {
                explosion_create_large_scorch((s32)&surface, (s32)&hit, eventKey, group);
            }
            if (triangle_get_normal(&surface, &normal, &tangent, &facing) != 0 && facing.y < 0.0f) {
                explosion_smoke_create(&hit, eventKey, group);
            }
            burst.axis.x = -delta.x;
            burst.axis.y = -delta.y;
            burst.axis.z = -delta.z;
            burst.triangle = surface;
            burst.spread = 494.0f;
            burst.config.position = hit;
            burst.config.streamCountBase = 3;
            burst.config.streamCountRange = 4;
            burst.config.countBase = 7;
            burst.config.countRange = 3;
            burst.config.lifeBase = 0x19;
            burst.config.lifeRange = 0xF;
            burst.config.alphaBase = 0x64;
            burst.config.alphaRange = 0x64;
            burst.config.fadeSteps = 0xC;
            burst.config.trackSteps = 0x14;
            burst.config.callbackIndex = 0;
            burst.config.speedBase = 0.0609f;
            burst.config.speedRange = 0.0252f;
            burst.config.sizeBase = 45.0f;
            burst.config.sizeRange = 53.0f;
            burst.config.growthBase = 203.0f;
            burst.config.growthRange = 414.0f;
            burst.config.scatterRadius = 15.0f;
            burst.config.damping = 0.88000005f;
            burst.config.gravityBase = -0.39800003f;
            burst.config.gravityRange = 0.39100003f;
            particle_streams_emit_from_triangle(&burst, eventKey, group);
            {
            const s32 indices[9] = { 4, 4, 7, 8, 24, 25, 29, 30, 32 };
            const f32 factors[9] = { 1.0f, 1.0f, 0.15f, 0.15f, 1.0f, 1.0f, 0.097f, 1.0f, 0.2f };
            ExplosionSurfaceBurst spray;

            spray.countBase = 6;
            spray.countRange = 6;
            spray.position = hit;
            spray.direction.x = -delta.x;
            spray.direction.y = -delta.y;
            spray.direction.z = -delta.z;
            spray.surface = surface;
            spray.spread = 456.0f;
            spray.speedBase = 0.020000001f;
            spray.speedRange = 0.020000001f;
            spray.gravityBase = -1.71f;
            spray.gravityRange = 0.448f;
            spray.lifeBase = 0x32;
            spray.lifeRange = 0x14;
            spray.sizeBase = 0.499f;
            spray.sizeRange = 0.70100003f;
            spray.spinRange = 21.502f;
            model_effect_emit_from_surface(&spray, (void *)indices, (void *)factors, 9, eventKey, group);
            }
        }
    }
}

typedef struct ExplosionModelBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, spinRange;
} ExplosionModelBurst;

void explosion_play_sound(s32, f32, f32, f32, s32);
s32 triangle_get_normal(void *, void *, void *, void *);
void particle_spread_create(s16 *, u8, s32);
void model_effect_emit(void *, const void *, const void *, u32, f32, u8, u8, s32);
void explosion_create_orange_light(Vec3f *, u8, s32);
void explosion_create_large_scorch(s32, s32, u8, s32);
void explosion_smoke_create(void *, u8, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

void explosion_create_at_segment_center(s32 actor, f32 *start, f32 *end, u8 eventKey, s32 group) {
    Vec3f center;
    DeathFragmentSpread effect;
    f32 contact[8];
    f32 ground;
    Vec3f probe;
    Vec3f hit;
    Vec3f normal;
    Vec3f tangent;
    Vec3f facing;

    if (actor != 0) {
        center.x = (end[0] + start[0]) * 0.5f;
        center.y = (end[1] + start[1]) * 0.5f;
        center.z = (end[2] + start[2]) * 0.5f;
        explosion_fireball_create(&center.x, eventKey, group);
        explosion_large_shake(&center.x, eventKey, group);
        explosion_large_rumble(&center.x, eventKey, group);
        explosion_play_sound(1, center.x, center.y, center.z, 0);
        explosion_create_orange_light(&center, eventKey, group);
        effect.yawBase = 0;
        effect.yawRange = 0xFF;
        effect.pitchBase = -0x40;
        effect.pitchRange = 0x47;
        effect.streamCountBase = 6;
        effect.streamCountRange = 4 >> ((gViewLastIndex >= 2) ? 1 : 0);
        effect.position = center;
        effect.countBase = 7;
        effect.speedBase = 23.0f;
        effect.speedRange = 30.0f;
        effect.sizeBase = 45.0f;
        effect.sizeRange = 53.0f;
        effect.growthBase = 203.0f;
        effect.growthRange = 414.0f;
        effect.countRange = 3 >> ((gViewLastIndex >= 2 || gPlayerCountWithBots >= 8) ? 1 : 0);
        effect.lifeBase = 0x19;
        effect.lifeRange = 0xF;
        effect.alphaBase = 0x64;
        effect.alphaRange = 0x64;
        effect.fadeSteps = 0xC;
        effect.trackSteps = 0x14;
        effect.scatterRadius = 15.0f;
        effect.damping = 0.87200004f;
        effect.gravityBase = -0.39800003f;
        effect.gravityRange = 0.36400002f;
        if (gViewLastIndex >= 2 || gPlayerCountWithBots >= 8) {
            effect.callbackIndex = -1;
        } else {
            effect.callbackIndex = 0;
        }
        particle_spread_create(&effect.yawBase, eventKey, group);
        collision_get_actor_ground(&ground, (void *)actor);
        probe.x = center.x;
        probe.y = center.y + 100.0f;
        probe.z = center.z;
        if (collision_find_ground(&probe.x, 0, center.y - 1000.0f, &ground) != 0) {
            hit.x = probe.x;
            hit.y = ground;
            hit.z = probe.z;
            explosion_create_large_scorch((s32)contact, (s32)&hit, eventKey, group);
            if (triangle_get_normal(contact, &normal, &tangent, &facing) != 0 && facing.y < 0.0f) {
                explosion_smoke_create(&hit, eventKey, group);
            }
        }
        {
            ExplosionModelBurst config;
            s32 first[3] = { 45, 46, 42 };
            f32 second[3] = { 1.0f, 1.0f, 1.0f };

            config.countBase = 4;
            config.countRange = 8;
            config.position = center;
            config.speedBase = 12.0f;
            config.speedRange = 6.0f;
            config.yawBase = 0;
            config.yawRange = 0xFF;
            config.pitchBase = -0x3F;
            config.pitchRange = 0x57;
            config.lifeBase = 0x32;
            config.lifeRange = 0xA;
            config.gravityBase = -1.4380001f;
            config.gravityRange = 0.44900003f;
            config.sizeBase = 0.24800001f;
            config.sizeRange = 0.09900001f;
            config.spinRange = 22.859001f;
            model_effect_emit(&config, first, second, 3, 0.0f, 1, eventKey, group);
        }
    }
}
/* End points that vehicle_create_light_ray passes to light_effect_create_ray, four end points that twin_jets_update of
 * projectile_trails_and_twin_jets reads, and four choices that twin_jet_glow_update of twin_jet_sparks_and_glow copies.
 * They precede this unit's literals, so this object defines them.
 */
const Vec3f gVehicleLightRayStart = { 0.0f, 100.0f, 80.0f };
const Vec3f gVehicleLightRayEnd = { 0.0f, -90.0f, 450.0f };
const Vec3f gTwinJetStart0 = { 37.0f, -58.0f, -241.0f };
const Vec3f gTwinJetStart1 = { -37.0f, -58.0f, -241.0f };
const Vec3f gTwinJetEnd0 = { 45.0f, -58.0f, -300.0f };
const Vec3f gTwinJetEnd1 = { -45.0f, -58.0f, -300.0f };
const EffectTextureChoices gTwinJetGlowTextures = { { 96, 97, 98, 99 } };


void explosion_create_orange_light(Vec3f *center, u8 eventKey, s32 group) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (random_u32() & 0xF) + 5;
    descriptor.callbackSet = 0;
    position[0] = (s32)center->x;
    position[1] = (s32)center->y;
    position[2] = (s32)center->z;
    light_effect_create(&descriptor, position,
                  (random_u32() % 21U) + 0x1E,
                  0xFF, 0x61, 0x36, 0xFF, 0, 0, eventKey, group);
}

f32 random_fraction(void);
void *scorch_mark_create(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);

void explosion_create_large_scorch(s32 surface, s32 position, u8 eventKey, s32 arg3) {
    struct {
        s32 pad0;
        f32 scale;
        u32 random_value;
        s32 pad1;
    } locals;

    locals.scale = random_fraction();
    locals.random_value = random_u32();
    scorch_mark_create((locals.scale * 75.0f) + 75.0f,
                  ((locals.random_value % 56U) + 0xC8) & 0xFF,
                  surface, position,
                  (random_u32() % 205U) + 0x12B,
                  1, 1, 0, 0, 0, (s32)eventKey, 0);
}
void vehicle_create_light_ray(Actor *actor) {
    if (actor != 0) {
        light_effect_create_ray(actor, 1, (void *)&gVehicleLightRayStart, (void *)&gVehicleLightRayEnd, 0.017699f,
                                2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
    }
}
typedef struct LitProjectileOwner {
    u8 unk_0[0x14];
    f32 x, y, z;
    u8 unk_20[0x1B];
    u8 id;
} LitProjectileOwner;

typedef struct LitProjectileBloodParams {
    f32 *x, *y, *z;
    f32 radius;
    f32 rate;
    s16 lifetime;
    s8 flags, emitter, callbackSet, callback;
    u8 unk_1A[2];
} LitProjectileBloodParams;

typedef struct LitProjectileLink {
    LitProjectileOwner *owner;
    u8 actorKey;
    u8 unk_5[3];
} LitProjectileLink;

typedef struct LitProjectileTrailSpawnPrefix {
    Vec3f position;
    s16 timer;
    u16 flags;
    s32 callbackSet;
    u8 unk_14;
    u8 capacity;
    u8 unk_16[2];
} LitProjectileTrailSpawnPrefix;

typedef struct LitProjectileTrailInit {
    LitProjectileOwner *owner;
    u8 actorKey;
    u8 unk_5[3];
    Vec3f position;
    f32 samples, age, textureTarget, texture;
} LitProjectileTrailInit;

void *trail_effect_create(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

/* The payload of a light with its owner after the 0x10 bytes that the light callback uses. */
typedef struct LitProjectileLightPayload {
    u8 unk_00[0x10];
    LitProjectileLink link;
} LitProjectileLightPayload;

void projectile_create_lit_trail(LitProjectileOwner *owner, u8 eventKey, s32 group) {
    if (gViewLastIndex < 2 && gPlayerCountWithBots < 5) {
        BloodTrailEffect *spark_result;
        LitProjectileBloodParams spark;
        LitProjectileLink sparkLink;

        spark.x = &owner->x;
        spark.y = &owner->y;
        spark.z = &owner->z;
        spark.lifetime = 0x12C;
        spark.radius = 15.0f;
        spark.rate = 0.30339998f * gEffectViewScale;
        spark.flags = 4;
        spark.emitter = 4;
        spark.callbackSet = 1;
        spark.callback = 0;
        sparkLink.owner = owner;
        sparkLink.actorKey = owner->id;
        spark_result = blood_trail_create(&spark, 8, eventKey, group);
        if (spark_result != NULL) {
            memcpy(spark_result + 1, &sparkLink, 8);
        }
    }
    {
        TrailEffect *track_result;
        LitProjectileTrailSpawnPrefix spawn;
        LightEffect *glow_result;
        LitProjectileTrailInit track;
        LitProjectileLink glowLink;
        struct {
            LightSettings settings;
            u8 unused[6];   // the frame keeps 12 bytes
        } glow;

        spawn.capacity = 0x28;
        spawn.position.x = owner->x;
        spawn.position.y = owner->y;
        spawn.position.z = owner->z;
        spawn.timer = 0x12C;
        spawn.flags = 6;
        spawn.callbackSet = 0xC;
        track.owner = owner;
        track.actorKey = owner->id;
        track.position = spawn.position;
        track.samples = 0.0f;
        track.age = 0.0f;
        track.texture = -16384.0f;
        track.textureTarget = -16384.0f;
        track_result = trail_effect_create(&spawn, (void *)0x28, 0x14, 0xA, 0xA, 0xA, 0, 0, 0, eventKey, group);
        if (track_result != NULL) {
            memcpy(track_result->data, &track, 0x24);
        }
        glowLink.owner = owner;
        glowLink.actorKey = owner->id;
        glow.settings.flags = 2;
        glow.settings.updateCallback = 0xE;
        glow.settings.timer = 0x12C;
        glow.settings.callbackSet = 0x1F;
        glow_result = light_effect_create_at_pointers(&glow.settings, &owner->x, &owner->y, &owner->z, 0, 0, 0x28,
            0xFF, 0xFF, 0xFF, 0xFF, 0, 8, eventKey, group);
        if (glow_result != 0) {
            memcpy(&((LitProjectileLightPayload *)(glow_result + 1))->link, &glowLink, 8);
        }
    }
}

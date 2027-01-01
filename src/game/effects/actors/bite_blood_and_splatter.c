#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/bite_blood_and_splatter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 arc_point_liquid_trail(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                           s32 originXBits, s32 originYBits, s32 originZBits,
                           s16 pitch, s16 yaw, s32 radiusBits,
                           s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
    f32 position[3];
    f32 velocity[3];
    f32 speedRoll;
    u32 capacityRoll;
    f32 widthRoll;
    u32 alphaRoll;
    u32 lifeRoll;
    f32 gravityRoll;

    position[0] = x;
    position[1] = y;
    position[2] = z;
    speedRoll = random_fraction();
    math_spherical_to_vector(yaw, pitch, (speedRoll * 5.3f) + 4.4f, velocity);
    gravityRoll = random_fraction();
    lifeRoll = random_u32();
    alphaRoll = random_u32();
    widthRoll = random_fraction();
    capacityRoll = random_u32();
    liquid_trail_create(position, velocity, (gravityRoll * 0) + 0.68f, (s16) ((lifeRoll % 20U) + 0x1F),
                        (alphaRoll % 101U) + 0x9B, (widthRoll * 2.33f) + 6.7f, (capacityRoll & 1) + 3, 1, 1.0f,
                        1.0f, 0, 0, 0, 0x10, 0xF, 0, eventKey, 1);
    return 1;
}
void collision_get_actor_ground(void *, void *);
s32 actor_get_fragment_effect_profile_index(void *);
void matrix_transform_offset(const f32 *, f32 *, s32);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, s32, u8, s32);

/* The point of bite_blood_burst_create's effect in the space of its joint.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const f32 sBiteBloodBurstOffset[3] = { 0.0f, -12.0f, 96.0f };

/*
 * The optional profileActor supplies the effect profile. The owner supplies the
 * position/transform. Model bytes 83/165 or an absent profileActor select profile 4
 * locally, before the descriptor-variant checks.
 */
void bite_blood_burst_create(Actor *owner, Actor *profileActor) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;
    u8 shade;
    CollisionSurfaceHit hit;
    s32 effectProfileIndex;

    if ((owner != NULL) && (owner->jointMatrices != NULL) && ((owner->hiddenViews & 0xF) != 0xF)) {
        collision_get_actor_ground(&hit, owner);
        effectProfileIndex = profileActor != NULL ?
            ((profileActor->id == 0x53 || profileActor->id == 0xA5) ?
                4 : actor_get_fragment_effect_profile_index(profileActor)) : 4;
        if (effectProfileIndex != 0x63) {
            if (gFragmentProfiles[effectProfileIndex].variant != 2) {
                shade = (owner->facingAngle >> 8) + 0x40;
                matrix_transform_offset(sBiteBloodBurstOffset, &config.position, (s32)&owner->jointMatrices[6]);
                config.countBase = 0xA;
                config.countRange = 0x14;
                angles.yawBase = shade - 0x68;
                config.widthBase = 7.22f;
                angles.yawRange = 0xD0;
                angles.pitchBase = -0x1B;
                angles.pitchRange = 0x36;
                config.capacityBase = 3;
                config.capacityRange = 2;
                config.lifeBase = 0x1E;
                config.lifeRange = 0x28;
                config.alphaBase = 0x9B;
                config.alphaRange = 0x64;
                config.widthRange = 3.04f;
                config.gravityBase = 0.81000006f;
                config.gravityRange = 0.40500003f;
                config.speedBase = 6.0f;
                config.speedRange = 13.900001f;
                config.chance = 0.5f;
                if (gFragmentProfiles[effectProfileIndex].variant == 1) {
                    config.kind = 1;
                } else {
                    config.kind = 0;
                }
                config.fadeOutStart = 0x10;
                config.fadeOutRate = 0xF;
                config.groundMaterial = 0;
                liquid_trail_emit(&angles, &config, (s32) &hit, 0xFF, 1);
            }
        }
    }
}
typedef struct WideSplatterSource {
    u8 unk_0[0x14];
    Vec3f position;
} WideSplatterSource;
s32 collision_search_ground(f32 *, s32, f32, CollisionSurfaceHit *);
s32 collision_find_ground(f32 *, u16, f32, void *);
void *ground_stain_create_growing(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

void actor_create_wide_splatter(WideSplatterSource *source, u8 eventKey, s32 group) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;
    CollisionSurfaceHit hit;
    s32 count;
    CollisionSurfaceHit probe;
    Vec3f top;
    Vec3f pos;
    Vec3f base;
    CollisionSurfaceHit baseProbe;

    if (source == NULL) {
        return;
    }
    collision_get_actor_ground(&hit, source);
    config.position.x = source->position.x;
    config.position.y = source->position.y;
    config.position.z = source->position.z;
    config.widthBase = 5.08f;
    config.countBase = 0xA;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x3F;
    config.countRange = 0;
    angles.yawBase = 0;
    angles.pitchRange = 0x2D;
    config.capacityBase = 3;
    config.capacityRange = 2;
    config.lifeBase = 0x28;
    config.lifeRange = 0x14;
    config.alphaBase = 0x9B;
    config.alphaRange = 0x64;
    config.kind = 0;
    config.fadeOutStart = 0x10;
    config.fadeOutRate = 0xF;
    config.groundMaterial = 0;
    config.widthRange = 3.02f;
    config.gravityBase = 0.80700004f;
    config.gravityRange = 0.70100003f;
    config.speedBase = 18.0f;
    config.speedRange = 11.8f;
    config.chance = 0.5f;
    liquid_trail_emit(&angles, &config, (s32)&hit, 0xFF, 1);
    count = random_u32() % 6U + 0xC;
    probe.surfaceFlags = 0;
    probe.flags = 0;
    probe.active = 0;
    probe.placedObject = NULL;
    probe.height = -10000.0f;
    top.y = source->position.y + 100.0f;
    if (count != 0) {
        for (;;) {
            math_polar_to_xy((s16)(random_u32() & 0xFF), random_fraction() * 100.0f + 110.0f, &pos.x, &pos.z);
            pos.x += source->position.x;
            pos.z += source->position.z;
            top.x = pos.x;
            top.z = pos.z;
            if (collision_find_ground(&top.x, 0, source->position.y - 500.0f, &probe) == 0) {
                return;
            }
            pos.y = probe.height;
            if (probe.active == 3) {
                return;
            }
            pos.y += 10.0f;
            if (random_u32() & 1) {
                liquid_splat_create(0, random_fraction() * 4.5f + 15.0f, random_fraction() * 100 + 155,
                                    probe.points, &pos.x, 0x64, 0, 1, 0, eventKey, group);
            } else {
                liquid_splash_sprite_create(0, random_fraction() * 5.9f + 6.1f, random_fraction() * 100 + 155,
                                            &pos.x, 1, eventKey, group);
            }
            count--;
            if (count == 0) {
                break;
            }
        }
    }
    base.x = source->position.x;
    base.y = source->position.y;
    base.z = source->position.z;
    baseProbe.placedObject = NULL;
    baseProbe.active = 0;
    baseProbe.flags = 0;
    baseProbe.surfaceFlags = 0;
    baseProbe.height = -10000.0f;
    {
        Vec3f baseTop;

        baseTop.x = base.x;
        baseTop.y = base.y + 100.0f;
        baseTop.z = base.z;
        if (collision_search_ground(&baseTop.x, 0, base.y - 500.0f, &baseProbe) == 0) {
            return;
        }
        base.y = baseProbe.height;
        if (baseProbe.active == 3) {
            return;
        }
        base.y += 10.0f;
        ground_stain_create_growing((random_fraction() * 40.0f + 120.0f) * 0.001f,
                                    (random_fraction() * 123.0f + 123.0f) * 0.00001f, random_u32() % 101U + 0x9B,
                                    random_u32() % 101U + 0x64, random_u32() % 56U + 0x46, (s32)baseProbe.points,
                                    &base, 0, 1, eventKey, group);
    }
}
void *memcpy(void *, const void *, u32);
/* The independent wrapper preserves the allocator result in v0. */
s32 actor_get_fragment_effect_profile_index(void *);

typedef struct BiteBloodMotion {
    Vec3f velocity;
    f32 gravity;
    u8 widthPhase;
    u8 heightPhase;
    s8 widthStep;
    s8 heightStep;
    f32 baseWidth;
    f32 baseHeight;
    f32 widthAmplitude;
    f32 heightAmplitude;
    u8 checkGround;
    u8 liquidKind;
    u8 unk_26[2];
} BiteBloodMotion;

typedef struct BiteBloodNode {
    BeamEffect *beam;
    s32 timer;
    struct BiteBloodNode *next;
} BiteBloodNode;

typedef struct BiteBloodState {
    Actor *owner;
    u8 ownerKey;
    s32 attachedCount;
    BiteBloodNode nodes[11];
    f32 pending;
    u8 liquidKind;
} BiteBloodState;

void *bite_blood_create(Actor *owner, Actor *profileActor, s16 duration, u8 eventKey, s32 group) {
    TimedEffect *result;
    BiteBloodState packet;
    s32 profileIndex;
    u8 timed;
    s16 lifetime;
    EffectOwner marker;

    if (owner == NULL) {
        return NULL;
    }
    profileIndex = profileActor != NULL ?
        ((profileActor->id == 0x53 ||
         profileActor->id == 0xA5) ? 4 : actor_get_fragment_effect_profile_index(profileActor)) : 4;
    if (profileIndex == 0x63) {
        return NULL;
    }
    if (gFragmentProfiles[profileIndex].variant == 2) {
        return NULL;
    }
    if (gFragmentProfiles[profileIndex].variant == 1) {
        packet.liquidKind = 1;
    } else {
        packet.liquidKind = 0;
    }
    marker.actor = owner;
    marker.actorKey = owner->unique_id;
    timed_effect_send_event(&marker, 0x13);
    timed = 0;
    if (duration == -1) {
        lifetime = 0x12C;
    } else {
        lifetime = duration;
        timed = 1;
    }
    packet.owner = owner;
    packet.ownerKey = owner->unique_id;
    packet.attachedCount = 0;
    packet.pending = 0.0f;
    {
        s32 index;

        for (index = 0; index < 11; index++) {
            packet.nodes[index].beam = 0;
            packet.nodes[index].timer = 0;
            packet.nodes[index].next = 0;
        }
    }
    result = timer_callback_object_create_without_draw_callback(lifetime, -1, 0x13, timed, 0xF, 0x98, eventKey, group);
    if (result != NULL) {
        memcpy(result + 1, &packet, 0x98);
    }
    return result;
}
typedef struct BiteBloodMount {
    /* 0x00 */ u8 joint;
    /* 0x04 */ Vec3f offset;
} BiteBloodMount; /* size 0x10 */

void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
void bite_blood_clear_points(TimedEffect *);

/* Joint and joint-space point of the eleven nodes of bite_blood_update's list. */
static const BiteBloodMount sBiteBloodMounts[11] = {
    { 5, { 0.0f, -10.0f, 159.0f } },
    { 5, { 34.0f, -8.0f, 145.0f } },
    { 5, { -34.0f, -8.0f, 145.0f } },
    { 5, { -52.0f, 10.0f, 104.0f } },
    { 5, { 52.0f, 10.0f, 104.0f } },
    { 5, { 52.0f, 34.0f, 38.0f } },
    { 5, { -52.0f, 34.0f, 38.0f } },
    { 6, { 20.0f, -46.0f, 131.0f } },
    { 6, { -20.0f, -46.0f, 131.0f } },
    { 6, { -46.0f, -26.0f, 84.0f } },
    { 6, { 46.0f, -26.0f, 84.0f } },
};

/* The same for an owner of kind 0x36. */
static const BiteBloodMount sBiteBloodModel36Mounts[11] = {
    { 4, { 0.0f, -32.0f, 195.0f } },
    { 4, { 40.0f, -25.0f, 154.0f } },
    { 4, { 69.0f, 8.0f, 86.0f } },
    { 4, { 79.0f, 29.0f, 62.0f } },
    { 4, { -79.0f, 29.0f, 62.0f } },
    { 4, { -69.0f, 8.0f, 86.0f } },
    { 4, { -40.0f, -25.0f, 154.0f } },
    { 5, { 0.0f, -47.0f, 101.0f } },
    { 5, { -40.0f, -42.0f, 69.0f } },
    { 5, { 40.0f, -42.0f, 69.0f } },
    { 5, { -72.0f, 10.0f, 3.0f } },
};

void bite_blood_update(TimedEffect *effect) {
    BiteBloodState *list = (BiteBloodState *)(effect + 1);
    u8 invalidOwner;

    invalidOwner = 0;
    if (list->owner->interaction_state == 0 || list->owner->unique_id != list->ownerKey) {
        invalidOwner = 1;
    }
    if (!invalidOwner) {
        BiteBloodNode *head;
        BiteBloodNode *last;
        s32 i;
        u32 available;

        if (list->owner->jointMatrices == NULL) {
            goto clear;
        }
        head = NULL;
        last = NULL;
        if ((list->owner->hiddenViews & 0xF) != 0xF) {
            available = 0;
            for (i = 0; i < 11; i++) {
                BiteBloodNode *node = &list->nodes[i];
                s32 slotFree;

                if (node->beam != NULL) {
                    node->beam->unk_40 = node->beam->position;
                    matrix_transform_offset(list->owner->id == 0x36 ? &sBiteBloodModel36Mounts[i].offset
                                                                     : &sBiteBloodMounts[i].offset,
                                  &node->beam->position,
                                  list->owner->id == 0x36
                                      ? (s32)&list->owner->jointMatrices[sBiteBloodModel36Mounts[i].joint]
                                      : (s32)&list->owner->jointMatrices[sBiteBloodMounts[i].joint]);
                    node->timer -= gFrameTicks;
                    if (node->timer < 0) {
                        Vec3f *velocity = &((BiteBloodMotion *)(node->beam + 1))->velocity;

                        velocity->x = (node->beam->position.x - node->beam->unk_40.x) * gFrameTimeStepInverse;
                        velocity->y = 0.0f;
                        velocity->z = (node->beam->position.z - node->beam->unk_40.z) * gFrameTimeStepInverse;
                        beam_effect_set_callbacks(node->beam, 0x10, 0x1B, 0, 0x10);
                        node->beam->flags |= 1;
                        node->beam = NULL;
                        list->attachedCount--;
                        slotFree = 1;
                    } else {
                        slotFree = 0;
                    }
                } else {
                    slotFree = 1;
                }
                if (slotFree) {
                    if (last == NULL) {
                        last = node;
                    }
                    node->next = head;
                    head = node;
                    available++;
                }
            }
            if (available != 0) {
                list->pending += random_fraction() * 307.0f * 0.001f * gFrameTimeStep;
                if (list->pending > 1.0f) {
                    BeamEffectParams packet;
                    BiteBloodMotion motion;

                    last->next = head;
                    packet.texture = gLiquidDripBeamTextures[list->liquidKind];
                    packet.modes = 0x1001;
                    packet.timer = random_u32() % 51 + 0x34;
                    packet.frame = 0;
                    packet.frameSpeed = 0;
                    packet.red = 0;
                    packet.green = 0;
                    packet.blue = 0;
                    packet.colorAlpha = 0xFF;
                    packet.flags = 0;
                    packet.unk_34.x = 1.0f;
                    packet.unk_34.y = 1.0f;
                    packet.unk_34.z = 1.0f;
                    motion.widthPhase = 0;
                    motion.heightPhase = 0;
                    packet.unk_28.x = 0.0f;
                    packet.unk_28.y = 0.0f;
                    packet.unk_28.z = 0.0f;
                    motion.liquidKind = list->liquidKind;
                    motion.checkGround = random_u32() & 1;
                    packet.width = 0.0f;
                    packet.height = 0.0f;
                    motion.baseWidth = 5.0f;
                    motion.baseHeight = 25.0f;
                    motion.widthAmplitude = 2.0f;
                    motion.heightAmplitude = 8.0f;
                    do {
                        u32 skip;
                        s32 index;
                        BeamEffect *result;

                        skip = random_u32() % available;
                        while (skip--) {
                            last = head;
                            head = head->next;
                        }
                        index = head - list->nodes;
                        packet.intensity = random_u32() % 101 + 100;
                        packet.alpha = random_u32() % 101 + 0x9B;
                        motion.widthStep = random_u32() % 5 + 4;
                        motion.heightStep = random_u32() % 5 + 4;
                        motion.gravity = (random_fraction() * 506.0f + -703.0f) * 0.001f;
                        matrix_transform_offset(&sBiteBloodMounts[index].offset, &packet.position,
                            (s32)&list->owner->jointMatrices[sBiteBloodMounts[index].joint]);
                        packet.unk_28 = packet.position;
                        result = beam_effect_create(&packet, 0x11, 0, 0, 0x10, ((random_u32() % 1) ? 1 : 0) | 2,
                            0x28, effect->eventKey, effect->link.group);
                        head->beam = result;
                        if (result != NULL) {
                            memcpy(result + 1, &motion, sizeof(motion));
                            head->timer = random_u32() % 31 + 20;
                            head = head->next;
                            available--;
                            last->next = head;
                            list->attachedCount++;
                        }
                        list->pending -= 1.0f;
                    } while (list->pending > 1.0f && available != 0);
                }
            }
        } else {
        clear:
            if (list->attachedCount != 0) {
                bite_blood_clear_points(effect);
            }
        }
    }
    if (invalidOwner) {
        effect->timer = -1;
    }
}
s32 collision_find_ground(f32 *, u16, f32, void *);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

s32 bite_blood_update_falling(BeamEffect *beam) {
    f32 displacementX;
    f32 displacementZ;
    f32 displacementY;
    BiteBloodMotion *motion;
    s8 alive;
    f32 oldY;
    f32 oldVelocityZ;
    f32 oldVelocityX;
    f32 collisionPosition[3];
    f32 effectPosition[3];
    f32 effectSize;

    oldY = beam->position.y;
    motion = (BiteBloodMotion *)(beam + 1);
    oldVelocityX = motion->velocity.x;
    oldVelocityZ = motion->velocity.z;
    alive = 1;
    motion->velocity.x *= 0.25f * gFrameTimeStep;
    motion->velocity.z *= 0.25f * gFrameTimeStep;
    displacementX = (motion->velocity.x + oldVelocityX) * 0.5f * gFrameTimeStep;
    displacementY = motion->velocity.y * gFrameTimeStep + motion->gravity * gFrameTimeStep * gFrameTimeStep * 0.5f;
    displacementZ = (motion->velocity.z + oldVelocityZ) * 0.5f * gFrameTimeStep;
    motion->velocity.y += motion->gravity * gFrameTimeStep;
    beam->position.x += displacementX;
    beam->position.y += displacementY;
    beam->position.z += displacementZ;
    beam->unk_40.x += displacementX;
    beam->unk_40.y += displacementY;
    beam->unk_40.z += displacementZ;
    beam->unk_40.x = beam->position.x + (beam->unk_40.x - beam->position.x) * 0.70600003f;
    beam->unk_40.y = beam->position.y + (beam->unk_40.y - beam->position.y) * 0.70600003f;
    beam->unk_40.z = beam->position.z + (beam->unk_40.z - beam->position.z) * 0.70600003f;
    if (motion->checkGround != 0) {
        collisionPosition[0] = beam->position.x;
        collisionPosition[1] = oldY - beam->height;
        collisionPosition[2] = beam->position.z;
        if (collision_find_ground(collisionPosition, 0, beam->position.y - beam->height, &beam->ground) != 0) {
            effectPosition[0] = collisionPosition[0];
            effectPosition[1] = beam->ground.height + 5.0f;
            effectPosition[2] = collisionPosition[2];
            effectSize = ((motion->baseWidth + motion->widthAmplitude * 0.5f) +
                          (motion->baseHeight + motion->heightAmplitude * 0.5f)) * 0.5f;
            if (random_u32() & 1) {
                liquid_splat_create(motion->liquidKind, effectSize * 1.7f, beam->alpha, beam->ground.points,
                              effectPosition, 0x64, 0, 1, 0, beam->eventKey, beam->link.group);
            } else {
                liquid_splash_sprite_create(motion->liquidKind, effectSize * 0.68f, beam->alpha, effectPosition, 1,
                              beam->eventKey, beam->link.group);
            }
            alive = 0;
        }
    }
    return alive;
}
s32 bite_blood_fade(BeamEffect *beam) {
    s16 timer;
    s32 alphaLimit;

    timer = beam->timer;
    if (timer < 0x20) {
        alphaLimit = timer * 8;
        if (alphaLimit < beam->alpha) {
            beam->alpha = alphaLimit;
        }
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 cosf(f32);
f32 sinf(f32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *bite_blood_build_vertices(BeamEffect *beam, s16 viewIndex) {
    Vtx *vertices;
    Vtx *base;
    f32 sine;
    f32 cosine;
    f32 heightCos;
    f32 heightSin;
    f32 widthCos;
    f32 widthSin;
    f32 negativeWidth;
    f32 sign;
    f32 angle;
    u8 fresh;

    double_buffer_get(beam->vertexBuffers, viewIndex, 0x40, (void **)&vertices, &fresh);
    base = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(beam->vertexBuffers[viewIndex], beam->templateVertices, 0x40U);
            memcpy((Vtx *)beam->vertexBuffers[viewIndex] + 4, beam->templateVertices, 0x40U);
        }
    } else {
        return NULL;
    }
    sign = -1.0f;
    negativeWidth = (gViewYawCos[viewIndex] * (beam->unk_40.x - beam->position.x) -
             (beam->unk_40.z - beam->position.z) * gViewYawSin[viewIndex]) * gFrameTimeStepInverse;
    if (negativeWidth < 0.0f) {
        sign = 1.0f;
        negativeWidth = -negativeWidth;
    }
    angle = sqrtf(negativeWidth) * 0.25f;
    if (1.5707964f < angle) angle = 1.5707964f;
    angle *= sign;
    sine = sinf(angle);
    cosine = cosf(angle);
    widthCos = beam->width * cosine;
    widthSin = beam->width * sine;
    heightCos = beam->height * cosine;
    heightSin = beam->height * sine;
    negativeWidth = -widthCos;
    vertices[0].v.ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * negativeWidth);
    vertices[0].v.ob[1] = (s32)(beam->position.y + widthSin);
    vertices[0].v.ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * negativeWidth);
    vertices[0].v.flag = 0;
    vertices[1].v.ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * widthCos);
    vertices[1].v.ob[1] = (s32)(beam->position.y - widthSin);
    vertices[1].v.ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * widthCos);
    vertices[1].v.flag = 0;
    cosine = widthCos - heightSin;
    vertices[2].v.ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * cosine);
    vertices[2].v.ob[1] = (s32)(beam->position.y - widthSin - heightCos);
    vertices[2].v.ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * cosine);
    vertices[2].v.flag = 0;
    cosine = -(widthCos + heightSin);
    vertices[3].v.ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * cosine);
    vertices[3].v.ob[1] = (s32)(beam->position.y + widthSin - heightCos);
    vertices[3].v.ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * cosine);
    vertices[3].v.flag = 0;
    return base;
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 bite_blood_update_attached(BeamEffect *beam) {
    u8 angle;
    f32 heightWave;
    f32 widthWave;
    BiteBloodMotion *state = (BiteBloodMotion *)(beam + 1);

    state->widthPhase += state->widthStep * gFrameTicks;
    state->heightPhase += state->heightStep * gFrameTicks;
    angle = state->widthPhase - 0x40;
    widthWave = effect_cos_byte(angle);
    heightWave = effect_cos_byte(state->heightPhase - 0x40);
    beam->width += ((state->baseWidth + state->widthAmplitude * widthWave) - beam->width) * 0.5f;
    beam->height += ((state->baseHeight + state->heightAmplitude * heightWave) - beam->height) * 0.5f;
    return 1;
}

void bite_blood_clear_points(TimedEffect *effect) {
    BiteBloodState *list;
    s32 i;

    list = (BiteBloodState *)(effect + 1);
    list->attachedCount = 0;
    list->pending = 0.0f;
    for (i = 0; i < 11; i++) {
        BiteBloodNode *entry = &list->nodes[i];

        if (list->nodes[i].beam != NULL) {
            effect_destroy(entry->beam);
        }
        entry->beam = NULL;
        entry->timer = 0;
        entry->next = NULL;
    }
}
void bite_blood_event(TimedEffect *effect, EffectEvent *event, u8 code) {
    Actor *actor;
    EffectOwner *owner;

    actor = ((EffectOwner *)(effect + 1))->actor;
    if ((code == 0) || (code == 0x13)) {
        if ((actor == event->subject.actor) ||
            (event->unk_04.key == ((EffectOwner *)(effect + 1))->actorKey)) {
            effect_destroy(effect);
        }
    } else {
        owner = (EffectOwner *)(effect + 1);
        if (code == 0x2D) {
            if (owner->actor == event->subject.actor) {
                owner->actor = event->unk_04.actor;
                owner->actorKey = event->unk_09;
                return;
            }
            if (owner->actor == event->unk_04.actor) {
                owner->actor = event->subject.actor;
                owner->actorKey = event->unk_08;
            }
        }
    }
}
void bite_blood_clear_points(TimedEffect *);

void bite_blood_free_later(TimedEffect *effect) {
    bite_blood_clear_points(effect);
    timed_effect_free_later(effect);
}
void bite_blood_free(TimedEffect *effect) {
    bite_blood_clear_points(effect);
    timed_effect_free(effect);
}

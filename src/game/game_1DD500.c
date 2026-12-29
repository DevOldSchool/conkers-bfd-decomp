#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1DD500.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 arc_point_liquid_trail(s32 arg0, s32 arg1, f32 x, f32 y, f32 z, s32 arg5, s32 arg6, s32 arg7, s16 pitch,
                           s16 yaw, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 eventKey) {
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
static const f32 D_800AA120[3] = { 0.0f, -12.0f, 96.0f };

/*
 * The optional arg1 actor supplies the effect profile; arg0 supplies the
 * position/transform. Model bytes 83/165 or an absent arg1 select profile 4
 * locally, before the descriptor-variant checks.
 */
void bite_blood_burst_create(Actor *arg0, Actor *arg1) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;
    u8 shade;
    Game71820Hit hit;
    s32 effectProfileIndex;

    if ((arg0 != NULL) && (arg0->jointMatrices != NULL) && ((arg0->hiddenViews & 0xF) != 0xF)) {
        collision_get_actor_ground(&hit, arg0);
        effectProfileIndex = arg1 != NULL ?
            ((arg1->id == 0x53 || arg1->id == 0xA5) ?
                4 : actor_get_fragment_effect_profile_index(arg1)) : 4;
        if (effectProfileIndex != 0x63) {
            if (D_800A3FD8[effectProfileIndex].variant != 2) {
                shade = (arg0->facingAngle >> 8) + 0x40;
                matrix_transform_offset(D_800AA120, &config.position, (s32)&arg0->jointMatrices[6]);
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
                if (D_800A3FD8[effectProfileIndex].variant == 1) {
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
typedef struct Game1DD500Source {
    u8 pad0[0x14];
    Vec3f position;
} Game1DD500Source;
s32 collision_search_ground(f32 *, s32, f32, Game71820Hit *);
s32 collision_find_ground(f32 *, u16, f32, void *);
void *ground_stain_create_growing(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

void actor_create_wide_splatter(Game1DD500Source *arg0, u8 arg1, s32 group) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;
    Game71820Hit hit;
    s32 count;
    Game71820Hit probe;
    Vec3f top;
    Vec3f pos;
    Vec3f base;
    Game71820Hit baseProbe;

    if (arg0 == NULL) {
        return;
    }
    collision_get_actor_ground(&hit, arg0);
    config.position.x = arg0->position.x;
    config.position.y = arg0->position.y;
    config.position.z = arg0->position.z;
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
    probe.object = 0;
    probe.flags = 0;
    probe.active = 0;
    probe.field20 = NULL;
    probe.height = -10000.0f;
    top.y = arg0->position.y + 100.0f;
    if (count != 0) {
        for (;;) {
            math_polar_to_xy((s16)(random_u32() & 0xFF), random_fraction() * 100.0f + 110.0f, &pos.x, &pos.z);
            pos.x += arg0->position.x;
            pos.z += arg0->position.z;
            top.x = pos.x;
            top.z = pos.z;
            if (collision_find_ground(&top.x, 0, arg0->position.y - 500.0f, &probe) == 0) {
                return;
            }
            pos.y = probe.height;
            if (probe.active == 3) {
                return;
            }
            pos.y += 10.0f;
            if (random_u32() & 1) {
                liquid_splat_create(0, random_fraction() * 4.5f + 15.0f, random_fraction() * 100 + 155, probe.points, &pos.x, 0x64, 0, 1, 0, arg1, group);
            } else {
                liquid_splash_sprite_create(0, random_fraction() * 5.9f + 6.1f, random_fraction() * 100 + 155, &pos.x, 1, arg1, group);
            }
            count--;
            if (count == 0) {
                break;
            }
        }
    }
    base.x = arg0->position.x;
    base.y = arg0->position.y;
    base.z = arg0->position.z;
    baseProbe.field20 = NULL;
    baseProbe.active = 0;
    baseProbe.flags = 0;
    baseProbe.object = 0;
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
        ground_stain_create_growing((random_fraction() * 40.0f + 120.0f) * 0.001f, (random_fraction() * 123.0f + 123.0f) * 0.00001f, random_u32() % 101U + 0x9B, random_u32() % 101U + 0x64, random_u32() % 56U + 0x46, (s32)baseProbe.points, &base, 0, 1, arg1, group);
    }
}
void *memcpy(void *, const void *, u32);
/* The independent wrapper preserves the allocator result in v0. */
s32 actor_get_fragment_effect_profile_index(void *);

typedef struct Game1DD500SparkMotion {
    Vec3f velocity;
    f32 fieldC;
    u8 field10;
    u8 field11;
    s8 field12;
    s8 field13;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 field24;
    u8 field25;
    u8 pad26[2];
} Game1DD500SparkMotion;

typedef struct Game1DD500Node {
    BeamEffect *object;
    s32 state;
    struct Game1DD500Node *next;
} Game1DD500Node;

typedef struct Game1DD500Packet {
    Actor *owner;
    u8 id;
    s32 count;
    Game1DD500Node nodes[11];
    f32 time;
    u8 kind;
} Game1DD500Packet;

void *bite_blood_create(Actor *arg0, Actor *arg1, s16 arg2, u8 arg3, s32 group) {
    TimedEffect *result;
    Game1DD500Packet packet;
    s32 classification;
    u8 timed;
    s16 lifetime;
    EffectOwner marker;

    if (arg0 == NULL) {
        return NULL;
    }
    classification = arg1 != NULL ?
        ((arg1->id == 0x53 || arg1->id == 0xA5) ? 4 : actor_get_fragment_effect_profile_index(arg1)) : 4;
    if (classification == 0x63) {
        return NULL;
    }
    if (D_800A3FD8[classification].variant == 2) {
        return NULL;
    }
    if (D_800A3FD8[classification].variant == 1) {
        packet.kind = 1;
    } else {
        packet.kind = 0;
    }
    marker.actor = arg0;
    marker.actorKey = arg0->unique_id;
    timed_effect_send_event(&marker, 0x13);
    timed = 0;
    if (arg2 == -1) {
        lifetime = 0x12C;
    } else {
        lifetime = arg2;
        timed = 1;
    }
    packet.owner = arg0;
    packet.id = arg0->unique_id;
    packet.count = 0;
    packet.time = 0.0f;
    {
        s32 index;

        for (index = 0; index < 11; index++) {
            packet.nodes[index].object = 0;
            packet.nodes[index].state = 0;
            packet.nodes[index].next = 0;
        }
    }
    result = timer_callback_object_create_without_draw_callback(lifetime, -1, 0x13, timed, 0xF, 0x98, arg3, group);
    if (result != NULL) {
        memcpy(result + 1, &packet, 0x98);
    }
    return result;
}
typedef struct Game1DD500Mount {
    /* 0x00 */ u8 joint;
    /* 0x04 */ Vec3f offset;
} Game1DD500Mount; /* size 0x10 */

void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
void bite_blood_clear_points(TimedEffect *);

/* Joint and joint-space point of the eleven nodes of bite_blood_update's list. */
static const Game1DD500Mount D_800AA12C[11] = {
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
static const Game1DD500Mount D_800AA1DC[11] = {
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

void bite_blood_update(TimedEffect *arg0) {
    Game1DD500Packet *list = (Game1DD500Packet *)(arg0 + 1);
    u8 failed;

    failed = 0;
    if (list->owner->interaction_state == 0 || list->owner->unique_id != list->id) {
        failed = 1;
    }
    if (!failed) {
        Game1DD500Node *head;
        Game1DD500Node *last;
        s32 i;
        u32 count;

        if (list->owner->jointMatrices == NULL) {
            goto clear;
        }
        head = NULL;
        last = NULL;
        if ((list->owner->hiddenViews & 0xF) != 0xF) {
            count = 0;
            for (i = 0; i < 11; i++) {
                Game1DD500Node *node = &list->nodes[i];
                s32 keep;

                if (node->object != NULL) {
                    node->object->unk_40 = node->object->position;
                    matrix_transform_offset(list->owner->id == 0x36 ? &D_800AA1DC[i].offset : &D_800AA12C[i].offset,
                                  &node->object->position,
                                  list->owner->id == 0x36 ? (s32)&list->owner->jointMatrices[D_800AA1DC[i].joint] : (s32)&list->owner->jointMatrices[D_800AA12C[i].joint]);
                    node->state -= gFrameTicks;
                    if (node->state < 0) {
                        Vec3f *velocity = &((Game1DD500SparkMotion *)(node->object + 1))->velocity;

                        velocity->x = (node->object->position.x - node->object->unk_40.x) * gFrameTimeStepInverse;
                        velocity->y = 0.0f;
                        velocity->z = (node->object->position.z - node->object->unk_40.z) * gFrameTimeStepInverse;
                        beam_effect_set_callbacks(node->object, 0x10, 0x1B, 0, 0x10);
                        node->object->flags |= 1;
                        node->object = NULL;
                        list->count--;
                        keep = 1;
                    } else {
                        keep = 0;
                    }
                } else {
                    keep = 1;
                }
                if (keep) {
                    if (last == NULL) {
                        last = node;
                    }
                    node->next = head;
                    head = node;
                    count++;
                }
            }
            if (count != 0) {
                list->time += random_fraction() * 307.0f * 0.001f * gFrameTimeStep;
                if (list->time > 1.0f) {
                    BeamEffectParams packet;
                    Game1DD500SparkMotion motion;

                    last->next = head;
                    packet.texture = gLiquidDripBeamTextures[list->kind];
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
                    motion.field10 = 0;
                    motion.field11 = 0;
                    packet.unk_28.x = 0.0f;
                    packet.unk_28.y = 0.0f;
                    packet.unk_28.z = 0.0f;
                    motion.field25 = list->kind;
                    motion.field24 = random_u32() & 1;
                    packet.width = 0.0f;
                    packet.height = 0.0f;
                    motion.field14 = 5.0f;
                    motion.field18 = 25.0f;
                    motion.field1C = 2.0f;
                    motion.field20 = 8.0f;
                    do {
                        u32 skip;
                        s32 index;
                        BeamEffect *result;

                        skip = random_u32() % count;
                        while (skip--) {
                            last = head;
                            head = head->next;
                        }
                        index = head - list->nodes;
                        packet.intensity = random_u32() % 101 + 100;
                        packet.alpha = random_u32() % 101 + 0x9B;
                        motion.field12 = random_u32() % 5 + 4;
                        motion.field13 = random_u32() % 5 + 4;
                        motion.fieldC = (random_fraction() * 506.0f + -703.0f) * 0.001f;
                        matrix_transform_offset(&D_800AA12C[index].offset, &packet.position, (s32)&list->owner->jointMatrices[D_800AA12C[index].joint]);
                        packet.unk_28 = packet.position;
                        result = beam_effect_create(&packet, 0x11, 0, 0, 0x10, ((random_u32() % 1) ? 1 : 0) | 2, 0x28, arg0->unk_0C, arg0->link.group);
                        head->object = result;
                        if (result != NULL) {
                            memcpy(result + 1, &motion, sizeof(motion));
                            head->state = random_u32() % 31 + 20;
                            head = head->next;
                            count--;
                            last->next = head;
                            list->count++;
                        }
                        list->time -= 1.0f;
                    } while (list->time > 1.0f && count != 0);
                }
            }
        } else {
        clear:
            if (list->count != 0) {
                bite_blood_clear_points(arg0);
            }
        }
    }
    if (failed) {
        arg0->timer = -1;
    }
}
s32 collision_find_ground(f32 *, u16, f32, void *);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

s32 func_151B118C(BeamEffect *arg0) {
    f32 displacementX;
    f32 displacementZ;
    f32 displacementY;
    Game1DD500SparkMotion *motion;
    s8 alive;
    f32 oldY;
    f32 previousZ;
    f32 previousX;
    f32 collisionPosition[3];
    f32 effectPosition[3];
    f32 effectSize;

    oldY = arg0->position.y;
    motion = (Game1DD500SparkMotion *)(arg0 + 1);
    previousX = motion->velocity.x;
    previousZ = motion->velocity.z;
    alive = 1;
    motion->velocity.x *= 0.25f * gFrameTimeStep;
    motion->velocity.z *= 0.25f * gFrameTimeStep;
    displacementX = (motion->velocity.x + previousX) * 0.5f * gFrameTimeStep;
    displacementY = motion->velocity.y * gFrameTimeStep + motion->fieldC * gFrameTimeStep * gFrameTimeStep * 0.5f;
    displacementZ = (motion->velocity.z + previousZ) * 0.5f * gFrameTimeStep;
    motion->velocity.y += motion->fieldC * gFrameTimeStep;
    arg0->position.x += displacementX;
    arg0->position.y += displacementY;
    arg0->position.z += displacementZ;
    arg0->unk_40.x += displacementX;
    arg0->unk_40.y += displacementY;
    arg0->unk_40.z += displacementZ;
    arg0->unk_40.x = arg0->position.x + (arg0->unk_40.x - arg0->position.x) * 0.70600003f;
    arg0->unk_40.y = arg0->position.y + (arg0->unk_40.y - arg0->position.y) * 0.70600003f;
    arg0->unk_40.z = arg0->position.z + (arg0->unk_40.z - arg0->position.z) * 0.70600003f;
    if (motion->field24 != 0) {
        collisionPosition[0] = arg0->position.x;
        collisionPosition[1] = oldY - arg0->height;
        collisionPosition[2] = arg0->position.z;
        if (collision_find_ground(collisionPosition, 0, arg0->position.y - arg0->height, &arg0->ground) != 0) {
            effectPosition[0] = collisionPosition[0];
            effectPosition[1] = arg0->ground.height + 5.0f;
            effectPosition[2] = collisionPosition[2];
            effectSize = ((motion->field14 + motion->field1C * 0.5f) + (motion->field18 + motion->field20 * 0.5f)) * 0.5f;
            if (random_u32() & 1) {
                liquid_splat_create(motion->field25, effectSize * 1.7f, arg0->alpha, arg0->ground.points,
                              effectPosition, 0x64, 0, 1, 0, arg0->unk_0C, arg0->link.group);
            } else {
                liquid_splash_sprite_create(motion->field25, effectSize * 0.68f, arg0->alpha, effectPosition, 1,
                              arg0->unk_0C, arg0->link.group);
            }
            alive = 0;
        }
    }
    return alive;
}
s32 func_151B1478(BeamEffect *arg0) {
    s16 timer;
    s32 temp_v1;

    timer = arg0->timer;
    if (timer < 0x20) {
        temp_v1 = timer * 8;
        if (temp_v1 < arg0->alpha) {
            arg0->alpha = temp_v1;
        }
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 cosf(f32);
f32 sinf(f32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *func_151B14AC(BeamEffect *arg0, s16 arg1) {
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

    double_buffer_get(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &fresh);
    base = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(arg0->vertexBuffers[arg1], arg0->templateVertices, 0x40U);
            memcpy((Vtx *)arg0->vertexBuffers[arg1] + 4, arg0->templateVertices, 0x40U);
        }
    } else {
        return NULL;
    }
    sign = -1.0f;
    negativeWidth = (gViewYawCos[arg1] * (arg0->unk_40.x - arg0->position.x) -
             (arg0->unk_40.z - arg0->position.z) * gViewYawSin[arg1]) * gFrameTimeStepInverse;
    if (negativeWidth < 0.0f) {
        sign = 1.0f;
        negativeWidth = -negativeWidth;
    }
    angle = sqrtf(negativeWidth) * 0.25f;
    if (1.5707964f < angle) angle = 1.5707964f;
    angle *= sign;
    sine = sinf(angle);
    cosine = cosf(angle);
    widthCos = arg0->width * cosine;
    widthSin = arg0->width * sine;
    heightCos = arg0->height * cosine;
    heightSin = arg0->height * sine;
    negativeWidth = -widthCos;
    vertices[0].v.ob[0] = (s32)(arg0->position.x + gViewYawCos[arg1] * negativeWidth);
    vertices[0].v.ob[1] = (s32)(arg0->position.y + widthSin);
    vertices[0].v.ob[2] = (s32)(arg0->position.z - gViewYawSin[arg1] * negativeWidth);
    vertices[0].v.flag = 0;
    vertices[1].v.ob[0] = (s32)(arg0->position.x + gViewYawCos[arg1] * widthCos);
    vertices[1].v.ob[1] = (s32)(arg0->position.y - widthSin);
    vertices[1].v.ob[2] = (s32)(arg0->position.z - gViewYawSin[arg1] * widthCos);
    vertices[1].v.flag = 0;
    cosine = widthCos - heightSin;
    vertices[2].v.ob[0] = (s32)(arg0->position.x + gViewYawCos[arg1] * cosine);
    vertices[2].v.ob[1] = (s32)(arg0->position.y - widthSin - heightCos);
    vertices[2].v.ob[2] = (s32)(arg0->position.z - gViewYawSin[arg1] * cosine);
    vertices[2].v.flag = 0;
    cosine = -(widthCos + heightSin);
    vertices[3].v.ob[0] = (s32)(arg0->position.x + gViewYawCos[arg1] * cosine);
    vertices[3].v.ob[1] = (s32)(arg0->position.y + widthSin - heightCos);
    vertices[3].v.ob[2] = (s32)(arg0->position.z - gViewYawSin[arg1] * cosine);
    vertices[3].v.flag = 0;
    return base;
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 func_151B1828(BeamEffect *arg0) {
    u8 angle;
    f32 second;
    f32 first;
    Game1DD500SparkMotion *state = (Game1DD500SparkMotion *)(arg0 + 1);

    state->field10 += state->field12 * gFrameTicks;
    state->field11 += state->field13 * gFrameTicks;
    angle = state->field10 - 0x40;
    first = effect_cos_byte(angle);
    second = effect_cos_byte(state->field11 - 0x40);
    arg0->width += ((state->field14 + state->field1C * first) - arg0->width) * 0.5f;
    arg0->height += ((state->field18 + state->field20 * second) - arg0->height) * 0.5f;
    return 1;
}

void bite_blood_clear_points(TimedEffect *arg0) {
    Game1DD500Packet *list;
    s32 i;

    list = (Game1DD500Packet *)(arg0 + 1);
    list->count = 0;
    list->time = 0.0f;
    for (i = 0; i < 11; i++) {
        Game1DD500Node *entry = &list->nodes[i];

        if (list->nodes[i].object != NULL) {
            effect_destroy(entry->object);
        }
        entry->object = NULL;
        entry->state = 0;
        entry->next = NULL;
    }
}
void bite_blood_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Actor *actor;
    EffectOwner *owner;

    actor = ((EffectOwner *)(arg0 + 1))->actor;
    if ((arg2 == 0) || (arg2 == 0x13)) {
        if ((actor == arg1->subject.actor) ||
            (arg1->unk_04.key == ((EffectOwner *)(arg0 + 1))->actorKey)) {
            effect_destroy(arg0);
        }
    } else {
        owner = (EffectOwner *)(arg0 + 1);
        if (arg2 == 0x2D) {
            if (owner->actor == arg1->subject.actor) {
                owner->actor = arg1->unk_04.actor;
                owner->actorKey = arg1->unk_09;
                return;
            }
            if (owner->actor == arg1->unk_04.actor) {
                owner->actor = arg1->subject.actor;
                owner->actorKey = arg1->unk_08;
            }
        }
    }
}
void bite_blood_clear_points(TimedEffect *);

void bite_blood_free_later(TimedEffect *arg0) {
    bite_blood_clear_points(arg0);
    timed_effect_free_later(arg0);
}
void bite_blood_free(TimedEffect *arg0) {
    bite_blood_clear_points(arg0);
    timed_effect_free(arg0);
}

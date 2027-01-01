#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/windmill_and_cutscene_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* actor_death_model_7f_burst gives model_effect_emit five model IDs and their size factors.
 * It picks one pair at random per particle.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gModel7FDeathModels[5] = { 6, 6, 6, 82, 82 };
const f32 gModel7FDeathScales[5] = { 0.2f, 0.2f, 0.2f, 0.2f, 0.2f };

s32 actor_take_hit(void *, s32, u16, s32);

void windmill_hit_first_actor_on_contact(s32 firstObjectId, s32 secondObjectId) {
    s32 objectIndex;

    if (gFirstActorStunned == 0) {
        objectIndex = (PlacedObject *)placed_object_find_by_id((u8)firstObjectId) - gPlacedObjects;
        if (gPlacedObjectContactMasks[objectIndex] & 1) {
            actor_take_hit(gActors, 0x3F, 0x6E00, -1);
            return;
        }
        objectIndex = (PlacedObject *)placed_object_find_by_id((u8)secondObjectId) - gPlacedObjects;
        if (gPlacedObjectContactMasks[objectIndex] & 1) {
            actor_take_hit(gActors, 0x3F, 0xEE00, -1);
        }
    }
}
extern void ground_vapor_create_near_camera(void *arg0, f32 arg1, f32 arg2);

void zone_create_ground_vapor(void *actor, Zone *zone) {
    s32 bottom;

    bottom = zone->y;
    ground_vapor_create_near_camera(actor, (f32)(zone->y + zone->height), (f32)bottom);
}
typedef struct GroundVaporSway {
    u8 phaseX, phaseZ, stepX, stepZ;
    f32 amplitudeX, amplitudeZ, damping;
} GroundVaporSway;
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);

void ground_vapor_update(TimedEffect *effect) {
    GroundVaporState *state;
    SpriteEffectParams packet;

    state = (GroundVaporState *)(effect + 1);
    state->counter += (1352.0f + random_fraction() * 1698.0f) * 0.0001f * gFrameTimeStep;
    if (state->counter > 1.0f) {
        GroundVaporSway extension;
        extension.damping = 0.97047f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x46;
        packet.fadeRate = 3;
        packet.flags = 0x80DE07;
        packet.primMode = 8;
        packet.envMode = 6;
        extension.phaseX = 0;
        extension.phaseZ = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.updateCallback = 0x16;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 0x46;
        packet.red = 0xC7;
        packet.green = 0x78;
        packet.blue = 8;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x30;
        packet.green2 = 0xE;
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
            extension.stepX = random_u32() % 5U + 4;
            extension.stepZ = random_u32() % 5U + 4;
            extension.amplitudeX = random_fraction() * 11.0f;
            extension.amplitudeZ = random_fraction() * 11.0f;
            packet.gravity = random_fraction() * 0.172f + 0.098000005f;
            packet.flags &= ~0xC0;
            packet.flags |= (random_u32() & 1 ? 0x40 : 0) | (random_u32() & 1 ? 0x80 : 0);
            packet.alpha = random_u32() % 101U + 0x64;
            packet.timer = random_u32() % 51U + 0x50;
            packet.halfWidth = packet.halfHeight = random_fraction() * 71.0f + 80.0f;
            result = sprite_effect_create_with_ground(&packet, 0, NULL, 0x10, effect->eventKey, effect->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}

/* Call context: sprite_apply_horizontal_sway: unique active project prototype */
/* Call context: vector_damp: unique active project prototype */
void sprite_apply_horizontal_sway(s32, s32, s32, s32);
void vector_damp(void *, f32, s32);

s32 sprite_effect_sway_and_damp(s32 sprite, s32 previousPosition) {
    SpriteSway *savedMotion;
    SpriteSway *motion;

    motion = (SpriteSway *)((SpriteEffect *)sprite + 1);
    savedMotion = motion;
    sprite_apply_horizontal_sway(sprite, (s32)((SpriteSway *)((SpriteEffect *)sprite + 1))->amplitude, (s32)motion,
                                 (s32)((SpriteSway *)((SpriteEffect *)sprite + 1))->phaseStep);
    vector_damp(&((SpriteEffect *)sprite)->velocity, motion->damping, (s32)motion);
    return 1;
}
struct ColourFramebufferEffect;
struct ColourFramebufferEffect *colour_framebuffer_create(void *, s32, u8, s32);

void cutscene_create_grayscale_filter(s16 lifetime, u8 eventKey, void *group) {
    struct {
        s8 flags;
        s8 updateCallback;
        s8 applyCallback;
        u8 unk_3;
        s16 timer;
        s8 eventCallback;
    } descriptor;

    descriptor.flags = 1;
    descriptor.updateCallback = -1;
    descriptor.applyCallback = 2;
    descriptor.eventCallback = 0;
    descriptor.timer = lifetime;
    colour_framebuffer_create(&descriptor.flags, 0, eventKey, (s32) group);
}
void colour_copy_green_to_rgb(s32 arg0, s32 arg1, s32 arg2);

void colour_framebuffer_grayscale_from_green(s32 effect, s32 pixels) {
    colour_copy_green_to_rgb(pixels, pixels + 0x1ECC0, pixels);
}
typedef struct CutscenePuffTimers {
    s16 puff;
    s16 spark;
} CutscenePuffTimers;

typedef struct CutscenePuffEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D;
    s16 timer;
    u8 unk_10[0x18];
    CutscenePuffTimers timers;
} CutscenePuffEmitter;

typedef struct ScreenSwayMotion {
    f32 centerX, amplitude, phase, angularSpeed;
} ScreenSwayMotion;

u8 liquid_pick_drop_texture_kind_0(void);

void cutscene_update_puffs_and_sparks(CutscenePuffEmitter *emitter) {
    ScreenEffect *result;
    struct {
        ScreenSwayMotion motion;
        ScreenEffectParams packet;
    } puff;
    CutscenePuffTimers *timers;
    ScreenEffectParams spark;

    timers = &emitter->timers;
    timers->puff -= gFrameTicks;
    if (timers->puff < 0) {
        puff.motion.centerX = random_fraction() * 280.0f + -140.0f;
        puff.motion.amplitude = random_fraction() * 50.0f;
        puff.motion.phase = 2.0f * (random_fraction() * 3.1415927f);
        puff.motion.angularSpeed = random_fraction() * 0.268f;
        puff.packet.x = 0.0f;
        puff.packet.y = 0.0f;
        random_fraction();
        puff.packet.texture = 0xFF;
        puff.packet.halfWidth = 1.0f;
        puff.packet.halfHeight = 115.0f;
        puff.packet.timer = random_u32() % 71U + 20;
        if (emitter->timer < puff.packet.timer) {
            puff.packet.timer = emitter->timer;
        }
        puff.packet.flags = 0x21;
        puff.packet.fadeTime = 1;
        puff.packet.fadeRate = 0xFF;
        puff.packet.eventCallback = 0;
        puff.packet.env[0] = 0xFF;
        puff.packet.env[1] = 0xFF;
        puff.packet.env[2] = 0xFF;
        puff.packet.env[3] = random_u32() % 71U + 40;
        puff.packet.prim[0] = 0xFF;
        puff.packet.prim[1] = 0xFF;
        puff.packet.prim[2] = 0xFF;
        puff.packet.prim[3] = 0xFF;
        puff.packet.intensity = 0xFF;
        puff.packet.renderFlags = 0;
        puff.packet.geometrySet = 0x200004;
        puff.packet.geometryClear = 0x1F0601;
        puff.packet.renderMode = 0x19;
        puff.packet.combineMode = 0x54;
        puff.packet.renderFlags2 = 0x80;
        puff.packet.renderFlags3 = 0x20;
        puff.packet.primMode = 0;
        puff.packet.envMode = 0xA;
        puff.packet.view = 0;
        result = screen_effect_create(&puff.packet, 6, 0, 0, 0x10, emitter->eventKey, emitter->group);
        if (result != NULL) {
            memcpy(result + 1, &puff.motion, sizeof(puff.motion));
        }
        timers->puff = random_u32() % 41U + 45;
    }
    timers->spark -= gFrameTicks;
    if (timers->spark < 0) {
        spark.x = random_fraction() * 280.0f + -140.0f;
        spark.y = random_fraction() * 200.0f + -100.0f;
        spark.halfWidth = spark.halfHeight = 2.0f * random_fraction() + 1.0f;
        spark.texture = liquid_pick_drop_texture_kind_0();
        spark.timer = random_u32() % 7U + 5;
        if (emitter->timer < spark.timer) {
            spark.timer = emitter->timer;
        }
        spark.flags = 1 | (random_u32() ? 2 : 0) | (random_u32() ? 4 : 0) | 0x20;
        spark.fadeTime = 1;
        spark.fadeRate = 0xFF;
        spark.eventCallback = 0;
        spark.env[0] = 0xFF;
        spark.env[1] = 0xFF;
        spark.env[2] = 0xFF;
        spark.env[3] = random_u32() % 121U + 80;
        spark.prim[0] = 0xFF;
        spark.prim[1] = 0xFF;
        spark.prim[2] = 0xFF;
        spark.prim[3] = 0xFF;
        spark.intensity = 0xFF;
        spark.renderFlags = 0;
        spark.geometrySet = 0x200004;
        spark.geometryClear = 0x1F0601;
        spark.renderMode = 0x19;
        spark.combineMode = 0x55;
        spark.renderFlags2 = 0x80;
        spark.renderFlags3 = 0x20;
        spark.primMode = 0;
        spark.envMode = 7;
        spark.view = 0;
        screen_effect_create(&spark, 0, 0, 0, 0, emitter->eventKey, emitter->group);
        timers->spark = random_u32() % 11U + 3;
    }
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 screen_effect_sway_x(ScreenEffect *sprite) {
    f32 *motion;

    motion = (f32 *)(sprite + 1);
    motion[2] = (motion[3] * gFrameTimeStep) + motion[2];
    motion[2] = math_wrap_two_pi(motion[2]);
    sprite->x = (f32) (motion[0] + (motion[1] * sinf(motion[2])));
    return 1;
}
void particle_emitter_create(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);

void particle_emitter_create_at_actor_joint(s32 actorIndex, s32 jointIndex, s32 lifetime, s32 radius, u8 eventKey,
                                            s32 group) {
    particle_emitter_create(1, 0, 0, 0xD, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0, 0xFF, 0, 1, 0, 0,
                            0, 0, 0xAA, 0xAA, 0xAA, 0xAA, lifetime, radius, 0, actorIndex, 0xF0, 0x50, 0x50, 1, 4,
                                0, 1, 0, 0,
                            0, jointIndex, 0, (u8) (s32) eventKey, group);
}

void actor_destroy_group_zero_particle_emitters(void) {
    EffectLink *node;

    node = gGroupZeroParticleEmitters;
    gEffectWalkDepth++;
    while (node != 0) {
        gEffectWalkNext[gEffectWalkDepth] = node->next;
        if (gDebugActorIndex == ((ParticleSpriteEmitter *)node)->data[0x1B]) {
            effect_destroy(node);
        }
        node = gEffectWalkNext[gEffectWalkDepth];
    }
    gEffectWalkDepth--;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void shot_tracer_create(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s16, u16, s8, s16, s16, s32, u8, u8,
                        s32, u8, u8, f32, f32, f32, f32, f32, f32);
void shot_tracer_attach(s32, u8, s16, s32, f32, f32, f32, f32, f32, f32, s16, s16, u16, u8);

void actor_fire_joint_2_or_3_tracers(s32 owner) {
    f32 near_x;
    f32 near_y;
    f32 near_z;
    f32 far_x;
    f32 far_y;
    f32 far_z;
    s32 index;
    /* Keep the matrix snapshot in its local home across the transform call. */
    void *matrix[1];
    f32 (*matrices)[4][4];

    matrices = gActorCurrent->jointMatrices;
    if (matrices != NULL) {
        if (owner == 0) {
            index = 3;
        } else {
            index = 2;
        }
        matrix[0] = matrices[index];
        near_x = 0.0f;
        near_y = 0.0f;
        near_z = -20.0f;
        matrix_transform_point(matrix[0], 0.0f, 0.0f, -20.0f, &near_x, &near_y, &near_z);
        far_x = 0.0f;
        far_y = 0.0f;
        far_z = -150.0f;
        matrix_transform_point(matrix[0], 0.0f, 0.0f, -150.0f, &far_x, &far_y, &far_z);
        shot_tracer_create(0, near_x, near_y, near_z, far_x, far_y, far_z,
                     40.0f, 0.0f, 2.0f, 120.0f, 60, 35,
                     0, 0, 0, 0, 0, 0, 0, 0, 0,
                     0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        owner = (s32)gActorCurrent;
        shot_tracer_attach(owner, ((Actor *)owner)->unique_id,
                     (s16)index, -1, 0.0f, 0.0f, -39.0f,
                     0.0f, 0.0f, -150.0f, 3, 255, 4, 0);
    }
}
void rain_update(s32);
void windmill_hit_first_actor_on_contact(s32, s32);

void level_the_windmill_update(s32 arg0) {
    if (gLevel == LEVEL_THE_WINDMILL) {
        rain_update(0);
        windmill_hit_first_actor_on_contact(0xE2, 0xE1);
        return;
    }
    windmill_hit_first_actor_on_contact(0xDF, 0xDE);
}

typedef struct CutsceneModelTrailTarget {
    ModelEffect *object;
    s32 zero;
} CutsceneModelTrailTarget;

void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void vector_to_yaw_pitch(Vec3f *, f32 *, f32 *);
void *trail_create_with_linked_sprite(void *, u8, u32, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void cutscene_launch_model_with_trail(Vec3f *start, Vec3f *end, u8 eventKey, s32 group) {
    ModelEffectParams packet;
    Vec3f delta;
    f32 length;
    f32 inverse_length;
    ModelEffect *created;
    CutsceneModelTrailTarget link;
    void **trailSlot;

    link.zero = 0;
    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    if (vector_normalize(&delta.x, &delta.x, &length, &inverse_length) != 0) {
        packet.bounce = packet.groundOffset = 1.0f;
        packet.xzScale = packet.yScale = 0.7f;
        packet.position = *start;
        packet.velocity.x = delta.x * 80.0f;
        packet.velocity.y = delta.y * 80.0f;
        packet.velocity.z = delta.z * 80.0f;
        vector_to_yaw_pitch(&packet.velocity, &packet.rotation.y, &packet.rotation.x);
        packet.scale.z = packet.scale.y = packet.scale.x = 1.0f;
        packet.rotation.z = 0.0f;
        packet.rotationSpeed = gVectorZero;
        packet.flags = 0x19A0;
        packet.timer = 0x12C;
        packet.modelIndex = 0xD2;
        packet.callbackSet = 7;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback = 8;
        packet.updateCallback2 = 0;
        packet.groundCallback = 0;
        packet.secondListCallback = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.impactCallback = 0;
        packet.matrixCallback = 2;
        packet.lightMode = 0;
        packet.actor = 0;
        packet.actorKey = 0;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.soundHandle = 0;
        packet.gravity = 0.0f;
        created = model_effect_create_with_params(&packet, 3, 0xFF, 0, 4, eventKey, group);
        if (created != 0) {
            trailSlot = (void **)(created + 1);
            memcpy(trailSlot, &link.zero, 4);
            link.object = created;
            *trailSlot = trail_create_with_linked_sprite(&link, 1, sizeof(link), eventKey, group);
        }
    }
}
void cutscene_model_release_trail(ModelEffect *arg0);

void cutscene_model_release_trail(ModelEffect *model) {
    void **trailSlot = (void **)(model + 1);

    if (*trailSlot != 0) {
        effect_destroy((void *)*trailSlot);
    }
}

void cutscene_model_with_trail_free_later(void *model) {
    cutscene_model_release_trail(model);
    model_effect_free_later(model);
}
void cutscene_model_with_trail_free(void *model) {
    cutscene_model_release_trail(model);
    model_effect_free(model);
}
typedef struct GameDC6B0Burst {
    s16 count, countRange;
    u8 kind, pad5;
    u16 field6;
    s32 flags, fieldC;
    s16 timer, timerRange;
    s32 field14, field18;
    u8 field1C, field1D, field1E, field1F, field20;
    u8 field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    Vec3f position;
    s16 yaw, pitch, yawRange, pitchRange;
    f32 speed, speedRange, field54, field58;
    u32 field5C;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 pad65[3];
    f32 field68;
} GameDC6B0Burst;

void sprite_effect_emit(GameDC6B0Burst *, u8, u8, s32);
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void actor_death_model_7f_burst(Actor *actor, s32 eventKey, s32 group) {
    Vec3f position;
    GameDC6B0Burst burst;
    RandomModelBurst emission;

    {
        Vec3f *src = (Vec3f *)&actor->x_position;

        position.x = src->x;
        position.y = src->y + 30.0f;
        position.z = src->z;
    }
    burst.count = 10;
    burst.countRange = 7;
    burst.kind = 0x6C;
    burst.field6 = 0x5103;
    burst.flags = 0x200005;
    burst.timer = 30;
    burst.timerRange = 15;
    burst.field1F = 0xFF;
    burst.field1C = 0x7F;
    burst.fieldC = 0;
    burst.field14 = 0;
    burst.field18 = 0;
    burst.field1D = 0x4B;
    burst.field1E = 6;
    burst.field20 = 0x80;
    burst.field21 = 0x53;
    burst.field22 = 0;
    burst.field23 = 100;
    burst.field24 = 100;
    burst.field25 = 0xFF;
    burst.field26 = 32;
    burst.field28 = 7;
    burst.field2A = 32;
    burst.field2C = 1.025729f;
    burst.field30 = 351.0f;
    burst.field34 = 200.0f;
    burst.position = position;
    burst.yaw = 0;
    burst.pitch = -25;
    burst.yawRange = 255;
    burst.pitchRange = 21;
    burst.field5C = 0x40E07;
    burst.field60 = 16;
    burst.field61 = -1;
    burst.field62 = 8;
    burst.field63 = 6;
    burst.field64 = 1;
    burst.speed = 5.0f;
    burst.speedRange = 25.0f;
    burst.field54 = 0.008f;
    burst.field58 = 0.266f;
    burst.field68 = 0.938608f;
    sprite_effect_emit(&burst, 255, *((u8 *) &eventKey + 3), group);
    emission.countBase = 36;
    emission.countRange = 10;
    emission.position = position;
    emission.speedBase = 11.0f;
    emission.speedRange = 8.0f;
    emission.yawBase = 0;
    emission.yawRange = 255;
    emission.pitchBase = -40;
    emission.pitchRange = 20;
    emission.lifeBase = 34;
    emission.lifeRange = 15;
    emission.gravityBase = -1.09f;
    emission.gravityRange = 0.37100002f;
    emission.sizeBase = 0.30200002f;
    emission.sizeRange = 0.31800002f;
    emission.spinRange = 9.687f;
    model_effect_emit(&emission, gModel7FDeathModels, gModel7FDeathScales, 5, 65.0f, 0, *((u8 *) &eventKey + 3),
                      group);
}

/* Call context: placed_object_find_by_id: unique active project prototype */

s32 light_pendulum_init_attachment(u8 objectId, void *attachment) {
    PlacedObject *found;
    PlacedObject *object;

    found = placed_object_find_by_id(objectId);
    ((SwingAttachment *)attachment)->object = found;
    if (found == 0) {
        return 0;
    }
    object = ((SwingAttachment *)attachment)->object;
    ((SwingAttachment *)attachment)->offset = -150.0f;
    ((SwingAttachment *)attachment)->scale = 4.5f;
    ((SwingAttachment *)attachment)->position.x = (f32)object->x;
    ((SwingAttachment *)attachment)->position.y = (f32)object->y;
    ((SwingAttachment *)attachment)->position.z = (f32)object->z;
    return 1;
}

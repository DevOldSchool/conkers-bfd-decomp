#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/zones/electric_danger_zones.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct TunnelsFlameIds {
    u8 bytes[9];
} TunnelsFlameIds;

typedef struct BulletFragmentModel { s32 value; } BulletFragmentModel;

typedef struct BulletFragmentScale { f32 value; } BulletFragmentScale;

/* Three nine-entry choice lists for placed objects 0xF9, 0xF8 and 0xF7 (tunnels_switch_send_event), then the one model id and scale of bullet_end_hole_and_fragments.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const TunnelsFlameIds gTunnelsFlameIdsF9 = { { 0, 1, 2, 3, 4, 5, 15, 16, 17 } };
const TunnelsFlameIds gTunnelsFlameIdsF8 = { { 6, 7, 8, 24, 25, 26, 18, 19, 20 } };
const TunnelsFlameIds gTunnelsFlameIdsF7 = { { 9, 10, 11, 12, 13, 14, 21, 22, 23 } };
const BulletFragmentModel gBulletImpactFragmentModel = { 133 };
const BulletFragmentScale gBulletImpactFragmentScale = { 0.1f };

typedef struct TunnelsSwitchEvent {
    s32 count;
    TunnelsFlameIds *choices;
    void *selected;
} TunnelsSwitchEvent;

void tunnels_switch_send_event(PlacedObject *object) {
    Actor *selected;
    s32 mask;
    s32 index;

    selected = NULL;
    {
        s32 objectIndex = object - gPlacedObjects;

        mask = gPlacedObjectContactMasks[objectIndex];

        if (mask != 0) {
            for (index = 0; index < 0x19 && selected == NULL; index++) {
                if ((gActors[index].interaction_state != 0) && (mask & (1U << index))) {
                    selected = &gActors[index];
                }
            }
        }
    }
    if ((object->objectId == 0xF9) || (object->objectId == 0xF8) || (object->objectId == 0xF7)) {
        TunnelsSwitchEvent request;

        request.selected = selected;
        if (object->objectId == 0xF9) {
            TunnelsFlameIds choicesF9 = gTunnelsFlameIdsF9;

            request.count = 9;
            request.choices = &choicesF9;
        } else if (object->objectId == 0xF8) {
            TunnelsFlameIds choicesF8 = gTunnelsFlameIdsF8;

            request.count = 9;
            request.choices = &choicesF8;
        } else if (object->objectId == 0xF7) {
            TunnelsFlameIds choicesF7 = gTunnelsFlameIdsF7;

            request.count = 9;
            request.choices = &choicesF7;
        }
        timed_effect_send_event(&request, 0x35);
    } else if (object->objectId == 0xF6) {
        // RULE-EXCEPTION: frame, the reference reserves homes at sp+0x1C..0x20 below single.selected (sp+0x24) that no instruction touches; without this local the frame is 0x60 not 0x68 (score 117); an unused s32[2] also scores 0
        TunnelsSwitchEvent single;

        single.selected = selected;
        timed_effect_send_event(&single.selected, 0x38);
    }
}
typedef struct ElectricRingArc {
    s16 life;
    s8 enabled;
    u8 unk_3;
    Vec3f position, axis0, axis1, contact;
    s8 flag;
    u8 unk_35[3];
    s32 count;
    f32 width, scale;
    s16 lower, upper;
    u8 color[4];
    s8 mode;
    u8 unk_4D[3];
} ElectricRingArc;
typedef struct ElectricRingState {
    void *owner;
    f32 pending;
    s16 timer;
    u8 unk_A[2];
    Vec3f position;
    f32 radius, height, contactHeight;
    u8 unk_24[0x20];
    s16 *visibility;
} ElectricRingState;
typedef struct ElectricRingOffset { f32 x, z; } ElectricRingOffset;
struct Game133190Object;
struct Game133190Object *electric_arc_create(ElectricRingArc *, s32, u8, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
s32 sound_stop_dynamic();
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);
f32 random_fraction(void);

typedef struct ElectricRingEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    ElectricRingState state;
} ElectricRingEmitter;

void electric_arc_emitter_update(ElectricRingEmitter *emitter) {
    ElectricRingState *state;

    state = &emitter->state;
    if (state->timer >= 0) {
        state->timer -= gFrameTicks;
        if (state->timer < 0) {
            sound_stop_dynamic(sound_callback_stop_when_silent_runtime, state->owner, 0);
        }
        if (view_mask_is_hidden(state->visibility) == 0) {
            state->pending += (0.19700001f + random_fraction() * 0.3f) * gFrameTimeStep;
            if (state->pending > 1.0f) {
                ElectricRingArc beam;
                Vec3f point;
                ElectricRingOffset first;
                ElectricRingOffset second;

                point.y = state->position.y + state->height;
                beam.enabled = 1;
                beam.flag = -1;
                beam.lower = 3;
                beam.upper = 4;
                beam.mode = 0;
                beam.scale = 45.0f;
                beam.width = 25.0f;
                beam.position.x = state->position.x;
                beam.position.y = state->position.y + state->height;
                beam.position.z = state->position.z;
                beam.axis0.y = state->position.y + state->height - 180.0f;
                beam.color[0] = 0x61;
                beam.color[1] = 0xF2;
                beam.color[2] = 0xFF;
                do {
                    math_polar_to_xy(random_u32() & 0xFF, (random_fraction() * 0.5f + 0.5f) * state->radius, &point.x, &point.z);
                    point.x += state->position.x;
                    point.z += state->position.z;
                    if (collision_find_ground(&point.x, 0, state->position.y, &state->contactHeight) != 0) {
                        math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 220.0f, &first.x, &first.z);
                        math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 220.0f, &second.x, &second.z);
                        beam.axis0.x = state->position.x + first.x;
                        beam.axis0.z = state->position.z + first.z;
                        beam.contact.x = point.x;
                        beam.contact.y = state->contactHeight;
                        beam.contact.z = point.z;
                        beam.axis1.x = point.x + second.x;
                        beam.axis1.y = beam.contact.y + 180.0f;
                        beam.axis1.z = point.z + second.z;
                        beam.life = random_u32() % 13U + 8;
                        beam.color[3] = random_u32() % 156U + 0x64;
                        beam.count = random_u32() % 3U + 5;
                        electric_arc_create(&beam, 0, emitter->eventKey, emitter->group);
                    }
                    state->pending -= 1.0f;
                } while (state->pending > 1.0f);
            }
        }
    }
}

typedef struct ElectricZoneState { u8 unk_0[0x14]; u8 disabled; } ElectricZoneState;
typedef struct ElectricRingEventState { ElectricZoneState *owner; u16 unk4; u8 unk_6[2]; s16 timer; u8 unk_A[2]; u8 unkC; u8 unk_D[0x63]; s32 *unk70; } ElectricRingEventState;
typedef struct ElectricRingEventTarget { u8 unk_0[0x28]; ElectricRingEventState *stateStart; } ElectricRingEventTarget;

void electric_arc_emitter_event(ElectricRingEventTarget *emitter, s32 payload, u8 eventId) {
    ElectricRingEventState *state = (ElectricRingEventState *)&emitter->stateStart;
    if ((eventId == 0x38) && (state->owner->disabled == 1)) {
        state->timer = 300;
        sound_stop_dynamic(sound_callback_stop_when_silent_runtime, (ElectricZoneState *)((s32)state->owner), 0);
        sound_start_dynamic(
            0x236,
            ((s16 *)state->owner)[0],
            ((s16 *)state->owner)[1],
            ((s16 *)state->owner)[2],
            0x4000,
            0x5DC,
            0x3E8,
            sound_callback_stop_when_silent_runtime,
            state->owner,
            0,
            8,
            0);
    }
}
typedef struct ElectricRectangleBurst {
    f32 scaleWidthSpeed[5];
    s16 spread;
    s16 jitterBase;
    s16 jitterRange;
    s16 lifeBase;
    s16 lifeRange;
    s32 countBase;
    s32 countRange;
    u8 rgbAndAlpha[5];
} ElectricRectangleBurst;
typedef struct ElectricRectangleState {
    ElectricZoneState *owner;
    s16 timer;
    u8 unk_6[2];
    f32 pending;
    Vec3f points[4];
    Vec3f spans[4];
    s16 *visibility;
    s32 sourceActor;             // of event 0x38
} ElectricRectangleState;
s32 electric_arc_chain_create(Vec3f *, Vec3f *, s32, ElectricRectangleBurst *, f32, u8, u8, s32);

void electric_rectangle_update(TimedEffect *effect) {
    ElectricRectangleState *spark;
    ElectricRectangleBurst burst;
    Vec3f from;
    Vec3f to;
    u8 first;
    u8 second;
    f32 t;

    spark = (ElectricRectangleState *)(effect + 1);
    if (spark->timer < 0) {
        spark->owner->disabled = 1;
        return;
    }
    spark->owner->disabled = 0;
    spark->timer -= gFrameTicks;
    if (spark->timer < 0) {
        timed_effect_send_event(NULL, 0x39);
        timed_effect_send_event(NULL, 0x4B);
    }
    if (view_mask_is_hidden(spark->visibility) == 0) {
        spark->pending += (0.040000003f + random_fraction() * 0.07f) * gFrameTimeStep;
        if (spark->pending > 1.0f) {
            burst.scaleWidthSpeed[0] = 10.0f;
            burst.scaleWidthSpeed[1] = 15.0f;
            burst.scaleWidthSpeed[2] = 20.0f;
            burst.scaleWidthSpeed[3] = 44.0f;
            burst.scaleWidthSpeed[4] = 37.0f;
            burst.spread = 100;
            burst.jitterBase = 0;
            burst.jitterRange = 10;
            burst.lifeBase = 1;
            burst.lifeRange = 10;
            burst.countBase = 4;
            burst.countRange = 2;
            burst.rgbAndAlpha[0] = 0x7E;
            burst.rgbAndAlpha[1] = 0xF9;
            burst.rgbAndAlpha[2] = 0xFF;
            burst.rgbAndAlpha[3] = 0x37;
            burst.rgbAndAlpha[4] = 0xC8;
            do {
                first = random_fraction() * 3.0f;
                second = random_fraction() * 2 + 1 + first;
                if (second >= 4) {
                    second -= 4;
                }
                t = random_fraction();
                from.x = spark->points[first].x + spark->spans[first].x * t;
                from.y = spark->points[first].y + spark->spans[first].y * t;
                from.z = spark->points[first].z + spark->spans[first].z * t;
                t = random_fraction();
                to.x = spark->points[second].x + spark->spans[second].x * t;
                to.y = spark->points[second].y + spark->spans[second].y * t;
                to.z = spark->points[second].z + spark->spans[second].z * t;
                electric_arc_chain_create(&from, &to, 3, &burst, 0.32500002f, 2, effect->eventKey, effect->link.group);
                spark->pending -= 1.0f;
            } while (spark->pending > 1.0f);
        }
    }
}

void electric_arc_chain_destroy_on_4b(s32 chain, s32 arg1, u8 eventId) {
    if (eventId == 0x4B) {
        effect_destroy((u8 *)chain);
    }
}
void electric_rectangle_event(TimedEffect *effect, s32 *sourceActor, u8 eventId) {
    ElectricRectangleState *state;

    state = (ElectricRectangleState *)(effect + 1);
    if ((eventId == 0x38) && (state->owner->disabled == 1)) {
        state->sourceActor = *sourceActor;
        state->timer = 0x12C;
    }
}
typedef struct BulletImpactData {
    u8 unk_0[0x30];
    Vec3f position;
    u8 unk_3C[0x24];
    Vec3f direction;
    ParticleTriangle surface;
    u8 unk_7E[0xA];
    s32 flags;
} BulletImpactData;
typedef struct BulletImpactEffect {
    u8 unk_0, group, unk_2[0xA], eventKey, unk_D[0x103];
    BulletImpactData part;
} BulletImpactEffect;

s32 bullet_hole_create(f32, s32, void *, void *, s16, u8, u8, s32, u8, s32);
f32 random_fraction(void);
void spark_burst_create(void *, u8, s32);
void model_effect_emit_from_surface(SurfaceModelBurst *, BulletFragmentModel *, BulletFragmentScale *, u32, u8, s32);

void bullet_end_hole_and_fragments(BulletImpactEffect *bullet) {
    BulletImpactData *part;
    u32 flags;
    struct {
        BulletFragmentScale factor;
        BulletFragmentModel model;
        SurfaceModelBurst descriptor;
    } work;
    u32 lifetime;
    u32 random;
    f32 fraction;

    part = &bullet->part;
    fraction = random_fraction();
    random = random_u32();
    lifetime = random_u32() % 81U + 0x32;
    bullet_hole_create(fraction * 25.0f + 15.0f, ((random % 56U) + 0xC8) & 0xFF,
                  &part->surface, &part->position, lifetime, 1, 1,
                  part->flags, bullet->eventKey, bullet->group);
    flags = part->flags;
    if ((flags & 0x1F) == 9) {
        if (random_fraction() < 0.4f) {
            spark_burst_create(&part->position, bullet->eventKey, bullet->group);
        }
    } else {
        if (random_fraction() < 0.1f) {
            spark_burst_create(&part->position, bullet->eventKey, bullet->group);
        }
        if (random_fraction() < 0.4f) {
            work.model = gBulletImpactFragmentModel;
            work.factor = gBulletImpactFragmentScale;
            work.descriptor.countBase = 1;
            work.descriptor.countRange = 3;
            work.descriptor.position = part->position;
            work.descriptor.normal.x = -part->direction.x;
            work.descriptor.normal.y = -part->direction.y;
            work.descriptor.normal.z = -part->direction.z;
            work.descriptor.triangle = part->surface;
            work.descriptor.spread = 614.0f;
            work.descriptor.speedBase = 0.009000001f;
            work.descriptor.lifeBase = 15;
            work.descriptor.lifeRange = 15;
            work.descriptor.speedRange = 0.010000001f;
            work.descriptor.gravityBase = -0.90400004f;
            work.descriptor.gravityRange = 0.395f;
            work.descriptor.sizeBase = 0.060000002f;
            work.descriptor.sizeRange = 0.142f;
            work.descriptor.spinRange = 25.777f;
            model_effect_emit_from_surface(&work.descriptor, &work.model, &work.factor, 1, bullet->eventKey,
                                           bullet->group);
        }
    }
}


void electric_danger_emit_burst(TimedEffect *);

void electric_danger_event(TimedEffect *effect, s32 payload, u8 eventId) {
    u8 *part = (u8 *)(effect + 1);

    if ((s32)eventId == 0x38) {
        electric_danger_emit_burst(effect);
        part[0xC] = part[0xC] | 1;
        return;
    }
    if ((s32)eventId == 0x39) {
        part[0xC] = part[0xC] & ~1;
    }
}
typedef struct ElectricDangerState {
    s16 *zone;
    f32 area;
    s16 *leaf;
    u8 flags;
} ElectricDangerState;

typedef struct ElectricTrailSpawn {
    Vec3f position;
    s16 timer, flags;
    s32 callbackSet;
    s8 updateCallback3, capacity;
} ElectricTrailSpawn;

typedef struct ElectricTrailMotion {
    f32 width;
    Vec3f velocity;
    f32 gravity;
    u8 flags, primMode, envMode, secondRed, secondGreen, secondBlue, alpha;
    u8 red, green, blue, colorAlpha, intensity, renderMode, combineMode;
    s32 geometrySet, geometryClear;
    s16 fadeOutStart, fadeOutRate, widthDecayStart;
    u8 widthDecayPaused;
    f32 widthDecayFactor;
    s8 pointCallback, lengthCallback;
} ElectricTrailMotion;

void zone_random_ground_point(void *, f32 *, f32 *, f32 *, f32 *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *colored_trail_create(TrailEffectParams *, void *, s32, s32, u8, s32);

void electric_danger_emit_burst(TimedEffect *effect) {
    f32 count;
    ElectricDangerState *handle;
    ElectricTrailMotion *motionPtr;
    ElectricTrailSpawn spawn;
    ElectricTrailMotion motion;
    f32 upper;
    f32 lower;

    if (view_mask_is_hidden(((ElectricDangerState *)(effect + 1))->leaf) == 0) {
        handle = (ElectricDangerState *)(effect + 1);
        count = (random_fraction() * 0.0013f + 0.0018999999f) * handle->area;
        if (count > 1.0f) {
            spawn.flags = 0x15;
            spawn.callbackSet = 0xA;
            spawn.updateCallback3 = -1;
            motion.flags = 4;
            motion.primMode = 2;
            motion.envMode = 3;
            motion.secondRed = 0x61;
            motion.secondGreen = 0xF2;
            motion.secondBlue = 0xFF;
            motion.red = 0xFF;
            motion.green = 0xFF;
            motion.blue = 0xFF;
            motion.colorAlpha = 0xFF;
            motion.intensity = 0xFF;
            motion.renderMode = 3;
            motion.combineMode = 0x24;
            motion.geometrySet = 0x200005;
            motion.geometryClear = 0x60600;
            motion.fadeOutStart = 0x14;
            motion.fadeOutRate = 0xC;
            motion.widthDecayStart = 1;
            motion.widthDecayPaused = 0;
            motion.widthDecayFactor = 1.0f;
            motion.pointCallback = -1;
            motion.lengthCallback = 0;
            spawn.position.y = handle->zone[1];
            motionPtr = &motion;
            do {
                motion.alpha = random_u32() % 101U + 0x9B;
                spawn.capacity = (random_u32() & 3) + 3;
                zone_random_ground_point(handle->zone, &spawn.position.x, &spawn.position.z, &upper, &lower);
                spawn.timer = random_u32() % 31U + 0x1E;
                motion.width = random_fraction() * 10.13f + 7.3999996f;
                math_spherical_to_vector(random_u32() & 0xFF, random_u32() % 22U - 0x36,
                              random_fraction() * 20.0f + 30.0f, &motion.velocity);
                motion.gravity = random_fraction() * 1.4860001f + -3.048f;
                colored_trail_create((TrailEffectParams *)&spawn, NULL, (s32)motionPtr, 0,
                              effect->eventKey, effect->link.group);
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
}
void bot_add_danger_area(f32, f32, f32, s32);

void electric_danger_update(TimedEffect *effect) {
    s16 *zone;

    if (((ElectricDangerState *)(effect + 1))->flags & 1) {
        zone = ((ElectricDangerState *)(effect + 1))->zone;
        bot_add_danger_area((f32)zone[0], (f32)zone[1],
                       (f32)zone[2], 0x43FA0000);
    }
}
typedef struct ElectricRectangleLookup {
    EffectLink link;
    u8 unk_C[7];
    u8 callbackSet;
    u8 unk_14[0x14];
    s32 zone;
} ElectricRectangleLookup;

void *electric_rectangle_find_by_zone(s32 zone) {
    u8 typeIndex;
    u8 group;
    EffectLink *effect;
    EffectLink *(*table)[104];

    table = gEffectLists; typeIndex = 0; loop_1: group = 0; loop_2: effect = table[group][gTimedEffectTypes[typeIndex]];
    if (effect != 0) {
loop_3:
        if ((((ElectricRectangleLookup *)effect)->callbackSet == 0x2E) &&
            (zone == ((ElectricRectangleLookup *)effect)->zone)) {
            return effect;
        }
        effect = effect->next;
        if (effect == 0) {
            goto block_7;
        }
        goto loop_3;
    }
block_7:
    group++;
    if (group >= 2) {
        typeIndex++;
        if (typeIndex >= 2) {
            return 0;
        }
        goto loop_1;
    }
    goto loop_2;
}

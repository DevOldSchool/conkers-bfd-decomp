#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/lightning_beam.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/* The first pair of offsets positions the lightning beam and the firing light.
 * The next pair, gLightningWidePointPair, has no known reader. Its shape follows the adjacent arrays.
 * lightning_beam_events uses the bolt offsets. lightning_beam_and_actor_glow reads the bullet, light and muzzle tables.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gLightningBeamStartOffsets[2] = { { -78.0f, 0.0f, 0.0f }, { 78.0f, 0.0f, 0.0f } };
const Vec3f gLightningWidePointPair[2] = { { -150.0f, 0.0f, 0.0f }, { 150.0f, 0.0f, 0.0f } };
const f32 gLightningBoltOffsets[2][3] = { { -78.0f, 20.0f, 0.0f }, { 78.0f, 20.0f, 0.0f } };
const u8 gLightningBeamJoints[2] = { 22, 26 };
const u8 gLightningBeamHiddenParts[2] = { 0x40, 0x20 };
const Vec3f gSideBulletMuzzleOffsets[2] = { { -175.0f, 42.0f, 0.0f }, { 175.0f, 42.0f, 0.0f } };
const Vec3f gSideBulletAimOffsets[2] = { { -300.0f, 42.0f, 0.0f }, { 300.0f, 42.0f, 0.0f } };
const u8 gSideBulletJoints[2] = { 22, 26 };
const Vec3f gStartLightJoint37Offset = { 0.0f, -29.0f, 0.0f };
const Vec3f gStartLightJoint2Offset = { 0.0f, 62.0f, 98.0f };
const Vec3f gSideFlashMuzzleOffsets[2][4][2] = {
    {
        { { -125.0f, 10.0f, -30.0f }, { 125.0f, 10.0f, 30.0f } },
        { { -125.0f, 10.0f, 30.0f }, { 125.0f, 10.0f, -30.0f } },
        { { -125.0f, 75.0f, -30.0f }, { 125.0f, 75.0f, 30.0f } },
        { { -125.0f, 75.0f, 30.0f }, { 125.0f, 75.0f, -30.0f } },
    },
    {
        { { -170.0f, 20.0f, -40.0f }, { 170.0f, 20.0f, 40.0f } },
        { { -170.0f, 20.0f, 40.0f }, { 170.0f, 20.0f, -40.0f } },
        { { -170.0f, 90.0f, -40.0f }, { 170.0f, 90.0f, 40.0f } },
        { { -170.0f, 90.0f, 40.0f }, { 170.0f, 90.0f, -40.0f } },
    },
};
const Vec3f gSideFlashEndOffsets[2][4][2] = {
    {
        { { -200.0f, 10.0f, -30.0f }, { 200.0f, 10.0f, 30.0f } },
        { { -200.0f, 10.0f, 30.0f }, { 200.0f, 10.0f, -30.0f } },
        { { -200.0f, 75.0f, -30.0f }, { 200.0f, 75.0f, 30.0f } },
        { { -200.0f, 75.0f, 30.0f }, { 200.0f, 75.0f, -30.0f } },
    },
    {
        { { -270.0f, 20.0f, -40.0f }, { 270.0f, 20.0f, 40.0f } },
        { { -270.0f, 20.0f, 40.0f }, { 270.0f, 20.0f, -40.0f } },
        { { -270.0f, 90.0f, -40.0f }, { 270.0f, 90.0f, 40.0f } },
        { { -270.0f, 90.0f, 40.0f }, { 270.0f, 90.0f, -40.0f } },
    },
};
const u8 gSideFlashJoints[2][2] = { { 22, 26 }, { 9, 6 } };
const EffectBytePair gSideFlashHiddenParts = { 0x0402 };

void matrix_transform_offset(const f32 *, f32 *, s32);
typedef struct LightningCaster {
    u8 unk_0[0x3B];
    u8 actorKey;
} LightningCaster;

void *lightning_beam_create(struct LightningCaster *, u8, u8, s32);

void actor_fire_lightning_beam(Actor *actor, u8 slot) {
    typedef struct { u8 beforeFlags[0x94]; s32 flags; } ActorFlags;
    struct {
        s32 position[3];
        LightSettings descriptor;
        f32 transformed[3];
    } work;

    if (!(gLightningBeamHiddenParts[slot] & ((ActorFlags *)actor)->flags)) {
        lightning_beam_create((LightningCaster *)actor, slot, 0xFF, 1);
        if (actor->jointMatrices != 0) {
            matrix_transform_offset(&gLightningBeamStartOffsets[slot].x, work.transformed,
                           (s32)&actor->jointMatrices[gLightningBeamJoints[slot]]);
            work.descriptor.flags = 3;
            work.descriptor.updateCallback = -1;
            work.descriptor.timer = (random_u32() % 3U) + 4;
            work.descriptor.callbackSet = 0;
            work.position[0] = (s32)work.transformed[0];
            work.position[1] = (s32)work.transformed[1];
            work.position[2] = (s32)work.transformed[2];
            light_effect_create(&work.descriptor, work.position, 0xFF, 0xFF,
                           0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
            lightning_beam_emit_trails(work.transformed);
        }
    }
}
void beam_effect_send_event(void *, u8);

void actor_stop_lightning_beam(Actor *actor, u8 slot) {
    struct {
        void *source;
        u8 actorKey;
        u8 slot;
    } event;

    event.source = actor;
    event.actorKey = actor->unique_id;
    event.slot = slot;
    beam_effect_send_event(&event, 0x43);
}
typedef struct LightningBeam {
    u8 unk_0[0x2C];
    f32 width;
    u8 unk_30[4];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x10];
    u8 alpha;
    u8 unk_5D[0xB3];
    LightningBeamLink link;
} LightningBeam;

typedef struct LightningBoltParams {
    s16 lifetime;
    s16 count;
    f32 unk_04;
    f32 unk_08;
    u8 timed;
    f32 unk_10;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    f32 unk_18;
    u8 updateCallback;
    s8 secondaryCallback;
    f32 unk_20[10];
    f32 unk_48;
    u8 callbackSet;
    s32 unk_50;
} LightningBoltParams;

typedef struct LightningBoltAttachment {
    void *owner;
    u8 actorKey;
    void *parent;
    u8 index;
} LightningBoltAttachment;

void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *lightning_bolt_create(void *, s32, u8, s32);
void *actor_find_by_id(u8);
s32 lightning_beam_flare_create(u8 *, u8, u8, u8, u8, s32, u8, s32);
LightEffect *lightning_beam_light_create(u8, u8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void *lightning_beam_create(LightningCaster *actor, u8 slot, u8 eventKey, s32 group) {
    LightningBeam *result;
    BeamEffectParams spawn;
    LightningBeamLink link;
    LightningBoltParams part;
    LightningBoltAttachment attach;

    if (actor == NULL) {
        return NULL;
    }
    if (slot >= 2) {
        return NULL;
    }
    link.widthPhase = random_fraction() * 6.2831855f;
    link.alphaPhase = random_fraction() * 6.2831855f;
    link.actor = (Actor *)actor;
    link.actorKey = actor->actorKey;
    link.target = actor_find_by_id(0x12);
    link.targetKey = 0x12;
    link.slot = slot;
    link.direction = gVectorZero;
    link.flags = 0;
    spawn.texture = 0x94;
    spawn.callbackSet = 7;
    spawn.modes = 0x2203;
    spawn.timer = 0x12C;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.colorAlpha = 0xFF;
    link.inverse = 1.0f;
    spawn.height = 1.0f;
    link.distance = 0.0f;
    spawn.unk_34.x = 0.0f;
    spawn.unk_34.y = 0.0f;
    spawn.unk_34.z = 0.0f;
    spawn.width = 100.0f;
    spawn.position = gVectorZero;
    spawn.unk_28 = gVectorZero;
    spawn.flags = 0x046C0008;
    spawn.alpha = 0xFF;
    spawn.intensity = 0xFF;
    spawn.unk_46 = 0;
    spawn.unk_47 = 7;
    spawn.visibility = 0;
    spawn.viewMask = 0xFF;
    spawn.groundMaterial = 0;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    result = beam_effect_create_with_colors(&spawn, gBeamDefaultColors, 0x1D, 0, 0, 0x1C, 0, 0, 0, 0x44, eventKey,
                                            group);
    if (result != NULL) {
        memcpy(&result->link, &link, sizeof(link));
        // RULE-EXCEPTION: block, opened after the link copy so the FP stores are not sunk past it (no block or a block opened before the copy scores 509); dest is declared inside it, reached first as &result->link (dest at function scope scores 13, pair's home moves from 0x64 to 0x60)
        {
            LightningSparksPayload pair;
            LightningBeamLink *dest;

            dest = &result->link;
            part.lifetime = 0x12C;
            part.count = 9;
            part.unk_04 = 1.0f;
            part.unk_08 = 1.0f;
            part.timed = 0;
            part.red = 0xFF;
            part.green = 0xDC;
            part.blue = 0xA0;
            part.alpha = 0xC8;
            part.updateCallback = 0;
            part.secondaryCallback = -1;
            part.unk_20[0] = 0.0f;
            part.unk_20[1] = 0.0f;
            part.unk_20[2] = 0.0f;
            part.unk_20[3] = 0.0f;
            part.unk_20[4] = 0.0f;
            part.unk_20[5] = 0.0f;
            part.unk_20[6] = 0.0f;
            part.unk_20[7] = 0.0f;
            part.unk_20[8] = 0.0f;
            part.unk_20[9] = 0.0f;
            part.unk_48 = 1.0f;
            attach.owner = actor;
            part.unk_10 = 0.95f;
            part.unk_18 = 40.0f;
            attach.actorKey = actor->actorKey;
            attach.parent = result;
            part.callbackSet = 1;
            for (attach.index = 0; attach.index < 2; attach.index++) {
                dest->parts[attach.index] = lightning_bolt_create(&part, 0x10, eventKey, group);
                if (dest->parts[attach.index] != NULL) {
                    memcpy(dest->parts[attach.index]->attachment, &attach, sizeof(attach));
                }
            }
            pair.parent = result;
            pair.accumulator = 0.0f;
            dest->sparks = timer_callback_object_create(0x12C, -1, 0x22, -1, 0, 0x20, 8, eventKey, group);
            if (dest->sparks != NULL) {
                memcpy(&dest->sparks->payload, &pair, sizeof(pair));
            }
            dest->flare = lightning_beam_flare_create((u8 *)actor, slot, 0xFF, 0xD9, 0xA0, (s32)result, eventKey,
                group);
            dest->light = lightning_beam_light_create(0x46, 0xFF, 0x82, 0, (s32)result, eventKey, group);
        }
    }
    return result;
}
typedef struct LightningBeamHit {
    void *object;
    u8 unk_4[0x55];
    u8 count;
    u8 unk_5A[0xA];
} LightningBeamHit;

f32 sinf(f32);
f32 math_wrap_two_pi(f32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 actor_take_hit(void *, s32, u16, s32);

s32 lightning_beam_update(LightningBeam *beam) {
    LightningBeamLink *link;
    Actor *actor;
    Actor *target;
    s16 *position;
    LightningBeamHit hit;
    f32 angle;
    void *object;

    link = &beam->link;
    actor = link->actor;
    target = link->target;
    if (actor->unique_id != link->actorKey || actor->interaction_state == 0 || actor->id == 0xFF) {
        return 0;
    }
    if (target->unique_id != link->targetKey || target->interaction_state == 0) {
        return 0;
    }
    if (actor->hiddenParts & gLightningBeamHiddenParts[link->slot]) {
        return 0;
    }
    link->flags &= ~1;
    if (actor->jointMatrices != NULL) {
        matrix_transform_offset(&gLightningBeamStartOffsets[link->slot].x, &beam->start.x,
                      (s32)&actor->jointMatrices[gLightningBeamJoints[link->slot]]);
        beam->end.x = target->x_position;
        beam->end.y = target->y_position;
        beam->end.z = target->z_position;
        link->direction.x = beam->end.x - beam->start.x;
        link->direction.y = beam->end.y - beam->start.y;
        link->direction.z = beam->end.z - beam->start.z;
        if (vector_normalize(&link->direction.x, &link->direction.x, &link->distance, &link->inverse) != 0) {
            link->flags |= 1;
        }
    }
    link->widthPhase += 0.16000001f * gFrameTimeStep;
    angle = math_wrap_two_pi(link->widthPhase);
    link->widthPhase = angle;
    beam->width = sinf(angle) * 5.0f + 16.0f;
    link->alphaPhase += 0.16000001f * gFrameTimeStep;
    angle = math_wrap_two_pi(link->alphaPhase);
    link->alphaPhase = angle;
    beam->alpha = sinf(angle) * 25.0f + 230.0f;
    if (link->flags & 1) {
        if (link->light != NULL) {
            link->light->light->disabled = 0;
            position = link->light->light->position;
            position[0] = beam->start.x;
            position[1] = beam->start.y;
            position[2] = beam->start.z;
        }
        shot_cast_ray(actor, beam->start.x, beam->start.y, beam->start.z,
                      link->direction.x, link->direction.y, link->direction.z,
                      &hit, link->distance, 1, 0, 1, 4, 0, 0);
        if (hit.count >= 2) {
            object = hit.object;
            actor_request_tint(object, 0xFF, 0, 0, 0x90, 0, 1);
            actor_take_hit(object, 0xA0038, 0, actor - gActors);
        }
    } else if (link->light != NULL) {
        link->light->light->disabled = 1;
    }
    return 1;
}
s32 shot_filter_only_model_28(Actor *actor, s32 arg1, s32 arg2) {
    if (actor->id == 0x28) {
        return 1;
    }
    return 0;
}

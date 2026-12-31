#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/attachment_tiles_smoke_and_beam.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/* Joint-space points of effects attached to an actor: the start and end of the particle stream of actor_joint_5_smoke_update, the two points underside_beam_update passes for its linked effects, and the light and spark origin of flare_release_and_joint_arcs.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gJoint5SmokeStart = { 0.0f, 0.0f, 14.0f };
const Vec3f gJoint5SmokeEnd = { 0.0f, 0.0f, 78.0f };
const Vec3f gUndersideBeamStart = { 0.0f, -55.0f, 0.0f };
const Vec3f gUndersideBeamEnd = { 0.0f, -115.0f, 0.0f };
const f32 gJointArcOrigin[3] = { 0.0f, 465.0f, -102.0f };

void underside_beam_destroy_children(TimedEffect *);
void *memcpy(void *, const void *, u32);

s32 attachment_update_texture_frame(ActorAttachment *attachment, Actor *actor) {
    AnimationPlayback *animation;
    f32 weight;
    s32 frame;

    animation = actor->animation;
    if (animation == 0) {
        return 0;
    }
    frame = 6;
    if (actor->animationId.uh == 0xAE) {
        if ((36.0f <= animation->animationTime) && (animation->animationTime <= 51.0f)) {
            weight = animation->animationTime - 36.0f;
            weight *= 0.0625f;
            weight = 1.0f - weight;
            frame = (s32)(6 * weight);
        } else if ((51.0f < animation->animationTime) && (animation->animationTime <= 54.0f)) {
            frame = 0;
        } else if ((54.0f < animation->animationTime) && (animation->animationTime <= 60.0f)) {
            weight = animation->animationTime - 54.0f;
            weight *= 0.14285715f;
            frame = (s32)(6 * weight);
        } else if ((60.0f < animation->animationTime) && (animation->animationTime <= 65.0f)) {
            weight = animation->animationTime - 60.0f;
            weight *= 0.16666667f;
            frame = (s32)(2 * weight) + 7;
        } else if ((65.0f < animation->animationTime) && (animation->animationTime <= 67.0f)) {
            weight = animation->animationTime - 65.0f;
            weight *= 0.33333334f;
            weight = 1.0f - weight;
            frame = (s32)(2 * weight) + 7;
        } else if ((67.0f < animation->animationTime) && (animation->animationTime <= 70.0f)) {
            weight = animation->animationTime - 67.0f;
            weight *= 0.25f;
            weight = 1.0f - weight;
            frame = (s32)(2 * weight) + 4;
        } else if ((70.0f < animation->animationTime) && (animation->animationTime <= 74.0f)) {
            weight = animation->animationTime - 70.0f;
            weight *= 0.2f;
            frame = (s32)(2 * weight) + 4;
        } else if ((74.0f < animation->animationTime) && (animation->animationTime <= 119.0f)) {
            weight = animation->animationTime - 74.0f;
            weight *= 0.02173913f;
            frame = (s32)(2 * weight) + 7;
        } else if ((119.0f < animation->animationTime) && (animation->animationTime <= 150.0f)) {
            weight = animation->animationTime - 119.0f;
            weight *= 0.03125f;
            weight = 1.0f - weight;
            frame = (s32)(2 * weight) + 7;
        }
    }
    attachment->textures[0] = gAttachmentTextureFrames[frame];
    return 0;
}
typedef struct Game122B60Command {
    u32 w0;
    u32 w1;
} Game122B60Command;

s32 attachment_animate_first_tile(ActorAttachment *attachment, Actor *actor) {
    AnimationPlayback *animation;
    Game122B60Command *commands;
    s32 remaining;
    s32 flag;
    // RULE-EXCEPTION: uninitialised read, the reference loads weight's slot 0x4($sp) without a store at 0x150F5A94 (switch default) and 0x150F5AD0 (case 0, flag path); initialising it (f32 weight = 0.0f) scores 1955
    f32 weight;
    s32 index;
    s32 value;

    animation = actor->animation;
    if (animation == NULL) {
        return 0;
    }
    commands = (Game122B60Command *)*attachment->displayLists;
    remaining = 1;
    flag = 0;
    switch (attachment->unk_38) {
    case 0:
        if (actor->animationId.uh == 5) {
            attachment->unk_38 = 1;
            weight = 1.0f;
        } else {
            flag = 1;
        }
        break;
    case 1:
        weight = 1.0f;
        break;
    case 2:
        weight = 0.0f;
        break;
    }
    if (actor->animationId.uh == 5) {
        if (animation->animationTime < 69.0f) {
            weight = 1.0f;
        } else if (animation->animationTime > 84.0f) {
            weight = 0.0f;
            attachment->unk_38 = 2;
        } else {
            // RULE-EXCEPTION: in-place update, the quotient lands in weight's $f0 at 0x150F5B5C (div.s $fv0,$ft1,$ft2); one expression scores 70, a separate ratio local 30
            weight = (animation->animationTime - 69.0f) / 15.0f;
            weight = 1.0f - weight;
        }
    }
    index = 0;
    do {
        remaining--;
        while (*(s8 *)&commands[index].w0 != -14) {
            index++;
        }
        if (remaining != 0) {
            index++;
        }
    } while (remaining != 0);
    if (flag != 0) {
        value = 2;
    } else {
        value = (s32)((58.0f * weight) + 44.0f);
    }
    commands[index].w0 = (value & 0xFFF) | 0xF2002000;
    return 0;
}
void actor_joint_5_smoke_create(Actor *arg0, s16 initialTimer, u8 arg2, s32 group) {
    struct {
        void *field_0;
        u8 field_4;
        u8 pad5[3];
        f32 field_8;
    } packet;
    u8 *temp_v0;

    packet.field_0 = arg0;
    packet.field_4 = arg0->unique_id;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create(initialTimer, -1, 0x51, -1, 1, 0x3E, 0xC, (s32) arg2, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, (void **)&packet, 0xC);
    }
}
f32 random_fraction(void);
void matrix_transform_offsets(s32 *, s32 *, s32, s32);

typedef struct Game122B60Payload {
    EffectOwner owner;
    f32 pending;            // sparks to make
} Game122B60Payload;

void actor_joint_5_smoke_update(TimedEffect *arg0) {
    Game122B60Payload *state;
    Actor *actor;
    SpriteEffectParams packet;
    f32 tail;
    Vec3f start;
    Vec3f end;
    f32 dx;
    f32 dy;
    f32 dz;
    u8 *sources[2];
    Vec3f *targets[2];
    f32 scale;
    f32 t;
    s32 n;
    s32 flags2;
    s32 flags1;
    SpriteEffect *result;

    state = (Game122B60Payload *)(arg0 + 1);
    actor = state->owner.actor;
    if (actor->interaction_state == 0 || actor->unique_id != state->owner.actorKey) {
        arg0->timer = -1;
        return;
    }
    if (actor->jointMatrices != NULL) {
        state->pending += (0.26000002f + random_fraction() * 0.19500001f) * gFrameTimeStep;
        if (state->pending > 1.0f) {
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.red2 = 0xB4;
            packet.green2 = 0xB4;
            packet.blue2 = 0xB4;
            sources[0] = (u8 *)&gJoint5SmokeStart;
            sources[1] = (u8 *)&gJoint5SmokeEnd;
            targets[0] = &start;
            targets[1] = &end;
            matrix_transform_offsets((s32 *)sources, (s32 *)targets, (s32)&actor->jointMatrices[0x5], 2);
            packet.texture = 0x6C;
            packet.modes = 0x5103;
            packet.geometrySet = 0x200005;
            packet.geometryClear = 0x9F0600;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.colorAlpha = 0xFF;
            packet.intensity = 0xFF;
            dx = end.x - start.x;
            dy = end.y - start.y;
            dz = end.z - start.z;
            packet.offset = gVectorZero;
            packet.flags = 0x84CE07;
            packet.primMode = 8;
            packet.envMode = 6;
            packet.updateCallback = 0x10;
            packet.expiredCallback = -1;
            packet.drawCallback = -1;
            packet.callbackSet = 0;
            packet.visibility = 0;
            packet.viewMask = 0xFF;
            packet.minSize = 1000;
            packet.maxSize = 1000.0f;
            tail = 0.973034f;
            packet.resizeRate = 1.022472f;
            do {
                n = (s16)(random_u32() % 21U + 20);
                packet.resizeTime = n;
                packet.fadeTime = n;
                packet.fadeRate = 255 / n;
                packet.timer = n;
                packet.alpha = random_u32() % 26U + 8;
                packet.halfWidth = packet.halfHeight = random_fraction() * 70.0f + 148.0f;
                packet.gravity = random_fraction() * 0.21900001f + 0.086f;
                scale = random_fraction() * 0.041f + 0.078f;
                packet.velocity.x = dx * scale;
                packet.velocity.y = dy * scale;
                packet.velocity.z = dz * scale;
                t = random_fraction() * gFrameTimeStep;
                packet.flags &= ~0xC0;
                packet.position.x = packet.velocity.x * t + start.x;
                packet.position.y = packet.velocity.y * t + start.y;
                packet.position.z = packet.velocity.z * t + start.z;
                if (random_u32() & 1) {
                    flags2 = 0x80;
                } else {
                    flags2 = 0;
                }
                if (random_u32() & 1) {
                    flags1 = 0x40;
                } else {
                    flags1 = 0;
                }
                packet.flags |= (u32)(flags1 | flags2);
                result = sprite_effect_create_with_ground(&packet, 1, NULL, 4, arg0->eventKey, arg0->link.group);
                if (result != NULL) {
                    memcpy(result + 1, &tail, 4);
                }
                state->pending -= 1.0f;
            } while (state->pending > 1.0f);
        }
    }
}
extern void effect_forward_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void actor_joint_5_smoke_event(s32 effect, s32 payload, u8 eventId) {
    effect_forward_owner_event(payload, eventId, effect + 0x28, effect + 0x2C, effect);
}
void matrix_transform_offsets(s32 *, s32 *, s32, s32);

void underside_beam_update(TimedEffect *effect) {
    Actor *actor;
    UndersideBeamState *entry;
    Vec3f start;
    Vec3f end;
    u8 *source[2];
    Vec3f *target[2];
    LightEffect *light;
    PointLight *hiddenLight;
    JetSparkState *hidden;
    JetSparkState *spark;

    entry = (UndersideBeamState *)(effect + 1);
    actor = entry->owner;
    if (actor->interaction_state == 0 || actor->unique_id != entry->id) {
        effect->timer = -1;
        return;
    }
    if (actor->jointMatrices != 0 && !(actor->hiddenParts & 2)) {
        source[0] = (u8 *)&gUndersideBeamStart;
        source[1] = (u8 *)&gUndersideBeamEnd;
        target[0] = &start;
        target[1] = &end;
        matrix_transform_offsets((s32 *)source, (s32 *)target, (s32)actor->jointMatrices, 2);
        if (entry->effect != 0) {
            BeamEffect *beam = entry->effect;
            ((JetSparkState *)(beam + 1))->flags |= 1;
            beam->position = start;
            beam->unk_40 = end;
        }
        light = entry->light;
        if (light != 0) {
            PointLight *point = light->light;
            point->disabled = 0;
            point->position[0] = (s32)start.x;
            point->position[1] = (s32)start.y;
            point->position[2] = (s32)start.z;
        }
    } else {
        if (entry->effect != 0) {
            hidden = (JetSparkState *)(entry->effect + 1);
            hidden->flags &= ~1;
        }
        light = entry->light;
        if (light != 0) {
            hiddenLight = light->light;
            hiddenLight->disabled = 1;
        }
    }
    if (entry->effect != 0) {
        spark = (JetSparkState *)(entry->effect + 1);
        spark->targetWidthScale = 4.0f;
        spark->targetLengthScale = 8.0f;
    }
}
/* The payload of the effect that underside_beam_destroy_children releases: two linked effects that end with it. */
typedef struct Game122B60LinkedEffects {
    u8 unk_00[8];
    void *effects[2];
} Game122B60LinkedEffects;

void underside_beam_destroy_children(TimedEffect *arg0) {
    Game122B60LinkedEffects *linked = (Game122B60LinkedEffects *)(arg0 + 1);

    if (linked->effects[0] != NULL) {
        effect_destroy(linked->effects[0]);
    }
    if (linked->effects[1] != NULL) {
        effect_destroy(linked->effects[1]);
    }
}
void underside_beam_free_later(void *effect) {
    underside_beam_destroy_children(effect);
    timed_effect_free_later(effect);
}
void underside_beam_free(void *effect) {
    underside_beam_destroy_children(effect);
    timed_effect_free(effect);
}

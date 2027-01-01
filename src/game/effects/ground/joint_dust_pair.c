#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/joint_dust_pair.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void *memcpy(void *, const void *, u32);
typedef struct JointDustInit {
    void *owner;
    u8 ownerId;
    u8 unk_5[3];
    f32 accum;
} JointDustInit;

void actor_joint_dust_pair_create(void *owner) {
    TimedEffect *effect;
    JointDustInit packet;

    if ((s32)owner != 0) {
        packet.owner = owner;
        packet.ownerId = ((Actor *)packet.owner)->unique_id;
        packet.accum = 0.0f;
        effect = timer_callback_object_create_without_draw_callback(0x3C, -1, 0x15, 1, 0x11, 0xC, 0xFF, 1);
        if (effect != 0) {
            memcpy(effect + 1, &packet, 0xC);
        }
    }
}
typedef struct JointDustEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    struct JointDustLink {
        Actor *owner;
        f32 unk_4;
        f32 accum;
    } link;
} JointDustEmitter;

f32 random_fraction(void);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);

void actor_joint_dust_pair_update(JointDustEmitter *emitter) {
    struct JointDustLink *link;
    SpriteEffectParams descriptor;
    u8 *result;
    f32 spin;
    Vec3f left;
    Vec3f right;

    link = &emitter->link;
    link->accum += (697.0f + random_fraction() * 342.0f) * 0.001f * gFrameTimeStep;
    if (link->accum > 1.0f) {
        if (link->owner->jointMatrices != NULL) {
            {
                Vec3f leftOffset = gJointDustLeftOffset;

                matrix_transform_offset(&leftOffset.x, &left.x, (s32)&link->owner->jointMatrices[32]);
            }
            {
                Vec3f rightOffset = gJointDustRightOffset;

                matrix_transform_offset(&rightOffset.x, &right.x, (s32)&link->owner->jointMatrices[25]);
            }
            descriptor.texture = 0x29;
            descriptor.modes = 0xE03;
            descriptor.geometrySet = 0x200005;
            descriptor.red2 = 0xB0;
            descriptor.green2 = 0xA0;
            descriptor.blue2 = 0x2A;
            descriptor.red = 0x40;
            descriptor.green = 0xB;
            descriptor.blue = 0x6A;
            descriptor.geometryClear = 0;
            descriptor.frame = 0;
            descriptor.frameSpeed = 0;
            descriptor.colorAlpha = 0xFF;
            descriptor.intensity = 0xFF;
            descriptor.primMode = 3;
            descriptor.envMode = 3;
            descriptor.gravity = 0.0f;
            descriptor.flags = 0xE05;
            descriptor.updateCallback = 0xA;
            descriptor.expiredCallback = -1;
            descriptor.fadeTime = 0x1E;
            descriptor.fadeRate = 8;
            descriptor.resizeTime = 0x32;
            descriptor.resizeRate = 1.0270001f;
            spin = 0.924f;
            do {
                descriptor.timer = random_u32() % 41U + 0x1E;
                descriptor.alpha = random_u32() % 156U + 0x64;
                descriptor.halfWidth = descriptor.halfHeight = random_fraction() * 104.0f + 199.0f;
                {
                    f32 *origin;
                    u8 heading;
                    s16 yaw;

                    origin = (random_u32() & 1) ? &left.x : &right.x;
                    heading = (link->owner->facingAngle >> 8) + 0x40;
                    yaw = random_u32() % 100U + heading - 0x31;
                    math_polar_to_xy(yaw, 36.0f, &descriptor.position.x, &descriptor.position.z);
                    /* The reference stores 0.0f to descriptor+0x34 here
                       (151B1E2C) before the origin copy below overwrites it. */
                    descriptor.position.y = 0.0f;
                    descriptor.position.x += origin[0];
                    descriptor.position.y = origin[1];
                    descriptor.position.z += origin[2];
                    math_polar_to_xy(yaw, (random_fraction() * 1497.0f + 995.0f) * 0.01f,
                                  &descriptor.velocity.x, &descriptor.velocity.z);
                    descriptor.velocity.y = 0.0f;
                }
                descriptor.flags &= ~0xC0;
                if (random_u32() & 1) {
                    descriptor.flags |= 0x40;
                }
                if (random_u32() & 1) {
                    descriptor.flags |= 0x80;
                }
                result = sprite_effect_create(&descriptor, 1, 4, emitter->eventKey, emitter->group);
                if (result != NULL) {
                    memcpy(result + 0xA8, &spin, 4);
                }
                link->accum -= 1.0f;
            } while (link->accum > 1.0f);
        } else {
            while (link->accum > 1.0f) {
                link->accum -= 1.0f;
            }
        }
    }
}

void actor_joint_dust_pair_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    s32 eventId32;
    EffectOwner *owner;

    eventId32 = eventId;
    owner = (EffectOwner *)(effect + 1);
    if (eventId32 == 0x2D) {
        if ((s32)owner->actor == payload->subject.address) {
            owner->actor = (struct Actor *)payload->unk_04.address;
            owner->actorKey = payload->unk_09;
        } else if ((s32)owner->actor == payload->unk_04.address) {
            EffectOwner *dst = owner;

            dst->actor = (struct Actor *)payload->subject.address;
            dst->actorKey = payload->unk_08;
        }
    } else if (eventId32 == 0) {
        s32 subjectAddress = payload->subject.address;

        if ((subjectAddress == (s32)owner->actor) ||
            (payload->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    }
}

/*
 * This unit's .data from 0x8008FAD0 to 0x8008FAE8 plus end-of-object padding to
 * 0x8008FAF0 (maintainer ruling 2026-12-12, one end fixed): the left and right
 * offsets actor_joint_dust_pair_update copies whole.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vec3f gJointDustLeftOffset = { 19.0f, 0.0f, 25.0f };
Vec3f gJointDustRightOffset = { 19.0f, 0.0f, 25.0f };

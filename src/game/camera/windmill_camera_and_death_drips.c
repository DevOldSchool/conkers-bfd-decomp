#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/camera/windmill_camera_and_death_drips.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct DeathDripAttachment {
    u8 attachPoint;
    u8 unk_1;
    s16 initialTimer;
} DeathDripAttachment;

/* The five emitters actor_create_death_drips attaches to a character: the attachment point and its initial delay.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const DeathDripAttachment gDeathDripAttachments[5] = { { 0, 0, 0 }, { 16, 0, 18 }, { 23, 0, 24 }, { 25, 0, 40 },
    { 26, 0, 50 } };

typedef struct GameDBA60Camera {
    u8 unk_0[0x2C];
    s32 flags2C;
    u8 pad30[0x54];
    u32 flags84;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[0x7C];
    s16 mode1B4;
} GameDBA60Camera;
s32 event_script_query(s32, s32, s32, ...);
void camera_enter_aim(void *, s32);
void camera_apply_distance_preset(u8 *);

void level_the_windmill_camera_update(GameDBA60Camera *arg0) {
    s32 flags;

    if (!(gTaskDoneBits[TASK_ROLL_AND_RAT >> 3] & (1 << (TASK_ROLL_AND_RAT & 7)))) {
        if (event_script_query(0, 0x2000, 0xBB) != -1) {
            if (camera_save_mode(arg0, arg0->flags2C, 0, arg0->angleOffsetPreset, CAMERA_SLOT_PICKED_UP) != 0) {
                arg0->flags84 |= 0x01000000;
                camera_enter_aim(arg0, gFirstActorParentIndexPlusOne - 1);
            }
        } else if (camera_restore_mode(arg0, CAMERA_SLOT_PICKED_UP) != 0) {
            camera_enter_aim(arg0, 0);
        }
    }
    arg0->flags84 &= ~0x4000;
    if (!(gTaskDoneBits[TASK_THE_SAD_BEES_HIVE >> 3] & (1 << (TASK_THE_SAD_BEES_HIVE & 7)))) {
        if (event_script_query(1, 0x2000, 0x95, event_script_query(0, 0x2014, 0xB7) | 0x2000) != 0) {
            arg0->flags84 |= 0x01000000;
            flags = arg0->flags2C;
            if ((flags & 1) && (camera_save_mode(arg0, flags, 0, arg0->angleOffsetPreset, CAMERA_SLOT_NORMAL) != 0)) {
                arg0->mode1B4 = 3;
                arg0->flags84 &= ~4;
                camera_apply_distance_preset((u8 *)arg0);
            }
        } else if (camera_restore_mode(arg0, CAMERA_SLOT_NORMAL) != 0) {
            camera_apply_distance_preset((u8 *)arg0);
            arg0->flags84 &= 0xFEFFFFFF;
        }
    }
    if (event_script_query(1, 0x4082, 6, 0x9000) != 0) {
        arg0->flags84 |= 0x10000;
        return;
    }
    arg0->flags84 &= 0xFFFEFFFF;
}
typedef struct DeathDripEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    struct DeathDripLink {
        Actor *owner;
        u8 ownerId;
        u8 attachPoint;
    } link;
} DeathDripEmitter;

f32 random_fraction(void);

void death_drip_expire(DeathDripEmitter *emitter) {
    Actor *owner;
    TrailEffectParams spawn;
    TrailMotionParams motion;
    s32 count;
    TrailRenderParams options;
    f32 speed;
    f32 yawCosine;
    f32 yawSine;
    f32 pitchCosine;
    f32 pitchSine;
    f32 horizontal;
    MovingEffectParams particle;
    struct DeathDripLink *link;
    u8 angle;
    f32 duration;
    u8 pitch;
    f32 maxScale;

    link = &emitter->link;
    if (emitter->link.owner != NULL) {
        owner = link->owner;
        if (owner->interaction_state != 0) {
            if (owner->jointMatrices != NULL && owner->unique_id == link->ownerId) {
                matrix_get_position((void *)(s32)owner->jointMatrices, link->attachPoint, &spawn.position.x);
                spawn.callbackSet = 1;
                spawn.flags = 1;
                motion.texture = 0;
                motion.intensity = 0xFF - ((link->owner->groundMaterial >> 5) & 3) * 64;
                motion.unk_14 = link->owner->groundY;
                motion.flags = 8;
                motion.alpha = 0xFF;
                count = random_u32() % 9U + 12;
                options.renderFlags = 0;
                options.geometrySet = 1;
                options.geometryClear = 0x160600;
                options.renderMode = 3;
                options.combineMode = 0x10;
                options.renderFlags2 = 0x80;
                options.renderFlags3 = 0x20;
                options.primMode = 0;
                options.envMode = 9;
                for (; count != 0; count--) {
                    angle = random_u32() & 0xFF;
                    pitch = random_u32() % 51U;
                    yawCosine = effect_cos_byte(angle);
                    yawSine = effect_cos_byte(angle - 0x40);
                    pitchCosine = effect_cos_byte(pitch);
                    pitchSine = effect_cos_byte(pitch - 0x40);
                    speed = random_fraction() * 0.5f + 18.8f;
                    spawn.capacity = 4;
                    spawn.timer = (random_u32() & 0xF) + 0x23;
                    motion.width = random_fraction() * 2.3f + 2.9f;
                    motion.gravity = random_fraction() * 0.1f + 0.7f;
                    horizontal = speed * pitchCosine;
                    motion.velocity.x = horizontal * yawSine;
                    motion.velocity.y = -speed * pitchSine;
                    motion.velocity.z = horizontal * yawCosine;
                    trail_effect_create_with_motion(&spawn, &motion, 0, 1, 2, 0, 0, 0, 0, 0, 0,
                                  &options, 0, emitter->eventKey, emitter->group);
                }
                duration = random_fraction() + 2.5f;
                maxScale = random_fraction() * 200.0f + 600.0f;
                particle.unk_1A = maxScale;
                particle.scaleY = 0;
                particle.unk_04 = maxScale / duration;
                particle.scaleX = 0;
                particle.red = 0xFF;
                particle.green = 0xFF;
                particle.blue = 0xFF;
                particle.env0 = 0;
                particle.env1 = 0;
                particle.env2 = 0;
                particle.lifetime = 0x64;
                particle.alpha = 0xFF;
                particle.source = (void *)gEffectTextureSource50;
                particle.fade = 0;
                particle.frame = 0;
                particle.step = 0;
                particle.x = spawn.position.x;
                particle.y = spawn.position.y;
                particle.z = spawn.position.z;
                particle.fx = 0;
                particle.fy = 0;
                particle.fz = 0;
                particle.vx = 0;
                particle.vz = 0;
                particle.gravity = 0;
                particle.vy = 0;
                particle.callback = 0xB;
                particle.flags = 0;
                particle.unk_2B = 0;
                particle.unk_08 = 0;
                moving_effect_create(&particle, 0, 0, -1, emitter->eventKey, emitter->group);
            }
        }
    }
}
typedef struct DeathDripSet {
    s32 count;
    const DeathDripAttachment *entries;
} DeathDripSet;

void collision_tree_alloc(void);
void collision_tree_alloc_end(void);
extern DeathDripSet gDeathDripSets[];

void actor_create_death_drips(Actor *owner) {
    u32 *cursor;
    u32 end;
    u32 checksum;
    s32 set;
    s32 i;

    // RULE-EXCEPTION: constant-only local, the reference keeps set in s3 (or s3,zero,zero at 0x150AEBBC; sll t8,s3,3 at 0x150AEC68); indexing [0] scores 2308
    set = 0;
    if (owner != NULL) {
        // RULE-EXCEPTION: constant-only local, the bound gets its own register (addiu a0,a1,%lo(collision_tree_alloc_end) at 0x150AEBC8); an inline bound scores 45
        end = (u32)collision_tree_alloc_end;
        checksum = 0;
        for (cursor = (u32 *)collision_tree_alloc; (u32)cursor < end; cursor++) {
            checksum ^= *cursor;
            checksum <<= 1;
        }
        if (checksum != 0xB4E42D60) {
            gEffectLists[0][35] = NULL;
            gEffectLists[1][35] = NULL;
        }
        for (i = 0; i < gDeathDripSets[set].count; i++) {
            DeathDripEmitter *effect =
                timer_callback_object_create_without_draw_callback(
                    gDeathDripSets[set].entries[i].initialTimer, 0, -1, 1, 0x27, 8, 0xFF, 0);
            if (effect != NULL) {
                struct DeathDripLink *link = &effect->link;

                link->owner = owner;
                link->ownerId = owner->unique_id;
                link->attachPoint = gDeathDripSets[set].entries[i].attachPoint;
            } else {
                // RULE-EXCEPTION: branch order, the stores sit in the taken arm; if (effect == NULL) return; scores 1420 (s3 for set is dropped, sw s2,44(sp) at 0x150AEBA0 moves)
                return;
            }
        }
    }
}

void upright_sprite_fall_and_stretch(void *sprite) {
    DripSpriteEffect *effect = sprite;

    effect->packet.unk_86 += effect->packet.unk_84 * gFrameTicks;
    if (effect->packet.unk_86 >= 0x1401) {
        effect->packet.unk_86 = 0x1400;
    }
    effect->packet.y -= (effect->packet.unk_86 >> 8);
    effect->packet.halfHeight += gFrameTicks;
    if (effect->packet.halfHeight >= 0x1A) {
        effect->packet.halfHeight = 0x19;
    }
}

void death_drip_burst_grow(MovingEffect *burst) {
    s32 scale;
    s32 maxScale;

    burst->scaleX += burst->unk_14 * (u32)gFrameTicks;
    scale = burst->scaleX;
    maxScale = burst->unk_2A;
    if (maxScale < scale) {
        burst->scaleX = maxScale;
        burst->fade = 0x46;
        scale = burst->scaleX;
    }
    burst->scaleY = scale;
}
s32 death_drip_trail_fade(TrailEffect *trail) {
    s32 alpha;
    TrailMotion *motion;

    motion = trail->data;
    alpha = trail->timer;
    alpha *= 8;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    motion->alpha = alpha;
    if ((alpha & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
typedef struct DripFadeQuad {
    u8 unk_0[0x1C];
    s16 timer;
    u8 unk_1E[0xA];
    s8 alpha;
} DripFadeQuad;

s32 quad_effect_fade_32_slot_4(DripFadeQuad *quad) {
    s16 timer = quad->timer;

    if (timer < 0x20) {
        quad->alpha = timer * 8;
    }

    return 1;
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void death_drip_event(void *effect, void *message, u8 eventType) {
    s32 type;
    EffectOwner *owner;

    type = eventType;
    owner = (EffectOwner *)((TimedEffect *)effect + 1);
    if (type == 0x2D) {
        if ((s32)owner->actor == ((EffectEvent *)message)->subject.address) {
            owner->actor = (Actor *)((EffectEvent *)message)->unk_04.address;
            owner->actorKey = ((EffectEvent *)message)->unk_09;
        } else if ((s32)owner->actor == ((EffectEvent *)message)->unk_04.address) {
            EffectOwner *dst = owner;

            dst->actor = (Actor *)((EffectEvent *)message)->subject.address;
            dst->actorKey = ((EffectEvent *)message)->unk_08;
        }
    } else if (type == 0) {
        s32 subject = ((EffectEvent *)message)->subject.address;

        if ((subject == (s32)owner->actor) ||
            (((EffectEvent *)message)->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    }
}

/*
 * This unit's .data section, 0x800886E0-0x800886E8 plus end-of-object padding
 * to 0x800886F0: one five-entry list in this unit's .rodata.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
DeathDripSet gDeathDripSets[] = { { 5, gDeathDripAttachments } };

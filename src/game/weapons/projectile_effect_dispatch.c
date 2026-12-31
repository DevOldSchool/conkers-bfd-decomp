#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/projectile_effect_dispatch.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct ProjectileMissileRelease {
    s32 owner;              // an actor pointer
    Vec3f position;
    s32 index;
} ProjectileMissileRelease;

void actor_create_hit_effects(void *, void *, void *, s32, u8, s32);

void projectile_emit_actor_hits(s32 arg0, s32 arg1) {
    u8 *target;
    s32 nextMask;
    s32 hitMask;

    hitMask = gThrownHitMask;
    target = (u8 *)gActors;
    if (hitMask != 0) {
        do {
            if (hitMask & 1) {
                actor_create_hit_effects(target, &gProjectileEffectStart, &gProjectileEffectEnd, 0, 0xFF, 1);
            }
            nextMask = hitMask >> 1;
            hitMask = nextMask;
            target += 0x32C;
            if (hitMask == 0) {
                break;
            }
        } while (1);
    }
}
extern void missile_explode();

void projectile_explode_missile_1(s32 missile, ProjectileMissileRelease *release) {
    missile_explode(missile, release->owner, (u8 *)&release->position, 1, release->index, 0xFF, 1);
}
void projectile_explode_missile_2(s32 missile, ProjectileMissileRelease *release) {
    missile_explode(missile, release->owner, (u8 *)&release->position, 2, release->index, 0xFF, 1);
}
void *trail_create_with_linked_sprite(void *, u8, u32, u8, s32);

void projectile_start_linked_sprite_trail(void *actor, s32 arg1) {
    EffectOwner owner;

    owner.actor = actor;
    owner.actorKey = owner.actor->unique_id;
    trail_create_with_linked_sprite(&owner, 0, sizeof(owner), 0xFF, 1);
}
void *trail_create_from_actor_or_sprite(s32 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4);

void projectile_start_actor_trail(s32 owner, s32 arg1) {
    trail_create_from_actor_or_sprite(owner, 0, 1, 0xFF, 1);
}

void actor_dispatch_projectile_effect(void *actor, s32 effectIndex, s32 payload) {
    void (*callback)(void *, s32);

    if ((effectIndex >= 0) && (effectIndex < 0xF)) {
        gProjectileEffectStart[0] = ((Actor *)actor)->old_x_position;
        gProjectileEffectStart[1] = ((Actor *)actor)->old_y_position;
        gProjectileEffectStart[2] = ((Actor *)actor)->old_z_position;
        gProjectileEffectEnd[0] = gThrownPreGroundX;
        gProjectileEffectEnd[1] = gThrownPreGroundY;
        gProjectileEffectEnd[2] = gThrownPreGroundZ;
        callback = gProjectileEffectCallbacks[effectIndex];
        if (callback != 0) {
            callback(actor, payload);
        }
    }
}

typedef void (*ProjectileEffectCallback)(void *, s32);

/*
 * This unit's complete .data section, 0x80086110-0x8008614C plus
 * end-of-object padding to 0x80086150: the fifteen handlers actor_dispatch_projectile_effect
 * dispatches (its bound check allows 0-14).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gProjectileEffectCallbacks[])(void *, s32) = {
    (ProjectileEffectCallback)projectile_emit_debris,
    (ProjectileEffectCallback)projectile_start_drip,
    projectile_explode_on_surface,
    projectile_explode_at_midpoint,
    (ProjectileEffectCallback)projectile_impact_model_34,
    (ProjectileEffectCallback)projectile_start_lit_trail,
    projectile_create_light,
    (ProjectileEffectCallback)projectile_impact_model_4d,
    projectile_start_sprite_and_trail,
    (ProjectileEffectCallback)projectile_start_flamethrower_timer,
    (ProjectileEffectCallback)projectile_emit_actor_hits,
    (ProjectileEffectCallback)projectile_explode_missile_1,
    projectile_start_linked_sprite_trail,
    (ProjectileEffectCallback)projectile_start_actor_trail,
    (ProjectileEffectCallback)projectile_explode_missile_2,
};

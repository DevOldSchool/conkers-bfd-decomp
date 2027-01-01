#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/weapons/missile_explosion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
void collision_get_actor_ground(CollisionSurfaceHit *, Actor *);
void explosion_play_sound(s32, f32, f32, f32, s32);
f32 random_fraction(void);
void *scorch_mark_create(f32, s32, s32, f32 *, s16, u8, u8, u8, u8, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void explosion_hit_actors(Vec3f *, Vec3f *, Actor *, void *, s32, s32, s32, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);
void explosion_sparks_create(f32 *, u8, s32);

void missile_explode(Actor *attackOwner, Actor *actor, Vec3f *position, u8 hitMode,
                     s32 carrier, u8 eventKey, s32 group) {
    Vec3f impact;
    u8 groundFound;
    Vec3f top;
    CollisionSurfaceHit hit;
    s32 firstAttack;
    s32 secondAttack;

    if (attackOwner != 0) {
        groundFound = 0;
        explosion_light_create(&position->x, eventKey, group);
        top.x = position->x;
        top.y = position->y + 100.0f;
        top.z = position->z;
        collision_get_actor_ground(&hit, actor);
        if ((collision_find_ground(&top, 0, position->y - 100.0f, &hit) != 0) && (hit.flags & 1)) {
            impact.x = top.x;
            groundFound = 1;
            impact.y = hit.height;
            impact.z = top.z;
            scorch_mark_create((random_fraction() * 125.0f) + 204.0f, ((random_u32() % 101U) + 0x9B) & 0xFF,
                               (s32)hit.points, &impact.x, (random_u32() % 302U) + 0x1F4,
                               0, 1, 0, 0, 0, eventKey, 0);
        }
        smoke_column_create((groundFound != 0) ? &impact : position, (s16)((random_u32() % 62U) + 0x78),
                            eventKey, group);
        explosion_rumble_create(position, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, eventKey, group);
        explosion_shake_views(position, 506.0f, 1013.0f, 0.0009871669f, 5, eventKey, group);
        explosion_sparks_create(&position->x, eventKey, group);
        if (hitMode != 0) {
            if (hitMode == 2) {
                firstAttack = 0x42;
                secondAttack = 0x41;
            } else {
                firstAttack = 0x2B;
                secondAttack = 0x2A;
            }
            explosion_hit_actors(position, 0, attackOwner, actor, 0, firstAttack, secondAttack, carrier);
        }
        explosion_play_sound(0, position->x, position->y, position->z, 1);
        model_effect_create_expanding(position, (random_fraction() * 4.0f) + 12.0f, 1.6409999f,
                                      (f32)((random_u32() % 56U) + 0xC8), 0.0f, eventKey, group);
    }
}

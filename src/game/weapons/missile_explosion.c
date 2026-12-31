#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/weapons/missile_explosion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

/* 0x24-byte result: collision_get_actor_ground initializes through the pointer at 0x20. */
typedef struct Game1312F0Hit {
    f32 height;
    s16 vertices[3][3];
    u8 pad16[2];
    s32 owner;
    u8 flags;
    u8 kind;
    u8 pad1E[2];
    void *record;
} Game1312F0Hit;
s32 collision_find_ground(void *, u16, f32, void *);
void collision_get_actor_ground(void *, s32);
void explosion_play_sound(s32, f32, f32, f32, s32);
f32 random_fraction(void);
void *scorch_mark_create(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void explosion_hit_actors(void *, s32, s32, s32, s32, s32, s32, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);
void explosion_sparks_create(s32, u8, s32);

void missile_explode(s32 attackOwner, s32 actor, Vec3f *position, u8 hitMode,
                     s32 carrier, s32 eventKey, s32 group) {
    Vec3f impact;
    u8 groundFound;
    Vec3f top;
    Game1312F0Hit hit;
    s32 firstAttack;
    s32 secondAttack;

    if (attackOwner != 0) {
        groundFound = 0;
        explosion_light_create((f32 *)position, ((u8 *)&eventKey)[3], group);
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
                               (s32)hit.vertices, (s32)&impact, (random_u32() % 302U) + 0x1F4,
                               0, 1, 0, 0, 0, ((u8 *)&eventKey)[3], 0);
        }
        smoke_column_create((groundFound != 0) ? &impact : position, (s16)((random_u32() % 62U) + 0x78),
                            ((u8 *)&eventKey)[3], group);
        explosion_rumble_create(position, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, ((u8 *)&eventKey)[3], group);
        explosion_shake_views(position, 506.0f, 1013.0f, 0.0009871669f, 5, ((u8 *)&eventKey)[3], group);
        explosion_sparks_create((s32)position, ((u8 *)&eventKey)[3], group);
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
                                      (f32)((random_u32() % 56U) + 0xC8), 0.0f, ((u8 *)&eventKey)[3], group);
    }
}

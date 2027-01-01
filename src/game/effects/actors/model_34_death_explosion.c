#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actors/model_34_death_explosion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Model34DeathActor {
    u8 unk_0[0x14];
    Vec3f position;
} Model34DeathActor;
typedef struct Game10DD20Hit {
    f32 height;
    s16 vertices[3][3];
    u8 pad16[2];
    s32 owner;
    u8 flags, kind;
    u8 pad1E[2];
    void *record;
} Game10DD20Hit;

void sound_play_at_actor_overlap(u16, void *, s32, s16, u16);
s32 collision_find_ground(void *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);
f32 random_fraction(void);
void *scorch_mark_create(f32, s32, void *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void explosion_hit_actors(void *, s32, s32, s32, s32, s32, s32, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);
void explosion_sparks_create(void *, u8, s32);

void actor_death_model_34_explosion(Model34DeathActor *actor, u8 eventKey, s32 group) {
    Vec3f origin;
    Vec3f impact;
    u8 hitValid;

    if (actor != NULL) {
        if (gCutsceneState[0] != 1) {
            sound_play_at_actor_overlap(0x2BB, actor, 0x7FFF, 0x3E8, 0x7D0);
            sound_play_at_actor_overlap(0x2BA, actor, 0x7FFF, 0x3E8, 0x7D0);
        }
        origin.x = actor->position.x;
        origin.y = actor->position.y + 20.0f;
        origin.z = actor->position.z;
        hitValid = 0;
        {
            Vec3f top;
            Game10DD20Hit hit;

            top.x = origin.x;
            top.y = origin.y + 100.0f;
            top.z = origin.z;
            collision_get_actor_ground(&hit, actor);
            if (collision_find_ground(&top, 0, origin.y - 200.0f, &hit) && (hit.flags & 1)) {
                impact.x = top.x;
                hitValid = 1;
                impact.y = hit.height;
                impact.z = top.z;
                scorch_mark_create(random_fraction() * 125.0f + 204.0f, (random_u32() % 101U + 0x9B) & 0xFF,
                              hit.vertices, &impact, random_u32() % 302U + 500, 0, 1, 0, 0, 0, eventKey, 0);
            }
        }
        explosion_rumble_create(&origin, 506.0f, 1013.0f, 0.0009871669f, 15, 20, eventKey, group);
        explosion_shake_views(&origin, 506.0f, 1013.0f, 0.0009871669f, 5, eventKey, group);
        explosion_sparks_create(&origin, eventKey, group);
        explosion_light_create(&origin.x, eventKey, group);
        smoke_column_create(hitValid ? &impact : &origin, random_u32() % 62U + 0x78, eventKey, group);
        model_effect_create_expanding(&origin, random_fraction() * 4.0f + 12.0f, 1.6409999f,
                      random_u32() % 56U + 200, 0.0f, eventKey, group);
        actor_burst_into_parts((Actor *)actor, 1, 1, 1, 1, 0, eventKey, group);
        explosion_hit_actors(&origin, 0, (s32)actor, (s32)actor, 0, 0x16, 0x15, 0);
    }
}

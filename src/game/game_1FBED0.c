#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FBED0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

s32 func_151CEA20(void *arg0) {
    typedef struct {
        u8 pad0[0x38];
        f32 position;
        u8 pad3C[4];
        f32 acceleration;
        f32 velocity;
        u8 pad48[4];
        f32 fadeRate;
        f32 fade;
    } Game1FBED0Motion;
    Game1FBED0Motion *motion = arg0;

    {
        f32 previous = motion->velocity;

        motion->velocity += motion->acceleration * gFrameTimeStep;
        motion->position += (previous + 0.5f * motion->acceleration * gFrameTimeStep) * gFrameTimeStep;
    }
    motion->fade += motion->fadeRate * gFrameTimeStep;
    if (motion->fade > 1.0f) {
        motion->fade = 1.0f;
    }
    return 1;
}
typedef struct Game1FBED0Link {
    void *owner;
    u8 type;
    u8 pad5[3];
    s32 arg1;
    f32 zero0;
    f32 one0;
    f32 zero1;
    f32 one1;
    u8 mode;
    u8 pad1D[3];
    f32 random0;
    f32 random1;
} Game1FBED0Link;

f32 random_fraction(void);
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void *trail_create_from_actor_or_sprite(Actor *owner, s32 sprite, u8 alternate, u8 eventKey, s32 group) {
    TrailEffectParams params;
    Game1FBED0Link link;
    TrailEffect *result;
    f32 random;
    s8 mode;

    params.capacity = 0x19;
    params.timer = 0x12C;
    params.flags = 0x10;
    params.callbackSet = 0x11;
    params.updateCallback3 = 3;
    link.owner = owner;
    if (owner != 0) {
        link.type = owner->unique_id;
    } else {
        link.type = 0;
    }
    link.one0 = 1.0f;
    link.one1 = 1.0f;
    link.arg1 = sprite;
    link.zero0 = 0.0f;
    link.zero1 = 0.0f;
    if (alternate != 0) {
        mode = 2;
    } else {
        mode = 0;
    }
    link.mode = mode;
    link.random0 = random_fraction() * 400.0f + 400.0f;
    random = random_fraction();
    link.random1 = (random + random) * 3.1415927f;
    if (trail_get_actor_or_sprite_position(&params.position, owner, (void *)sprite) == 0) {
        params.position.x = 0.0f;
        params.position.y = 0.0f;
        params.position.z = 0.0f;
    }
    result = trail_effect_create(&params, (void *)0x28, 0x28,
                           0, 0xF, 0xF, 0, 0, 0, eventKey, group);
    if (result != 0) {
        memcpy(result->data, &link, 0x28);
    }
    return result;
}

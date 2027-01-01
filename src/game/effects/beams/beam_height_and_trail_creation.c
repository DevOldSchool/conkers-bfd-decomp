#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/beam_height_and_trail_creation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

s32 beam_effect_integrate_height_and_fade(void *beam) {
    typedef struct {
        u8 unk_0[0x38];
        f32 y;
        u8 unk_3C[4];
        f32 accelerationY;
        f32 velocityY;
        u8 unk_48[4];
        f32 fadeRate;
        f32 fade;
    } BeamHeightFade;
    BeamHeightFade *motion = beam;

    {
        f32 previous = motion->velocityY;

        motion->velocityY += motion->accelerationY * gFrameTimeStep;
        motion->y += (previous + 0.5f * motion->accelerationY * gFrameTimeStep) * gFrameTimeStep;
    }
    motion->fade += motion->fadeRate * gFrameTimeStep;
    if (motion->fade > 1.0f) {
        motion->fade = 1.0f;
    }
    return 1;
}
typedef struct RibbonTrailInit {
    void *owner;
    u8 actorKey;
    u8 unk_5[3];
    s32 sprite;
    f32 offsetX;
    f32 offsetZ;
    f32 normalX;
    f32 normalZ;
    u8 flags;
    u8 unk_1D[3];
    f32 limit;
    f32 phase;
} RibbonTrailInit;

f32 random_fraction(void);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);
void *memcpy(void *, const void *, u32);

void *trail_create_from_actor_or_sprite(Actor *owner, s32 sprite, u8 alternate, u8 eventKey, s32 group) {
    TrailEffectParams params;
    RibbonTrailInit link;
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
        link.actorKey = owner->unique_id;
    } else {
        link.actorKey = 0;
    }
    link.offsetZ = 1.0f;
    link.normalZ = 1.0f;
    link.sprite = sprite;
    link.offsetX = 0.0f;
    link.normalX = 0.0f;
    if (alternate != 0) {
        mode = 2;
    } else {
        mode = 0;
    }
    link.flags = mode;
    link.limit = random_fraction() * 400.0f + 400.0f;
    random = random_fraction();
    link.phase = (random + random) * 3.1415927f;
    if (trail_get_actor_or_sprite_position(&params.position, owner, (void *)sprite) == 0) {
        params.position.x = 0.0f;
        params.position.y = 0.0f;
        params.position.z = 0.0f;
    }
    result = trail_effect_create(&params, sizeof(link), 0x28, 0, 0xF, 0xF, 0, 0, NULL, eventKey, group);
    if (result != NULL) {
        memcpy(result->data, &link, sizeof(link));
    }
    return result;
}

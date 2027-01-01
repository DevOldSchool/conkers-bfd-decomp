#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/boiler_lift_stream.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void boiler_lift_schedule_stream(void *lift) {
    TimedEffect *timer;
    s32 objectId;

    timer = timer_callback_object_create_without_draw_callback(0x64, 2, -1, 1, 0, 1, 0xFF, 0);
    if (timer == 0) {
        return;
    }
    objectId = ((PlacedObject *)lift)->objectId;
    switch (objectId) {
    case 0xFB:
        *(s8 *)(timer + 1) = 1;
        break;
    case 0xFC:
        *(s8 *)(timer + 1) = 2;
        break;
    case 0xFD:
        *(s8 *)(timer + 1) = 4;
        break;
    case 0xFE:
        *(s8 *)(timer + 1) = 3;
        break;
    default:
        effect_destroy(timer);
        break;
    }
}
extern void *liquid_stream_create(u8, void *);

void boiler_lift_stream_start(TimedEffect *timer) {
    liquid_stream_create(*(u8 *)(timer + 1), timer);
}
f32 random_fraction();

s32 trail_hit_create_large_splat(TrailEffect *trail, s32 arg1, s32 arg2, s32 arg3, f32 groundY, void *triangle) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    QuadEffectParams packet;
    f32 size;

    motion = trail->data;
    points = trail->points;
    size = (random_fraction() * 70.0f) + 10.0f;
    motion->update = 4;
    switch (random_u32() & 1) {
    case 0:
        packet.texture = 0x1D;
        break;
    case 1:
        packet.texture = 0x1E;
        break;
    }
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.flags = 0x11;
    packet.timer = 0x64;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.unk_18 = 0x30002;
    quad_effect_create_on_triangle(&packet, 5, 0, triangle, points[trail->tail].position.x, groundY,
                                   points[trail->tail].position.z, size, size, random_u32() & 0xFF,
                                   (random_u32() & 1) + (random_u32() & 1), 0, trail->eventKey, trail->link.group);
    return 1;
}

s32 trail_hit_create_small_splat(TrailEffect *trail, s32 arg1, s32 arg2, s32 arg3, f32 groundY, void *triangle) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    QuadEffectParams packet;
    f32 size;

    motion = trail->data;
    points = trail->points;
    size = (random_fraction() * 10.0f) + 10.0f;
    motion->update = 4;
    switch (random_u32() & 1) {
    case 0:
        packet.texture = 0x1B;
        break;
    case 1:
        packet.texture = 0x1C;
        break;
    }
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.flags = 0x11;
    packet.timer = 0x64;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xAA;
    packet.unk_18 = 0x30002;
    quad_effect_create_on_triangle(&packet, 5, 0, triangle, points[trail->tail].position.x, groundY,
                                   points[trail->tail].position.z, size, size, random_u32() & 0xFF,
                                   (random_u32() & 1) + (random_u32() & 1), 0, trail->eventKey, trail->link.group);
    return 1;
}
typedef struct SplatFadeQuad {
    u8 unk_0[0x1C];
    s16 timer;
    u8 unk_1E[0xA];
    s8 alpha;
} SplatFadeQuad;

s32 quad_effect_fade_32_slot_5(SplatFadeQuad *quad) {
    s16 timer = quad->timer;

    if (timer < 0x20) {
        quad->alpha = timer * 8;
    }

    return 1;
}
void boiler_stream_drop_shrink(MovingEffect *drop) {
    drop->scaleX = (s16)(drop->scaleX - 0x1A);
    drop->scaleY = (s16)(drop->scaleY - 0x1A);
    if ((drop->scaleX < 0xA) || (drop->scaleY < 0xA)) {
        drop->lifetime = 0;
    }
}

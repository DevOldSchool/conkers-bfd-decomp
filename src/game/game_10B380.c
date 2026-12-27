#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_10B380.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void func_150DDED0(void *arg0) {
    TimedEffect *object;
    s32 tag;

    object = timer_callback_object_create_without_draw_callback(0x64, 2, -1, 1, 0, 1, 0xFF, 0);
    if (object == 0) {
        return;
    }
    tag = ((PlacedObject *)arg0)->objectId;
    switch (tag) {
    case 0xFB:
        *(s8 *)(object + 1) = 1;
        break;
    case 0xFC:
        *(s8 *)(object + 1) = 2;
        break;
    case 0xFD:
        *(s8 *)(object + 1) = 4;
        break;
    case 0xFE:
        *(s8 *)(object + 1) = 3;
        break;
    default:
        effect_destroy(object);
        break;
    }
}
extern void *func_150DBD70(u8, void *);

void func_150DDF88(TimedEffect *arg0) {
    func_150DBD70(*(u8 *)(arg0 + 1), arg0);
}
f32 random_fraction();

s32 func_150DDFAC(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, void *arg5) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    QuadEffectParams packet;
    f32 sp5C;

    motion = arg0->data;
    points = arg0->points;
    sp5C = (random_fraction() * 70.0f) + 10.0f;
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
    quad_effect_create_on_triangle(&packet, 5, 0, arg5, points[arg0->tail].position.x, arg4, points[arg0->tail].position.z, sp5C, sp5C, random_u32() & 0xFF, (random_u32() & 1) + (random_u32() & 1), 0, arg0->unk_0C, arg0->link.group);
    return 1;
}

s32 func_150DE12C(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, void *arg5) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    QuadEffectParams packet;
    f32 sp5C;

    motion = arg0->data;
    points = arg0->points;
    sp5C = (random_fraction() * 10.0f) + 10.0f;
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
    quad_effect_create_on_triangle(&packet, 5, 0, arg5, points[arg0->tail].position.x, arg4, points[arg0->tail].position.z, sp5C, sp5C, random_u32() & 0xFF, (random_u32() & 1) + (random_u32() & 1), 0, arg0->unk_0C, arg0->link.group);
    return 1;
}
typedef struct Game10B380Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
} Game10B380Object;

s32 func_150DE2A4(Game10B380Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x20) {
        arg0->field_28 = value * 8;
    }

    return 1;
}
void func_150DE2C4(Game1944C0MovingEffect *arg0) {
    arg0->scaleX = (s16)(arg0->scaleX - 0x1A);
    arg0->scaleY = (s16)(arg0->scaleY - 0x1A);
    if ((arg0->scaleX < 0xA) || (arg0->scaleY < 0xA)) {
        arg0->lifetime = 0;
    }
}

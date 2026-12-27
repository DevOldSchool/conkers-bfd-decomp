#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_10BC70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game10BC70Motion {
    Vec3f velocity;
    f32 duration;
    Vec3f side;
    Vec3f forward;
} Game10BC70Motion;

typedef struct Game10BC70Link {
    s16 timer;
    u8 pad2[2];
    Zone *source;
    Zone *target;
} Game10BC70Link;

typedef struct Game10BC70Emitter {
    u8 pad0;
    u8 flags01;
    u8 pad2[0xA];
    u8 flags0C;
    u8 padD[0x1B];
    Game10BC70Link link;
} Game10BC70Emitter;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void zone_random_point(Zone *, void *);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void func_150DE7C0(Game10BC70Emitter *arg0) {
    Game10BC70Link *link;
    Vec3f target;
    Vec3f delta;
    f32 length;
    f32 unused;
    f32 base;
    Game10BC70Motion motion;
    BeamEffectParams packet;
    Game10BC70Pair kinds;
    BeamEffect *result;
    f32 speed;

    link = &arg0->link;
    link->timer -= gFrameTicks;
    if (link->timer < 0) {
        kinds = D_800A0D00;
        packet.texture = *(kinds.value + (random_u32() & 1));
        zone_random_point(link->source, &packet.position);
        zone_random_point(link->target, &target);
        delta.x = target.x - packet.position.x;
        delta.y = target.y - packet.position.y;
        delta.z = target.z - packet.position.z;
        vector_normalize(&delta.x, &motion.velocity.x, &length, &unused);
        speed = (random_fraction() * 30.0f) + 25.0f;
        base = speed;
        if (packet.texture == 0xBF) {
            speed = base * 0.18f;
        }
        motion.velocity.x *= speed;
        motion.velocity.y *= speed;
        motion.velocity.z *= speed;
        motion.duration = length / speed;
        motion.forward.x = delta.x;
        motion.forward.y = 0.0f;
        motion.forward.z = delta.z;
        vector_normalize(&motion.forward.x, &motion.forward.x, 0, 0);
        motion.side.x = -motion.forward.z;
        motion.side.y = 0.0f;
        motion.side.z = motion.forward.x;
        packet.unk_28 = gVectorZero;
        packet.callbackSet = 0;
        packet.modes = 0x3B03;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red = 0xFF;
        packet.green = 0xFF;
        packet.blue = 0xFF;
        packet.colorAlpha = 0xFF;
        random_fraction();
        packet.height = 706.0f;
        packet.width = 706.0f;
        packet.unk_28 = gVectorZero;
        packet.flags = 0x065C0000;
        packet.alpha = 0xFF;
        packet.intensity = 0xFF;
        packet.unk_46 = 0;
        packet.unk_47 = 7;
        packet.visibility = 0;
        packet.viewMask = 0xFF;
        packet.unk_50 = 0;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.unk_34.x = 1.0f;
        packet.unk_34.y = 1.0f;
        packet.unk_34.z = 1.0f;
        result = beam_effect_create_with_colors(&packet, (s32)&gBeamDefaultColors, 0x28, 0, 0,
                               0x26, 0, 3, 0xFF, 0x28, arg0->flags0C, arg0->flags01);
        if (result != 0) {
            memcpy(result + 1, &motion, sizeof(motion));
        }
        link->timer = (random_u32() % 201U) + 0xC8;
    }
}

s32 func_150DEACC(BeamEffect *arg0) {
    Game10BC70Motion *motion = (Game10BC70Motion *)(arg0 + 1);
    arg0->position.x += motion->velocity.x * gFrameTimeStep;
    arg0->position.y += motion->velocity.y * gFrameTimeStep;
    arg0->position.z += motion->velocity.z * gFrameTimeStep;
    motion->duration -= gFrameTimeStep;
    if (motion->duration < 0.0f) {
        return 0;
    }
    return 1;
}
s32 beam_effect_build_axis_vertices(s32, s32, s32, s16);

s32 func_150DEB58(s32 arg0, s16 arg1) {
    if (gCameras[gViewLastIndex].pitch < 5.0f) {
        return 0;
    }
    return beam_effect_build_axis_vertices(arg0, arg0 + 0x120, arg0 + 0x12C, arg1);
}

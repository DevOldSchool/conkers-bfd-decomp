#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_10BC70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct Game10BC70SpawnPacket {
    u8 texture;
    s8 callbackSet;
    s16 modes;
    s16 timer;
    u8 pad6[2];
    s32 frame;
    s32 frameSpeed;
    u8 colour[4];
    f32 scale[2];
    Vec3f position;
    Vec3f rotation;
    f32 size[3];
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 field46;
    u8 field47;
    s32 visibility;
    u8 viewMask;
    u8 pad4D[3];
    s32 field50;
    s16 fadeTime;
    s16 fadeRate;
} Game10BC70SpawnPacket;

typedef struct Game10BC70Motion {
    Vec3f velocity;
    f32 duration;
    Vec3f side;
    Vec3f forward;
} Game10BC70Motion;

typedef struct Game10BC70Link {
    s16 timer;
    u8 pad2[2];
    struct178 *source;
    struct178 *target;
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
f32 func_150ADA68(void);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_1514470C(struct178 *, void *);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void func_150DE7C0(Game10BC70Emitter *arg0) {
    Game10BC70Link *link;
    Vec3f target;
    Vec3f delta;
    f32 length;
    f32 unused;
    f32 base;
    Game10BC70Motion motion;
    Game10BC70SpawnPacket packet;
    Game10BC70Pair kinds;
    BeamEffect *result;
    f32 speed;

    link = &arg0->link;
    link->timer -= gFrameTicks;
    if (link->timer < 0) {
        kinds = D_800A0D00;
        packet.texture = *(kinds.value + (func_150ADA20() & 1));
        func_1514470C(link->source, &packet.position);
        func_1514470C(link->target, &target);
        delta.x = target.x - packet.position.x;
        delta.y = target.y - packet.position.y;
        delta.z = target.z - packet.position.z;
        vector_normalize(&delta.x, &motion.velocity.x, &length, &unused);
        speed = (func_150ADA68() * 30.0f) + 25.0f;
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
        packet.rotation = gVectorZero;
        packet.callbackSet = 0;
        packet.modes = 0x3B03;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.colour[0] = 0xFF;
        packet.colour[1] = 0xFF;
        packet.colour[2] = 0xFF;
        packet.colour[3] = 0xFF;
        func_150ADA68();
        packet.scale[1] = 706.0f;
        packet.scale[0] = 706.0f;
        packet.rotation = gVectorZero;
        packet.flags = 0x065C0000;
        packet.alpha = 0xFF;
        packet.intensity = 0xFF;
        packet.field46 = 0;
        packet.field47 = 7;
        packet.visibility = 0;
        packet.viewMask = 0xFF;
        packet.field50 = 0;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.size[0] = 1.0f;
        packet.size[1] = 1.0f;
        packet.size[2] = 1.0f;
        result = func_1513D2F0((s32)&packet, (s32)&D_800A4AA0, 0x28, 0, 0,
                               0x26, 0, 3, 0xFF, 0x28, arg0->flags0C, arg0->flags01);
        if (result != 0) {
            memcpy(result + 1, &motion, sizeof(motion));
        }
        link->timer = (func_150ADA20() % 201U) + 0xC8;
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
s32 func_15140410(s32, s32, s32, s16);

s32 func_150DEB58(s32 arg0, s16 arg1) {
    if (gCameras[gViewLastIndex].pitch < 5.0f) {
        return 0;
    }
    return func_15140410(arg0, arg0 + 0x120, arg0 + 0x12C, arg1);
}

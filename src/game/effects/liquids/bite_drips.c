#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/liquids/bite_drips.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_buffer_stream_families.md
 */

typedef struct BiteDripParams {
    s32 matrix0;
    s32 matrix1;
    u8 actorKey;
    u8 unk_9[3];
    void *actor;
    s8 joint;
    u8 unk_11[3];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 radius;
    f32 rate;
    s16 timer;
    s8 flags;
    s8 emitter;
    s8 updateCallback;
    s8 callbackSet;
    u8 unk_2E[2];
} BiteDripParams;

typedef struct BiteDripActor {
    u8 unk_0[0x3B];
    u8 uniqueId;
} BiteDripActor;


void *actor_create_bite_drip(BiteDripActor *actor, u8 eventKey, s32 group) {
    void *result;
    BiteDripParams packet;

    if (actor == 0) {
        return 0;
    }
    effect_send_actor_event_to_type(0x28, (Actor *)actor, 0x16);
    packet.matrix0 = 0;
    packet.matrix1 = 0;
    packet.actorKey = actor->uniqueId;
    packet.joint = 1;
    packet.offsetX = 0.0f;
    packet.offsetY = 0.0f;
    packet.flags = 6;
    packet.offsetZ = 0.0f;
    packet.radius = 9.8f;
    packet.rate = 0.143f;
    packet.timer = 0x140;
    packet.emitter = 0xA;
    packet.updateCallback = -1;
    packet.callbackSet = 9;
    packet.actor = actor;
    result = blood_drip_create(&packet, 0, eventKey, group);
    return result;
}
typedef struct {
    u8 unk_0[0xC];
    u8 eventKey;
} BiteDripHeader;

void bite_drip_create_drop(f32 *, f32, f32, f32, s32);

void blood_drip_emit_bite_drop(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY, f32 deltaZ,
                   BiteDripHeader *drip) {
    f32 position[3];

    position[0] = x;
    position[1] = y;
    position[2] = z;
    bite_drip_create_drop(position, deltaX, deltaY, deltaZ, drip->eventKey);
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8,
                   f32, f32, u8, s32, u8, u8, s32, s32);

void bite_drip_create_drop(f32 *position, f32 deltaX, f32 deltaY, f32 deltaZ, s32 eventKey) {
    f32 factor = 0.13000001f;
    f32 velocity[3];
    u8 dropMode;

    velocity[0] = -deltaX * factor;
    velocity[1] = -deltaY * factor;
    velocity[2] = -deltaZ * factor;
    if (random_u32() & 1) {
        dropMode = 1;
    } else {
        dropMode = 0;
    }
    liquid_drop_create(position, velocity, 0,
                   (random_fraction() * 0.126f) + -0.702f,
                   (random_u32() & 0xF) + 0xA,
                   (random_u32() % 45U) + 0x89,
                   (random_fraction() * 202.0f) + 142.0f,
                   dropMode, 1.7f, 1.7f, 0, 0, 1, 0,
                   (u8)eventKey, 1);
}

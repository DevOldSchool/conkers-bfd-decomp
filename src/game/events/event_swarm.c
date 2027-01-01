#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_swarm.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

s32 event_native_0_return_one(s32 arguments) {
    return 1;
}
s32 event_native_1_string_stub(s32 arguments) {
    return 1;
}
s32 event_native_2_string_stub(s32 arguments) {
    return 1;
}
s32 event_native_13_return_one(s32 arguments) {
    return 1;
}

typedef struct SwarmCreateArgs {
    u8 unk_0[7];
    u8 count;
    u8 unk_8[3];
    u8 swarmId;
    s32 x;
    s32 y;
    s32 z;
    s32 unk_18;
    s32 enableSound;
} SwarmCreateArgs;

void swarm_create(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32,
                   s32);

s32 event_create_swarm(s32 descriptor, SwarmCreateArgs *args) {
    swarm_create(args->count, 0, args->swarmId, args->x,
                  args->y, args->z, args->unk_18, 0x7FFF,
                  0xFF, args->enableSound, 0);
    return 1;
}
void swarm_destroy_by_id(u8 swarmId);

s32 event_destroy_swarm(s32 descriptor, u16 swarmId) {
    swarmId = descriptor;
    swarm_destroy_by_id(swarmId);
    return 0;
}
void swarm_follow_target(u8, void *, s16);
void swarm_move_to(u8, s32, s32, s32, s16);
s32 actor_slot_from_spawn_index(s32);

typedef struct SwarmFollowOffset {
    s16 unk_0;
    s16 offsetY;
} SwarmFollowOffset;

typedef struct SwarmEventArgs {
    u8 header[8];
    s32 xOrSpawnIndex;
    union {
        SwarmFollowOffset follow;
        struct { s32 y; } move;
    } target;
    s32 z;
    s32 offsetY;
} SwarmEventArgs;

s32 event_command_swarm(s32 swarmId, s32 command, SwarmEventArgs *args) {
    switch (command) {
    case 0: {
        s32 mask = ~0x2000;
        swarm_follow_target(swarmId & 0xFF,
                            &gActors[actor_slot_from_spawn_index(args->xOrSpawnIndex & mask)].x_position,
                            args->target.follow.offsetY);
        return 1;
    }
    case 1:
        swarm_move_to(swarmId & 0xFF, args->xOrSpawnIndex, args->target.move.y, args->z, args->offsetY);
        return 1;
    }
    return 0;
}
s32 swarm_distance_to_actor(u8, s32);                         /* extern */

s32 event_query_swarm(s32 swarmId, s32 query, SwarmEventArgs *args) {
    if (query == 0) {
        s32 mask = ~0x2000;
        return swarm_distance_to_actor(swarmId & 0xFF, actor_slot_from_spawn_index(args->xOrSpawnIndex & mask));
    }
    return 0;
}

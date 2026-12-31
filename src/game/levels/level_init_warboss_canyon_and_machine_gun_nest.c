#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_init_warboss_canyon_and_machine_gun_nest.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void vertex_effect_create(u8, u8, s16, s16, s16, f32, u16, f32, s8, s8, u8, u8, u8, u8, u8, u8);

void level_w2_warboss_init(void) {
    vertex_effect_create(1, 0xFF, 0, 0x6C, 0, 0.0f, 0x3A98, 80.0f,
                  0x4D, 0xF, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F);
    vertex_effect_create(0, 0xFF, 0x19E4, 0x6C, 0, 0.0f, 0x3A98, 80.0f,
                  0x4D, 0xF, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F);
}
typedef struct Game3DC30Packet {
    s16 value;
    u8 pad2[2];
    s32 first;
    s32 second;
} Game3DC30Packet;

void *memcpy(void *, const void *, u32);
void canyon_handle_rocket_impact(s32, s32, s32);

typedef struct CanyonBeamRequest { s16 timer; s16 unk_2; Zone *source; Zone *target; } CanyonBeamRequest;

void level_w2_canyon_init(void) {
    CanyonBeamRequest request;
    struct37 *emitter;

    vertex_effect_create(0x10, 0xE9, -437, 0x463, -0xCBF, 90.0f, 15000, 36.0f, 0x4D, 15, 127, 127, 127, 127, 127, 127);
    {
        void (*callback)(s32, s32, s32) = canyon_handle_rocket_impact;

        gRocketImpactCallback = callback;
    }
    request.timer = 0;
    request.source = &gZones[72];
    request.target = &gZones[73];
    emitter = timer_callback_object_create(300, -1, 94, -1, 0, 0, 12, 255, 1);
    if (emitter != 0) {
        memcpy(&emitter->unk28, &request, 12);
    }
    if ((gTaskDoneBits[TASK_CANYON_LOCK >> 3] & (1 << (TASK_CANYON_LOCK & 7))) != 0) {
        timer_callback_object_create(5, 9, -1, -1, 1, 0, 0, 255, 1);
    }
}
typedef struct MachineGunNestRopeEnds {
    f32 values[6];
} MachineGunNestRopeEnds;

/* The upper and lower end of one hanging line, which level_w2_machinegunnest_init copies into the request it passes to
 * climb_rope_create.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const MachineGunNestRopeEnds gMachineGunNestRope = { { -2495.0f, 729.0f, -906.0f, -2495.0f, 129.0f, -906.0f } };

typedef struct MachineGunNestRopeRequest {
    s8 id;
    u8 unk_1[3];
    MachineGunNestRopeEnds ends;
    f32 height;
    s8 unk_20;
} MachineGunNestRopeRequest;

void distant_blast_timer_create(void);
void climb_rope_create(MachineGunNestRopeRequest *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void level_w2_machinegunnest_init(void) {
    MachineGunNestRopeRequest request;

    request.unk_20 = 0;
    request.ends = gMachineGunNestRope;
    request.id = 1;
    request.height = fabsf(request.ends.values[1] - request.ends.values[4]);
    climb_rope_create(&request, 0);
    distant_blast_timer_create();
}

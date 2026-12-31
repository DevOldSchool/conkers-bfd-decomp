#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/respawn_points_and_idle_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void player_reset_idle_requests(void) {
    gPlayerIdleRequests = 0;
}
void respawn_clear_points(void) {
    gRespawnPoints = NULL;
}

void *memory_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 asset_load_path(SpawnPoint **arg0, s32 arg1, ...);

void respawn_load_points(s32 level) {
    u32 count;

    gRespawnMaskFirstTeam = -1;
    gRespawnMaskOtherTeams = -1;
    count = asset_load_path(&gRespawnPoints, 3, 0xC, level, 6) / sizeof(SpawnPoint);
    gRespawnPointCount = count;

    if (count == 0) {
        gRespawnPoints = memory_alloc(sizeof(SpawnPoint), 1, 0, 0);
        gRespawnPointCount = 1;
        if (gSpawnRecords != 0) {
            gRespawnPoints->x = gSpawnRecords->x;
            gRespawnPoints->y = gSpawnRecords->y;
            gRespawnPoints->z = gSpawnRecords->z;
            gRespawnPoints->cameraX = gSpawnRecords->x + 100;
            gRespawnPoints->cameraY = gSpawnRecords->y + 100;
            gRespawnPoints->cameraZ = gSpawnRecords->z;
            gRespawnPoints->pitch = 0;
            gRespawnPoints->heading = gSpawnRecords->heading;
            gRespawnPoints->unk_15 = 0;
            return;
        }

        gRespawnPoints->x = 0xE10;
        gRespawnPoints->y = -0xC80;
        gRespawnPoints->z = -0x898;
        gRespawnPoints->cameraX = gRespawnPoints->cameraY = gRespawnPoints->cameraZ = 1000.0f;
        gRespawnPoints->pitch = 0;
        gRespawnPoints->heading = 0;
        gRespawnPoints->unk_15 = 0;
    }
}

#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/spawn_data.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

/* Raw 1502B7F0 consumes count-selected word varargs and returns its size word. */
s32 asset_load_path(s32 *, s32, ...);

void spawns_load_actor_sound_tables(void) {
    s32 i;
    s32 j;
    s32 found;
    s32 *table;
    s32 model;

    gActorSoundTableCount = 0;
    table = NULL;
    for (i = 0; i < gSpawnRecordCount; i++) {
        model = gSpawnRecords[i].kind;
        found = 0;
        for (j = 0; j < gActorSoundTableCount; j++) {
            if (model == gActorSoundTableModels[j]) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        if (model < 0xBB) {
            asset_load_path((s32 *)&table, 2, 0x12, model);
        }
        if (table != NULL) {
            gActorSoundTables[gActorSoundTableCount] = table;
            gActorSoundTableModels[gActorSoundTableCount] = model;
            gActorSoundTableCount++;
        }
    }
}

void model_reset_resource_tables(void);
s32 asset_get_path_load_size(s32, ...);
s32 asset_load_path_into(s32, s32, s32, ...);
void *memory_alloc(s32, s32, s32, s32);
void rom_read(s32, s32, s32, s32);
void bzero(void *, s32);
void spawns_load_paths(s32);
s32 player_get_stat(s16, s16);
s32 spawns_choose_record_id(void);
void spawns_update(s32, s32, s32);
void player_clear_pending_warp(s32);

void spawns_load_level(s32 level) {
    s32 j;
    s32 end;
    s32 start;
    s32 appearance;
    u32 size;
    s32 count;

    model_reset_resource_tables();
    switch (level) {
    case LEVEL_WMP_HEIST:
    case LEVEL_WMP_TANK:
    case LEVEL_WMP_BEACH:
    case LEVEL_WMP_MAIN_WAR:
    case LEVEL_WMP_BEACH_WAR:
    case LEVEL_WMP_VOLCANO_RACE:
    case LEVEL_WMP_TUNNELS:
    case LEVEL_WMP_RAPTOR:
        start = (s32)gSpawnMatchPrefixRomStart;
        end = (s32)gFlatAssetRomStart;
        break;
    default:
        start = (s32)gSpawnDefaultPrefixRomStart;
        end = (s32)gSpawnMatchPrefixRomStart;
        break;
    }
    size = end - start;
    gSpawnRecords = memory_alloc(asset_get_path_load_size(2, 0xE, level) + size, 1, 2, 0);
    rom_read(start, (s32)gSpawnRecords, size, 1);
    gSpawnRecordCount = size / sizeof(SpawnRecord);
    gSpawnPrefixCount = gSpawnRecordCount;
    gSpawnRecordCount += asset_load_path_into((s32)&gSpawnRecords[gSpawnRecordCount], 0, 2, 0xE,
        level) / sizeof(SpawnRecord);
    spawns_load_paths(level);
    count = gSpawnRecordCount;
    gSpawnStates = memory_alloc(count, 1, 0, 0);
    size = count * 2;
    gSpawnDelays = memory_alloc(size, 1, 0, 0);
    bzero(gSpawnStates, count);
    bzero(gSpawnDelays, size);
    gActorUpdateCount = 0;
    // RULE-EXCEPTION: block scope, the gActorUpdateCount store (0x15016B48 sw $zero) stays ahead of the gPlayerCountWithBots
    // loop-entry load only when the locals of this loop open a block here; at function scope they score 340
    {
        s32 i;
        Actor *player;

        for (i = 0; i < gPlayerCountWithBots; i++) {
            if ((1 << i) & gPlayerMask) {
                appearance = player_get_stat(i, 1);
                gSpawnRecords[i].inactive = 0;
                switch (appearance) {
                case 0:
                    if (gLevel == LEVEL_W5_BANK || gLevel == LEVEL_W5_BANK_END || gLevel == LEVEL_W5_END_ARENA) {
                        gSpawnRecords[i].kind = 0x96;
                    } else {
                        gSpawnRecords[i].kind = 0;
                    }
                    break;
                case 16:
                    gSpawnRecords[i].kind = 0x96;
                    break;
                case 1:
                    gSpawnRecords[i].kind = 0x3B;
                    break;
                case 2:
                    gSpawnRecords[i].kind = 0x98;
                    break;
                case 3:
                    gSpawnRecords[i].kind = 0x75;
                    break;
                case 4:
                    gSpawnRecords[i].kind = 0x80;
                    break;
                case 37:
                    gSpawnRecords[i].kind = 0xB0;
                    gSpawnRecords[i].yScale = 0.6f;
                    gSpawnRecords[i].xzScale = gSpawnRecords[i].yScale;
                    break;
                case 38:
                    gSpawnRecords[i].kind = 0xB1;
                    gSpawnRecords[i].yScale = 0.6f;
                    gSpawnRecords[i].xzScale = gSpawnRecords[i].yScale;
                    break;
                case 39:
                    gSpawnRecords[i].kind = 0xB2;
                    break;
                case 40:
                    gSpawnRecords[i].kind = 0xB4;
                    break;
                case 33:
                    gSpawnRecords[i].kind = 0x9F;
                    break;
                case 34:
                    gSpawnRecords[i].kind = 0xA0;
                    break;
                case 11:
                    gSpawnRecords[i].kind = 0x88;
                    break;
                case 35:
                    gSpawnRecords[i].kind = 0x9B;
                    gSpawnRecords[i].interactionState = 0x15;
                    break;
                case 36:
                    gSpawnRecords[i].kind = 0x9A;
                    gSpawnRecords[i].interactionState = 0x15;
                    break;
                case 17:
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 23:
                case 24:
                case 25:
                case 26:
                case 27:
                case 28:
                    gSpawnRecords[i].kind = 0x9C;
                    break;
                case 29:
                case 30:
                case 31:
                case 32:
                    gSpawnRecords[i].kind = 0x9D;
                    break;
                case 12:
                case 13:
                case 14:
                case 15:
                    gSpawnRecords[i].kind = 0x90;
                    if (i < gPlayerCount) {
                        gSpawnRecords[i].interactionState = 1;
                    } else {
                        gSpawnRecords[i].interactionState = 0xC;
                    }
                    gSpawnRecords[i].flags |= 4;
                    gSpawnRecords[i].scriptKey = 0xD;
                    break;
                case 8:
                    gSpawnRecords[i].kind = 0x77;
                    gSpawnRecords[i].interactionState = 0x1E;
                    gSpawnRecords[i].drawFlags = 0xAA;
                    if (i >= gPlayerCount) {
                        gSpawnRecords[i].scriptKey = 3;
                    } else {
                        gSpawnRecords[i].scriptKey = 1;
                    }
                    gSpawnRecords[i].flags |= 0x180000;
                    gSpawnRecords[i].healthAndFlags |= 0x80;
                    break;
                case 10:
                    gSpawnRecords[i].kind = 0x77;
                    gSpawnRecords[i].interactionState = 0x25;
                    gSpawnRecords[i].drawFlags = 0xA8;
                    gSpawnRecords[i].scriptKey = 3;
                    gSpawnRecords[i].flags |= 0x100000;
                    break;
                case 9:
                    gSpawnRecords[i].kind = 0x53;
                    gSpawnRecords[i].interactionState = 0x1F;
                    gSpawnRecords[i].drawFlags = 0xA8;
                    gSpawnRecords[i].scriptKey = 2;
                    gSpawnRecords[i].xzScale = 0.7f;
                    gSpawnRecords[i].yScale = 0.7f;
                    gSpawnRecords[i].flags |= 1;
                    break;
                }
                if (gLevel == LEVEL_WMP_VOLCANO_RACE || gLevel == LEVEL_W1_VOLCANO_RACE) {
                    gSpawnRecords[i].flags |= 0x4000000;
                }
                // RULE-EXCEPTION: value-neutral mask (ruling of 2026-12-25): the ROM has no AND, so
                // the mask and its spelling are a guess (i >> 0, i ^ 0 and i / 1 give the same bytes), as in the
                // masks accepted in placed_object_doors_and_vertices.c. The ROM computes i * 0x32C here (0x15016F80 sll $t8,$a2,2); without the mask
                // the compiler moves the product above the player_get_stat call, which scores 4965.
                player = &gActors[i & 0xFFFFFFFF];
                gSpawnRecords[i].x = player->x_position;
                gSpawnRecords[i].y = player->y_position;
                gSpawnRecords[i].z = player->z_position;
                gSpawnRecords[i].heading = player->moveAngle >> 8;
            } else {
                gSpawnRecords[i].inactive = 1;
            }
        }
    }
    spawns_load_actor_sound_tables();
    for (j = 0; j < gSpawnRecordCount; j++) {
        if (gSpawnRecords[j].id == 0) {
            gSpawnRecords[j].id = spawns_choose_record_id();
        }
    }
    spawns_update(level, 1, 1);
    player_clear_pending_warp(0);
    spawns_update(level, 1, 0);
}

typedef struct SpawnPathEntry {
    s32 offset;
    s32 length;
} SpawnPathEntry;

void spawns_load_paths(s32 level) {
    s32 index;
    s32 data;
    s32 count;

    data = 0;
    count = gSpawnRecordCount;
    gSpawnPaths = memory_alloc(count * sizeof(*gSpawnPaths), 1, 0, 0);
    gSpawnPathLengths = memory_alloc(count * sizeof(*gSpawnPathLengths), 1, 0, 0);
    bzero(gSpawnPaths, count * sizeof(*gSpawnPaths));
    bzero(gSpawnPathLengths, count * sizeof(*gSpawnPathLengths));
    for (index = 0; index < gPlayerCountWithBots; index++) {
        gSpawnPaths[index] = memory_alloc(0x10, 1, 2, 0);
        bzero(gSpawnPaths[index], 0x10);
        gSpawnPathLengths[index] = 2;
    }
    if (asset_load_path(&data, 2, 0x10, level) != 0) {
        for (index = gSpawnPrefixCount; index < gSpawnRecordCount; index++) {
            if (((SpawnPathEntry *)data)[index - gSpawnPrefixCount].offset != 0) {
                gSpawnPathLengths[index] = ((SpawnPathEntry *)data)[index - gSpawnPrefixCount].length;
                gSpawnPaths[index] = (void *)(((SpawnPathEntry *)data)[index - gSpawnPrefixCount].offset + data);
            }
        }
    }
}

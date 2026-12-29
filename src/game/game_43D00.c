#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_43D00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

/* Raw 1502B7F0 consumes count-selected word varargs and returns its size word. */
s32 asset_load_path(s32 *, s32, ...);

void func_15016850(void) {
    s32 i;
    s32 j;
    s32 found;
    s32 *table;
    s32 id;

    D_800BE590 = 0;
    table = NULL;
    for (i = 0; i < gSpawnRecordCount; i++) {
        id = gSpawnRecords[i].kind;
        found = 0;
        for (j = 0; j < D_800BE590; j++) {
            if (id == D_800BE598[j]) {
                found = 1;
                break;
            }
        }
        if (found) {
            continue;
        }
        if (id < 0xBB) {
            asset_load_path((s32 *)&table, 2, 0x12, id);
        }
        if (table != NULL) {
            D_800BE5A8[D_800BE590] = table;
            D_800BE598[D_800BE590] = id;
            D_800BE590++;
        }
    }
}

void func_15004F30(void);
s32 func_1502B9B4(s32, ...);
s32 func_1502B8E0(s32, s32, s32, ...);
void *memory_alloc(s32, s32, s32, s32);
void rom_read(s32, s32, s32, s32);
void bzero(void *, s32);
void func_15017114(s32);
s32 player_get_stat(s16, s16);
s32 func_15083DA0(void);
void spawns_update(s32, s32, s32);
void player_clear_pending_warp(s32);

void func_150169A0(s32 level) {
    s32 j;
    s32 end;
    s32 start;
    s32 kind;
    u32 size;
    s32 count;

    func_15004F30();
    switch (level) {
    case LEVEL_WMP_HEIST:
    case LEVEL_WMP_TANK:
    case LEVEL_WMP_BEACH:
    case LEVEL_WMP_MAIN_WAR:
    case LEVEL_WMP_BEACH_WAR:
    case LEVEL_WMP_VOLCANO_RACE:
    case LEVEL_WMP_TUNNELS:
    case LEVEL_WMP_RAPTOR:
        start = (s32)D_1A34E0;
        end = (s32)D_1A37E0;
        break;
    default:
        start = (s32)D_1A33F0;
        end = (s32)D_1A34E0;
        break;
    }
    size = end - start;
    gSpawnRecords = memory_alloc(func_1502B9B4(2, 0xE, level) + size, 1, 2, 0);
    rom_read(start, (s32)gSpawnRecords, size, 1);
    gSpawnRecordCount = size / sizeof(SpawnRecord);
    D_800D2101 = gSpawnRecordCount;
    gSpawnRecordCount += func_1502B8E0((s32)&gSpawnRecords[gSpawnRecordCount], 0, 2, 0xE, level) / sizeof(SpawnRecord);
    func_15017114(level);
    count = gSpawnRecordCount;
    gSpawnStates = memory_alloc(count, 1, 0, 0);
    size = count * 2;
    gSpawnDelays = memory_alloc(size, 1, 0, 0);
    bzero(gSpawnStates, count);
    bzero(gSpawnDelays, size);
    D_800D1548 = 0;
    // RULE-EXCEPTION: block scope, the D_800D1548 store (0x15016B48 sw $zero) stays ahead of the gPlayerCountWithBots
    // loop-entry load only when the locals of this loop open a block here; at function scope they score 340
    {
        s32 i;
        Actor *player;

        for (i = 0; i < gPlayerCountWithBots; i++) {
            if ((1 << i) & gPlayerMask) {
                kind = player_get_stat(i, 1);
                gSpawnRecords[i].inactive = 0;
                switch (kind) {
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
                // masks accepted in game_144C70.c. The ROM computes i * 0x32C here (0x15016F80 sll $t8,$a2,2); without the mask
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
    func_15016850();
    for (j = 0; j < gSpawnRecordCount; j++) {
        if (gSpawnRecords[j].id == 0) {
            gSpawnRecords[j].id = func_15083DA0();
        }
    }
    spawns_update(level, 1, 1);
    player_clear_pending_warp(0);
    spawns_update(level, 1, 0);
}

typedef struct Game43D00Entry {
    s32 offset;
    s32 kind;
} Game43D00Entry;

void func_15017114(s32 arg0) {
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
    if (asset_load_path(&data, 2, 0x10, arg0) != 0) {
        for (index = D_800D2101; index < gSpawnRecordCount; index++) {
            if (((Game43D00Entry *)data)[index - D_800D2101].offset != 0) {
                gSpawnPathLengths[index] = ((Game43D00Entry *)data)[index - D_800D2101].kind;
                gSpawnPaths[index] = (void *)(((Game43D00Entry *)data)[index - D_800D2101].offset + data);
            }
        }
    }
}

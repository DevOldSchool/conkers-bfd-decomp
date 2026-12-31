#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/effects/scenery/creature_flock_models.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

/* The 11 part numbers creature_flock_draw_setup looks up, three lists of wing vertices, which creature_flock_update_models reaches through gCreatureFlockWingIndices, and the list length of each of the seven parts.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gCreatureFlockEffectTypes[11] = { 10, 10, 21, 22, 23, 24, 20, 19, 68, 69, 19 };
const u8 gCreatureFlockWingIndices0To1[2] = { 13, 16 };
const u8 gCreatureFlockWingIndices2To5[2] = { 1, 3 };
const u8 gCreatureFlockWingIndices6[4] = { 9, 10, 13, 16 };
const u8 gCreatureFlockWingCounts[7] = { 2, 2, 2, 2, 2, 2, 4 };

void swarm_create(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
void creature_flock_spawn_from_slam(s32, s32, s32, s32, s32, s32, f32, f32, s32);
void creature_flock_spawn_at_surface(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
void creature_flock_spawn_in_range(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32, s32, f32,
                                   f32, s32);
void tumbling_strip_scatter_at_ground(f32, s32, s32, s32, s32);
void creature_flock_load_shared_variant(s32);
void creature_flock_load_pair(s32);
void creature_flock_load_rest_model(s32, s32);
void creature_flock_load_model(s32);
s32 player_slam_landed(Actor *);

s32 creature_flock_spawn(s32 homeX, s32 homeY, s32 homeZ, s32 count, s32 request, s32 arg5, s32 view, s32 range,
                         s32 heightRange,
                  s32 minRange, s32 spawnFlags) {
    s32 i;
    Actor *target;

    for (i = 0; i < 4; i++) {
        if (gCreatureFlockActive[i] == 0) {
            break;
        }
    }
    if (i == 4) {
        return -1;
    }
    range *= 16;
    heightRange *= 16;
    minRange *= 16;
    target = gCameras[view].actor;
    switch (request) {
    case 0:
        swarm_create(count, 0, 0xFE, homeX, homeY, homeZ, 0, 0x7FFF, 0xFF, 1, 0);
        break;
    case 1:
        swarm_create(count, (s32)&gFirstActorX, 0xFE, homeX, homeY, homeZ, 0, 0x7FFF, 0xFF, 1, 0);
        break;
    case 2:
        creature_flock_load_shared_variant(0);
        creature_flock_spawn_in_range(count, i, homeX, homeY, homeZ, 0x3F, view, 0x1E, 0, 0x30003, 0xA, 0, 0, 1, 2,
                                      0.8f, 0.5f,
                      spawnFlags);
        break;
    case 3:
        if (player_slam_landed(target)) {
            creature_flock_spawn_from_slam(count, i, homeX, homeY, homeZ, view, 0.8f, 0.5f, spawnFlags);
            break;
        }
        return -1;
    case 8:
        return -1;
    case 4:
        creature_flock_load_rest_model(7, 10);
        creature_flock_spawn_at_surface(count, i, homeX, homeY, homeZ, range * 4, view, 0, 0.8f, 0.5f);
        break;
    case 10:
        creature_flock_load_model(7);
        creature_flock_spawn_at_surface(count, i, homeX, homeY, homeZ, range * 4, view, 1, 0.8f, 0.5f);
        break;
    case 11:
        creature_flock_load_model(2);
        creature_flock_load_model(3);
        creature_flock_load_model(4);
        creature_flock_load_model(5);
        creature_flock_spawn_in_range(count, i, homeX, homeY, homeZ, range, view, heightRange, minRange, 0x4D, 0x15,
                                      3, 2, -1, 0, 0.8f, 0.5f,
                      spawnFlags);
        break;
    case 5:
        creature_flock_load_model(2);
        creature_flock_load_model(3);
        creature_flock_load_model(4);
        creature_flock_load_model(5);
        creature_flock_spawn_in_range(count, i, homeX, homeY, homeZ, range, view, heightRange, minRange, 0x4D, 0x15,
                                      3, 2, -1, 2, 0.8f, 0.5f,
                      spawnFlags);
        break;
    case 6:
        creature_flock_load_pair(8);
        creature_flock_spawn_in_range(count, i, homeX, homeY, homeZ, range, view, heightRange, minRange, 0x7D, 0x44,
                                      2, 8, -1, 2, 0.8f, 0.5f,
                      spawnFlags);
        break;
    case 7:
        creature_flock_load_model(6);
        creature_flock_spawn_in_range(count, i, homeX, homeY, homeZ, range, view, heightRange, minRange, 0x4D, 0x14,
                                      0, 6, 0, 2, 0.04f, 0.025f,
                      spawnFlags);
        break;
    case 9:
        tumbling_strip_scatter_at_ground(target->xz_velocity, target->x_position, target->y_position,
                                         target->z_position, count);
        break;
    }
    if (request != 9) {
        gCreatureFlockActive[i] = 1;
    }
    return i;
}
void creature_flock_load_model(s32); /* extern */
void *asset_load_relocated(u32 *, s32, s32, s32, ...);

/* Keep slot reads inline: a named pointer local changes IDO stack layout. */
void creature_flock_load_shared_variant(s32 baseSlot) {
    ModelResource *resource;

    if (gCreatureFlockModels[baseSlot].resource == NULL) {
        creature_flock_load_model(baseSlot);
    }
    if (gCreatureFlockModels[baseSlot + 1].resource == NULL) {
        resource = asset_load_relocated(0, 0, 0, 2, 9, baseSlot + 0xAE);
        if (resource != NULL) {
            gCreatureFlockModels[baseSlot + 1].resource = resource;
            gCreatureFlockModels[baseSlot + 1].upVertices = resource->upVertices;
            gCreatureFlockModels[baseSlot + 1].downVertices = resource->downVertices;
            gCreatureFlockModels[baseSlot + 1].textureList = NULL;
            gCreatureFlockModels[baseSlot + 1].displayList = gCreatureFlockModels[baseSlot].displayList;
            gCreatureFlockNextModelState[baseSlot] = 1;
        }
    }
}

void creature_flock_load_pair(s32 firstSlot) {
    if (gCreatureFlockModels[firstSlot].resource == NULL) {
        creature_flock_load_model(firstSlot);
    }
    if (gCreatureFlockModels[firstSlot + 1].resource == NULL) {
        creature_flock_load_model(firstSlot + 1);
        gCreatureFlockModels[firstSlot + 1].displayList = gCreatureFlockModels[firstSlot].displayList;
    }
}
void creature_flock_load_rest_model(s32 flightSlot, s32 restSlot) {
    ModelResource *resource;

    if (gCreatureFlockModels[flightSlot].resource == NULL) {
        creature_flock_load_model(flightSlot);
    }
    if (gCreatureFlockModels[flightSlot].resource != NULL) {
        if (gCreatureFlockModels[restSlot].resource == NULL) {
            resource = asset_load_relocated(0, 0, 0, 2, 9, restSlot + 0xAD);
            if (resource != NULL) {
                gCreatureFlockModels[restSlot].resource = resource;
                gCreatureFlockModels[restSlot].upVertices = resource->upVertices;
                gCreatureFlockModels[restSlot].downVertices = resource->downVertices;
                gCreatureFlockModels[restSlot].displayList = resource->displayList;
                gCreatureFlockModels[restSlot].textureList = NULL;
                gCreatureFlockModelStates[restSlot] = 1;
            }
        }
    }
}
void display_list_load_textures(s32, s32, s32, s32, void *);

void creature_flock_load_model(s32 slot) {
    ModelResource *allocated;

    if (gCreatureFlockModels[slot].resource == NULL) {
        allocated = asset_load_relocated(0, 0, 0, 2, 9, slot + 0xAD);
        if (allocated != NULL) {
            gCreatureFlockModels[slot].resource = allocated;
            gCreatureFlockModels[slot].upVertices = allocated->upVertices;
            gCreatureFlockModels[slot].downVertices = allocated->downVertices;
            gCreatureFlockModels[slot].displayList = allocated->displayList;
            gCreatureFlockSetupLists[slot] = (s32)allocated->setupDisplayList;
            display_list_load_textures(gCreatureFlockSetupLists[slot], 0, 1, 0x3E,
                                       &gCreatureFlockModels[slot].textureList);
            gCreatureFlockModelStates[slot] = 1;
        }
    }
}

typedef struct CreatureFlockCommand {
    u32 w0;
    u32 w1;
} CreatureFlockCommand;

CreatureFlockCommand *creature_flock_draw_setup(CreatureFlockCommand *gdl, s32 effectType, s32 group, s32 view) {
    s32 index = -1;
    s32 i;

    for (i = 0; i < 11; i++) {
        if (effectType == gCreatureFlockEffectTypes[i]) {
            index = i;
            break;
        }
    }
    if (index != -1 && gCreatureFlockSetupLists[index] != 0) {
        { CreatureFlockCommand *command = gdl++; command->w0 = 0xDE000000; command->w1 = gCreatureFlockSetupLists[index]; }
    }
    return gdl;
}
void memory_free(s32);

void creature_flock_release_model(s32 slot) {
    if (gCreatureFlockModels[slot].textureList != NULL) {
        display_list_release_textures(gCreatureFlockModels[slot].textureList);
        gCreatureFlockModels[slot].textureList = NULL;
    }
    if (slot == 8) {
        if (gCreatureFlockModel9State != -2) {
            return;
        }
        goto free_slot;
    }
    if ((slot == 9) && (gCreatureFlockModel8State == -2)) {
        if (gCreatureFlockModel8Resource != 0) {
            memory_free((s32)gCreatureFlockModel8Resource);
            gCreatureFlockModel8Resource = 0;
            gCreatureFlockModel8SetupList = 0;
        }
    }
free_slot:
    if (gCreatureFlockModels[slot].resource != NULL) {
        memory_free((s32)gCreatureFlockModels[slot].resource);
        gCreatureFlockModels[slot].resource = NULL;
        gCreatureFlockSetupLists[slot] = 0;
    }
}
void creature_flock_flap_vertices(f32 *, Vtx *, f32, f32 *, f32, f32, u8 *, u8);
void creature_flock_flap_two_pairs(u8);
void creature_flock_sway_vertices(u8);

void creature_flock_update_models(void) {
    s32 i;
    s32 value;
    FlyerPreset *preset;

    for (i = 0; i < 11; i++) {
        if (gCreatureFlockModelStates[i] >= -1 && (gCreatureFlockModels[i].resource == NULL || gCreatureFlockSetupLists[i] == 0)) {
            gCreatureFlockModelStates[i] = -2;
        }
    }
    for (i = 0; i < 4; i++) {
        if (gCreatureFlockSoundTimers[i] > 0) {
            value = gCreatureFlockSoundTimers[i] - gFrameTicks;
            if (value < 0) {
                value = 0;
            }
            gCreatureFlockSoundTimers[i] = value;
        }
    }
    for (i = 0; i < 7; i++) {
        if (gCreatureFlockModelStates[i] == 1) {
            preset = &gCreatureFlockPresets[i];
            creature_flock_flap_vertices(&preset->unk_18, gCreatureFlockModels[i].downVertices, preset->radius,
                                         &preset->unk_24,
                          preset->amplitude, preset->minAngle, gCreatureFlockWingIndices[i],
                              gCreatureFlockWingCounts[i]);
        }
    }
    for (i = 2; i < 5; i++) {
        if (gCreatureFlockModelStates[i] == 1) {
            preset = &gCreatureFlockUpPresets[i - 2];
            creature_flock_flap_vertices(&preset->unk_18, gCreatureFlockModels[i].upVertices, preset->radius,
                                         &preset->unk_24,
                          preset->amplitude, preset->minAngle, gCreatureFlockWingIndices[i],
                              gCreatureFlockWingCounts[i]);
        }
    }
    if (gCreatureFlockModelStates[7] == 1) {
        creature_flock_flap_two_pairs(7);
    }
    for (i = 0; i < 2; i++) {
        if (gCreatureFlockModelStates[i + 8] == 1) {
            creature_flock_sway_vertices(i + 8);
        }
    }
    if (gCreatureFlockModelStates[7] == 1) {
        gCreatureFlockModelStates[10] = 1;
    }
    for (i = 0; i < 11; i++) {
        if (gCreatureFlockModelStates[i] == -2 && gCreatureFlockModels[i].resource != NULL) {
            creature_flock_release_model(i);
        }
    }
    for (i = 0; i < 11; i++) {
        if (gCreatureFlockModelStates[i] > 0) {
            gCreatureFlockModelStates[i] = 0;
        } else if (gCreatureFlockModelStates[i] >= -1) {
            gCreatureFlockModelStates[i]--;
        }
    }
}
s32 player_slam_landed(Actor *player) {
    ActorExtension *extension;

    extension = player->extension;
    if ((extension != 0) && (extension->slamLanded != 0)) {
        return 1;
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x8008D0B0-0x8008D3DC plus end-of-object padding to 0x8008D3E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * creature_flock_members and creature_flock_sway also read gCreatureFlockPresets.
 */

FlyerPreset gCreatureFlockPresets[11] = {
    { 10, 8, 60, 60, 40.0f, 40.0f, 10.0f, 4.0f, 2.0f, 0.0f,
      0.0f, 0.0f, 17.0f, 45.0f, -45.0f, 35.0f, 0.0f },
    { 12, 8, 60, 60, 40.0f, 40.0f, 10.0f, 4.0f, 2.0f, 0.0f,
      0.0f, 0.0f, 15.0f, 45.0f, -45.0f, 35.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 10.0f, 75.0f, 10.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 9.0f, 75.0f, 10.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 8.0f, 75.0f, 10.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 10.0f, 75.0f, 10.0f, 49.0f, 0.0f },
    { 4, 1, 20, 20, 40.0f, 40.0f, 10.0f, 4.0f, 2.0f, 0.0f,
      0.0f, 0.0f, 10.0f, 20.0f, -20.0f, 471.0f, 0.0f },
    { 10, 4, 60, 60, 40.0f, 40.0f, 10.0f, 4.0f, 2.0f, 0.0f,
      35.0f, 17.5f, 12.5f, 45.0f, -45.0f, 29.0f, 72.0f },
    { 2, 1, 120, 120, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 10.0f,
      40.0f, 0.0f, 0.0f, 21.0f, 5.0f, 25.0f, 0.0f },
    { 2, 1, 120, 120, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 10.0f,
      40.0f, 0.0f, 0.0f, 21.0f, 5.0f, 25.0f, 0.0f },
    { 6, 2, 60, 60, 40.0f, 40.0f, 10.0f, 4.0f, 2.0f, 0.0f,
      35.0f, 17.5f, 12.5f, 45.0f, -45.0f, 29.0f, 72.0f },
};
FlyerPreset gCreatureFlockUpPresets[3] = {
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 0.5f, 75.0f, 40.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 0.4f, 75.0f, 40.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 0.3f, 75.0f, 40.0f, 49.0f, 0.0f },
};
u8 *gCreatureFlockWingIndices[] = {
    (u8 *)gCreatureFlockWingIndices0To1, (u8 *)gCreatureFlockWingIndices0To1, (u8 *)gCreatureFlockWingIndices2To5,
     (u8 *)gCreatureFlockWingIndices2To5,
    (u8 *)gCreatureFlockWingIndices2To5, (u8 *)gCreatureFlockWingIndices2To5, (u8 *)gCreatureFlockWingIndices6,
};

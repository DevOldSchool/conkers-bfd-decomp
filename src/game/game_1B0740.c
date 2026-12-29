#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1B0740.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

/* The 11 part numbers creature_flock_draw_setup looks up, three lists of wing vertices, which creature_flock_update_models reaches through D_8008D3C0, and the list length of each of the seven parts.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800A72D0[11] = { 10, 10, 21, 22, 23, 24, 20, 19, 68, 69, 19 };
const u8 D_800A72DC[2] = { 13, 16 };
const u8 D_800A72E0[2] = { 1, 3 };
const u8 D_800A72E4[4] = { 9, 10, 13, 16 };
const u8 D_800A72E8[7] = { 2, 2, 2, 2, 2, 2, 4 };

void swarm_create(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15174BF0(s32, s32, s32, s32, s32, s32, f32, f32, s32);
void func_15174FA4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32);
void func_15175390(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32, s32, f32, f32, s32);
void tumbling_strip_scatter_at_ground(f32, s32, s32, s32, s32);
void func_151838B0(s32);
void func_15183974(s32);
void func_151839F0(s32, s32);
void creature_flock_load_model(s32);
s32 func_15184118(Actor *);

s32 creature_flock_spawn(s32 homeX, s32 homeY, s32 homeZ, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 range, s32 heightRange,
                  s32 minRange, s32 arg10) {
    s32 i;
    Actor *target;

    for (i = 0; i < 4; i++) {
        if (D_800DDF5C[i] == 0) {
            break;
        }
    }
    if (i == 4) {
        return -1;
    }
    range *= 16;
    heightRange *= 16;
    minRange *= 16;
    target = gCameras[arg6].actor;
    switch (arg4) {
    case 0:
        swarm_create(arg3, 0, 0xFE, homeX, homeY, homeZ, 0, 0x7FFF, 0xFF, 1, 0);
        break;
    case 1:
        swarm_create(arg3, (s32)&D_800CC2E4, 0xFE, homeX, homeY, homeZ, 0, 0x7FFF, 0xFF, 1, 0);
        break;
    case 2:
        func_151838B0(0);
        func_15175390(arg3, i, homeX, homeY, homeZ, 0x3F, arg6, 0x1E, 0, 0x30003, 0xA, 0, 0, 1, 2, 0.8f, 0.5f,
                      arg10);
        break;
    case 3:
        if (func_15184118(target)) {
            func_15174BF0(arg3, i, homeX, homeY, homeZ, arg6, 0.8f, 0.5f, arg10);
            break;
        }
        return -1;
    case 8:
        return -1;
    case 4:
        func_151839F0(7, 10);
        func_15174FA4(arg3, i, homeX, homeY, homeZ, range * 4, arg6, 0, 0.8f, 0.5f);
        break;
    case 10:
        creature_flock_load_model(7);
        func_15174FA4(arg3, i, homeX, homeY, homeZ, range * 4, arg6, 1, 0.8f, 0.5f);
        break;
    case 11:
        creature_flock_load_model(2);
        creature_flock_load_model(3);
        creature_flock_load_model(4);
        creature_flock_load_model(5);
        func_15175390(arg3, i, homeX, homeY, homeZ, range, arg6, heightRange, minRange, 0x4D, 0x15, 3, 2, -1, 0, 0.8f, 0.5f,
                      arg10);
        break;
    case 5:
        creature_flock_load_model(2);
        creature_flock_load_model(3);
        creature_flock_load_model(4);
        creature_flock_load_model(5);
        func_15175390(arg3, i, homeX, homeY, homeZ, range, arg6, heightRange, minRange, 0x4D, 0x15, 3, 2, -1, 2, 0.8f, 0.5f,
                      arg10);
        break;
    case 6:
        func_15183974(8);
        func_15175390(arg3, i, homeX, homeY, homeZ, range, arg6, heightRange, minRange, 0x7D, 0x44, 2, 8, -1, 2, 0.8f, 0.5f,
                      arg10);
        break;
    case 7:
        creature_flock_load_model(6);
        func_15175390(arg3, i, homeX, homeY, homeZ, range, arg6, heightRange, minRange, 0x4D, 0x14, 0, 6, 0, 2, 0.04f, 0.025f,
                      arg10);
        break;
    case 9:
        tumbling_strip_scatter_at_ground(target->xz_velocity, target->x_position, target->y_position,
                                         target->z_position, arg3);
        break;
    }
    if (arg4 != 9) {
        D_800DDF5C[i] = 1;
    }
    return i;
}
void creature_flock_load_model(s32); /* extern */
void *asset_load_relocated(u32 *, s32, s32, s32, ...);

/* Keep slot reads inline: a named pointer local changes IDO stack layout. */
void func_151838B0(s32 arg0) {
    ModelResource *resource;

    if (gCreatureFlockModels[arg0].resource == NULL) {
        creature_flock_load_model(arg0);
    }
    if (gCreatureFlockModels[arg0 + 1].resource == NULL) {
        resource = asset_load_relocated(0, 0, 0, 2, 9, arg0 + 0xAE);
        if (resource != NULL) {
            gCreatureFlockModels[arg0 + 1].resource = resource;
            gCreatureFlockModels[arg0 + 1].upVertices = resource->upVertices;
            gCreatureFlockModels[arg0 + 1].downVertices = resource->downVertices;
            gCreatureFlockModels[arg0 + 1].textureList = NULL;
            gCreatureFlockModels[arg0 + 1].displayList = gCreatureFlockModels[arg0].displayList;
            D_800DDF69[arg0] = 1;
        }
    }
}

void func_15183974(s32 arg0) {
    if (gCreatureFlockModels[arg0].resource == NULL) {
        creature_flock_load_model(arg0);
    }
    if (gCreatureFlockModels[arg0 + 1].resource == NULL) {
        creature_flock_load_model(arg0 + 1);
        gCreatureFlockModels[arg0 + 1].displayList = gCreatureFlockModels[arg0].displayList;
    }
}
void func_151839F0(s32 arg0, s32 arg1) {
    ModelResource *resource;

    if (gCreatureFlockModels[arg0].resource == NULL) {
        creature_flock_load_model(arg0);
    }
    if (gCreatureFlockModels[arg0].resource != NULL) {
        if (gCreatureFlockModels[arg1].resource == NULL) {
            resource = asset_load_relocated(0, 0, 0, 2, 9, arg1 + 0xAD);
            if (resource != NULL) {
                gCreatureFlockModels[arg1].resource = resource;
                gCreatureFlockModels[arg1].upVertices = resource->upVertices;
                gCreatureFlockModels[arg1].downVertices = resource->downVertices;
                gCreatureFlockModels[arg1].displayList = resource->displayList;
                gCreatureFlockModels[arg1].textureList = NULL;
                gCreatureFlockModelStates[arg1] = 1;
            }
        }
    }
}
void display_list_load_textures(s32, s32, s32, s32, void *);

void creature_flock_load_model(s32 arg0) {
    ModelResource *allocated;

    if (gCreatureFlockModels[arg0].resource == NULL) {
        allocated = asset_load_relocated(0, 0, 0, 2, 9, arg0 + 0xAD);
        if (allocated != NULL) {
            gCreatureFlockModels[arg0].resource = allocated;
            gCreatureFlockModels[arg0].upVertices = allocated->upVertices;
            gCreatureFlockModels[arg0].downVertices = allocated->downVertices;
            gCreatureFlockModels[arg0].displayList = allocated->displayList;
            gCreatureFlockSetupLists[arg0] = (s32)allocated->setupDisplayList;
            display_list_load_textures(gCreatureFlockSetupLists[arg0], 0, 1, 0x3E, &gCreatureFlockModels[arg0].textureList);
            gCreatureFlockModelStates[arg0] = 1;
        }
    }
}

typedef struct Game1B0740Command {
    u32 w0;
    u32 w1;
} Game1B0740Command;

Game1B0740Command *creature_flock_draw_setup(Game1B0740Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 index = -1;
    s32 i;

    for (i = 0; i < 11; i++) {
        if (arg1 == D_800A72D0[i]) {
            index = i;
            break;
        }
    }
    if (index != -1 && gCreatureFlockSetupLists[index] != 0) {
        { Game1B0740Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = gCreatureFlockSetupLists[index]; }
    }
    return arg0;
}
void memory_free(s32);

void creature_flock_release_model(s32 arg0) {
    if (gCreatureFlockModels[arg0].textureList != NULL) {
        display_list_release_textures(gCreatureFlockModels[arg0].textureList);
        gCreatureFlockModels[arg0].textureList = NULL;
    }
    if (arg0 == 8) {
        if (D_800DDF71 != -2) {
            return;
        }
        goto free_slot;
    }
    if ((arg0 == 9) && (D_800DDF70 == -2)) {
        if (D_800DDF20 != 0) {
            memory_free((s32)D_800DDF20);
            D_800DDF20 = 0;
            D_800DDF98 = 0;
        }
    }
free_slot:
    if (gCreatureFlockModels[arg0].resource != NULL) {
        memory_free((s32)gCreatureFlockModels[arg0].resource);
        gCreatureFlockModels[arg0].resource = NULL;
        gCreatureFlockSetupLists[arg0] = 0;
    }
}
void func_15165C80(f32 *, Vtx *, f32, f32 *, f32, f32, u8 *, u8);
void func_1517725C(u8);
void func_15179DB0(u8);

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
        if (D_800DDF60[i] > 0) {
            value = D_800DDF60[i] - gFrameTicks;
            if (value < 0) {
                value = 0;
            }
            D_800DDF60[i] = value;
        }
    }
    for (i = 0; i < 7; i++) {
        if (gCreatureFlockModelStates[i] == 1) {
            preset = &D_8008D0B0[i];
            func_15165C80(&preset->unk_18, gCreatureFlockModels[i].downVertices, preset->radius, &preset->unk_24,
                          preset->amplitude, preset->minAngle, D_8008D3C0[i], D_800A72E8[i]);
        }
    }
    for (i = 2; i < 5; i++) {
        if (gCreatureFlockModelStates[i] == 1) {
            preset = &D_8008D318[i - 2];
            func_15165C80(&preset->unk_18, gCreatureFlockModels[i].upVertices, preset->radius, &preset->unk_24,
                          preset->amplitude, preset->minAngle, D_8008D3C0[i], D_800A72E8[i]);
        }
    }
    if (gCreatureFlockModelStates[7] == 1) {
        func_1517725C(7);
    }
    for (i = 0; i < 2; i++) {
        if (gCreatureFlockModelStates[i + 8] == 1) {
            func_15179DB0(i + 8);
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
s32 func_15184118(Actor *arg0) {
    ActorExtension *extension;

    extension = arg0->extension;
    if ((extension != 0) && (extension->unk57 != 0)) {
        return 1;
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x8008D0B0-0x8008D3DC plus end-of-object padding to 0x8008D3E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * game_1A20A0 and game_1A7260 also read D_8008D0B0.
 */

FlyerPreset D_8008D0B0[11] = {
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
FlyerPreset D_8008D318[3] = {
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 0.5f, 75.0f, 40.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 0.4f, 75.0f, 40.0f, 49.0f, 0.0f },
    { 2, 1, 10, 10, 40.0f, 40.0f, 5.0f, 8.0f, 4.0f, 0.0f,
      0.0f, 0.0f, 0.3f, 75.0f, 40.0f, 49.0f, 0.0f },
};
u8 *D_8008D3C0[] = {
    (u8 *)D_800A72DC, (u8 *)D_800A72DC, (u8 *)D_800A72E0, (u8 *)D_800A72E0,
    (u8 *)D_800A72E0, (u8 *)D_800A72E0, (u8 *)D_800A72E4,
};

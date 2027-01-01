#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/shared_models.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

s32 *asset_load_relocated(u32 *, s32, s32, s32, ...);
void display_list_load_textures(s32, s32, s32, s32, void *);
void display_list_relocate(s32, s32 *);

s32 shared_model_load(s32 arg0) {
    s32 *object;

    if (gSharedModelUsers[arg0] == 0) {
        object = asset_load_relocated(0, 0, 0, 2, 9, arg0);
        if (object == 0) {
            return 0;
        }
        display_list_load_textures(*object, 0, 1, 0x3E, &gSharedModelTextures[arg0]);
        display_list_relocate(*object, object);
        gSharedModels[arg0] = object;
    } else {
        object = gSharedModels[arg0];
    }
    if (gSharedModelUsers[arg0] != 0xFF) {
        gSharedModelUsers[arg0]++;
    }
    return *object;
}
void memory_set_tag(s32, s32); /* extern */

void shared_model_release(s32 arg0) {
    if (arg0 != 0x1E4) {
        if (gSharedModelUsers[arg0] != 0) {
            gSharedModelUsers[arg0] -= 1;
            if (gSharedModelUsers[arg0] == 0) {
                display_list_release_textures(*(struct TextureIdList **)((u8 *)&gSharedModelTextures + arg0 * 4));
                memory_set_tag(*(s32 *)((u8 *)&gSharedModels + arg0 * 4), 4);
            }
        }
    }
}

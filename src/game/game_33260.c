#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_33260.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_330E0_33460.md
 */

typedef struct Game33260Object {
    u8 pad0[0x84];
    s32 flags;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[0x210];
    f32 targetHeight;
    f32 defaultHeight;
    u8 pad350[0x24];
    f32 targetDistance;
    u8 pad378[0x3C4];
    s16 field_73C;
} Game33260Object;

void level_wmp_arena_camera_init(Game33260Object *arg0) {
    camera_save_mode(arg0, 8, 0, arg0->angleOffsetPreset, CAMERA_SLOT_TRANSPORT);
    arg0->field_73C = 0;
    arg0->flags |= 0x01000000;
    arg0->flags &= ~4;
    arg0->targetHeight = 500.0f;
    arg0->defaultHeight = 500.0f;
    arg0->targetDistance = 800.0f;
}

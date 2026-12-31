#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_tunnels.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct Game10E240Camera {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x54];
    u32 flags;
    u8 pad88[0x108];
    f32 distance;
    u8 pad194[0x20];
    s16 state;
    u8 pad1B6[0x2A];
    s16 transition;
    u8 pad1E2[0x5C];
    u8 kind;
    u8 pad23F[0x109];
    f32 range, previousRange;
    u8 pad350[0x24];
    f32 height;
    u8 pad378[0x350];
    s32 timer;
} Game10E240Camera;

s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
void camera_apply_distance_preset(void *);

void level_w2_tunnels_camera_update(void *arg0) {
    Game10E240Camera *camera = arg0;

    if (camera->kind == 9) {
        if (gLevel == LEVEL_W2_FLAMETUNNEL) {
            event_script_command(0, 0x4044, 1);
        }
        if (camera->mode != 0x100 && camera->timer == 0) {
            if (camera_save_mode(camera, 8, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
                camera->flags |= 0x300000;
                camera->flags &= ~4U;
                camera->state = 1;
                camera->transition = 3;
                camera_apply_distance_preset(camera);
            }
            camera->range = 125.0f;
            camera->previousRange = 125.0f;
            camera->height = 220.0f;
            camera->distance = 30.0f;
        } else {
            camera->distance = 0.0f;
        }
    } else {
        if (camera->mode == 8 && camera->timer == 0 &&
            camera_restore_mode(camera, CAMERA_SLOT_NORMAL) != 0) {
            camera->previousRange = 110.0f;
            camera->range = 110.0f;
            camera->height = 300.0f;
        }
        if (gLevel == LEVEL_W2_FLAMETUNNEL) {
            event_script_command(0, 0x4044, 0);
        }
    }
    if (gLevel == LEVEL_W2_LAB) {
        camera->flags &= 0x7FFFFFFF;
    } else if (gLevel == LEVEL_W2_FLAMETUNNEL) {
        if (event_script_query(1, 0x4042, 6, 0x9000) != 0) {
            camera->flags &= 0x7FFFFFFF;
        } else {
            camera->flags |= 0x80000000;
        }
        if (event_script_query(1, 0x4044, 6, 0x2000) != 0) {
            camera->flags |= 0x20001010;
            camera->flags &= ~8U;
        } else {
            camera->flags &= 0xDFFFEFEF;
            camera->flags |= 8;
        }
    }
    if (gLevel == LEVEL_W2_LIFTTUNNEL) {
        if (event_script_query(1, 0x406E, 6, 0x9000) != 0) {
            camera->flags |= 0x200;
        } else {
            camera->flags &= ~0x200U;
        }
        if (event_script_query(1, 0x406F, 6, 0x9000) != 0) {
            camera->flags |= 0x80000000;
        } else {
            camera->flags &= 0x7FFFFFFF;
        }
    }
}

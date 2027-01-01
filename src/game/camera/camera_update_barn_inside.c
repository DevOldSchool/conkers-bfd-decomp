#include "types.h"
#include "game_functions.h"
#include "task_ids.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_barn_inside.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct {
    u8 pad0[0x65];
    u8 camera;
} ScriptCameraOwner;

typedef struct {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x54];
    s32 flags;
    u8 pad88[0xAC];
    s32 field134;
    u8 pad138[0x58];
    f32 angle;
    u8 pad194[0x20];
    s16 state;
    u8 pad1B6[0x86];
    s8 locked;
    u8 camera;
    u8 pad23E[0x10A];
    f32 heightA;
    f32 heightB;
    u8 pad350[0x1C];
    u16 *settings;
    u8 pad370[0x4];
    f32 scale;
    u8 pad378[0x58];
    ScriptCameraOwner *owner;
    u8 pad3D4[0x21C];
    s32 scriptFlags;
    u8 pad5F4[0x80];
    f32 field674;
} ScriptCameraActor;

s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
void camera_apply_distance_preset(void *);
void camera_enter_aim(void *, s32);

void level_w1_barn_inside_camera_update(ScriptCameraActor *view) {
    s32 carriedActor;
    s32 parentSpawn;
    s32 i;
    /* The unit's .data word at 0x80088710 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s32 sBarnCameraSelection = 999;

    if (event_script_query(0, 0x5000 | TASK_POKE_THE_STACKS, 0x1A) == 0) {
        if (camera_save_mode(view, view->mode, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
            view->flags |= 0x20000;
            view->flags &= ~4;
            view->state = 3;
            camera_apply_distance_preset(view);
            view->locked = 1;
        }
        view->scale = 650.0f;
        view->heightA = 450.0f;
        view->heightB = 450.0f;
    } else {
        event_script_command(0, 0x4000, 0);
        if (view->mode == 1 && camera_restore_mode(view, CAMERA_SLOT_NORMAL) != 0) {
            view->state = 2;
            camera_apply_distance_preset(view);
        }
        if (event_script_query(1, 0x4024, 6, 0x2000) != 0) {
            sBarnCameraSelection = 0x9003;
        } else if (event_script_query(1, 0x4025, 6, 0x2000) != 0) {
            sBarnCameraSelection = 0x9009;
        } else if (event_script_query(1, 0x4026, 6, 0x2000) != 0) {
            sBarnCameraSelection = 0x900A;
        } else if (event_script_query(1, 0x4027, 6, 0x2000) != 0) {
            sBarnCameraSelection = 0x900B;
        }
        if (sBarnCameraSelection != 999) {
            event_script_command(5, 0x4000, 4, 2, 0, sBarnCameraSelection & 0xFFF, 0, 0);
        }
        for (i = 0; i < 3; i++) {
            if (event_script_query(1, i + 0x400C, 6, 0x2000) != 0 || event_script_query(1, 0x4014, 6, 0x2000) != 0) {
                event_script_command(1, 0x2000, 0x3B, 2);
            }
        }
        if (event_script_query(1, 0x4000, 6, 0x2000) != 0) {
            event_script_command(2, 0x9000, 6, 1, 0x80000);
            event_script_command(1, 0x9000, 0x10, 0x55);
        } else {
            event_script_command(2, 0x9000, 6, 0, 0x80000);
            event_script_command(1, 0x9000, 0x10, 0);
        }
    }
    carriedActor = event_script_query(0, event_script_query(0, 0x200A, 0xB7) | 0x2000, 0xBC);
    parentSpawn = event_script_query(0, 0x2000, 0xBB);
    if (carriedActor != 0 && parentSpawn != -1) {
        view->scriptFlags |= 0x100;
    } else {
        view->scriptFlags &= ~0x100;
    }
    if (carriedActor != 0 && parentSpawn != -1) {
        if (camera_save_mode(view, view->mode, 0, 0, CAMERA_SLOT_TRANSPORT) != 0) {
            view->flags |= 0x100002;
            view->field674 = 0.0f;
            camera_enter_aim(view, view->owner->camera - 1);
            view->field134 = 0;
        }
        view->scale = 650.0f;
        view->heightB = 450.0f;
        view->heightA = 450.0f;
        if (*view->settings & 4) {
            view->angle = 0.0f;
        } else {
            view->angle = 135.0f;
        }
    } else if (camera_restore_mode(view, CAMERA_SLOT_TRANSPORT) != 0) {
        camera_enter_aim(view, view->camera);
        view->field674 = 0.0f;
        view->angle = 0.0f;
    }
}

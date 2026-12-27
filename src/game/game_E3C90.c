#include "types.h"
#include "game_functions.h"
#include "task_ids.h"

/*
 * Reviewed source unit: src/game/game_E3C90.c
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

void level_w1_barn_inside_camera_update(ScriptCameraActor *arg0) {
    s32 found;
    s32 state;
    s32 i;
    /* The unit's .data word at 0x80088710 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s32 D_80088710 = 999;

    if (event_script_query(0, 0x5000 | TASK_POKE_THE_STACKS, 0x1A) == 0) {
        if (camera_save_mode(arg0, arg0->mode, 0, 0, CAMERA_SLOT_NORMAL) != 0) {
            arg0->flags |= 0x20000;
            arg0->flags &= ~4;
            arg0->state = 3;
            camera_apply_distance_preset(arg0);
            arg0->locked = 1;
        }
        arg0->scale = 650.0f;
        arg0->heightA = 450.0f;
        arg0->heightB = 450.0f;
    } else {
        event_script_command(0, 0x4000, 0);
        if (arg0->mode == 1 && camera_restore_mode(arg0, CAMERA_SLOT_NORMAL) != 0) {
            arg0->state = 2;
            camera_apply_distance_preset(arg0);
        }
        if (event_script_query(1, 0x4024, 6, 0x2000) != 0) {
            D_80088710 = 0x9003;
        } else if (event_script_query(1, 0x4025, 6, 0x2000) != 0) {
            D_80088710 = 0x9009;
        } else if (event_script_query(1, 0x4026, 6, 0x2000) != 0) {
            D_80088710 = 0x900A;
        } else if (event_script_query(1, 0x4027, 6, 0x2000) != 0) {
            D_80088710 = 0x900B;
        }
        if (D_80088710 != 999) {
            event_script_command(5, 0x4000, 4, 2, 0, D_80088710 & 0xFFF, 0, 0);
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
    found = event_script_query(0, event_script_query(0, 0x200A, 0xB7) | 0x2000, 0xBC);
    state = event_script_query(0, 0x2000, 0xBB);
    if (found != 0 && state != -1) {
        arg0->scriptFlags |= 0x100;
    } else {
        arg0->scriptFlags &= ~0x100;
    }
    if (found != 0 && state != -1) {
        if (camera_save_mode(arg0, arg0->mode, 0, 0, CAMERA_SLOT_TRANSPORT) != 0) {
            arg0->flags |= 0x100002;
            arg0->field674 = 0.0f;
            camera_enter_aim(arg0, arg0->owner->camera - 1);
            arg0->field134 = 0;
        }
        arg0->scale = 650.0f;
        arg0->heightB = 450.0f;
        arg0->heightA = 450.0f;
        if (*arg0->settings & 4) {
            arg0->angle = 0.0f;
        } else {
            arg0->angle = 135.0f;
        }
    } else if (camera_restore_mode(arg0, CAMERA_SLOT_TRANSPORT) != 0) {
        camera_enter_aim(arg0, arg0->camera);
        arg0->field674 = 0.0f;
        arg0->angle = 0.0f;
    }
}

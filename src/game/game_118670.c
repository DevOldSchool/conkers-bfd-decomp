#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_118670.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct GameEB1C0Actor {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x54];
    u32 flags;
    u8 pad88[0xAC];
    s32 target;
    u8 pad138[0x58];
    f32 angle;
    u8 pad194[0xA9];
    u8 event;
    u8 pad23E[0x10A];
    f32 range1;
    f32 range2;
    u8 pad350[0x24];
    f32 scale;
    u8 pad378[0x58];
    u8 *selection;
    u8 pad3D4[0x21C];
    u32 state_flags;
    u8 pad5F4[0x80];
    f32 speed;
    u8 pad678[0x50];
    s32 pending;
} GameEB1C0Actor;

/* Raw helpers walk arg0 additional words after the three fixed arguments. */
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
void camera_enter_aim(void *, s32);

void level_w2_tank_factory_camera_update(GameEB1C0Actor *arg0) {
    s32 enabled;
    s32 other;

    enabled = event_script_query(0, event_script_query(0, 0x2006, 0xB7) | 0x2000, 0xBC);
    other = event_script_query(0, 0x2000, 0xBB);
    if (enabled != 0 && other != 0) {
        event_script_command(0, 0x405D, 1);
        event_script_command(0, 0x405E, 1);
        event_script_command(0, 0x405F, 1);
        event_script_command(0, 0x4060, 1);
        event_script_command(0, 0x4061, 1);
        if (arg0->mode != 0x100 && arg0->pending == 0) {
            if (camera_save_mode(arg0, 8, 0, 0, CAMERA_SLOT_TRANSPORT)) {
                arg0->flags |= 0x01100004;
                arg0->flags &= ~2;
                arg0->speed = 0.0f;
                camera_enter_aim(arg0, arg0->selection[0x65] - 1);
                arg0->state_flags |= 0x10;
            }
            arg0->scale = 550.0f;
            arg0->target = 0;
            arg0->range1 = 320.0f;
            arg0->range2 = 320.0f;
            arg0->angle = 180.0f;
            D_80088A90 = 1;
            event_script_command(0, 0x405C, 0);
        }
    } else {
        if (camera_restore_mode(arg0, CAMERA_SLOT_TRANSPORT)) {
            arg0->angle = 0.0f;
            camera_enter_aim(arg0, arg0->event);
            arg0->state_flags &= ~0x10;
            arg0->speed = 0.0f;
            D_80088A90 = 0;
        }
        event_script_command(0, 0x405C, 1);
        event_script_command(0, 0x405D, 0);
        event_script_command(0, 0x405E, 0);
        event_script_command(0, 0x405F, 0);
        event_script_command(0, 0x4060, 0);
        event_script_command(0, 0x4061, 0);
        if (event_script_query(1, 0x4040, 6, 0x9000)) {
            arg0->flags |= 0x80;
            return;
        }
        arg0->flags &= ~0x80;
    }
}

/*
 * This unit's complete .data section, 0x80088A90-0x80088A94 plus end-of-object padding to 0x80088AA0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088A90 = 0;

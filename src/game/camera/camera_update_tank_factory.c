#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_tank_factory.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct TankFactoryCameraView {
    u8 unk_0[0x2C];
    s32 mode;
    u8 unk_30[0x54];
    u32 flags;
    u8 unk_88[0xAC];
    s32 target;
    u8 unk_138[0x58];
    f32 angle;
    u8 unk_194[0xA9];
    u8 event;
    u8 unk_23E[0x10A];
    f32 range1;
    f32 range2;
    u8 unk_350[0x24];
    f32 scale;
    u8 unk_378[0x58];
    u8 *selection;
    u8 unk_3D4[0x21C];
    u32 state_flags;
    u8 unk_5F4[0x80];
    f32 speed;
    u8 unk_678[0x50];
    s32 pending;
} TankFactoryCameraView;

/* Raw helpers walk arg0 additional words after the three fixed arguments. */
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);
void camera_enter_aim(void *, s32);

void level_w2_tank_factory_camera_update(TankFactoryCameraView *view) {
    s32 carriedActor;
    s32 parentSpawn;

    carriedActor = event_script_query(0, event_script_query(0, 0x2006, 0xB7) | 0x2000, 0xBC);
    parentSpawn = event_script_query(0, 0x2000, 0xBB);
    if (carriedActor != 0 && parentSpawn != 0) {
        event_script_command(0, 0x405D, 1);
        event_script_command(0, 0x405E, 1);
        event_script_command(0, 0x405F, 1);
        event_script_command(0, 0x4060, 1);
        event_script_command(0, 0x4061, 1);
        if (view->mode != 0x100 && view->pending == 0) {
            if (camera_save_mode(view, 8, 0, 0, CAMERA_SLOT_TRANSPORT)) {
                view->flags |= 0x01100004;
                view->flags &= ~2;
                view->speed = 0.0f;
                camera_enter_aim(view, view->selection[0x65] - 1);
                view->state_flags |= 0x10;
            }
            view->scale = 550.0f;
            view->target = 0;
            view->range1 = 320.0f;
            view->range2 = 320.0f;
            view->angle = 180.0f;
            gTankFactoryTransportCameraActive = 1;
            event_script_command(0, 0x405C, 0);
        }
    } else {
        if (camera_restore_mode(view, CAMERA_SLOT_TRANSPORT)) {
            view->angle = 0.0f;
            camera_enter_aim(view, view->event);
            view->state_flags &= ~0x10;
            view->speed = 0.0f;
            gTankFactoryTransportCameraActive = 0;
        }
        event_script_command(0, 0x405C, 1);
        event_script_command(0, 0x405D, 0);
        event_script_command(0, 0x405E, 0);
        event_script_command(0, 0x405F, 0);
        event_script_command(0, 0x4060, 0);
        event_script_command(0, 0x4061, 0);
        if (event_script_query(1, 0x4040, 6, 0x9000)) {
            view->flags |= 0x80;
            return;
        }
        view->flags &= ~0x80;
    }
}

/*
 * This unit's complete .data section, 0x80088A90-0x80088A94 plus end-of-object padding to 0x80088AA0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gTankFactoryTransportCameraActive = 0;

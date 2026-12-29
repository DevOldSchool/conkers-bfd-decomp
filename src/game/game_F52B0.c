#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_F52B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct {
    u8 pad00[0x14];
    f32 x, y, z;
    u8 pad20[0x45];
    u8 active;
} GameF52B0Actor;
typedef struct {
    u8 pad00[0x2C]; s32 mode;
    u8 pad30[0x54]; s32 flags;
    u8 pad88[0xAC]; s32 player;
    u8 pad138[0x58]; f32 distance;
    u8 pad194[0x20]; s16 state;
    u8 pad1B6[0x192]; f32 rangeA, rangeB;
    u8 pad350[0x1C]; u16 *buttons;
    u8 pad370[4]; f32 height;
    u8 pad378[0x58]; GameF52B0Actor *actor;
    u8 *stateData;
    u8 pad3D8[0x218]; s32 flags5F0;
    u8 pad5F4[0x7C]; f32 current, target;
    u8 pad678[0x50]; s32 locked;
    u8 pad6CC[0x70]; s16 state73C;
} GameF52B0Camera;
void camera_enter_aim(void *, s32);
void camera_apply_distance_preset(void *);
void *actor_find_by_id(u8);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);

void level_w1_dino_arena_camera_update(GameF52B0Camera *arg0) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    f32 temp_fv0_2;
    f32 var_fv1;
    GameF52B0Actor *temp_v0;

    sp34 = event_script_query(0, event_script_query(0, 0x2010, 0xB7) | 0x2000, 0xBC);
    sp30 = event_script_query(0, 0x2000, 0xBB);
    sp2C = event_script_query(0, event_script_query(0, 0x2010, 0xB7) | 0x2000, 0xBB);
    if (event_script_query(0, 0x5000 | TASK_DINING_DINO, 0x1A) == 0) {
        if ((sp30 != -1) && (sp34 == 0)) {
            if (camera_save_mode(arg0, arg0->mode, 0, arg0->player, CAMERA_SLOT_TRANSPORT) != 0) {
                arg0->flags = (s32) (arg0->flags | 0x01000000);
                camera_enter_aim(arg0, gFirstActorParentIndexPlusOne - 1);
                arg0->target = 0.0f;
            }
        } else {
            if ((sp30 != -1) && (sp34 != 0)) {
                camera_restore_mode(arg0, CAMERA_SLOT_ZONES);
                if (camera_save_mode(arg0, 8, 0, arg0->player, CAMERA_SLOT_TRANSPORT) != 0) {
                    camera_enter_aim(arg0, gFirstActorParentIndexPlusOne - 1);
                    arg0->flags = (s32) (arg0->flags & ~4);
                    arg0->target = 0.0f;
                    camera_update_relative_yaw(arg0);
                }
                arg0->flags5F0 = (s32) (arg0->flags5F0 | 0x200);
                arg0->rangeA = 500.0f;
                arg0->rangeB = 500.0f;
                arg0->height = 800.0f;
                return;
            }
            if (camera_restore_mode(arg0, CAMERA_SLOT_TRANSPORT) != 0) {
                camera_enter_aim(arg0, 0);
                arg0->flags = (s32) (arg0->flags & 0xFEFFFFFF);
                arg0->stateData[0x198] = 0;
                arg0->state73C = 0;
                if (arg0->locked == 0) {
                    arg0->target = 0.0f;
                }
            }
            arg0->flags5F0 = (s32) (arg0->flags5F0 & ~0x200);
        }
    } else {
        if (event_script_query(0, 0x5000 | TASK_UGGA_BOSS, 0x1A) == 0) {
            f32 temp_fv0;
            if (*arg0->buttons & 4) {
                arg0->distance = 20.0f;
            }
            if (event_script_query(0, 0x2000, 0x93) == 0) {
                arg0->distance = 0.0f;
                return;
            }
            event_script_command(1, 0x9000, 0x17, event_script_query(1, event_script_query(0, 0x2011, 0xB7) | 0x2000, 0x9C, 0x2000));
            temp_fv0 = ((f32) event_script_query(1, event_script_query(0, 0x2011, 0xB7) | 0x2000, 0x9A, 0x2000) - 300.0f) / 900.0f;
            var_fv1 = (temp_fv0 < 0.0f) ? 0.0f : ((temp_fv0 > 1.0f) ? 1.0f : temp_fv0);
            if (sp34 == 0) {
                arg0->rangeB = 200.0f;
                arg0->rangeA = 200.0f;
                arg0->distance = 100.0f;
            } else {
                arg0->distance = (f32) ((103.0f * var_fv1) + 287.0f);
                temp_fv0_2 = 231.0f * var_fv1;
                arg0->height = (f32) ((224.0f * var_fv1) + 750.0f);
                arg0->rangeB = temp_fv0_2;
                arg0->rangeA = temp_fv0_2;
            }
            event_script_command(2, 0x9000, 6, 1, 0x20000);
            event_script_command(2, 0x9000, 6, 0, 4);
            if (sp2C != -1) {
                arg0->current = 0.0f;
            }
            D_80088800 = 0;
            if (arg0->flags5F0 & 4) {
                temp_v0 = actor_find_by_id(0x10);
                if (temp_v0 != 0) {
                    if (arg0->actor->active != 0) {
                        arg0->actor->x = (f32) temp_v0->x;
                        arg0->actor->y = (f32) temp_v0->y;
                        arg0->actor->z = (f32) temp_v0->z;
                    }
                }
            }
            if (camera_restore_mode(arg0, CAMERA_SLOT_TRANSPORT) != 0) {
                arg0->flags5F0 = (s32) (arg0->flags5F0 & ~0x200);
                camera_enter_aim(arg0, 0);
                arg0->flags = (s32) (arg0->flags & 0xFEFFFFFF);
                arg0->stateData[0x198] = 0;
                arg0->state73C = 0;
                if (arg0->locked == 0) {
                    arg0->target = 0.0f;
                }
            }
        } else if ((camera_restore_mode(arg0, CAMERA_SLOT_TRANSPORT) != 0) || (D_80088800 == 0)) {
            arg0->flags = (s32) (arg0->flags | 4);
            D_80088800 = 1;
            camera_enter_aim(arg0, 0);
            arg0->stateData[0x198] = 0;
            arg0->state73C = 0;
            arg0->state = 3;
            camera_apply_distance_preset(arg0);
            arg0->distance = 0.0f;
            if (arg0->locked == 0) {
                arg0->target = 0.0f;
            }
        }
        if (*arg0->buttons & 4) {
            arg0->distance = 0.0f;
        }
    }
}

/*
 * This unit's complete .data section, 0x80088800-0x80088804 plus end-of-object padding to 0x80088810.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088800 = 0;

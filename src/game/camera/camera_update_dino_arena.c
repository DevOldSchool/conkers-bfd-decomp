#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_dino_arena.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct {
    u8 unk_0[0x14];
    f32 x, y, z;
    u8 unk_20[0x45];
    u8 active;
} DinoArenaCameraActor;
typedef struct {
    u8 unk_0[0x2C]; s32 mode;
    u8 unk_30[0x54]; s32 flags;
    u8 unk_88[0xAC]; s32 player;
    u8 unk_138[0x58]; f32 distance;
    u8 unk_194[0x20]; s16 state;
    u8 unk_1B6[0x192]; f32 rangeA, rangeB;
    u8 unk_350[0x1C]; u16 *buttons;
    u8 unk_370[4]; f32 height;
    u8 unk_378[0x58]; DinoArenaCameraActor *actor;
    u8 *stateData;
    u8 unk_3D8[0x218]; s32 flags5F0;
    u8 unk_5F4[0x7C]; f32 current, target;
    u8 unk_678[0x50]; s32 locked;
    u8 unk_6CC[0x70]; s16 state73C;
} DinoArenaCamera;
void camera_enter_aim(void *, s32);
void camera_apply_distance_preset(void *);
void *actor_find_by_id(u8);
s32 event_script_query(s32, s32, s32, ...);
s32 event_script_command(s32, s32, s32, ...);

void level_w1_dino_arena_camera_update(DinoArenaCamera *view) {
    s32 carriedActor;
    s32 parentSpawn;
    s32 otherParentSpawn;
    f32 range;
    f32 blend;
    DinoArenaCameraActor *targetActor;

    carriedActor = event_script_query(0, event_script_query(0, 0x2010, 0xB7) | 0x2000, 0xBC);
    parentSpawn = event_script_query(0, 0x2000, 0xBB);
    otherParentSpawn = event_script_query(0, event_script_query(0, 0x2010, 0xB7) | 0x2000, 0xBB);
    if (event_script_query(0, 0x5000 | TASK_DINING_DINO, 0x1A) == 0) {
        if ((parentSpawn != -1) && (carriedActor == 0)) {
            if (camera_save_mode(view, view->mode, 0, view->player, CAMERA_SLOT_TRANSPORT) != 0) {
                view->flags = (s32) (view->flags | 0x01000000);
                camera_enter_aim(view, gFirstActorParentIndexPlusOne - 1);
                view->target = 0.0f;
            }
        } else {
            if ((parentSpawn != -1) && (carriedActor != 0)) {
                camera_restore_mode(view, CAMERA_SLOT_ZONES);
                if (camera_save_mode(view, 8, 0, view->player, CAMERA_SLOT_TRANSPORT) != 0) {
                    camera_enter_aim(view, gFirstActorParentIndexPlusOne - 1);
                    view->flags = (s32) (view->flags & ~4);
                    view->target = 0.0f;
                    camera_update_relative_yaw(view);
                }
                view->flags5F0 = (s32) (view->flags5F0 | 0x200);
                view->rangeA = 500.0f;
                view->rangeB = 500.0f;
                view->height = 800.0f;
                return;
            }
            if (camera_restore_mode(view, CAMERA_SLOT_TRANSPORT) != 0) {
                camera_enter_aim(view, 0);
                view->flags = (s32) (view->flags & 0xFEFFFFFF);
                view->stateData[0x198] = 0;
                view->state73C = 0;
                if (view->locked == 0) {
                    view->target = 0.0f;
                }
            }
            view->flags5F0 = (s32) (view->flags5F0 & ~0x200);
        }
    } else {
        if (event_script_query(0, 0x5000 | TASK_UGGA_BOSS, 0x1A) == 0) {
            f32 fraction;
            if (*view->buttons & 4) {
                view->distance = 20.0f;
            }
            if (event_script_query(0, 0x2000, 0x93) == 0) {
                view->distance = 0.0f;
                return;
            }
            event_script_command(1, 0x9000, 0x17, event_script_query(1, event_script_query(0, 0x2011, 0xB7) | 0x2000, 0x9C, 0x2000));
            fraction = ((f32) event_script_query(1, event_script_query(0, 0x2011, 0xB7) | 0x2000, 0x9A, 0x2000) -
                        300.0f) / 900.0f;
            blend = (fraction < 0.0f) ? 0.0f : ((fraction > 1.0f) ? 1.0f : fraction);
            if (carriedActor == 0) {
                view->rangeB = 200.0f;
                view->rangeA = 200.0f;
                view->distance = 100.0f;
            } else {
                view->distance = (f32) ((103.0f * blend) + 287.0f);
                range = 231.0f * blend;
                view->height = (f32) ((224.0f * blend) + 750.0f);
                view->rangeB = range;
                view->rangeA = range;
            }
            event_script_command(2, 0x9000, 6, 1, 0x20000);
            event_script_command(2, 0x9000, 6, 0, 4);
            if (otherParentSpawn != -1) {
                view->current = 0.0f;
            }
            gDinoArenaCameraRestored = 0;
            if (view->flags5F0 & 4) {
                targetActor = actor_find_by_id(0x10);
                if (targetActor != 0) {
                    if (view->actor->active != 0) {
                        view->actor->x = (f32) targetActor->x;
                        view->actor->y = (f32) targetActor->y;
                        view->actor->z = (f32) targetActor->z;
                    }
                }
            }
            if (camera_restore_mode(view, CAMERA_SLOT_TRANSPORT) != 0) {
                view->flags5F0 = (s32) (view->flags5F0 & ~0x200);
                camera_enter_aim(view, 0);
                view->flags = (s32) (view->flags & 0xFEFFFFFF);
                view->stateData[0x198] = 0;
                view->state73C = 0;
                if (view->locked == 0) {
                    view->target = 0.0f;
                }
            }
        } else if ((camera_restore_mode(view, CAMERA_SLOT_TRANSPORT) != 0) || (gDinoArenaCameraRestored == 0)) {
            view->flags = (s32) (view->flags | 4);
            gDinoArenaCameraRestored = 1;
            camera_enter_aim(view, 0);
            view->stateData[0x198] = 0;
            view->state73C = 0;
            view->state = 3;
            camera_apply_distance_preset(view);
            view->distance = 0.0f;
            if (view->locked == 0) {
                view->target = 0.0f;
            }
        }
        if (*view->buttons & 4) {
            view->distance = 0.0f;
        }
    }
}

/*
 * This unit's complete .data section, 0x80088800-0x80088804 plus end-of-object padding to 0x80088810.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gDinoArenaCameraRestored = 0;

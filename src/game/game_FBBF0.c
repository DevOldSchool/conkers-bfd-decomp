#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_FBBF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

/* Script key that func_150CE740 gives an actor when a button is pressed, by button, then actor type and gMultiplayer. Then rows by actor type: a script key and two attack settings; the fourth row is not read.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800A0810[8] = { 6, 1, 33, 34, 17, 17, 0, 0 };
const u8 D_800A0818[4][2] = { { 16, 12 }, { 10, 13 }, { 1, 25 }, { 156, 190 } };

typedef struct {
    u8 pad00[0x27]; u8 active27;
    u8 pad28[0x24]; u16 angle;
    u8 pad4E[0x36]; u8 active84;
    u8 pad85[0x9B]; u8 active120;
    u8 pad121[0x89]; s16 count; u8 active1AC;
} GameFBBF0State;

s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_launch_owner(u8 *, f32, f32, s32, s32);
u16 math_heading(f32, f32, s32);

f32 controller_stick_magnitude(void *);                          /* extern */
void actor_burn_touching_players(void *);                        /* extern */

void func_150CE740(Actor *arg0) {
    GameFBBF0State *owner;
    u16 sp42;
    u16 facingAngle;
    u8 var_t0;
    u8 var_a1;
    s16 var_a0;

    var_t0 = 0;
    facingAngle = arg0->facingAngle;
    if (arg0->id == 0x21) {
        var_t0 = 1;
    }
    if ((arg0->carriedActor != 0) || (gMultiplayer != 0)) {
        s8 var_v1;

        var_a1 = 0;
        if (gMultiplayer != 0) {
            if (arg0->extension->computerControlled != 0) {
                player_update_stored_buttons(arg0);
            } else {
                gActorButtonsPressed = gControllerPressed[gDebugActorIndex];
            }
        } else {
            gActorButtonsPressed = D_800BE648[arg0->carriedActor];
        }
        if ((gActorButtonsPressed & 0x8000) && (arg0->disable_jump == 0) && (arg0->heightAboveGround == 0.0f)) {
            var_a1 = 1;
        }
        if ((gActorButtonsPressed & 0x6000) && (arg0->heightAboveGround == 0.0f) && (((var_t0) && (arg0->disable_run != 0xFF)) || (arg0->disable_run == 0))) {
            var_a1 = 2;
        }
        if (var_a1) {
            if (var_t0) {
                var_a1 += 4;
            }
            if (gMultiplayer != 0) {
                var_a1 += 2;
            }
            arg0->disable_run = 0xB4;
            arg0->scriptKey = D_800A0810[var_a1 - 1];
            arg0->scriptCommand = 0;
            if ((arg0->scriptKey == 0x22) && (arg0->unk2E4.w == 0)) {
                arg0->extension->attackCount++;
            }
        }
        arg0->owner = 0;
        if ((arg0->disable_run == 0) && ((gMultiplayer == 0) || (arg0->extension->computerControlled == 0))) {
            if (gMultiplayer != 0) {
                gActorCameraYaw = gCameras[gDebugActorIndex].yaw * 182.04445f;
                sp42 = math_heading(gActorPad->stick_x, gActorPad->stick_y, 0) + gActorCameraYaw;
                arg0->stickSpeed = controller_stick_magnitude(gActorPad);
            } else {
                arg0->stickSpeed = gActors[arg0->owner].stickSpeed * 1.75f;
                sp42 = gActors[arg0->owner].extension->wantedHeading;
            }
            if (arg0->moveMode == 0xD) {
                arg0->stickSpeed = 0.0f;
            }
            if (var_t0) {
                if (arg0->stickSpeed < 5.0f) {
                    sp42 = random_u32();
                    arg0->stickSpeed = (f32)(random_u32() % 60U) + 20.0f;
                }
                arg0->targetAngle = ((random_u32() % 10000U) + sp42) - 0x1388;
                arg0->stickSpeed = (arg0->stickSpeed * 0.5f) + 22.0f;
                if (((((s32)(arg0->moveAngle - arg0->targetAngle) >> 8) - 0x50) & 0xFF) < 0x60) {
                    arg0->scriptCommand = 0;
                    arg0->scriptKey = 0x10;
                }
            } else if (arg0->stickSpeed < 5.0f) {
                arg0->stickSpeed = 0.0f;
                if (arg0->scriptKey != 5) {
                    arg0->targetAngle = arg0->moveAngle;
                }
            } else {
                arg0->targetAngle = sp42;
                if (arg0->moveMode == 1) {
                    var_v1 = 3;
                    if (arg0->xz_velocity < 35.0f) {
                        var_v1 = 4;
                    }
                    arg0->faceTurnStep = var_v1;
                    arg0->moveTurnStep = var_v1;
                    if (((((s32)(arg0->moveAngle - arg0->targetAngle) >> 8) - 0x50) & 0xFF) < 0x60) {
                        if (arg0->xz_velocity > 35.0f) {
                            arg0->scriptKey = 4;
                        } else {
                            arg0->scriptKey = 5;
                        }
                    } else {
                        arg0->scriptKey = 3;
                    }
                    arg0->scriptCommand = 0;
                }
            }
        }
    }
    if ((gMultiplayer == 0) || (gDebugActorIndex >= gPlayerCountWithBots) || (arg0->extension->deathStage == 0)) {
        actor_update_scripted_movement(arg0);
    }
    if ((gActors[0].extension->jumpOnActor != 0) && ((arg0->scriptKey != D_800A0818[0][var_t0]) || (arg0->stunned != 0))) {
        gActors[0].extension->jumpOnActor = 0;
        gActors[0].disable_run = 0;
        gActors[0].counter5 = 0;
        gActors[0].immune = 0;
        arg0->scriptKey = 0x11;
    }
    if (gMultiplayer == 0) {
        if (arg0->scriptKey == D_800A0818[0][var_t0]) {
            actor_catch_owner((u8 *)arg0, 156.0f, D_800A0818[2][var_t0], 4, 0, D_800A0818[1][var_t0], 0xFF, 0, 0, 0);
        } else if ((gActorTouchMask & 1) && (gActors[arg0->owner].parentIndexPlusOne == 0) && (arg0->taskAttributes & 0x400)) {
            arg0->owner = 0;
            actor_launch_owner((u8 *)arg0, 50.0f, 3.0f, D_800A0818[0][var_t0], D_800A0818[2][var_t0]);
        }
    }
    var_a0 = 0;
    if (((var_t0) && (arg0->xz_velocity > 5.0f)) || ((!var_t0) && (arg0->animationId.uh == 0xA))) {
        var_a0 = arg0->moveAngle - arg0->targetAngle;
        if (var_a0 > 0x3000) {
            var_a0 = 0x3000;
        }
        if (var_a0 < -0x3000) {
            var_a0 = -0x3000;
        }
        if ((var_t0) && (arg0->carriedActor == 0)) {
            var_a0 >>= 1;
        }
    }
    arg0->roll += ((var_a0 * 0.005f) - arg0->roll) * 0.15f;
    if (var_t0) {
        arg0->unk2E4.w += ((s16)((facingAngle - arg0->facingAngle) * 4) - (s16)arg0->unk2E4.w) / 8;
        arg0->unk2E8 += (-var_a0 - arg0->unk2E8) / 8;
    }
    if ((gMultiplayer != 0) && (gActorTouchMask != 0)) {
        owner = (GameFBBF0State *)arg0->extension;
        if ((owner != NULL) && (owner->active1AC != 0)) {
            actor_burn_touching_players(arg0);
        }
    }
}

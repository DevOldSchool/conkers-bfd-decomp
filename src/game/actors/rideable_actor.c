#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/actors/rideable_actor.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

/* Action scripts by button, multiplayer flag and actor kind. The second table gives the launch script,
 * catch script and joint for each kind. The fourth row is unused here.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gRideActionScripts[8] = { 6, 1, 33, 34, 17, 17, 0, 0 };
const u8 gRideMountSettings[4][2] = { { 16, 12 }, { 10, 13 }, { 1, 25 }, { 156, 190 } };

typedef struct {
    u8 unk_0[0x27]; u8 jumpOnActor;
    u8 unk_28[0x24]; u16 wantedHeading;
    u8 unk_4E[0x36]; u8 computerControlled;
    u8 unk_85[0x9B]; u8 deathStage;
    u8 unk_121[0x89]; s16 attackCount; u8 onFire;
} RideableExtension;

s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_launch_owner(u8 *, f32, f32, s32, s32);
u16 math_heading(f32, f32, s32);

f32 controller_stick_magnitude(void *);                          /* extern */
void actor_burn_touching_players(void *);                        /* extern */

void actor_update_rideable(Actor *mount) {
    RideableExtension *extension;
    u16 wantedHeading;
    u16 facingAngle;
    u8 variant;
    u8 action;
    s16 turn;

    variant = 0;
    facingAngle = mount->facingAngle;
    if (mount->id == 0x21) {
        variant = 1;
    }
    if ((mount->carriedActor != 0) || (gMultiplayer != 0)) {
        s8 turnStep;

        action = 0;
        if (gMultiplayer != 0) {
            if (mount->extension->computerControlled != 0) {
                player_update_stored_buttons(mount);
            } else {
                gActorButtonsPressed = gControllerPressed[gDebugActorIndex];
            }
        } else {
            gActorButtonsPressed = gRiderButtonsPressed[mount->carriedActor];
        }
        if ((gActorButtonsPressed & 0x8000) && (mount->disable_jump == 0) && (mount->heightAboveGround == 0.0f)) {
            action = 1;
        }
        if ((gActorButtonsPressed & 0x6000) && (mount->heightAboveGround == 0.0f) &&
            (((variant) && (mount->disable_run != 0xFF)) || (mount->disable_run == 0))) {
            action = 2;
        }
        if (action) {
            if (variant) {
                action += 4;
            }
            if (gMultiplayer != 0) {
                action += 2;
            }
            mount->disable_run = 0xB4;
            mount->scriptKey = gRideActionScripts[action - 1];
            mount->scriptCommand = 0;
            if ((mount->scriptKey == 0x22) && (mount->unk2E4.w == 0)) {
                mount->extension->attackCount++;
            }
        }
        mount->owner = 0;
        if ((mount->disable_run == 0) && ((gMultiplayer == 0) || (mount->extension->computerControlled == 0))) {
            if (gMultiplayer != 0) {
                gActorCameraYaw = gCameras[gDebugActorIndex].yaw * 182.04445f;
                wantedHeading = math_heading(gActorPad->stick_x, gActorPad->stick_y, 0) + gActorCameraYaw;
                mount->stickSpeed = controller_stick_magnitude(gActorPad);
            } else {
                mount->stickSpeed = gActors[mount->owner].stickSpeed * 1.75f;
                wantedHeading = gActors[mount->owner].extension->wantedHeading;
            }
            if (mount->moveMode == 0xD) {
                mount->stickSpeed = 0.0f;
            }
            if (variant) {
                if (mount->stickSpeed < 5.0f) {
                    wantedHeading = random_u32();
                    mount->stickSpeed = (f32)(random_u32() % 60U) + 20.0f;
                }
                mount->targetAngle = ((random_u32() % 10000U) + wantedHeading) - 0x1388;
                mount->stickSpeed = (mount->stickSpeed * 0.5f) + 22.0f;
                if (((((s32)(mount->moveAngle - mount->targetAngle) >> 8) - 0x50) & 0xFF) < 0x60) {
                    mount->scriptCommand = 0;
                    mount->scriptKey = 0x10;
                }
            } else if (mount->stickSpeed < 5.0f) {
                mount->stickSpeed = 0.0f;
                if (mount->scriptKey != 5) {
                    mount->targetAngle = mount->moveAngle;
                }
            } else {
                mount->targetAngle = wantedHeading;
                if (mount->moveMode == 1) {
                    turnStep = 3;
                    if (mount->xz_velocity < 35.0f) {
                        turnStep = 4;
                    }
                    mount->faceTurnStep = turnStep;
                    mount->moveTurnStep = turnStep;
                    if (((((s32)(mount->moveAngle - mount->targetAngle) >> 8) - 0x50) & 0xFF) < 0x60) {
                        if (mount->xz_velocity > 35.0f) {
                            mount->scriptKey = 4;
                        } else {
                            mount->scriptKey = 5;
                        }
                    } else {
                        mount->scriptKey = 3;
                    }
                    mount->scriptCommand = 0;
                }
            }
        }
    }
    if ((gMultiplayer == 0) || (gDebugActorIndex >= gPlayerCountWithBots) || (mount->extension->deathStage == 0)) {
        actor_update_scripted_movement(mount);
    }
    if ((gActors[0].extension->jumpOnActor != 0) && ((mount->scriptKey != gRideMountSettings[0][variant]) ||
         (mount->stunned != 0))) {
        gActors[0].extension->jumpOnActor = 0;
        gActors[0].disable_run = 0;
        gActors[0].counter5 = 0;
        gActors[0].immune = 0;
        mount->scriptKey = 0x11;
    }
    if (gMultiplayer == 0) {
        if (mount->scriptKey == gRideMountSettings[0][variant]) {
            actor_catch_owner((u8 *)mount, 156.0f, gRideMountSettings[2][variant], 4, 0,
                              gRideMountSettings[1][variant], 0xFF, 0, 0, 0);
        } else if ((gActorTouchMask & 1) && (gActors[mount->owner].parentIndexPlusOne == 0) &&
                   (mount->taskAttributes & 0x400)) {
            mount->owner = 0;
            actor_launch_owner((u8 *)mount, 50.0f, 3.0f, gRideMountSettings[0][variant],
                               gRideMountSettings[2][variant]);
        }
    }
    turn = 0;
    if (((variant) && (mount->xz_velocity > 5.0f)) || ((!variant) && (mount->animationId.uh == 0xA))) {
        turn = mount->moveAngle - mount->targetAngle;
        if (turn > 0x3000) {
            turn = 0x3000;
        }
        if (turn < -0x3000) {
            turn = -0x3000;
        }
        if ((variant) && (mount->carriedActor == 0)) {
            turn >>= 1;
        }
    }
    mount->roll += ((turn * 0.005f) - mount->roll) * 0.15f;
    if (variant) {
        mount->unk2E4.w += ((s16)((facingAngle - mount->facingAngle) * 4) - (s16)mount->unk2E4.w) / 8;
        mount->unk2E8 += (-turn - mount->unk2E8) / 8;
    }
    if ((gMultiplayer != 0) && (gActorTouchMask != 0)) {
        extension = (RideableExtension *)mount->extension;
        if ((extension != NULL) && (extension->onFire != 0)) {
            actor_burn_touching_players(mount);
        }
    }
}

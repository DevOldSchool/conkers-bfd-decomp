#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_aim_mount.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct AimMountExtension {
    u8 unk_0[0x24];
    s16 gunBeforeReload;
    u8 unk_26[0x16C - 0x26];
    f32 viewYaw;
    f32 viewPitch;
    u8 unk_174[0x197 - 0x174];
    u8 firstPersonView;
    u8 unk_198[3];
    u8 grenadeThrowStage;
    u8 unk_19C[2];
    s16 attackDelay;
} AimMountExtension;

s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_launch_owner(u8 *, f32, f32, s32, s32);
void *actor_find_child(void *, s32);

void actor_update_aim_mount(Actor *owner) {
    s32 readyScript;
    s32 launchScript;
    s32 catchScript;
    s32 joint;
    f32 pitch;
    s32 mask;
    s32 i;
    Actor *other;

    readyScript = 1;
    if (owner->id == 0x23) {
        readyScript = 0xA;
        launchScript = 0xB;
        catchScript = 0xC;
        joint = 1;
    } else {
        launchScript = 2;
        catchScript = 3;
        joint = 3;
    }
    owner->unk2E8 = 0;
    owner->forcedHiddenViews = 0;
    owner->unk2E4.w = owner->unk2E4.w - (owner->unk2E4.w >> 3);
    if (gMultiplayer != 0) {
        owner->drawFlags &= 0xFFDF;
    }
    if (owner->carriedActor != 0) {
        Actor *actor = &gActors[owner->carriedActor - 100];

        if (actor->camera != NULL) {
            owner->forcedHiddenViews = 1 << actor->camera->viewIndex;
        }
        if ((actor->extension != NULL) && (actor->extension->firstPersonView != 0)) {
            owner->facingAngle = (s32)(((AimMountExtension *)actor->extension)->viewYaw * 182.04445f);
            owner->moveAngle = owner->facingAngle;
            pitch = ((AimMountExtension *)actor->extension)->viewPitch;
            if (pitch > 180.0f) {
                pitch -= 360.0f;
            }
            pitch *= 10.0f;
            owner->unk2E4.w = (s32) pitch;
            owner->unk2E8 = 1;
            owner->drawFlags |= 0x20;
        }
    }
    actor_update_scripted_movement(owner);
    if (launchScript == owner->scriptKey) {
        actor_catch_owner(owner, 100.0f, joint, 4, 0, catchScript, 0, 0, 0, 0);
        return;
    }
    if ((readyScript == owner->scriptKey) && (~gPlayersOutMask & gActorTouchMask) &&
         (actor_find_child(owner, 0) == 0)) {
        mask = ~gPlayersOutMask & gActorTouchMask;
        for (i = 0; i < 0x19; i++) {
            while (!((1 << i) & mask) && (i < 0x19)) {
                i++;
            }
            if (i >= 0x19) {
                break;
            }
            other = &gActors[i];
            if ((other->playerIndex != 0xFF) && (other->parentIndexPlusOne == 0)) {
                if ((other->extension->grenadeThrowStage == 0) && (other->extension->firstPersonView == 0) && (other->carriedActor == 0)) {
                    owner->owner = i;
                    actor_launch_owner((u8 *)owner, 44.0f, 3.2f, launchScript, joint);
                    other->extension->gunBeforeReload = 0x258;
                    ((AimMountExtension *)other->extension)->attackDelay = 0;
                    return;
                }
            }
        }
    }
}

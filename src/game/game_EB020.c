#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_EB020.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct GameEB020State {
    u8 pad0[0x24];
    s16 unk24;
    u8 pad26[0x16C - 0x26];
    f32 unk16C;
    f32 unk170;
    u8 pad174[0x197 - 0x174];
    u8 unk197;
    u8 pad198[3];
    u8 unk19B;
    u8 pad19C[2];
    s16 unk19E;
} GameEB020State;

s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_launch_owner(u8 *, f32, f32, s32, s32);
void *actor_find_child(void *, s32);

void func_150BDB70(Actor *owner) {
    s32 var_a1;
    s32 sp58;
    s32 var_t0;
    s32 sp50;
    f32 var_fv0;
    s32 mask;
    s32 i;
    Actor *other;

    var_a1 = 1;
    if (owner->id == 0x23) {
        var_a1 = 0xA;
        sp58 = 0xB;
        var_t0 = 0xC;
        sp50 = 1;
    } else {
        sp58 = 2;
        var_t0 = 3;
        sp50 = 3;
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
            owner->facingAngle = (s32)(((GameEB020State *)actor->extension)->unk16C * 182.04445f);
            owner->moveAngle = owner->facingAngle;
            var_fv0 = ((GameEB020State *)actor->extension)->unk170;
            if (var_fv0 > 180.0f) {
                var_fv0 -= 360.0f;
            }
            var_fv0 *= 10.0f;
            owner->unk2E4.w = (s32) var_fv0;
            owner->unk2E8 = 1;
            owner->drawFlags |= 0x20;
        }
    }
    actor_update_scripted_movement(owner);
    if (sp58 == owner->scriptKey) {
        actor_catch_owner(owner, 100.0f, sp50, 4, 0, var_t0, 0, 0, 0, 0);
        return;
    }
    if ((var_a1 == owner->scriptKey) && (~gPlayersOutMask & gActorTouchMask) && (actor_find_child(owner, 0) == 0)) {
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
                    actor_launch_owner((u8 *)owner, 44.0f, 3.2f, sp58, sp50);
                    other->extension->gunBeforeReload = 0x258;
                    ((GameEB020State *)other->extension)->unk19E = 0;
                    return;
                }
            }
        }
    }
}

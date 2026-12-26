#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_179400.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void func_1514BF50(BeamEffect *arg0) {
    arg0->unk_40.x = arg0->position.x;
    arg0->unk_40.y = (arg0->position.y + 100.0f);
    arg0->unk_40.z = arg0->position.z;
}
void func_1514BF7C(BeamEffect *arg0) {
    func_1514BC08(arg0, (Game177B50Motion *)(arg0 + 1));
}
void func_1514BF9C(BeamEffect *arg0);
void func_1514BE20(s32 arg0);

void func_1514BF9C(BeamEffect *arg0) {
    Game177B50Motion *extension;
    Vec3f previous;
    u32 ticks;

    extension = (Game177B50Motion *)(arg0 + 1);
    previous = extension->direction;
    for (ticks = (u32)gFrameTicks; ticks != 0; ticks--) {
        extension->direction.x *= extension->velocity.y;
        extension->direction.y *= extension->velocity.y;
        extension->direction.z *= extension->velocity.y;
    }
    {
        f32 delta_x;
        f32 delta_y;
        f32 delta_z;

        extension->direction.y += extension->velocity.x * gFrameTimeStep;
        delta_x = (extension->direction.x - previous.x) * gFrameTimeStepInverse;
        delta_y = (extension->direction.y - previous.y) * gFrameTimeStepInverse;
        delta_z = (extension->direction.z - previous.z) * gFrameTimeStepInverse;
        arg0->position.x +=
            (previous.x + ((0.5f * delta_x) * gFrameTimeStep)) * gFrameTimeStep;
        arg0->position.y +=
            (previous.y + ((0.5f * delta_y) * gFrameTimeStep)) * gFrameTimeStep;
        arg0->position.z +=
            (previous.z + ((0.5f * delta_z) * gFrameTimeStep)) * gFrameTimeStep;
    }
}
s32 func_1514C258(s32 arg0) {
    func_1514BF9C((BeamEffect *)arg0);
    func_1514BE20(arg0);
    return 1;
}
s32 func_1514C288(s32 arg0) {
    func_1514BF9C((BeamEffect *)arg0);
    func_1514BF50((void *)arg0);
    return 1;
}
typedef struct Game179400Payload {
    Game177B50Motion motion;
    f32 unk_50;
    s16 timer;
} Game179400Payload;

s32 func_1514C2B8(BeamEffect *arg0) {
    arg0->expiredCallback = 0;
    arg0->updateCallback2 = 0x24;
    arg0->timer = ((Game179400Payload *)(arg0 + 1))->timer;
    arg0->flags = (arg0->flags | 0x08000000);
    ((Game179400Payload *)(arg0 + 1))->motion.velocity.x = ((Game179400Payload *)(arg0 + 1))->unk_50;
    return 1;
}

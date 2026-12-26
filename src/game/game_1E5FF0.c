#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E5FF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

f32 func_15047D60(f32);                             /* extern */
f32 math_wrap_two_pi(f32);                             /* extern */

/* Moves a model up and down and turns it. It keeps the motion in velocity: x is the phase, y the middle height and z
 * the speed of the phase; gravity is the amplitude (game_39750.c fills them in). */

s32 func_151B8B40(void *arg0) {
    ((ModelEffect *)arg0)->position.y = ((ModelEffect *)arg0)->velocity.y + (((ModelEffect *)arg0)->gravity * func_15047D60(((ModelEffect *)arg0)->velocity.x));
    ((ModelEffect *)arg0)->velocity.x += (((ModelEffect *)arg0)->velocity.z * gFrameTimeStep);
    ((ModelEffect *)arg0)->velocity.x = math_wrap_two_pi(((ModelEffect *)arg0)->velocity.x);
    ((ModelEffect *)arg0)->rotation.x += (((ModelEffect *)arg0)->rotationSpeed.x * gFrameTimeStep);
    ((ModelEffect *)arg0)->rotation.z += (((ModelEffect *)arg0)->rotationSpeed.z * gFrameTimeStep);
    return 1;
}
typedef struct Game1E5FF0MotionState {
    u8 pad0[0x44];
    f32 field_44;
    u8 pad48[0x10];
    f32 field_58;
    f32 field_5C;
    f32 field_60;
    f32 field_64;
} Game1E5FF0MotionState;


void func_151B8BE0(Game1E5FF0MotionState *arg0, void *arg1) {
    arg0->field_44 = (func_15047D60(arg0->field_58) * arg0->field_64) +
                     arg0->field_5C;
    arg0->field_58 += arg0->field_60 * gFrameTimeStep;
    arg0->field_58 = math_wrap_two_pi(arg0->field_58);
    func_151D9450(arg0, arg1);
}
/* Call context: func_15047D60: unique active declaration in the allowed source */
/* Call context: math_wrap_two_pi: unique active declaration in the allowed source */

/* The payload of the models that func_151B8C54 turns and moves up and down. */
typedef struct Game1E5FF0ModelMotion {
    Vec3f rotation;
    u8 unk_0C[4];
    f32 phase;
    f32 middleY;
    f32 phaseSpeed;
    Vec3f rotationSpeed;    // y is not read
    f32 amplitude;
} Game1E5FF0ModelMotion;

s32 func_151B8C54(u8 *arg0) {
    Game1E5FF0ModelMotion *temp_v1;

    temp_v1 = (Game1E5FF0ModelMotion *)((AnimatedModelEffect *)arg0 + 1);
    ((AnimatedModelEffect *)arg0)->position.y = temp_v1->middleY + (temp_v1->amplitude * func_15047D60(temp_v1->phase));
    temp_v1->phase += temp_v1->phaseSpeed * gFrameTimeStep;
    temp_v1->phase = math_wrap_two_pi(temp_v1->phase);
    temp_v1->rotation.x += temp_v1->rotationSpeed.x * gFrameTimeStep;
    temp_v1->rotation.z += temp_v1->rotationSpeed.z * gFrameTimeStep;
    return 1;
}
/* Call context: func_15047D60: unique active declaration in the allowed source */
/* Call context: math_wrap_two_pi: unique active declaration in the allowed source */

/* What func_1500CE4C (game_39750.c) puts after the quads that func_151B8CFC moves. */
typedef struct Game1E5FF0QuadMotion {
    f32 middleY;
    f32 amplitude;
    f32 phase;
    f32 phaseSpeed;
    Vec3f velocity;         // of unk_40; y is 0 and not read
} Game1E5FF0QuadMotion;

s32 func_151B8CFC(u8 *arg0) {
    Game1E5FF0QuadMotion *temp_v1;

    temp_v1 = (Game1E5FF0QuadMotion *)((BeamEffect *)arg0 + 1);
    ((BeamEffect *)arg0)->position.y = temp_v1->middleY + (temp_v1->amplitude * func_15047D60(temp_v1->phase));
    temp_v1->phase += temp_v1->phaseSpeed * gFrameTimeStep;
    temp_v1->phase = math_wrap_two_pi(temp_v1->phase);
    ((BeamEffect *)arg0)->unk_40.x += temp_v1->velocity.x * gFrameTimeStep;
    ((BeamEffect *)arg0)->unk_40.z += temp_v1->velocity.z * gFrameTimeStep;
    return 1;
}

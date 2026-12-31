#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/rising_beam_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

void rising_beam_set_upright_tip(BeamEffect *beam) {
    beam->unk_40.x = beam->position.x;
    beam->unk_40.y = (beam->position.y + 100.0f);
    beam->unk_40.z = beam->position.z;
}
void rising_beam_update_released_size(BeamEffect *beam) {
    rising_beam_vary_size_and_frame_speed(beam, (RisingBeamMotion *)(beam + 1));
}
void rising_beam_integrate_velocity(BeamEffect *arg0);
void rising_beam_blend_tip(s32 arg0);

void rising_beam_integrate_velocity(BeamEffect *beam) {
    RisingBeamMotion *motion;
    Vec3f previous;
    u32 ticks;

    motion = (RisingBeamMotion *)(beam + 1);
    previous = motion->velocity;
    for (ticks = (u32)gFrameTicks; ticks != 0; ticks--) {
        motion->velocity.x *= motion->parameters.y;
        motion->velocity.y *= motion->parameters.y;
        motion->velocity.z *= motion->parameters.y;
    }
    {
        f32 accelerationX;
        f32 accelerationY;
        f32 accelerationZ;

        motion->velocity.y += motion->parameters.x * gFrameTimeStep;
        accelerationX = (motion->velocity.x - previous.x) * gFrameTimeStepInverse;
        accelerationY = (motion->velocity.y - previous.y) * gFrameTimeStepInverse;
        accelerationZ = (motion->velocity.z - previous.z) * gFrameTimeStepInverse;
        beam->position.x +=
            (previous.x + ((0.5f * accelerationX) * gFrameTimeStep)) * gFrameTimeStep;
        beam->position.y +=
            (previous.y + ((0.5f * accelerationY) * gFrameTimeStep)) * gFrameTimeStep;
        beam->position.z +=
            (previous.z + ((0.5f * accelerationZ) * gFrameTimeStep)) * gFrameTimeStep;
    }
}
s32 rising_beam_update_motion(s32 beam) {
    rising_beam_integrate_velocity((BeamEffect *)beam);
    rising_beam_blend_tip(beam);
    return 1;
}
s32 rising_beam_update_upright_motion(s32 beam) {
    rising_beam_integrate_velocity((BeamEffect *)beam);
    rising_beam_set_upright_tip((void *)beam);
    return 1;
}
typedef struct TwoPhaseBeamMotion {
    RisingBeamMotion motion;
    f32 acceleration;
    s16 timer;
} TwoPhaseBeamMotion;

s32 rising_beam_start_second_phase(BeamEffect *beam) {
    beam->expiredCallback = 0;
    beam->updateCallback2 = 0x24;
    beam->timer = ((TwoPhaseBeamMotion *)(beam + 1))->timer;
    beam->flags = (beam->flags | 0x08000000);
    ((TwoPhaseBeamMotion *)(beam + 1))->motion.parameters.x = ((TwoPhaseBeamMotion *)(beam + 1))->acceleration;
    return 1;
}

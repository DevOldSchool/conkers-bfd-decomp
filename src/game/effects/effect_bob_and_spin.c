#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/effect_bob_and_spin.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

f32 sinf(f32);                             /* extern */
f32 math_wrap_two_pi(f32);                             /* extern */

/* Moves a model up and down and turns it. It keeps the motion in velocity: x is the phase, y the middle height and z
 * the speed of the phase; gravity is the amplitude (zone_model_and_sprite_spawns.c fills them in). */

s32 model_effect_bob_and_spin(void *model) {
    ((ModelEffect *)model)->position.y = ((ModelEffect *)model)->velocity.y + (((ModelEffect *)model)->gravity * sinf(((ModelEffect *)model)->velocity.x));
    ((ModelEffect *)model)->velocity.x += (((ModelEffect *)model)->velocity.z * gFrameTimeStep);
    ((ModelEffect *)model)->velocity.x = math_wrap_two_pi(((ModelEffect *)model)->velocity.x);
    ((ModelEffect *)model)->rotation.x += (((ModelEffect *)model)->rotationSpeed.x * gFrameTimeStep);
    ((ModelEffect *)model)->rotation.z += (((ModelEffect *)model)->rotationSpeed.z * gFrameTimeStep);
    return 1;
}
typedef struct BobbingSprite {
    u8 unk_0[0x44];
    f32 y;
    u8 unk_48[0x10];
    f32 phase;
    f32 middleY;
    f32 phaseSpeed;
    f32 amplitude;
} BobbingSprite;


void sprite_effect_bob_and_wobble(BobbingSprite *sprite, void *arg1) {
    sprite->y = (sinf(sprite->phase) * sprite->amplitude) +
                     sprite->middleY;
    sprite->phase += sprite->phaseSpeed * gFrameTimeStep;
    sprite->phase = math_wrap_two_pi(sprite->phase);
    liquid_drop_update_wobble(sprite, arg1);
}
/* Call context: sinf: unique active declaration in the allowed source */
/* Call context: math_wrap_two_pi: unique active declaration in the allowed source */

/* The payload of the models that animated_model_effect_bob_and_spin turns and moves up and down. */
typedef struct AnimatedModelBobbingMotion {
    Vec3f rotation;
    u8 unk_0C[4];
    f32 phase;
    f32 middleY;
    f32 phaseSpeed;
    Vec3f rotationSpeed;    // y is not read
    f32 amplitude;
} AnimatedModelBobbingMotion;

s32 animated_model_effect_bob_and_spin(u8 *model) {
    AnimatedModelBobbingMotion *motion;

    motion = (AnimatedModelBobbingMotion *)((AnimatedModelEffect *)model + 1);
    ((AnimatedModelEffect *)model)->position.y = motion->middleY + (motion->amplitude * sinf(motion->phase));
    motion->phase += motion->phaseSpeed * gFrameTimeStep;
    motion->phase = math_wrap_two_pi(motion->phase);
    motion->rotation.x += motion->rotationSpeed.x * gFrameTimeStep;
    motion->rotation.z += motion->rotationSpeed.z * gFrameTimeStep;
    return 1;
}
/* Call context: sinf: unique active declaration in the allowed source */
/* Call context: math_wrap_two_pi: unique active declaration in the allowed source */

/* What zone_spawn_bobbing_beams (zone_model_and_sprite_spawns.c) puts after the quads that beam_effect_bob_and_spin moves. */
typedef struct BeamBobbingMotion {
    f32 middleY;
    f32 amplitude;
    f32 phase;
    f32 phaseSpeed;
    Vec3f rotationSpeed;         // of unk_40; y is 0 and not read
} BeamBobbingMotion;

s32 beam_effect_bob_and_spin(u8 *beam) {
    BeamBobbingMotion *motion;

    motion = (BeamBobbingMotion *)((BeamEffect *)beam + 1);
    ((BeamEffect *)beam)->position.y = motion->middleY + (motion->amplitude * sinf(motion->phase));
    motion->phase += motion->phaseSpeed * gFrameTimeStep;
    motion->phase = math_wrap_two_pi(motion->phase);
    ((BeamEffect *)beam)->unk_40.x += motion->rotationSpeed.x * gFrameTimeStep;
    ((BeamEffect *)beam)->unk_40.z += motion->rotationSpeed.z * gFrameTimeStep;
    return 1;
}

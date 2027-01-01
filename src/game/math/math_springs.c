#include "types.h"

/*
 * Reviewed source unit: src/game/math/math_springs.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void math_spring_to_target(f32 *current, f32 target, f32 *velocity, f32 distanceGain, f32 velocityGain, f32 timeStep) {
    f32 value;
    f32 direction;
    f32 change;
    f32 sign;
    f32 next;

    value = target - *current;
    if (value < 0.0f) {
        direction = -1.0f;
    } else {
        direction = 1.0f;
    }
    value *= distanceGain;
    change = value - *velocity;
    change *= velocityGain;
    *velocity += change * timeStep;
    next = *current + (*velocity * timeStep);
    if (target < next) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    if (sign == direction) {
        *current = next;
    } else {
        *current = target;
        *velocity = 0;
    }
}
f32 math_angle_difference(f32, f32);
void math_wrap_degrees_in_place(f32 *);
f32 fabsf(f32);

#pragma intrinsic(fabsf)
void math_spring_angle_to_target(f32 *current, f32 target, f32 *velocity, f32 distanceGain, f32 velocityGain,
                                 f32 timeStep) {
    f32 value;
    f32 dist;
    f32 direction;
    f32 change;
    s32 close;

    value = math_angle_difference(*current, target);
    dist = fabsf(value);
    close = dist < 10.0f;
    if (value < 0.0f) {
        direction = -1.0f;
    } else {
        direction = 1.0f;
    }
    value *= distanceGain;
    change = value - *velocity;
    change *= velocityGain;
    *velocity += change * timeStep;
    if (!close ||
         (((math_angle_difference(*current + (*velocity * timeStep), target) < 0.0f) ? -1.0f : 1.0f) == direction)) {
        *current += *velocity * timeStep;
    } else {
        *current = target;
        *velocity = 0;
    }
    math_wrap_degrees_in_place(current);
}

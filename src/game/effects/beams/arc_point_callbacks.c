#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/beams/arc_point_callbacks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_particle_emitter_groups.md
 */

typedef s32 (*ArcPointCallback)(s32, s16, f32, f32, f32, f32,
                                  f32, f32, s32, s32, f32, s32, f32, s32, s32);

void arc_run_stepped_callback(f32 centerX, f32 centerY, f32 centerZ, f32 radius,
                   u8 startAngle, s8 angleStep, s16 count, u8 callbackIndex, s32 param,
                   f32 value, s32 data, u8 eventKey) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    ArcPointCallback callback;
    u8 angle = startAngle;
    s16 index;

    for (index = 0; index < count; index++, angle += angleStep) {
        y = centerY;
        sine = effect_cos_byte(angle - 0x40);
        cosine = effect_cos_byte(angle);
        x = radius * sine + centerX;
        z = radius * cosine + centerZ;
        callback = gArcPointCallbacks[callbackIndex];
        if (callback != 0 &&
            callback(1, index, x, y, z, centerX, centerY, centerZ,
                     angle, startAngle, radius, param, value, data, eventKey) == 0) {
            return;
        }
    }
}
void arc_run_line_callback(f32 startX, f32 startY, f32 startZ, f32 endX,
                   f32 endY, f32 endZ, f32 count, s32 callbackIndex, s32 param,
                   f32 value, s32 data, u8 eventKey) {
    f32 x;
    f32 y;
    f32 z;
    Vec3f step;
    s16 index;
    f32 inverse;

    index = 0;
    if (!(count < 2.0f)) {
        if ((s32)count & 1) {
            inverse = 1.0f / (count - 1.0f);
            step.x = (endX - startX) * inverse;
            step.y = (endY - startY) * inverse;
            step.z = (endZ - startZ) * inverse;
        } else {
            inverse = 1.0f / (count - 1.0f);
            step.x = (endX - startX) * inverse;
            step.y = (endY - startY) * inverse;
            step.z = (endZ - startZ) * inverse;
        }
        x = startX;
        y = startY;
        z = startZ;
        do {
            if (gArcPointCallbacks[(u8)callbackIndex] != 0 &&
                gArcPointCallbacks[(u8)callbackIndex](0, index, x, y, z, startX, startY, startZ,
                         0, 0, 0.0f, param, value, data, eventKey) == 0) {
                return;
            }
            count -= 1.0f;
            x += step.x;
            index++;
            y += step.y;
            z += step.z;
        } while (count > 0.0f);
    }
}

void arc_run_point_callback(f32 centerX, f32 centerY, f32 centerZ, f32 radius,
                   s16 angleA, s16 angleB, s16 count, u8 callbackIndex, s32 param,
                   f32 value, s32 data, u8 eventKey) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    s16 range;
    s16 low;
    ArcPointCallback callback;
    u8 angle;
    s16 index;

    if (angleB < angleA) {
        range = angleA - angleB + 1;
        low = angleB;
    } else {
        range = angleB - angleA + 1;
        low = angleA;
    }
    for (index = 0; index < count; index++) {
        y = centerY;
        angle = random_u32() % range + low;
        sine = effect_cos_byte(angle - 0x40);
        cosine = effect_cos_byte(angle);
        x = radius * sine + centerX;
        z = radius * cosine + centerZ;
        callback = gArcPointCallbacks[callbackIndex];
        if (callback != 0 &&
            callback(2, index, x, y, z, centerX, centerY, centerZ, angle, angleA, radius,
                     param, value, data, eventKey) == 0) {
            return;
        }
    }
}
void arc_run_vertical_callback(f32 centerX, f32 centerY, f32 centerZ, f32 radius,
                   s16 heading, s16 pitchA, s16 pitchB, s16 count, u8 callbackIndex,
                   s32 param, f32 value, s32 data, u8 eventKey) {
    f32 dirX;
    f32 dirZ;
    f32 pitchCosine;
    f32 pitchSine;
    f32 x;
    f32 y;
    f32 z;
    s16 range;
    s16 low;
    u8 angle;
    s16 index;

    dirX = effect_cos_byte(heading - 0x40);
    dirZ = effect_cos_byte(heading);
    if (pitchB < pitchA) {
        range = pitchA - pitchB + 1;
        low = pitchB;
    } else {
        range = pitchB - pitchA + 1;
        low = pitchA;
    }
    for (index = 0; index < count; index++) {
        angle = random_u32() % range + low;
        pitchSine = effect_cos_byte(angle - 0x40);
        pitchCosine = effect_cos_byte(angle);
        x = radius * dirX * pitchCosine + centerX;
        y = centerY - radius * pitchSine;
        z = radius * dirZ * pitchCosine + centerZ;
        if (gArcPointCallbacks[callbackIndex] != 0 &&
            gArcPointCallbacks[callbackIndex](3, index, x, y, z, centerX, centerY, centerZ, angle, heading, radius,
                     param, value, data, eventKey) == 0) {
            return;
        }
    }
}

s32 arc_point_rock_dust(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 arc_point_cutscene_spray(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_texture_10_trail(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_cutscene_drops(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_throw_ground_bit(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_heavy_footstep_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_heavy_footstep_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_haybot_spark(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_joint_25_spark(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_pipe_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, f32, s32, f32, s32, u8);
s32 arc_point_tuned_pipe_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, f32, s32, f32, s32, u8);
s32 surface_splash_emit_trail(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32);
s32 surface_splash_emit_drop(s32, s16, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, void *, s32);
s32 arc_point_edge_trail(s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, f32 *, u8);
s32 arc_point_buga_ground_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_buga_ground_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_dinosaur_ground_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_ground_impact_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_ground_impact_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_stomp_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_stomp_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_liquid_trail(s32, s32, f32, f32, f32, s32, s32, s32, s16, s16, s32, s32, s32, s32, u8);
s32 arc_point_conker_ground_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_buga_burst_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_buga_burst_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_model_0d_sprite(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/*
 * This unit's complete .data section, a 26-entry callback table at
 * 0x8008AA00-0x8008AA68 plus end-of-object padding to 0x8008AA70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gArcPointCallbacks[])(s32, s16, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, s32, s32) = {
    (ArcPointCallback)arc_point_rock_dust,
    (ArcPointCallback)arc_point_cutscene_spray,
    (ArcPointCallback)arc_point_texture_10_trail,
    (ArcPointCallback)arc_point_cutscene_drops,
    (ArcPointCallback)arc_point_throw_ground_bit,
    (ArcPointCallback)arc_point_heavy_footstep_dust,
    (ArcPointCallback)arc_point_heavy_footstep_fragment,
    (ArcPointCallback)arc_point_haybot_spark,
    (ArcPointCallback)arc_point_joint_25_spark,
    (ArcPointCallback)arc_point_pipe_fragment,
    (ArcPointCallback)arc_point_tuned_pipe_fragment,
    (ArcPointCallback)surface_splash_emit_trail,
    (ArcPointCallback)surface_splash_emit_drop,
    (ArcPointCallback)arc_point_edge_trail,
    (ArcPointCallback)arc_point_buga_ground_dust,
    (ArcPointCallback)arc_point_buga_ground_fragment,
    (ArcPointCallback)arc_point_dinosaur_ground_dust,
    (ArcPointCallback)arc_point_ground_impact_dust,
    (ArcPointCallback)arc_point_ground_impact_fragment,
    (ArcPointCallback)arc_point_stomp_dust,
    (ArcPointCallback)arc_point_stomp_fragment,
    (ArcPointCallback)arc_point_liquid_trail,
    (ArcPointCallback)arc_point_conker_ground_dust,
    (ArcPointCallback)arc_point_buga_burst_dust,
    (ArcPointCallback)arc_point_buga_burst_fragment,
    (ArcPointCallback)arc_point_model_0d_sprite,
};

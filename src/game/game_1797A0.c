#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1797A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_particle_emitter_groups.md
 */

typedef s32 (*Game1797A0Callback)(s32, s16, f32, f32, f32, f32,
                                  f32, f32, s32, s32, f32, s32, f32, s32, s32);

void func_1514C2F0(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                   u8 arg4, s8 arg5, s16 arg6, u8 arg7, s32 arg8,
                   f32 arg9, s32 arg10, u8 arg11) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    Game1797A0Callback callback;
    u8 angle = arg4;
    s16 index;

    for (index = 0; index < arg6; index++, angle += arg5) {
        y = arg1;
        sine = effect_cos_byte(angle - 0x40);
        cosine = effect_cos_byte(angle);
        x = arg3 * sine + arg0;
        z = arg3 * cosine + arg2;
        callback = gArcPointCallbacks[arg7];
        if (callback != 0 &&
            callback(1, index, x, y, z, arg0, arg1, arg2,
                     angle, arg4, arg3, arg8, arg9, arg10, arg11) == 0) {
            return;
        }
    }
}
void func_1514C470(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                   f32 arg4, f32 arg5, f32 arg6, s32 arg7, s32 arg8,
                   f32 arg9, s32 arg10, u8 arg11) {
    f32 x;
    f32 y;
    f32 z;
    Vec3f step;
    s16 index;
    f32 inverse;

    index = 0;
    if (!(arg6 < 2.0f)) {
        if ((s32)arg6 & 1) {
            inverse = 1.0f / (arg6 - 1.0f);
            step.x = (arg3 - arg0) * inverse;
            step.y = (arg4 - arg1) * inverse;
            step.z = (arg5 - arg2) * inverse;
        } else {
            inverse = 1.0f / (arg6 - 1.0f);
            step.x = (arg3 - arg0) * inverse;
            step.y = (arg4 - arg1) * inverse;
            step.z = (arg5 - arg2) * inverse;
        }
        x = arg0;
        y = arg1;
        z = arg2;
        do {
            if (gArcPointCallbacks[(u8)arg7] != 0 &&
                gArcPointCallbacks[(u8)arg7](0, index, x, y, z, arg0, arg1, arg2,
                         0, 0, 0.0f, arg8, arg9, arg10, arg11) == 0) {
                return;
            }
            arg6 -= 1.0f;
            x += step.x;
            index++;
            y += step.y;
            z += step.z;
        } while (arg6 > 0.0f);
    }
}

void arc_run_point_callback(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                   s16 arg4, s16 arg5, s16 arg6, u8 arg7, s32 arg8,
                   f32 arg9, s32 arg10, u8 arg11) {
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    s16 range;
    s16 low;
    Game1797A0Callback callback;
    u8 angle;
    s16 index;

    if (arg5 < arg4) {
        range = arg4 - arg5 + 1;
        low = arg5;
    } else {
        range = arg5 - arg4 + 1;
        low = arg4;
    }
    for (index = 0; index < arg6; index++) {
        y = arg1;
        angle = random_u32() % range + low;
        sine = effect_cos_byte(angle - 0x40);
        cosine = effect_cos_byte(angle);
        x = arg3 * sine + arg0;
        z = arg3 * cosine + arg2;
        callback = gArcPointCallbacks[arg7];
        if (callback != 0 &&
            callback(2, index, x, y, z, arg0, arg1, arg2, angle, arg4, arg3,
                     arg8, arg9, arg10, arg11) == 0) {
            return;
        }
    }
}
void func_1514C858(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                   s16 arg4, s16 arg5, s16 arg6, s16 arg7, u8 arg8,
                   s32 arg9, f32 arg10, s32 arg11, u8 arg12) {
    f32 baseCosine;
    f32 baseSine;
    f32 sine;
    f32 cosine;
    f32 x;
    f32 y;
    f32 z;
    s16 range;
    s16 low;
    u8 angle;
    s16 index;

    baseCosine = effect_cos_byte(arg4 - 0x40);
    baseSine = effect_cos_byte(arg4);
    if (arg6 < arg5) {
        range = arg5 - arg6 + 1;
        low = arg6;
    } else {
        range = arg6 - arg5 + 1;
        low = arg5;
    }
    for (index = 0; index < arg7; index++) {
        angle = random_u32() % range + low;
        cosine = effect_cos_byte(angle - 0x40);
        sine = effect_cos_byte(angle);
        x = arg3 * baseCosine * sine + arg0;
        y = arg1 - arg3 * cosine;
        z = arg3 * baseSine * sine + arg2;
        if (gArcPointCallbacks[arg8] != 0 &&
            gArcPointCallbacks[arg8](3, index, x, y, z, arg0, arg1, arg2, angle, arg4, arg3,
                     arg9, arg10, arg11, arg12) == 0) {
            return;
        }
    }
}

s32 func_150C1E34(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 func_150C2558(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 func_150C16C0(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 func_150C2700(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 arc_point_throw_ground_bit(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_heavy_footstep_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_heavy_footstep_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 func_150B2570(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 func_150B3C0C(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
s32 func_150B2EB4(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, f32, s32, f32, s32, u8);
s32 func_150B3188(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, f32, s32, f32, s32, u8);
s32 surface_splash_emit_trail(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32);
s32 surface_splash_emit_drop(s32, s16, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, void *, s32);
s32 func_150BD954(s32, s32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, f32 *, u8);
s32 arc_point_buga_ground_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_buga_ground_fragment(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 arc_point_dinosaur_ground_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150CC6B8(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150CCA7C(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150CAA04(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150CADD0(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_151B0050(s32, s32, f32, f32, f32, s32, s32, s32, s16, s16, s32, s32, s32, s32, u8);
s32 arc_point_conker_ground_dust(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150CDCF4(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150CDF10(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150B879C(s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/*
 * This unit's complete .data section, a 26-entry callback table at
 * 0x8008AA00-0x8008AA68 plus end-of-object padding to 0x8008AA70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gArcPointCallbacks[])(s32, s16, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, f32, s32, s32) = {
    (Game1797A0Callback)func_150C1E34,
    (Game1797A0Callback)func_150C2558,
    (Game1797A0Callback)func_150C16C0,
    (Game1797A0Callback)func_150C2700,
    (Game1797A0Callback)arc_point_throw_ground_bit,
    (Game1797A0Callback)arc_point_heavy_footstep_dust,
    (Game1797A0Callback)arc_point_heavy_footstep_fragment,
    (Game1797A0Callback)func_150B2570,
    (Game1797A0Callback)func_150B3C0C,
    (Game1797A0Callback)func_150B2EB4,
    (Game1797A0Callback)func_150B3188,
    (Game1797A0Callback)surface_splash_emit_trail,
    (Game1797A0Callback)surface_splash_emit_drop,
    (Game1797A0Callback)func_150BD954,
    (Game1797A0Callback)arc_point_buga_ground_dust,
    (Game1797A0Callback)arc_point_buga_ground_fragment,
    (Game1797A0Callback)arc_point_dinosaur_ground_dust,
    (Game1797A0Callback)func_150CC6B8,
    (Game1797A0Callback)func_150CCA7C,
    (Game1797A0Callback)func_150CAA04,
    (Game1797A0Callback)func_150CADD0,
    (Game1797A0Callback)func_151B0050,
    (Game1797A0Callback)arc_point_conker_ground_dust,
    (Game1797A0Callback)func_150CDCF4,
    (Game1797A0Callback)func_150CDF10,
    (Game1797A0Callback)func_150B879C,
};

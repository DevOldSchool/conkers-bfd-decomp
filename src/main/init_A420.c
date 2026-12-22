#include "types.h"

/*
 * Reviewed source unit: src/main/init_A420.c
 * Boundary evidence: docs/evidence/boundaries/main/main_spatial_audio_boundaries.md
 *
 * TODO: Implement these source-unit functions:
 * - func_8000A420
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* The raw alias consumes F12; the provider overwrites its extra float formal. */
f32 func_850487E0(f32);
s32 func_850AD960(s32, s32, s32, s32);
s32 func_850AD9A0(s32, s32, s32);
extern f32 D_8002C200;
extern f64 D_8002C208;
extern f32 D_8002C210;
extern f32 D_8002C214;
extern f64 D_8002C218;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_8000A420 CURRENT (166) */
s32 func_8000A420(s32 x, s32 unusedY, s32 z, f32 rotation,
                  s32 distanceX, s32 distanceY, s32 distanceZ,
                  s32 flaggedLimit, s32 otherLimit, s32 *panOut,
                  s32 *attenuationOut, s32 *distanceOut) {
    s32 range;
    s16 value;
    f32 ratio;
    s32 rounded;
    s32 mode;
    s32 gain;
    s32 distance;

    mode = 0x80;
    if (flaggedLimit & 0x8000) {
        flaggedLimit &= 0x7FFF;
        distance = func_850AD960(distanceX, distanceZ, 0, 0);
    } else {
        distance = func_850AD9A0(distanceX, distanceY, distanceZ);
    }
    range = otherLimit - flaggedLimit;
    gain = 0x7FFF - ((s32)(((u32)otherLimit - (u32)distance) << 15) / range);
    if (gain >= 0x191) {
        if (panOut != 0) {
            if (func_850AD960(x, z, 0, 0) >= 0x1F) {
                ratio = sqrtf((f32)(x * x + z * z));
                if (D_8002C200 < ratio) {
                    ratio = (f32)x / ratio;
                }
                rounded = (s32)((f64)func_850487E0(ratio) * D_8002C208);
                value = rounded;
                if (z > 0) {
                    if ((s16)rounded < 0) {
                        value = -0x80 - (s16)rounded;
                    } else {
                        value = 0x80 - (s16)rounded;
                    }
                }
                value += rotation * D_8002C210;
                value = (s8)value;
                if (value >= 0x60 || value < -0x60) {
                    value = 0;
                } else if (value >= 0x20) {
                    value = 0x5F - value;
                } else if (value < -0x20) {
                    value = -0x5F - value;
                } else {
                    mode = 0;
                    value += value;
                }
                *panOut = (value + 0x40) | mode;
            } else {
                *panOut = 0x40;
            }
        }
        if (0x7FFF - ((s32)(((u32)otherLimit - (u32)distance) << 15) / range) < 0) {
            gain = 0;
        }
        if (gain >= 0x8000) {
            gain = 0x7FFF;
        }
        *attenuationOut = gain;
    } else {
        *attenuationOut = 0;
    }
    if (distanceOut != 0) {
        *distanceOut = distance;
    }
    return distance;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_8000A420 */
#pragma GLOBAL_ASM("asm/nonmatchings/main/init_A420/func_8000A420.s")
typedef struct SpatialPoint {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[2];
} SpatialPoint;

extern SpatialPoint **D_800D2104;
extern u8 *D_800D2108;
f32 func_850AD900(f32 *, f32 *);
f32 func_850AD930(f32 *);
void func_85049148(f32 *, f32, f32 *);
s32 func_8000A420(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);

s32 func_8000A750(s32 index, s32 panX, s32 panY, s32 panZ, f32 rotation,
                  s32 distanceX, s32 distanceY, s32 distanceZ,
                  s32 nearLimit, s32 farLimit, s32 *panOut,
                  s32 *attenuationOut, s32 *distanceOut) {
    s32 closest;
    s32 bestDistance;
    s32 previousDistance;
    s32 currentDistance;
    s32 dx;
    s32 dy;
    s32 dz;
    SpatialPoint *point;
    s32 leftDistance;
    s32 rightDistance;
    s32 i;
    s32 outside;
    s32 count;
    s16 selectedX;
    s16 selectedY;
    s16 selectedZ;
    f32 direction[3];
    f32 relative[3];
    f32 lengthSquared;
    f32 dot;

    outside = 0;
    count = D_800D2108[index];
    closest = -2;
    if (count == 0) {
        return 0;
    }
    previousDistance = bestDistance = 0x7FFFFFFF;
    point = D_800D2104[index];
    for (i = 0; i < count; i++, point++) {
        dx = distanceX - point->x;
        dy = distanceY - point->y;
        dz = distanceZ - point->z;
        currentDistance = dx * dx + dy * dy + dz * dz;
        if (currentDistance < bestDistance) {
            closest = i;
            leftDistance = previousDistance;
            bestDistance = currentDistance;
        } else if (closest == i - 1) {
            rightDistance = currentDistance;
        }
        previousDistance = currentDistance;
    }
    selectedX = D_800D2104[index][closest].x;
    selectedY = D_800D2104[index][closest].y;
    selectedZ = D_800D2104[index][closest].z;
    if (count >= 2 && bestDistance >= 0x6D61) {
        if (closest >= count - 1 || leftDistance < rightDistance) {
            closest--;
        }
        direction[0] = D_800D2104[index][closest + 1].x - D_800D2104[index][closest].x;
        direction[1] = D_800D2104[index][closest + 1].y - D_800D2104[index][closest].y;
        direction[2] = D_800D2104[index][closest + 1].z - D_800D2104[index][closest].z;
        relative[0] = distanceX - D_800D2104[index][closest].x;
        relative[1] = distanceY - D_800D2104[index][closest].y;
        relative[2] = distanceZ - D_800D2104[index][closest].z;
        dot = func_850AD900(direction, relative);
        if (dot < 0.0f) {
            outside = 1;
        } else {
            lengthSquared = func_850AD930(direction);
            lengthSquared *= lengthSquared;
            if (lengthSquared < dot) {
                outside = 1;
            }
        }
        if (outside != 0) {
            func_850AD900(direction, relative);
            if (leftDistance < rightDistance) {
                closest++;
            } else {
                closest--;
            }
            direction[0] = D_800D2104[index][closest + 1].x - D_800D2104[index][closest].x;
            direction[1] = D_800D2104[index][closest + 1].y - D_800D2104[index][closest].y;
            direction[2] = D_800D2104[index][closest + 1].z - D_800D2104[index][closest].z;
            relative[0] = distanceX - D_800D2104[index][closest].x;
            relative[1] = distanceY - D_800D2104[index][closest].y;
            relative[2] = distanceZ - D_800D2104[index][closest].z;
            dot = func_850AD900(direction, relative);
            lengthSquared = func_850AD930(direction);
            lengthSquared *= lengthSquared;
        }
        if (lengthSquared != 0.0f) {
            if (dot < lengthSquared) {
                func_85049148(direction, dot / lengthSquared, direction);
            }
            selectedX = direction[0] + D_800D2104[index][closest].x;
            selectedY = direction[1] + D_800D2104[index][closest].y;
            selectedZ = direction[2] + D_800D2104[index][closest].z;
        }
    }
    return func_8000A420(selectedX - panX, selectedY - panY, selectedZ - panZ,
                         rotation, selectedX - distanceX, selectedY - distanceY,
                         selectedZ - distanceZ, nearLimit, farLimit,
                         panOut, attenuationOut, distanceOut);
}

s32 func_8000B060(f32 x, f32 y, s32 offset) {
    s16 value;
    s16 mode;
    f32 ratio;
    s32 rounded;

    ratio = sqrtf(x * x + y * y);
    if (D_8002C214 < ratio) {
        ratio = x / ratio;
    }
    mode = 0x80;
    rounded = (s32)((f64)func_850487E0(ratio) * D_8002C218);
    value = rounded;
    if (y > 0.0f) {
        if ((s16)rounded < 0) {
            value = -0x80 - (s16)rounded;
        } else {
            value = 0x80 - (s16)rounded;
        }
    }
    value += offset;
    value = (s8)value;
    if (value >= 0x60 || value < -0x60) {
        value = 0;
    } else if (value >= 0x20) {
        value = 0x5F - value;
    } else if (value < -0x20) {
        value = -0x5F - value;
    } else {
        mode = 0;
        value += value;
    }
    return (value + 0x40) | mode;
}

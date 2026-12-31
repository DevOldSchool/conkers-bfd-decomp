#include "types.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_A420.c
 * Boundary evidence: docs/evidence/boundaries/main/main_spatial_audio_boundaries.md
 */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* The raw alias consumes F12; the provider overwrites its extra float formal. */
f32 math_asin_lookup_main(f32);
s32 math_approximate_distance(s32, s32, s32, s32);
s32 math_approximate_length(s32, s32, s32);

s32 sound_get_attenuation(s32 x, s32 unusedY, s32 z, f32 rotation,
                  s32 distanceX, s32 distanceY, s32 distanceZ,
                  s32 flaggedLimit, s32 otherLimit, s32 *panOut,
                  s32 *attenuationOut, s32 *distanceOut) {
    s16 value;
    s32 distance;
    f32 ratio;
    s32 rounded;
    s32 mode;
    s32 gain;

    mode = 0x80;
    if (flaggedLimit & 0x8000) {
        flaggedLimit &= 0x7FFF;
        distance = math_approximate_distance(distanceX, distanceZ, 0, 0);
    } else {
        distance = math_approximate_length(distanceX, distanceY, distanceZ);
    }
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
    // so its wording and position are a guess; `== 0`, `<= 0` and places after the gain statement give the same bytes.
    // Without it 0x8000A470 move $t2,$v0 keeps distance in $t1 instead, and the limit difference takes $t2 (score 230).
    if (otherLimit - flaggedLimit) {
    }
    // The distance can exceed otherLimit. US shifts the low word, then divides it as signed.
    gain = 0x7FFF - (s32)(((u32)otherLimit - (u32)distance) << 15) / (otherLimit - flaggedLimit);
    if (gain >= 0x191) {
        if (panOut != 0) {
            if (math_approximate_distance(x, z, 0, 0) >= 0x1F) {
                ratio = sqrtf((f32)(x * x + z * z));
                if (0.01f < ratio) {
                    ratio = (f32)x / ratio;
                }
                rounded = (s32)((f64)math_asin_lookup_main(ratio) * 40.74366543152521);
                value = rounded;
                if (z > 0) {
                    if ((s16)rounded < 0) {
                        value = -0x80 - (s16)rounded;
                    } else {
                        value = 0x80 - (s16)rounded;
                    }
                }
                value += rotation * 0.7111111f;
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
        if (gain < 0) {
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

f32 vector_dot(f32 *, f32 *);
f32 vector_magnitude(f32 *);
void vector_scale(void *, f32, void *);
s32 sound_get_attenuation(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);

s32 sound_get_path_attenuation(s32 index, s32 panX, s32 panY, s32 panZ, f32 rotation,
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
    GameSpatialPoint *point;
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
    count = gSpawnPathLengths[index];
    closest = -2;
    if (count == 0) {
        return 0;
    }
    previousDistance = bestDistance = 0x7FFFFFFF;
    point = gSpawnPaths[index];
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
    selectedX = gSpawnPaths[index][closest].x;
    selectedY = gSpawnPaths[index][closest].y;
    selectedZ = gSpawnPaths[index][closest].z;
    if (count >= 2 && bestDistance >= 0x6D61) {
        if (closest >= count - 1 || leftDistance < rightDistance) {
            closest--;
        }
        direction[0] = gSpawnPaths[index][closest + 1].x - gSpawnPaths[index][closest].x;
        direction[1] = gSpawnPaths[index][closest + 1].y - gSpawnPaths[index][closest].y;
        direction[2] = gSpawnPaths[index][closest + 1].z - gSpawnPaths[index][closest].z;
        relative[0] = distanceX - gSpawnPaths[index][closest].x;
        relative[1] = distanceY - gSpawnPaths[index][closest].y;
        relative[2] = distanceZ - gSpawnPaths[index][closest].z;
        dot = vector_dot(direction, relative);
        if (dot < 0.0f) {
            outside = 1;
        } else {
            lengthSquared = vector_magnitude(direction);
            lengthSquared *= lengthSquared;
            if (lengthSquared < dot) {
                outside = 1;
            }
        }
        if (outside != 0) {
            vector_dot(direction, relative);
            if (leftDistance < rightDistance) {
                closest++;
            } else {
                closest--;
            }
            direction[0] = gSpawnPaths[index][closest + 1].x - gSpawnPaths[index][closest].x;
            direction[1] = gSpawnPaths[index][closest + 1].y - gSpawnPaths[index][closest].y;
            direction[2] = gSpawnPaths[index][closest + 1].z - gSpawnPaths[index][closest].z;
            relative[0] = distanceX - gSpawnPaths[index][closest].x;
            relative[1] = distanceY - gSpawnPaths[index][closest].y;
            relative[2] = distanceZ - gSpawnPaths[index][closest].z;
            dot = vector_dot(direction, relative);
            lengthSquared = vector_magnitude(direction);
            lengthSquared *= lengthSquared;
        }
        if (lengthSquared != 0.0f) {
            if (dot < lengthSquared) {
                vector_scale(direction, dot / lengthSquared, direction);
            }
            selectedX = direction[0] + gSpawnPaths[index][closest].x;
            selectedY = direction[1] + gSpawnPaths[index][closest].y;
            selectedZ = direction[2] + gSpawnPaths[index][closest].z;
        }
    }
    return sound_get_attenuation(selectedX - panX, selectedY - panY, selectedZ - panZ,
                         rotation, selectedX - distanceX, selectedY - distanceY,
                         selectedZ - distanceZ, nearLimit, farLimit,
                         panOut, attenuationOut, distanceOut);
}

s32 sound_get_direction_pan(f32 x, f32 y, s32 offset) {
    s16 value;
    s16 mode;
    f32 ratio;
    s32 rounded;

    ratio = sqrtf(x * x + y * y);
    if (0.01f < ratio) {
        ratio = x / ratio;
    }
    mode = 0x80;
    rounded = (s32)((f64)math_asin_lookup_main(ratio) * 40.74366543152521);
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

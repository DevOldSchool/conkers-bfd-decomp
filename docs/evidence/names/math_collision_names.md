# Angles, transforms and collision

[Names and their evidence](README.md) · [GAME data](../data-layout/game_unit_data.md) · [GAME read-only tables](../data-layout/game_rodata_tables.md)

These US names await review. The angle routines include two families of
lookup tables and the separate rational approximation in `math_asin`.
The integer units differ between the tables.

## Angles and interpolation

In [fixed_inverse_trig.c](../../../src/game/math/fixed_inverse_trig.c), take the input at each
sample, including the repeated endpoints of the three ranges. All 130
entries differ by less than one unit from `acos(input / 32768) × 65536 / π`.
The wrappers in [clamped_inverse_trig.c](../../../src/game/math/clamped_inverse_trig.c) scale their
inputs by 32767. The [other table](../../../src/game/math/asin_lookup.c) stores
`floor(asin(i / 256) × 131072 / π)` for all 256 indices.

The [Rare library evidence](../libraries/libultrare_us_math_helpers.md)
identifies the exponential and logarithm helpers. The
[decoder link map](../../../config/game/us-sdk.ld) assigns the power
helper to the same address that the decoder uses for gain.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15048360` | `math_acos_clamped` | Clamps the input to ±1, scales to a signed 32767 range and converts the integer arccosine to radians. Used for the angle between quaternions. |
| `func_15048408` | `math_asin_clamped` | Same conversion using the signed arcsine result. |
| `D_80085EC0` | `gMathAcosCoarse` | The 61 samples from 0 to 0x7800, spaced 512 apart. |
| `D_80085F3C` | `gMathAcosFine` | The 64 samples from 0x7800 to 0x7FE0, spaced 32 apart. |
| `D_80085FBC` | `gMathAcosEnd` | The last five samples resolve the steep end of the curve, spaced eight apart. |
| `func_150485E0` | `math_acos_magnitude` | Selects one of the three tables by the magnitude and interpolates between neighbouring entries. |
| `func_15048664` | `math_acos_fixed` | Reflects the lookup about a half turn (0xFFFF) for a negative cosine. |
| `func_150486B8` | `math_asin_fixed` | Subtracts the same lookup from a quarter turn, reversing the subtraction for negative input. Returns a signed 16-bit angle. |
| `D_80098E00` | `gMathAsinTable` | The 256 samples give arcsine as a fraction of a quarter turn. |
| `func_150487E0` | `math_asin_lookup` | Scales a single sample to radians and applies the sign of the input. |
| `func_15048864` | `math_asin_byte` | Shifts the table sample by ten bits to give a byte angle, complementing negative results against 255. |
| `func_150488C8` | `math_asin_interpolated` | Blends successive samples, using 65535 for the final upper endpoint, and converts to signed radians. |
| `func_15048AD0` | `math_angle_difference_int` | Integer counterpart to math_angle_difference. Wraps the difference once in degrees, with a tie at −180. |
| `func_150498A4` | `math_catmull_rom_with_derivative` | Same cubic as math_catmull_rom. Writes 3at² + 2bt + c through the final pointer. The path code in path_racing_and_bots.c obtains both position and tangent this way. |
| `func_1504A400` | `math_pow` | Repeated multiplication or division for integer powers and exp(log(base) × exponent) otherwise. The MP3 decoder calls this address for gain. |
| `func_1504A5E0` | `math_tan` | Divides the sine by the cosine of the same argument. |

## Rational arcsine

The [rational approximation](../../../src/game/math/vector_math.c) uses one
coefficient pair for small inputs and the middle range, then a different
pair near the endpoints. The signs of the offsets follow the sign bit.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80085FD0` | `gMathAsinMaxInput` | The positive endpoint, also subtracted during range reduction. |
| `D_80085FD4` | `gMathAsinMinInput` | The negative endpoint, returning minus half pi. |
| `D_80085FD8` | `gMathAsinQuarterPi` | The positive offset for the middle range, about π/4. |
| `D_80085FDC` | `gMathAsinHalfPi` | Positive endpoint and offset near +1, about π/2. |
| `D_80085FE0` | `gMathAsinNegQuarterPi` | Negative counterpart for the middle range. |
| `D_80085FE4` | `gMathAsinNegHalfPi` | Negative endpoint and offset near −1. |
| `D_80085FE8` | `gMathAsinRootThreshold` | At this magnitude (about √3/2) the computation switches to the square root of (1 − abs(x)) / 2. |
| `D_80099020` | `gMathAsinNumerator` | Numerator coefficients used near zero and after the middle range reduction. |
| `D_80099038` | `gMathAsinDenominator` | Denominator coefficients for the same two branches. |
| `D_8009904C` | `gMathAsinEndNumerator` | Numerator coefficients used with the square root near either endpoint. |
| `D_8009905C` | `gMathAsinEndDenominator` | Denominator coefficients for that endpoint correction. The final word is unused. |

## Matrices and quaternions

The [rotation blend](../../../src/game/actors/actor_look_targets.c) converts two matrices
to quaternions, aligns their signs, interpolates and converts the result
back to a matrix. The [conversion and blend](../../../src/game/math/quaternion_math.c)
use the scalar at index 0.

The [scale constructor](../../../src/game/math/matrix_scale.c) still has its
existing rule exception and raw word parameters. Its callers pass the
three scale values as floats. This change preserves both declarations.
The four game variants at `0x15047390` through `0x15047B80`
now have [view matrix names](look_at_views_names.md).
Their declarations still differ from the SDK prototypes.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15043D90` | `matrix_scale_rotate_translate_fixed` | Scales each row of the rotation by its axis factor and sets the translation before converting to fixed point. |
| `func_15043F6C` | `matrix_scale_rotate_translate` | Calls the rotation and scale helper used with placement angles and scales in actor_attachments.c, then writes the translation and last column. |
| `func_150440A0` | `matrix_look_at_transform` | Builds side, up and backward rows by normalising vectors and cross products. Stores the eye position directly in row three, as seen for bones in actor_joint_chains.c. |
| `func_15049440` | `matrix_depth_in_bounds` | Transforms a point, tests depth and X/Y extents against the supplied bounds, then returns integer depth or zero. The actor scan in shot_first_hit.c consumes the result. |
| `func_150499A0` | `matrix_invert_affine` | Divides cofactors by the 3×3 determinant, then multiplies the negated translation by that inverse. |
| `func_15049C40` | `quaternion_align_sign` | Negates all four components of the second quaternion when the dot product is negative. |
| `D_80085FF0` | `gQuaternionNextAxis` | The 1, 2, 0 cycle selects the other axes after the largest diagonal element is chosen. |
| `func_15049CB8` | `quaternion_from_matrix` | Uses the trace plus one, falling back to the largest diagonal when the trace term is small. Writes the scalar first. |
| `func_15049EDC` | `quaternion_slerp` | Computes the angle from the dot product and weights each input by a sine ratio. Uses a linear blend near either pole. |
| `func_1504A140` | `quaternion_to_matrix` | Scales products by two over the norm squared and writes the 3×3 rotation using the scalar at index zero. |
| `func_150A7CB0` | `matrix_scale` | Writes three diagonal scale factors and a homogeneous one. Callers include the zone bounds builder and the shadow projection setup. |

## Trigger volumes

The [trigger update](../../../src/game/collision/collision_queries_and_triggers.c) dispatches through
`gTriggerVolumeTests` and `gTriggerVolumeActions`. The suffixes on the hit
callbacks identify the move index passed to
[`actor_take_hit`](../../../src/game/actors/actor_movement_combat_and_animation.c). The index in the
action table is a separate number.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150448D0` | `trigger_volume_create_following` | Allocates the test-1 volume and keeps pointers to the position and size. The effect in particle_emitters_and_sprites.c passes its position and X scale. |
| `func_15044964` | `trigger_volume_append` | Allocates and fills a node, then adds it to the tail of gTriggerVolumes or installs it as the head. |
| `func_15044B78` | `trigger_volume_test_player` | Test 0 rotates the offset from the first player by the box yaw and checks all three half extents. |
| `func_15044CE4` | `trigger_volume_test_following` | Test 1 reads the source position and takes all three extents from the source size divided by 32 before testing the player. |
| `func_15044D40` | `trigger_volume_apply_area_attack` | Test 2 calls area_attack_apply at the volume position with its depth and returns zero. |
| `func_15044DA0` | `trigger_volume_hit_player_5` | Action 1 calls actor_take_hit with move index 5 for the first player unless stunned or immune. |
| `func_15044DE8` | `trigger_volume_hit_player_4` | Action 2 uses move index 4 and also checks the cutscene state. |
| `func_15044E40` | `trigger_volume_hit_player_64` | Action 3 uses move index 0x40. |
| `func_15044E88` | `trigger_volume_hit_player_1` | Action 4 uses move index 1. |

## Vertical surface queries

In [collision_queries_and_triggers.c](../../../src/game/collision/collision_queries_and_triggers.c), a search scans candidate
surfaces. A find wrapper first tries the cached triangle. Return 0 from the
cached test means the search must run, 1 means the triangle covers the
point but its height is outside the interval, and 2 means a hit.

The [placed object query](../../../src/game/rendering/view_box_and_visibility.s) fills two index
lists. Objects with both kind bits clear go to the first list. The second
uses `KIND_SECOND_LIST`. The list scans consume counts already collected
by the caller. The skip argument is zero or one plus the object index.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504452C` | `collision_transform_triangle` | Translates three packed vertices by the origin and rotates their X and Z coordinates using the supplied coefficients. |
| `func_15044ED0` | `collision_search_level_ceiling` | Picks the lowest level surface at or above the point and tests the upper limit. |
| `func_150450CC` | `collision_search_level_ground` | Picks the highest level surface at or below the point and tests the lower limit. |
| `func_1504530C` | `collision_find_level_ceiling` | Tests the cached triangle first and calls the level ceiling search when its projection misses. |
| `func_15045384` | `collision_search_actor_ceiling` | Selects layer 3 and takes the lowest actor surface above or at the query. |
| `func_1504554C` | `collision_search_actor_ground` | Selects layer 3 and takes the highest actor surface below or at the query. |
| `func_15045780` | `collision_search_second_list_ground` | Collects both counts but searches only the second placed-object list for ground. |
| `func_15045800` | `collision_find_second_list_ground` | Tries the cached ground triangle before that second-list search. |
| `func_15045880` | `collision_scan_first_list_ceiling` | Builds vertices for D_800D37E0 and keeps the lowest surface at or above the point. |
| `func_15045AE4` | `collision_scan_first_list_ground` | Uses the same first list for the highest surface at or below the point. |
| `func_15045D48` | `collision_scan_second_list_ceiling` | Uses D_800D3830 for the upward search. |
| `func_15045F8C` | `collision_scan_second_list_ground` | Uses D_800D3830 for the downward search with a supplied object count. |
| `func_150461D0` | `collision_search_placed_object_ceiling` | Combines both placed-object lists, preferring the lower of two valid ceilings. |
| `func_15046460` | `collision_search_placed_object_ground` | Combines both placed-object lists, preferring the higher of two valid floors. |
| `func_150466F8` | `collision_search_ceiling` | Combines the placed-object and level ceiling searches. |
| `func_15046C00` | `collision_find_ceiling` | Tests the cached triangle before the combined ceiling search. |
| `func_15046D00` | `collision_search_ground_with_actors` | Combines collision_search_ground with the layer 3 actor search. |
| `func_15046F84` | `collision_find_ground_with_actors` | Tests the cached triangle before searching ground including actor surfaces. |
| `func_150470B0` | `collision_test_known_ceiling_triangle` | Reuses the projected triangle when its height falls between the point and the upper limit. Mirrors collision_test_known_triangle. |
| `func_150472C0` | `collision_hit_from_ray` | Copies a shot ray result into the surface hit record, including the triangle and placed object. Type 1 sets all three validity bits. |

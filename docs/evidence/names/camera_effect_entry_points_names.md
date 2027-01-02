# Camera modes, effect cleanup and tuning defaults

[Names and their evidence](README.md)

These US names await review.

The US hooks take their names from the calls that use them. For the
distance timer and the tuning default the caller evidence comes from
earlier builds. The names describe the observed behavior.

## Camera movement and view

The four instructions of the distance stub appear six times in each
build. Its neighbors identify the copy. The keep-out routine has a
unique 34-instruction opcode sequence and the view matrix routine has
one of 317 instructions. The only function between them is the same
return at US 0x1512C47C and debug 0x151312E8.

In the debug build, calls in the face-point and follow modes identify
0x15129948 as [camera_update_distance](../../../src/game/camera/camera_camera.c).
It saves the camera in `s0`. At 0x1512A050 it subtracts the frame ticks
from the byte at camera offset 0x5FA. If the low byte is zero it passes
the camera to 0x151312E8 at 0x1512A06C, resetting the timer to 60 in the
delay slot. This offset describes the debug layout only.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1512C200` | `camera_before_swim_mode_noop` | The [camera update](../../../src/game/camera/camera_camera.c) passes the camera after updating zoom and before checking swim mode. |
| `func_1512C47C` | `camera_distance_timer_stub` | The [US stub](../../../src/game/camera/camera_obstacle_scan.c) returns 1 and has no known US caller. In the debug build, the distance update calls the same stub with the camera when its byte timer reaches zero. |
| `func_1512D380` | `camera_mode_400000_noop` | The 0x400000 arm of `camera_run_exclusive_mode` calls this with the camera before updating the special flags and finishing the update. |
| `func_1512D368` | `camera_view_matrix_noop` | Both calls are in [camera_build_view_matrix](../../../src/game/camera/camera_view_animation.c). One follows the stretch for mode bit 0x80000. The other precedes the final rotation check. |

## Effects and cutscenes

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F9788` | `damage_stages_before_free_noop` | Both [damage stage cleanup paths](../../../src/game/zones/damage_release_and_cutscene_gun.c) pass their timer here before forwarding it to immediate or deferred cleanup. |
| `func_150238D0` | `cutscene_after_path_measure_noop` | In [cutscene_start](../../../src/game/cutscenes/cutscene_tracks.c) the empty call follows the loop over `cutscene_measure_path` and precedes the change of cutscene state to 1. |
| `func_1517A394` | `tumbling_strip_pass_display_list` | [tumbling_strip_draw_setup](../../../src/game/effects/scenery/tumbling_strips.c) passes the display list through this function for kinds 0x0C and 0x59. The return value is the unchanged list. |

## Tuning defaults

The [beta index](../../beta-evidence.md) finds two identical returns after
`tuning_value_midpoint`. Their bodies alone cannot distinguish the pair.
The complete 84 bytes of all three functions occur together once in each
GAME image, at US 0x151422C0, debug 0x15146BF0 and ECTS 0x15130E70.
The midpoint and the function immediately after the pair are both strong
correlations.

The first return is `tuning_value_get`. Its sixth argument is a source
path in all 16 US, 17 debug and 19 ECTS calls. The second return has no
direct US caller. In ECTS, the calls to 0x15130EA8 pass a setting label
in the second argument, a `#define` format in the sixth and the source
path and line in the next two slots. See the call at 0x150B6C64, for
example. Thirteen calls come from the bee cavern effect, six from trails
and four from the sight effect. The name describes the default returned
by the US body. It does not imply any file output or extend its signature.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151422F8` | `tuning_define_default` | The [US function](../../../src/game/effects/ground_effects_and_render_helpers.c) returns the fifth argument. In all 23 ECTS calls to the corresponding entry, that value falls between the signed bounds in the third and fourth arguments. The sixth argument is a define format. |

# Liquid column events, motion and contact

[Names and their evidence](README.md)

These US names await review.

[The zone initializer](zone_bobbing_names.md) selects type 12, subtype 10. The [timed handler](flame_camera_blood_names.md) receives events 0x17, 0x18 and 0x23 by column ID. The two senders accept 0 through 3. Event 0x17 enables the zone after the allocation attempt even if creation returns zero. On 0x18 the trail stops sampling. The handle and the enabled zone persist until the release event, 0x23.

The source fields at 6 and 8 match Zone.halfWidth and Zone.height. The first sets the X and Z amplitudes and the width oscillation. The second raises the spawn position above the zone's Y, which is the floor in the first update. In each 0x1C byte point the float at 0x10 scales the two lateral vertex offsets and the one at 0x18 feeds texture T. The trailing byte selector at 0x4C of the payload chooses one of three texture sources.

## From zone to trail

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151CD35C` | `liquid_column_send_start` | The script and cutscene paths pass an ID. Sends timed event 0x17, the branch that calls liquid_column_create. |
| `func_151CD394` | `liquid_column_send_stop` | Same bounds and ID packet, sending 0x18 to liquid_column_stop. |
| `func_151CD674` | `liquid_column_update_points` | Trail first update 9 integrates Y with acceleration minus 0.255 per time unit squared and clips at the zone floor. A stopped column with fewer than two points expires. |
| `func_151CD7BC` | `liquid_column_emit` | Trail second update 9 adds points at the top. It advances two lateral oscillations, the width and texture T and keeps one free slot in a 35 point ring. |
| `func_151CDB94` | `liquid_column_fade` | Ends of the column fade with height. Third update 7 scales alpha over the first 19.7 percent and final 10 percent of the span. |
| `func_151CDE20` | `liquid_column_draw` | Trail draw 9 uses view yaw, each point's half width and a pair of vertices across the strip. |
| `D_800AAEE0` | `gLiquidColumnTextureSources` | Source indices 25, 26 and 192. The draw callback uses the same entry for the source pointer and render key. |
| `D_8009083C` | `gLiquidColumnTextureIds1` | Column selector 1 leads to source 26 and frame 0xE36. |
| `D_80090B24` | `gLiquidColumnTextureIds2` | Column selector 2 leads to source 192 and frame 0x405. |

## Contact and release

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151CE634` | `liquid_column_find` | Searches both trail classes in both groups for callback set 11 and a matching column ID. |
| `func_151CE51C` | `liquid_column_check_actor` | Zone case 10. An active column tests the cylinder top against the oldest point. A stopping column tests the bottom against the newest. Both can issue hit 0x60019. |
| `func_151CE49C` | `liquid_column_free_later` | Trail release set 11 sends timed event 0x23 with the column ID before trail_effect_free_later. |
| `func_151CE4DC` | `liquid_column_free` | The same notification precedes trail_effect_free in the immediate release path. |

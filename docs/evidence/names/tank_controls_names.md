# Tank controls and turret aim

[Names and their evidence](README.md)

These US names await review.

The [state table](../../../src/game/actors/actor_and_player_updates.c) gives the three actor state indices
for the [updates and their helpers](../../../src/game/actors/tank_controls_and_immune_states.c). The
[model list](../../../config/model-inspection.json) identifies bank 01
entries 40 and 119 as tank variants. Both IDs reach the late view
mask and the braking branch of state 30.

## Steering and aim

The heading helper also serves automatic aiming. The pitch correction
is an input to a feedback step, scaled by 0.001. For positive
discriminant and a positive flight time it subtracts the predicted
horizontal travel from the requested range, floored at 100. When
the discriminant is nonpositive, it uses an angular correction instead.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150ED748` | `tank_update` | State 30. Reads driver input and item state, applies acceleration and steering, scrolls two tracks, adjusts turret yaw and pitch and selects braking effects on models 0x28 and 0x77. |
| `func_150ED578` | `tank_hide_in_first_person` | The late actor update calls this for models 0x28 and 0x77. With button 0x10 held in first person it adds the controller's camera bit to forcedHiddenViews. |
| `func_150ED638` | `tank_scroll_tracks` | The caller adds and subtracts its change of facing from the drive speed. The helper clamps both results to ±45 and scrolls two textures. It swaps sides and changes the width for models other than 0x28. |
| `func_150ED1D0` | `tank_angle_delta` | Wraps the second angle minus the first to a signed difference in degrees. A difference of exactly 180 stays positive. |
| `func_150ED234` | `tank_relative_yaw` | Subtracts the bearing to the target from the tank's yaw using that signed convention. The bearing adds a quarter turn to the heading before conversion to degrees. |
| `func_150ED298` | `tank_pitch_correction` | Used to adjust turretPitch. Estimates the shortfall at target height for speed 148.25 and gravity -2.5. With a joint matrix it derives the origin and pitch from joint 3. |

## View and movement states

The radar code in [hud_gauges_timer_and_radar.c](../../../src/game/ui/hud_gauges_timer_and_radar.c)
selects the same camera-dependent player for state 37. State 37 also
clears `Actor.teamPlusOne`. Event command 0x7D stores the team plus
one in this byte. The radar checks for zero and subtracts one to get
the team. `player_respawn` saves and restores the byte.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EEC84` | `actor_update_immune_aim_view` | State 37. Uses draw type 3, no collision radius and full immunity. Enters aim for player one in view 3 and player zero in the other views, hides that player's model and flashes the view on a hit. |
| `func_150EEDA8` | `actor_update_immune_scripted_movement` | State 35 sets draw type 3, zero collision radius and full immunity before invoking the shared scripted movement update used by states 2 and 17. |

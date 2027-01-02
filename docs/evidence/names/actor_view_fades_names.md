# View fades and actor positioning

[Names and their evidence](README.md)

These US names await review.

[Actor](../../../include/types.h) names the fixed offsets read in
[actor_movement_combat_and_animation.c](../../../src/game/actors/actor_movement_combat_and_animation.c). The reset and the
update use byte pointers. Compare the stores to the named accesses
in `actor_fade` and `actor_get_view_opacity`.

## View fades

Offset 11 begins four bytes of `viewOpacity`. In `viewFadeFlags`
at 15, bit i selects fading out in view i. Bit i + 4 makes the
next change immediate. Mode 10 sets this high bit. The view update
steps by 50 or jumps to the target on a camera snap. The getter
multiplies by the actor opacity and shifts by eight except that
255 times 255 gives 255. The [draw code](../../../src/game/actors/actor_draw_and_pose.c)
also copies view flags from a parent.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150615DC` | `actor_reset_opacity` | Writes 255 at offsets 7, 8 and 11 through 14 and clears 9, 10 and 15. Called at spawn and when resetting actors. |

## Position

At offsets 0x1BC to 0x1C0, `jointPointX`, `jointPointY` and
`jointPointZ` fall back to the actor position when the model ID
is 255, the matrices are absent or they have been converted to
fixed point. A zero offset or a zero length selects the translation
itself. The stores establish a point but give no anatomical name.

The water routine reads 0x118 and 0x11C, the current and previous
water heights. The caller tests bit 0x20000 after updating flotation.
Changes larger than 30 in either direction do not move the actor.
On the [model descriptor](../../../include/types.h), byte 0x27
is the matrix index (`jointPointIndex`). Signed halfword 0x14
is the distance along the normalized Y axis (`jointPointOffset`).
Both names describe this use only.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15060BE0` | `actor_update_joint_point` | Scales the joint's second row to a model distance times actor Y scale. Adds the translation and writes three signed halfwords. |
| `func_15056258` | `actor_follow_water_height` | Adds a fraction of the change in water height to actor Y and saves the new height, including on early returns. |

## Contact

See the two calls from the
[player](../../../src/game/players/player_movement_and_slopes.c) and
[object](../../../src/game/actors/rideable_actor.c) code and the
[fire implementation](../../../src/game/effects/actors/actor_impact_effects.c).
The target must have an extension with byte 0x1AC clear.
The caller passes 1 for damage.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15060B70` | `actor_play_landing_sound` | The landing branches select 0x1B8 or 0xA7 by material and play it on channel two with fixed volume and distances. |
| `func_15063168` | `actor_burn_touching_players` | Walks players and bots in the touch mask, excludes the source actor and requests damaging impact fire for eligible targets. |

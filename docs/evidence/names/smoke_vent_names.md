# Smoke vents, ground vapor and their drop bursts

[Names and their evidence](README.md)

These US names await review.

[Cutscene command 0x1B](../../../src/game/cutscenes/cutscene_events.c), mode 0,
takes two paths to [smoke_vent_create](../../../src/game/effects/particles/smoke_vent_emitter.c).
Value 3 enables both the initial burst and the three-entry color
choice. Value 4 disables both. The creator keeps the switches
separate. It passes the scene index as the event key.

## Timed vapor and smoke

[Timed callback slots](../../../src/game/effects/timed_effects.c) 91 and 32
update the vent and [ground vapor](../../../src/game/effects/windmill_and_cutscene_effects.c).
Each emits while its counter is strictly greater than one.
Both use sprite update 22. Follow SpriteSway through
[sprite_apply_horizontal_sway](../../../src/game/effects/sprite_effects.c)
to offset X and Z. The float at 0x0C damps velocity.
[The ground sampler](../../../src/game/effects/ground/joint_strands_and_ground_tracks.c) starts
at the top of the zone and tests down to its base.

## Drop burst layout

The first eight bytes give yaw and pitch bases and ranges.
[liquid_drop_emit](../../../src/game/effects/particle_spread_and_emission.c) receives the
rest at the position, with the count at offset 12 relative to
that position. At 0x18 and 0x1C relative to the start of the
burst the floats give the length of the initial velocity.
The floats at 0x24 and 0x28 set the fourth argument of
[liquid_drop_create](../../../src/game/effects/liquids/liquid_effects.c), gravity.
The tests at 0x3C and 0x44 control landing checks and bounce.
Byte 0x40 enables wobble. Byte 0x38 is written by the emitters
but has no read in this path.

Compare the vent with the two wound sprays, the
[health pickup](../../../src/game/players/sway_pickup_and_money_effects.c),
[joint 5](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c) and both
[cutscene spray sites](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c).
The joint 5 declaration puts the angles in an array. Its old
field numbers counted from the position.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151DC6A0` | `smoke_vent_create_initial_burst` | Called before the timer when the vent requests a flash. Creates a muzzle flash sprite, liquid drops, a light and a white view flash. |
| `D_800D9860` | `gGroundVaporHit` | Ground query result for ground_vapor_create_near_camera. Its height replaces the sampled Y before the timed effect is allocated. |

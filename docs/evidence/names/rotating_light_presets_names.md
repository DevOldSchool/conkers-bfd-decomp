# Rotating light presets and zone 25 switches

[Names and their evidence](README.md)

These US names await review.

[Zone type 22](../../../src/game/zones/zone_effect_setup.c) allocates six light
effects at one point. The timer gets a 0x48-byte record with the
position at 0, three angles at 0x0C, three angular velocities at
0x18 and six child pointers at 0x24. The last fields are the range
factor at 0x3C, zone pointer at 0x40 and enable bit at 0x44.

[Timed effect 46](../../../src/game/effects/lighting/rotating_lights.c) adds each angular
velocity times the time step to the corresponding angle. Each
rotated vector goes to a ray test. A hit places the child at the
returned XYZ and scales the range by the fourth float returned.
A miss disables that child. The off state disables all existing
children and leaves the angles unchanged.

## Six directions and three motion presets

[Effect command 28](../../../src/game/events/event_effect.c) accepts mode 5
and checks that the preset index lies between 0 and 2. The command
sends the address of [the selected row](../../../src/game/data/game_data_800A08F0.c).
The separate array after the active colours has the same layout.
Its intended use is unknown. See [the data review](../data-layout/game_data_files.md).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A08F0` | `gRotatingLightDirections` | The six local vectors point along positive and negative Y, X and Z in that order. Each has length ten. |
| `D_800A0938` | `gRotatingLightColors` | The zone initializer gives the Y pair red, X pair green and Z pair blue. The end arena overrides all six with red. |
| `D_800A094C` | `gLightUnusedColorPairs` | Six more RGB triples in pairs of red, white and yellow. The layout review found no reader or pointer to this table. |
| `D_800A0960` | `gRotatingLightPresets` | Three rows of angular velocity and range scale. Event 0x32 copies the two fields and leaves the origin alone. |

## Paired switches

[Effect actions 49 and 44](../../../src/game/events/event_effect.c) call
[these switches](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c). The first also
runs from [script action 13](../../../src/game/cutscenes/cutscene_events.c).
Timer event slot 41 applies 0x30 and 0x31 only on pointer equality
with the source zone. Slot 65 sets the ambient pulse to tick 30
on 0x4D and clears the tick on 0x4C. The two switches change
different groups in addition to group 8.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150FAD28` | `level_enable_zone_25_lights` | Enables light group 8, disables 11 and sends 0x30 with the zone pointer followed by 0x4D for the ambient pulse. |
| `func_150FAD78` | `level_disable_zone_25_lights` | Disables light group 8, enables 7 and sends 0x31 with the same pointer followed by 0x4C to stop the pulse and set black ambient light. |

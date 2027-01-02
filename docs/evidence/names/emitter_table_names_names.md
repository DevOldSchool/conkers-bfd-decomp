# Smoke, spray and sprite choices

[Names and their evidence](README.md)

These US names await review.

The [smoke creator](../../../src/game/placed_objects/placed_object_smoke.c) writes the object index, object, spatial leaf and zero accumulator into the 16 bytes behind a TimedEffect. Its update tests the leaf mask and counts particles with that accumulator. The [spray creator](../../../src/game/effects/liquids/transport_spray.c) saves the owner's unique_id with the pointer, which the updater checks before it emits. The joint pair uses its own inline owner link. These paths distinguish the three records even though they run through the same timer machinery. [Joint dust creation](../../../src/game/effects/ground/joint_dust_pair.c) copies a 12-byte record ending in a zero float, read at link.accum by the updater. The byte at offset 0xC of the effect is passed on as the eventKey of each sprite. [Timer creation](../../../src/game/effects/timed_effects.c) forwards the corresponding argument to effect_create.

## Smoke and dust

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A0FE4` | `gSmokeEmitterOrigins` | The [smoke emitter](../../../src/game/placed_objects/placed_object_smoke.c) transforms two points for each of object IDs 247 and 246. The first goes straight into the sprite position. |
| `D_800A0FFC` | `gSmokeEmitterAimPoints` | The second transformed point minus the origin gives the emission vector. The table contains points in object space. |
| `D_8008FAD0` | `gJointDustLeftOffset` | The [pair update](../../../src/game/effects/ground/joint_dust_pair.c) copies this vector into leftOffset and applies joint matrix 32. |
| `D_8008FADC` | `gJointDustRightOffset` | The same three numbers live at a separate address. The right path applies joint matrix 25. |

## Spray and random choices

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009F860` | `gTransportSprayRates` | The [transport spray update](../../../src/game/effects/liquids/transport_spray.c) adds a rate times gFrameTimeStep to the accumulator and subtracts one for each spawn. Only the big branch uses the table here. |
| `D_8009F868` | `gTransportSpraySpreads` | random_fraction scales this term before it is added to the base rate at the same index. |
| `D_8008A160` | `gRandomColorPalettes` | [color_palette_random](../../../src/game/effects/ground_effects_and_render_helpers.c) selects one of four RGB triples with the low two bits of random_u32 in the specified row. There are nine rows. |
| `D_800A2F84` | `gPlacedGroupPanSounds` | [Group visibility](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) chooses two distinct IDs from this triple and calls sound_play_with_pan with 0xA and 0x36 after a centered sound. |

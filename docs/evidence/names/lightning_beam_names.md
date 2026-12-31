# Lightning beam links and child effects

[Names and their evidence](README.md)

These US names await review.

[lightning_beam_create](../../../src/game/effects/beams/lightning_beam.c)
builds a beam with update 29 and callback set 7. Its payload
starts at 0x110. The first two eight-byte records contain the
source and target pointers and keys. The slot byte at offset
0x0D occupies the first spare byte of the second owner record.
The update checks both keys against actor unique_id. It uses
separate phases for width and alpha.

The two bolt pointers, spark emitter, flare and point light
occupy five consecutive words at 0x12C through 0x13C in the
parent. Their release paths identify those same offsets
independently. The update sets flag 1 when the direction from
the joint to the target normalizes successfully. The child
updates read that flag.

## Parent and joint tables

[beam_effect_send_event](../../../src/game/effects/quad_and_beam_effects.c)
reaches the [handler](../../../src/game/effects/beams/lightning_beam_events.c)
through the mapping of set 7 to event index 5. The stop packet
contains the actor pointer, unique ID and slot in that order.
The [wider pair of points](unused_table_values_names.md#mirrored-points)
has no known reader. The name describes its shape and location.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EF7B0` | `lightning_beam_free_later` | Destroys the two bolts, timed emitter, flare and light if present and queues the beam for release. Beam free-later slot 7. |
| `func_150EF860` | `lightning_beam_free` | Releases those same five children immediately before beam_effect_free. Beam free slot 7. |
| `func_150EF910` | `lightning_beam_event` | Event 0 checks the source, 0x2D exchanges both owners and 0x43 also tests the slot from actor_stop_lightning_beam. |
| `func_150F0A24` | `lightning_beam_emit_trails` | The firing path passes the transformed start point to this colored_trail_emit burst with white base and fade colors. |
| `D_800A15F0` | `gLightningBeamStartOffsets` | The two starts at X -78 and 78 position both the firing light and the beam. |
| `D_800A1620` | `gLightningBoltOffsets` | Bolt update transforms these points 20 units above the beam starts and subtracts the start position. |
| `D_800A1638` | `gLightningBeamJoints` | Joints 22 and 26 are indexed by slot at firing and by both the parent and bolt updates. |
| `D_800A163C` | `gLightningBeamHiddenParts` | The fire and update paths test the corresponding hiddenParts bits 0x40 and 0x20. |

## Bolt attachments

The [bolt dispatcher](../../../src/game/effects/beams/lightning_bolts.c)
keeps the update selector separate from its release and event
selectors. Each bolt receives one 16-byte attachment.
[Unlink](../../../src/game/effects/beams/lightning_bolt_release.c) reads its parent
pointer at 8 and the index at 12. The two indices are assigned
in the creation loop.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EFA4C` | `lightning_beam_bolt_update` | Bolt update 0 copies the beam endpoints, distance and reciprocal, then computes a relative joint offset when the parent direction is valid. |
| `func_150F07E4` | `lightning_beam_bolt_event` | Bolt event 1 follows the attachment pointer at 0x60 to check the owner for destruction and exchange. |
| `func_150F0260` | `lightning_beam_bolt_free_later_hook` | Bolt free-later entry 1 calls the unlink routine. The enclosing release function handles the object. |
| `func_150F0280` | `lightning_beam_bolt_free_hook` | Bolt free entry 1 calls the same unlink routine. |
| `func_150F02A0` | `lightning_beam_bolt_unlink` | Uses the parent pointer and index from the bolt attachment to clear the word at 0x12C plus four times the index. |

## Flare and light

[Construction and update](../../../src/game/effects/beams/lightning_beam_sparks_and_flare.c)
place the flare parent at offset 8 of a payload following the
0x170-byte FlareBeamEffect. The texture pointer aliases the
last [drop texture entry](../../../src/game/effects/liquids/liquid_effects.c).
The flare's placement follows its parent regardless of where
the texture lookup lives.

The [timed emitter](../../../src/game/effects/timed_effects.c) uses
tick 34 and release 32. Its payload consists of a parent
pointer and a fractional spark count. The [unlink operations](../../../src/game/effects/beams/lightning_sparks_and_flare_release.c)
and [light cleanup](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c) clear
the respective parent slots before releasing the effects.
[colored_trail_create](../../../src/game/effects/trails/colored_trails.c)
copies 0x3C bytes from the spark configuration. The updater
uses the first float as width, the next three as velocity and
the fifth as gravity. The renderer reads the first RGB triple
as the second color. This matches ColoredTrailMotion
through its two signed callback indices at offsets 56 and 57.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150EFEC8` | `lightning_beam_flare_create` | Creates a flare with beam update 30, release selector 10 and a 12-byte owner, slot and parent record. |
| `func_150F00EC` | `lightning_beam_flare_update` | Places the flare along 500 units of parent direction when active and clears flags 2 and 4 otherwise. |
| `func_150F088C` | `lightning_beam_flare_event` | Flare event 10 destroys on a matching owner address or key and updates the owner on exchange. |
| `func_150F0328` | `lightning_beam_flare_free_later` | Flare free-later entry 10 clears the parent flare pointer before the general release. |
| `func_150F0354` | `lightning_beam_flare_free` | Flare free entry 10 clears the same pointer before immediate release. |
| `func_150F0380` | `lightning_beam_flare_unlink` | Reads the parent at 0x178 in the flare and clears its slot at 0x138. |
| `func_150F0198` | `lightning_beam_light_create` | Allocates a light with callback set 33, timer 300 and a four-byte parent payload. |
| `func_150F0390` | `lightning_beam_light_free_later` | Light free-later entry 33 unlinks the light before calling light_effect_free_later. |
| `func_150F03BC` | `lightning_beam_light_free` | Light free entry 33 unlinks the light before calling light_effect_free. |
| `func_150F03E8` | `lightning_beam_light_unlink` | Reads the parent immediately after LightEffect and clears its slot at 0x13C. |
| `D_8008FD00` | `gLiquidDropTextureCallback12` | The flare reads this fixed pointer. It is entry 12 of gLiquidDropTextureCallbacks, liquid_pick_drop_texture_kind_12. |

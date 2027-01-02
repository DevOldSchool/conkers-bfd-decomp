# Model resources, scaling and impact motion

[Names and their evidence](README.md)

These US names await review.

[Model effect creation](../../../src/game/effects/model_effects.c)
copies 0x7C bytes to offset 0x10. Compare the offsets in the
[parameter and effect declarations](../../../include/game_effects.h).
The model index at 0x56 becomes the halfword at 0x66. The
constructor stores the resource node at 0x8C and the ground hit
at 0x110.

## Model resources

The first user looks up the model index in the
[asset table](../../../src/game/data/game_data_800A3880.c).
A model retained by keepLoaded keeps one user. Otherwise the
final release reads the texture list and unlinks the node.

[Matrix slots 0 and 2](../../../src/game/effects/model_effects.c) take
their first two factors from 0x18 and 0x1C. The
[matrix builders](../../../src/game/effects/ground_effects_and_render_helpers.c) multiply rows
X and Z by the first factor and row Y by the second. Slot 0
also applies three independent column factors. The light mode
at 0x7A reaches effect_draw_lights, which distinguishes actor
lights, level lights and the effect's own lights.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A3880` | `gModelResourceAssetIndices` | The model index selects one of 233 bank 9 asset IDs before relocation. |
| `D_800DC640` | `gModelResourceTextureLists` | The loader writes a list pointer at four times the index. On release the same slot supplies the texture list. |

## Contact and recovery

[The second placed-object scan](../../../src/game/collision/collision_queries_and_triggers.c)
writes active value 3. The model collision path sets bit 1 for
this result and skips callback zero. No nonzero handler is
identified. The usual ground path sets bit 0 for active 1 or
for active 2 with surface flag 1. A wall hit sets bit 2.

The moving model uses its ground offset in the floor test and
for both collision dimensions of an [actor-shaped probe](../../../include/types.h).
Speed above one with flag 0x10 allows the ground or wall branch
to record speed, reciprocal speed, origin and bits 3 or 4.
The wall path records an angle from the probe displacement.

Impact update advances the byte phase by the integer part of
576 times reciprocal speed per tick. Its amplitude includes
one minus the bounce factor. The ground response shortens Y
and widens X and Z. The wall response reverses these factors
and moves the model horizontally. The ordinary secondary update
can still run.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80089970` | `gModelEffectSecondListCallbacks` | Selected on a ground hit with active equal to 3. The only defined slot is null. |
| `D_80089988` | `gModelEffectImpactCallbacks` | When flag 0x10 and at least one contact phase bit are set, this table supplies the primary update. |
| `func_151332DC` | `model_effect_update_impact` | Slot zero changes the axis scales and position for the first half of a sine wave. It restores the origin and clears both phase bits on the other half. |

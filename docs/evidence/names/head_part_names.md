# Head part masks, models and fragment bursts

[Names and their evidence](README.md)

These US names await review.

The [head routines](../../../src/game/effects/blood.c) share
the profile number with actor_get_fragment_effect_profile_index.
The same actor can lose a whole head or emit selected parts.
For the whole head, the profile supplies the main model. The
three extra lists use the profile addresses 0x800A4018, 0x800A4028
and 0x800A4038, at indices 4, 5 and 6 respectively.

## Whole head and extra models

At offset 0x56 the [creation record](../../../include/game_effects.h)
holds the model index. The [constructor](../../../src/game/effects/model_effects.c)
uses this index for the model resource. The extra models reuse
the rest of the packet, including the motion of the main head.
The attachment kinds select one model. The hidden part masks
can select several.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A4118` | `gUgaBugaHeadAttachmentKinds` | Profile 4 tests attachments 118, 119 and 120 in order. Only the first match supplies an extra model. |
| `D_800A4124` | `gUgaBugaHeadExtraModels` | The three choices 132, 131 and 130 go to the model index at offset 0x56 of the spawn record. |
| `D_800A4130` | `gBrownHatHeadHiddenMasks` | Profile 5 checks four hiddenParts bits. |
| `D_800A4140` | `gBrownHatHeadExtraModels` | Each clear bit allows one of models 135 through 138. |
| `D_800A4150` | `gBonnetHeadHiddenMasks` | Profile 6 checks bits 1 and 3. |
| `D_800A4158` | `gBonnetHeadExtraModels` | The corresponding models are 141 and 139. |

## Attached and flying parts

Each bit in the selected mask represents one pair of model
indices. The attached part receives a single payload byte of 12.
[Matrix slot 5](../../../src/game/effects/model_effects.c) copies that
joint's matrix. For the complementary bits the constructor uses
an offset transformed through the same joint, velocity and spin.
Matrix slot 2 builds the moving model's transform.

The attached set is requested before the checks for a missing
joint array or all four views hidden. Those checks can suppress
the flying set. Ground slots 8 and 9 handle the whole head and
the flying parts respectively. Each adds the first float of
the record to ground height and scales linear and angular
velocity by the second.
The two scale arguments reach
[matrix_build_fixed](../../../src/game/effects/ground_effects_and_render_helpers.c). Its
first factor multiplies rows X and Z and its second multiplies
row Y. The separate vector called scale in the packet also
holds the liquid selector for the landing callbacks.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A4160` | `gSoldierHeadPartMasks` | Profiles 3, 5 and 6. One of 6 masks selects which of the 4 parts follow the joint. |
| `D_800A4168` | `gSoldierHeadAttachedModels` | Profiles 3, 5 and 6. Set bits select the models passed to matrix callback 5. |
| `D_800A4178` | `gSoldierHeadFlyingModels` | Profiles 3, 5 and 6. Clear bits select the models passed to matrix callback 2. |
| `D_800A4188` | `gSoldierHeadPartOffsets` | Profiles 3, 5 and 6. Joint 12 transforms each selected point to a starting position. |
| `D_800A41C4` | `gTedizHeadPartMasks` | Profiles 2 and 15. One of 4 masks selects which of the 4 parts follow the joint. |
| `D_800A41C8` | `gTedizHeadAttachedModels` | Profiles 2 and 15. Set bits select the models passed to matrix callback 5. |
| `D_800A41D8` | `gTedizHeadFlyingModels` | Profiles 2 and 15. Clear bits select the models passed to matrix callback 2. |
| `D_800A41E8` | `gTedizHeadPartOffsets` | Profiles 2 and 15. Joint 12 transforms each selected point to a starting position. |
| `D_800A4218` | `gWeaselRockHeadPartMasks` | Profiles 1, 12 and 13. One of 3 masks selects which of the 3 parts follow the joint. |
| `D_800A421C` | `gWeaselRockHeadAttachedModels` | Profiles 1, 12 and 13. Set bits select the models passed to matrix callback 5. |
| `D_800A4228` | `gWeaselRockHeadFlyingModels` | Profiles 1, 12 and 13. Clear bits select the models passed to matrix callback 2. |
| `D_800A4234` | `gWeaselRockHeadPartOffsets` | Profiles 1, 12 and 13. Joint 12 transforms each selected point to a starting position. |
| `D_800A4278` | `gConkerHeadPartMasks` | Profiles 0 and 7. One of 6 masks selects which of the 4 parts follow the joint. |
| `D_800A4280` | `gConkerHeadAttachedModels` | Profiles 0 and 7. Set bits select the models passed to matrix callback 5. |
| `D_800A4290` | `gConkerHeadFlyingModels` | Profiles 0 and 7. Clear bits select the models passed to matrix callback 2. |
| `D_800A42A0` | `gConkerHeadPartOffsets` | Profiles 0 and 7. Joint 12 transforms each selected point to a starting position. |
| `D_800A42D0` | `gZombieHeadPartMasks` | Profiles 8 and 9. One of 3 masks selects which of the 2 parts follow the joint. |
| `D_800A42D4` | `gZombieHeadAttachedModels` | Profiles 8 and 9. Set bits select the models passed to matrix callback 5. A second row is selected for the dark suit. |
| `D_800A42E4` | `gZombieHeadFlyingModels` | Profiles 8 and 9. Clear bits select the models passed to matrix callback 2. A second row is selected for the dark suit. |
| `D_800A42F4` | `gZombieHeadPartOffsets` | Profiles 8 and 9. Joint 12 transforms each selected point to a starting position. A second row is selected for the dark suit. |
| `D_800A4324` | `gGreggHeadPartMasks` | Profile 16. One of 3 masks selects which of the 2 parts follow the joint. |
| `D_800A4328` | `gGreggHeadAttachedModels` | Profile 16. Set bits select the models passed to matrix callback 5. |
| `D_800A4330` | `gGreggHeadFlyingModels` | Profile 16. Clear bits select the models passed to matrix callback 2. |
| `D_800A4338` | `gGreggHeadPartOffsets` | Profile 16. Joint 12 transforms each selected point to a starting position. |
| `D_800A41B8` | `gSoldierHeadExtraOffset` | Only profile 3 adds model 72 at this point after the ordinary flying parts. |

## Smaller bursts

The [emission loop](../../../src/game/effects/particle_spread_and_emission.c) chooses
a random index for each model. It uses that index again to
scale the size. The model count argument is the length of
the list. The burst's base count and inclusive range determine
the number of requests. The [one-entry burst](../../../src/game/levels/war_update_and_hit_fragments.c)
uses the same loop.
The last flag before the event key requests retention of the
model resource. The constructor can still clear keepLoaded in
specific levels and in multiplayer.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A4260` | `gLargeBitModels` | A single choice, model 57. |
| `D_800A4264` | `gLargeBitScales` | The single multiplier is one. |
| `D_800A4268` | `gSmallBitModels` | Models 57 and 101 are chosen by the same random index used for size. |
| `D_800A4270` | `gSmallBitScales` | Size multipliers one and four for the two choices. |
| `func_151036B4` | `fragment_model_226_burst` | The hit and head routines request 8 to 12 instances of model 226. The effect also appears with profile 17. |
| `D_800A2350` | `gFragmentModel226` | The model index in the one-entry list. |
| `D_800A2354` | `gFragmentModel226Scale` | Unit scale for this list. |

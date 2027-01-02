# Float literals in object physics and effects

[Names and their evidence](README.md)

These US names await review.

Each name identifies a scalar in the shared header and the US GAME
symbol map. The C bodies still use literals. Each row gives the US address
of the load instruction. Follow the paired `lui` and
`lwc1` there to distinguish equal values in different literal pools.
No additional storage is defined.

## Ground queries and motion

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800959D0` | `gPlacedGroundMinY` | 0x150048E0 loads −10000 for the minimum Y passed to `collision_query_ground_in_range` by [placed_objects_init](../../../src/game/placed_objects/placed_object_loading.c). |
| `D_800959D4` | `gPlacedGroundMaxY` | 0x150048F4 loads 20000 for the maximum Y in the same call. |
| `D_80098928` | `gDetachedPartSpinRetention` | 0x1503ED1C loads 0.4 into the smaller scale. [detached_parts_bounce](../../../src/game/actors/detached_parts.c) multiplies the Y spin by it. |
| `D_8009892C` | `gDetachedPartHorizontalRetention` | 0x1503ED40 supplies 0.8 to scale X and Z velocity in the same bounce. |
| `D_800994DC` | `gGravitySubstep` | 0x1505A7A8 supplies 0.1 to [actor_apply_gravity](../../../src/game/actors/actor_movement_combat_and_animation.c) for the velocity decrement and the step count. |
| `D_800994E0` | `gGravityRemainderHalfStep` | 0x1505A7E4 loads 0.05 for position updates before the groups of four steps. The branch at 0x1505A830 skips the grouped loop when these steps finish the count. |
| `D_800994E4` | `gGravityBlockHalfStep` | 0x1505A838 loads the other 0.05 for the unrolled loop. This path advances the step counter by four. |

## Bubbles and lightning

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009DD20` | `gAirBubbleHeightWaveScale` | 0x150906D0 supplies −0.2 for the wave term in the height of the sprite drawn by [air_bubbles_draw](../../../src/game/ui/hud_gauges_timer_and_radar.c). |
| `D_8009DD24` | `gAirBubbleWidthWaveScale` | 0x150906D8 supplies 0.2 to the corresponding width, so one dimension grows as the other shrinks. |
| `D_800A041C` | `gBloodBubble4HorizontalScale` | 0x150C60E4 loads 0.2. [blood_drip_emit_bubbles_4](../../../src/game/effects/liquids/actor_mark_8_and_drips_4.c) multiplies the negated X and Z inputs by it. |
| `D_800A045C` | `gBloodBubble5HorizontalScale` | 0x150C6A14 supplies the matching 0.2 in [blood_drip_emit_bubbles_5](../../../src/game/effects/liquids/actor_mark_9_and_drips_5.c). |
| `D_800A8FF4` | `gSubmergedBubbleHorizontalScale` | 0x151AB3B0 supplies 0.2 in [blood_drip_emit_submerged_bubbles](../../../src/game/effects/liquids/actor_splashes_and_wakes.c) for the two horizontal velocity components. |
| `D_800A1854` | `gLightningTrailWidth` | 0x150F0A2C supplies 14.88 for both `widthBase` and `widthRange` in [lightning_beam_emit_trails](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c). |

## Flames

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A57B0` | `gFlameCircleShrinkRate` | 0x1514ABAC supplies 0.045 for `particle.shrinkRate` in [flames_create_in_circle](../../../src/game/effects/fire/flame_lava_and_rising_beams.c). |
| `D_800A57B4` | `gFlameCircleGrowthRate` | 0x1514ABBC supplies 0.7 for `particle.growthRate` in the same loop. |
| `D_800A57B8` | `gFlameCircleMaxWidth` | 0x1514AC9C supplies 22.6, multiplied by the X scale for `maxWidth`. |
| `D_800A57BC` | `gFlameCircleMinWidth` | 0x1514ACB0 supplies 13.786 for `minWidth`, also scaled on X. |
| `D_800A57C0` | `gFlameCircleMaxHeight` | 0x1514ACD0 supplies 57.969, multiplied by the Y scale for `maxHeight`. |
| `D_800A57C4` | `gFlameCircleMinHeight` | 0x1514ACDC supplies 42.714 for `minHeight`, also scaled on Y. |
| `D_800A57C8` | `gFlameCirclePeakHeight` | 0x1514ACE8 supplies 118.763 for `peakHeight`, also scaled on Y. |
| `D_800A8DA0` | `gFlameColumnBaseRate` | 0x151A679C loads 0.393, the fixed part of the rate added to `pending` after time scaling in [flame_column_update](../../../src/game/effects/fire/flame_column_update.c). |
| `D_800A8DA4` | `gFlameColumnRateRange` | 0x151A67A4 loads 0.437 for the random part of the same rate. |
| `D_800A8DA8` | `gFlameColumnBaseGravity` | 0x151A6820 loads −0.91, the offset in the particle's gravity expression. |
| `D_800A8DAC` | `gFlameColumnGravityRange` | 0x151A6828 loads 0.284 for the multiplier of the random fraction added to that offset. |

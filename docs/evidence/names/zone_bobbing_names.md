# Zone placement and bobbing effects

[Names and their evidence](README.md)

These US names await review.

The [zone dispatch tables](../../../src/game/zones/zone_effect_setup.c)
select by kind, then by subtype. The bobbing branch reads a
third index. Each [spawner](../../../src/game/zones/zone_model_and_sprite_spawns.c)
multiplies the [volume](../../../src/game/effects/ground_effects_and_render_helpers.c)
by the density and a constant. The loop runs while the result
is strictly above 1. At an exact integer of 2 it tries once.

The [sampler](../../../src/game/zones/zone_sampling.c) reads the low
two bits of [kindAndShape](../../../include/types.h). A cylinder
and a box use the base and the base plus the height. A sphere
uses the centre plus or minus the radius, independent of the
horizontal sample. The default returns the centre X and Z
and uses the height on both sides of the centre.

## Placement and dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80082F28` | `gZoneBobbingSpawners` | Each of six callbacks takes a zone and a density. Zone type 3, subtype 8 selects a slot with the word at 0x18. |
| `func_15013C38` | `zone_spawn_bobbing_effects` | Marks the zone, checks the Harbour task and cutscene exclusions and passes 0.001 times the second word as the density. |
| `func_15008340` | `zone_sample_xz_and_heights` | Returns X and Z with two Y limits. Cases 0 and 1 use a random angle and radius. Case 2 rotates two offsets by the zone yaw. |
| `func_1500C2F0` | `zone_spawn_from_nine_models` | Picks from nine model indices, 0x48 through 0x51 except 0x4D. Six of those get smaller scale factors. |
| `func_1500C8D0` | `zone_spawn_dark_bobbing_sprites` | Both sets of RGB bytes are zero. Alternates randomly between texture sources 88 and 64 and reduces the latter's size by 30 percent. |
| `func_1500CE4C` | `zone_spawn_bobbing_beams` | Uses texture source 87. Each successful allocation gets seven floats of state for beam update 35. |
| `func_1500D3AC` | `zone_spawn_bobbing_model_53` | Always uses model index 0x53. Like the beams, uses one tenth of the density factor of the other four. |
| `func_1500D8C8` | `zone_spawn_from_fourteen_models` | Picks from fourteen indices. Both scale factors receive an additional multiplier of 0.35 for model 0x39. |
| `func_1500DE88` | `zone_spawn_red_bobbing_sprites` | Texture source 108. Sets both red channels at random and both green and blue pairs to zero. |
| `D_80090918` | `gZoneDarkSpriteSmallTextureIds` | One texture, ID 0x408. Source 64 is 16 by 16 and takes the smaller size in the dark sprite branch. |
| `D_80090978` | `gZoneDarkSpriteLargeTextureIds` | Source 88 is 32 by 32 and uses ID 0x407 with the original size. |

## Motion

The [four updates](../../../src/game/effects/effect_bob_and_spin.c) all
wrap a phase after evaluating the sine. For the models in the
zone table and for the sprites, the three velocity components
store phase, middle Y and phase speed. Gravity stores amplitude.
The animated model slot uses separate storage. Its inclusion
here follows the motion calculation, without assuming any of
the six spawners creates an animated model.

The [wobble helper](../../../src/game/effects/liquids/liquid_effects.c) reads
the sprite payload as a size, two angles, their two steps and
two amplitudes. It also tests a flag at 0x19. The two zone
spawners copy 0x1C bytes but do not set the last word in
their local payload. The names leave that word unspecified.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151B8B40` | `model_effect_bob_and_spin` | Model update 14 computes the height from the sine of a phase and advances the X and Z angles. |
| `func_151B8BE0` | `sprite_effect_bob_and_wobble` | Sprite update 23 shares the height calculation with the models, then calls liquid_drop_update_wobble. |
| `func_151B8C54` | `animated_model_effect_bob_and_spin` | Animated model update 2 uses its own appended state for phase, centre height and angular velocity. |
| `func_151B8CFC` | `beam_effect_bob_and_spin` | Beam update 35. Uses the seven floats from the beam branch, including the angular rates for X and Z. |

## Other zone callbacks

The same [dispatch unit](../../../src/game/zones/zone_effect_setup.c)
contains the subtype wrappers and the weighted list insertion.
The table for type 12 subtype 9 uses the index directly.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1501374C` | `zone_init_colored_trail` | Type 12, subtype 5. Sets flag 4 and calls zone_create_colored_trail_emitter. |
| `func_15013F9C` | `zone_init_liquid_column` | Type 12, subtype 10. Calls zone_create_liquid_column with key 255 and group 1. |
| `func_15013FC4` | `zone_run_type_12_effect` | Type 12, subtype 9. The low byte of the word at 0x18 selects a further callback. |
| `D_80082F40` | `gZoneType12EffectCallbacks` | Twelve slots including the flamethrower zone, flame column, electric effect and damage stages. |
| `func_150150A4` | `zone_register_weighted_area` | Type 3, subtype 9. Prepends a WeightedZone after successful creation and adds its area to the running total. |

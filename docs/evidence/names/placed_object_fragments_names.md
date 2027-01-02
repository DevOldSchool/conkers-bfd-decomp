# Placed object fragments and impact sprites

[Names and their evidence](README.md)

These US names await review.

The [model fragment constructors](../../../src/game/placed_objects/placed_object_breakup.c) supply a
0x60-byte packet to animated_effect_create_from_state. It copies to 0x90
in the effect. Compare the [debris update](../../../src/game/effects/particles/fragment_splash_and_bounce.c)
at that offset. The three values at packet offset 0x48 damp horizontal
speed, bounce speed and spin. The byte at 0x5A is the shared model ID used
for release, distinct from the loaded model pointer at 0x40. The preset
table stores 16-bit IDs. This distinction matters for model 338.

For the other path, the [animated effect update and draw](../../../src/game/effects/effect_dispatch_and_lifetime.c)
use the packet at 0x10. The two halfwords following the position become
draw scale X and Y. The byte at 0x25 feeds the size argument of decal_create.

## Breaking placed objects

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A6E90` | `gObjectFragmentOffsets` | Six relative XYZ positions. The burst also derives the outgoing velocities from them. |
| `D_800A6ED8` | `sObjectFragmentTransforms` | Six 0x1C-byte records with model 338, position and rotation. The child-object break uses them in order. |
| `func_15170B90` | `placed_object_emit_fragments` | Loads six models using a fixed ID, six successive IDs or a six-element list. Adds the offsets to the object origin, emits a low ring and sets the disabled byte. |
| `func_15170EC4` | `placed_object_break_for_level` | Scene event 0x29 selects the successive set in Bronto Cavern or fixed model 0xA9 in Barn Arena. |
| `func_15170F4C` | `placed_object_break_child` | Called on a child by placed_object_update_group_visibility. Emits six scaled fragments using the preset transforms and disables the object. |
| `func_151711C4` | `cutscene_remove_track_actor` | The actor branch of scene event 0x29 removes the track actor after an extra impact effect for ID 0x33. |

## Model motion and particle placement

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15169C70` | `model_fragment_update` | Slot 2 of gAnimatedEffectUpdateCallbacks. Advances position and spin, tests for floor impact and handles secondary bursts, bouncing, settling and alpha fade before release. |
| `func_15171200` | `model_fragment_scatter` | Randomizes positions around a center, lift, lateral velocity, spin and scale for a count of instances of one shared model. Used by falling fragments and projectile impacts. |
| `func_151718F0` | `particle_sprite_emit_horizontal_ring` | Walks a full turn with equal angle steps and constant Y. The radial sine and cosine supply both position and packed horizontal velocity components. |
| `func_15171600` | `placed_object_emit_edge_particles` | Selects the offsets and extents by object IDs 0xEB, 0xF6, 0xF8 and 0xF9 in the cutscene object branch. |
| `func_151717FC` | `placed_object_scatter_on_rectangle` | Offsets the object center, writes the four corners of a horizontal rectangle and calls particle_sprite_scatter_on_square with separate counts for the two edge pairs. |

## Ground contact and decals

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008CADC` | `gEffectTextureSource36` | Alias of gEffectTextureSources at index 36. The moving effect supplies this source to the ground splash. |
| `func_1516A3F4` | `moving_effect_check_ground_splash` | Slot 7 of gMovingEffectUpdateCallbacks. Rechecks the cached floor. When the floor reaches or exceeds the contact height, it zeroes the lifetime and creates a splash ten units above the floor. |
| `func_1516A538` | `ground_splash_emit_decal` | Animated callback 3. Starting at frame 0x300, places texture 32, 33 or 34 ten units below the splash and uses the saved byte to size the decal. |

# Side muzzle flashes, actor glow and mist

[Names and their evidence](README.md)

These US names await review.

[actor_callback_start_glow_of_actor_18](../../../src/game/animation/actor_animation_events.c)
looks up unique ID 0x12. It starts a glow, a mist trail and an
actor light. The [constructors](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c)
use distinct callback tables. The stop function sends event
0x43 to the sprite and timed effect lists. The light's handler
also tests for 0x43. The stop function itself does not call
the light dispatcher.

## Glow and mist

The [sprite dispatcher](../../../src/game/effects/sprite_effects.c)
selects gun_smoke_sprite_update for index 32. It reads
the [sway data](../../../src/game/weapons/gunfire_and_explosion_effects.c) after
SpriteEffect. The same layout appears at index 22 in
[windmill_and_cutscene_effects](../../../src/game/effects/windmill_and_cutscene_effects.c). The first
four bytes hold X and Z phases and their steps. The next
two floats multiply cosine values to form horizontal
offsets. The final float damps velocity.

[light_effect_create_on_actor](../../../src/game/effects/light.c)
stores the requested event index after the actor key.
Actor 18 requests index 1 and callback set 0x15.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F0E48` | `actor_glow_update` | Sprite update 37 follows the actor while the key matches. Three sine phases vary half width, half height and alpha. |
| `func_150F1020` | `actor_glow_event` | Sprite event 10 swaps the owner on 0x2D and checks address or key on 0 and 0x43. |
| `func_150F1684` | `actor_glow_light_event` | Actor light event 1 destroys the light on 0x43 when either the address or the key matches. |
| `func_150AF6E4` | `sprite_effect_sway_and_damp` | Sprite update 22 applies horizontal sway and then damps velocity. Update 32 does the same for the mist sprites. |

## Two sides and four flash positions

The [actor event](../../../src/game/animation/actor_animation_events.c) chooses
a random side and row for mode 0x10. The [cutscene player](../../../src/game/cutscenes/cutscene_events.c)
passes a variant and value directly. The simpler side bullet
path has its own table and its caller checks hiddenParts
bits 0x10 and 8. The [offset arrays](../../../src/game/effects/beams/lightning_beam.c)
are separate even where they list identical joints.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F16DC` | `actor_create_side_muzzle_flash` | Accepts sides 0 and 1 and positions 0 through 3. Transforms the muzzle for a short light before passing both offsets to muzzle_flash_create. |
| `D_800A1640` | `gSideBulletMuzzleOffsets` | The two X offsets at -175 and 175 become the bullet start and the start of its flash. |
| `D_800A1658` | `gSideBulletAimOffsets` | Subtracting the transformed start from these points gives the shot direction. They also supply the flash ends. |
| `D_800A1670` | `gSideBulletJoints` | Side 0 uses joint 22 and side 1 uses joint 26 in both calls. |
| `D_800A168C` | `gSideFlashMuzzleOffsets` | Two variants with four rows of two starts each. Both the light position and the flash use the selected start. |
| `D_800A174C` | `gSideFlashEndOffsets` | Corresponding ends extend along X by 75 for the default variant and 100 for model 0x23. |
| `D_800A180C` | `gSideFlashJoints` | The ordinary pair is 22 and 26. The model 0x23 pair is 9 and 6. |
| `D_800A1810` | `gSideFlashHiddenParts` | Big-endian halfword 0x0402 supplies hiddenParts bits 4 and 2. Model 0x23 bypasses this test. |

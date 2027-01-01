# Ground sprite placement patterns

[Names and their evidence](README.md)

These US names await review.

[The three tables](../../../src/game/data/game_data_80095BE0.c) are in pointer order in gGroundSpritePatterns. [The pattern placer](../../../src/game/zones/zone_lights_and_ground_sprites.c) averages the three input vertices. It adds each offset pair to the horizontal coordinates and solves for Y on the triangle plane, falling back to the average Y when the plane's Y coefficient is zero.

The final argument to ground_sprite_add is the mask shifted right by the slot number. With the two-phase bit set, ground_sprite_add uses only its low bit. Other branches select the phase from the sprite index or use 0x3C.

## Pattern tables

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80095BE0` | `gGroundSpritePattern3` | Pattern 0. The count of 3 precedes three X and Z offset pairs. |
| `D_80095BFC` | `gGroundSpritePattern5` | Pattern 1. Five offset pairs include the triangle center. |
| `D_80095C28` | `gGroundSpritePattern7` | Pattern 2. The same loop consumes seven X and Z pairs. |

## Animation

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BE430` | `gGroundSpritePhaseSeedMask` | The bit for this slot feeds the low phase bit of each two-phase sprite in the pattern. The placer toggles that bit once after the loop. |

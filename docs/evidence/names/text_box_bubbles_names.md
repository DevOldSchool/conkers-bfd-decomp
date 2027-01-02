# Speech and thought bubbles

[Names and their evidence](README.md)

These US names await review.

[Text box creation](../../../src/game/ui/text_box_creation.c) clears the draw
gate, saves the low four style bits and blocks the button path for a
supplied descriptor. [Action dialogue](../../../src/game/players/context_action_dialogue.c)
clears that block after creation. In
[text_box_update](../../../src/game/ui/text_boxes.c) flag 0x10 and a
clear block allow the controller check. Other checks can still
prevent the advance.

The draw gate at 0xE must be set before the first draw. The three
bytes starting at 0x1B control the body and two thought dots. The
opening update indexes them from two down to zero. The first dot's
horizontal position at 0x70 moves 30 percent of the remaining
distance to its target. The last dot uses the endpoint directly.

The sprite images are [individual texture records](../../../src/game/data/game_data_80090150.c).
The runtime IDs identify the [decoded IA8 images](../../../scripts/texture_catalog.py).
Flag 2 selects the scalloped body and round dots. Otherwise the body
is smooth and flag 8 selects the taller tail. The shadow and body
passes reload the images independently.

## Body and tails

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80090558` | `gSpeechBubbleTextureIds` | Single frame 0x1047. The smooth oval is 64 by 64. |
| `D_8009055C` | `gSpeechBubbleTextures` | The default body. Element zero supplies the dimensions used by both styles and the clamp calculation. |
| `D_80090568` | `gThoughtBubbleTextureIds` | Single frame 0x1048. The 64 by 64 edge has a series of rounded lobes. |
| `D_8009056C` | `gThoughtBubbleTexture` | Body selected by flag 2 in both passes. |
| `D_80090578` | `gSpeechTailTextureIds` | Frame 0x1049. A tapered 16 by 16 image. |
| `D_8009057C` | `gSpeechTailTexture` | Normal speech tail. Its size also determines the anchor offsets. |
| `D_80090588` | `gThoughtDotTextureIds` | Frame 0x104A. A round 16 by 16 image. |
| `D_8009058C` | `gThoughtDotTexture` | Drawn twice along the tail of the thought bubble. Both scales are halved for the second dot. |
| `D_80090598` | `gTallSpeechTailTextureIds` | Frame 0x4B4 is 16 by 32. |
| `D_8009059C` | `gTallSpeechTailTexture` | Selected instead of the short tail in the foreground when flag 8 is set and flag 2 is clear. |

## HUD opacity

Follow both assignments in [menu_and_match_flow.c](../../../src/game/ui/menu_and_match_flow.c).
The same multiplier reaches the sprite alpha and the final text call.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800E0BDC` | `gTextBoxHudAlpha` | Set to 255 or 255 minus gHudFade. Zero skips drawing. The draw path adds one before multiplying and shifting by eight. |

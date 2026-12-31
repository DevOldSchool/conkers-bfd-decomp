# Joint flare attachments and visibility tests

[Names and their evidence](README.md)

These US names await review.

The [joint flare constructor](../../../src/game/effects/beams/flare_beam_joint_attachment.c)
writes 11 to the flare callback set. Update slot 2 reads
the attachment after the 0x170-byte flare. Its byte at
0x1C indexes the joint matrices. The following byte is
compared with the actor's unique ID. The signed byte
at 0x1E selects one of four tests or skips testing at -1.

## Attachment tests

The tests return success even when hiding the flare.
The output byte controls whether the update continues
to the joint transform. A failed owner check returns
zero from the update itself. When matrices are missing,
the update clears flag 2 and returns one.

[The red pair](../../../src/game/effects/actor_start_effects.c)
uses joints 43 and 5 with tests 1 and 0. Both orange
variants use joint 6 without a test. The yellow flare
uses joint 12 with test 2. The flare beside the red
expression light uses joint 1 with test 3.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1518A214` | `flare_beam_test_texture_index` | Test 0 uses the first texture index. Index 15 hides the beam, 16 sets red to 128 and both tints to 0.3. All other values use red 255 and tints 0.6. |
| `func_1518A2E8` | `flare_beam_test_blink` | Test 1. Clears the draw bit and skips the transform when blinkControl[0] is nonzero. |
| `func_1518A324` | `flare_beam_test_expression` | Test 2. Hides the flare for expression zero. Test 3, flare_beam_test_neutral_expression, has the opposite condition. |
| `func_1518A360` | `flare_beam_joint_event` | Event slot 11 handles 0x2D. When the target is either supplied actor, it switches to the other actor and copies its key. |

## Light and beam positions

The caller supplies a 0x5C-byte shape. [The flare
constructor](../../../src/game/effects/beams/flare_beams.c) receives
0x80 as both the extra allocation and the initial copy
length. The subsequent 0x20-byte attachment copy starts
at offset 0x170. These original sizes are unchanged.
The larger copy does not establish additional fields
in the local shape.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A58A0` | `gActorWhiteLightOffset` | Passed to light_effect_create_at_joint with joint 2 by actor_start_effect_white_light. |
| `D_800A5934` | `gExpressionLightOffset` | Position of the red light on joint 1 at Y 90. |
| `D_800A5940` | `gExpressionFlareStart` | The first input to the same joint transform, Y 70. |
| `D_800A594C` | `gExpressionFlareEnd` | The second input, Y 120. The event set and visibility test use separate bytes. |

## Flare images

[The texture records](../../../src/game/data/game_data_80090150.c)
refer to these single-entry frame lists.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800917E4` | `gJointFlareTextureIds` | Index 3. Both red beams, the orange pair and the yellow beam use the same single 64 by 64 image. Other effects also use it. |
| `D_800909F0` | `gExpressionFlareTextureIds` | Index 105. The flare in actor_start_effect_expression_light uses this single 64 by 64 image. The swinging lamp uses it too. |

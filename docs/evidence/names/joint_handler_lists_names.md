# Joint handler selectors and look callbacks

[Names and their evidence](README.md)

These US names await review.

[Character defaults](../data-layout/us_character_defaults.md)
store jointTable at offset 0x29. The
[matrix setup](../../../src/game/actors/actor_draw_and_pose.c) converts each
list of slot and handler pairs into a byte per matrix slot.
A zero selector bypasses this step. The list names use the
one-based descriptor number, so the pointer index is one less.

[The animation loop](../../../src/game/animation/animation_joint_matrices.s) receives
the byte array as the seventh argument. A nonzero byte selects
a handler by multiplying it by eight and indexing from 0x8008857C.
The five records from 0x80088584 each contain a function address
and a one for the register-saving call path. The maintained
assembly keeps the original labels.

## Matrix loop

In [the C handlers](../../../src/game/actors/actor_look_targets.c),
handlers 1 and 2 select targets and call actor_look_update_joint.
Handler 4 only scales model 0x22. It restores translation after
the multiply. On selector 9 the five slots agree in order with
gActorLookMotionJoints. The second slot, joint 4, runs the look
update before applying the reciprocal scale.

Models 0x22 and 0xB3 both select list 9. The latter still
passes through handler 5, but the model check prevents scaling.
Only list 7 uses handler 3. That selector does not occur in
the US defaults.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80084230` | `gJointHandlerLists` | Table of 51 pointers indexed by jointTable minus one. Each list maps selected matrix slots to handler numbers. |
| `func_15036CE8` | `actor_joint_look_at_target` | Handler 1 calls actor_look_select_target with basis joint zero and passes the resulting point to actor_look_update_joint. |
| `func_15036F34` | `actor_joint_look_at_actor` | Handler 2 selects the origin, basis and limits by model and look slot. Calls actor_look_select_actor_target when choosing a new target. |
| `func_1503A60C` | `actor_joint_set_matrix_1_translation` | Handler 3 writes actor offsets 0x174, 0x18 and 0x178 into the last row of matrix 1. |
| `func_1503A678` | `actor_joint_scale_model_22` | Handler 4 scales X and Z by one plus the unsigned byte at 0x20A divided by 64 for slot zero, and by its reciprocal for later slots. |
| `func_1503A7F0` | `actor_joint_look_then_scale` | Handler 5 runs handler 2 with look slot zero, restores the slot and calls handler 4. |

## Selector lists

Read the 51 pointers at 0x80084230 in
[the data unit](../../../src/game/data/game_data_80097B70.c).
Each leads to a separate list ending at the first 0xFF slot
byte. In total there are 69 pairs. Each row below gives the
matrix slots and handler numbers in storage order.

For the model column, unpack the 186 nonempty entries in bank
0x11. Read the byte at 0x29 of the first child, which begins
at decompressed offset 0x10. Of these entries, 109 select zero
and 77 choose a list. A missing model here is a property of
the defaults. These counts cannot exclude runtime overrides.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80097BAC` | `gJointHandlerPairs1` | 5 to 2. No US default. |
| `D_80097B78` | `gJointHandlerPairs2` | 1 to 2, 16 to 2. Models 0x05, 0xAD, 0xAE, 0xAF. |
| `D_80097B74` | `gJointHandlerPairs3` | 2 to 2. Models 0x20, 0x8C, 0x93. |
| `D_80097B80` | `gJointHandlerPairs4` | 12 to 2, 13 to 2. No US default. |
| `D_80097B88` | `gJointHandlerPairs5` | 4 to 2. Model 0x0C. |
| `D_80097B9C` | `gJointHandlerPairs6` | 7 to 1, 12 to 1. Models 0x00, 0x01, 0x02, 0x03, 0x04, 0x3B, 0x75, 0x80, 0x88, 0x90, 0x96, 0x98, 0x9C, 0x9D, 0x9F, 0xA0, 0xB0, 0xB1, 0xB2, 0xB4. |
| `D_80097BA8` | `gJointHandlerPairs7` | 1 to 3. No US default. |
| `D_80097B8C` | `gJointHandlerPairs8` | 4 to 2. No US default. |
| `D_80097B90` | `gJointHandlerPairs9` | 1 to 4, 4 to 5, 14 to 4, 18 to 4, 22 to 4. Models 0x22, 0xB3. |
| `D_80097BB0` | `gJointHandlerPairs10` | 1 to 2. Model 0x2B. |
| `D_80097BB4` | `gJointHandlerPairs11` | 4 to 2. Model 0x16. |
| `D_80097BB8` | `gJointHandlerPairs12` | 5 to 2. Model 0x2D. |
| `D_80097BBC` | `gJointHandlerPairs13` | 4 to 2. Model 0x36. |
| `D_80097B70` | `gJointHandlerPairs14` | 5 to 2. Models 0x3A, 0x3D. |
| `D_80097BC0` | `gJointHandlerPairs15` | 2 to 2, 3 to 2. No US default. |
| `D_80097BC8` | `gJointHandlerPairs16` | 3 to 2. Model 0x44. |
| `D_80097BCC` | `gJointHandlerPairs17` | 1 to 2. No US default. |
| `D_80097BD0` | `gJointHandlerPairs18` | 43 to 2, 44 to 2. Model 0x4B. |
| `D_80097BD8` | `gJointHandlerPairs19` | 1 to 2. No US default. |
| `D_80097BDC` | `gJointHandlerPairs20` | 1 to 2. Model 0x4A. |
| `D_80097BE0` | `gJointHandlerPairs21` | 13 to 2. Models 0x50, 0x9A, 0x9B. |
| `D_80097BE4` | `gJointHandlerPairs22` | 5 to 2. Models 0x53, 0xA5. |
| `D_80097BE8` | `gJointHandlerPairs23` | 1 to 2, 3 to 2, 5 to 2. Model 0x12. |
| `D_80097BF0` | `gJointHandlerPairs24` | 29 to 2. Model 0x54. |
| `D_80097BF4` | `gJointHandlerPairs25` | 2 to 2. Model 0x29. |
| `D_80097BF8` | `gJointHandlerPairs26` | 4 to 2. Models 0x58, 0x5B. |
| `D_80097BFC` | `gJointHandlerPairs27` | 3 to 2. Models 0x5A, 0x5F, 0x74, 0x7A, 0x8D. |
| `D_80097C00` | `gJointHandlerPairs28` | 4 to 2. Model 0x69. |
| `D_80097BA4` | `gJointHandlerPairs29` | 12 to 1. No US default. |
| `D_80097C04` | `gJointHandlerPairs30` | 17 to 2. Model 0x6C. |
| `D_80097C08` | `gJointHandlerPairs31` | 4 to 2. Model 0x34. |
| `D_80097C0C` | `gJointHandlerPairs32` | 4 to 2. Model 0x76. |
| `D_80097C10` | `gJointHandlerPairs33` | 4 to 2. Model 0x7D. |
| `D_80097C14` | `gJointHandlerPairs34` | 3 to 2, 5 to 2. No US default. |
| `D_80097C20` | `gJointHandlerPairs35` | 27 to 2. Model 0x79. |
| `D_80097C24` | `gJointHandlerPairs36` | 25 to 2. Model 0x21. |
| `D_80097C28` | `gJointHandlerPairs37` | 3 to 2, 22 to 2, 26 to 2. Model 0x7B. |
| `D_80097C30` | `gJointHandlerPairs38` | 1 to 2. Model 0x7C. |
| `D_80097C34` | `gJointHandlerPairs39` | 4 to 2, 5 to 2. Model 0x86. |
| `D_80097C3C` | `gJointHandlerPairs40` | 4 to 2, 5 to 2. Model 0x11. |
| `D_80097C44` | `gJointHandlerPairs41` | 4 to 2, 5 to 2. Model 0x14. |
| `D_80097C4C` | `gJointHandlerPairs42` | 4 to 2. Models 0x87, 0xB5. |
| `D_80097C50` | `gJointHandlerPairs43` | 33 to 2. Model 0x8B. |
| `D_80097C1C` | `gJointHandlerPairs44` | 4 to 2. Model 0x8A. |
| `D_80097C54` | `gJointHandlerPairs45` | 5 to 2. Model 0x31. |
| `D_80097C58` | `gJointHandlerPairs46` | 4 to 2. Model 0x97. |
| `D_80097C5C` | `gJointHandlerPairs47` | 4 to 2. Model 0x5E. |
| `D_80097C60` | `gJointHandlerPairs48` | 12 to 2. Model 0x82. |
| `D_80097C64` | `gJointHandlerPairs49` | 4 to 2, 5 to 2. Model 0x99. |
| `D_80097C6C` | `gJointHandlerPairs50` | 4 to 2. Model 0xA4. |
| `D_80097C70` | `gJointHandlerPairs51` | 4 to 2. Model 0xA2. |

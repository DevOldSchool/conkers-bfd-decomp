# Word transforms and a fixed spin loop

[Names and their evidence](README.md)

These US names await review.

These helpers have short, reproducible contracts. The address or word
passed at each call identifies four of them. Two have no established
caller, so their names describe only the operation in the matched body.
The [SDK identification](README.md) for the read routine at `0x151EF040`
remains subject to a separate declaration review.

## PI and DMA operands

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15002FA0` | `level_xor_pi_word` | In [level_load_header](../../../src/game/levels/level_geometry.c) the same XOR applies to the address passed to the PI read and then to the returned word. |
| `func_150A1040` | `zone_offset_pi_word` | The warp case of [zone_check_actor](../../../src/game/zones/zone_triggers.c) adds 0x400 to the address used for osPiRawReadIo and to the word it returns. |
| `func_150C3D48` | `projectile_offset_pi_address` | In [projectile_emit_impact](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c) the result of the addition is the first argument of the indirect PI read. The second argument points to the destination word. |
| `func_151DDB94` | `menu_invert_dma_offset` | The [helper](../../../src/game/ui/options_and_menu_dma.c) complements all 32 bits. [menu_update_in_play](../../../src/game/ui/menu_and_match_flow.c) uses the result as the device offset of a PI transfer. |

## Arithmetic and control flow

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509C414` | `task_add_gas_mask_offset` | The [expression](../../../src/game/events/task_scripts.c) reads bit zero of task byte three. [TASK_GAS_MASK](../../../include/task_ids.h) is 24. With the bit clear it adds 0x1400 to the input. With the bit set it adds 0x1800. |
| `func_1504129C` | `delay_spin_fixed_count` | The [loop](../../../src/game/rendering/framebuffer_squares.c) has no input, memory access or call. It takes 0x6000000 increments of four to reach 0x18000000. The branch delay slot increments only when the branch is taken. |

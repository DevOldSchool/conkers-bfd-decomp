# Beam vertex and motion callbacks

[Names and their evidence](README.md)

These US names await review.

The [callback tables](../../../src/game/effects/quad_and_beam_effects.c) dispatch the
[beam helpers](../../../src/game/effects/beams/upright_beam_motion.c) from three separate arrays.
The owners overlay the same beam prefix. Offsets 0x24, 0x2C and 0x30
correspond to frame speed, width and height. Compare the two position
triples at 0x34 and 0x40. The first motion callback overwrites the second
with the old position. The next one advances both ends.

The interpolation state follows the 0x110-byte beam. Its targets are
shared by secondary updates 4 and 5. The size reduction and fade fields
are read by secondary update 6. These names describe the callbacks
independently of any one emitter.

## Geometry and motion

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15149FD0` | `beam_build_upright_quad` | Vertex slot 2. Initializes both halves of a fresh double buffer from four template vertices. Width offsets use the selected view's yaw. Only the top edge adds height. |
| `func_1514A4EC` | `beam_move_save_previous` | Primary slot 5. Saves the old XYZ, damps the two horizontal velocity components, applies vertical acceleration and advances the position. |
| `func_1514A594` | `beam_move_blend_end` | Primary slot 6. Translates both endpoints and scales their separation by the blend factor about the new start. |

## Secondary updates

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514A19C` | `beam_flicker_size_and_frame_speed` | Slot 4. Chooses new height, width and frame speed targets on independent countdowns. Each current value approaches its target at a different rate. |
| `func_1514A380` | `beam_grow_to_flicker` | Slot 5. Marks width and height independently when each exceeds 95 percent of its target. Once both bits are set, switches secondary update to slot 4. |
| `func_1514A498` | `beam_shrink_and_fade` | Slot 6. Removes the same fraction of each dimension. Below the timer threshold it sets alpha to the product of remaining ticks and alpha per tick. |

# Vertex load slots

[Names and their evidence](README.md)

These US names await review.

[The two routines](../../../src/game/rendering/vertex_slots_and_texture_rotation.c) read a range byte at offset 1 and a vertex pointer at offset 4. The stride of 16 bytes and the three leading signed halfwords agree with the SDK vertex layout in `PR/gbi.h`.

The helper compares the slot index directly to the upper nibble plus one. It never adds the first slot to that bound. The names describe the loop as written without assuming a particular microcode version.

## Loading and transforming vertices

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1509499C` | `vertex_load_fill_slots` | Clears the slots below the low nibble. Starting at that index it stores successive vertex pointers, advancing 16 bytes for each. It stops at one plus the high nibble and clears the rest. |
| `func_150948C0` | `vertex_load_transform_slots` | Reads the three signed coordinates of each occupied slot and writes a transformed XYZ triple at the same index. Empty slots leave the corresponding output untouched. |
| `D_800D2C20` | `gVertexLoadMatrix` | Matrix passed to matrix_transform_point for every occupied slot. |

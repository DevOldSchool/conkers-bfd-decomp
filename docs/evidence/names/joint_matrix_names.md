# Joint matrices and the single offset transform

[Names and their evidence](README.md)

These US names await review.

[The joint helpers](system_names.md) operate on 64 byte matrices. matrix_get_position reads row 3 of the floating point array or combines two halves of each component in the fixed layout. matrix_transform_offset takes a pointer to an XYZ offset, a destination and a matrix address. A null or zero offset takes the row path. For a nonzero offset it uses the matrix directly or expands it through guMtxL2F.

The stage word is cleared on return. The other four stores occur only for nonzero offsets. They can retain an older matrix and coordinates, and no reader in GAME establishes a use for these values outside the transform.
Row 3 has a signed fraction field in FixedJointMatrix. The US loads in matrix_get_position sign extend it. A fraction of 0x8000 with an integer part of 4 therefore yields 3.5 on this path. The conversion in guMtxL2F gives 4.5 on the same input. A nonzero Y offset is enough to take the latter path even when the X offset is zero. The list helper makes the same choice per point in its fixed branch.

## Values recorded during the transform

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DCA00` | `gMatrixOffsetStage` | Set to 1 on entry and 2 on finding a nonzero offset. Stages 3 and 4 surround the fixed path, 5 and 6 the float path, 7 and 8 the position lookup. |
| `D_800DCA04` | `gMatrixOffsetSourceMatrix` | Receives the matrix argument on both paths that call matrix_transform_point. |
| `D_800DCA08` | `gMatrixOffsetX` | Receives offset[0], also the X input to the transform. |
| `D_800DCA0C` | `gMatrixOffsetY` | Receives offset[1], also the Y input to the transform. |
| `D_800DCA10` | `gMatrixOffsetZ` | Receives offset[2], also the Z input to the transform. |

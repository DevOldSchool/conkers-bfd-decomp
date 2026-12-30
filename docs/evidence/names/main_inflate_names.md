# Inflater blocks and decode tables

[Names and their evidence](README.md)

These US names await review.

[Main's inflater](../../../src/main/init_6240.s) handles the compressed
streams read by [the page loader](../../../src/main/init_5AB0.s) and
[boot](../../../src/main/init_1050.c). The page loader calls the stream
reader directly. The boot call at `0x80006240` is a thin wrapper.

The stream reader owns a shared stack frame. Its block routines use the
same input cursor in `$s7`, low-bit buffer in `$gp` and output count in
`$f17`. The inner entries do not use ordinary C calling conventions.
The [boundary review](../boundaries/main/main_maintained_assembly.md)
covers their extent. The maintained assembly keeps the address spellings.
Only the split and the C references use the names below.

## Stream and blocks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8000625C` | `inflate_unpack_stream` | The 0x1172 prefix skips two bytes. Other streams skip four. The return value is the output count on success and zero on an error. |
| `func_8000632C` | `inflate_read_blocks` | This loop calls the block reader again while the last-block flag is clear and the previous block succeeded. |
| `func_80006380` | `inflate_read_block` | The low bit marks the last block. The next two bits select stored, fixed or dynamic data. Type three takes the error path. |
| `func_80006828` | `inflate_copy_stored_block` | This path aligns to a byte, checks a 16-bit length against its complement and copies that many input bytes. |
| `func_8000692C` | `inflate_read_fixed_block` | The two table pointers are fixed offsets in the workspace built at boot. They feed the same decoder as the dynamic path. |
| `func_80006424` | `inflate_read_dynamic_block` | This path reads three counts, expands repeat codes 16 through 18 and builds the two tables from the resulting lengths. |
| `func_80006E00` | `inflate_decode_symbols` | Operation 16 writes a literal, 15 ends the block. Length and distance entries produce a copy from already written data. |

## Table construction

| Was | Name | Evidence |
| --- | --- | --- |
| `func_8000696C` | `inflate_build_decode_table` | The builder counts codes by length, then fills four-byte entries. Short codes occupy multiple slots. Longer codes can lead to a subtable. |
| `func_8000709C` | `inflate_build_fixed_tables` | [Boot](../../../src/main/init_1050.c) calls this once. The four literal and length ranges use 8, 9, 7 and 8 bits. Thirty distances use five bits each. |
| `D_8003BE90` | `gInflateFixedTables` | The builder uses this base for both fixed tables. The decoder resolves links as indices in four-byte units from the same base. |
| `D_8003BE94` | `gInflateFixedLiteralLengthTable` | The first table follows the initial four-byte slot. The fixed path passes it in the first argument register and reads it before each literal, length or end marker. |
| `D_8003C858` | `gInflateFixedDistanceTable` | The fixed path passes this table in the second argument register. A length symbol triggers a distance lookup here before a copy. |

## Masks and code parameters

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002C0C0` | `gInflateLowBitMasks` | Seventeen halfwords give (2 to the power n) minus one for n from 0 through 16. The reader uses them to isolate bits before shifting the buffer. |
| `D_8002C15C` | `gInflateCodeLengthOrder` | The dynamic path uses these 19 indices to store the code lengths, beginning with the three repeat codes, then 0, 8, 7 and 9. |
| `D_8002C0E2` | `gInflateLengthBases` | The first 29 halfwords start the copy length ranges at 3 through 258. Two unused codes follow. |
| `D_8002C16F` | `gInflateLengthExtraBits` | The builder pairs these bytes with the length bases. The last two bytes are 99, the invalid operation. |
| `D_8002C120` | `gInflateDistanceBases` | The second builder call uses these 30 halfwords. The bases progress from one through 24577. |
| `D_8002C18E` | `gInflateDistanceExtraBits` | The 30 entries give zero for the first four distances, then each count from one through thirteen twice. |

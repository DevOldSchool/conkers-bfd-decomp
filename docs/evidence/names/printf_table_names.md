# Print formatting tables

[Names and their evidence](README.md)

These US names await review. The main image uses the Rare versions of
[xprintf](../../../lib/libultrare/src/libultrare/libc/xprintf.c) and
[xldtob](../../../lib/libultrare/src/libultrare/libc/xldtob.c). For the
arrays also named by the SDK, the spellings come from the matching
declarations and uses in `lib/ultralib/src/libc/xprintf.c` and
`lib/ultralib/src/libc/xldtob.c`. The US objects retain their external
binding. The SDK writes the other four strings as literals.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8002AAF0` | `spaces` | Thirty-two spaces and a terminator. The field width and left adjustment determine the amount of padding on either side. |
| `D_8002AB14` | `zeroes` | The three zero counts in the formatting descriptor select runs from this 32-digit buffer. |
| `D_8002BF20` | `pows` | Nine doubles, 10 raised to successive powers of two from 1 to 256. The exponent loops multiply the value or its divisor by the indexed power. |
| `D_8002BF68` | `gPrintNanText` | For error value 2 the formatter copies the three letters of NaN. |
| `D_8002BF6C` | `gPrintInfinityText` | The other non-finite case copies the three letters of Inf. |
| `D_8002BF70` | `gPrintZeroText` | The single-digit zero path sets the significant digit count to one and points at this string. |
| `D_8002BF80` | `gPrintQualifiers` | A search for the current character in `hlL` decides whether to set the descriptor's qualifier. |
| `D_8002BF84` | `fchar` | The formatter scans the characters for space, plus, minus, alternate form and zero padding in that order. |
| `D_8002BF8C` | `fbit` | The matched character's position selects the corresponding mask to combine with the field flags. |

The two padding buffers already had macros for their SDK names. Naming
the definitions directly removes those aliases. All nine symbol offsets
and sizes agree with the [SDK data layout](../data-layout/us_sdk_data_symbols.md)
and the US image. The 73 relocations in xprintf and 21 in xldtob retain
their symbol indices, offsets and types. The two archive members differ
from the preceding build only in the ELF symbol and string tables.

# Debugger formatting tables

[Names and their evidence](README.md)

These US names await review.

[The formatter](../../../src/debugger/debugger_1AD0.c) reads four
writable arrays and seven read-only arrays. The
[payload boundaries](../debugger/debugger_printf_rodata.md)
exclude the intervening alignment bytes. The flag search and size
qualifier are in 0x16001BB4. Integer conversion at 0x160033A8 uses
the same alphabet for the initial remainder and subsequent digits.
The floating-point path at 0x1600288C scales the value, then
0x16002DE4 places the digits and decimal point.
The final literal run includes its terminator. The scanner increments
the pointer after reading zero and sends that run to the writer before
returning the count. The buffer wrapper at 0x16001B34 writes another
zero at the returned index. A visible character count alone is one
less than this result.

## Field padding and integer digits

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16003C70` | `gDebuggerFormatSpaces` | Thirty-two spaces and a terminator. The field writer uses the size less one as its padding limit. |
| `D_16003C94` | `gDebuggerFormatZeroes` | Thirty-two zero characters and a terminator for the three zero runs of a formatted field. |
| `D_16003CB8` | `gDebuggerLowerDigits` | Digit alphabet chosen for lowercase hex, octal and decimal output. |
| `D_16003CCC` | `gDebuggerUpperDigits` | Uppercase hex digit alphabet selected for the X conversion. |

## Parsing and floating-point output

| Was | Name | Evidence |
| --- | --- | --- |
| `D_16004800` | `gDebuggerLengthModifiers` | The search for h, l or L sets the length qualifier before conversion. |
| `D_16004804` | `gDebuggerFormatFlags` | The parser locates each flag character here and uses its index for the mask table. |
| `D_1600480C` | `gDebuggerFormatFlagMasks` | Bits 1, 2, 4, 8 and 16 correspond to space, plus, minus, hash and zero. A zero word follows. |
| `D_16004828` | `gDebuggerDecimalScalePowers` | Nine doubles from 10 to 10 raised to 256. The scaling loops select entries by the bits of the magnitude of the decimal exponent. |
| `D_16004870` | `gDebuggerNanText` | The special-value path copies NaN for classification 2. |
| `D_16004874` | `gDebuggerInfinityText` | The other special-value path copies Inf. |
| `D_16004878` | `gDebuggerZeroDigit` | Used as a one-digit significand when the digit count is nonpositive. |

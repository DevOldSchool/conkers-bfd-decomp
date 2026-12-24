# Recovered US switch table placement

All three functions independently match their complete registered raw instruction
spans. Their compiler-generated jump tables belong in the separately loaded
game-data archive, rather than at the end of the game-code payload.

| Function | Source object | ROM address | Entries | Object offset |
| --- | --- | --- | --- | --- |
| `func_15031A50` | `game_5D2C0.o` | `0x80096F40` | 15 | `0x0` |
| `func_15031A50` | `game_5D2C0.o` | `0x80096F7C` | 40 | `0x3C` |
| `func_15031C14` | `game_5D2C0.o` | `0x8009701C` | 48 | `0xDC` |
| `func_151925C4` | `game_1BF090.o` | `0x800A811C` | 17 | `0x0` |

The raw dispatch bounds and HI16/LO16 address pairs establish these addresses
and lengths. The three `game_5D2C0` tables are contiguous. Resolving every `R_MIPS_32`
table relocation against the preserved source-unit text starts (`0x1502FE10`
and `0x15191BE0`) reproduces all table words in the checksum-validated US ROM.

The `game_5D2C0.o` section originally had a `0xDC`-byte payload. Matching
`func_15031C14` adds its contiguous 48-entry table at `0x8009701C` (raw
HI16/LO16 pair for `jtbl_8009701C_game`), giving a `0x19C`-byte payload and four
zero alignment bytes in a `0x1A0`-byte section. All 48 relocated words equal
the ROM words. The following ROM word, `0x3C088889`, is other data, so object
padding must not claim ownership of it.

`game_1BF090.o` originally had a `0x44`-byte payload and twelve zero alignment
bytes. It now starts with the eight literals of `func_15192358`
(see [game_1bf090_literal_pool.md](game_1bf090_literal_pool.md)), so the
table sits at section offset `0x20` and the payload is `0x64` bytes. The
following ROM word is other table data (`0x151928F4`), so object padding must
not claim ownership of it.

`config/game/us-rodata.ld` places the two sections at their original addresses
with `SUBALIGN(4)`, exact section-size assertions, and explicit payload sizes.
The existing external-rodata verifier checks every relocated payload byte
against the owned ROM and separately checks that compiler padding is zero.
Informational sections do not extend the executable payload; the unchanged
game-data archive supplies the verified bytes at runtime. The clean batch gate
also requires a byte-identical integrated game-code image.

This recovers placement without changing assembly, compiler output, or reviewed
source boundaries. It does not establish complete reconstruction of either
source unit or of the game-data archive.

Matching `func_15031FC8` adds its seven switch tables to `game_5D2C0.o` at object
offsets `0x19C`-`0xC24` (35, 43, 29, 16, 463, 78 and 10 entries). Their raw
HI16/LO16 pairs place them at `0x800970E0`, `0x8009716C`, `0x80097218`,
`0x8009728C`, `0x800972CC`, `0x80097A08` and `0x80097B40`, four bytes after the
object's contiguous layout: the ROM word at `0x800970DC` (`0x3C088889`, the
`func_15031E7C` float) is not emitted by the object. The unit's `.rodata` is
therefore split by `scripts/split_game_rodata.py` into its ten tables, each placed
at its ROM address with an exact size assertion. The word after the last table,
`0x80097B68` (`0xC61C4000`), stayed external until 2026-12-24.

Since then it is the literal `-10000.0f` of `func_150333A8`, its only reader (`lwc1`
at `0x150333F4`): the function stands after `func_15031FC8`, whose last table ends at
`0x80097B68`, the compiled object puts the word directly after that table, and the
function's code is unchanged (`arg1->waterY != -10000.0f`; the earlier
constant-first order gives the same code). The object gains an eleventh range,
`.rodata.5d2c0_c24`, 4 bytes at object offset `0xC24`, placed at `0x80097B68`; the
object's `.rodata` stays `0xC30` bytes, now with 8 zero alignment bytes. The zero
word `0x80097B6C` after it is not placed. Checked on the object alone (code and the
eleven ranges against the ROM); no link has run on this layout.

The word at `0x800970DC` (`0.008333334f`, 1/120) keeps its `extern` declaration.
`func_15031E7C` computes `factor = progress * D_800970DC; factor = 1.0f - factor;`
and the ROM multiplies into `$f0` and subtracts from `$f0`, with the pool word
loaded into `$f6` before `1.0f` into `$f8`. With `0.008333334f` or
`(1.0f / 120.0f)` in the first statement the compiler loads `1.0f` first (`$f6`),
the pool word second (`$f8`) and multiplies into `$f10`, and later words use
other FP registers: eleven words differ from `0x15031F00` on. `progress / 120.0f`
gives a division and a shorter function. The order of the pool would allow the
literal (the word stands between the table of `func_15031C14` and the first table
of `func_15031FC8`, and `func_15031E7C` stands between those two functions).

Later on 2026-12-24 `func_15031E7C` got a form that keeps the ROM's code with the literal: `animationTime` is read
from the object in both comparisons and in the product, without a local ([form](game_rodata_extern_float_literals.md#words-that-needed-another-source-form)). The word stands directly after the
table of `func_15031C14`, so the object's `.rodata` is one piece equal to the ROM at `0x80096F40`-`0x80097B6C`,
0xC2C bytes of payload. The unit has one whole placement and left the split tool; the object offsets and section
names above are those of the split layout.

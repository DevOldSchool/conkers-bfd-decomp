# US nested switch tables for effects/light

`func_151604A0` dispatches through two contiguous tables in the US game-data
archive. The outer switch has twelve entries at `0x800A6A18` and its nested
switch has 35 entries at `0x800A6A48`. Raw HI16/LO16 instructions at
`0x151604D0` / `0x151604D8` and `0x15160500` / `0x15160508` establish these addresses.

The outer table selects `0x151604E4` for indices 0, 1, 5, 8 and 11; all other
indices select `0x151605C8`. The nested table selects `0x15160514`,
`0x15160520`, `0x15160530`, `0x151605A4`, and `0x151605B8` at indices
23, 24, 28, 31, and 34 respectively. All other nested entries select
`0x151605EC`.

The 188-byte ROM payload has SHA-256
`8c869cc9cc5968e21d64a859801d9239bef047ea007949454b7ad476ddd280e5`.
It was read from the checksum-validated US ROM
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. The compiled source unit emits
47 table relocations followed by four zero alignment bytes: 192 bytes total.
The layout object SHA-256 at verification was
`e0e5d70bdcd6af39af22fde94fa9e11b4c95083f2cea8db8dc73709dbb1987eb`.

The reviewed linker mapping consumes `light.o(.rodata)` at `0x800A6A18`
as an INFO section with `SUBALIGN(4)`, a `0xC0` section-size assertion and
`0xBC` payload extent. The owner record includes both the current source path
and its completed-unit alias. The original archive supplies these bytes at
runtime; the four compiler alignment bytes do not claim adjacent ROM data.

The candidate verifier recognizes the independent move in the outer bounds
branch delay slot and the nested shift hoisted across a conditional exit.
It checks the protected registers, forward exit destinations, direct entries,
and table entries that could bypass the bound. Unit tests include malformed
variants and the raw nested dispatch. Full-span CURRENT (0), candidate table
relocations, source layout, and clean linked-ROM batch verification remain
separate gates.

## Literals after the tables (2026-12-24)

The sections above describe the tables as they were first placed. The unit's whole `.rodata` has since been placed
at `0x800A6690` ([tables](game_rodata_tables.md)), with these two switch tables as its last 188 bytes, up to
`0x800A6AD4`. The sixteen float words that follow, `0x800A6AD4`-`0x800A6B14`, are now literals of the unit as well:
each was read through an `extern f32` by exactly one function of the unit, and the words stand in the order of
their functions, all of which follow `func_151604A0`.

| Address | Word | Literal | Function |
| --- | --- | --- | --- |
| `0x800A6AD4` | `3BA3D70B` | `0.0050000004f` | `func_151607A4` |
| `0x800A6AD8` | `40C90FDB` | `6.2831855f` | `func_1516127C` |
| `0x800A6ADC` | `3DD119CE` | `0.1021f` | `func_1516127C` |
| `0x800A6AE0` | `3E7EDFA4` | `0.2489f` | `func_15161334` |
| `0x800A6AE4` | `3DA3D70A` | `0.08f` | `func_15161494` |
| `0x800A6AE8` | `40C90FDB` | `6.2831855f` | `func_15161540` |
| `0x800A6AEC` | `3D9CE076` | `0.0766f` | `func_15161540` |
| `0x800A6AF0` | `3E7EDFA4` | `0.2489f` | `func_15162034` |
| `0x800A6AF4` | `3D9BDA51` | `0.0761f` | `func_15162110` |
| `0x800A6AF8` | `3E7EDFA4` | `0.2489f` | `func_15162740` |
| `0x800A6AFC` | `3E7EDFA4` | `0.2489f` | `func_1516284C` |
| `0x800A6B00` | `40C90FDB` | `6.2831855f` | `func_15163604` |
| `0x800A6B04` | `40490FDB` | `3.1415927f` | `func_15163704` |
| `0x800A6B08` | `40C90FDB` | `6.2831855f` | `func_15163A60` |
| `0x800A6B0C` | `40C90FDB` | `6.2831855f` | `func_15163BE8` |
| `0x800A6B10` | `3F333334` | `0.70000005f` | `func_1516429C` |

With the literals written, the object compiles to the ROM's code (every relocation resolved at the placement) and
its `.rodata` is `0x490` bytes: `0x484` bytes equal to the ROM at `0x800A6690`-`0x800A6B14`, then twelve zero bytes
of padding, which are zero in the ROM up to `0x800A6B20` too. The placement's extent assertion is `0x484`.

Each literal is the shortest decimal that gives the ROM word. `3BA3D70B` and `3F333334` are one unit in the last
place above `0.005f` and `0.7f`, so the original source wrote something else there (a product or a sum folded by
the compiler would give such a word); which expression it was is not established. `5.0f * 0.001f` and
`700.0f * 0.001f` give the two words with the same code, and so do `0.3f / 60.0f` and `0.4f + 0.3f`.

Measured on the object alone. No link, integrated build or report has run on this state.

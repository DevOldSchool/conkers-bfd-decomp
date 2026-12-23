# The zero words at main `0x226B0`: SDK `parameters.o`

The 64 zero bytes at `0x226B0:0x226F0`, between `n_resample.o` and `bzero.o`,
are the text of the SDK member `parameters.o`. The coordinating session
decided on 2026-12-24, under the user's mandate, to place the archive member
there. An earlier record classified the range as a zero-filled text tail
with no owner; that record is kept at the end.

## Evidence

- `lib/ultralib/src/os/parameters.s` defines the boot parameters as absolute
  symbols (`osTvType` at `0x80000300` to `osAppNMIBuffer` at `0x8000031C`) and
  ends with `.space 0x40` for versions before 2.0I (`.space 0x60` from 2.0I).
  Its only section content is that space.
- The pinned 2.0G object
  `lib/ultralib/build/G/libultra_rom/src/os/parameters.o` has a `.text` of 64
  zero bytes, aligned to 16, and defines the eight absolute symbols.
- Main uses those symbols: `0x8000030C` is loaded at `0x800011B0` and
  `0x80000300` at `0x80024300`, for example. The link needs the member.
- The range is directly before `bzero.o`, the first `libultra_2_0G` member of
  the main link. GAME has the same 64 zero bytes at `0x1EF000`, directly
  before `piread.o`, the first `libultra_2_0G` member of its link.
- No C object can produce the range: IDO pads an object's text with at most
  12 bytes.

## Representation

`config/profiles/us.yaml` has `[0x226B0, lib, libultra_2_0G, parameters, .text]`
in place of the `data` entry `main/data/padding_226B0`. The Makefile adds
`parameters` to the members of `libultra_2_0G.a` and no longer defines
`osTvType`, `osRomBase`, `osResetType` and `osAppNMIBuffer` with `--defsym`:
the member defines them. The link produces the 64 bytes from the archive.

GAME is represented the same way:
`[0x1EF000, lib, libultra_2_0G, parameters, .text]` in `config/game/us.yaml`,
with `os/parameters.o` among the GAME library objects. The inventory function
`func_151EF000` (`original_asm`, 64 bytes, "zero padding, not a routine") was
retired, with its label in `config/symbols/game-us.txt`; `game_215960` ends at
`0x1EF000` and, with all 27 remaining functions matched, is integrated.

No function owns the range. The reference still shows `func_800226B0` there
because splat reads the first zero word as a routine; it is not a function and
is not registered. Totals do not change: the 64 bytes were already counted as
code of the main range, and they move from "known zero-filled text tail" to
library text.

## Earlier record (superseded)

The range was first classified as `data` with `.text` linker ordering under
the name `main/data/padding_226B0`, on these negative results: the preceding
resampler returns before it, no conditional branch crosses it, no main or
GAME `j`/`jal` selects an address inside it, and initialized data has no
pointer into it. Those results still hold. The range SHA-1 is
`c8d7d0ef0eedfa82d2ea1aa592845b9a6d4b02b7`.

# US game_3F820 impact scale constant

`func_150124A0` casts thirty rays and pulls each hit point 3% toward the
emitter. Its raw HI16/LO16 pair in `asm/nonmatchings/game_3F820/func_150124A0.s`
(`150124E4`/`150124E8`) addresses the word `0x80096570`. No other reference
function touches it. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`3F7851EC` there, the single-precision value of the literal `0.97f` used in the
C source. The other float operands (`10.0f`, `-10.0f`, `300.0f`) are built with
`lui` and need no rodata.

The generated `game_3F820.o` has 0x10 bytes of `.rodata`: the constant and 12
zero alignment bytes, with no data relocations. `config/game/us-rodata.ld` maps
it as an INFO section at `0x80096570` with a 0x10 extent assertion and a 0x4
payload; `config/data/us.json` records the owner. The informational alignment
bytes cover `0x80096574..0x8009657F`, which are zero in the ROM.

The word at `0x80096560` (`469C4000`, 20000.0f) is followed by zeros up to
`0x8009656F`. The matched sibling `func_15012370` reads it. It did so through
`extern f32 D_80096560`, outside this mapping, until 2026-12-24; since then it
is that function's literal and the mapping is split (last section).

The loop end in `func_150124A0` is `D_800DCA30 + 0x1E0`, which the reference
names `D_800DCC10`. The two names resolve to the same linked address; finish
proves that alias with the complete linked unit against the ROM. No reference
assembly, compiler flag or verifier change is involved.

## The first function's literal (2026-12-24)

`func_15012370` passes the word at `0x80096560`, `469C4000` (`20000.0f`), as the far distance of each view's
projection. Only this function's HI16/LO16 pair (`150123A8`/`150123B4`) names the word in the reference assembly. Written as a literal
(`foo = 20000.0f;` before the loop, as the extern read stood) it leaves the function's code as the ROM has it,
and the object's `.rodata` becomes `469c4000 3f7851ec` and eight zero bytes: the two words in one run, the new
one first because its function is the first of the unit. The ROM has twelve zero bytes between them
(`0x80096564`-`0x8009656F`) and the second starts on a 16-byte address, which is what two objects give and one
does not. The unit therefore holds two original objects: `func_15012370` in the first, `func_150124A0` in the
second. `func_15012470` between them has no `.rodata`; it and `func_150124A0` both start on 16-byte code
addresses with no padding word in front, so to which object `func_15012470` belongs is not shown. No unit boundary is changed.
The unit has a split layout instead of the whole mapping described above: `.rodata.3f820_0` at `0x80096560` and
`.rodata.3f820_4` at `0x80096570`, 4 bytes each, with base symbols and extent assertions in
`config/game/us-rodata.ld` ([placements](game_rodata_literal_sub_pools.md)). The zero bytes
`0x80096564`-`0x8009656F` and `0x80096574`-`0x8009657F` are read by no code and are not defined.

Measured on the compiled object alone: the code of the three functions with every relocation resolved at the two
placements, and both pieces, equal the ROM. No link has run on it.

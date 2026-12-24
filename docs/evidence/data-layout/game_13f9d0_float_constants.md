# US game_13F9D0 camera float constants

`func_15112520` loads two per-function constants. Its raw HI16/LO16 pairs in
the regenerated reference assembly (`./conker game-asm`) address `0x800A2F50` and `0x800A2F54`; no other reference function
touches them. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
`0x80082B20`) holds `42652EE0 3DCCCCCD` there, the single-precision values of `57.295776f` (radians to degrees) and
`0.1f` (distance-to-volume scale).

The generated `game_13F9D0.o` has 0x10 bytes of `.rodata`: the 0x8-byte payload and 8 zero alignment bytes, with no
data relocations; no other member of the unit emits rodata. The words before, up to `0x800A2F44`, are
`game_13D350`'s jump table, and `0x800A2F48`-`0x800A2F4F` are zero. `config/game/us-rodata.ld` maps the section as an
INFO section at `0x800A2F50` with a 0x8 extent assertion; `config/data/us.json` records the owner. Only the payload
is compared. No reference assembly, compiler flag or verifier change is involved.

## The second literal (2026-12-24)

`func_1511473C` multiplies an actor's `spinY` by the word at `0x800A2F60`, `43360B61` (`182.04445f`, degrees to
the 16-bit angle unit). Only this function's HI16/LO16 pair names the word in the reference assembly. Written as a
literal it leaves the function's code as the ROM has it, and the object's `.rodata` becomes
`42652ee0 3dcccccd 43360b61 00000000`: the three words in one run. The ROM has eight zero bytes between the second
and the third (`0x800A2F58`-`0x800A2F5F`), and the third starts on a 16-byte address, which is what two objects
give and one does not. The unit therefore holds two original objects; the second starts after `func_15112520`
and at or before `func_1511473C`, and where exactly is not registered. No unit boundary is changed. The unit has
a split layout instead of the whole mapping described above: `.rodata.13f9d0_0` at `0x800A2F50` (8 bytes) and
`.rodata.13f9d0_8` at `0x800A2F60` (4 bytes), each with a base symbol and an extent assertion in
`config/game/us-rodata.ld` ([placements](game_rodata_literal_sub_pools.md)). The zero bytes
`0x800A2F58`-`0x800A2F5F` and `0x800A2F64`-`0x800A2F6F` are read by no code and are not defined.

Measured on the compiled object alone: the unit's code with every relocation resolved at the placements, and
both pieces, equal the ROM. No link has run on it.

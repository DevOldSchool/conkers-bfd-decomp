# US game_E6A10 splash follow constant

`func_150B963C` eases a splash towards its target with three
`position += 0.2f * (target - position)` updates. The raw function loads the
factor once, by the HI16/LO16 pair at `150B9CB4`/`150B9CB8` (function offsets
0x678/0x67C), from `0x8009FE00`. The checksum-validated US ROM holds the
big-endian word `3E4CCCCD` there, which round trips as `0.2f`. The C writes it
as a literal and reaches `CURRENT (0)` (round-42).

The generated `game_E6A10.o` has 0x10 bytes of `.rodata`: the constant
followed by 12 zero alignment bytes, with no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x8009FE00` with a
0x10 extent assertion and a 0x4 payload; `config/data/us.json` records the
owner. `verify-batch` reports 4 linked payload bytes at `0x8009FE00` matching
the US ROM and 12 zero-filled alignment bytes.

The unit's other float constants (`0x8009FDD4..0x8009FDFC`) are still read
through `extern` declarations by `func_150B9560` and `func_150B963C`; they are
not part of this pool. No reference assembly, compiler flag or verifier change
is involved.

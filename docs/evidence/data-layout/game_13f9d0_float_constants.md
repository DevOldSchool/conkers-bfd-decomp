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

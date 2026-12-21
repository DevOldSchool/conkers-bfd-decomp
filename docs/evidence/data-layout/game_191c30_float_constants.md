# US game_191C30 rodata pool

`func_1516489C` compares six oscillator phases against `3.1415927f`, one
literal per unrolled block. As `extern` symbols (`D_800A6B20`..`D_800A6B34`)
IDO schedules the loads differently; as C literals it emits six separate
pool words in first-use order and the function reaches full-span
`CURRENT (0)`.

`func_15164F0C` follows with its eight-entry `switch` jump table
(`jtbl_800A6B38_game`, `0x800A6B38..0x800A6B57`, case order 0..7 targeting
`0x15165034`, `0x1516510C`, `0x151651C8`, `0x151652A0`, `0x15165370`,
`0x15165448`, `0x15165530`, `0x15164F5C`) and its 67 non-immediate float
literals (`0x800A6B58..0x800A6C63`) in first-use order. Integer-valued and
`0.5f`-style values load with `lui`/`mtc1` and need no pool word; cases 5 and
6 repeat the same nine literals, so the pool repeats them
(`0x800A6C1C..0x800A6C3F` and `0x800A6C40..0x800A6C63`).

The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds big-endian `40490FDB` (3.1415927) in each
of the six words `0x800A6B20..0x800A6B37`, the jump-table words above and the
literal words matching the C constants of `func_15164F0C`
(`3E4CCCCC` 0.2f .. `3F2F2E49` 0.6843f). The raw HI16/LO16 pairs are in
`asm/nonmatchings/game_191C30/func_1516489C.s` and
`asm/nonmatchings/game_191C30/func_15164F0C.s`. The three zero words at
`0x800A6C64..0x800A6C6F` are alignment padding before `game_193130`.

The generated `game_191C30.o` has 0x150 bytes of `.rodata`: 0x144 payload
bytes followed by 0xC zero alignment bytes; the only data relocations are the
eight jump-table entries into the unit's own `.text`. `config/game/us-rodata.ld`
maps it as an INFO section at `0x800A6B20` with a 0x144 payload size assertion;
`config/data/us.json` records the owner. `verify_game_rodata.py` compares only
the payload with ROM. No reference assembly, compiler flag or verifier change
is involved.

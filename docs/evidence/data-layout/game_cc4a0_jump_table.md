# US game_CC4A0 sound-command switch table

`func_1509EFF0`, the first member of `event_sound.c`, dispatches a sound command on the
kind word at `+0x4` of its record. Kinds 0 to 4 go through a five-entry table at
`0x8009F480` (raw HI16/LO16 sites at `0x1509F040` and `0x1509F048`; unit `.text` offsets
`0x50`/`0x58`), and any other kind returns 0. The checksum-validated US game-data
archive (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`)
holds, from `0x8009F480`:

```
1509F08C 1509F054 1509F170 1509F1C4 1509F1F0
```

Kind 1 (`0x1509F054`) is laid out before kind 0 (`0x1509F08C`), so the C lists `case 1`
first; kinds 2, 3 and 4 follow in order. The words below the table, up to `0x8009F47F`,
end `game_CBDB0`'s query table
([US switch tables for game_CBDB0](game_cbdb0_jump_table.md)). The three zero words at
`0x8009F494..0x8009F49F` are alignment before `game_CCD00`'s `.rodata` at `0x8009F4A0`.

The generated `game_CC4A0.o` has 0x20 bytes of `.rodata`: the table (0x14, five
`R_MIPS_32` text relocations) and 12 zero alignment bytes, with no other data. The
unit's other members emit no `.rodata`. `config/game/us-rodata.ld` places it as an INFO
section at `0x8009F480` with a 0x14 payload assertion, and `config/data/us.json` records
the owner. Only the 0x14 payload bytes are claimed; `progress integrate` verified them
against the ROM and reported the game build byte-identical. No reference assembly, compiler flag or verifier change is involved.

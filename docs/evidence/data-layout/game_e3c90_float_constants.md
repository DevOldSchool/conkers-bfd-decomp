# US game_E3C90 camera scale constants

`func_150B67E0`, the only member of the unit, stores a camera scale of
`650.0f` on two paths. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_E3C90/func_150B67E0.s` address two words at
`0x8009FCF0..0x8009FCF7` (`150B685C`/`150B6860` and `150B6B34`/`150B6B38`;
unit text offsets 0x7C/0x80 and 0x354/0x358). No other reference function
touches them. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
these big-endian words, and each round trips as the literal used in the C
source:

| Address | Word | Literal |
| --- | --- | --- |
| `0x8009FCF0` | `44228000` | `650.0f` |
| `0x8009FCF4` | `44228000` | `650.0f` |

IDO emits one pool entry per use, so the two identical `650.0f` stores produce
the two words in this order. The preserved candidate read them through
`extern f32 D_8009FCF0` and `D_8009FCF4`; the accepted source uses the literal
and reaches `CURRENT (0)`.

The generated `game_E3C90.o` has exactly 0x8 bytes of `.rodata`: the two
constants, no alignment bytes and no data relocations. `config/game/us-rodata.ld`
maps it as an INFO section at `0x8009FCF0` with a 0x8 extent assertion;
`config/data/us.json` records the owner. The following words
`0x8009FCF8..0x8009FCFF` are zero in the ROM and precede the `game_E4070` jump
table at `0x8009FD00`. The unit's `.data` word at `0x80088710`
([game_unit_data.md](game_unit_data.md)) is now a function-scope `static` in
`func_150B67E0` with the same initialiser, so the `.data` payload is unchanged.
No reference assembly, compiler flag or verifier change is involved.

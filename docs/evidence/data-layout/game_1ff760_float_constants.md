# US game_1FF760 emitter constants

`func_151D22B0` fills three emitter configurations and loads ten non-immediate float
literals from `0x800AB118..0x800AB13C`: `-1.447f`, `0.57900006f` and `20.248001f` for the
`func_1515080C` burst, `-1.309f`, `0.42000002f`, `0.10700001f`, `0.3f` and `19.238f` for the
`func_15152190` debris, and `0.499f` and `0.70400006f` for the `func_15151A38` spray. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_1FF760/func_151D22B0.s` address exactly those words
in that order; no other reference function touches them. The checksum-validated US ROM
(SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`BFB9374C 3F143959 41A1FBE8 BFA78D50 3ED70A3E 3DDB22D2 3E99999A 4199E76D 3EFF7CEE 3F343959`
there, the single-precision values of the literals. The other constants of the function are
`lui` immediates.

The generated `game_1FF760.o` has 0x30 bytes of `.rodata`: the ten constants (0x28 bytes) and
8 zero alignment bytes, with no data relocations; the function is the only member of the unit.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800AB118` with a 0x28 payload
assertion, `scripts/trim_game_rodata.py` drops the zero tail, and `config/data/us.json` records
the owner. The words `0x800AB110`/`0x800AB114` before the pool and `0x800AB0B0`/`0x800AB0E0`
are tables the function passes by address; they keep their extern symbols. No reference
assembly, compiler flag or verifier change is involved.

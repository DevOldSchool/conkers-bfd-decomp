# US game_124260 spawn scale constant

`func_150F6DE4` builds an effect descriptor and stores one scale value in two
fields. The raw function loads it once with `lui`/`lwc1` from `D_800A1BB0`, the
first word of this unit's literal pool. With the extern symbol the candidate
reserved an extra temporary and scored CURRENT 837 (frame 0x138); the literal
`1511.0f` written in both assignments reproduces the raw function (CURRENT 0,
frame 0x130).

The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
the big-endian word `44BCE000` at `0x800A1BB0`, exactly `1511.0f`.

The generated `game_124260.o` has 0x10 bytes of `.rodata`: the 4-byte payload
followed by 12 zero alignment bytes, with no data relocations.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800A1BB0` and
asserts the 4-byte payload; `config/data/us.json` records the owner. The next
words, `D_800A1BB4` (`3A83126F`, 0.001) and `D_800A1BB8` (`459C4000`, 5000.0),
are loaded by `func_150F706C`, which is matched in this unit with extern
references; they lie outside the owned payload and are not replaced.
Converting them to literals grows this object's rodata and needs the size
assertion updated. No reference assembly, compiler flag or verifier change is
involved.

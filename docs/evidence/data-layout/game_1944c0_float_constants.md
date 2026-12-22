# US game_1944C0 sprite scale constants

`func_15168118` draws a moving sprite. When a scale is negative it derives the
drawn size from the view angle, dividing by 90 through a stored reciprocal. Its
raw HI16/LO16 pairs load two consecutive words: `151682CC`/`151682D0` reads
`0x800A6CA0` for the horizontal scale and `15168348`/`15168350` reads
`0x800A6CA4` for the vertical one. No other reference function touches them.
The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds
`BC360B61 3C360B61` there, exactly `-0.011111111f` and `0.011111111f` in load
order. The other float constants of the function are built from immediates.

The generated `game_1944C0.o` has 0x10 bytes of `.rodata`: the two constants
and 8 zero alignment bytes, with no data relocations. The ROM is also zero at
`0x800A6CA8..0x800A6CAF`. `config/game/us-rodata.ld` maps the pool as an INFO
section at `0x800A6CA0` and asserts the 0x8 payload; `config/data/us.json`
records the owner. The pool ends where the `game_197120` constants start
(`0x800A6CB0`), the next unit in link order. The unit's `.data` range is
recorded separately in [game_unit_data.md](game_unit_data.md). No reference
assembly, compiler flag or verifier change is involved.

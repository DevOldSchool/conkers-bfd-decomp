# US game_124920 particle constants

`func_150F78B4` advances its trail and spawns particles with five per-function literals at
0x800A1BC4..0x800A1BD4, loaded with `lui`/`lwc1` in the reference (`func_150F78B4.s` at
`150F7B14`/`150F7B34`, `150F7B38`/`150F7B50`, `150F7BB4`/`150F7BB8`, `150F7C28`/`150F7C2C`,
`150F7C3C`/`150F7C68`): `0.014285714f` (`3C6A0EA1`), `8.318001f` (`41051688`), `0.467f`
(`3EEF1AA0`), `6.4814816f` (`40CF684C`) and `4.712389f` (`4096CBE4`). `func_150F7E20`
follows with `6.4814816f` (`40CF684C`) at 0x800A1BD8; it formerly read that word through
`extern f32 D_800A1BD8` and stays `CURRENT (0)` as the literal.

`func_150F802C` stores one float constant twice into its particle packet (offsets 0x08 and 0x0C). The raw code loads it with `lui`/`lwc1` from 0x800A1BDC, an IDO per-function literal rather than a named global: written as the literal `0.020000001f` the function reaches CURRENT (0), while the former `extern f32 D_800A1BDC` declaration scored 1325.

The checksum-validated US game-data archive contains big-endian `3CA3D70B` at 0x800A1BDC, which `0.020000001f` reproduces (`0.02f` rounds to a different word). ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

`func_150F81BC` follows with six per-function literals at 0x800A1BE0..0x800A1BF4, loaded with `lui`/`lwc1` in the reference: `0.05f` (`3D4CCCCD`), `0.46300003f` (`3EED0E57`), `8.241f` (`4103DB23`), `3.889f` (`4078E560`), `6.4814816f` (`40CF684C`) and `4.712389f` (`4096CBE4`). The checksum-validated archive holds exactly these words in this order; written as literals the function reaches CURRENT (0), while the former `extern f32 D_800A1BE0..D_800A1BF4` declarations do not reach CURRENT (0).

The generated `build/us/src/game/game_124920.o` has rodata `3c6a0ea1 41051688 3eef1aa0 40cf684c 4096cbe4 40cf684c 3ca3d70b 3d4ccccd 3eed0e57 4103db23 4078e560 40cf684c 4096cbe4` followed by zero alignment bytes, with no data relocations: the thirteen constants in function order. The mapping owns the 0x34-byte payload 0x800A1BC4..0x800A1BF7; the archive word at 0x800A1BF8 is zero. The word at 0x800A1BC0 (used by `func_150F7470` through the `D_800A1BC0` extern) is outside this mapping and is not treated as padding or replaced.

The INFO mapping retains linked bytes for verification without appending to the code-only payload, and a size assertion detects constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

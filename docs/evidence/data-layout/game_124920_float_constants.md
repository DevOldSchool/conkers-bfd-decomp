# US game_124920 particle constants

`func_150F802C` stores one float constant twice into its particle packet (offsets 0x08 and 0x0C). The raw code loads it with `lui`/`lwc1` from 0x800A1BDC, an IDO per-function literal rather than a named global: written as the literal `0.020000001f` the function reaches CURRENT (0), while the former `extern f32 D_800A1BDC` declaration scored 1325.

The checksum-validated US game-data archive contains big-endian `3CA3D70B` at 0x800A1BDC, which `0.020000001f` reproduces (`0.02f` rounds to a different word). ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20.

`func_150F81BC` follows with six per-function literals at 0x800A1BE0..0x800A1BF4, loaded with `lui`/`lwc1` in the reference: `0.05f` (`3D4CCCCD`), `0.46300003f` (`3EED0E57`), `8.241f` (`4103DB23`), `3.889f` (`4078E560`), `6.4814816f` (`40CF684C`) and `4.712389f` (`4096CBE4`). The checksum-validated archive holds exactly these words in this order; written as literals the function reaches CURRENT (0), while the former `extern f32 D_800A1BE0..D_800A1BF4` declarations do not reach CURRENT (0).

The generated `build/us/src/game/game_124920.o` has rodata `3ca3d70b 3d4ccccd 3eed0e57 4103db23 4078e560 40cf684c 4096cbe4 00000000`: the seven constants in function order followed by four zero alignment bytes, with no data relocations. The mapping owns the 0x1C-byte payload 0x800A1BDC..0x800A1BF7; the archive word at 0x800A1BF8 is zero. The words from 0x800A1BC0 to 0x800A1BD8 (used by the unit's remaining `GLOBAL_ASM` member through extern symbols) are outside this mapping and are not treated as padding or replaced.

The INFO mapping retains linked bytes for verification without appending to the code-only payload, and a size assertion detects constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

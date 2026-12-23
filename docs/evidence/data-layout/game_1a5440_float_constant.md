# US game_1A5440 heading scale literal

`func_15178268` converts the camera heading `D_800DBFF0->viewYaw` to a 256-step angle by multiplying it with one float literal at 0x800A71E0, `0.7111111f` (256/360).

The checksum-validated US game-data archive contains big-endian `3F360B61` at 0x800A71E0. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20. The preceding words belong to the `game_1A48C0` mapping and its zero alignment; the next word, `2500.0f` at 0x800A71E4, is referenced by `func_151787AC` in `game_1A5C00`.

The generated `build/us/src/game/game_1A5440.o` has a `.rodata` whose payload is those 4 ROM bytes followed by object alignment, with no data relocations; only `func_15178268` references it (`func_15177F90` is still assembly and uses no literal here). The INFO mapping retains linked bytes for verification without appending to the code-only payload, and a size assertion detects constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

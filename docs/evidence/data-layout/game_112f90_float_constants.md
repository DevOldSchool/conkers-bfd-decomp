# US game_112F90 spawn ring literal pool

`func_150E5AE0` converts two random angles to radians and scales their sine and cosine to a 3000-unit ring. IDO emits one literal per use, so the six words at 0x800A1170..0x800A1184 are `0.017453292f`, `3000.0f`, `3000.0f` for the first angle and the same three for the second.

The checksum-validated US game-data archive contains big-endian `3C8EFA35 453B8000 453B8000 3C8EFA35 453B8000 453B8000` at 0x800A1170. ROM SHA1 is `4cbadd3c4e0729dec46af64ad018050eada4f47a`; game-data base 0x80082B20. The preceding word 0x800A116C is the section padding of `game_111A00` (the second object of the former `game_111670`) and the next owner starts at 0x800A1304.

The generated `build/us/src/game/game_112F90.o` has a 0x18-byte `.rodata` equal to those 24 ROM bytes, with no padding and no data relocations; only `func_150E5AE0` references it. The INFO mapping retains linked bytes for verification without appending to the code-only payload, and a size assertion detects constant-pool growth. No reference assembly, compiler flag or verifier changes are involved.

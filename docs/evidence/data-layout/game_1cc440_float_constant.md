# US game_1CC440 trail constants

`func_1519F4F0` expires a trail point when either horizontal coordinate leaves
the `20000.0f` play bound; the constant is loaded once and compared against
`fabsf(x)` and `fabsf(z)`. The raw HI16/LO16 pair in the function's reference
assembly addresses `0x800A8CF0`.

`func_1519F7F0` emits trail points and reads three more constants through raw
HI16/LO16 pairs at `0x1519F990`, `0x1519FB98`/`0x1519FBB4` and `0x1519FC98`:

| Address | ROM word | Value | Use in `func_1519F7F0` |
| --- | --- | --- | --- |
| `0x800A8CF0` | `469C4000` | 20000.0f | `func_1519F4F0` play bound |
| `0x800A8CF4` | `38D1B717` | 0.0001f | minimum movement per axis |
| `0x800A8CF8` | `469C4000` | 20000.0f | probe play bound |
| `0x800A8CFC` | `C6147000` | -9500.0f | ground-height sentinel |

The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`,
game-data base `0x80082B20`) holds those big-endian words. The four words are in
the order IDO emits the two functions' literals, and only these two functions
reference them. The preceding words (`0x800A8CE0..0x800A8CEF`) are read by
already-compiled siblings through extern symbols, and the following word
(`0x800A8D00`) is referenced by the unit's still-unmatched `func_1519FE6C`, so
it stays an extern symbol.

The generated `game_1CC440.o` has 0x10 bytes of `.rodata` with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at
`0x800A8CF0` with a 0x10 extent assertion; `config/data/us.json` records the
owner. `30.0f`, `100.0f`, `200.0f`, `0.5f` and `1.0f` are emitted as `lui`
immediates and need no rodata. No reference assembly, compiler flag or verifier
change is involved.

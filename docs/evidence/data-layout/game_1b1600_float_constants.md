# US game_1B1600 shadow projection float constants

`func_15184368` picks the nearest eligible light (or a default overhead direction), smooths the shadow source
position, clamps its distance and elevation, projects the eight corners of the owner's bounding box to size the
shadow frustum, builds the shadow projection matrix and derives the shadow intensity from the owner's height. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_1B1600/func_15184368.s` address ten consecutive words in IDO's
per-function literal order. The checksum-validated US ROM (game-data base `0x80082B20`) holds:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A7350` | `459C4000` | 5000.0f | initial nearest-light distance |
| `0x800A7354` | `3E99999A` | 0.3f | source position smoothing |
| `0x800A7358` | `3F13CD36` | 0.57735f | minimum elevation slope |
| `0x800A735C` | `459C4000` | 5000.0f | maximum source distance (second load) |
| `0x800A7360` | `C9742400` | -1000000.0f | farthest projected depth seed |
| `0x800A7364` | `38D1B717` | 0.0001f | projected depth floor |
| `0x800A7368` | `3C23D70A` | 0.01f | minimum projected extent |
| `0x800A736C` | `42652EE0` | 57.295776f | radians to degrees |
| `0x800A7370` | `46FFFE00` | 32767.0f | fixed-point matrix element limit |
| `0x800A7374` | `3CA3D70A` | 0.02f | depth fade scale |

The repeated 5000.0f is a separate literal slot in the reference assembly and in the generated object. The remaining
operands (2.0f, 100.0f, 600.0f, -200.0f, 200.0f, 10.0f, 1.0f, 0.25f, 0.5f, 185.0f, 5.0f) are built with `lui`. With
the literals the function is `CURRENT (0)`.

The unit's next three literals follow directly, in function order:

| Address | Word | Literal | Function and use |
| --- | --- | --- | --- |
| `0x800A7378` | `3FA66666` | 1.3f | `func_15184DF0`, multiplies the three values `func_15184150` returns |
| `0x800A737C` | `3F4CCCCD` | 0.8f | `func_15186794`, multiplies `D_800DE028` when `D_8008D3E0` is over the `D_800DE01C` limit |
| `0x800A7380` | `3F733333` | 0.95f | `func_15186794`, `D_800DE028` step toward the configured shadow level |

`func_15184DF0` and `func_15186794` are both `CURRENT (0)` with these literals in source; before
`func_15186794` was matched, `func_15184DF0` read its word through an extern.

The generated `game_1B1600.o` has 0x40 bytes of `.rodata`: the thirteen constants in ROM order and 12 zero assembler
padding bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A7350` and
asserts the 0x34 payload, so `scripts/trim_game_rodata.py` drops the padding at compile time; the ROM is zero there
too (`0x800A7384..0x800A738F`). `config/data/us.json` records the owner. The next object, the byte table at
`0x800A7390`, is read by `game_1B5370` through an extern. The words before `0x800A7350`
(`0x800A7344..0x800A734F`, zero) follow the
[game_1B0740 slot-type switch and scale constants](game_1b0740_jump_table_constants.md). No reference assembly,
compiler flag or verifier change is involved.

# US game_1A89B0 view angle constants

The unit owns one `.rodata` pool at `0x800A7240..0x800A724B`, in function order. The checksum-validated US game-data
archive (ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Constant | Function and use |
| --- | --- | --- | --- |
| `0x800A7240` | `439D8000` | 315.0f | `func_1517BBAC`, upper bound of the second sideways view sector (`0x1517BC78`/`0x1517BC8C`) |
| `0x800A7244` | `3C8EFA35` | 0.01745329238f | `func_1517BBAC`, degrees to radians (`0x1517CD0C`/`0x1517CD14`) |
| `0x800A7248` | `3C8EFA35` | 0.01745329238f | `func_1517D074`, degrees to radians |

IDO keeps one literal per function, so the degrees-to-radians constant appears twice. The other angle bounds in
`func_1517BBAC` (45, 90, 135, 180, 225 and 270) have zero low halves and are built with `lui`, so they need no pool
entry. `func_1517D074` read `0x800A7248` through an extern before this pool was placed; it now uses the literal.

The generated `game_1A89B0.o` has 0x10 bytes of `.rodata`: these 0xC bytes and 4 zero alignment bytes, with no data
relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A7240` and asserts the 0xC payload, so
`scripts/trim_game_rodata.py` drops the padding at compile time; the ROM is zero there too (`0x800A724C`).
`config/data/us.json` records the owner. No reference assembly, compiler flag or verifier change is involved.

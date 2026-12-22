# US game_B3020 range constants

`func_15085BE8` builds per-axis minimum/maximum bounds over the active waypoint set and
seeds them with sentinel values. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_B3020/func_15085BE8.s` address the three words
0x8009D9C0..0x8009D9CB; no other reference function touches them. The checksum-validated
US game-data archive (ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
0x80082B20) holds `C61C4000 461C4000 47C35000` there, exactly `-10000.0f`, `10000.0f` and
`100000.0f`. With `extern f32` symbols the deferred body scored CURRENT 4345; as literals
the function is `CURRENT (0)`.

Two more range literals follow, one word per function. The same archive holds `4CBEBC20`,
exactly `100000000.0f`, at both addresses:

| Address | Function | Use |
| --- | --- | --- |
| 0x8009D9CC | `func_15085DF8` | initial best squared distance |
| 0x8009D9D0 | `func_15086098` | squared-radius limit and initial best link distance (HI16/LO16 pair at 0x1508617C/0x15086188) |

IDO pools a literal once per function, so the repeated value is two words in function
order. No other reference function reads either word. `func_15085DF8` previously read its
word through an extern; as a literal only the relocation symbols of that load change.

The generated `game_B3020.o` has 0x14 payload bytes of `.rodata` (the five constants in
ROM order, no data relocations) padded with zeros to a 0x20 object extent; the ROM is also
zero at 0x8009D9D4..0x8009D9DF. `config/game/us-rodata.ld` maps it as an INFO section at
0x8009D9C0 and asserts the 0x14 payload; `config/data/us.json` records the owner. The range
starts after the game_B21B0 jump table (ending at 0x8009D9BB, zero-padded to 0x8009D9BF). No
reference assembly, compiler flag or verifier change is involved.

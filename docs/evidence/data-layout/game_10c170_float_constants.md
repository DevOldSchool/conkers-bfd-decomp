# US game_10C170 explosion and particle constants

`func_150DECC0` spawns an explosion: a ring of fifteen particles, shock waves and a smoke
burst. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_10C170/func_150DECC0.s` address the
nine words 0x800A0F04..0x800A0F27. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds `3F360B61
3E4CCCCD BF841894 3E54FDF4 3C9BA5E4 447D4000 3A8163D3 BF333333 BF1EB852` there: exactly
`0.7111111f`, `0.2f`, `-1.0320001f`, `0.208f`, `0.019000001f`, `1013.0f`, `0.0009871669f`,
`-0.7f` and `-0.62f`, in the order the function first uses them.

`func_150DF4B8` emits a burst of tinted particles with random scales. Its raw HI16/LO16
pairs in `asm/nonmatchings/game_10C170/func_150DF4B8.s` address the eleven words
0x800A0F28..0x800A0F53; no other reference function touches them. The same archive holds
`41B4CCCD 415C9375 4267E042 422ADB23 42ED86A8 461C4000 3D3851EC 3F333333 4267E042 422ADB23
42ED86A8` there: exactly `22.6f`, `13.786f`, `57.969f`, `42.714f`, `118.763f`, `10000.0f`,
`0.045f`, `0.7f`, `57.969f`, `42.714f` and `118.763f` (IDO keeps the repeated values as
separate pool words). With `extern f32` symbols the deferred body scored CURRENT 7325; as
literals the function is `CURRENT (0)`.

The generated `game_10C170.o` has 0x50 payload bytes of `.rodata` (the twenty constants in
ROM order, `func_150DECC0` first, no data relocations). `config/game/us-rodata.ld` maps it as
an INFO section at 0x800A0F04 with a 0x50 extent assertion; `config/data/us.json` records the
owner. The neighbouring word 0x800A0F00 is outside the owned payload, and 0x800A0F54 onward
is zero. No reference assembly, compiler flag or verifier change is involved.

# US game_79F10 actor tilt and drift constants

`game_79F10.c` owns the 22 literal words 0x800992D8..0x8009932F of two functions, in
function order. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) supplies the
values below.

`func_150511E8` eases an actor's pitch and roll toward the surface slope and sets its tilt
heading. Its raw HI16/LO16 pairs in `asm/nonmatchings/game_79F10/func_150511E8.s`
(`15051220`/`15051224` through `1505121C`/`15051514`) address the eleven words
0x800992D8..0x80099303, one load per word. They hold `3F333333 3E99999A 3F333333 3F666666
3E4CCCCD 3F19999A 3DB851EC 3E4CCCCD 3F4CCCCD 3D4CCCCD 3DCCCCCD`, exactly `0.7f`, `0.3f`,
`0.7`, `0.9f`, `0.2f`, `0.6f`, `0.09f`, `0.2f`, `0.8f`, `0.05f` and `0.1f`, the literals of
the C source in that order. The two 0.7 words are separate in the ROM. The compiler merges
two equal spellings inside one function, so the source writes one as `0.7f` and one as
`0.7`; the ROM does not show which one had which spelling.

`func_15051558` updates an actor's tilt, pitch and roll drift. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_79F10/func_15051558.s` (`15051578`/`1505157C` through
`1505205C`/`1505208C`) address the eleven words 0x80099304..0x8009932F, one load per
word. They hold `3E4CCCCD 3FB33333 418F3333 3E19999A 3C1374BC 3E4CCCCD 3C656042 3E4CCCCD
3F4CCCCD 3ECCCCCD 3C23D70A`, exactly `0.2f`, `1.4f`, `17.9f`, `0.15f`, `0.009f`, `0.2f`,
`0.014f`, `0.2f`, `0.8f`, `0.4f` and `0.01f`, the literals of the C source in that order.

The generated `game_79F10.o` has 0x58 bytes of `.rodata` payload: the 22 constants in ROM
order with no data relocations (the compiler pads the section to 0x60;
`scripts/trim_game_rodata.py` drops the zero tail). `config/game/us-rodata.ld` maps it as
an INFO section at 0x800992D8 with a 0x58 extent assertion; `config/data/us.json` records
the owner. The words 0x80099204..0x800992D4 before it stay external symbols of the unmatched
`func_1504CB98`, and 0x80099330..0x80099338 stay external symbols of
`func_1505210C`. No reference assembly, compiler flag or verifier change is involved.

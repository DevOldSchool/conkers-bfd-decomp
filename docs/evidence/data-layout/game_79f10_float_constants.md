# US game_79F10 actor tilt and drift constants

`func_15051558` updates an actor's tilt, pitch and roll drift. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_79F10/func_15051558.s` (`15051578`/`1505157C` through
`1505205C`/`1505208C`) address the eleven words 0x80099304..0x8009932F, one load per
word. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`3E4CCCCD 3FB33333 418F3333 3E19999A 3C1374BC 3E4CCCCD 3C656042 3E4CCCCD 3F4CCCCD
3ECCCCCD 3C23D70A` there, exactly `0.2f`, `1.4f`, `17.9f`, `0.15f`, `0.009f`, `0.2f`,
`0.014f`, `0.2f`, `0.8f`, `0.4f` and `0.01f`, the literals of the C source in that order.

The generated `game_79F10.o` has 0x2C bytes of `.rodata` payload: the eleven constants in
ROM order with no data relocations (the compiler pads the section to 0x30;
`scripts/trim_game_rodata.py` drops the zero tail). `config/game/us-rodata.ld` maps it as
an INFO section at 0x80099304 with a 0x2C extent assertion; `config/data/us.json` records
the owner. The neighbouring words 0x800992D8..0x80099300 and 0x80099330..0x80099338 stay
external symbols of the unit's other functions. No reference assembly, compiler flag or
verifier change is involved.

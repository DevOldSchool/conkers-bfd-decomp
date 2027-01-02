# US game_1DC150 surface effect float constants

`func_151AECA0`, the only function in `actor_ground_splatter.c`, fills an effect packet,
places a random number of effects around an object and adds one at its base.
Its raw HI16/LO16 pairs address nine consecutive words at
0x800A9DA8..0x800A9DCB; no other reference function touches them. The
checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`40A28F5C 404147AE 3F4E978E 3F3374BD 413CCCCD 40BCCCCD 40C33333 3A83126F
3727C5AC` there, exactly `5.08f`, `3.02f`, `0.80700004f`, `0.70100003f`,
`11.8f`, `5.9f`, `6.1f`, `0.001f` and `0.00001f` in load order.

The generated `game_1DC150.o` has 0x30 bytes of `.rodata`: the nine constants
and 12 zero bytes of object alignment, with no data relocations. The zero tail
is not in the ROM, where the next word, 0x800A9DCC, is `game_1DC720`'s first
constant (`411CCCCD`), so the build trims it and only the 0x24 payload is
mapped. `config/game/us-rodata.ld` places it as an INFO section at 0x800A9DA8
with a 0x24 extent assertion; `config/data/us.json` records the owner. The
pool starts where `game_1DBD40`'s mapping ends.

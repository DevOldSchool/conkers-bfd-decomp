# US game_DB750 sway float constants

`func_150AE2A0` advances two phases, wraps them through `func_15144B68` and
writes their scaled `func_15047D60` results. Its raw HI16/LO16 pairs address
four consecutive words at 0x8009F750..0x8009F75F; no other reference function
touches them. The checksum-validated US game-data archive (ROM SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`3D851EB8 3D463F14 40458107 40BD3F7E` there, exactly `0.065f`, `0.0484f`,
`3.0860002f` and `5.9140005f` in load order.

The generated `game_DB750.o` has 0x10 bytes of `.rodata`, the four constants
with no padding and no data relocations. `config/game/us-rodata.ld` maps it as
an INFO section at 0x8009F750 with a 0x10 extent assertion;
`config/data/us.json` records the owner.

Until 2026-12-23 these functions were registered in `game_DAFA0` together with
`func_150ADAF0` and `func_150AE280`, which are verified original assembly and
read none of these words. That unit was split at `0xAE2A0` by a maintainer
ruling
([record](../boundaries/game/families/game_raw_exception_entry_family.md#split-at-0xae2a0-maintainer-ruling-2026-12-23));
the constants went with the C functions that read them.

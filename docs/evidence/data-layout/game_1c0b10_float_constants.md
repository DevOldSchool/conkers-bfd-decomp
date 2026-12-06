# US game_1C0B10 smoke packet constants

`func_15193660` fills a `func_15152520` particle packet. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_1C0B10/func_15193660.s` address the nine words 0x800A81C0..0x800A81E3;
no other reference function touches them. The checksum-validated US game-data archive (ROM
SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base 0x80082B20) holds
`C14DC28F 41CB0A3D 414672B1 40A13F7D 3F68ABC5 BF34FDF4 3E85A1CB 3FFAE148 3E9D2F1B` there:
exactly `-12.86f`, `25.38f`, `12.403001f`, `5.039f`, `0.908871f`, `-0.707f`, `0.261f`,
`1.96f` and `0.307f`. With `extern f32` symbols the body stopped at CURRENT 315 (the four
packet values kept in `$f0/$f2/$f12/$f14` were coloured in the wrong order); as literals the
function is `CURRENT (0)`.

The generated `game_1C0B10.o` has 0x24 payload bytes of `.rodata` (the nine constants in ROM
order, no data relocations) padded to a 0x30 object extent. `config/game/us-rodata.ld` maps
it as an INFO section at 0x800A81C0 with a 0x24 payload assertion; the zero tail is trimmed,
and the archive word at 0x800A81E4 (read by `func_151937F4` through `extern f32 D_800A81E4`)
and the later words used by `func_151938E4` and `func_151938FC` stay outside the mapping.
`config/data/us.json` records the owner. No reference assembly, compiler flag or verifier
change is involved.

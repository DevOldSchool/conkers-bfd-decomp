# US game_1E6B40 float constants

`func_151B9690` turns its randomised heading (degrees) into radians before the
`func_15047D60`/`func_15047C00` calls. Its raw HI16/LO16 pair in
`asm/nonmatchings/game_1E6B40/func_151B9690.s` (`lui` at `151B96D0`, `lwc1 $ft3` at
`151B96E8`) addresses `0x800AA580`. `func_151B9964` decays its height and scales its
pulse: its raw pairs address `0x800AA584` (`lui`/`lwc1 $ft2` at `151B99B4`/`151B99B8`),
`0x800AA588` (`151B9A00`/`151B9A08`) and `0x800AA58C` (`151B9A38`/`151B9A40`). No other
reference function touches these words. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds:

| Address | Word | Value | Use |
| --- | --- | --- | --- |
| `0x800AA580` | `3C8EFA35` | `0.017453292f` (pi/180) | `func_151B9690` `angle = arg6 * 0.017453292f` |
| `0x800AA584` | `3F7D70A4` | `0.99f` | `func_151B9964` `arg0->decay * 0.99f` |
| `0x800AA588` | `3EAAAAAB` | `0.33333334f` | `func_151B9964` `scaleX` |
| `0x800AA58C` | `3EAAAAAB` | `0.33333334f` | `func_151B9964` `scaleZ` |

The two equal 1/3 words are separate per-use literals, as IDO emits them. Both functions
are `CURRENT (0)` with the literals (the deferred bodies read them through
`D_800AA580`..`D_800AA58C` externs); `180.0f` and `3.0f` are `lui`-loaded and emit no
rodata. The generated `game_1E6B40.o` has 0x10 bytes of `.rodata` (the four words in
source order), with no data relocations; no other member of the unit emits rodata.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800AA580` with a 0x10 extent
assertion; `config/data/us.json` records the owner. Only the payload is compared. No
reference assembly, compiler flag or verifier change is involved.

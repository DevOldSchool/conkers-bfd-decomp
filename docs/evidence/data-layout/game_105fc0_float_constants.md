# US game_105FC0 trail float constants

## func_150D8FAC trail emission constants

`func_150D8FAC` grows or shrinks the trail's emission scale and emits interpolated samples. Its raw HI16/LO16 pairs in
`asm/nonmatchings/game_105FC0/func_150D8FAC.s` address the five words directly before the trail pool, in IDO's
per-function literal order:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A0B54` | `3D2FD86B` | 0.042931f | emission scale upper bound |
| `0x800A0B58` | `3AB4BF90` | 0.001379f | emission scale growth rate |
| `0x800A0B5C` | `3C8D3CFF` | 0.017241f | emission scale lower bound |
| `0x800A0B60` | `3AB4BF90` | 0.001379f | emission scale decay rate |
| `0x800A0B64` | `3EC28F5D` | 0.38000003f | sample accumulator rate |

Each bound is loaded once and reused for the comparison and the clamp store, which only a literal (not an extern
float that the store could alias) allows. The 1.0f operands are built with `lui`.

## func_150D942C trail constants

`func_150D942C` walks a trail's sample ring, clamps the trail to a maximum length, casts each segment against the
world, applies hit reactions to struck actors, then advances the trail's texture phase and fades its tail. Its raw
HI16/LO16 pairs in `asm/nonmatchings/game_105FC0/func_150D942C.s` address fourteen consecutive words in IDO's
per-function literal order. The checksum-validated US ROM (SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data
base `0x80082B20`) holds:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A0B68` | `44956000` | 1195.0f | maximum trail length |
| `0x800A0B6C` | `C61C3C00` | -9999.0f | unset inverse-length sentinel |
| `0x800A0B70` | `C61C3C00` | -9999.0f | unset inverse-length sentinel (comparison) |
| `0x800A0B74` | `3A89F874` | 0.0010526315f | hit falloff per unit of length |
| `0x800A0B78` | `3EE8F5C3` | 0.455f | knockback speed range |
| `0x800A0B7C` | `3E4DD2F2` | 0.201f | knockback speed base |
| `0x800A0B80` | `3F3851EC` | 0.72f | target speed damping |
| `0x800A0B84` | `BD8F5C29` | -0.07f | push-back distance scale |
| `0x800A0B88` | `4622F983` | 10430.378f | radians to binary angle |
| `0x800A0B8C` | `C3C58000` | -395.0f | texture phase rate |
| `0x800A0B90` | `467FFC00` | 16383.0f | phase wrap upper bound |
| `0x800A0B94` | `41E83D70` | 29.029999f | texture phase per unit of length |
| `0x800A0B98` | `467FFC00` | 16383.0f | phase wrap upper bound (second load) |
| `0x800A0B9C` | `3F4D4FE0` | 0.80200005f | fade start fraction |

The repeated words are separate literal slots in the reference assembly and in the generated object. The remaining
operands (1.0f, 50.0f, 155.0f, -16384.0f and similar) are built with `lui`. The reference's
`lui at,%hi(D_7FFFC000)`/`addiu a2,t5,%lo(D_7FFFC000)` pair is the constant `-0x4000` split by splat into a
pseudo-symbol relocation; the candidate's `lui 0x8000`/`addiu -0x4000` links to the identical bytes. With the
literals the function is `CURRENT (0)`.

## func_150DA67C spark and debris constants

`func_150DA67C` spawns sparks or debris for a trail hit and accumulates its spawn timers. Its HI16/LO16 pairs in
`asm/nonmatchings/game_105FC0/func_150DA67C.s` address the sixteen words directly after the trail pool, in the same
per-function literal order:

| Address | Word | Literal | Use |
| --- | --- | --- | --- |
| `0x800A0BA0` | `3E4BC6A9` | 0.19900002f | spark timer rate base |
| `0x800A0BA4` | `3E1DB22E` | 0.15400001f | spark timer rate range |
| `0x800A0BA8` | `3F7E5E57` | 0.993627f | spark auxiliary z |
| `0x800A0BAC` | `3F84E4E2` | 1.038235f | spark descriptor scale |
| `0x800A0BB0` | `3DBA5E36` | 0.091000006f | spark speed range |
| `0x800A0BB4` | `3DCED917` | 0.101f | spark speed base |
| `0x800A0BB8` | `3D75C290` | 0.060000002f | debris timer rate (base and range) |
| `0x800A0BBC` | `405EB852` | 3.48f | debris config |
| `0x800A0BC0` | `402A3D70` | 2.6599998f | debris config |
| `0x800A0BC4` | `3FAA5E36` | 1.3310001f | debris config |
| `0x800A0BC8` | `3F947AE2` | 1.1600001f | debris config |
| `0x800A0BCC` | `3C75C28F` | 0.015f | debris config |
| `0x800A0BD0` | `3BE56041` | 0.0069999998f | debris config |
| `0x800A0BD4` | `3E4CCCCD` | 0.2f | debris spawn chance |
| `0x800A0BD8` | `3E4CCCCD` | 0.2f | glint timer rate base |
| `0x800A0BDC` | `3DD4FDF4` | 0.104f | glint timer rate range |

## Placement

The generated `game_105FC0.o` has 0x8C bytes of `.rodata` and no data relocations: the five `func_150D8FAC`
constants, the fourteen trail constants and the sixteen `func_150DA67C` constants, in ROM order.
`config/game/us-rodata.ld` maps it as an INFO section at `0x800A0B54` and asserts the 0x8C extent, so the linked
section ends at `0x800A0BE0`, where the [game_108320 beam constants](game_108320_float_constants.md) start;
`config/data/us.json` records the owner. No reference assembly, compiler flag or verifier change is involved.

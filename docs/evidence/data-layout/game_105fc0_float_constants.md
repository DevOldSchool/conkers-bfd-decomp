# US game_105FC0 trail float constants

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

The generated `game_105FC0.o` has 0x40 bytes of `.rodata`: the fourteen constants in ROM order and 8 zero assembler
padding bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at `0x800A0B68` and
asserts a 0x38 extent, so `scripts/trim_game_rodata.py` drops the padding at compile time and the linked section ends
at `0x800A0BA0`; `config/data/us.json` records the owner. The padding cannot be kept: the ROM holds literals from
`0x800A0BA0` onwards (`3E4BC6A9` 0.19900002f, `3E1DB22E` 0.15400001f, `3F7E5E57` 0.993627f, `3F84E4E2` 1.038235f, ...)
that belong to the raw member `func_150DA67C` of the same unit; they stay extern reads, which the data link copies
from the ROM as a gap range until that function is matched. The words from `0x800A0BE0` are the
[game_108320 beam constants](game_108320_float_constants.md). No reference assembly, compiler flag or verifier change
is involved.

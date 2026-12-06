# US game_1188E0 burst constants

`func_150EB8C4` builds a four-particle burst descriptor. It loads one
particle field value from `0x800A14E8` and, before its emission loop, hoists
four loop constants from `0x800A14EC`, `0x800A14F0`, `0x800A14F4` and
`0x800A14F8` into saved float registers, each with a `lui`/`lwc1` pair.
`func_150EBC80` spawns a burst at an actor position and, in a two-pass loop,
passes a fixed spread scale to `func_151541B8`, loaded once before the loop
from `0x800A14FC`. The checksum-validated US ROM (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`)
contains these big-endian words:

| Address | Word | Value | Function |
| --- | --- | --- | --- |
| `0x800A14E8` | `3EDEB853` | `0.43500003f` | `func_150EB8C4` |
| `0x800A14EC` | `BFCF7CEE` | `-1.621f` | `func_150EB8C4` |
| `0x800A14F0` | `3F1DF3B7` | `0.61700004f` | `func_150EB8C4` |
| `0x800A14F4` | `C0F1BA5F` | `-7.5540004f` | `func_150EB8C4` |
| `0x800A14F8` | `4171BA5F` | `15.108001f` | `func_150EB8C4` |
| `0x800A14FC` | `3FD20C49` | `1.6409999f` | `func_150EBC80` |

With an extern symbol `func_150EBC80` scored CURRENT (130), with
constant-register differences in the hoisted loads; the literals reproduce
both raw functions. `func_150EB8C4` also passes `1.6409999f` as a
call argument, which IDO materialises with `lui`/`ori` and does not pool. The
generated `build/us/src/game/game_1188E0.o` has 0x20 bytes of `.rodata`: the
six words above in that order followed by eight zero alignment bytes, with no
data relocations. The words before `0x800A14E8` are loaded by
`func_150EB614` through extern symbols and the word at `0x800A1500` belongs to
the following data; neither is owned by this mapping or treated as padding.

`config/game/us-rodata.ld` places this pool in an INFO section at
`0x800A14E8` with `SUBALIGN(4)` and asserts the exact 0x18-byte payload.
`config/data/us.json` records the source owner and its completed-path alias.
The original data archive supplies the runtime bytes.

Both functions passed independent full-span `CURRENT (0)`, layout, progress and
whitespace checks. Clean batch verification remains the linked integration gate.
No reference assembly, compiler options or verifier rules changed.

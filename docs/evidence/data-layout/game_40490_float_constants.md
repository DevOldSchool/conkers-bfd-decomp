# US game_40490 angle and effect float constants

The unit's rodata is one first-use literal pool at 0x80096688..0x800966B3, owned by three functions in source order.
The checksum-validated US game-data archive (ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
0x80082B20) holds exactly the single-precision values of the C literals listed below.

- `func_150144B8` converts two packet angles from degrees to radians and scales a packed byte. It loads `0.017453292f`
  (pi/180) and `0.7853982f` (pi/4) from 0x80096688 (`3C8EFA35 3F490FDB`). With extern symbols IDO allocates the
  function differently (CURRENT 207); the literals reproduce the raw function.
- `func_1501474C` rotates a rectangle by its packet angle. It loads `0.017453292f` twice, once for the sine and once
  for the cosine argument, from 0x80096690 and 0x80096694 (`3C8EFA35 3C8EFA35`). It matched with the extern symbols
  `D_80096690`/`D_80096694` and keeps CURRENT (0) with the literals.
- `func_15014B60` spawns a six-light effect with randomised angles. It loads `0.000015259022f` (1/65535) three
  times, `0.15258789f`, `0.001f` and `0.45776367f` with `0.000001f` from 0x80096698..0x800966B3 (`37800080 37800080
  3E1C4000 3A83126F 37800080 3EEA6000 358637BD`); IDO emits one word per use of the angle scale in the unrolled
  first-use order. The raw function had no C candidate; with these literals it is CURRENT (0). `360.0f` is built
  with `lui`.

The generated `game_40490.o` has 0x30 bytes of `.rodata`: the 0x2C-byte payload in load order followed by 4 zero
alignment bytes, with no data relocations. `config/game/us-rodata.ld` maps it as an INFO section at 0x80096688 with a
0x30 extent assertion and a 0x2C payload; `config/data/us.json` records the owner. The alignment bytes fall at
0x800966B4 (`C61C4000`, -10000.0f), which a later member of this unit still reads through the extern `D_800966B4`; they do not describe ROM contents
and only the payload is compared. The preceding words (`3A83126F`, `2F0BCDFE`) belong to other functions' pools and
stay outside this mapping. No reference assembly, compiler flag or verifier changes are involved.

## func_150130B4 tables, switch table and literals (round-44)

`zone_create_flare_beam` (`func_150130B4`) emits 0xC0 bytes of `.rodata` ahead of the pool above, in ROM at 0x80096580..0x8009663F:
its local `stageSets` initializer (`0000000C 0000000D 0000000E`), the static `sZoneFlareTextures`
(`00000003 00000015 00000068 00000069 0000007E`), `sZoneFlareModes` (`00003400 00003400 00002200 00003400 00003400`)
and `sZoneFlareCallbackSets` (`00000002`..`00000009`) tables, the literals `0.003921569f`, `0.41f`, `0.2f` and `0.000001f`
(`3B808081 3ED1EB85 3E4CCCCD 358637BD`), the 19-entry switch table at 0x800965E4 (sites 0x3F4 / 0x3FC), and
`0.975f`, `0.325f`, `0.0596f`, `-0.0125f` (`3F79999A 3EA66666 3D741F21 BC4CCCCD`). The 0x48 bytes at
0x80096640..0x80096687 still belong to later functions' extern symbols, so `scripts/split_game_rodata.py` splits
the object at 0x0 (0x64 pool), 0x64 (0x4C table), 0xB0 (0x10 pool) and 0xC0 (the 0x2C pool above, still at
0x80096688). The six-byte `objectIds` initializer is IDO's anonymous `.data` copy at 0x80082E98; the unit defines
`gZoneInitCallbacks` ahead of the function so the copy follows it. `./conker game-build` reports every range matching US ROM data.

## The 19 extern words become literals (2026-12-24)

The sections above describe the split layout as it stood. The unit read 19 more float words through
`extern f32`:

| Address | Words | Literals | Function |
| --- | --- | --- | --- |
| `0x80096640` | `3E4D013A 3D4CCCCC` | `0.20019999f`, `0.049999997f` | `func_15013778` |
| `0x80096648` | `40490FDB C61C4000` | `3.1415927f`, `-10000.0f` | `func_150139AC` |
| `0x80096650` | `3A83126F` | `0.001f` | `func_15013C38` |
| `0x80096654` | `3D4CCCCD 3CA3D70A 47C34FF3 3D3851EC 3F333333 41B4CCCD 415C9375 4267E042 422ADB23 42ED86A8` | `0.05f`, `0.02f`, `99999.9f`, `0.045f`, `0.7f`, `22.6f`, `13.786f`, `57.969f`, `42.714f`, `118.763f` | `func_15013DE8` |
| `0x8009667C` | `C61C4000` | `-10000.0f` | `func_15014144` |
| `0x80096680` | `3A83126F 2F0BCDFE` | `0.001f`, `1.271516e-10f` | `func_150142EC` |
| `0x800966B4` | `C61C4000` | `-10000.0f` | `func_150151D4` |

Order check: only this unit's code reads the words, each has one reading function, every function's words are
contiguous, and the functions stand in code order between the ranges the unit already owned (`func_150130B4`'s
at `0x80096580`-`0x80096640`, the later functions' at `0x80096688`-`0x800966B4`); `func_150151D4` is the last
function with a literal. The literals are the shortest that give the ROM words.

Six functions take the literals with no change to their code. `func_150142EC` uses `0.001f` four times and the
ROM has one word and one load, kept in `$f0` over the four products, all before the call of `func_1514462C`.
With the source's `first = arg0->unk_20;` and the two later products written from `first`, the literal form
moves those two products behind the call and emits `0.001f` twice (47 code words differ); a local holding
`0.001f` gives the same 47 words. Written like the two products before them, from the member itself
(`(f32)(arg0->unk_20 & 0xFFFF) * 0.001f` and `(f32)((arg0->unk_20 >> 16) & 0xFFFF) * 0.001f`), the function
compiles to the ROM's code and the object has one `0.001f` word. The local `first` keeps its later use.

The object's `.rodata` is then 0x140 bytes: 0x138 of payload equal to the ROM from `0x80096580` to
`0x800966B8`, then zero padding; the two words `0x800966B8` and `0x800966BC` are zero in the ROM and no code
reads them. The unit leaves the split tool and has one whole placement at `0x80096580` with a 0x138
extent assertion.

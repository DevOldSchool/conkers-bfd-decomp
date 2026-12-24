# US game_83300 kind switch table

`func_1505E874` picks the follow-up state for an actor whose animation has reached its
last phase. When no model-specific rule applies, it switches on the animation record's
kind byte. Kinds 0x0E to 0x48 go through a 59-entry table at `0x80099540`: the raw code
subtracts 0x0E, bounds the index with `sltiu 59`, and dispatches through HI16/LO16 sites
at `0x1505EB44` and `0x1505EB4C` (unit `.text` offsets `0x8CF4`/`0x8CFC`). Any other kind
takes the default target. The checksum-validated US game-data archive (SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base `0x80082B20`) holds, from
`0x80099540` (SHA-256 `96a444d8a486a8a5cd56d91db052e459de3ca6df79cc07ecd7203cbbb87c0427`):

```
1505EB80 1505EB80 1505EB88 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8
1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8
1505EBC8 1505EBC8 1505EB58 1505EB58 1505EBC8 1505EBC8 1505EBC8 1505EB58
1505EB58 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EB68 1505EB60
1505EB60 1505EB60 1505EBC8 1505EBC8 1505EBC8 1505EB58 1505EB58 1505EBC8
1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EBC8
1505EBC8 1505EBC8 1505EBC8 1505EBC8 1505EB70 1505EB78 1505EBC8 1505EBC8
1505EBC8 1505EBC8 1505EB58
```

| Target | Kinds | Result |
| --- | --- | --- |
| `1505EB58` | 0x20, 0x21, 0x25, 0x26, 0x33, 0x34, 0x48 | next state 0 |
| `1505EB60` | 0x2D, 0x2E, 0x2F | next state 7 |
| `1505EB68` | 0x2C | next state 8 |
| `1505EB70` | 0x42 | next state 0xC |
| `1505EB78` | 0x43 | next state 0xB |
| `1505EB80` | 0x0E, 0x0F | next state 0x10 |
| `1505EB88` | 0x10 | sets byte +0x1AC of the actor's state block, stores two `D_800D1580` words around calls to `func_1506E5FC` and `func_1506E8D8`, next state 0 |
| `1505EBC8` | every other kind | next state 1 |

The case bodies are laid out in that target order, so the C lists the cases in the same
order. The words before the table, up to `0x8009953F`, are read by other `game_83300`
members through extern symbols, which they keep. The table ends at `0x8009962B`, directly before
`func_1505F188`'s literal pool at `0x8009962C`.

The generated `game_83300.o` has 0x1D0 bytes of `.rodata`. The table is object offset 0x70
(0xEC bytes, 59 `R_MIPS_32` text relocations), after the unit's three tables (0x18 bytes, defined on
2026-12-24) and the literal pools of `func_15055E50`,
`func_15058898`, `func_15058F24`, `func_1505A770` and `func_1505A9AC`. The four later pools, starting with
`func_1505F188`'s, follow it, and 12 zero alignment bytes end the section. `scripts/split_game_rodata.py` maps it as the table range
`(0x70, 0xEC, 0x8CF4, 0x8CFC)`. `config/game/us-rodata.ld` places `.rodata.83300_70`
as an INFO section at `0x80099540` with an exact 0xEC size assertion, the later pools
are `.rodata.83300_15c`, `_164`, `_1bc` and `_1c0` at unchanged addresses, and
`config/data/us.json` records the owner. See
[literal sub-pools](game_rodata_literal_sub_pools.md). No reference assembly, compiler flag
or verifier change is involved.

Since 2026-12-24 the words before the table are literals of their functions and the unit has one whole `.rodata`
placement at `0x80099420` (0x278 bytes); the table is object offset 0x120 and still stands at `0x80099540`. The
split ranges named above no longer exist ([record](game_83300_float_constants.md#whole-placement-2026-12-24)).

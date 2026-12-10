# Unreferenced return-only stubs split from matched parent spans

Evidence type: `structural_analysis`

Two registered US game spans each ended with an unlabelled eight-byte
`jr $ra; nop` sequence that followed the parent routine's own complete
epilogue. Their C sources already carried that sequence as a separate empty
function definition, and the complete source units built byte-identically.
This record splits the two spans at those sequences so that each registered
span equals one C definition. It adds two canonical `func_<vram>` labels and
changes no instruction word, source body, map entry or source-unit boundary.

| Parent | Old span | New span | Split symbol | Split span | Source |
| --- | ---: | ---: | --- | ---: | --- |
| `func_15073054` | `0x24` | `0x1C` | `func_15073070` | `0x8` | `src/game/game_981E0.c` |
| `func_1507DB44` | `0x28` | `0x1C` | `func_1507DB64` | `0x8` | `src/game/game_A9D90.c` |

Owned retail game code SHA-1: `90d7bf2f61e5fd4e2e6b72ea4d21ce9447382fe5`.

## Why the spans were stale

Both parents were recorded as matched when the registered-span comparison
still extracted the candidate words from the whole focused object. The
following C definition in the same object supplied the trailing `jr $ra; nop`,
so the 36- and 40-byte spans scored `CURRENT (0)`. Since the comparison was
hardened to score only the candidate symbol's own words (short interior
extents are truncated to their real instructions so missing words count),
`./conker finish` on either parent reports `CURRENT (200)` with the last two
reference rows missing, on an untouched checkout as well. The unit builds
remained byte-identical throughout, which is why `verify-batch` never failed.

## Why a split rather than a longer parent

The retained bytes at `0x73070` and `0x7DB64` are

```text
03E00008  jr   $ra
00000000  nop
```

immediately after the parent's own `jr $ra; nop`. The pinned IDO compiler
emits exactly one epilogue per C function and removes unreachable code at the
game units' optimisation level, so no single C definition can produce a second
return sequence after a completed epilogue. The only source-level construct
that yields these words at these addresses is a separate empty function, which
is what both sources have defined since their original matches. Treating the
words as parent padding would require either a C body that the compiler cannot
produce or a comparison that again borrows words from a neighbouring symbol.

## What this record does not claim

- No function-pointer table or code reference to `0x15073070` or
  `0x1507DB64` exists in retail game data or code; the earlier
  [callback-symbol review](game_return_callback_symbols.md) stands. These
  labels name address ranges whose C definition is an empty function, not
  callback identities or historical names.
- The source-unit boundaries, membership order and integration states of
  `game_981E0.c` and `game_A9D90.c` are unchanged; the new members sit between
  their parent and the parent's former successor.
- The other unreferenced return sequences retained inside raw spans
  (`150045BC`, `15040A4C`, `1507DB34`, `1507DB3C`, `1513E134`) were not
  promoted by this first pass. They sat inside spans that had no accepted C
  definition, so the compiler argument above had not yet been exercised for
  them. `150045BC`, `15040A4C` and `1513E134` were split later, once their
  parents' C reproduced every other word; see
  [the deferred-parent splits](#deferred-parent-splits) below.
  `1507DB34` and `1507DB3C` were split once their parent was matched; see
  [the raw-parent split](#raw-parent-split).

## Transaction and validation

Each split used the inventory transaction

```sh
./conker split-game-function --parent func_15073054 --id func_15073070 --us func_15073070
./conker split-game-function --parent func_1507DB44 --id func_1507DB64 --us func_1507DB64
```

after adding the two labels to `config/symbols/game-us.txt` and regenerating
the raw reference with `./conker game-asm`. The transaction requires the
regenerated reference to partition the registered span exactly at the new
symbol, records the new member as raw ASM inside the parent's source unit,
shortens the parent span and withdraws the parent's stale match evidence. The
regenerated reference added exactly the two labels and changed no instruction
word. All four spans were then re-proved through `./conker finish` and a clean
`./conker verify-batch` with the four work items.

## Deferred-parent splits

Five deferred US game parents had preserved C candidates that reproduced
every word of their registered span except a final unlabelled `jr $ra; nop`
after the candidate's own complete epilogue. Their deferred scores (200, or
220 for `func_1513E084`) were exactly that missing pair, apart from two
branch-operand rows in `func_1513E084` that were fixed in C separately. This
exercises the compiler argument above for each parent: a single C function
cannot yield a second return sequence after its epilogue, so the eight bytes
are a separate empty function.

| Parent | Old span | New span | Split symbol | Source |
| --- | ---: | ---: | --- | --- |
| `func_15004574` | `0x50` | `0x48` | `func_150045BC` | `src/game/game_30E90.c` |
| `func_15040A40` | `0x14` | `0xC` | `func_15040A4C` | `src/game/game_6D800.c` |
| `func_1513E084` | `0xB8` | `0xB0` | `func_1513E134` | `src/game/game_169510.c` |
| `func_1516E8CC` | `0x3E0` | `0x3D8` | `func_1516ECA4` | `src/game/game_19A8B0.c` |
| `func_151957B0` | `0x7C` | `0x74` | `func_15195824` | `src/game/effects/characterflamethrower.c` |

The beta index independently proposes `150045BC` as an entry (see
[the remaining upstream C groups](game_remaining_upstream_c_groups.md)).
`15040A4C` and `1513E134` are the interior entry proposals that the
[dispatcher evidence](game_dispatcher_callback_groups.md#resolving-the-function-index-disagreements)
retained inside the preceding raw spans. `1516ECA4` and `15195824` have no
index proposal; they rest on the compiler argument alone. As above, no
callback identity or historical name is claimed, and no reference to any of
the five addresses exists in retail game data or code.

Each split added the label to `config/symbols/game-us.txt`, regenerated the
reference with `./conker game-asm` (only the five labels changed), resumed the
deferred parent and ran
`./conker split-game-function --parent <parent> --id <stub> --us <stub>`.
Each source then gained `void <stub>(void) {}` directly after its parent.
All ten spans scored `CURRENT (0)` through `./conker finish` and passed one
clean `./conker verify-batch` with the rest of the round-10 batch. The
source-unit boundaries are unchanged, and all five units remain mixed.

## Raw-parent split

`func_1507D754` (`src/game/game_A9D90.c`) was an untouched raw span of
`0x3F0` bytes ending with two consecutive unlabelled `jr $ra; nop` pairs at
`0x1507DB34` and `0x1507DB3C`, after the routine's own epilogue at
`0x1507DB20`. Its new C switch reproduced every other word of the span
(`CURRENT (800)`: the four rows of those two pairs plus the four jump-table
address rows, resolved separately by the
[game_A9D90 table mapping](../../../data-layout/game_a9d90_jump_table.md)).
By the compiler argument above, neither pair can belong to the parent, and
two return sequences need two empty functions.

| Parent | Old span | New span | Split symbols | Source |
| --- | ---: | ---: | --- | --- |
| `func_1507D754` | `0x3F0` | `0x3E0` | `func_1507DB34`, `func_1507DB3C` | `src/game/game_A9D90.c` |

`split-game-function` requires the regenerated reference to partition the
span at exactly the new symbol, so the labels were added one at a time:
`func_1507DB3C` first (parent to `0x3E8`), then `func_1507DB34` (parent to
`0x3E0`). Each `./conker game-asm` run changed only the added `glabel` lines
in `reference/game/us/asm/7C8E0.s`. The source gained
`void func_1507DB34(void) {}` and `void func_1507DB3C(void) {}` after the
parent. All three spans scored `CURRENT (0)` through `./conker finish`. As
above, no callback identity or historical name is claimed, and no reference
to either address exists in retail game data or code. The source-unit
boundary is unchanged and the unit remains mixed.

## Round-24 deferred-parent split

`func_1503EA54` (`src/game/game_6B320.c`) advances every active particle of a
slot by its per-axis rates. Its C now reproduces every word of the old
`0x124`-byte span except the final unlabelled `jr $ra; nop` at `0x1503EB70`,
which follows the function's own `jr $ra; nop` at `0x1503EB68`. As in the
deferred-parent splits above, a single C function cannot emit a second return
sequence after its epilogue, so the eight bytes are a separate empty function.

| Parent | Old span | New span | Split symbol | Source |
| --- | ---: | ---: | --- | --- |
| `func_1503EA54` | `0x124` | `0x11C` | `func_1503EB70` | `src/game/game_6B320.c` |

The beta index already proposed `1503EB70` as an entry; the
[raw state lifecycle groups](../families/game_raw_state_lifecycle_groups.md#anonymous-return-sequences-and-limits)
had kept it inside the parent's raw span for lack of a matched parent. The
label was added to `config/symbols/game-us.txt`, `./conker game-asm` added
only the `glabel func_1503EB70` line in `reference/game/us/asm/3DE70.s`, the
deferred parent was resumed and `./conker split-game-function --parent
func_1503EA54 --id func_1503EB70 --us func_1503EB70` shortened the parent to
`0x11C`. The source gained `void func_1503EB70(void) {}` after the parent.
Both spans scored `CURRENT (0)` through `./conker finish`. No callback identity
or historical name is claimed, and no reference to the address exists in
retail game data or code. The source-unit boundary is unchanged.

## Referenced end-marker split

`func_15001A08` (`src/game/game_2DF70.c`) sizes the scratch buffer from
`D_80091AF0`, waits for the PI, reads the cartridge word at
`(D_80000308 | 0xB0000D24) | 0xA0000000` and doubles the size when that word
is not `0x98CCE31A`. Its C reproduces every word of the old `0x108`-byte span
except the final `jr $ra; nop` at `0x15001B08`, which follows the function's
own `jr $ra; nop` at `0x15001B00`. Unlike the stubs above, this address is
referenced: `func_150AEB9C` (`src/done/game/game_DBA60.c`) loads
`%hi/%lo(0x15001B08)` as the exclusive end bound of a word checksum that
starts at `func_15001A08`. A function used as the end marker of a code range
is consistent with a separate empty definition, and by the compiler argument
above no single C function can emit the second return sequence.

| Parent | Old span | New span | Split symbol | Source |
| --- | ---: | ---: | --- | --- |
| `func_15001A08` | `0x108` | `0x100` | `func_15001B08` | `src/game/game_2DF70.c` |

The label was added to `config/symbols/game-us.txt` (it was previously the
data label `D_15001B08`), the deferred parent was resumed and
`./conker split-game-function --parent func_15001A08 --id func_15001B08 --us
func_15001B08` shortened the parent to `0x100`. The source gained
`void func_15001B08(void) {}` after the parent. `game_DBA60.c` keeps its
`extern u32 D_15001B08`; the bootstrap symbols still provide that name at the
same address, and `func_150AEB9C` rechecks at `CURRENT (0)`.

The same change adds two `MIPS_NONE` overrides in `config/relocs/game-us.txt`
for `rom:0x1A70`/`0x1A78`: the `lui $at, 0xA000; or; lw 0(...)` sequence is the
KSEG1 base ORed into a cartridge address, which the splitter otherwise
symbolised as `%hi/%lo(D_A0000000)`. `./conker game-asm` changed only those two
operands and the new label. All three spans scored `CURRENT (0)` through
`./conker finish`. The source-unit boundary is unchanged.

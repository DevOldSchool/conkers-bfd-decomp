# Zero padding split from the last game unit's final function

Evidence type: `structural_analysis`

> **Superseded on 2026-12-24.** The sixteen zero words are the text of the SDK
> member `parameters.o` (`.space 0x40` before 2.0I). `func_151EF000` was
> retired, `game_215960` ends at `0x1EF000`, and the GAME link takes the words
> from the archive. Decided by the coordinating session under the user's
> mandate; see [the record](../../../data-layout/main_text_zero_tail_226b0.md).
> The split of `func_151EEFF0` at `0x151EF000` described below still stands.

The registered US span of `func_151EEFF0`, the last member of
`src/game/game_215960.c`, was 0x50 bytes: four instruction words followed by
sixteen zero words. This record splits the span at the first zero word so
that the registered function equals its C definition, and keeps the zero
words as a separate retained span. It adds one label and changes no
instruction word, map entry or source-unit boundary.

| Parent | Old span | New span | Split symbol | Split span | Source |
| --- | ---: | ---: | --- | ---: | --- |
| `func_151EEFF0` | `0x50` | `0x10` | `func_151EF000` | `0x40` | `src/game/game_215960.c` |

## The words

```text
151EEFF0  3C01800F  lui   $at, %hi(D_800E9D00)
151EEFF4  AC209D00  sw    $zero, %lo(D_800E9D00)($at)
151EEFF8  03E00008  jr    $ra
151EEFFC  00000000  nop
151EF000  00000000  (sixteen zero words through 151EF03C)
```

`0x150078CC` calls `func_151EEFF0`. No instruction in the regenerated game
code reference refers to an address in `0x151EF000..0x151EF03F`; game data
was not searched for pointers into the range.
The next word, `0x151EF040`, starts libultra `piread`
(`config/game/us.yaml`, reviewed in
[the SDK archive extents](../../../libraries/game_sdk_additional_objects.md)).

## Why a split rather than a longer function

`void func_151EEFF0(void) { D_800E9D00 = 0; }` compiles to exactly the four
instruction words. The pinned IDO compiler aligns an object's text to 16
bytes, so a C object can end with at most 12 zero bytes; the function already
ends on a 16-byte boundary and no C definition yields sixteen further zero
words. With the 0x50 span the focused comparison scored the natural C at 1300
(thirteen missing rows) and the terminal-padding proof, which accepts 4, 8 or
12 bytes, did not apply. The zero words are therefore not part of the
function.

## What this record does not claim

- `func_151EF000` names an address range of padding. It is not a routine, a
  callback or a historical name; the `func_` prefix is what the split
  transaction requires.
- The cause of the padding is not established. A linker alignment between the
  game's own code and the SDK archive members and one or more objects with
  zero-filled text would both leave these words.
- The source-unit boundary of `game_215960.c` (`0x1E84B0..0x1EF040`) and its
  membership order are unchanged; the new member is the unit's last.

## Transaction and validation

After adding `func_151EF000` to `config/symbols/game-us.txt` and regenerating
the raw reference with `./conker game-asm`:

```sh
./conker split-game-function --parent func_151EEFF0 --id func_151EF000 --us func_151EF000
./conker finish func_151EEFF0
./conker verify-original-asm func_151EF000 --reason "<reason>" --evidence-reference <this file>
```

`finish` matched `func_151EEFF0` at `CURRENT (0)` on the 0x10-byte span. The
padding stays an unchanged `GLOBAL_ASM` body in the unit, classified as
verified original assembly with full-span ROM proof, so every byte of the
unit remains owned and none of it is counted as matched C.

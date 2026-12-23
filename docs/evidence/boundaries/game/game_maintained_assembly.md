# Maintained assembly source for the GAME's original-assembly units

Evidence kind: `structural_analysis`. The GAME routines recorded as
`original_asm` are hand-written assembly; see the
[audit](../original_asm_audit.md). This note records how their units get
maintained source, in the way main's did
([main note](../main/main_maintained_assembly.md)). The routines stay
`original_asm`. They are not matched C and enter no C count. No routine's
state or span changes. Two unit boundaries do, by maintainer rulings of
2026-12-23: `game_DAFA0` was split at `0xAE2A0` (see below), and
`game_D5650` now runs on to `0xAA470` to take the sine table that ends its
object
([ruling](mapping/game_reconciled_text_data_tail_aa470.md#owner-of-d_150a9c40-maintainer-ruling-2026-12-23)).

## Route

- **Source:** `src/game/<unit>.s`, one file per source unit, written and
  commented by hand and not regenerated from the ROM. It keeps the `func_` and
  `D_` names, gives every interior entry a label and names constants with
  `.equ`. Every operand the reference writes through a symbol keeps that
  symbol, so that the object has the relocations of the report's target.
- **Build:** the unit's map entry stays `c, game/<unit>` in
  `config/game/us.yaml`. A static pattern rule in the Makefile
  (`GAME_MAINTAINED_ASM`) assembles `src/game/<unit>.s` into the object the
  integrated GAME link already takes for that unit,
  `build/game-integrated/us/src/game/<unit>.o`, in place of compiling the C
  scaffold. The link script and every address are unchanged, except that
  `game_D5650.o` now supplies `0xA9C40:0xAA470` in place of a separate data
  object.
- **Scaffold:** `src/game/<unit>.c` keeps its `GLOBAL_ASM` lines. It is the
  inventory and `verify-original-asm` reference.
- **Only units whose members are all `original_asm`** can take this route.
  `game_DAFA0` held matched C as well until it was split at `0xAE2A0` on
  2026-12-23 (a maintainer ruling, recorded in
  [the unit's boundary evidence](families/game_raw_exception_entry_family.md#split-at-0xae2a0-maintainer-ruling-2026-12-23));
  its two routines now take this route and the C functions are
  `src/done/game/game_DB750.c`. `game_215960` also holds matched C and is
  left as it is.
  The four units of the five provisional float helpers are left out.

## What the report credits, and when

`scripts/objdiff_original_asm.py` accepts a GAME unit under the checks it
applies to main and the debugger:

- every member is `original_asm` and the members cover the unit exactly, or
  stop exactly where the map records data that ends the unit's own text
  (one unit, `game_D5650`; the entry must directly follow the unit's `c`
  entry and the data must start at a label);
- the map entry at the unit's start is the `c` entry of the unit's own source,
  and the next entry is at its end;
- each member's independent `verify-original-asm` proof is rerun and its span
  hash is unchanged;
- the maintained file is assembled afresh through `make assemble-maintained`
  and is byte-identical to the object the integrated link uses;
- that object, linked alone at its address, equals the ROM over the whole
  unit, with every member at its registered offset;
- a fresh proof of the GAME code image exists: the report refreshes the
  integrated GAME build, which stops unless its code equals the ROM's, and
  then compares the linked code with the checksum-validated GAME code itself.

`scripts/objdiff_report.py` plans a GAME unit this way only when
`src/game/<unit>.s` exists. A qualifying unit is labelled
`Original assembly`. No check was loosened for any unit without such a map
entry; the one extension above was made for the ruling on `D_150A9C40`.

## First unit: `game_D4C20`

`func_150A7770` (28 bytes of instructions, 4 of padding) fills a run of
bytes. With `src/game/game_D4C20.s`:

- the integrated object is byte-identical to the assembled maintained file;
- `./conker game-build` passes (`conker.game.us.integrated.bin: OK`);
- `./conker verify-original-asm func_150A7770 --check` passes;
- `./conker objdiff report` passes. The unit is matched and complete, 28 of
  28 function bytes, labelled `Original assembly`. Matched code is 2,139,656
  bytes, 28 more than before; matched data is unchanged at 64,882,259.

## Reproduction

```sh
./conker game-build
./conker verify-original-asm func_150A7770 --check
./conker test -p 'test_objdiff_original_asm.py'
./conker objdiff report
```

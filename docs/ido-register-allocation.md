# IDO register allocation reference

This page records how IDO's optimizer (`uopt`) and code generator (`ugen`)
choose registers, temporaries and spill slots, where each statement comes
from, and which experiments on this project's compiler confirmed it. The
[workflow](decompilation-workflow.md#register-allocation-model) states the
same model as rules for matching; read that first. This page is for checking a
rule against its source, and for extending the model.

## Sources and confidence

| Tag | Meaning |
|---|---|
| **[5.3]** | Confirmed by experiment on the pinned IDO 5.3: a prediction made from the rule, then observed |
| **[7.1 source]** | Read in the decompiled IDO 7.1 `uopt`; not separately tested on 5.3 |
| **[ugen source]** | Read in the matching `ugen` decompilation, which covers 5.3 |
| **[inferred]** | Follows from the source but was neither run nor tested |

- `uopt`: `github.com/n64decomp/ido` at `d068e439`, `src/uopt/*.c`. It is a C
  translation of the IDO 7.1 optimizer, not byte-matching. File and line
  references below are to that revision.
- `ugen`: `github.com/decompals/ido-matching-decomp` at `a87bbc55`,
  `src/ugen/reg_mgr.p`, `eval.p`, `ugen.p`, a matching Pascal decompilation
  for 5.3 and 7.1.
- IDO 5.3 was measured with `./conker probe --regalloc`, which reads the
  optimizer's own listings. Wherever a number was compared, 5.3 printed what
  the 7.1 formula gives: 16/9, 24/10 and 10/3 in `func_15132B80`, 53/3 for a
  variable with five references at loop depth one and three outside.

## Pipeline and register numbering

**Phase order [7.1 source].** Per function (`oneproc`, `uoptmain.c` about
430-480): `makelivranges`, `regdataflow`, `localcolor`, `spilltemps` (which
also builds interference), `globalcolor`, `opt_saved_regs`, `reemit`.

**Register indices [5.3].** `uopt` numbers registers from 1
(`coloroffset`, `uoptutil.c:2295-2309`). The listings print these indices;
`probe --regalloc` prints names. The names were checked against emitted code
for the integer registers and for `f0`, `f2`, `f12`, `f14`, `f20`.

| Index | Register | Class |
|---|---|---|
| 1-2 | `v0`, `v1` | integer, caller-saved |
| 3-6 | `a0`-`a3` | integer, caller-saved |
| 7-12 | `t0`-`t5` | integer, caller-saved |
| 13 | `ra` | caller-saved in a function that makes calls |
| 14-21 | `s0`-`s7` | integer, callee-saved |
| 22 | `fp` | integer, callee-saved |
| 23 | `ra` | callee-saved in a leaf function |
| 24-29 | `f0`, `f2`, `f12`, `f14`, `f16`, `f18` | float, caller-saved |
| 30-35 | `f20`-`f30` | float, callee-saved |

`t6`-`t9` and `f4`-`f10` are never allocated by `uopt`; `ugen` keeps them for
expression temporaries.

**Basic blocks [5.3].** A block ends at every call (`Ucup`, `Uicuf`, `Ucia`),
jump and label (`uoptmain.c` about 108-122), and in straight-line code after
20 variable references (`varreflimit = 20`, `uoptinit.c:720`;
`uoptinput.c:181`). Experiments refined what counts: variable loads only, not
stores, not a load forwarded from an assignment earlier in the block, not
loads through a propagated pointer local, not aggregate copies. Interference
and live ranges work at block granularity.

**Frequency [5.3].** `node->frequency = power_10(loopdepth - 1)`
(`uoptloop.c:339`): 1 outside loops, 10 inside one, 100 inside two. The
listing's `loopdepth` is 1 outside any loop.

## Candidates

`makelivranges` and `formlivbb` (`uoptreg1.c:37-148`, `1498-1982`) create a
live range for **[7.1 source; the kinds were all seen in 5.3 listings]**:

1. every variable load or store in a block, unless the variable is `veqv`
   (overlapping accesses of different size or class, or address taken), is in
   the block's `indiracc` set, or is 64-bit under `-mips2`
   (`uoptreg1.c:1553-1556`);
2. expressions with more than one use, and those code motion inserted or kept
   in a region (`uoptreg1.c:413`, `480`, `666`);
3. integer constants that do not fit the instruction's immediate form
   (`constinreg`, `uoptutil.c:1688-1721`): never zero, always outside
   `-0x8000..0xFFFF`, depending on the operator otherwise; float and double
   constants always;
4. address constants (`&global`, the address of an aggregate local)
   (`ldainreg`, `uoptutil.c:1726`);
5. strength-reduction temporaries (`uoptreg1.c:709-750`);
6. outgoing call arguments, which also carry a register hint.

A parameter in the first four argument words gets a precoloured entry unit:
`a0 + offset/4`, or `f12`/`f14` (`uoptreg1.c:46-71`, `1567-1588`;
`uoptreg2.c:520-555`).

## Priority

`compute_save` (`uoptreg2.c:1400-1435`) **[5.3]**:

```text
netsave(unit) = (loads + stores) * freq(block)
              - freq   if the unit needs an entry reload and the block is the
                       first of a loop or the reload cannot be moved
              - freq   if the range has stores, the value is live out, the
                       unit needs a save, and (it stores, or needs no reload)
n = units + blocks the range passes through
if n > 2: n = ((n - 2) >> 2) + 2
adjsave = sum(netsave) / n          (doubled for a double)  [7.1 source]
adjsave <= 0: never coloured
```

A shared expression's defining occurrence counts as one store and one load
(`uoptreg1.c:679-685`).

After the best register is chosen the range is coloured only if
`adjsave * n` exceeds that register's cost (`uoptreg2.c:2144`, `2308`);
otherwise it is split or left in memory.

- Caller-saved cost: `cupcosts(range, register, true)`
  (`uoptreg2.c:1809-1915`), one `freq` per reload after a call and per save
  before a call that the range spans **[5.3]**.
- Callee-saved cost: nothing for a register the function already uses, else
  `firstUseCost = clamp(blocks * 0.25, 4, 60)` (`uoptreg2.c:1977-1984`,
  `2126-2130`). The slope is **[5.3]** (`func_15145740`, `func_1508907C`,
  `func_150428D4`); the bounds are **[7.1 source]**.
- Hint penalty: `freq / 10` per unit whose hint differs from the register
  (`uoptreg2.c:1878-1880`) **[7.1 source]**.
- Exclusions (`uoptreg2.c:1853-1866`): a unit hinted to a register other than
  `v0` rules out `v0`, `v1`, `f0`, `f2` and `ra`. Outside `-O3` every register
  not in {`v0`, `v1`, `a0`-`a3`, `ra`, `f0`, `f2`, `f12`, `f14`} is costed as
  `v1` (`uoptreg2.c:2091-2097`), which also rules out `t0`-`t5`, `f16` and
  `f18` for a hinted range **[5.3: `func_150D01A0`, `func_1506BF5C`]**.

## Colouring order

`globalcolor` (`uoptreg2.c:1948-2393`):

1. Integer registers first, then float.
2. In a function that makes calls every range is "constrained"
   (`isconstrained`, `uoptreg2.c:1326-1332`) and ranges are coloured in strict
   priority order: each round scans all candidates by ascending bit position
   and keeps the maximum with a strict `>` (`2045-2079`), so ties go to the
   lowest bit position **[5.3]**.
3. In a leaf function a range that interferes with fewer ranges than the class
   has registers is "unconstrained" and is coloured after the constrained
   ones in ascending bit position, not by priority (`2241-2393`) **[5.3]**.
4. Bit position is the creation order of the expression (`newbit`,
   `uoptutil.c:955`), block by block in source order (`uoptmain.c:185`). A
   store's target is looked up before its right-hand side
   (`uoptitab.c:1263-1268`), operands before their operator
   (`uoptitab.c:1007`), and each variable takes two consecutive bits.
   Constants and addresses that need a register get theirs later, in
   `makelivranges` (`uoptreg1.c:328-347`); the remainder of a split gets a new
   high one; expressions created by copy propagation come after all original
   ones **[5.3]**.

## Register choice

Every register that is not forbidden is costed in index order and the first
with the strictly lowest cost is kept (`uoptreg2.c:2094-2141`, `2262-2306`).
`forbidden` holds the registers of interfering ranges and those used in any
block of the range (`regsused`: precoloured parameters, outgoing arguments,
the return value). With no call spanned and no hint every caller-saved
register costs nothing, so the result is `v0`, then `v1`, then a free
argument register, then `t0`. Callee-saved registers are taken lowest-first
in colouring order. `-O3` only: among equal costs it prefers a register
already taken (`2162-2174`).

## Splitting

`needsplit`, `split`, `addadjacents` (`uoptreg2.c:1098-1155`, `1513-1804`)
**[7.1 source; split thresholds 5.3 in `func_151A6350`, `func_151D15D0`,
`func_1505C1E4`]**. A range is split when its best register costs at least its
saving, or when colouring a neighbour leaves it no register. The split starts
at a unit whose first occurrence is a definition in a block with a free
register, grows through successor blocks of the range, and stops at blocks
that end in a call. The grown piece keeps the bit position; the remainder is
queued again with a new one. `func_151B7328` needs a piece that crosses a
call-ending block, which this description does not allow: unexplained.

## Code-generator temporaries

`reg_mgr.p` **[ugen source; 5.3 in `func_1511F990`, `func_150FB8C0`,
`func_15116058`, `func_15120158`]**. The free list is a queue built at
procedure entry (`init_regs`, `reg_mgr.p:126-223`; `eval.p:2736-2738`) in the
order `t6`, `t7`, `t8`, `t9`, `t0`-`t5`. `get_free_reg` takes the head
(`reg_mgr.p:698`); `free_reg` appends to the tail when the use count reaches
zero (`795-803`). Registers `uopt` assigned are removed without reordering the
rest (`eval.p:2228-2251`). The queue is not reset at statements or blocks.
Floats: `f4`, `f6`, `f8`, `f10`, then `f16`, `f18` (`reg_mgr.p:165-175`). When
the queue is empty the oldest used register is spilled.

When the function needs a temporary area, `Uend` generates the whole function
again without rebuilding the queue, so the second pass starts where the first
ended **[5.3]**.

Temporaries that leave no instruction **[5.3]**: an operation into a temporary
followed by a move that the assembler folds; a store followed by a reload of
the same address that is forwarded; a redundant mask before a byte store.

## Spill temporaries

`spilltemps` (`uoptreg2.c` about 860-1000) **[5.3: `func_151B65D4`,
`func_15095D34`, `func_15134E48`, `func_150C56A4`]**. Every expression in a
code-motion region (the listing's `coloreditems`) gets a stack temporary
before colouring, in ascending bit position: the first existing temporary of
the same size that no lower-bit item sharing a block holds, else a new one
below the previous ones. The first lies directly below the named homes.
Coloured items keep their temporary.

## State between functions

**[7.1 source]** `procinit` and `procinit_regs` clear the expression tables,
bit positions, temporary displacement and register bounds per procedure, and
`ugen` rebuilds its queues at every entry. No `-O2` state lets one function's
source change another's register allocation. Cross-function effects seen in
practice have come from shared declarations (a struct copy into a shared type
changed `func_151D1C98` when `func_151D15D0` was edited) and literal pools.

## Experiments

Round-37 gave about 60 register-only near-misses to agents briefed with this
model and the measurement tool. One line per function: what was predicted and observed.
"Matched" means the function was converted and verified in that round.

| Function | Rule tested | Result |
|---|---|---|
| `func_15132B80` | priority counts | swap predicted at +6 references, not +5; observed |
| `func_150B7220` | tie-break | exact tie 6/3, first appearance decides; observed |
| `func_15003570`, `func_15002248`, `func_151BB0E0`, `func_15058898` | priority counts, loop weight | confirmed |
| `func_15187A98`, `func_151AD92C` | tie-break | confirmed (15 against 15 in the second) |
| `func_15189118` | 20-load cutoff, priority | one extra in-loop block flips the order; matched |
| `func_151CD7BC`, `func_150D3FD4`, `func_1512DD50` | 20-load cutoff | matched |
| `func_15156190` | 20-load cutoff | 6 of 6 predictions; candidate later cut in review |
| `func_150039E0`, `func_1515D914` | block count | exact thresholds; parked |
| `func_150A2E4C`, `func_151412BC`, `func_1510D8C0` | leaf bit order | confirmed |
| `func_1508907C` | unconstrained threshold, first-use cost | matched |
| `func_15145740`, `func_150428D4` | first-use cost | flips at blocks/4 exactly |
| `func_150D01A0`, `func_150D0534`, `func_1506BF5C` | argument hints | matched |
| `func_1505E650`, `func_1505A9AC` | block interference | confirmed (a priority count in the second was contradicted once) |
| `func_150768DC`, `func_15035808` | span length | matched (first) |
| `func_151A6350`, `func_151D15D0`, `func_1505C1E4` | split threshold | confirmed |
| `func_1511F990`, `func_15116058`, `func_15120158` | temporary queue | matched (first) |
| `func_150FB8C0` | second pass | queue simulation, 1 mismatch in 682 instructions |
| `func_15167C58`, `func_1516AA70` | invisible temporaries | catalogue of 394 |
| `func_151B65D4`, `func_15095D34` | spill slots | offsets predicted exactly |
| `func_15134E48`, `func_150C56A4` | late bits from copy propagation | matched |
| `func_15070300`, `func_151ACBD4` | copy propagation | confirmed |
| `func_15040A78`, `func_15114A1C` | constant ranges | confirmed (4.6 against 4.5 in the first) |
| `func_1518D6E0`, `func_151A37C0` | assembler barriers | matched (first) |
| `func_151B7328`, `func_150238D8`, `func_15101378`, `func_1511A410`, `func_1516C934`, `func_151BA084`, `func_1508CAD8`, `func_15168118`, `func_1503CB98`, `func_15093B58` | various | inconclusive: the residual was not a colouring decision, or the reference needs a range the candidate does not have |

No experiment contradicted a rule outright.

## Tools

`./conker probe <id> <variant.c> --regalloc` is the supported measurement; its
columns are described in the
[workflow](decompilation-workflow.md#fast-probing). It compiles the variant
three more times with `-Wo,-zdbug:<level>,-l,<file>`:

| Level | Listing | Used for |
|---|---|---|
| 5 | every live range after colouring: bit, register, `adjsave`, forbidden registers, interference, per-block loads, stores, hint and reload/save flags; then every block with its loop depth and register contents | the table and per-block lines |
| 6 | colouring decisions in order: `assigned (constrained|unconstrained)`, `not colored`, `split out` | the `order` column and notes |
| 4 | code-motion regions per block and `coloreditems` | predicted spill temporaries |

The listings are kept in `build/us/probe/<symbol>/regalloc/`. Each also holds
the expression table (`index bit kind op l r`): `isvar M <block> <offset>` is a
local at that frame-top offset, `P` a parameter, `R` a register such as the
return value, and `isop` an operation on other rows. Bits above the table's
last row belong to constants, addresses and expressions created later.

All three levels print real numbers, which the toolchain image's recompiled
`uopt` cannot do; see the workflow for how the diagnostic copy is built and
why it is confined to this report.

Round-37 also used scratch tools that are not part of the project: a
simulation of the temporary queue over `--asm` output, a bijection check
between reference and candidate temporaries, and edits of the binary
assembler input to test where a block marker changes the assembler's
schedule. Their findings are the rules above.

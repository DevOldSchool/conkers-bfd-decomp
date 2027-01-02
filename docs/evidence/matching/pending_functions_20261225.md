# Pending functions, second pass (2026-12-25)

A record of the attempts on the 44 functions left `MATCH-PENDING` by the
[ruling of 2026-12-25](../../code-rules.md#ruling-of-2026-12-25). Every function
matches the ROM; the question is whether C without the marked trick gives the same
bytes. None passed. Seven have new ROM evidence, and the
[ruling of 2026-12-26](../../code-rules.md#ruling-of-2026-12-26) accepted three of
them, which left 41 pending. The [ruling of 2026-12-28](../../code-rules.md#ruling-of-2026-12-28)
later accepted `func_15168118`, `func_15099C14` and `func_151AECA0`.

## Method

- Each trick was removed and the plain body compiled alone, then changed step by step:
  types, casts, local order and scope, statement order, inlined or named values, loop
  forms, `switch` or `if`, and a dead initialiser on one or two locals.
- The single-function compile was checked against the whole-unit compile. They agree
  for every function here except `func_1519FE6C`.
- Each function was compared with its counterpart in the debug build, which is
  evidence only ([beta evidence](../../beta-evidence.md)).
- Scores are for the best form without a trick; 0 is a match.

## New ROM evidence

| Function | Ruling of 2026-12-26 | New evidence |
|---|---|---|
| `func_1506E46C` | Accepted | Reuse of `id`. With `chance` rolled first and masked with 0xFF, this source gives the debug function's exact code (0x1506E334), apart from linked addresses and one member offset (0x284, 0x288 in retail). A separate `entry` was tried in all 24 local orders and never does (best 23 differing instructions); in the debug build's home order it grows the stack frame from 48 to 56 bytes. |
| `func_1516D738` | Accepted | The empty test is now a dead image lookup, which `func_151720C4` runs before it draws, to compare the image with the last one drawn. |
| `func_15167C58` | Accepted | The empty test is now the image lookup that `func_15168118` runs before the same call. |
| `func_15168118` | Pending: the index is a guess | One dead copy of its own image lookup replaces three guessed tests. The index 0 in the copy is a guess. |
| `func_15122440` | Pending then, [accepted 2027-01-01](pending_functions_20270101.md#swim-camera-yaw-in-func_15122440) | The ECTS build has a real test where the source needs `if (1)` (0x151141D8): halfword 0x290, `*arg0->field36C & 0x10` or `arg0->owner->unk102`, around the same three statements in the same order. |
| `func_150379DC` | Pending then, [accepted 2027-01-02](pending_functions_20270101.md#effect-selection-in-func_150379dc) | The ROM sets `state` to 3 (0x15037FD8), superseding any earlier selection. An empty arm explains the branch at 0x15038074. [The exact comparison is inferred.](pending_functions_20270101.md#effect-selection-in-func_150379dc) |
| `func_150A7CB0` | Pending | Probably assembly. It stores `$a1` to `$a3` raw although its callers pass floats, and 384 plain C forms, with `-O1` and `-O2` and without `-g3`, do not give its last three instructions. |

## No natural form found

| Function | Best | What was tried and what is left |
|---|---:|---|
| `func_1500707C` | 20 | 936 forms; 20 needs a value nothing reads, 70 otherwise |
| `func_1502C408` | 197 | 2,900 forms with an image lookup; 197 needs a type the ROM's `lh` contradicts |
| `func_15040A78` | 151 | An invented dead load in the matrix case matches, but nothing in the ROM or the debug build shows one |
| `func_1504BE2C` | 297 | 160 forms of a heading sum from the leftover `func_150AD78C` result. The [disabled swing](pending_functions_20270101.md#heading-update-in-func_1504be2c) was accepted on 2027-01-02. |
| `func_1504CB98` | 1331 | The function is too large for a wide search |
| `func_1505C7D8` | 10 | 2,800 forms. Separate locals can take the place of the unexplained frame homes, but only `dist` gets `$fs3`; every other variable gets a scratch register |
| `func_1505F298` | 10 | 460 forms of the count and its update; one operand register is left (0x150602AC) |
| `func_15077508` | - | The debug build has the same shape and shows no live code |
| `func_1507C3E0` | - | The debug build has no live code at the trick |
| `func_1507E2B0` | 86 | 3,000 forms of the timer test; a second constant 1 before the test is left (0x1507E340) |
| `func_150918EC` | 84 | 700 forms with dead initialisers change nothing |
| `func_15099C14` | 55 | 900 forms. A separate `range` explains the unused home under `best`, but takes `$v0` where the ROM has `$v1` |
| `func_1509D180` | 60 | The other callers of `func_15083E90` test its result, which is weak support for the deleted test |
| `func_150C73E0` | 54 | 2,700 forms; naming the shared 0.25 in both arms helps, float registers in the second arm are left |
| `func_150ED748` | - | Seven tricks in one function; the `snap` test has no trace in the ROM or the debug build |
| `func_1510D0EC` | 35 | 80 forms |
| `func_1510D404` | 646 | |
| `func_1510E950` | 471 | |
| `func_15110CFC` | 2977 | |
| `func_15114A1C` | 245 | 2,400 forms with a dead counter |
| `func_1511B51C` | 261 | |
| `func_15120158` | 231 | The debug build has a second operand here (0x151268AC), but joined with `\|\|` |
| `func_15135480` | 10 | 3,500 forms; one operand order is left (0x15135524) |
| `func_15145740` | 315 | |
| `func_15154D80` | 40 | 456 forms with an image lookup |
| `func_1515D914` | 96 | |
| `func_1516C934` | 588 | |
| `func_151700D8` | 548 | [Empty edge test accepted 2027-01-02](pending_functions_20270101.md#edge-index-in-func_151700d8) |
| `func_151733D8` | 60 | 26 layouts. Plain `return arg0;` matches without `-g3`, but the function sits inside a `-g3` unit and its end is not 16-byte aligned |
| `func_1518BD60` | 143 | |
| `func_1519FE6C` | - | The debug build differs here. At the time only `func_1519D9F4` supported the note. See the [2027-01-01 ruling](pending_functions_20270101.md#texture-wrap-in-func_1519fe6c). |
| `func_151A1010` | 1138 | 2,400 forms. Plain expressions as arguments are the best form; the ROM narrows four `s32` values to `s16` |
| `func_151AECA0` | 1890 | The unused stack equals two records of `func_151B03B8`, which leaves the 20 empty tests unexplained |
| `func_151B7328` | 15 | One reload register is left (0x151B73FC) |
| `func_151BB0E0` | 144 | |
| `func_151E3344` | 599 | 550 forms with separate locals; the ROM ranks the shared `cursor` above `index`, separate ones flip that |
| `func_8000A420` | 78 | |

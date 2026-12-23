# Maintained assembly source for main's original-assembly units

Evidence kind: `structural_analysis`. The 24 US main functions recorded as
`original_asm` are hand-written assembly; see the
[audit](../original_asm_audit.md). This note records how their units get
maintained source, following the debugger's
[`tlb.s`](../../debugger/us_debugger_tlb.md). The routines stay
`original_asm`. They are not matched C and enter no C count.

## Units

One source file per original object, as the audit's object rule shows them.

| Unit | ROM range | Bytes | Source | State |
| --- | --- | ---: | --- | --- |
| `init_8120` | `0x8120:0x8180` | 96 | `src/main/init_8120.s` | maintained |
| `init_5AB0` | `0x5AB0:0x6240` | 1,936 | `src/main/init_5AB0.s` | maintained |
| `init_6240` | `0x6240:0x71D0` | 3,984 | `src/main/init_6240.s` | maintained |
| `init_71D0` | `0x71D0:0x8120` | 3,920 | `src/main/init_71D0.s` | maintained |

## Route

- **Source:** `src/main/<unit>.s` is written and commented by hand and is not
  regenerated from the ROM. It keeps the `func_` and `D_` names, gives every
  interior entry a label, and names constants with `.equ`. CP0 registers are
  named through the macros of `include/cp0.inc`, because the assembler takes
  only numbers for them.
- **Build:** an explicit Makefile rule assembles the file into the object the
  canonical map already links, `build/us/asm/us/<ROM offset>.o`. The map entry
  (`[0x8120, asm]` in `config/profiles/us.yaml`) is unchanged, so the link
  script and every address are unchanged. The build of that object no longer
  reads the extracted `asm/us/<ROM offset>.s`.
- **Scaffold:** `src/main/<unit>.c` keeps its `GLOBAL_ASM` line. It is the
  inventory and `verify-original-asm` reference, not what the image is built
  from.
- **Inventory:** unchanged. The functions stay `original_asm` and the unit
  stays `raw_asm`.

## What the report credits, and when

`scripts/objdiff_original_asm.py` handled the debugger only. It now also
accepts a main unit, under the same checks:

- every member is `original_asm` and the members cover the unit exactly;
- the map entry is the unnamed `asm` entry at the unit's start, and the next
  entry is at its end;
- each member's independent `verify-original-asm` proof is rerun and its span
  hash is unchanged;
- the maintained file is assembled afresh through `make assemble-maintained`
  and is byte-identical to the object the runtime link uses;
- that object, linked alone at its address, equals the ROM over the whole
  unit, padding included;
- the fresh main data runtime proof exists.

`scripts/objdiff_report.py` plans a main unit this way only when
`src/main/<unit>.s` exists, so the three units still extracted are reported as
before. A unit that qualifies is labelled `Original assembly`, as `tlb.s` is.
No check was loosened: the debugger path is the same code with the overlay
passed in, and a game unit is still refused.

External symbols in a main file resolve by their address-bearing names
(`D_XXXXXXXX`, `func_XXXXXXXX`) or through `config/symbols/us.txt`; any other
undefined symbol is an error. The linked bytes must still equal the ROM, so a
wrong address fails the proof.

## `init_8120`

`func_80008120` (88 bytes of instructions and 8 of padding) writes TLB entry 1
and restores EntryHi. Assembled alone, `src/main/init_8120.s` gives the 96
bytes of ROM `0x8120:0x8180`.

## Reproduction

```sh
./conker build
./conker verify-original-asm func_80008120 --check
./conker test tests.test_objdiff_original_asm tests.test_objdiff_report
./conker objdiff report
```

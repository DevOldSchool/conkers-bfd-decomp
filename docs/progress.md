# Progress reports

[Public US objdiff report](https://decomp.dev/DevOldSchool/conkers-bfd-decomp/us?category=all)

The headline code progress measure is native objdiff `matched_code_percent`
for version **us**, **all** categories. It covers the tracked main/game/debugger
CPU code, including SDK code. It does not cover data, assets, other boot code,
RSP or EU/PAL.

The README also shows **US Data**, using `matched_data_percent` from the same
published report. It covers tracked data and stored assets; see the
[data matching rules](objdiff.md#published-code-and-data-report). It includes the zero
end padding of the units' own objects, which `validation.json` also totals apart
([object padding](objdiff.md#object-padding)). Data that no known code reads is
defined and counted too, and marked so in the source
([unread data](evidence/data-layout/game_unread_data.md)).

Local and public numbers come from the same generator. The approved-main workflow
runs `./conker build --all` and `./conker objdiff report`, then uploads the
unmodified `report.json` that decomp.dev displays. Running the same command
locally produces the same report for the same inputs. The public page names its
source commit and can lag main while verification or ingestion is pending.

## Read progress

```sh
./conker progress                    # objdiff status plus inventory counts
./conker progress --inventory-only   # inventory counts only; no report needed
./conker progress render             # save build/progress/progress.md and summary.json
./conker progress check              # validate canonical inputs and renderers
```

These commands never build, fetch, install tools or read a ROM. `progress` reads
`build/us/objdiff-report/report.json` and `validation.json`. The headline is
current when the report's input fingerprint matches your checkout. The fingerprint
covers `src/`, `include/`, `config/`, `progress/`, `lib/` (including the SDK
submodule), `scripts/` and the build files, including uncommitted edits. A commit
that changes none of these keeps the report current. Otherwise the headline reads
**unavailable** and shows the last snapshot's figures, labeled as not current.
There is no fallback to inventory figures.

To refresh the headline, use your configured US ROM, the initialized SDK and the
Docker toolchain (see [setup](../CONTRIBUTING.md#setup)):

```sh
./conker objdiff report            # reuses verified asset build receipts
./conker objdiff report --fresh    # audit mode: encodes every asset again
```

Generation takes several minutes. After `./conker build --assets`, the default
mode reuses each asset part's build receipt when its input hashes, encoder hash
and output hash re-derive from the checkout, and still compares the built bytes
against the ROM; `--fresh` re-encodes everything and must yield the same
`report.json`. The command prints a short summary; the full validation document
is `build/us/objdiff-report/validation.json`. See the
[objdiff guide](objdiff.md#published-code-and-data-report) for its outputs and
validation. Reporting is diagnostic: full-span, relocation, layout and
byte-identical acceptance gates are unchanged.

## Inventory counts

The inventory section lists counts, not percentages: matched, raw, blocked and
deferred functions; verified original assembly; reviewed and completed source
units; mixed C/ASM units; unassigned functions; and registered-span byte totals.
These come from `progress/functions.json` and `progress/source_units.json` and
need no ROM or build. Registered-span byte totals are bookkeeping and can differ
slightly from objdiff's byte counts; see
[interpreting differences](objdiff.md#interpreting-differences).

## Naming counts

The same output lists the naming counts for US functions, globals and GAME
source files. These counts track descriptive names independently of byte
matching and review status. Run `python3 scripts/naming_progress.py` to see
just these counts. It reads tracked files only.

- **Functions:** every entry of `progress/functions.json`. One is named when its US
  symbol is not `func_` and an address. SDK functions count as named, because they
  have the SDK's names.
- **Globals** count distinct US data addresses in `config/symbols/us.txt` and
  `config/symbols/game-us.txt`, plus `D_` and `B_` references in `src/` and
  `include/`. One descriptive name in a symbol file names the address even if
  other files still use an address alias. Function addresses and compiler jump
  tables (`jtbl_`) are excluded. Some `D_` names point inside a larger object,
  so this total falls when objects are merged.
- **GAME files** count each US source unit under `src/game/` in
  [the source inventory](../progress/source_units.json) once, including
  subdirectories. A filename of the form `game_<hex address>.c` is unnamed.
  A unit with a maintained assembly file still counts once. Unregistered
  data files and headers are outside this count. The
  [GAME filename index](evidence/names/game_source_files.md) maps earlier
  address names to current files.

Struct members, types and locals are not counted. Percentages are rounded down.

### Which references count as US data

The following checks removed 24 addresses from the global total without
awarding any names.

- The 12 [RCP registers](evidence/names/hardware_init_and_registers_names.md#absolute-device-addresses)
  are hardware operands. The test checks each address against the SDK's
  `PHYS_TO_K1` and register definitions when the submodule is present. Other
  KSEG1 addresses can refer to RAM. Adding device names to the symbol files
  would turn instruction immediates into relocations in SDK references.
- A local numeric `.equ` with the same value as its address spelling
  supplies a constant in that assembly file. Exported names, symbolic
  expressions and references in other files still count. The eight additional
  constants are the [display-list increments](../src/game/rendering/sky_visible_points.s)
  `20000008` and `20000040`, the [uncached base and store offsets](../src/game/rendering/upright_sprite_draw.s)
  `A0000000`, `A0000010`, `A0000020` and `A0000030`, and the two cache loop
  limits. [Page writeback](../src/main/init_5AB0.s) ends at the last data cache
  line (`80000FF0`). [Fault handling](../src/main/init_71D0.s) uses
  `80004000` as the instruction cache sweep bound.
- The US compiler defines `PROFILE_US` and leaves `PROFILE_EU` undefined.
  Count active C and header lines, including macro bodies. Keep both possible
  branches for unknown conditions. In [startup](../src/main/init_1050.c)
  and [paging setup](../src/main/init_1420.c), only the other profile uses
  `8002D810`, `8002DC10`, `80031C10` and `80043ED0`. US uses
  `gIdleThreadStack`, `gMainThreadStack`, `gIdleThread` and `gGamePageTable`.

The README shows all three percentages. The **Naming badges** workflow counts again after
each push to main and puts the result on the `badges` branch, so no pull request has to
update a number. See [continuous integration](ci.md#naming-badges).

Generated files under `build/` are ignored. Commit inventory, source and evidence
changes, never rendered reports. Matching and integration transactions refresh the
local views and restore them on rollback.

## Migrating existing branches

When an older branch conflicts on `progress/summary.json` or
`progress/badge-*.json`, keep the deletion. Keep this guide over the old generated
`docs/progress.md`. Resolve inventory conflicts semantically, never with a union
merge, then run `./conker progress check`.

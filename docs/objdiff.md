# Objdiff comparison and report

Use objdiff alongside the existing registered-span asm-differ adapter:

```sh
./conker objdiff install
./conker objdiff compare func_15178750 func_15040A40 func_15001970 \
    func_1516972C func_15015F40
# Interactive terminal only:
./conker objdiff view func_15001970
```

`compare` and `view` install the official v3.8.1 CLI release automatically if
necessary. Platform release checksums are pinned in `toolchain/tools.lock.json`;
installation downloads the executable to ignored `build/host-tools/` and verifies
its checksum on every use. No Rust/Cargo or locally modified objdiff is required.
Game compilation and reference assembly still use the pinned Docker image.

The command accepts registered US work-item IDs with either active C or a
preserved deferred candidate. Deferred C is activated in a generated copy;
canonical source, match records, and integration records are not changed. A raw
GLOBAL_ASM function without a preserved candidate is rejected.

## Comparison inputs and output

Both tools use the same IDO-compiled C candidate and independent raw US
assembly reference. GLOBAL_ASM members are excluded from the focused candidate
object. Each selected ID gets its own candidate copy, including when multiple
deferred functions share a source file.

Raw assembly symbols sometimes have no ELF size, so objdiff can infer a span
that includes a neighboring function. The adapter sets only the selected
reference symbol's type and size in a temporary ELF copy, using the exact
registered span from `diff.py`. It preserves section bytes and relocations and
rejects a reference too short for the span. Candidate symbol sizes are left as
emitted by IDO. The summary checks that objdiff returned all registered
reference instructions, including instructions after a return and trailing
nops.

Results are saved under `build/us/objdiff/`:

- `comparison.json`: both scores, spans, candidate/reference hashes, deferred
  status, and separate tool invocation timings.
- `<id>/asm-differ.json` and `<id>/objdiff.json`: full machine-readable diffs.
- `<id>/inputs.json`, `reference.o`, and `candidate.o`: reproducible input metadata
  and object snapshots.
- `objdiff.json`: a GUI project containing the selected comparisons. Open the
  `build/us/objdiff/` directory in the separately installed objdiff GUI.

The GUI project is a snapshot with automatic builds disabled. Rerun `compare`
after source edits. Its targets cover selected functions while each candidate
can contain other C functions from the source unit. **Do not publish a progress
report from this project to decomp.dev**: it is not a full-project inventory or
an object-boundary reconstruction.

`CURRENT` is asm-differ's weighted difference score; objdiff reports a match
percentage. These numbers have different scales. Objdiff percentages are
diagnostics and cannot record a match. `./conker finish` remains
the authoritative full-span US match/layout gate; source-unit integration and
batch verification retain their existing rules.

## Published code and data report

```sh
./conker objdiff report            # reuses verified asset build receipts
./conker objdiff report --fresh    # audit mode: encodes every asset again
```

This builds the mapped SDK archives and active C implementations, prepares
independent splat targets for every range in `config/overlays.json`, and
invokes the pinned native `objdiff-cli report generate`. It covers tracked
main/game/debugger US CPU code and initialized data, including raw/unassigned ranges,
plus all bounded asset storage. The font, 7,760 reviewed textures and 914 reviewed
assets in model banks, 149 compact audio sequences, 52 sound-bank parts, three MP3 decoder tables, the complete character morph and event banks, reviewed frames from 453 MP3 streams, 56 sprite entries, 20 visibility codebooks, 19 visibility bitmaps, 69 actor path tables, 31 navigation graphs, bounded scene fields and volumes, 29 native-format bank-0A animation bundles, the complete 483-script bank, 82 animation-control entries and 2,258 complete ADPCM samples have reconstructed candidates. Asset storage without one stays unmatched; since 2026-12-25 there is none.
The command uses four object-preparation workers and validates cached base object hashes before
reuse. The first run requires the pinned `lib/ultralib` submodule (`git
submodule update --init lib/ultralib`).

Report preparation shares normalized ROM bytes, their checksum, and decoded game
archives across asset families within one invocation. File changes invalidate the
reference session; a subsequent report starts a fresh session. Bounded asset
families use one common check for disjoint regenerated ranges, source stability,
actual linked bytes, and equality with the independently supplied ROM.

### Rebuilt asset receipts

Each rebuilt asset family's build (`./conker build --assets`, or the per-family
build commands Make runs) writes a receipt file under ignored
`build/us/asset-receipts/<family>.json`; the font, whose packing is cheap, is
always packed afresh. For every reconstructed part it records
the SHA-256 of each editable input file the encoder read, the SHA-256 of the
encoder itself (the family's build module plus every `scripts/` module it imports,
directly or indirectly, and declared non-Python inputs such as the MP3 decoder
source), the output's SHA-256 and byte count, its ROM span and, for bounded
families, the regenerated spans inside the linked object.

By default the report does not encode a part again when it can re-derive its
receipt: the input hashes it reads now equal the recorded ones, the current encoder
hashes to the recorded fingerprint, the ROM span equals the reviewed contract and
the built output file still hashes as recorded. It then takes the built bytes as
the candidate and compares them against the independently supplied ROM exactly as
a fresh encode would, so credit still rests on bytes the report checked. Any part
without such a receipt (missing, stale, written by another encoder revision,
edited inputs, changed output) is encoded afresh. `--fresh` also bypasses the MP3
spectral span cache described below. Receipts from a build in another
checkout cannot satisfy the report: the encoder fingerprint is derived from the
checkout that runs.

`coverage.json` records per rebuilt unit `candidate_source` (`fresh_encode` or
`reused_receipt`), `payload_sha256` of the compared linked payload and, when
reused, the `receipt` (family, file, encoder module and hash, output path and hash,
repo-relative input hashes). `asset_candidates` totals the two origins per family
with their durations and names the mode. Validation refuses a reused unit whose
receipt inputs differ from the unit's hashed inputs or whose output hash differs
from the compared payload, and after objdiff runs it re-hashes those inputs, the
encoder and the built output from the checkout again. `--fresh` ignores all
receipts and re-encodes every part; it is the authoritative audit mode and must
produce an identical `report.json` for the same inputs. The report log prints one
line per asset family (units, reused receipts, fresh encodes, seconds) and a short
summary at the end; the complete validation document is written to
`build/us/objdiff-report/validation.json` instead of the log.

Before the families run, one Make call (`make asset-objects`) refreshes every
rebuilt family's link objects; the per-family requests then only check that their
objects exist. Make still decides what is stale, but the Makefile is evaluated
once rather than once per family.

The MP3 build saves encoded typed spans under ignored
`build/us/mp3-spectral/cache/`. The report can reuse them only when editable-input
hashes, the reviewed contract, codec source hashes, and cached output hashes agree.
Each stream/mode has one atomically replaced file containing JSON metadata and
raw binary payload, so source/codec revisions do not accumulate or double the
payload size through hex encoding. Failed writes remove their temporary files;
startup removes receipts and abandoned temporary files from the old format.
Missing, corrupt, or stale entries are regenerated. Whole-stream and credited-range
checks against the original ROM still run. Workers receive only their stream,
not a copy of the full ROM. The [independent bounded-DEFLATE encoder](evidence/data-layout/us_independent_deflate.md)
runs directly in Python; it needs no compiled executable or compressor cache.

Completed C units without GLOBAL_ASM use freshly built objects from the actual
build. Mixed units use generated C-only copies, leaving deferred code disabled,
so generated assembly fallbacks cannot earn source credit. Reviewed maintained
assembly units are assembled separately, require full-span/runtime proof, and
are labelled `Original assembly`. Coverage records the candidate origin. SDK
candidates come from the canonical archives.

Owned code and data references are combined into one source/SDK object unit.
The YAML, private-data configuration and reviewed linker placements own the
boundaries, payload extents and padding contracts. `config/data/us.json` records
only owners keyed by overlay, hexadecimal loaded address and input section.
Every audit and US build checks that these keys cover exactly the mapped ranges
and that owners agree with the build selectors. Unknown ranges are derived from
the build partition and have no owner entry. Changing an extent requires editing
its canonical build placement, without maintaining a second copy in this manifest.
Unassigned ranges remain separate. Reference grouping preserves section extents
and relocations; it never creates symbols or absorbs padding. Zeros after a
payload are not part of the unit; the report may count them as
[object padding](#object-padding). The final grouped
objects must also relink at their original addresses and reproduce all six
main/GAME/debugger code and data images byte for byte.

The code range is partitioned into source units, SDK objects, and unassigned
ranges, with no overlap or gaps. An isolated splat configuration enables
`make_full_disasm_for_code: true` and `asm_emit_size_directive: true` for each
overlay. Source ranges use `c` segments and SDK/unassigned ranges use `asm`.
Splat source creation is disabled and every output goes under the report's
`targets/` directory. The existing matching/reference assembly is untouched.
This follows [splat's full-disassembly
support](https://github.com/ethteck/splat/pull/448).

Targets are assembled from the complete emitted translation units, preserving
splat's function sizes, padding, labels, and relocations. Besides the existing
GNU-as syntax normalization, one correction is applied: an operand splat named
`%hi(D_<address>)` or `%lo(D_<address>)` becomes the immediate of its own original
instruction word when that address lies outside everything the US link can place
([`plain_non_address_operands`](../scripts/objdiff_targets.py)). Splat pairs any
`lui` with a later 16-bit immediate, so device registers (`D_A4600010`), exception
vectors (`D_80000004`) and arithmetic (`D_7FFFC000`, `D_80004000`) looked like
symbols, while the compiled operand is a constant. The linked ranges are the
main, GAME and debugger execution windows, libultra's absolute boot parameters,
and RDRAM from the end of main's code; main's code itself is addressed only
through its `0x10000000` window. The decision uses the ROM words and the link
map, never a candidate. It makes the comparison stricter: the report ignores
which symbol a relocation names, but compares immediates as numbers.
Mispaired operands inside the linked ranges and missing function boundaries are
corrected per ROM offset in the reviewed `config/relocs/` and `config/symbols/`
files. Registered instruction spans do not override report symbols. All targets in an overlay are linked at their original
addresses, with a size assertion for every unit. Splat's unresolved-address
definitions supply external symbols while target definitions resolve internal
references. The linked bytes must exactly reproduce the original main CPU-code
range, the loader-proven debugger code interval, and the freshly decompressed
game code. All inputs are checksum-validated. Provisional debugger collections
remain unassigned report ranges until their source boundaries are reviewed.

The main CPU range ends at `0x292F0`, 544 bytes into the RSP code. Those bytes are
two units of kind `rsp`, `rsp/rspboot.s` and the start of `rsp/asp.s`, whose candidates
come from the `librsp.a` members the canonical link uses. The reference shows RSP code
as CPU code, so `scripts/objdiff_rsp.py` writes the member's own words again with the
reference's symbol names and with each jump against the address its word encodes, and
requires the result to relink to the member's bytes. They carry the `Original assembly`
category. All other RSP code stays outside the report.

For SDK objects, unambiguous target-to-base symbol names are mapped at
identical offsets within their canonically mapped object. Units without C or
SDK bases retain their targets and stay in the denominator.

Native objdiff counts the sizes of function symbols, which can exclude padding
within the mapped text range. The generator audits symbol extents for overlaps
and checks every excluded byte against the independently linked original image.
Only zero-filled gaps are permitted. `coverage.json` records each gap's offsets
and reconciles native symbol bytes plus excluded zero bytes with the complete
mapped text size. No function is resized to include padding or improve a score.

An SDK member's text without a label is counted the same way. `parameters.o`
is 64 zero bytes of text with no symbol: the reference names only its first
word, so the report counts 4 bytes and excludes 60 as zero fill, in main and
in GAME. All 64 bytes are still linked from the archive member and compared in
the image check. Until 2026-12-24 GAME's 64 bytes were an inventory function
(`func_151EF000`, labelled with `size:0x40`) and were counted in full and
unmatched; main's were always 4. Placing the member therefore changed the code
total from 2,246,388 to 2,246,328 bytes and matched code from 2,246,000 to
2,246,008. No rule counts an SDK section by its size: doing so for every SDK
member would add the 960 zero bytes that 119 of the 174 members end with (120
of them in the two `parameters.o`, the rest 4 to 12 bytes of alignment each).

The data of a maintained assembly file of main is its own unit beside the
file's code unit, named `main/init_6240.s.data`; its candidate is the object
the link takes. A GAME unit with maintained assembly normally repeats its data
in the C scaffold, which the data comparison compiles. Where the data cannot
be written in C (`event_script_interpreter`'s tables of labels inside its routine), the unit
is listed in `GAME_ASSEMBLY_DATA` of `scripts/objdiff_data_targets.py` and its
candidate is the object the integrated link assembles from the `.s` file,
compared through a proven copy (see
[Linked GAME data image](#linked-game-data-image), tables of a maintained
assembly file).

Output is local under `build/us/objdiff-report/`:

- `report.json`: the unmodified native objdiff v2 report.
- `us_report.zip`: the same JSON packaged as `report.json`, demonstrating the
  GitHub Actions artifact contents. The protected US CI workflow uploads the
  JSON directly as `us_report`; this local command does not upload or register
  anything. See [CI and registration](ci.md#toolchain-and-reporting).
- `objdiff.json`: the generated code, initialized-data and stored-asset project.
- `data/`: independently assembled data references, C/SDK candidates and linked image proofs.
- `storage/`: target-only objects for unreconstructed asset spans, grouped by storage region.
- `owned/`: combined source/SDK targets and `verification.json`, proving the exact
  grouped report inputs reproduce all six original code and data images.
- `targets/`: isolated splat configs, original full assembly, normalized copies,
  target objects, linker scripts, linked validation images, and logs.
- `coverage.json`: range ownership, source/SDK mappings, target link proofs,
  excluded zero ranges, cache keys, object hashes, rebuilt-asset candidate origins
  and receipts, and any compiler failures.
- `validation.json`: US profile, snapshot revision/fingerprint, modified-input status,
  report hash, exact denominator checks, bounded-storage partition proof,
  asset candidate origins, timings, native measures, and existing tracker totals.
  The command prints a short summary of it; the file holds the detail.
- `self-changes.json`: the report compared with itself through objdiff's native
  parser; it must contain no changed units.

Generation checks every reported unit's code count against its audited target
symbols, reconciles the aggregate denominator and excluded zero bytes with the
mapped ranges, and verifies that project source inputs stayed stable and the
validated target objects did not change. Compilation failures remain explicit
in coverage, retain the reference in the denominator, and produce a failing
command exit status. See each unit's `build.log` for diagnostics.

Report freshness requires the asset source inputs used to produce their candidates.
Cleaning `build/` invalidates that evidence, the asset build receipts and usually
the report itself; recreate the inputs and regenerate the report after cleaning. During preparation,
completed source units run Make before the cache check so the cache hashes the
current actual build object. This adds per-unit Make overhead; it is not a promise
that every object is recompiled. Run report generation after ROM-enabled tests
and other builds finish, because they can update the same linked objects.

### Scope

The published report covers the project's **tracked US CPU-code ranges and
initialized main/GAME/debugger data images**, plus **all bounded font, flat and
indexed asset storage**. Its Data denominator is **65,120,512 bytes**:
201,632 initialized CPU-data bytes (7,824 main, 189,088 GAME and 4,720 debugger)
and 64,918,880 stored asset bytes. The asset total includes the entire flat
archive, its alignment gap, the outer bank index, all 30 bank ranges (including
inner indices and gaps), and font storage. See the
[storage accounting evidence](evidence/data-layout/us_asset_storage_accounting.md).

The rebuilt font, reviewed textures, models, animations and audio retain their
independent comparison and completion gates. All remaining bounded asset bytes
have independent ROM targets **without candidates or completion credit**. In
particular, identifying a model bank or repacking original encoded MP3 streams
does not automatically establish reconstruction credit. Newly reconstructed
ranges replace their own unmatched storage spans, keeping the denominator fixed.

Every physical asset byte is counted once. Loaded CPU data and code are measured
in decoded bytes; their compressed GAME archive backing is not counted again.
BSS, unassigned ROM regions before the font/flat archives and after the final
bank, boot code outside tracked ranges, RSP and EU/PAL remain excluded. The sum
of Code and Data is therefore not a partition of the physical ROM size.

All asset storage contributes to the single Data category in the public report.
Storage families remain recorded in the coverage evidence, including their
metadata and gaps, without separate dropdown categories. Bank-family labels are
optional evidence metadata; unlabelled banks are recorded as `unclassified`.
Textures embedded in models do not add another stored allocation.

Data references are assembled independently with original code as disassembly
context, and each complete linked data image must reproduce the checked ROM.
Candidates use active C with GLOBAL_ASM removed and deferred code disabled, or
mapped SDK objects. Reviewed payload extents distinguish compiler padding from
neighboring ROM data. Candidate sections and relocations are preserved. Split
rodata of a unit that still holds assembly is compared through the unit's
C-only candidate once the [linked GAME data image](#linked-game-data-image)
proves its partition.

The native report provides `total_data`, `matched_data` and
`matched_data_percent` to decomp.dev's blue **Data** bar. The site shows
`complete_data` as “fully linked” and matching beyond that as “perfect match”;
see its [rendering implementation](https://github.com/encounter/decomp.dev/blob/main/crates/web/src/handlers/common.rs).
Data placement alone grants no fully linked completion. A grouped unit is complete
only when its code and every owned data range qualify through the actual build
inputs and independent ROM checks. ROM-identical, relocation-free main SDK data
linked through canonical archive placements is eligible, and so is main data
linked from its owner's own object. Debugger source data
requires candidate/linked-object equivalence and a full runtime-image ROM proof.
GAME placements qualify through the [linked GAME data image](#linked-game-data-image).

### Object padding

IDO pads every object's `.data` and `.rodata` to 16 bytes. When the ROM holds
zeros from the end of a unit's placed data to the end of that section, the
unit's rebuilt object produces exactly those bytes, so the report counts them as
matched. They are proved from the object and the ROM at every report run
([`objdiff_padding.py`](../scripts/objdiff_padding.py)); there is no list of
addresses. An open GAME range counts only if:

- it starts where a placed, ROM-verified piece of a completed C unit ends;
- the source, compiled again with the build's command, gives the linked object
  (debug information apart) after the build's split, trim and weak-definition steps;
- the compiled section holds only zeros from there to its end, fewer than 16, and
  the range is exactly that tail; the section stands on a 16-byte address, the
  next placement starts where the range ends, and the ROM bytes are zero;
- a second compile with extra words after the unit's own data fills the whole
  tail without the section growing or moving. A trailing `0.0f`, empty string or
  zero table entry belongs to a declared object and fails this test;
- no symbol, relocation, code operand or data word refers to an address in the
  range. An operand that `config/relocs` gives as a table less a bias
  (`table[index - 1]`) refers to the table, not to the bytes before it. The
  compiled function has the same relocation, or it would not match. The
  disassembly must show every word of the ROM code; if a file, symbol list or
  data image is missing or incomplete, nothing counts.

Two kinds of range fail this, because our object does not end there or a directive
writes the zeros. They have proofs of their own in
[`objdiff_padding_runs.py`](../scripts/objdiff_padding_runs.py) and count under labels of
their own (maintainer ruling of 2026-12-25):

- **Padding behind literals** (`behind_literals`): the original sources divide
  differently from ours, so our object ends elsewhere, but the last thing before the
  range is a literal or switch table. IDO writes those behind a unit's constants and
  never puts an all-zero entry among them, so what follows is more of them or zeros from the
  assembler: alignment in front of an eight-byte entry, or end padding. One more
  constant in the source shows where this pool starts. The zeros in a row up to the
  end of the range must be fewer than 16. A piece that ends in a constant or string
  fails, because an unread zero constant could follow it.
- **Alignment in maintained assembly** (`in_maintained_assembly`): the object of a
  maintained assembly file holds the zeros because of its closing `.balign 16`. Extra
  words in front of that directive must fill the tail without the section growing.

Everything else stays open: zeros beyond the object's section, seams between pieces of
split units, and every range that fails both proofs; `padding_unproved` in
`coverage.json` says why. Ranges after SDK members are measured there as
`padding_uncounted` but not counted.

Ranges after data-only files need the same proof. Because the original object is
unknown they count under a label of their own, **Padding after data-only files**
(maintainer ruling of 2026-12-24), with their own total,
`object_padding.after_data_only_files`.

Each counted range keeps its unit `game/data/<ADDRESS>`, in the category
**Object padding**. It is matched, never fully linked. The summary prints
"matched X, of which object padding A, padding after data-only files B, padding
behind literals C and alignment in maintained assembly D (without all four Z)", and `validation.json`
holds `object_padding` with the refusal reasons and
`matched_data_without_padding`, the figure to compare with reports made before
this rule. The placements, the linked image and total data are unchanged. That
the original objects had the same padding rests on the same compiler having
produced them: the ROM cannot tell end padding from alignment before the next object.
The extra-words test sees what our source declares: an original array with one more
`0.0f` than ours, which nothing refers to, compiles to the same section and counts.

### Linked GAME data image

The integrated game build writes `build/game-integrated/us/game.data.bin`
beside `game.code.bin` as link output. A second link of the same integrated
objects ([`game_data_link.py`](../scripts/game_data_link.py)) turns every
reviewed INFO placement in `config/game/us-rodata.ld` and
`config/game/us-sdk.ld` inside the GAME data image into an allocated section
at its address: bytes the linker takes from the actual C object or SDK archive
member, with relocations resolved against the integrated game code. Each range
no placement owns yet becomes a gap section of bytes preserved from the
checksum-validated ROM, as `GLOBAL_ASM` still supplies unmatched code, and
`objcopy` writes the sections in address order.
[`link_game_data.py`](../scripts/link_game_data.py) then verifies the image:
the build fails unless every placement sits at its reviewed address with its
reviewed extent, its compiler padding is zero, the sections tile the image and
the whole image equals the decoded ROM GAME data. Placements inside the image
must be INFO in the code link (NOLOAD keeps no bytes) and may not overlap or
run into each other. `game.data.json` records each range as `linked`,
`padding` or `preserved`, with the link input and its hash and the hashes of
the data-link ELF and
image. The ROM itself still ships the preserved compressed streams, for code and
data alike: the bounded DEFLATE encoder does not reproduce the original game
streams.

A GAME data range is complete when its owner is a source under
`src/game/` without `GLOBAL_ASM` or a canonical SDK archive member, the
manifest is current, the range is `linked` with the expected bytes and selector,
and the report's candidate is that same linked input. Completed sources use the
integrated object as their data candidate, as completed code does, so reviewed
rodata splits need no separate C-only partition. Mixed and raw sources keep
their existing candidates and remain incomplete.

Stock objdiff gives IDO's anonymous literals, switch tables and function-scope
statics no credit: it bounds a data comparison by the last named symbol and
compares a relocated word by its target's name. For GAME source owners,
generation therefore compares a copy of the candidate object
(`owned/<key>/base.o`, built by
[`objdiff_game_candidate.py`](../scripts/objdiff_game_candidate.py)), as it
does for the debugger:

- A completed source is copied from its integrated object, with one linked
  piece per placed section.
- A source that still holds `GLOBAL_ASM` is copied from its C-only candidate,
  when every one of its data ranges is a `linked` range of the GAME data image
  that came from that source's integrated object. Its `.rodata` is unsplit and
  its `.text` lacks the assembly functions, so each reviewed placement is one
  piece of the candidate section and each registered function one piece of
  `.text`. The proof below is the C-only partition proof that split rodata
  needed: the candidate's bytes at those pieces equal the linked image.
  Completion is not changed; such a unit stays incomplete.

The copy names each unnamed object in `.rodata` and `.data`. An object starts
at the start of a reviewed placement or where one of the candidate's own
relocations points. Its symbol reaches the next addressed or source-named
object, or the end of the reviewed piece, which is the convention the
independent reference disassembly uses; the loading instruction gives the least
it must hold (`lwc1` four bytes, `ldc1` eight at an 8-byte-aligned linked
address, a word load that feeds the following `jr` a run of relocated code
pointers). Names are the linked addresses of the reviewed placements
(`D_<address>`, `jtbl_<address>`); the `__game_rodata_*_base` symbols of a
[reviewed split](../scripts/split_game_rodata.py) select their own sections.
When the unit still declares `extern` for an address its own section now holds,
the copy defines that existing symbol instead of adding a second one. A
source-named symbol whose slot ends in zero alignment padding (`u8 flag = 9;`)
gets the same reach, so the padding bytes take part in the comparison. Each
table entry's REL addend moves into a `.L<address>` destination label, the
spelling the independent reference uses after its generated `_game_data` suffix
is dropped. No reference object, splat output or ROM byte is read. An
independent verifier re-derives every permitted change, requires all other
bytes, symbols and relocations to be unchanged, and requires every linked
piece of the copy, resolved at its linked address, to equal the linked GAME
data image that `link_game_data.py` verified against the ROM. The linker input
is never rewritten. An owner the discovery cannot describe keeps its actual
base and earns no native credit; `validation.json` lists each proof under
`comparison_copies` and each refusal under `comparison_copy_errors`.

Linked GAME SDK members without a reviewed literal copy (`cosf.o`, `sinf.o`,
`rotate.o`, `expf.o`, `logf.o`, `random.o`) get the same copy of their archive
object, checked against the linked image in the same way.

A symbol whose size `config/symbols/us.txt` declares is the exception to that
reach, for completed main sources: the reference gives it exactly the declared
size and keeps the zero padding after it as anonymous bytes, so the copy
leaves the size the object states. (`D_8002B9F4`, the last object of
`init_B1B0`'s `.data`, is 16 bytes in object and reference; stretched over the
12 bytes of section padding it was 28 and the section scored 99.82%.) If
object and declaration disagree, the copy does not adjust the size and the
comparison shows the difference. Of the 13 main units with data only
`init_B1B0` has declared symbols, and only its copy changes; four others
(`init_1050`, `init_34E0`, `init_49E0`, `init_8F90`) keep the padded reach they
need. GAME and debugger copies take no symbol size from a declaration and are
unchanged in that respect; GAME copies use the declared sizes of
`config/symbols/game-us.txt` only for the spelling of pointers into another
object, described below.

Four main SDK members get the same copy for another reason: the SDK source
defines some of their data `static`, so the archive member has no symbol for
it, while the reference names every object, and objdiff then matched none of
the section although the bytes were equal. `canonical_main_sdk_candidates`
names those objects on a copy of the archive member, from the member's own
instructions and pointer words, for the listed members only: `sinf.o` (five
constants, 80 bytes), `xlitob.o` (two digit strings, 48), `n_drvrNew.o`
(`NULL_PARAMS`, 48) and `vi.o` (the two halves of `vi[2]`, 112). Names that
the SDK literal step gave keep their sizes. The copy is checked against the
ROM at its placement, so another value in an object or in a pointer word
fails. `vi.o`'s two pointer words are spelled `.data + offset` in the member;
they match the reference only with the respelling of section-relative
pointer words that `claude/game-data-files` adds to the same copy code.

Completed main sources (`src/main/`) get the same copy of their actual
build object for their switch tables and statics. Their reviewed ranges lie in
the main image, which is the ROM itself, so that copy must reproduce the
checksum-validated ROM bytes.

Main data that the canonical map links from its owner's own object (see
[private data](main-private-data.md#units-linked-from-their-own-sections)) is
complete under the general rule: the bytes of the image come from the build
input, and the build's comparison of the whole ROM proves them. The report
runs that build, then requires the range to be in the proven image with the
audited bytes and the owner's object to hold a section of that name and
extent. It records the image as linked input and the digest of the object's
section; the object file's own hash is not stable, because IDO writes the time
of the compile into `.mdebug` and three main objects are recompiled on every
build. Main data that still
has ROM backing (an INFO copy, or an extracted data object) stays incomplete.

Main SDK data with pointer words is complete on the same evidence, since
2026-12-24: the canonical map places the archive member's section, the build's
whole-ROM comparison proves the image, and the range must hold the audited
bytes in that image. Before, only relocation-free SDK sections qualified,
because a section with pointers cannot be compared from the member alone.
The archive member must hold a section of that name and extent. This concerns
eight members (`xprintf`, `n_csplayer`, `n_sndplayer`, `n_reverb`, `n_env`,
`timerintr`, `vi`, `thread`). Equal bytes alone do not name a member (see the
withdrawn `syncputchars` placement); what identifies these eight is that the
member's own placed text reads the data, for eleven of their twelve ranges.
The twelfth, `thread.o`'s `.data`, is not read by its own text: other linked
SDK members refer to `__osRunQueue`, `__osRunningThread` and its other symbols
by name, the link has no other definition of them, and its two words at
`0x2BDF8` point to the section itself. The link map shows each of the twelve
ranges supplied by its member alone.

The [sequence table in main](evidence/data-layout/main_unit_data.md#init_b1b0-sequence-table)
has 16 callback words recorded by runtime address in
`config/relocs/main-data-us.txt`. For these `D_<address>` operands the
reference uses the function name at the exact runtime address in
`config/symbols/us.txt` when present. A renamed target must agree with the
original word. Code references keep their linker addresses.

Two corrections apply to the independent GAME data reference before it is
assembled. The original word determines which correction applies
([`objdiff_data_targets.py`](../scripts/objdiff_data_targets.py)). A row splat
wrote as a symbol stays a plain word when its ROM value lies outside every
linked address range (RDRAM through KSEG0, the main, GAME and debugger code):
splat names any word that equals some known symbol, such as `D_88C` for a
sprite id or `D_A0000000` for three colour bytes. A plain word whose value
lies in the GAME data image or the BSS after it (up to `0x80200000`) is
spelled with the reviewed data name at that exact address in
[`config/symbols/game-us.txt`](../config/symbols/game-us.txt), or
`D_<address>` if there is none. Splat can leave such a pointer numeric
even when the map names it. For example, the draw-list pointer at
`0x80089244` names `gPlacedObjectDrawListView1` at `0x800DBED4`.
Using the address label after a rename costs the whole section its native
match because objdiff compares relocation names. The reference uses no
candidate names and its linked image must still equal the ROM.

A third correction is reviewed word by word, because no ROM value decides it:
a word that holds the value of an address without being one, such as a byte
`0x15` and three padding bytes, which reads as the first GAME function.
[`config/relocs/game-data-us.txt`](../config/relocs/game-data-us.txt) lists
each such word with its buffer offset, address, value and the name the
reference would give it; the source type and the reader that prove it are in the comment above the
entry. The reference writes a listed row as its number. Generation stops when
the list is missing, when a listed word is not at that address or does not
hold that value, when its row would not be given that name, and when the unit's
linked object relocates the word: a pointer in the source is a pointer,
whatever the list says. Splat does not read the list.

The same reference takes the size of a data object from
[`config/symbols/game-us.txt`](../config/symbols/game-us.txt) where the
disassembly alone reads it differently: an odd-sized array that it would pad
up to the next symbol, an array that pointers or code enter past its start,
a word that code also reads in part, and the last object of a data-only file,
which it would extend over the padding of the file's section. A size is
declared only where the
definition in the source gives it; padding after an array stays alignment.

A data-only GAME source is compared as it is, except where one of its sections
holds nothing but string literals: its comparison copy names them through the
source's own pointer table.

In the comparison copy of a completed GAME source, a data word that points at
an object the source leaves without a name (a string literal in a table) is
spelled as the object discovered at that address, as a pointer past the start
of a named object already was. The verifier requires the same destination and
compares the copy with the linked image.

A data word that points into another object, `&D_800A74D8[1]`, is a relocation
against the extern with the element offset as its in-place addend. The
reference has two spellings for it, and the copy follows the same rule from
the same file. Where `config/symbols/game-us.txt` declares the extern with a
size that contains the destination, splat writes `D_800A74D8 + 0x50`, and the
copy leaves the word as the object has it. Everywhere else the reference has a
plain word that is spelled `D_<value>`, and the copy respells the word as
`D_<address + offset>` with a zero addend, as before. A destination at or past
the end of the declared size is respelled, and so is one that another declared
symbol starts at or before. `canonical_game_candidates` reads the declarations
and passes them to the copy; the copy code reads no file. The verifier checks
both spellings against the linked image: a kept word must hold the declared
address plus its addend, a respelled word the address in its new name, so a
word that points elsewhere than the ROM does fails either way and the unit
keeps its raw candidate. Every other word against another object's symbol (a
`D_<address>` with a zero addend, a `func_<address>` in a compiled object, an
extern with any other name) is not checked that way: the verifier takes the
image's own word for it and so proves nothing about where it points. That is
safe only because the copy leaves such a word exactly as the object has it, so
the comparison with the reference itself shows a wrong symbol or addend.
(`character_fire`'s `D_8008D630` holds 19 pointers into
the 0x5F0-byte `D_800A74D8`; respelled, 18 of them named `D_800A7528` and so
on where the reference has `D_800A74D8 + 0x50`, and the unit's `.data` scored
35%.) Main copies do not pass these declarations and respell as before.

Tables of a maintained assembly file (`event_script_interpreter`: five jump tables and a
table of native functions, 284 bytes) are compared through a copy of the
assembled object as well. The assembled object and the reference describe the
same bytes with different names, so stock objdiff paired nothing and the unit
scored 9.6%:

- The file labels a table `jtbl_<address>_game`, the name the GAME code
  disassembly gives it and the file's code is compared under; the data
  reference says `jtbl_<address>`. The copy drops the suffix where the label
  is linked at exactly the address its name states
  (`linked_aliases.GAME_TABLE`, the rule the code comparison resolves such a
  name by). A label that states another address is refused.
- A data label the file names `D_<address>` keeps its name, so it must be
  linked at exactly that address too. The placed bytes are compared with the
  image position by position whatever the labels are called; without this
  rule a label four bytes from where its name says would pass the verifier.
- A label without `.size` has size 0 in the object. The copy gives it the
  extent up to the next label of the section, or the end of the placed
  payload, as the reference sizes its symbols. No byte is left out.
- `.word .Lentry` is a relocation against `.text` with the label's offset in
  place; the reference names the ROM word `func_<address>` with a zero addend
  (`named_game_code_words`). The copy spells each such entry `func_<linked
  address>`, where the linked address is the registered address of the
  routine the offset lies in plus the offset into it. An entry outside the
  unit's registered code is refused.
- For an external callback the assembly keeps `.word func_<address>`.
  When splat emits the reviewed US function name, the data target uses
  its stable inventory ID for this relocation. `game_assembly_callbacks`
  requires a single owner listed in `GAME_ASSEMBLY_DATA`, a GAME function
  with that US name, a matching `type:func` record and the exact start
  address in the original word. The normal row, span and linked-image
  checks still apply. Expressions with addends and tables compiled from
  C keep their existing spelling. The target reads no candidate object.

The candidate copy reads nothing from the reference and leaves the source
file and linker input unchanged. The linked image manifest must identify
the candidate object by path and hash for the unit's range. The verifier
re-derives every change from the assembled object and rejects any other
change. It resolves each `func_<address>` to the address in its name and
requires the placed bytes to equal the image that `link_game_data.py`
compared with the ROM. This detects a pointer to a different label even
when the routines have identical code. It covers every relocated word of the
tables, including the pointers to routines of other units, and the one plain
word. If a step fails the unit keeps the assembled object as its candidate and
`comparison_copy_errors` in `validation.json` gives the reason. Compiled
objects are not affected: these rules apply only to a layout marked
`assembled`, which `canonical_game_candidates` sets for the units of
`GAME_ASSEMBLY_DATA` alone. Completion is not changed.

The unit must be the one `prepare_candidates` and `group_units` produce for a
listed source: a GAME `external_payload` unit whose candidate is the build's
object and whose source is the listed `.c` scaffold beside the `.s` file. Each
of its data ranges must be a whole `.data` or `.rodata`, one range per
section. A data unit of a listed source that is anything else (another `kind`
or `candidate_origin`, a source that still names the `.s` file, a missing
file or candidate) gets no copy of any kind, and `comparison_copy_errors`
says which condition failed; it does not silently keep its raw candidate.
The file's routine, an original-assembly unit under the same source with no
data ranges, is not a data unit and is passed over. An assembled unit takes
this path whether or not it is marked complete; the path of completed
compiled owners never applies to it.

Completion and native matching are independent measures. Generation passes the
verified eligibility through `metadata.complete` to stock objdiff, which computes
`complete_code` and `complete_data` without changing `matched_code` or
`matched_data`; see the pinned release’s
[report implementation](https://github.com/encounter/objdiff/blob/v3.8.1/objdiff-cli/src/cmd/report.rs#L339-L342).
It does not patch the report or require native data matching to
approve independently proved completion. `completion_notes` in validation lists
complete units with lower native data matching and explains the distinction.
The legacy top-level `complete` option is rejected, and completed data must have
a candidate. Source, linked-object and reference hashes, relocation checks and
complete denominators remain mandatory. Stock objdiff also uses completion as a
fallback percentage when a section has no comparison; the verified report changes
three zero-byte SDK `.text` percentages, without changing any matched byte count
or nonempty-section comparison. Private/INFO/NOLOAD data still supplied by preserved
ROM streams remains incomplete, even when its C owner has integrated code.
A selector such as `*foo.o(.rodata)` alone does not establish that the ROM uses
that object's bytes. Source-owned INFO/NOLOAD placements retain raw ROM or
original GAME-data archive backing, which must be replaced and verified before
completion; for GAME data the linked image above is that replacement. Both debugger C units have allocated `.data` and `.rodata` placements in the
canonical profile, with actual runtime-input and whole-image verification.
Native percentages come directly from the unmodified release. Stock objdiff
bounds a data comparison by the last named symbol and compares REL words byte
for byte, so IDO's anonymous switch tables and literals would otherwise leave
the formatter's `.rodata` unmatched. For completed debugger source owners only,
generation compares a copy of the actual linker input (`owned/<key>/base.o`,
built by [`objdiff_candidate.py`](../scripts/objdiff_candidate.py)). The copy
names anonymous tables and doubles found from the candidate's own dispatch
instructions and relocations, and moves each table entry's REL addend into a
destination label. Names come from runtime-ELF anchors, never the reference or
ROM. An independent verifier re-derives every permitted change and checks all
relocation destinations; both copies must link to the runtime ELF bytes.
`validation.json` records each proof under `comparison_copies`. Objects without
anonymous references keep the actual input. Changed literals, table order, case
counts or placement still lower native matching; see the
[formatter evidence](evidence/debugger/debugger_printf_rodata.md#integrated-comparison-copy-2026-10-12).
The independent reference disassembly includes original rodata context for
switch destinations.
The maintained TLB source `src/debugger/tlb.s` supplies an assembled candidate.
Its `Original assembly` unit earns native matching and linked completion only
after full-span candidate and runtime-image verification. Native matched code
includes assembly source; the separate C-only inventory still excludes TLB.
Generated fallback assembly remains ineligible for native source credit.

The [bank-07 save layout](evidence/data-layout/us_save_field_widths.md) reconstructs
69 field widths consumed by both native save and load loops. Its range is
separate from the asset directory, and three trailing bytes remain uncredited.

The [bank-1B camera tracks](evidence/data-layout/us_camera_tracks.md) reconstruct
5,293 compressed bytes from native six-float frame deltas. The directory has
separate credit, and eleven gap bytes remain uncredited.

Known SDK data names and payload sizes come from `config/symbols/us.txt`.
Declaration-backed zero alignment padding stays anonymous in the reference,
while every byte remains in the section and ROM checks. This avoids treating
splat's generated padding labels as missing SDK variables. See the
[SDK symbol evidence](evidence/data-layout/us_sdk_data_symbols.md) for the original
metadata audit. The later [SDK literal and VI correction](evidence/data-layout/us_sdk_literal_symbols.md)
uses candidate loads to name 23 anonymous literals and a compiled ABI probe to
correct three 78-byte ELF symbol sizes to their true 80-byte extent. The explicit
owner list, whole-section ROM proof and archive identity gate each comparison
copy. Runtime archives, original candidates, bytes and relocations are unchanged.
The [SDK runtime pointer correction](evidence/data-layout/us_sdk_pointer_symbols.md)
separately compares reviewed main SDK owners. Candidate dispatches establish
222 table entries; comparison copies express their actual runtime destinations
with absolute labels. A semantic verifier and two independent whole-object links
preserve every pointer value and all other bytes, with code/data checked against
the original ROM. Reference context uses the documented main execution alias;
array lengths and 18 callback names have source and existing linker evidence.
The [sound-player follow-up](evidence/data-layout/us_sdk_sound_symbols.md) adds
two format strings proved by a retained first argument to `osSyncPrintf`, its
16-entry switch, and source-declared sound/timer/thread globals. Two explicit
main-only pointer declarations preserve references to BSS outside the analyzed
initialized-data image. Every original stored pointer value remains checked.
The [GAME decoder correction](evidence/data-layout/us_decoder_rodata_symbols.md)
adds source-declared scalar array names in `config/symbols/game-us.txt` and
derives anonymous initializer/literal sizes from the candidate's instructions.
Its comparison copy preserves all original bytes and relocations. The complete
read-only section must independently match ROM, and NOLOAD backing stays incomplete.
Native comparisons determine perfect-match credit. Fully linked data credit
rests on the linked-input and ROM proofs above, not on native matching, so a
unit's `complete_data` may exceed its `matched_data`. Stock objdiff gives IDO's
anonymous literals and jump tables no symbol credit; the comparison copies above
supply the names for completed debugger and GAME owners. `completion_notes` in validation lists
every complete unit whose native data matching is lower, so the two measures stay
separately visible and neither substitutes for the other. Units whose data is still ROM-backed need actual build integration
before they can become complete. This includes GAME data that is preserved
rather than linked in the GAME data image. All debugger initialized data is now allocated
source storage and is compared natively as described above.

A grouped unit is not fully linked while it owns data still supplied by ROM,
even when all of its code is complete. Native matched code and function
inventory records are unchanged by this completion policy.
Rebuilt font bytes contribute to Data. The font earns completion when all 95 editable
PGM glyphs and their manifest rebuild through the canonical Makefile rule into the exact original 5,440 bytes
(including 13 alignment bytes). Its candidate concatenates the `.data` payloads of the 96 actual ROM link inputs:
`build/us/assets/font/glyphs/0000.o` through `0094.o`, then `font/padding.o`.
Each input's extent and hash is checked; its independent target comes from the
checked ROM. Both aggregate binaries use the same ordinary linker wrapper.
Canonical YAML boundaries must agree. Changed glyphs remain in the denominator
but cannot retain completion when their rebuilt bytes differ. This does
not change function match records or certify original source-object boundaries.

[The 7,760 selected textures](evidence/data-layout/us_texture_reconstruction.md) are independently
rebuilt from indexed or truecolor PNGs through fresh RZIP compression.
Mipmap bundles require every declared level and a consistent shared palette.
Explicitly verified zero alignment is regenerated; opaque tails are unsupported.
Seven flat resources are exceptions, for their IDs only: five empty texture slots have no PNG, the
builder generates their one zero byte; 2647 is unidentified, the builder generates it from its size and three
non-zero bytes, and its unit is named `2645-unidentified`; and 2687 has a generated fill of 1,040 zeros
([record](evidence/data-layout/us_texture_row_pitch.md#eight-more-resources-ruling-of-2026-12-25)).
Independent texture references use four bounded workers with unchanged byte and source-hash gates.
Each candidate is the actual ROM link object, checked against a fresh encode;
each target comes from the checksum-validated ROM. Changed texture pixels,
palette, metadata or compressed output fail this exact-reconstruction pilot.
The 9,494,881 reconstructed stored bytes enter Data once; decoded bytes do not
add storage, and adjacent raw storage remains in the denominator without credit. Native matching and source/link-input verification gate completion.

[The 914 selected assets in banks 01, 02, 03, 04 and 09](evidence/data-layout/us_model_reconstruction.md)
reconstruct native headers, vertices, display commands, normal records, attachment
part/joint tables, bundle descriptors, primary surface tables, vertex-color
animation, effect command lists and emission points through fresh RZIP
compression, plus uncompressed native animation channels. The selection contains
183 native characters, 517 standalone models, 53 bundles,
20 emission-point arrays and 141 native animation containers, totaling 6,726,278
stored bytes. Their actual ROM linker inputs and independent stored-byte targets
use the same native matching and source-stability gates. Raw bank index, gaps
and unselected records remain in the Data denominator without credit.

Generation validates code and data counts per unit, aggregate data coverage,
unassigned ranges, target/base hashes, and asset source/build-input hashes.
Saved snapshots become stale when editable glyphs change. The JSON remains native objdiff
output. The existing CI upload of `build/us/objdiff-report/report.json` as
`us_report` supplies both bars; no separate report upload or site configuration
is required for data. A local generation does not publish anything.

### Why retain native objdiff generation?

N64 projects such as Puzzle League and Snowboard Kids use mapfile_parser's
objdiff-format exporter. Its [configuration documentation](https://github.com/Decompollaborate/mapfile_parser/blob/2.x/src/mapfile_parser/frontends/objdiff_report.py)
requires `.NON_MATCHING` markers on both function and data symbols when data
reporting is enabled, and warns that missing markers inflate progress.
Conker does not provide those markers comprehensively. Its preserved GAME data
stream and INFO verification sections also require explicit backing ownership.
Switching exporters alone would therefore misrepresent credit. We retain native
comparisons, source-object grouping, complete loaded-image denominators and
independent ROM checks. A future exporter migration must first prove equivalent
marker coverage and unique runtime storage accounting.

## Data boundary groundwork

```sh
./conker objdiff data-audit
```

This separate, ROM-validated audit partitions the loaded US main, game and
debugger data images into existing mappings and explicit unassigned ranges.
It validates the checked-in ownership manifest against SDK placements,
private-data mappings and external linker payload contracts; shared backing is counted once, and explicit compiler padding does
not claim neighboring ROM data. The audit's totals do not change when the report
counts a range as [object padding](#object-padding). BSS and RSP remain outside its scope.

The command writes `build/us/data-boundaries/audit.json` without building,
installing objdiff or changing native report credit. Mapped ranges are placement
evidence, not original object-boundary or C-match certification. See the
[data boundary audit](evidence/data-layout/us_data_boundary_audit.md) for the
first verified totals, evidence limits and remaining report work.

## Interpreting differences

### Function spans and symbol sizes

The initial comparison pilot exposed why the temporary reference symbol must
use the registered span: an 84-byte function otherwise included a neighboring
`jr ra` and its delay slot. An early-return candidate with 12 bytes against a
20-byte reference retained the missing tail as a mismatch. Neither stopping at
the first return nor accepting a neighboring symbol is a valid comparison.

The repository report deliberately uses splat's function symbols instead of
registered spans. Padding can lie inside a registered range but outside IDO's
function symbol. One observed case, `func_15005AF0`, had a 16-byte reference
symbol and 12-byte candidate symbol, producing 75% despite a zero registered-span
diff. Native exact/fuzzy measures and the existing match tracker therefore have
different denominators and completion semantics. Do not replace one percentage
with the other or resize symbols to make them agree.

### Relocation handling

The pilot's `func_15015F40` switch scored `CURRENT (0)` but 99.6774% in standalone
objdiff. Its raw reference used the undefined `jtbl_800966C0_game` symbol;
IDO used the local `.rodata` section. Objdiff reported the `R_MIPS_HI16` and
`R_MIPS_LO16` operands as different. A text-only raw reference does not supply
sufficient table-data evidence to claim full object equivalence, so the adapter
preserves that discrepancy.

Native `report generate` uses different defaults from interactive `diff`:
function relocation differences are ignored by default. The same switch reached
100% in the report. The repository command keeps these upstream defaults;
that result cannot replace the authoritative focused and integration gates.

### Invocation timing

A warm five-function Apple Silicon pilot measured individual native objdiff
invocations at about 6 ms, versus about 0.5 seconds for asm-differ in the amd64
container. This demonstrates lower invocation overhead in that environment,
not general diff performance or end-to-end matching throughput.

`comparison.json` times each differ invocation separately, excluding compilation,
Docker setup and downloads. The host-native/container comparison is not
architecture-neutral, and first binary launch can add substantial overhead.


### Compact audio sequences

[All 149 bank-17 compact sequences](evidence/data-layout/us_sequence_reconstruction.md)
reconstruct 684,228 bytes from native headers, MIDI events, tempo and loop
fields, and explicit back-reference plans. Actual ROM linker objects and
independent original-ROM targets enter native Data through the same source
and object stability checks. The bank index, three entry-alignment bytes and
the S1 descriptor table are rebuilt as their own linker objects from typed
tables ([audio bank 17 layout](evidence/data-layout/us_audio_bank17_layout.md),
1,255 bytes). Sequence padding (232 bytes between sequences) and MP3 streams
retain their existing reconstruction status.


### B1 sound-bank records

[Typed control, 26 external sound-bank regions and 25 marker lists](evidence/data-layout/us_sound_bank_reconstruction.md)
reconstruct 435,493 stored bytes from native bank, instrument, sound, envelope,
key-map, wavetable, predictor-book, loop and marker fields. Fresh control compression,
actual linker objects and independent targets gate native Data credit. The
marker lists (656 bytes) are credited since the ruling of 2026-12-24.


### Complete ADPCM samples

[Complete PCM sample reconstruction](evidence/data-layout/us_adpcm_complete_reconstruction.md)
produces 2,258 sample units totaling 21,705,520 bytes, covering the entire native
sample-storage entry. PCM16 sources and 115 Float32 sources with retained
pre-saturation headroom derive fresh residual nibbles. Native lengths determine
8,131 bytes of zero alignment. Actual linker objects and independent targets
gate native Data credit. Recovery can back up one sample or the complete source
tree before restoring reviewed inputs.

ADPCM source decoding and fresh report encoding use process workers, controlled
by `CONKER_JOBS` (default four). Build batches reuse verified unchanged sample
outputs, while reports always encode current sources independently of those
build receipts. See the [review follow-up](evidence/data-layout/us_asset_review_followup.md)
for cache invalidation, recovery and regression-test details.

### Native characters

[The 183 selected bank-01 characters](evidence/data-layout/us_bounded_compression.md)
rebuild native headers, vertices, both display passes, joint pivots, texture
descriptors, signed normal pairs and procedural indices through fresh pinned
compression. Their 772,691 stored bytes are reconstructed; index and gaps
remain unmatched. Decoded bytes do not add another allocation.


### Native character animation

[The 119 selected bank-02 animation containers](evidence/data-layout/us_animation_reconstruction.md)
reconstruct 3,752,256 uncompressed bytes from typed descriptors and 54,355
source frames. Native masks, bases, bit widths, translations and root/rotation/
scale offsets reproduce each full stored extent. Duration and channel bounds
exclude unresolved tails and duration cases without native evidence. Independent native pose
comparisons and actual linker objects gate the same bounded Data credit.

[The single-pair extension](evidence/data-layout/us_single_pair_animations.md)
adds 22 containers and 30,712 bytes, for 141 containers and 3,782,968 bytes.
Three entries use the verified 641-frame duration constant; 19 use their
descriptor/default durations. The bank-04 scene contract remains unchanged.

[Partial animation clip reconstruction](evidence/data-layout/us_partial_animation_clips.md)
rebuilds another 117 complete clips (219,664 bytes) inside entries 82, 83,
124 and 146. It uses the actual three linker objects but grants credit only
to the independently verified descriptor/frame ranges. The four unexplained
sibling clips and all container directory bytes remain uncredited.

[Residual animation clips](evidence/data-layout/us_residual_animation_clips.md)
rebuild the descriptor and the runtime-reached frames of entry 124 pair 36 and
entry 146 pair 21 (43,817 bytes) in the same linker objects, and, since the ruling
of 2026-12-23, their 590- and 145-byte tails of stored frames the game does not
fetch. The unrouted clip 82/0 (1,344 bytes) is rebuilt under the ruling of
2026-12-24 with a data-derived header variant pinned to it. The unrouted clip
83/18 (736 bytes) is rebuilt under a second ruling of 2026-12-24 with a five-bit
root Z width pinned to it; the one header bit whose meaning cannot be recovered
is named unknown in its source. All three objects are then complete, and
`assets/storage/bank02/unreconstructed` no longer exists.


### MP3 decoder tables

[Three bank-17 decoder tables](evidence/data-layout/us_mp3_table_reconstruction.md)
reconstruct 59,552 stored bytes from canonical C Huffman seed records. Typed
codebooks generate the relative trees, their offset table and eight-bit fast
lookup entries. The asset build and native report freshly encode editable
records and compare actual linked objects against independent ROM targets.
Stream reconstruction is separately gated by the coefficient sources below.


### Character morph endpoints

[The complete bank-13 morph storage](evidence/data-layout/us_morph_reconstruction.md)
reconstructs 19,832 bytes from 6,882 signed XYZ positions. Fresh RZIP encoding
and generated nested pair tables reproduce the original bank, including all
indices and alignment. The actual ROM linker object is independently checked
against both editable endpoints and original ROM bytes; whole-bank credit
replaces its previous unreconstructed storage unit.


### MPEG-2 spectral coefficients

[Reviewed complete frames from 453 streams](evidence/data-layout/us_mp3_spectral_reconstruction.md)
reconstruct 23,165,336 stored bytes from native header fields, scalefactors and
signed quantized coefficients. Actual whole-stream ROM objects are checked
against fresh encoding, then only proved frame slices enter native candidates.
Explicit physical ranges preserve provenance and subtract those same bytes
from unmatched storage. Opaque cues, reservoir tails and trailing storage stay
unmatched, except the block residue credited under the 2026-12-20 ruling;
repacking their original encoded bytes grants no credit.


### Event programs

[The complete bank-14 event storage](evidence/data-layout/us_event_reconstruction.md)
reconstructs 169,880 bytes from 203 programs, 62,491 instructions and 272
constant strings. Instruction and string labels generate native offsets; fresh
level-6 compression and generated bank tables reproduce the entire allocation.
Actual linker objects, current editable sources and independent ROM targets
gate native Data credit, replacing the same-sized raw-storage unit.

### Sprite PNG sources

[Reviewed bank-00 sprites](evidence/data-layout/us_sprite_reconstruction.md)
rebuild 56 entries from RGBA5551 and I4 PNG planes with the native upload and
sampling layout. Native credit includes only their 273,397 exact stored
bytes. The actual whole-bank linker object must agree with fresh PNG
encoding and preserved backing inputs; its index and padding remain in the
unmatched raw remainder. [Bounded compression](evidence/data-layout/us_bounded_compression.md)
resolves the five previous compression mismatches.


### Native asset directories

[Eighteen native asset directories](evidence/data-layout/us_asset_directory_reconstruction.md)
rebuild 13,432 bytes from typed offsets, sizes and flags. Actual canonical linker
objects are checked in full; only the generated directory prefixes receive
credit. Unknown payloads and gaps remain in the unreconstructed remainder.

### Visibility codebooks

[Reviewed bank-05 visibility codebooks](evidence/data-layout/us_visibility_reconstruction.md)
rebuild 12,545 stored bytes from explicit byte-symbol Huffman codes. Tree
allocation is derived from unique prefixes, and fresh compression must match.
Sixteen paired bitmaps also rebuild from [visible-node sets](evidence/data-layout/us_visibility_bitmaps.md),
adding 151,949 bytes. The remaining three bitmaps (entries 24, 46 and 58,
13,372 bytes) rebuild from node sets plus a typed `row_padding` list of the set
flags in skipped row padding ([visibility row padding](evidence/data-layout/us_visibility_padding.md)).
Those bits are neither derived nor consumed; their credit is an explicit
exception under RULING 4 (2026-12-20, maintainer), limited to these three
entries. The strict node-set codec still rejects bits at or above the node
count. The bank index and alignment are owned by the bank-index family.

[Actor paths and navigation graphs](evidence/data-layout/us_route_reconstruction.md)
rebuild 43,813 stored bytes across banks 10 and 19. Editable path indices retain
shared pointers; graph records retain ordered neighbor links and native controls.
Full native consumers and independent actor-placement counts gate the sources.
Only selected entry ranges receive credit. The bank-19 graph variants 26 and 38
are a separate child unit (`assets/routes/graph-variants/bank19`, 1,940 bytes):
the [navigation variant evidence](evidence/data-layout/us_navigation_variants.md)
names entry 26's second header halfword by the write-only global the loader
copies it to and stores entry 38's out-of-range neighbour 253 explicitly.
Index and gap bytes are covered by the bank-index units.


### Scene trigger volumes and spheres

`./conker scene-volumes build` reconstructs 3,204 trigger volumes and 177
collision spheres from typed records. The actual bank-0C linker object is
verified in full, but only 170,856 regenerated child bytes enter the bounded
`assets/scenes/volumes` unit. Directories and other scene children remain
unreconstructed. See [native scene evidence](evidence/data-layout/us_scene_volumes.md).

[Additional scene fields](evidence/data-layout/us_scene_fields.md) reconstruct
34,702 bytes of model transforms, group references, spawn/view fields and sprite
choices. `./conker scene-fields build` composes these with the volume sources
into the same actual bank object. Separate bounded report units prevent credit
for unproved fields or directory/padding bytes.

[MPEG partial-frame fields](evidence/data-layout/us_mp3_partial_frames.md) extend
the spectral units to final typed headers and complete coefficient bytes.
The terminal alignment bits and the main-data bytes no frame can address are
regenerated as zero by
[MP3 terminal zero stuffing](evidence/data-layout/us_mp3_terminal_stuffing.md)
(19,722 bytes). The last up to 255 main-data bytes after the last granule, the
fill window a further frame could still address, rebuild from one typed
bank-wide rule (`fill_word`, `build/assets/mp3-stuffing/us/reservoir.json`;
110,463 bytes). That fill is nonzero; its extent is proven by the 8-bit
`main_data_begin` field width, but it has no consumer and no specification and
its pattern is observed, not derived, so its credit is an explicit exception
under RULING 4 (2026-12-20, maintainer), limited to this window; a window that
does not follow one uniform fill word stays uncredited, and one that follows a
word other than the rule's fails the build. Cue byte 2 (the subtype) is the
typed field `unconsumed_subtype` under RULING 4 (see below); arbitrary stream
tails stay uncredited, except the block residue credited under the 2026-12-20
ruling.

[MP3 source metadata fields](evidence/data-layout/us_mp3_metadata_fields.md)
add 14,532 bytes from 156 ID3v1-shaped tags at the audio boundary. Only printable
text, its explicit terminators, the marker and genre are regenerated.
This family leaves out bytes after a field terminator and storage after the tag;
the families below cover them.

[MP3 source metadata field fill](evidence/data-layout/us_mp3_metadata_fill.md)
adds 2,265 bytes under maintainer RULING 4 (credit rests on the ruling): the
uniform space fill after the artist terminator in 151 of those tags,
regenerated from one typed character (`build/assets/mp3-metadata-padding/us/<entry>/padding.json`)
with its extent derived from the field width and the typed tag text. No game
code reads these bytes. The 3,171 bytes after the title terminator are
derived from one shared 11-character constant and the typed artist text under the
maintainer's ruling of 2026-12-24; their 126 copies follow through the block residue
rule.

[Collision-control records](evidence/data-layout/us_collision_controls.md)
add a separate bounded family for 16 bank-0F entries. The existing animation
control inputs remain intact, and the two families share the actual linked
bank object while claiming disjoint ranges.

[Animation programs](evidence/data-layout/us_animation_programs.md) add a
third bank-0F child, `animation-programs/`, for 54 more entries (61,224 stored
bytes): behavior programs filled to whole five-byte records, present but empty
behavior maps, event streams no route points at, route pointers to a later
record of a stream, collision byte `+33` as the named `unconsumed_33` field
(maintainer ruling 2026-12-20), in entry 21 only an action record the header does
not link, and in entries 40 and 119 only a program no map record names
(maintainer ruling 2026-12-24). It composes into the same linked bank object with
disjoint ranges; no bank-0F entry stays in unreconstructed storage.

[MP3 directory and alignment](evidence/data-layout/us_mp3_layout.md) reconstructs
462 index records and 368 minimal zero-fill spans through the actual index and
padding linker objects. Encoded stream bytes receive no credit from this family.

[Menu text](evidence/data-layout/us_menu_text.md) reconstructs bank `1C` text and
its nested directory as five disjoint ranges in the actual linked bank object.
The outer directory has its own unit; thirteen inter-stream bytes remain raw.

[Dialogue](evidence/data-layout/us_dialogue.md) reconstructs bank `1A` language
directories and text/audio-ID payloads as 23 ranges in the actual linked bank
object. The outer directory retains its own unit; 15 external gap bytes stay raw.

The flat-resource stored-length table (7,762 halfwords, 15,524 bytes) is defined
in `src/game/levels/level_model_and_collision.c`, and the resource descriptors with their names
and dependency lists in `src/game/events/chapter_tasks.c`
([GAME constant tables](evidence/data-layout/game_rodata_tables.md),
[GAME unit data](evidence/data-layout/game_unit_data.md)). The separate data-only
owners that an earlier version of this page described for them no longer exist.

A GAME table whose original source file cannot be determined has a data-only C
file under `src/game/data/`
([GAME data files](evidence/data-layout/game_data_files.md), maintainer ruling
of 2026-12-23). The GAME linker places it at its address through an INFO
placement and `scripts/verify_game_rodata.py` compares the bytes with the ROM;
the original GAME archive still supplies the runtime storage.

Main has one such file, `src/main/data/main_data_8002C930.c` (48 bytes,
read only by GAME `func_1501A39C`). Unlike the GAME files it is linked: the
canonical map takes its `.rodata` from its own object, so the build's ROM
comparison proves the bytes and the range counts as fully linked, as the data
of main's units does ([main private data](main-private-data.md)).

MP3 stream comparisons also include all nine bytes
of each reviewed animation cue, composed with the existing spectral and metadata spans.
Editable `build/assets/mp3-cues/us/<entry>/commands.json` files store typed
actions, duration numerators, the unread delimiter as the named field
`unconsumed_delimiter` (RULING 3, 2026-12-20) and the unread subtype as
`unconsumed_subtype` (RULING 4, 2026-12-20; credit rests on that ruling);
missing or edited sources fail without overwrite. Explicit
`./conker mp3-assets recover-cues --entry <id>` backs up that cue child before
restoring it. A checkout still holding v1 or v2 cue inputs (before
`conker-mp3-l-command-fields-v3`) migrates in one step: delete
`build/assets/mp3-cues/us` and the next asset build regenerates it.
See [the native path and boundaries](evidence/data-layout/us_mp3_cue_fields.md).

MP3 stream comparisons also include the [block residue](evidence/data-layout/us_mp3_block_residue.md)
after each stream's runtime end, 140,211 bytes in 459 ranges at HEAD (125,653 in
663 before the terminal-stuffing child, 129,930 in 599 before the fill window,
140,121 in 465 before the ID3v1 artist fill), where its source
bytes are regenerated in the same build. The family has no input; it is
credited under the maintainer ruling of 2026-12-20 on derived fill: storage
the game does not interpret, whose extent a consumed typed field fixes and
whose every byte is a parameter-free reflection of bytes credited in the same
build. The rule is fitted to the ROM and has no consumer. Residue that repeats
bytes no family regenerates stays unmatched.


[Standalone model alignment](evidence/data-layout/us_model_alignment.md)
regenerates complete short raw objects between native model directory entries.
Lengths follow minimum absolute eight-byte alignment; the actual linked objects
and independent ROM references are compared in full. Mixed raw objects remain
unreconstructed. The builder reuses the existing typed directory inputs and
rejects edited or missing sources without replacing them.

[Unreferenced model normals](evidence/data-layout/us_unreferenced_model_normals.md)
rebuild four whole bank-04 raw objects (models 5, 8, 32 and 37, 1,520 bytes)
whose declared normal table is unselected by any display list and all zero,
with fresh compression and index-derived alignment. The codec rejects a
nonzero byte in an unselected table. Model 34 (`models/raw/0107437E`, 9,938
bytes) holds 38 such pairs with no located consumer; under RULING 4
(2026-12-20, maintainer) they are carried as the explicitly named field
`unconsumed_normal_xy_s8` for that entry only, and the model is rebuilt by the
same family.

[Small storage remainders](evidence/data-layout/us_small_storage_remainders.md)
cover 773 bytes in five places: the raw block `1D` flat-texture ID table and
the flat archive gap (whole objects rebuilt by `scripts/small_storage_build.py`),
the two alignment spans around preserved bank-09 entry 447 in
`models/raw/01259454`, the bank-`0D` backdrop tile formats (a child of the
asset-directory part) and the bank-`0A` outer directory (bank-index family).
The `bank1D`, `bank0D`, `bank0A` and `flat-alignment` remainder units are
exhausted; entry 447 stays in the bank-09 remainder.


[Scene headers](evidence/data-layout/us_scene_headers.md) reconstruct bank `15`
containers from typed header fields and counted lookup IDs. Nested indexes and
minimum alignment are generated; twelve bytes per header that no code reads are
stored as named `unconsumed_XX` fields (ruling of 2026-12-24). Whole linked-bank verification precedes comparison of the
owned ranges, with editable inputs preserved on failure.

[Spawn records](evidence/data-layout/us_spawn_records.md) reconstruct 68 bank
`0E` scene lists from typed 48-byte records. The unresolved nonzero byte `12`
keeps entry 14 excluded; outer alignment remains backing. Source preservation
and complete linked-object checks apply before the selected stream comparison.

[Character defaults](evidence/data-layout/us_character_defaults.md) reconstruct
all 186 bank `11` streams (12,271 bytes) from typed 64-byte defaults and
ten-byte expression records. Three stored bytes with no native load are the
named `unconsumed_u8_16/31/32` fields (RULING 3, 2026-12-20). Whole linked-bank
verification precedes the per-stream comparison.

[Chapter scene tables](evidence/data-layout/us_chapter_scenes.md) reconstruct
bank `08` after its outer directory (856 bytes): a typed nested directory, nine
level-6 compressed chapter tables of scene starting scores and resource
descriptors, and their derived alignment.
[Actor sound slots](evidence/data-layout/us_actor_sounds.md) reconstruct all 17
bank `12` sound-slot tables (1,632 bytes) from typed native fields. Both units
verify the whole linked bank before comparing their ranges.

[Model placements](evidence/data-layout/us_model_placements.md) reconstruct
bank `0B` compressed lists and additional bank-`0C` child-2 parameters through
the shared native 68-byte schema. Separate child inputs preserve the previous
scene-field sources. Each report unit verifies the complete linked bank before
comparing its disjoint reconstructed ranges.

Scene directory/alignment and cylinder-group units use preserved source children
under `build/assets/scene-fields/us/`. They compare disjoint regenerated ranges
after verifying the entire actual linked scene bank. See the
[scene structure evidence](evidence/data-layout/us_scene_structures.md).

The cylinder-terminator unit (`assets/scenes/cylinder-terminators`) owns no
source file: it regenerates the count and identifier of each cylinder-table
terminator record from the same directory and cylinder sources and is reported
with the scene structure units. See the
[cylinder terminator evidence](evidence/data-layout/us_scene_cylinder_terminators.md).

Under maintainer RULING 4 two further derived units are reported with them:
`assets/scenes/record-alignment` (zero gaps between natively proved members of
child 2 and child 6 records, 3,504 bytes) and `assets/scenes/group-reference-slot`
(the unused reference slots of each group: slot 1 of the one-member groups, 668
bytes, and since the ruling of 2026-12-24 slots 2 to 7, 6,132 bytes, whose
eight-slot capacity is inferred); `assets/scenes/fields` also owns the
typed group field `unconsumed_state_04` (2,044 bytes). Credit rests on the ruling;
see the [record layout evidence](evidence/data-layout/us_scene_record_layout.md).

The maintainer ruling of 2026-12-24 adds to the bank-`0C` units, on the same page:
`assets/scenes/group-model-halfword` (halfword 0 of the 511 group records, 1,022
bytes, derived from the model each group selects; no code reads it) and
`assets/scenes/unconsumed-zero-members` (named members that no code reads and that
are zero in every record). `assets/scenes/fields` gains the unread view-position
halfword `unconsumed_0A` (674 bytes).

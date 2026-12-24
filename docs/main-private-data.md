# Reviewed main initialized data

A private initializer needs independent storage ownership and ROM evidence,
as well as matching text. `config/main/private-data.json` contains reviewed
mappings; `scripts/main_private_data.py` supplies focused comparison and build
verification through that same contract. It supports initialized `.data`,
`.sdata` and `.rodata` sections. GP-relative relocations are not supported.

Two extensions were decided by the coordinating session on 2026-12-24 under
the user's mandate, for reviewed units only:

- **Pointer words.** A section may list `relocations`: each entry gives the
  `offset` of one word and the `symbol` it points to, named by address
  (`D_1000B638`, `func_80023390`, or a ROM address such as `D_42450`). The object must hold exactly these
  `R_MIPS_32` relocations, against undefined symbols and with a zero word in
  place; an unlisted, missing, retargeted or differently typed relocation is
  refused. The ROM word at each offset must equal the address in the symbol's
  name, and the linked section must equal the ROM payload.
- **A unit's own `.bss`.** A unit may record `bss` with its `vram`, `size`,
  `alignment` and the reviewed `placement` script under `config/main/`. The
  object's `.bss` must have that size and alignment; the focused proof places it
  at that address in the same link as the data, and build verification requires
  a linked section of that address and size. Without the record a unit with
  `.bss` is still refused.

For a new mapping, first document original instruction accesses, original data
boundaries, source-unit ownership and the checksum-validated US bytes under
`docs/evidence/`. A low diff score or a zero-filled region alone proves none
of these. Normal matching scope prohibits editing this shared manifest to force
a match; obtain a task scope override for a reviewed integration change.

Each unit records raw/completed `sources` aliases, an `evidence_reference`, and
`sections`. Each section records its compiler `input`, unique INFO `output`,
hexadecimal `vram` and `rom_offset`, full emitted `size`, power-of-two
`alignment`, ELF `flags` (2 read-only or 3 writable allocated input; `.sdata` also
permits writable MIPS GPREL flags `0x10000003`), and the
SHA-256 of the entire original ROM payload, including compiler padding.
Current main mappings require `vram = 0x80000000 + rom_offset`. Duplicate aliases,
outputs, inputs, overlapping ranges and missing evidence fail closed.

Focused proof consumes actual candidate sections at the reviewed addresses,
leaves their defined symbols for natural linker resolution, and independently
links the raw reference. Both full registered text spans must equal original
ROM bytes. Comparison-only MIPS ABI metadata is excluded from the linked proof
image to prevent orphan metadata from overlapping reviewed small data; neither text nor
initialized storage is discarded. Candidate and reference objects remain
unchanged. Unmapped emitted storage is rejected, and same-unit text/layout checks remain in force.

Build generation chooses only the exact active source object. INFO sections
carry no second runtime allocation; existing allocated main bytes remain the
ROM backing. Verification checks ownership, mapping metadata, original payload,
allocated backing and every linked text byte of the entire reviewed unit.
`finish`, integration and clean `verify-batch` remain required, including the
whole-US-ROM comparison. A manifest entry does not itself mark a match.

## Units linked from their own sections

Decided by the coordinating session on 2026-12-24 under the user's mandate.
A unit marked `"linked": true` in the manifest has its `.data` and `.rodata`
placed by the canonical map itself (`{start: 0x2AC30, type: .data, name:
done/main/init_3C40}` in `config/profiles/us.yaml`), with no extracted data
object behind them: the linker takes the bytes of the image from the unit's
object. For such a unit:

- no INFO output section is generated, and one found in the linked ELF is an
  error;
- the build's comparison of the whole ROM is the check of the data. It
  replaces the four things the INFO verification checked for the unit: the
  section's address and extent (a different size moves what follows), its
  bytes against the ROM, the equality of copy and backing (there is no copy),
  and the unit's text;
- the manifest entry stays, as the contract of the focused proof (`finish`)
  and as the record of ownership.

Since 2026-12-24 every unit of the manifest is linked this way. The same holds
for three jump-table pools (`init_2E50`, `init_49E0`, `init_11FA0` `.rodata`) and
for the data of two maintained assembly files (`init_6240.s` `.rodata`,
`init_71D0.s` `.data`), which the manifest does not list: the map names their
objects, and `scripts/data_boundaries.py` reads their ownership from the map.
`config/main/us-rodata.ld` and `scripts/verify_main_rodata.py`, which placed and
compared those five sections as copies, are removed; the ROM comparison
replaces the address, extent and byte checks of that verifier. Private `.bss`
keeps its placement scripts, because `.bss` is not in the ROM.

The last 48 bytes of main `.rodata` (`0x2C930`) have no owner among main's
units: no main object refers to them. They are linked from a data-only file,
`src/done/main/data/main_data_8002C930.c`, marked "original file unknown"
([evidence](evidence/data-layout/main_unit_data.md#not-mapped)). Such a
file has no code, so the map has no `c` entry for it; it names the file only
where it links its section
(`{start: 0x2C930, type: .rodata, name: done/main/data/main_data_8002C930}`), and
`profile_config.profile_sources` lists a `.data` or `.rodata` entry under
`done/<segment>/data/` as a source to compile. No extracted initialized data
is left in the main link.

A wrong initializer now fails the build at `build mismatch: conker.us.z64`.
Section alignment comes from the objects (16 for IDO) and the entries'
addresses; nothing is added to make the image tile.

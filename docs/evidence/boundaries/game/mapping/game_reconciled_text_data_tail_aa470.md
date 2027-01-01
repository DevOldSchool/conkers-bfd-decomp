# Reconciled callable tail after text-resident data at `0xAA470`

Evidence kind: `structural_analysis`. The raw range
`0xA9C40:0xAA4D0` combines 2,096 bytes of text-resident constants and format
strings with one callable 96-byte function. This review assigns the function
tail separately and classifies `D_150A9C40` as data.

The current files are [the joint matrix assembly](../../../../../src/game/animation/animation_joint_matrices.s)
and [the face outcode assembly](../../../../../src/game/collision/collision_box_face_outcode.s).
The names below identify the units at the time of the boundary review.

| Source | US range | Bytes | Function | Direct callers |
| --- | --- | ---: | --- | ---: |
| `src/game/game_D7920.c` | `0xAA470:0xAA4D0` | 96 | `func_150AA470` | 7 |

The raw assembly has an explicit `func_150AA470` label at `0xAA470`, and the
next reviewed source unit begins at `0xAA4D0`. Seven `jal func_150AA470`
instructions occur in the already reviewed `0xAA4D0:0xAB1F0` unit. The
function returns at `0xAA4C8`, with its delay slot at `0xAA4CC`; no branch
crosses either endpoint. The range SHA-1 is
`ce75edb015630fc8fa967fc2732d8a80d236ae6f`.

This split prevents the function-only inventory from treating
`D_150A9C40:0xAA470` as executable function coverage. The canonical `data`
subsegment is named `game/data/D_150A9C40` and retains `.text` linker ordering,
which preserves its retail position without claiming C or function progress.

## Owner of `D_150A9C40` (maintainer ruling, 2026-12-23)

The maintainer ruled on 2026-12-23 that `0xA9C40:0xAA470` belongs to the
hand-written object of `func_150A81D0` (`src/game/game_D5650.c`,
`0xA81A0:0xA9C40` until then). The ruling covers this range only. The last
paragraph above describes the mapping before it: the range is no longer a
separate `data` subsegment and is no longer without an owner. The split of
`func_150AA470` stands.

Evidence:

- The range is one table with the word before it. `D_150A9C3C`, the last word
  of `func_150A9B0C`'s registered span, is `0.0`; the 512 floats from
  `0x150A9C40` continue it as entry `n = sin(n * pi / 1024)`, ending with
  `1.0`. 500 of the 512 equal the sine rounded to six decimal places and the
  other twelve differ from it by one in the sixth place. An assembler or
  compiler emits one array into one object, so the object that holds entry 0
  holds the rest.
- The only instructions in the GAME code that form an address in
  `0x150A9C3C:0x150AA470` are two `lui`/`addiu` pairs in `func_150A81D0`
  (`0x150A8464` and `0x150A905C`), both building `0x150A9C3C`. No instruction
  names `D_150A9C40`.
- `func_150A81D0` and the other four routines of the unit are original
  assembly ([audit](../../original_asm_audit.md)), where a table in `.text`
  after the code is ordinary.
- Three zero-terminated format strings and one more zero byte follow the
  table and fill the range to `0xAA470`, a 16-byte boundary where
  `func_150AA470`'s unit starts. No reference to the strings was found in
  the GAME code.

What changed:

- `src/game/game_D5650.s` now ends with the table (512 `.float` values) and
  the strings, in `.text`. Its object is `0xA81A0:0xAA470`, 8,912 bytes,
  SHA-1 `f15b8c9b50bee4d248f943b4e1a66f2110d23a60`; linked alone at its
  address it equals the ROM.
- The source unit's registered range ends at `0xAA470`. No routine's span,
  state or hash changed: the five routines still end at `0xA9C40`.
- `config/game/us.yaml` replaces the `data` subsegment by an entry that names
  the unit again: `{start: 0xA9C40, type: .data, name: game/game_D5650,
  linker_section_order: .text, linker_section: .text}`. The bytes come from
  `game_D5650.o` because its `.text` now holds them and the separate data
  object is gone: the unit's `c` entry links that `.text` whole, and the
  generated link script names it a second time for this entry, which adds
  nothing. The entry is kept, and not merged into the `c` entry, only
  because the reference extraction needs the split at `0xA9C40`. With the
  entry removed (tried on 2026-12-23), the extractor emitted `D_150A9C3C` as
  data and `verify-original-asm` refused `func_150A9B0C`: its reference no
  longer covered the registered 308 bytes. `type: .data` is the form the map
  tool needs for such an entry; the object's own `.data` section is not
  meant.
- The progress report counts the range with the unit, as original assembly:
  `scripts/objdiff_original_asm.py` accepts a GAME unit whose routines stop
  exactly where the map records such an entry, requires a label there, and
  compares the whole object with the ROM. The report's reference has no
  symbol for the data; it runs `func_150A9B0C` on to the end of the object
  (2,404 bytes), and the maintained file sizes that symbol the same way so
  that the two are compared symbol for symbol. The report therefore counts
  these 2,096 bytes of data as code bytes of `func_150A9B0C`, under original
  assembly. Before the ruling the range was an unassigned report unit of
  2,096 bytes.
- The checker reads the entry from the checked-in map and accepts it only
  directly after the unit's own `c` entry. It cannot tell data from code
  behind the label; that the tail is data rests on this review.

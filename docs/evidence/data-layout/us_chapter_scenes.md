# US chapter scene tables (bank 08)

Bank 08 stores one table per chapter: a label and, per scene, the score the
scene starts with and the resource descriptors that must be complete before it
can be chosen. The nested nine-record directory (72 bytes), nine compressed
tables (765 bytes) and 19 alignment bytes total **856 bytes**, the whole bank
after its separately credited 40-byte outer directory.

## Native evidence

`func_1509CF28` (`src/game/events/chapter_tasks.c`, matched) loads one chapter with
`func_1502B6BC(0, 0, &count, 3, 8, 0, chapter)`: depth three, bank 8, child 0,
chapter index (`0x1509CF3C..0x1509CF60`). `func_1502B6BC` decompresses the
selected entry through `func_1502B350` and calls `func_1502B4A8` with a zero
count. That helper counts directory records up to the first one whose size
word has bit 31 set, masks every size to 28 bits and adds the table address to
every offset. This fixes the decoded layout: an eight-byte-record directory
terminated by the `0x80000000` flag.

`func_1509CF28` then treats record 0 as a header slot and records `1..count-1`
as scenes:

| Instructions | Effect |
| --- | --- |
| `0x1509CF94..0x1509CF98` | stores `count - 1` over record 0's size word |
| `0x1509CFD8..0x1509D00C` | relocates each scene's own nested directory, again up to the `0x80000000` flag |
| `0x1509D010..0x1509D02C` | replaces the second nested size with `(size & 0x0FFFFFFF) >> 1`, the count of 16-bit descriptors |

`func_1509D08C(chapter, scene, &descriptor, &score)` is the only reader of the
scene fields:

| Scene bytes | Source field | Instructions |
| --- | --- | --- |
| nested record 0 target, s16 | `start_score` | `0x1509D110..0x1509D118` (`lh`), returned through the fourth argument |
| nested record 1 target, s16 array | `required_descriptors` | `0x1509D0F8..0x1509D100` returns element 0; `0x1509D120..0x1509D170` tests bit `value & 7` of byte `value >> 3` in `D_800D2E4C` for every element and returns 0 at the first clear bit |

`func_151E30C4` (`src/game/ui/menu_and_match_flow.c`, `0x151E30F4`/`0x151E3110`) passes
the returned score to `func_15085710(0, 9, score)` and stores it in
`D_800BE3E4`, the 16-bit value the save code reads and writes
(`src/game/system/save_slots_and_settings.c`, lines 137–139 and 258–260). It uses the returned
descriptor as an index into the 204-record resource descriptor table
`D_80087430` (`func_1509CC94`, `func_1509CDDC`, `func_1509CA30`,
`func_1509CA50`; `func_1509CA98` bounds that table at 204). The chapter-select
menu `func_151DF574` (`0x151DF734`, `0x151DF780`) calls the same pair for
every scene and sets one unlocked bit per scene from the return value. The
source names `start_score` and `required_descriptors` state exactly these
uses.

**Label.** Record 0 points at a NUL-terminated printable ASCII string whose
directory size is its length plus one: `Hungover`, `Windy`, `Bats Tower`,
`Barn Boys`, `Sloprano`, `Ugga Bugga`, `Spooky`, `It's War`, `The Heist`. The
loader relocates it like any other record, and `func_1509CF28` overwrites its
size. `D_800D2FB0` is referenced only by `func_1509CF28`, `func_1509D054` and
`func_1509D08C`, none of which reads the string. The label is therefore text
whose shape is evident and whose slot is proved, but it has **no native
reader**. It is stored as text, never as bytes.

The complete original US consumer spans are authenticated before input
creation or reconstruction:

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `0x1502AC88` | 636 | `24f02469c9605e212ed65a4c75b216d50ef8577e` |
| `0x1502B350` | 344 | `d789fbbc29db59a4ea107ebe753587f3774b8d51` |
| `0x1502B4A8` | 288 | `d1a82190ae64677a9404302b5a61653a5770a7dc` |
| `0x1502B6BC` | 308 | `91ed9cccb2168331f871d0b5b3597f9cfc8f558f` |
| `0x1509CF28` | 300 | `a8207ef0c43e6eef8294d2876d8d10422ac279fc` |
| `0x1509D054` | 56 | `0e57d93a8331cbfc201ae936b0e2f0dce6da83df` |
| `0x1509D08C` | 244 | `4a2b3263b3bd83e26a6db627f507d4228da6bfd0` |
| `0x151DF574` | 2,500 | `fd42b32e4c1dd4362703bda90ace9696758ede83` |
| `0x151E30C4` | 440 | `885c81514fabd7cd7912c631b6d9a845e74b41d5` |

## Representation and compression

The bank starts at ROM `0x1204400`. Its outer directory has one uncompressed
child at `+0x28` of 856 bytes and four empty slots. The child begins with nine
records (flags 1, the last 9), each naming one stream:

| Chapter | Bank offset | Stored bytes | Decoded bytes | Scenes |
| --- | ---: | ---: | ---: | ---: |
| Hungover | 112 | 54 | 120 | 3 |
| Windy | 168 | 94 | 272 | 8 |
| Bats Tower | 264 | 98 | 312 | 9 |
| Barn Boys | 368 | 95 | 280 | 8 |
| Sloprano | 464 | 67 | 152 | 4 |
| Ugga Bugga | 536 | 103 | 312 | 9 |
| Spooky | 640 | 64 | 144 | 4 |
| It's War | 704 | 119 | 440 | 13 |
| The Heist | 824 | 71 | 152 | 4 |

The editable source holds, per chapter, `label` and a `scenes` list of
`start_score` (0–32767) and `required_descriptors` (1–16 indices below 204).
All 62 US scenes have exactly one descriptor; the list form follows the native
count. Everything else is generated: both directory levels, the label
terminator, the terminal flags, the zero fill to each eight-byte record
boundary inside a table, the nine outer records and the zero bytes between
streams. Each stream follows the previous one after the fewest zero bytes that
reach an eight-byte boundary, and the child ends on one; any other gap is
rejected. Fresh level-six raw DEFLATE with a big-endian decoded-size prefix
reproduces every stream. No compressed byte array, token sequence or patch
table enters the encoder. Decoding fails on unknown flags, a missing terminal
record, a nested layout other than the two proved records, nonzero fill,
trailing bytes or a stream that does not end exactly at its extent.

## Pre-integration checks

`verify.py` rebuilds all 856 bytes in a process that is given only the JSON
inputs. `audit.py` changed each of the 133 source fields (62 scores, 62
descriptors, nine labels); every change altered exactly the one expected
decoded byte. Nine focused tests cover derived layout, field changes,
invalid sources, unexplained native bytes, malformed compression, edited and
missing sources, a pre-existing child directory and the ROM itself.

## Acceptance

Tested on branch `claude/matching-round-43` on the batch small-lanes tree
(scene cylinder terminators, the bank-08/12/19/17 tables, the bank-04
unreferenced normal models and the small storage remainders, integrated
together) just before this acceptance text was added; the committed code
differs from the tested tree only by a trailing blank line removed from
`scripts/sequence_table_codec.py`. US ROM SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`:

- `./conker build --assets`: `build/us/conker.us.z64: OK`, byte-identical
  US ROM (216 s), with every new or changed builder run by Make;
- `./conker objdiff report`: 0 compile errors; Data matched 64,388,070 ->
  64,396,142 of 65,120,512 (+8,072 for the batch; total unchanged), report
  SHA-256 `b25f694f19f101131943e39e83d54d21f739189421a4fe3d3fa23e6e6a16eaf1`;
- `./conker progress check` valid; `git diff --check` (cr-at-eol) clean;
- focused Docker tests: `test_[ab]*.py` 303, `test_objdiff*.py` 228
  (1 skipped), `test_[rs]*.py` 328 and the new modules' tests pass. The full
  Docker suite was not run.

`assets/chapter-scenes/bank08`: 856 of 856 bytes matched; `assets/storage/bank08/unreconstructed` is gone and `directories/bank08` keeps its 40 bytes.

# US actor sound slots (bank 12)

Bank 12 holds one 96-byte table per actor type that has one: 24 four-byte
sound slots. The 17 populated tables total **1,632 bytes**, the whole bank
after its separately credited 187-record directory. The entries are stored
uncompressed and contiguously.

## Native evidence

`func_15016850` (`src/game/levels/spawn_data.c`, matched) walks the scene's 48-byte
actor placements, reads the actor type byte at `+4` and, for types below
`0xBB` (187, the directory's record count), loads bank `0x12` entry `type`
with `func_1502B7F0(&table, 2, 0x12, type)` (`0x15016920`). Loaded pointers go
to `D_800BE5A8[]` and their types to `D_800BE598[]`; `D_800BE590` counts them.
`func_15084CB0` returns the index of a type in that list, and the actor setup
stores it in the actor byte at `+0x288` (`0x1508309C..0x150830A4`,
`src/game/actors/actor_spawning_and_shots.c` line 802).

`func_1506E46C` (`asm/nonmatchings/game_981E0/func_1506E46C.s`) resolves a
sound request word for an actor. When the request's low 15 bits are 2000 or
more it reads the slot:

| Instructions | Behaviour |
| --- | --- |
| `0x1506E51C..0x1506E520` | `sltiu 0x7D0`: requests below 2000 bypass the table |
| `0x1506E528..0x1506E54C` | `lw -0x1F40(table + request * 4)`: slot `request - 2000` of `D_800BE5A8[actor[0x288]]` |
| `0x1506E550..0x1506E55C` | a zero slot returns 0: no sound |
| `0x1506E540..0x1506E544`, `0x1506E560..0x1506E57C` | request-side override: with `override = request & 0xFF200000`, the word used from here on is `override \| (slot & 0x00FFFFFF)` when `override` is nonzero and the slot itself when it is zero |
| `0x1506E580..0x1506E584` | a word whose upper halfword is zero is played as is |
| `0x1506E590..0x1506E5AC` | otherwise `word >> 24` is compared with `func_150ADA20() & 0xFF`; a smaller top byte returns 0 |
| `0x1506E5B0..0x1506E5C8` | `(word >> 16) & 0x1F` nonzero: `func_8000F568(word & 0x7FFF, count)` |

`func_8000F568` (`src/main/init_EB00.c`) picks one of `count` consecutive
sounds starting at its first argument. These reads give the three source
fields:

| Bits | Source field | Meaning |
| --- | --- | --- |
| 31–24 | `chance` | the sound plays when `chance >= random byte`; the slot's default, see below |
| 20–16 | `variant_count` | number of consecutive sounds to pick from; 0 plays `first_sound` itself |
| 14–0 | `first_sound` | sound number |

**Request-side override of `chance`.** The slot's top byte is not always the
one tested. At `0x1506E540..0x1506E544` the resolver masks the request word
with `0xFF200000`. If any of those bits is set (`0x1506E560`), it clears the
slot's top byte (`and 0x00FFFFFF`, `0x1506E568..0x1506E570`) and ORs in the
request's masked bits (`0x1506E578`), so the request's top byte takes the
place of the stored `chance` and request bit 21 is carried into the word. If
none is set, the delay slot at `0x1506E564` has already cleared the working
register and `0x1506E57C` loads the slot unchanged. `variant_count` and
`first_sound` always come from the slot. The stored `chance` is therefore
the value used for a request that brings no top byte of its own; the source
field describes the stored byte and does not claim it is the only chance the
game can apply. The focused test transcribes this path as well.

A zero word is an absent slot and is written as `null`. Bits 23–21 and 15 are
zero in all 408 stored words. Bit 21 has a meaning in a request word (the
busy test at `0x1506E484..0x1506E4B0`, and the mask above) but no stored slot
sets it, so the codec rejects those bits instead of carrying them. The resolver applies no upper
bound to the slot index; 24 is the stored size divided by the four-byte
stride, identical for all 17 tables.

| Function | Size | SHA-1 |
| --- | ---: | --- |
| `0x1502AC88` | 636 | `24f02469c9605e212ed65a4c75b216d50ef8577e` |
| `0x1502B350` | 344 | `d789fbbc29db59a4ea107ebe753587f3774b8d51` |
| `0x1502B7F0` | 240 | `8f37332e9c2598c7a996b8d1e0c5d9ea82f44cfd` |
| `0x15016850` | 336 | `8ed454041584dd8b9c65c43db0cdf30762ac880f` |
| `0x15084CB0` | 80 | `e356399f82ef76bc3d231de19bb2789cc9c3d469` |
| `0x1506E46C` | 400 | `6637e33d19e55b3c8d728a19254d9189594d23d4` |
| ROM `0xF568` (`func_8000F568`) | 336 | `08f655d45f466ad4e1f687ab974888e134863bde` |

## Representation

The bank starts at ROM `0x12FF550`; the tables occupy `0x12FFB28..0x1300188`.
Populated actor types are 0, 59, 117, 128, 130, 136, 144, 150, 152, 156, 157,
159, 160, 176, 177, 178 and 180. Types 178 and 180 are stored as 24 absent
slots. Of 408 slots, 200 are populated. Observed values: `chance` 0, 32, 64,
128, 144 and 255; `variant_count` 0, 2–8 and 12; `first_sound` up to 1,732.

`sounds.json` maps each actor type to its 24 slots. The encoder accepts only
`null` or the three named integers at their native widths; a slot that would
encode to zero must be `null`, so every table has one representation. Entry
offsets come from the existing typed directory; a table that is compressed,
not 96 bytes, not contiguous with its predecessor or followed by other storage
is rejected.

## Pre-integration checks

`verify.py` rebuilds all 1,632 bytes from the JSON inputs alone. `audit.py`
changed each of the 600 populated fields; every change altered exactly the one
expected byte of its slot. Seven focused tests cover the bit layout against a
transcription of the resolver (request-side override included), field isolation, invalid sources, reserved
bits, source edits, missing actor types, unreviewed bank shapes and the ROM.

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

`assets/actor-sounds/bank12`: 1,632 of 1,632 bytes matched; `assets/storage/bank12/unreconstructed` is gone and `directories/bank12` keeps its 1,496 bytes.

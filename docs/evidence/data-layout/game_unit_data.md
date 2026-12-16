# US GAME unit-owned initialized data

[Data layout index](README.md)

These units define their complete `.data` section in their own source. Units
that still contain `GLOBAL_ASM` functions can own their data too: the retained
assembly references the C definitions by symbol. `./conker data-owners` lists
the extents the rules below fix.
Each section is placed by a `.game_rodata_<unit>_data` INFO output section in
`config/game/us-rodata.ld`; the GAME data image takes the bytes from the linked
object. The method and the first unit are described in
[game_185560_data.md](game_185560_data.md).

## Ownership

The GAME data image holds every object's `.data` in link order, then every
object's `.rodata` in the same order. IDO aligns each object's `.data` to 16
bytes. A unit's extent is therefore fixed when:

- the previous unit's last referenced address leaves only one 16-byte boundary
  before this unit's first referenced address, which becomes the start;
- this unit's last referenced address leaves only one 16-byte boundary before
  the next unit's first referenced address, which becomes the end; and
- every referenced address in the extent is referenced only by this unit.

Bytes between the last object and the end are zero (object alignment).

An extent with only one end fixed by these rules may also be owned (maintainer
ruling 2026-12-12, one end fixed): the open end goes at the nearest 16-byte
boundary that keeps only the unit's own defined objects inside, and globals
that other units read beyond it stay `extern`.

| Unit | Extent | Payload | Objects |
| --- | --- | --- | --- |
| `game_35D20` | `0x80082BD0`-`0x80082BE0` | 8 | two `func_150089D0` callbacks |
| `game_36680` (partial) | `0x80082BE0`-`0x80082D90` | 428 | four packed index groups, an 89-entry callback table, an 8-entry callback table and three `f32` table pointers into later `.rodata` |
| `game_42DD0` | `0x80082F80`-`0x80082F90` | 8 | one ROM range |
| `game_45B80` (partial) | `0x80082F90`-`0x80082FA0` | 1 (4) | `func_150198FC`'s static `s8` frame counter, 0 |
| `game_6CEA0` (partial) | `0x80084480`-`0x800844B0` | 34 (36) | `s16` flag, `func_1503F9F0`'s static `s16` countdown 5, two `s32` and three byte state words, the string `"ERROR"` |
| `game_70200` (partial) | `0x80085CD0`-`0x80085CE0` | 4 | `func_15043384`'s static `s32` frame counter, 0 |
| `game_90840` | `0x80086100`-`0x80086110` | 8 | `s32[2]` `{57, 53}`: the initializer of the local `voices` array in `func_15065A5C` |
| `game_B4080` (partial) | `0x800872A0`-`0x80087390` | 228 | record pointer, eight five-entry tables indexed by `D_800E0BD0`, a 5x3 range table, `func_1508DC24`'s counter, two byte tables and a count |
| `game_BC510` (partial) | `0x80087390`-`0x800873D0` | 60 | one display list and five byte tables |
| `game_E3C90` (partial) | `0x80088710`-`0x80088720` | 4 | `s32` 999 |
| `game_E8090` | `0x80088750`-`0x80088760` | 4 | one pointer, stored by `game_3F820` |
| `game_F2820` (partial) | `0x80088760`-`0x800887D0` | 112 | callback tables and two unreferenced display lists |
| `game_F3270` | `0x800887D0`-`0x800887E0` | 12 | zero vector |
| `game_F52B0` | `0x80088800`-`0x80088810` | 4 | zero word |
| `game_F5800` | `0x80088810`-`0x80088820` | 8 | pointer pair into `0x80090230` |
| `game_F5D80` (partial) | `0x80088820`-`0x80088870` | 72 | count/pointer pair, two unreferenced display lists, callback tables |
| `game_FD1D0` (partial) | `0x800888A0`-`0x800888C0` | 24 | entry and per-state callback tables |
| `game_108320` | `0x80088910`-`0x80088950` | 60 | one-entry beam parameter tables |
| `game_10B7D0` | `0x80088950`-`0x80088960` | 16 | two 8-byte lookups |
| `game_1136E0` (partial) | `0x80088A10`-`0x80088A20` | 4 | callback table |
| `game_115D70` | `0x80088A80`-`0x80088A90` | 8 | pair `{25, 72}` |
| `game_118670` | `0x80088A90`-`0x80088AA0` | 4 | zero flag |
| `game_122650` | `0x80088B40`-`0x80088B50` | 5 (8) | two zero `u8` flags, each 4-byte aligned by IDO |
| `game_126BD0` | `0x80088B50`-`0x80088B60` | 1 (4 word-rounded) | `u8` 23 |
| `game_12BD10` | `0x80088BA0`-`0x80088BB0` | 1 (4) | `u8` 9 |
| `game_12CCF0` | `0x80088BB0`-`0x80088BC0` | 1 (4) | `u8` 9 |
| `game_12D7F0` | `0x80088BC0`-`0x80088BD0` | 5 (8) | five-byte copy source |
| `game_13F9D0` (partial) | `0x80089230`-`0x80089260` | 40 | two unreferenced half-words, `func_15112520`'s static `s16` sound delay, two unreferenced zero words, four per-view draw-list pointers and two per-frame matrix pointers |
| `game_1570E0` (partial) | `0x80089560`-`0x80089590` | 48 | three zero `f32[4]` |
| `game_1861B0` | `0x8008AFD0`-`0x8008B040` | 112 | 23-entry callback table, five rule pointers |
| `game_1897A0` (partial) | `0x8008B080`-`0x8008B090` | 12 | update and action callback tables |
| `game_18A8F0` (partial) | `0x8008B090`-`0x8008B0D0` | 60 | 12-entry and 3-entry callback tables |
| `effects/colourframebuffer` | `0x8008B0D0`-`0x8008B0F0` | 32 | three callback tables |
| `game_19EDA0` | `0x8008CC20`-`0x8008CC30` | 3 (4) | `u8[3]` `{0x45, 0x53, 0x68}`: the initializer of the local `colors` array in `func_151718F0` |
| `game_1B4A90` (partial) | `0x8008D4F0`-`0x8008D580` | 140 | two display lists, a four-vertex quad and the degrees-to-radians `f32` static of `func_15187D6C` |
| `game_1B5CC0` (partial) | `0x8008D580`-`0x8008D5A0` | 24 | three two-entry callback tables |
| `game_1B74A0` (partial) | `0x8008D5A0`-`0x8008D5B0` | 16 | four-entry callback table |
| `game_1B7870` | `0x8008D5B0`-`0x8008D5C0` | 16 | two index pairs |
| `game_1B7EC0` | `0x8008D5C0`-`0x8008D5D0` | 12 | callback table |
| `game_1B9F30` | `0x8008D5D0`-`0x8008D5E0` | 8 | callback table |
| `game_1BA670` (partial) | `0x8008D5E0`-`0x8008D630` | 80 | 16 pointers to 12-byte records in a later unit's `.data`, two two-entry callback tables |
| `effects/characterflamethrower` (partial) | `0x8008F870`-`0x8008F8D0` | 88 | 15 callback tables and a three-id group |
| `game_1CDEC0` (partial) | `0x8008F8D0`-`0x8008F8E0` | 2 (4) | `u8[2]` `{0x80, 0x80}` |
| `game_1E26F0` | `0x8008FB80`-`0x8008FB90` | 5 (8) | two `u8` 1, each 4-byte aligned by IDO |
| `game_1E37D0` (partial) | `0x8008FB90`-`0x8008FBA0` | 12 | two callback tables |
| `game_1FC830` (partial) | `0x8008FC30`-`0x8008FC40` | 12 | position callback table |
| `game_1FFF60` | `0x8008FC40`-`0x8008FC70` | 44 | eight callback tables |
| `game_200930` (partial) | `0x8008FC70`-`0x8008FCA0` | 44 | seven-entry callback table and two two-entry pointer tables |
| `game_20F9A0` (partial) | `0x8008FF30`-`0x8008FFC0` | 144 | a byte and a word `game_20BDA0` uses, four unreferenced bytes, `func_151E43DC`'s static `s8` stick position, and the per-mode byte and `f32` tables of `func_151E6C1C` |
| `game_215960` (partial) | `0x8008FFC0`-`0x80090110` | 336 | two 13-entry mode callback tables, a display list, a sprite record, digit and power-of-ten tables, `func_151EB06C`'s static `s8` frame counter, `func_151EC3E8`'s static `u8` fade and sprite-id tables |

`game_1861B0` does not meet the end rule on references alone: its last
referenced address is `0x8008B02C`. The five-entry table there points at the
unit's own rule arrays at `0x800A62E0`-`0x800A6350` and fills the extent to
`0x8008B040`, the first address referenced by `game_1865D0`.

Payload sizes are rounded up to whole words, as the linker scripts require.
Trailing zeros inside a table (for example the last word of `game_1B7EC0`)
are counted as alignment.

`game_6CEA0` does not meet the start rule on references alone; ownership fixes
it. `func_1503EF4C` (`game_6B320`) reads `D_8008446C[2]` = `0x80084474`
(`lw %lo(D_8008446C)($v0)` with `$v0` = hi + `a0`*4; `li a0,2` at `0x1503F190`
and `0x1503F300`). The ROM words there are {0, 0, `0x800988FC`}, the sixth of
six 12-byte tables at stride `0xC` from `0x80084430`, so the 16-byte block at
`0x80084470` belongs to `game_6B320` and cannot start this unit.
`func_1503F9F0` reads its countdown at `0x80084484` as a function-scope static
(score 0; the `extern` and file-scope forms score 1785), and `D_80084480`
shares that 16-byte block, so the half-word at `0x80084480` that `game_45B80`
and `camera_camera` test is defined by the same object file, as its first
definition. The end is fixed by content: `"ERROR\0"` occupies
`0x8008449C`-`0x800844A1` and `game_6D800`'s callback table starts at
`0x800844B0`.

`game_45B80` starts at `0x80082F90`, where `game_42DD0`'s placed extent ends.
`func_150198FC` reads and writes the byte there (`lb`/`sb %lo(D_80082F90)` at
`0x150199E0`-`0x15019B08` in the reference) as a function-scope static: the
static scores 0 apart from relocations, the `extern` form scores 1285. The ROM
words `0x80082F90`-`0x80082FA7` are zero. `D_80082FA0` and `D_80082FA4` are
also used by `game_40490`, `game_F5D80`, `game_15F680` and `game_1EF500`, and
`game_476D0` reads `0x80082FA8`, so the end is placed at the first 16-byte
boundary; whether the two words at `0x80082FA0` belong to this object stays
open.

`game_13F9D0` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): its last referenced address is `0x80089250` and
`game_143DE0`'s first is `0x80089260`. `game_13D350`'s last reference is
`0x800891FC`, so references alone leave the start anywhere from `0x80089200` to
`0x80089230`. `func_15112520` keeps its sound delay at `0x80089234` as a
function-scope static (`lh`/`sh` in the reference; the static scores 0, the
`extern` form 3545), so the object starts at or before `0x80089230`, the
nearest boundary, where the extent is placed. The words at `0x80089230`
(`0x001B0000`) and `0x80089238`-`0x8008923F` (zero) are not referenced by native
code; their variable boundaries are not known and the C definitions only
reproduce the bytes (IDO places each object on a 4-byte boundary, so the
pointer table cannot start at `0x80089238`). The twelve unreferenced `f32` values at
`0x80089200`-`0x8008922F` stay outside under the nearest-boundary rule. Together
with the two half-words at `0x80089230` they have the shape of one
`Game13F9D0CameraParams` record (twelve `f32`, then `u16` sound 27 and delay 0),
so the extent may start inside an object; whether the record belongs to this
unit is open, since no code or data word refers to `0x80089200`. `game_1B5CC0` reads `0x80089240` and
`0x80089250`, and `game_30E90` reads `0x80089250`; both keep their `extern`.

`game_20F9A0` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed): its last referenced address is `0x8008FFBC` and `game_215960`'s first is
`0x8008FFC0`. `0x8008FD70`-`0x8008FF34` is read by `game_20B0D0`, `game_20BDA0`
and `game_20F9A0` in turn, so references leave the start anywhere from
`0x8008FD70` to `0x8008FF30`. `func_151E43DC` keeps the last stick position at
`0x8008FF3C` as a function-scope static (`lb`/`sb` in the reference; the
register-promoted store-back after the argument setup only appears for the
static, which scores 0 apart from relocations, the `extern` form 650), so the
object starts at or before `0x8008FF30`, the nearest boundary, where the extent
is placed. `game_20BDA0`'s `func_151DF574` reads and writes `0x8008FF30` as a
byte (`0x151DFC64 lbu`, `0x151DFC9C sb`), so it is defined `u8`; `0x8008FF38`
(`00020304`) is not referenced by native code and its definition only
reproduces the bytes. `game_20BDA0`
reads `0x8008FF34` as a word (`func_151E1744`) and keeps its `extern`;
`func_151E2834` reads its last byte through `D_8008FF37`. The tables from
`0x8008FF40` to `0x8008FFBC` are referenced only by `func_151E6C1C`.

`game_215960` has only its start fixed (maintainer ruling 2026-12-12, one end
fixed): `game_20F9A0`'s last referenced address is `0x8008FFBC` and this unit's
first is `0x8008FFC0`. Its references continue to `0x80091828`, inside a
12-byte sprite-record table that runs past `0x80091850` and that `game_BC510`
also reads, so the end is not fixed by references. `func_151EC3E8` keeps its
fade level at `0x800900D4` as a function-scope static (`lbu`/`sb` at
`0x151EC404`-`0x151EC518`; the static scores 0, every `extern` or file-scope
form 1255), so the object reaches at least that byte. The end is placed at
`0x80090110`, the first 16-byte boundary after it that no object crosses: the
eight-word table at `0x800900D8` (`func_151EC648`), the byte at `0x800900F8`
and the five-word table at `0x800900FC` end there. Whether the display lists
from `0x80090110` (`func_151EDBDC`) and the later globals this unit reads belong
to the same object stays open; they remain `extern`. The two 13-entry tables at
`0x8008FFC0` and `0x8008FFF4` are indexed by the same mode byte
`D_800E0B94` and hold this unit's functions. `0x80090060` is also read by
`game_70200`, which keeps its `extern`. `func_151EB06C` keeps its frame counter at
`0x800900B8` as a function-scope static too (`lb`/`sb` at
`0x151EB178`-`0x151EB2D0`, no other function references it): with the static the
function scores 0, with the file-scope definition 25.

`game_70200` has only its end fixed (maintainer ruling 2026-12-12, one end
fixed), and by content, as for `game_6CEA0`: `func_15043384` counts frames in
the word at `0x80085CD0` (`lw`/`sw` at `0x150433BC`-`0x150433D4` and the read at
`0x1504386C`; no other function references it) as a function-scope static: the
static scores 0, a file-scope static 690 and the `extern` form 700. The ROM words
`0x80085CD0`-`0x80085CDF` are zero, so the counter is the unit's last object and
the rest is object alignment. At `0x80085CE0` a 52-entry table of
`{ char *, u32 }` records starts whose strings are the `.rodata` at
`0x80098C70`-`0x80098D3F`; that `.rodata` begins on a 16-byte boundary after
this unit's (`0x80098B98`-`0x80098C67`, then 8 zero bytes), so the table
belongs to a later object and this unit's `.data` ends at `0x80085CE0`. The
unit's first reference is `0x800859E0` and `game_6EA90`'s last is `0x800859A0`,
so the start is not fixed; the extent is placed from the nearest boundary,
`0x80085CD0`. The glyph records and the two strings before it
(`0x800859E0`-`0x80085CCC`) stay `extern`.

`game_19EDA0` is placed by its one reference and its object size: IDO emits the
three-byte initializer of `func_151718F0`'s local `Game19EDA0Color colors[]` as
the unit's whole `.data` (0x10 bytes with alignment). `func_151700D8`
(`game_19A8B0`) copies one 9-byte object from `D_8008CC0C` (`lw 0x0($t9)`,
`lw 0x4($t9)`, `lbu 0x8($t9)` at `0x15170188`-`0x15170194`) and indexes the copy
as `u8[3][3]` (row address `index * 3 + sp 0x114` at `0x15170244`-`0x15170258`;
`lbu 0/1/2($s1)` at `0x1517039C`-`0x151703C8`), so `game_19A8B0`'s `.data` runs
through `0x8008CC14`, and the only 16-byte boundary in
(`0x8008CC14`, `0x8008CC20`] is `0x8008CC20`. `game_19E040` and `game_19EAB0`,
which lie between the two units, are fully matched C without `.data`.
`0x8008CC23`-`0x8008CC2F` are zero. The display list at `0x8008CC30` belongs to
the next unit: the data pointers at `0x8008B7C4` and `0x8008C254` reference
`0x8008CC30` (and `0x8008B7D8`/`0x8008C268` reference `0x8008CC58`), and those
table entries carry the callbacks `0x15171FC0`/`0x151720C4`, which are
`game_19F150` functions.

`game_B4080` meets both alignment rules but is not exclusive: its extent is
bounded, and other units read three globals inside it (maintainer ruling of
2026-12-07: a bounded extent is owned by its unit, which defines those globals;
the other units declare them `extern`). The start is fixed because
`game_B3020`'s last referenced address is `0x8008729C` and `game_B4080`'s first
is `0x800872A0`; the end because its last is `0x80087380` and `game_BC510`'s
placed `.data` starts at `0x80087390`. The readers from other units are
`game_80B80`, `game_BC510` and `game_20F9A0` (`0x800872A0`), `game_DAFA0`
(`0x80087358`, `func_150ADAF0`) and `game_447B0` and `game_13F9D0`
(`0x80087380`). None of them can own these addresses: `game_447B0` and
`game_80B80` link before `game_B3020`, and `game_BC510`, `game_DAFA0`,
`game_13F9D0` and `game_20F9A0` link at or after `0x80087390`.
`0x800872A4`-`0x800872AF`, `0x8008730C`-`0x8008731F`, `0x80087344`-`0x80087357`
and `0x80087378`-`0x8008737F` are not referenced by native code; their
variable boundaries are not known and the C definitions only reproduce the
bytes. `func_1508DC24` reads and writes the byte at `0x80087340` as a
function-scope static (the register-promoted `lb`/`addiu`/`sb` at
`0x1508E248`-`0x1508E25C`); it is a file-scope definition until that function
is matched.

`game_E8090`, `game_122650`, `game_12CCF0` and `game_200930` are bounded in the
same way as `game_B4080`: both ends meet the alignment rules and the only
other readers or writers link far before the extent, so they cannot own it.
`game_3F820` stores `0x80088750`; `game_3BA70` and `game_3E620` store
`0x80088B40`; `game_981E0` reads `0x80088BB0`; `game_12CCF0` reads `0x8008FC8C`
and `0x8008FC94`, the first entries of the two-entry tables `game_200930`
indexes in `func_151D57F8`. `game_200930`'s callback table at `0x8008FC70`
holds seven handlers of earlier units (`game_1F3780`, `game_12B7D0`,
`game_12B250`, `game_12CCF0`, `game_12BD10`, `game_12C1E0`), and its pointer
tables hold `0x800A2130`/`0x800A19E0` and `0x80088BB0`/`0x80088B10`; the word at
`0x8008FC9C` is zero. `game_E6A10` also reports `bounded`
(`0x80088720`-`0x80088750`) but is not placed: `game_E5E90`, which links
directly before it, is the only reader of `0x80088734` and `0x8008873C`, so the
references do not decide whether `0x80088720`-`0x80088740` belongs to
`game_E5E90` or to `game_E6A10`.

`game_1B4A90` does not meet the start rule on references alone: its first
referenced address is `0x8008D538`. Content fixes the start at `0x8008D4F0`.
`game_1B1600`, the unit directly before it, ends its `.data` with the ten-entry
callback table at `0x8008D4C0` (targets `0x15185554`-`0x15185DAC`, all
`game_1B1600` functions) and two zero words through `0x8008D4EC`. The display
lists at `0x8008D4F0` (six commands, `gsSPEndDisplayList` at `0x8008D518`) and
`0x8008D520` (three commands, end at `0x8008D530`) have no code reference; the
only data words that point at them are in the record at `0x8008B5E0`, which
carries the callbacks `0x15187978` and `0x15187A98`, both `game_1B4A90`
functions. `func_15187A98` loads the four vertices at `0x8008D538` with
`gsSPVertex(D_8008D538, 4, 0)` (`0x01004008`), which ends them at `0x8008D578`.
`func_15187D6C` reads the `f32` at `0x8008D578` as a function-scope static
(score 0; the `extern` form scores 120), `0x8008D57C` is zero, and
`game_1B5CC0`'s callback table starts at `0x8008D580`.

`game_1897A0` and `game_188F90` each index an update and an action table with
the byte fields at `0x38` and `0x39` of their state; `game_188F90`'s pair ends
at `0x8008B080`, where `game_1897A0`'s begins. `game_36680`'s callback table
has 89 entries, one per index its bounds check allows (`1`-`88`, plus `0`).

## Deferred

- `game_1865D0`, `game_188440` and `game_188F90`: the unreferenced display
  lists at `0x8008B050`-`0x8008B077` could belong to any of these units.

## Verification

`make game-integrated-raw`: every placement's payload matches the US ROM, the
alignment bytes are zero, the GAME data image matches with 39,340 linked bytes,
and `conker.game.us.integrated.bin` is unchanged (OK).

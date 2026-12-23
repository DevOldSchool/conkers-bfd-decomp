# US libultra initialized-data object boundaries

This note records the original five complete stock-library data sections found
by extending the I-L residual scan beyond `.text`. The two `xprintf` data
members and the `xldtob_data` member below are now superseded by complete
compiler-produced formatter objects, including the generated switch table and
floating-point constants; see [main formatter](libultrare_us_xprintf_reconstruction.md)
and [floating-point formatter](libultrare_us_formatting_boundaries.md). The table
retains the historical separate-member hashes and source names. All five
payloads remain byte-identical in the complete US ROM.

## Evidence and boundaries

The scanner compared every non-empty loadable `.data` and `.rodata` section
from I, J, K, and L `libultra`, `libultra_d`, and `libultra_rom` objects. Each
range below was the only raw occurrence of its complete relocation-masked
section before integration.

| US ROM range | Size | Stock identity | Built source | Complete object MD5 |
|---:|---:|---|---|---|
| `0x2AAF0:0x2AB40` | `0x50` | `xprintf.o .data` | `src/libultra/libc/xprintf_data.c` | `2afe0878a3d6bd9a4019c7f38505d57d` |
| `0x2BF20:0x2BF80` | `0x60` | `xldtob.o .rodata` | `src/libultra/libc/xldtob_data.c` | `b8c6ef63c44197b1d22b820dbdb0b87f` |
| `0x2BF80:0x2C080` | `0x100` | `xprintf.o .rodata` | `src/libultra/libc/xprintf_rodata.c` | `37e3c3a5defdf8a75cbfc88d1667d528` |
| `0x2C1B0:0x2C200` | `0x50` | `exceptasm.o .rodata` | `src/libultra/os/exceptasm_data.c` | `9e97a8327d7b576ca80f0234f2b2492d` |

The `xprintf` initialized strings are the 32-character space and zero pads.
Its read-only section contains the qualifier/flag tables and the complete
`_Putfld` switch table. The latter is relocated to Conker's `0x10000000`
execution aliases, so the initial data-only source recorded the target values while the
formatting text was raw. The final complete formatter now generates this table.

The `exceptasm` section contains the 32-byte interrupt-offset table followed
by the nine-entry handler table. Its handler addresses likewise use the target
execution aliases while the exception body remains raw.

### Withdrawn: `syncputchars.o .data` at `0x2B9D0`

This table once listed `0x2B9D0:0x2B9E0` as `syncputchars.o .data`
(`__osRdbSendMessage = 0`, `__osRdbWriteOK = 1`), found by the 16 bytes
`00000000 00000001 00000000 00000000`. (The same bytes also occur at ROM
`0x2C9D4`, inside the RSP data.) The
coordinating session withdrew it on 2026-12-24 under the user's mandate:

- Main links no `syncputchars` text, and no SDK code refers to `0x8002B9D0`
  or `0x8002B9D4`.
- `init_B1B0` keeps a table of 16-byte entries at `0x8002B074`, with the bound
  `0x96` in `func_8000B2F4` (`slti` at `0x8000B33C`). Entry 149 covers
  `0x8002B9C4:0x8002B9D4`, so the first word of the placement is the last
  word of that entry.
- The second word is read by `init_B1B0`: `func_8000B2F4` (`0x8000B378`) and
  `func_8000D96C` (`0x8000DD08`) take the address `0x8002B9D4` and store it in
  each record, and `func_8000CEAC` indexes it as a table of words. Its first
  element is 1.

The whole range is `init_B1B0`'s `.data`; see
[main unit data](../data-layout/main_unit_data.md). The same pattern in GAME
at `0x800895C0` was never placed, for want of an owner
([audit](libultra_us_residual_boundary_audit.md)).

Of the other libultra data placements in main, five have no placed text of
their own member: the three `vimode*` tables (80 bytes each, read by the VI
code at `0x242B0`), the exception tables at `0x2C1B0` (80 bytes, read by the
exception code in `71D0`) and `libm_vals` (16 bytes, read by `sinf`). Each has
an SDK reader or a pattern of 80 bytes, so none rests on a short pattern
alone. Every other placement belongs to a member whose text is placed. That
text reads the data, with one exception: `thread.o`'s text does not refer to
its `.data` at `0x2BDF0`; other SDK members and `71D0` read it, and its two
words at `0x2BDF8` point to `0x8002BDF0` itself. The RSP data (`librsp`) is
outside this list.

## Build representation

The original SDK classifications are shown in the table. The three original
`.rodata` payloads were initially emitted as dedicated initialized-data archive members
in this project because Conker interleaves them with a larger raw data block;
placing them in the linker's later aggregate `.rodata` output would move the
bytes. This is a build-layout adaptation, not a claim that the stock objects
used a different section. The completed formatters now retain real `.rodata`
inputs with an explicit `.data` link-order override; `exceptasm_data` retains
its separate initialized-data representation.

Every reconstructed section was compared directly with the target range before
linking. `lib/libultrare/object-md5s.txt` pins each complete build object, and
`./conker build --all` finishes with `build/us/conker.us.z64: OK`.

These four initialized sections total `0x200` (512) bytes (five and `0x210`
before the `syncputchars` placement was withdrawn). They are genuinely
produced by the archive build, but they do not increase the code progress
metrics because those metrics intentionally count executable `.text` bytes.

## `n_drvrNew.o .data` at `0x2BBE0` (2026-12-24)

Decided by the coordinating session under the user's mandate.

| US ROM range | Size | Identity | Built source |
|---:|---:|---|---|
| `0x2BBE0:0x2BC10` | `0x30` | `n_drvrNew.o .data` | `lib/libultrare/src/libultrare/audio/n_drvrNew.c` |

- The driver takes the address `0x8002BBE0` in the `default:` branch of its
  effect-type switch (`0x8001D1B4`) and reads the section count and length from
  it. Nothing else refers to the range.
- The pinned SDK source `lib/ultralib/src/audio/drvrnew.c` has
  `static s32 NULL_PARAMS[10]`, ten zero words, used in the same branch. Ten
  words are 40 bytes; the section is padded to 48.
- Both ends are fixed by placed `.data`: the member at `0x2BA50` ends at
  `0x2BBE0` and `n_env.o` starts at `0x2BC10`. The driver's text lies between
  those two members' text in the link.
- All 48 ROM bytes are zero. The SDK's other parameter tables are not in this
  object.

The source now defines the table instead of declaring it `extern`; the
object's text is unchanged, and the link takes the 48 bytes from the archive
member. The `--defsym` that supplied the address is gone.

# US switch tables for game_2DF70

`func_15000AD0` switches three times on the scene selector `D_800BE9F0`, each
time over cases 36 through 48. IDO emits one thirteen-word jump table per
switch. The raw HI16/LO16 address pairs identify them in the separately loaded
US game-data archive:

| Table | Address | HI16/LO16 code offsets | Selector 36 | 41 | 43 | 45, 48 | Other |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `jtbl_80091A50_game` | `0x80091A50` | `0xCE0`, `0xCE8` | `0x15000D4C` | `0x15000CF8` | `0x15000D28` | `0x15000CF8` | `0x15000D70` |
| `jtbl_80091A84_game` | `0x80091A84` | `0xE7C`, `0xE84` | `0x15000F10` | `0x15000E98` | `0x15000ED4` | `0x15000E98` | `0x15000F4C` |
| `jtbl_80091AB8_game` | `0x80091AB8` | `0x1074`, `0x107C` | `0x15001100` | `0x15001090` | `0x150010C4` | `0x15001090` | `0x1500113C` |

Code offsets are relative to the `func_15000AD0` assembly listing (US address
`0x15000AD0 + offset - 0xAD0`). "Other" is the shared default target used by
selectors 37 to 40, 42, 44, 46 and 47; selector 0 shares the 41/45/48 arm and is
tested before the table range. All thirty-nine words were read from the
checksum-validated US ROM (normalized SHA1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`) using `rom_game_data` from
`scripts/verify_game_rodata.py` (game-data base `0x80082B20`); every target lies
inside `func_15000AD0` (`0x15000AD0` to `0x15001460`).

The object contains a 160-byte `.rodata` section: the three tables (156 bytes,
thirty-nine word relocations against `.text`) followed by four zero bytes of
16-byte section alignment. The ROM word at `0x80091AEC` is also zero.

The mapping in `config/game/us-rodata.ld` places this section at `0x80091A50`
as informational data with `SUBALIGN(4)`, an exact 160-byte size assertion and
a 156-byte payload-size symbol, so the verifier compares the relocated payload
and checks that the alignment bytes are zero; `config/data/us.json` records the
owner. It ends at `0x80091AF0`. Before it, the MP3 decoder `.data` ends at
`0x80091A20`, followed by the 16 zero bytes of the MP3 `main.o`'s `.data`
([record](../libraries/libultrare_us_mp3_stream_reconstruction.md#data-section-the-call-count-2026-12-25))
and a five-word table at
`0x80091A30` whose targets (`0x150001AC` to `0x150001C4`) belong to code before
this unit. After it, `D_80091AF0` (words `15000`, `10000`, `20000`, `30000`, ...)
is loaded by this unit's `func_15001A08`, and `D_80091C04` by `func_15001970`,
both through `extern` declarations; they stay external references and are not
owned by this mapping. If either is later defined in
this unit, the unit's `.rodata` grows and this mapping's extent assertion must
change. No padding is added and no verification rule is changed.

The unit's remaining `GLOBAL_ASM` listings (`func_15001460`, `func_15001A08`,
`func_15002248`, `func_150028BC`) contain no jump-table references. Focused
matching, source-unit integration and clean batch verification remain separate
required checks.

# US GAME complete literal pools

[Data layout index](README.md)

These units still read some of their own literals through `extern f32` names. Each
name is now the literal in the function that loads it, so the object's whole
`.rodata` is one contiguous range with one placement. The rows give the current
extents; where a unit's own record names smaller or split extents, this table
supersedes them. No layout in `scripts/split_game_rodata.py` is needed for a
unit listed here.

A word qualifies when only one unit's code reads it and no other placement
holds it. A unit is listed only when all of its words, compiled in source
order with the literals and switch tables it already owned, equal one ROM range.

| Unit | Extent | Size | Bytes added | Former placements |
| --- | --- | --- | --- | --- |
| `game_36680` | `0x80095B78`-`0x80095BDC` | 0x64 | 36 | 1 |
| `game_44A90` | `0x800968B0`-`0x800968B4` | 0x4 | 4 | 0 |
| `game_48FD0` | `0x80096960`-`0x8009699C` | 0x3C | 4 | 1 |
| `game_49D30` | `0x800969C0`-`0x80096A20` | 0x60 | 28 | 6 |
| `game_58F80` | `0x80096DE0`-`0x80096F40` | 0x160 | 24 | 6 |
| `game_75FC0` | `0x80099070`-`0x80099078` | 0x8 | 8 | 0 |
| `actor_and_player_updates` | `0x800991A8`-`0x80099204` | 0x5C | 48 | 1 |
| `actor_script_commands` | `0x8009A13C`-`0x8009A210` | 0xD4 | 16 | 7 |
| `actor_expressions` | `0x8009B8A0`-`0x8009B8A4` | 0x4 | 4 | 0 |
| `hud_gauges_timer_and_radar` | `0x8009DD04`-`0x8009DE94` | 0x190 | 4 | 8 |
| `game_CDE80` | `0x8009F5A0`-`0x8009F674` | 0xD4 | 8 | 1 |
| `game_DC6B0` | `0x8009F7B8`-`0x8009F804` | 0x4C | 48 | 2 |
| `game_DDB60` | `0x8009F820`-`0x8009F860` | 0x40 | 64 | 0 |
| `game_DDF10` | `0x8009F870`-`0x8009F898` | 0x28 | 4 | 1 |
| `game_E3900` | `0x8009FCCC`-`0x8009FCE8` | 0x1C | 28 | 0 |
| `game_E4FF0` | `0x8009FD54`-`0x8009FDA4` | 0x50 | 48 | 1 |
| `game_E5E90` | `0x8009FDB0`-`0x8009FDD4` | 0x24 | 36 | 0 |
| `game_EC420` | `0x800A0110`-`0x800A01B4` | 0xA4 | 108 | 2 |
| `game_F15D0` | `0x800A03AC`-`0x800A03E4` | 0x38 | 12 | 1 |
| `game_F3270` | `0x800A0410`-`0x800A0444` | 0x34 | 40 | 2 |
| `game_F3BA0` | `0x800A0450`-`0x800A0484` | 0x34 | 40 | 2 |
| `game_FB600` | `0x800A07FC`-`0x800A0804` | 0x8 | 4 | 1 |
| `game_FBBF0` | `0x800A0820`-`0x800A082C` | 0xC | 12 | 0 |
| `game_100810` | `0x800A09E8`-`0x800A0A2C` | 0x44 | 20 | 2 |
| `game_1028F0` | `0x800A0A3C`-`0x800A0ACC` | 0x90 | 28 | 1 |
| `game_103BE0` | `0x800A0ACC`-`0x800A0AD8` | 0xC | 12 | 0 |
| `game_105FC0` | `0x800A0B40`-`0x800A0BE0` | 0xA0 | 20 | 1 |
| `game_10BC70` | `0x800A0D58`-`0x800A0D60` | 0x8 | 4 | 1 |
| `game_113D60` | `0x800A1190`-`0x800A13E8` | 0x258 | 112 | 5 |
| `game_1188E0` | `0x800A14DC`-`0x800A1500` | 0x24 | 12 | 1 |
| `game_119370` | `0x800A154C`-`0x800A1568` | 0x1C | 28 | 0 |
| `game_11C2B0` | `0x800A1814`-`0x800A1824` | 0x10 | 8 | 1 |
| `game_122B60` | `0x800A1B3C`-`0x800A1B70` | 0x34 | 36 | 1 |
| `game_123FB0` | `0x800A1B98`-`0x800A1BA4` | 0xC | 12 | 0 |
| `game_124260` | `0x800A1BB0`-`0x800A1BBC` | 0xC | 8 | 1 |
| `game_124920` | `0x800A1BC0`-`0x800A1BF8` | 0x38 | 4 | 1 |
| `game_129EE0` | `0x800A1F14`-`0x800A1F30` | 0x1C | 28 | 0 |
| `game_12A460` | `0x800A1F30`-`0x800A1F6C` | 0x3C | 60 | 0 |
| `game_12B250` | `0x800A1F94`-`0x800A1FA8` | 0x14 | 20 | 0 |
| `game_12B7D0` | `0x800A1FEC`-`0x800A1FF8` | 0xC | 4 | 1 |
| `game_12BD10` | `0x800A2030`-`0x800A2050` | 0x20 | 20 | 1 |
| `game_12C1E0` | `0x800A2110`-`0x800A2130` | 0x20 | 16 | 1 |
| `game_12F400` | `0x800A228C`-`0x800A2340` | 0xB4 | 4 | 1 |
| `game_12FDD0` | `0x800A2340`-`0x800A2344` | 0x4 | 4 | 0 |
| `game_130B40` | `0x800A2358`-`0x800A236C` | 0x14 | 20 | 0 |
| `game_131F30` | `0x800A23AC`-`0x800A2404` | 0x58 | 52 | 2 |
| `game_133190` | `0x800A2410`-`0x800A2428` | 0x18 | 8 | 1 |
| `game_157840` | `0x800A3650`-`0x800A369C` | 0x4C | 32 | 2 |
| `game_15D730` | `0x800A37FC`-`0x800A3854` | 0x58 | 16 | 1 |
| `game_15F680` | `0x800A3868`-`0x800A3874` | 0xC | 12 | 0 |
| `game_168A90` | `0x800A4A74`-`0x800A4A98` | 0x24 | 36 | 0 |
| `game_169510` | `0x800A5184`-`0x800A51C4` | 0x40 | 12 | 1 |
| `game_173D40` | `0x800A56D0`-`0x800A5754` | 0x84 | 20 | 5 |
| `game_177B50` | `0x800A57B0`-`0x800A5894` | 0xE4 | 72 | 2 |
| `game_179F30` | `0x800A59AC`-`0x800A5E60` | 0x4B4 | 52 | 7 |
| `game_17CAF0` | `0x800A5FF0`-`0x800A6030` | 0x40 | 44 | 1 |
| `game_185560` | `0x800A6070`-`0x800A6074` | 0x4 | 4 | 0 |
| `game_1861B0` | `0x800A63A0`-`0x800A63A4` | 0x4 | 4 | 0 |
| `game_1865D0` | `0x800A63A4`-`0x800A6420` | 0x7C | 80 | 2 |
| `colourframebuffer` | `0x800A6674`-`0x800A6684` | 0x10 | 16 | 0 |
| `game_1BC650` | `0x800A7B68`-`0x800A8008` | 0x4A0 | 24 | 1 |
| `game_1BDC20` | `0x800A8014`-`0x800A8024` | 0x10 | 16 | 0 |
| `game_1BF090` | `0x800A80E8`-`0x800A8160` | 0x78 | 20 | 1 |
| `game_1C1150` | `0x800A8258`-`0x800A870C` | 0x4B4 | 16 | 11 |
| `characterflamethrower` | `0x800A8AA4`-`0x800A8B74` | 0xD0 | 128 | 2 |
| `game_1CBE20` | `0x800A8CC0`-`0x800A8CDC` | 0x1C | 20 | 1 |
| `wake_trails` | `0x800A8CE0`-`0x800A8D04` | 0x24 | 16 | 1 |
| `game_1CDEC0` | `0x800A8D10`-`0x800A8D1C` | 0xC | 12 | 0 |
| `sparks_and_particle_streams` | `0x800A8D20`-`0x800A8D3C` | 0x1C | 12 | 1 |
| `game_1D4E00` | `0x800A8DE0`-`0x800A8DE4` | 0x4 | 4 | 0 |
| `game_1D6E80` | `0x800A8F74`-`0x800A9014` | 0xA0 | 144 | 2 |
| `game_1DC980` | `0x800AA0E4`-`0x800AA0E8` | 0x4 | 4 | 0 |
| `game_1DF510` | `0x800AA380`-`0x800AA390` | 0x10 | 16 | 0 |
| `holtenrope` | `0x800AA390`-`0x800AA3CC` | 0x3C | 8 | 3 |
| `game_1E26F0` | `0x800AA418`-`0x800AA42C` | 0x14 | 4 | 1 |
| `projectile_and_linked_trails` | `0x800AA470`-`0x800AA488` | 0x18 | 16 | 2 |
| `game_1E58B0` | `0x800AA4C8`-`0x800AA4DC` | 0x14 | 4 | 1 |
| `game_1EB6C0` | `0x800AA89C`-`0x800AA8B0` | 0x14 | 4 | 1 |
| `game_1EBD00` | `0x800AA8DC`-`0x800AA8E0` | 0x4 | 4 | 0 |
| `game_1EC390` | `0x800AA8E4`-`0x800AA930` | 0x4C | 72 | 1 |
| `game_1ED0F0` | `0x800AA97C`-`0x800AA9C8` | 0x4C | 32 | 1 |
| `game_1F3780` | `0x800AABF8`-`0x800AAC24` | 0x2C | 32 | 1 |
| `game_1FA770` | `0x800AAFB4`-`0x800AAFF0` | 0x3C | 12 | 1 |
| `game_1FC830` | `0x800AB020`-`0x800AB0A8` | 0x88 | 8 | 3 |
| `game_200930` | `0x800AB170`-`0x800AB248` | 0xD8 | 8 | 4 |
| `game_203E20` | `0x800AB25C`-`0x800AB278` | 0x1C | 28 | 0 |
| `game_204310` | `0x800AB278`-`0x800AB27C` | 0x4 | 4 | 0 |
| `game_204660` | `0x800AB2DC`-`0x800AB2F4` | 0x18 | 24 | 0 |
| `game_2062D0` | `0x800AB43C`-`0x800AB4F8` | 0xBC | 132 | 4 |
| `game_209B50` | `0x800AB500`-`0x800AB544` | 0x44 | 32 | 2 |

90 units, 2,424 bytes added. The list had 92 rows when it was written:
`game_113D60` (`0x800A12F8`-`0x800A1340`, 64 bytes added, 1 former placement),
`game_114B80` (`0x800A1350`-`0x800A1378`, 32, 2) and `game_115F30`
(`0x800A137C`-`0x800A13E8`, 16, 2) are one unit since their
[merge](../boundaries/game/families/game_raw_actor_classification_emitter.md#merged-object-at-0xe68b00xe9890),
and its row gives the merged object's whole `.rodata`, tables included.

## Verification

For every unit, the compiled object was compared with the checksum-validated
US ROM: each `.text` word with its relocations resolved at the placements
above equals the original code, and each `.rodata` and `.data` word equals the
GAME data image.

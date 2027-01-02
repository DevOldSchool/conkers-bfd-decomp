# US game rodata literal sub-pools

Twelve functions reached full-span US `CURRENT (0)` once their `extern f32`
rodata symbols became C float literals: `func_1505F188` (actor_movement_combat_and_animation),
`func_1513A48C` and `func_1513A5E0` (effects/blood), `func_15194408`
(game_1C1150), `func_1503B708` (actor_look_targets), `func_15064B94` (game_90840) and six
conker_ground_effects emitters. Each literal pool lies in ROM apart from the unit's existing
reviewed rodata, so mapping the unit's single `.rodata` at one address would
misplace it. `scripts/split_game_rodata.py` now also accepts literal-pool
ranges and splits these three objects. Their compiled `.rodata` holds the
existing tables or pool first, then the new pool, in function order.

## Splitter extension

A `LAYOUTS` range is either a jump table `(offset, size, HI16 site, LO16
site)` or a literal pool `(offset, size)`. Ranges must tile the object's
`.rodata` from offset 0. Bytes after the last range must be zero. Table
ranges keep every earlier check: one reviewed dispatch per table, exact
addends and full `R_MIPS_32` text-pointer coverage.

A pool needs no data relocations. A `.rel.rodata` entry inside one stops the
build, and a literal-only unit may have no `.rel.rodata` at all. The splitter
reads each pool's instruction sites from `.rel.text` instead of a stored list.
An LO16 site belongs to the pool that contains its word-aligned addend. Each
preceding HI16 site, whose addend must be 0, joins the next LO16, following the
REL pairing rule. An LO16 that reuses an earlier `lui` must stay in that `lui`'s
pool. Any other reference, an addend outside every pool, or an unpaired HI16
stops the build.

Each site is rebound to the range's linker-defined
`__game_rodata_<unit>_<offset>_base` (runtime address minus object offset).
Instruction words, addends, `.text` and file offsets of untouched sections do
not change.

`verify_game_rodata.py` is unchanged. Each sub-pool section has the exact
payload size and an exact linker `ASSERT`, so it needs no `_payload_size`
symbol. The verifier compares the full linked section with the
checksum-validated US ROM.

## Named `const` ranges (2026-12-24)

A third kind of range, `(offset, size, 'const')`, holds the tables and strings
a unit's source defines. The compiler writes them before every literal of the
object, in source order, so in the compiled object they come first; in the ROM
they stand where the original objects had them. The splitter moves each run
of named objects to its own section with its names; references to the names
are relocated against the names and need no change.

What a `const` range may hold is narrow, because the tool cannot see where an
unnamed object begins or ends. Every range holds at least one named object
and no relocated word (the compiler puts pointer tables in `.data`; a jump
table is a table range). A reference to an unnamed object, a string or a
static table, is relocated against the section; its addend can lie before
the object (`table[i - 1]`) and a range boundary could cut the object, so
such references are accepted only in a unit with a single `const` range. With
two or more, every `const` object needs a name. A pointer in `.data` to an
unnamed `.rodata` object is not supported.

Decided by the coordinating session on 2026-12-24 under the user's mandate,
with these conditions, which the tools enforce where they can:

- a table goes into its unit's layout only if the unit's own functions read
  it, or it is tied to the unit by the alignment or enclosure tests of
  [GAME `.rodata` tables](game_rodata_tables.md); tables only other units read
  go to data-only files;
- the order of the definitions in the C file is the ROM order
  (`linked_aliases.game_rodata_split_placements` refuses `const` runs whose
  ROM addresses do not rise with their offsets, and any two placements that
  overlap);
- every byte of the compiled section is placed or accounted for: the ranges
  must tile the section, a named object must lie wholly inside one `const`
  run, and less than 16 bytes of zero padding may follow the last range (the
  splitter refuses anything else); each placed range is compared with the
  ROM as a whole;
- a unit with such a range holds more than one original object, because a
  table never follows a literal inside one object. Where the objects divide
  is not known for these units; the layout records where each piece stands,
  nothing more. A unit whose tables all stand directly before its first
  literal may be one object, and its row on the tables page says so. So may
  `twin_jets_zone_lights_and_million_display`, whose tables and literals are separated only by the 48 bytes
  of a data-only file that may be its own (its row says what is not shown).

Tests: `tests/test_split_game_rodata.py` (a run keeps its bytes and names; a
name outside a run; a skipped or dropped byte and a tail of 16 zero bytes; a
range with no named object; a relocated word in a range; an unnamed object
reached with two ranges) and `tests/test_game_comparison.py` (runs out of
order, overlapping placements; the order check runs over every layout of the
repository).

## Placements

ROM SHA1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`, game-data base
0x80082B20. The words below were read with `rom_game_data()` from
`scripts/verify_game_rodata.py`.

| Unit | Object offset | Size | Runtime address | Kind | ROM words / SHA-256 |
| --- | --- | --- | --- | --- | --- |
| actor_impact_effects | 0x28 | 0x14 | 0x800A8280 | table, sites 0x78C / 0x794 | `15194440` ×5 |
| actor_impact_effects | 0x3C | 0x28 | 0x800A8294 | pool (func_15194408, func_151945CC) | `3E570A3D 3ECFDF3B 3E99999A` (0.21, 0.406, 0.3), then `4070E000 00000000` (f64 270.0) `40D66666 40151EB8 3F2E147B 408CCCCD 40A9999A` (round-28, [record](game_1c1150_jump_tables.md)) |
| actor_impact_effects | 0x64 | 0x14 | 0x800A82BC | table, sites 0xB40 / 0xB48 | `151947F4` ×5 |
| actor_impact_effects | 0x78 | 0x14 | 0x800A82D0 | table, sites 0xBAC / 0xBB4 | func_15194810 switch (nov14) |
| actor_impact_effects | 0x8C | 0x174 | 0x800A82F0 | table, sites 0xF84 / 0xF8C | func_15194BF0 cases 0x58..0xB4 (nov14) |
| actor_impact_effects | 0x200 | 0x5C | 0x800A8464 | table, sites 0xFC0 / 0xFC8 | func_15194BF0 cases 0..0x16 (nov14) |
| actor_impact_effects | 0x25C | 0x1E8 | 0x800A84C0 | table, sites 0x139C / 0x13A4 | 0x7A targets ([func_15194FF4](game_1c1150_jump_tables.md)) |
| actor_impact_effects | 0x444 | 0x5C | 0x800A86A8 | table, sites 0x13BC / 0x13C4 | 0x17 targets |
| actor_impact_effects | 0x4A0 | 0x4 | 0x800A8704 | pool (func_151951E0) | `45AAAAAB` (5461.3335; round-39) |
| gunfire_and_explosion_effects | 0x0 | 0x18 | 0x800AB170 | table, sites 0x34 / 0x3C | 6 targets (func_151D3480; round-33, [record](game_200930_float_constants.md)) |
| gunfire_and_explosion_effects | 0x18 | 0x48 | 0x800AB188 | pool (func_151D3480, func_151D40D4) | `40BB851E 3F266666`, 3 x `48468400 C7C68400 38D1B717`, `43E08000 3A83126F 461C4000 38D1B717 46A41000 38D1B717` (round-33), then `4622F983` (10430.378; round-45) |
| gunfire_and_explosion_effects | 0x60 | 0x44 | 0x800AB1D4 | pool (func_151D4408, func_151D4794) | 10 words, then `3E4CCCCD 3E560419 3F6A6A66 3F834539 3E989375 3E3851EC 3E051EB9` (round-33, [record](game_200930_float_constants.md)) |
| gunfire_and_explosion_effects | 0xA4 | 0x2C | 0x800AB21C | pool (func_151D5514, func_151D57F8, func_151D5A18) | 9 words, then `3F4F9DB3 38D1B717` (0.81100005, 0.0001; round-28, [record](game_200930_float_constants.md)) |
| windmill_and_cutscene_effects | 0x0 | 0x18 | 0x8009F7B8 | pool (func_150AF328) | `44D44000 38D1B717 3F7870B9 3F82B114 3DC8B43A 3E3020C5` |
| windmill_and_cutscene_effects | 0x18 | 0x4 | 0x8009F7D8 | pool (func_150B0094) | `3F333333` (0.7) |
| pipeexplode | 0x0 | 0x18 | 0x8009F950 | pool (func_150B2740 const tables) | two `s32[3]` id tables `{0, 2, 4}`, `{1, 3, 5}` ([record](effects_pipeexplode_rodata.md); round-35) |
| pipeexplode | 0x18 | 0x4C | 0x8009FB40 | pool (func_150B2740) | 19 words, `4181999A` (16.2) .. `3E99999A` (0.3) ([record](effects_pipeexplode_rodata.md); round-35) |
| bronto_cavern_and_impact_debris | 0x0 | 0x14 | 0x800A0110 | pool (func_150BF21C) | `3D4CCCCD 44BB8000 3E4CCCCD 3ECCCCCD 3F8CCCCD` ([record](game_ec420_float_constants.md)) |
| bronto_cavern_and_impact_debris | 0x14 | 0x24 | 0x800A014C | pool (func_150C01DC) | nine words, 0.26200002 once ([record](game_ec420_float_constants.md); round-24) |
| attachment_trail | 0x0 | 0x1C | 0x800A09E8 | pool (func_150D3360) | seven words ([record](game_100810_float_constants.md); round-27) |
| attachment_trail | 0x1C | 0x14 | 0x800A0A18 | pool (func_150D4D58) | `43360B61 3F4E147C 3E645A1D 3F256042 BF4B4396` (round-28) |
| camera_obstacle_scan | 0x0 | 0x24 | 0x800A3650 | pool (func_1512A390) | `C61C4000` ×5, `461C4000`, `C61C4000` ×2, `3F59999A` (-10000.0, 10000.0, 0.85; round-44, [record](game_157840_float_constant.md)) |
| camera_obstacle_scan | 0x24 | 0x8 | 0x800A3674 | pool (func_1512AD54, func_1512B1B8) | `3F99999A 3D4CCCCD` (1.2, 0.05; grown in round-45, [record](game_157840_float_constant.md)) |
| joint_strands_and_ground_tracks | 0x0 | 0x28 | 0x800AB028 | pool (func_151CFA4C) | `3F2624DE BFC4FDF4 3F049BA6 418770A4 41373333 C11E0419 419E0419 3F4CCCCD 3ECCCCCD 43BB8000` ([record](game_1fc830_float_constants.md); round-36) |
| joint_strands_and_ground_tracks | 0x28 | 0x1C | 0x800AB050 | pool (func_151D014C) | `3E2AAAAB 3CA3D70A 3F19999A 3F19999A 3F060A92 43AAAAAB 3E2AAAAB` ([record](game_1fc830_float_constants.md)) |
| joint_strands_and_ground_tracks | 0x44 | 0x3C | 0x800AB06C | pool (func_151D09A8) | fifteen words, unchanged ([record](game_1fc830_float_constants.md)) |
| actor_mark_8_and_drips_4 | 0x0 | 0x4 | 0x800A041C | pool (func_150C60D8) | `3E4CCCCD` (0.2, [record](game_burst_velocity_literals.md)) |
| actor_mark_8_and_drips_4 | 0x4 | 0x8 | 0x800A043C | pool (func_150C6460) | `46CCCCCD 3E6C8B44` (26214.4, 0.231) |
| actor_mark_9_and_drips_5 | 0x0 | 0x4 | 0x800A045C | pool (func_150C6A08) | `3E4CCCCD` (0.2) |
| actor_mark_9_and_drips_5 | 0x4 | 0x8 | 0x800A047C | pool (func_150C6D90) | `46CCCCCD 3E6C8B44` (26214.4, 0.231) |
| actor_splashes_and_wakes | 0x0 | 0xC | 0x800A8FE0 | pool (func_151AADF8) | `C6147000 46CCCCCD 3E6C8B44` (-9500, 26214.4, 0.231) |
| actor_splashes_and_wakes | 0xC | 0x4 | 0x800A8FF4 | pool (func_151AB3A4) | `3E4CCCCD` (0.2, [record](game_burst_velocity_literals.md)) |
| liquid_effects | 0x0 | 0x10 | 0x800AB470 | pool (func_151DA08C) | `3E4CCCCD 3DCCCCCD 3E4CCCCD 3DCCCCCD` (0.2, 0.1 ×2; round-23) |
| liquid_effects | 0x10 | 0x18 | 0x800AB480 | pool (func_151DA368) | `3E19999A 3DCCCCCD 43EB8000 461DE800 38D1B717 3A83126F` |
| liquid_effects | 0x28 | 0x4 | 0x800AB49C | pool | `3F8CCCCD` (1.1, [record](game_2062d0_float_constant.md)) |
| liquid_effects | 0x2C | 0xC | 0x800AB4B4 | pool (func_151DB5D0) | `3D4CCCCD 3CF5C28F 3D4CCCCD` (0.05, 0.03, 0.05; round-35) |
| holtenrope | 0x0 | 0xC | 0x800AA394 | pool (func_151B3A7C) | `3DE38E39 3DE38E39 3DE38E39` (1/9 ×3; round-24) |
| holtenrope | 0xC | 0xC | 0x800AA3A0 | pool (func_151B3CF0) | `38D1B717 40490FDB 3EB2B8C3` |
| holtenrope | 0x18 | 0x1C | 0x800AA3B0 | pool (func_151B3FDC, func_151B42A4, points) | `38D1B717 3EB2B8C3` + `38D1B717 3EB2B8C3 3EB2B8C3` + `3DCCCCCD 435E38E4` (round-37; [record](holtenrope_float_constants.md)) |
| characterflamethrower | 0x0 | 0x48 | 0x800A8AB0 | pool (func_15198110, func_151987CC, func_15199C34, func_1519A9A4, func_1519B4B8) | `46C46200 45D26800 3F53F7CF 3F40C49C BC449BA6 41F0B96F 4192D784 407D8D26 403AD3CC 4101DD62 3F4CCCCD 451C4000 3D03126F C61C4000 467FFC00 41C1C87A 405C3079 469C4000` (11 func_15198110 flame constants, 2500.0, 0.032, -10000.0, 16383.0, 24.222889, 3.4404585, 20000.0; [record](characterflamethrower_float_constants.md); round-24, grown round-27/33/35/36) |
| characterflamethrower | 0x48 | 0x8 | 0x800A8AFC | pool (func_1519C9C4) | `3DCCCCCD 3D4CCCCD` ([record](characterflamethrower_float_constants.md)) |
| actor_start_effects | 0x0 | 0x2EC | 0x800A59AC | table, sites 0x14 / 0x1C | 187 targets (func_1514CA80, [record](game_179f30_jump_tables.md); round-23) |
| actor_start_effects | 0x2EC | 0xD8 | 0x800A5C98 | table, sites 0x200 / 0x208 | 54 targets (func_1514CA80; round-23) |
| actor_start_effects | 0x3C4 | 0x4C | 0x800A5D70 | table, sites 0x518 / 0x520 | 19 targets (func_1514CA80; round-23) |
| actor_start_effects | 0x410 | 0x28 | 0x800A5DBC | table, sites 0x598 / 0x5A0 | 10 targets (func_1514CA80; round-23) |
| actor_start_effects | 0x438 | 0x10 | 0x800A5DF4 | pool (func_1514D64C) | `358637BD 3F4CCCCD 3F19999A 358637BD` ([record](game_179f30_float_constants.md)) |
| actor_start_effects | 0x448 | 0x28 | 0x800A5E20 | table, sites 0x1FB4 / 0x1FBC | unchanged (func_1514EA1C, [record](manual_batch_jump_tables.md)) |
| actor_start_effects | 0x470 | 0x10 | 0x800A5E48 | pool (func_1514EECC) | `3E19999A 3F333333 3ECCCCCD 358637BD` ([record](game_179f30_float_constants.md); round-24) |
| actor_animation_events | 0x0 | 0x204 | 0x80099A30 | named `const` objects | tables defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| actor_animation_events | 0x204 | 0x18 | 0x80099C34 | pool (func_1506B078 to func_1506BF5C) | `3BA3D70A 3E4CCCCD C61C4000 C4DAC000 3DCCCCCD C61C4000` (0.005, 0.2, -10000.0, -1750.0, 0.1, -10000.0): one word each of `func_1506B078`, `func_1506B634`, `func_1506B740`, `func_1506BDE8`, `func_1506BE54` and `func_1506BF5C`; extern reads until 2026-12-24 |
| actor_animation_events | 0x21C | 0x44 | 0x80099C4C | table, sites 0x1A9C / 0x1AA4 | 17 targets (func_1506C460; [record](game_981e0_constructor_literal_pool.md)) |
| actor_animation_events | 0x260 | 0x8 | 0x80099C90 | pool (func_1506C460) | two words ([record](game_981e0_constructor_literal_pool.md)) |
| actor_animation_events | 0x268 | 0x40 | 0x80099C98 | table, sites 0x205C / 0x2064 | 16 targets (func_1506C460; [record](game_981e0_constructor_literal_pool.md)) |
| actor_animation_events | 0x2A8 | 0x10 | 0x80099CD8 | pool (func_1506CE6C) | `43A18000 42652EE0 BE6EE632 3E083127` ([record](game_981e0_constructor_literal_pool.md); round-38) |
| actor_animation_events | 0x2B8 | 0x48 | 0x80099CE8 | table, sites 0x23CC / 0x23D4 | 18 targets (func_1506CE6C; round-38) |
| actor_animation_events | 0x300 | 0x24 | 0x80099D30 | pool (func_1506CE6C to func_1506DC10) | `400CCCCD 40533333 4019999A 44144000 43360B61` (`func_1506CE6C`, round-38), then `3F8CCCCD 3C23D70A C61C4000 C61C4000` (1.1, 0.01, -10000.0 twice): one word each of `func_1506D2E8`, `func_1506D584`, `func_1506D6B4` and `func_1506DC10`, extern reads until 2026-12-24 |
| actor_animation_events | 0x324 | 0x38 | 0x80099D54 | table, sites 0x3170 / 0x3178 | 14 targets (func_1506DE84; [record](game_981e0_constructor_literal_pool.md)) |
| actor_animation_events | 0x35C | 0x1C4 | 0x80099D8C | pool (func_1506DE84 to func_150727AC) | 113 words: the 0x10C bytes of `func_1506DE84` to `func_1506F54C` ([record](game_981e0_constructor_literal_pool.md)); `4424C000 C42A4000 43AC8000 4020C49C 4065C290` (`func_1506F8F0`, `func_1506FA90`, `func_1506FD30`, `func_15070300` twice); the 32 words of `func_15070898` from `0x80099EAC` ([record](game_981e0_constructor_literal_pool.md)); `455A8000 3F333333 BF7A5E36 3E86A7F0 3DC49BA6 3D8F5C29 41AF22D1 C59C4000 3DCCCCCD` (`func_15070D24`, `func_15071888`, `func_15071B18` five times, `func_15071FDC`, `func_150727AC`). The 14 words at `0x80099E98`-`0x80099EA8` and `0x80099F2C`-`0x80099F4C` were extern reads until 2026-12-24 |
| actor_animation_events | 0x520 | 0x18 | 0x80099F50 | table, sites 0x7E58 / 0x7E60 | 6 targets (func_15072B44; [record](game_981e0_constructor_literal_pool.md)) |
| actor_animation_events | 0x538 | 0x12C | 0x80099F68 | table, sites 0x7EC0 / 0x7EC8 | 75 targets (func_15072B44; [record](game_981e0_constructor_literal_pool.md)) |
| actor_animation_events | 0x664 | 0x80 | 0x8009A094 | pool (func_15072F10 to func_15074F48) | 32 words: `459C4000` (`func_15072F10`), `43360B61` (`func_15073118`), fifteen words of `func_1507342C` (`0x8009A09C`-`0x8009A0D4`), `47C35000` (`func_15073A50`), `43360B61 3C23D70A 3FACCCCD` (182.04445, 0.01, 1.35; `func_15073FA0`), `3E4CCCCD 3E99999A 44BB8000 3E99999A 44A28000 3CA3D70A` (0.2, 0.3, 1500.0, 0.3, 1300.0, 0.02; `func_15074A94`), `3DCCCCCD` (`func_15074B7C`), `4222F983` (`func_15074C80`), `C5251000 453DF000 3CF5C28F` (`func_15074F48`); extern reads until 2026-12-24. The three zero words `0x8009A114`-`0x8009A11F` after it are read by no code and are not placed |
| camera_swim_and_follow | 0x0 | 0x1C | 0x800A3480 | pool (func_15122440) | 0.017453292, 1.5707964, 999.0, 0.017453292, 2.2, 2.2, 0.15; literals since 2026-12-24 |
| camera_swim_and_follow | 0x1C | 0x4 | 0x800A34A0 | pool (func_15122980) | 0.017453292; literal since 2026-12-24 |
| cutscene_sprays_and_projectile_effects | 0x0 | 0x64 | 0x800A0230 | pool (func_150C1F60 to func_150C2898) | 25 words; literals since 2026-12-24 ([record](game_ef410_float_constants.md)) |
| cutscene_sprays_and_projectile_effects | 0x64 | 0x78 | 0x800A02A0 | pool (func_150C29F0, func_150C2C00, func_150C308C) | 30 words: 8 former extern reads, the 20 of `func_150C2C00`, 2 former extern reads ([record](game_ef410_float_constants.md)) |
| cutscene_sprays_and_projectile_effects | 0xDC | 0x1C | 0x800A0320 | pool (func_150C3574, func_150C3994, func_150C3D5C) | 7 words; literals since 2026-12-24 ([record](game_ef410_float_constants.md)) |
| effects_sfx_w1_bee_cavern | 0x0 | 0x8 | 0x800A0000 | pool (func_150BDF0C) | `40820C4A 4020D4FE` (4.064, 2.513); literals since 2026-12-24 |
| effects_sfx_w1_bee_cavern | 0x8 | 0x3C | 0x800A0068 | pool (func_150BE2E8, func_150BE494) | 15 words: `3E03126F` (0.128; `func_150BE2E8`, [form](game_rodata_extern_float_literals.md#words-that-needed-another-source-form)), then the 14 of `func_150BE494`; literals since 2026-12-24 |
| respawn_points_and_stats | 0x0 | 0x8 | 0x8009D960 | pool | literals since 2026-12-24 ([record](game_rodata_extern_float_literals.md)) |
| respawn_points_and_stats | 0x8 | 0x30 | 0x8009D970 | table, sites 0x9CC / 0x9D4 | twelve setter targets |
| respawn_points_and_stats | 0x38 | 0x1C | 0x8009D9A0 | table, sites 0xC74 / 0xC7C | seven selector targets |
| camera_follow_and_face | 0x0 | 0x4 | 0x800A3460 | pool | literals since 2026-12-24 ([record](game_rodata_extern_float_literals.md)) |
| camera_follow_and_face | 0x4 | 0x10 | 0x800A3470 | pool | literals since 2026-12-24 ([record](game_rodata_extern_float_literals.md)) |
| shed_pieces_and_edge_trails | 0x0 | 0xAC | 0x8009FE90 | pool | literals since 2026-12-24 ([record](game_rodata_extern_float_literals.md)) |
| shed_pieces_and_edge_trails | 0xAC | 0x18 | 0x8009FFD0 | pool | literals since 2026-12-24 ([record](game_rodata_extern_float_literals.md)) |
| cutscene_tracks | 0x0 | 0x4 | 0x800969C0 | pool (func_1501D044) | `4479C000` (999.0) |
| cutscene_tracks | 0x4 | 0x4 | 0x800969CC | pool (func_1501EC38) | `C61C3C00` (-9999.0; round-32) |
| cutscene_tracks | 0x8 | 0x4 | 0x800969D0 | pool (func_1501F72C) | `3C23D70A` (0.01) |
| cutscene_tracks | 0xC | 0x20 | 0x800969E0 | pool (func_15020388, func_15020878, func_15020EC4) | `3C23D70A 3C23D70A 3C23D70A` (0.01 ×3; round-32) then `3C23D70A` (0.01, func_15020878; round-42) then `C61C3C00 3C23D70A 3C23D70A 3C23D70A` (-9999.0, 0.01 ×3, func_15020EC4; round-44) |
| cutscene_tracks | 0x2C | 0x10 | 0x80096A00 | pool (func_1502178C) | `C61C3C00 C61C4000 3C23D70A 43360B61` (-9999.0, -10000.0, 0.01, 182.04445; round-33) |
| cutscene_tracks | 0x3C | 0x8 | 0x80096A14 | pool (func_15022024, func_15022BA4) | `C61C3C00 3C8EFA35` (-9999.0; round-24; 0.017453292 degrees-to-radians; round-36) |
| actor_water_state_and_bubbles | 0x0 | 0x20 | 0x800A63C4 | pool (func_15159C08) | 8 words ([record](game_1865d0_float_constants.md); round-23) |
| actor_water_state_and_bubbles | 0x20 | 0xC | 0x800A6414 | pool (func_1515AB88) | `3DA3D70A 3DCCCCCD 3E19999A` (unchanged) |
| twin_jets_zone_lights_and_million_display | 0x0 | 0x70 | 0x800A1CC0 | named `const` objects and the initializer of one local array | six tables (0x60) and the `kinds` initializer of `func_150FAE18` (0x10), defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| twin_jets_zone_lights_and_million_display | 0x70 | 0x64 | 0x800A1D60 | pool (func_150F9BB0, func_150FA1B8, func_150FA520, func_150FAAEC, func_150FB188) | 25 words ([record](game_127060_float_constants.md)); the unit's whole literal pool, unchanged |
| patch_drips_fade_and_flash | 0x0 | 0x30 | 0x800A0F70 | named `const` objects | two tables of two points, defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| patch_drips_fade_and_flash | 0x30 | 0x24 | 0x800A0FB4 | pool (func_150E0348, func_150E03F8, func_150E05F8) | 9 words ([record](game_10d7b0_float_constants.md)); the unit's whole literal pool |
| conker_ground_effects | 0x0 | 0x14 | 0x800A56D0 | pool (func_15146970 `const s32 ids[5]`) | `0000401D`..`00004021` ([record](game_173d40_switch_table.md); round-23) |
| conker_ground_effects | 0x14 | 0x24 | 0x800A56E4 | table, sites 0xFC / 0x104 | 9 targets (func_15146970; round-23) |
| conker_ground_effects | 0x38 | 0x18 | 0x800A5708 | pool (func_15146A98) | `3CCCCCCC 3CA30553 40FF3B65 BECE5605 3E916873 3F741BDA` |
| conker_ground_effects | 0x50 | 0x8 | 0x800A5728 | pool (func_15146D60) | `3C40C0C1 3F360B61` (0.011764706, 0.7111111) |
| conker_ground_effects | 0x58 | 0x18 | 0x800A573C | pool (func_15147318, func_15147478, func_151475D8) | `3BFC0FC1 3F360B61` ×3 |
| electric_danger_zones | 0x0 | 0xC | 0x800A23B4 | pool (func_151050B0) | `3D23D70B 3D8F5C29 3EA66667` (0.040000003, 0.07, 0.32500002) |
| electric_danger_zones | 0xC | 0x18 | 0x800A23EC | pool (func_151058B4) | `3AAA64C3 3AF9096B 40ECCCCC 4122147B 3FBE3540 C043126F` |
| ground_effects_and_render_helpers | 0x0 | 0x18 | 0x800A5200 | named `const` objects | tables defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| ground_effects_and_render_helpers | 0x18 | 0x1A4 | 0x800A5480 | named `const` objects | tables defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| ground_effects_and_render_helpers | 0x414 | 0x8 | 0x800A5470 | pool (func_15142180) | `3DDD2F1B 3E51EB86` (0.108, 0.20500001); extern reads until 2026-12-24. The two zero words `0x800A5478` and `0x800A547C` after it, up to the tables at `0x800A5480`, are read by no code and are not placed |
| ground_effects_and_render_helpers | 0x41C | 0x8 | 0x800A5624 | pool (func_15142A80, func_15142B44) | `3E2AAAAB 3E2AAAAB` (1/6, one word each); extern reads until 2026-12-24 |
| ground_effects_and_render_helpers | 0x43C | 0x4 | 0x800A5644 | pool (func_151432BC) | `3F360B61` (0.7111111); extern read until 2026-12-24 |
| ground_effects_and_render_helpers | 0x48C | 0x38 | 0x800A5694 | pool (func_15144598 to func_1514672C) | 14 words: `40490FDB` (`func_15144598`), `40490FDB 3F860A92` (`func_1514462C`), `40C90FDB` (`func_1514470C`, owned since round-34), `40C90FDB` (`func_15144B68`), `40490FDB 40C90FDB` (`func_15144C8C`), `45BB8000` (`func_15144CEC`), `3C8EFA35 38C90FDB` (`func_15145740`, round-45), `42652EE0 42652EE0` (`func_15145974`), `46985800 C6147000` (`func_1514672C`); the eleven words outside the two owned pools were extern reads until 2026-12-24. The zero word `0x800A56CC` after it is read by no code and is not placed |
| hud_gauges_timer_and_radar | 0x0 | 0x18 | 0x8009DD04 | pool (func_1508F0D4) | `3F59999A BDCCCCCD 3C23D70A 3DCCCCCD 3CF5C28F 3CF5C28F` ([record](game_bc510_float_constants.md); round-32) |
| hud_gauges_timer_and_radar | 0x18 | 0x8 | 0x8009DD20 | pool (func_15090630) | `BE4CCCCD 3E4CCCCD` (-0.2, 0.2; unchanged) |
| hud_gauges_timer_and_radar | 0x20 | 0x18 | 0x8009DD28 | pool (func_1509093C) | `3CA3D70A 404CCCCD 3E4CCCCD 3E4CCCCD 3F19999A 3E4CCCCD` (0.02, 3.2, 0.2, 0.2, 0.6, 0.2; former externs `D_8009DD28`-`D_8009DD3C`; [record](game_bc510_float_constants.md); round-45) |
| hud_gauges_timer_and_radar | 0x38 | 0xC | 0x8009DD40 | pool (func_150911F4) | `4081999A 4426C000 C4D08000` (4.05, 667.0, -1668.0; [record](game_bc510_float_constants.md); round-37) |
| hud_gauges_timer_and_radar | 0x44 | 0xE4 | 0x8009DD4C | table, sites 0x310C / 0x3114 | 57 targets (func_150918EC cases 0x9..0x41; [record](game_bc510_float_constants.md); round-45) |
| hud_gauges_timer_and_radar | 0x128 | 0x3C | 0x8009DE30 | table, sites 0x3750 / 0x3758 | 15 targets (func_150918EC cases 0x30..0x3E; [record](game_bc510_float_constants.md); round-45) |
| hud_gauges_timer_and_radar | 0x164 | 0x10 | 0x8009DE6C | pool (func_150918EC) | `3C54FDF4 3FC7AE14 4059999A 40666666` (0.013, 1.56, 3.4, 3.6; former externs `D_8009DE6C`-`D_8009DE78`; round-45) |
| hud_gauges_timer_and_radar | 0x174 | 0x18 | 0x8009DE7C | pool (func_15093B58) | `3C5D2F1A 3FAA1CAD 3CA5E354 3F5BA5E4 3F952F24 3C8EFA2E` ([record](game_bc510_float_constants.md); round-45) |
| actor_spawning_and_shots | 0x0 | 0x4 | 0x8009CBE0 | pool (func_15081690) | `4B18967F` (9999999.0); extern read until 2026-12-24 |
| actor_spawning_and_shots | 0x4 | 0x44 | 0x8009CBE4 | table, sites 0x850 / 0x858 | 17 targets (func_15081E78; [record](automation_jump_tables.md#func_15081e78-table-and-literal-in-game_aeb40); round-32) |
| actor_spawning_and_shots | 0x48 | 0x4 | 0x8009CC28 | pool (func_15081E78) | `43360B61` (182.04445) |
| actor_spawning_and_shots | 0x4C | 0x10 | 0x8009CC30 | pool (func_150825C0) | `48CE4C80 49CE4C80 4AE6CA08 469C4000` (422500.0, 1690000.0, 7562500.0, 20000.0); extern reads until 2026-12-24. The zero word `0x8009CC2C` between the `func_15081E78` literal and this pool is read by no code and is not placed |
| actor_spawning_and_shots | 0x5C | 0x114 | 0x8009CC40 | table, sites 0x138C / 0x1394 | unchanged (func_150829D8) |
| actor_spawning_and_shots | 0x170 | 0x78 | 0x8009CD54 | table, sites 0x1D14 / 0x1D1C | unchanged (func_15083384) |
| path_racing_and_bots | 0x0 | 0x4 | 0x8009DA20 | pool (func_1508A6FC string) | `25640000` (`"%d"`; round-39) |
| path_racing_and_bots | 0x4 | 0xC | 0x8009D9E0 | pool (func_15087350) | `3D75C28F BD75C28F 461C4000` (0.06, -0.06, 10000.0; round-45) |
| path_racing_and_bots | 0x10 | 0x10 | 0x8009D9F0 | pool (func_15087350) | `3F91DE69 AD42C3CA 46EA6000 461C4000` (f64 0.01745, 30000.0, 10000.0; round-45) |
| path_racing_and_bots | 0x20 | 0x20 | 0x8009DA00 | pool (func_150883B0, func_15088D58, func_150891E8, func_150896EC) | `461C4000` (10000.0, func_150883B0), `43360B61` (182.04445, func_15088D58), `4E6E6B28` (1000000000.0, func_150891E8), `4479C000 3C8B4396` (999.0, 0.017; func_150896EC), the former externs `D_8009DA00..10`, literals since 2026-12-24; then the zero alignment word 0x8009DA14 and `3F91DE69 AD42C3CA` (f64 0.01745, func_150896EC), which was the range (0x20, 0x8) at 0x8009DA18 |
| path_racing_and_bots | 0x40 | 0x20 | 0x8009DA24 | table, sites 0x3028 / 0x3030 | unchanged |
| path_racing_and_bots | 0x60 | 0x18 | 0x8009DA44 | pool (func_15089F9C) | `443B8000 455AC000 44BB8000 C9742400 BFC90FDB 40C90FDB` (round-24) |
| path_racing_and_bots | 0x78 | 0x4 | 0x8009DA5C | pool (func_1508B3F8) | `4CBEBC20` (100000000.0; former extern `D_8009DA5C`; round-37) |
| path_racing_and_bots | 0x7C | 0x8 | 0x8009DA60 | pool (func_1508B9BC) | `3F4CCCCD 3B808081` (0.8, 0.003921569; nov14) |
| path_racing_and_bots | 0x84 | 0x4 | 0x8009DA68 | pool (func_1508C5B8) | `4E5693A4` (900000000.0; round-35) |
| path_racing_and_bots | 0x88 | 0x24 | 0x8009DA6C | pool (func_1508CAD8, func_1508D850) | `3C83126F 3CCAE5D8 3C83126F 3D03126F 3DC90625 3E333333 3CD273D7 3C8D3CFF` (former externs `D_8009DA6C`-`D_8009DA88`; round-45), then `459C4000` (5000.0, func_1508D850; former extern `D_8009DA8C`, a literal since 2026-12-24) |
| path_racing_and_bots | 0xAC | 0x4 | 0x8009DA90 | pool (func_1508DC24) | `3F7FFF58` (0.99999; former extern `D_8009DA90`; round-45) |
| path_racing_and_bots | 0xB0 | 0xFC | 0x8009DA94 | table, sites 0x7B10 / 0x7B18 | unchanged |
| path_racing_and_bots | 0x1AC | 0xE4 | 0x8009DB90 | table, sites 0x7BD4 / 0x7BDC | unchanged |
| lightning_beam_and_actor_glow | 0x28 | 0x80 | 0x800A1838 | pools (func_150F03F8, func_150F0A24, func_150F0BEC, func_150F0E48, func_150F1170, func_150F16DC) | `3BDA740E 43B58000 44EE4000 44724000 3A83126F 4463C000 3DCCCCCD` (2026-12-24), `416E147B` (14.88) `BFAD2F1B 3F37CEDA` (2026-12-24), `461C4000 40490FDB 40490FDB 40490FDB` (2026-12-24), `3E86A7F0 3E9B22D1` (2026-12-24), `3DDF3B65 3E916873 3F7C82E0 3F83D19A 3EAA7EFA 3F039581 3F27EF9E 44008000`, `442F4000 44F0A000 3A83126F 44906000 44BEC000 3DCCCCCD 44EAA000 4516E000` (2026-12-24) |
| lightning_beam_and_actor_glow | 0x0 | 0x28 | 0x800A18C0 | named `const` objects | tables defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)); they stand after the first literal range, so the unit holds more than one original object |
| lightning_beam_and_actor_glow | 0xA8 | 0x34 | 0x800A18E8 | pools (func_150F1A00, func_150F1B48, func_150F1D10) | `38C90FDB 3EB33334 3F666666`, `C5CCCCCD 45AAAAAB`, `BFED70A5 3F32B021 410FD70B BF9E978E 3EC08313 3F00C49C 3E83126F 415EED92` (2026-12-24) |
| vehicle_and_projectile_effects | 0x0 | 0x48 | 0x800AA718 | pool (func_151BB61C `const` arrays) | `4 4 7 8 18 19 1D 1E 20`, `3F800000 3F800000 3E19999A 3E19999A 3F800000 3F800000 3DC6A7F0 3F800000 3E4CCCCD` |
| vehicle_and_projectile_effects | 0x48 | 0x28 | 0x800AA7B8 | pool (func_151BA084, func_151BA518) | `400020C5 44184000 43878000 3F44DD30 BE2D0E57 3F333333 3A83126F 46E18000 C6618000 3F0D0E56` (2.002, 609.0, 271.0, 0.769, -0.169, 0.7, 0.001, 28864.0, -14432.0, 0.551) |
| vehicle_and_projectile_effects | 0x70 | 0x4 | 0x800AA7F4 | pool (func_151BB61C) | `3CA3D70B` (0.020000001) |
| smoke_vent_emitter | 0x0 | 0x18 | 0x800AB500 | pool (func_151DC97C `const` tables) | `EFE0CD9E 9CA09E9C A0000000 3030309A 69D2D583 91000000` |
| smoke_vent_emitter | 0x18 | 0xC | 0x800AB538 | pool (func_151DC97C) | `43C98000 3E439582 3E1A9FBF` (403.0, 0.19100001, 0.15100001) |
| flame_lava_and_rising_beams | 0x0 | 0x1C | 0x800A57B0 | pool (func_1514AB5C) | `3D3851EC 3F333333 41B4CCCD 415C9375 4267E042 422ADB23 42ED86A8` |
| flame_lava_and_rising_beams | 0x1C | 0x80 | 0x800A5808 | pool (func_1514B034, func_1514B364, func_1514B8E4) | 11 + 11 + 10 words ([record](game_177b50_float_constants.md); merged round-23) |
| effects_sight | 0x0 | 0x8 | 0x800AAC30 | named `const` objects | tables defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| effects_sight | 0x8 | 0x13C | 0x800AAC80 | named `const` objects | tables defined in the unit on 2026-12-24 ([rows](game_rodata_tables.md)) |
| effects_sight | 0x144 | 0x48 | 0x800AAC38 | pool (func_151C71A0 to func_151C9198) | 18 words: `3CC9D9B5 3B49D9B5` (`func_151C71A0`), `40C90FDB 40C90FDB 3A83126F 3A83126F` (`func_151C756C`, round-33), `3DA3D70B 430E8000` (0.080000006, 142.5; `func_151C82D0`), the six words of `func_151C899C` (round-23) and three of `func_151C8FCC` (round-29) from `0x800AAC58`, then `3ECCCCCD` (0.4; `func_151C9198`, two uses, one word). The words at `0x800AAC38`, `0x800AAC3C`, `0x800AAC50`, `0x800AAC54` and `0x800AAC7C` were extern reads until 2026-12-24 |
| effects_sight | 0x18C | 0xCC | 0x800AADBC | table, sites 0x2A84 / 0x2A8C | func_151C9BA0 cases 9..0x3B ([record](effects_sight_float_constant.md); round-23) |
| effects_sight | 0x258 | 0x54 | 0x800AAE88 | pool (func_151C9F38 to func_151CC77C) | 21 words: `47C34F80` (99999.0; `func_151C9F38`), the four words of `func_151CA6A0` and three of `func_151CB110` from `0x800AAE8C` (round-37), `3ECCCCCD` (`func_151CB510`), `3F0147AE 40490FDB 3F2D0E57` (0.505, pi, 0.67600006; `func_151CB970`), `40C90FDC` (6.283186; `func_151CBBE0`), the six words of `func_151CBC60`, `func_151CC1D4` and `func_151CC524` from `0x800AAEBC`, then `3B360B61 3B360B61` (1/360, one word each; `func_151CC77C`). The words at `0x800AAE88`, `0x800AAEA8`-`0x800AAEB8`, `0x800AAED4` and `0x800AAED8` were extern reads until 2026-12-24. The zero word `0x800AAEDC` after it is read by no code and is not placed |
| projectile_and_linked_trails | 0x0 | 0x4 | 0x800AA470 | pool (func_151B6420) | `3EFCED92` (0.49400002; [record](game_1e37d0_float_constant.md)) |
| projectile_and_linked_trails | 0x4 | 0x4 | 0x800AA484 | pool (func_151B7998) | `4495C000` (1198.0; round-29) |
| actor_draw_and_pose | 0x0 | 0x100 | 0x80096DF8 | table, sites 0x2068 / 0x2070 | unchanged (func_1502DB20) |
| actor_draw_and_pose | 0x100 | 0x8 | 0x80096EF8 | literals | `3DCCCCCD 3DCCCCCD` = 0.1f, 0.1f (func_1502DF38, one word per assignment block; round-42) |
| actor_draw_and_pose | 0x108 | 0x4 | 0x80096F00 | literal | `469C4000` = 20000.0f (func_1502E4C4; round-33) |
| actor_draw_and_pose | 0x10C | 0x18 | 0x80096F04 | table, sites 0x3040 / 0x3048 | `1502EB24 1502EB24 1502EB8C 1502EB5C 1502EBB0 1502EBFC` (func_1502EAFC) |
| actor_draw_and_pose | 0x124 | 0x1C | 0x80096F1C | table, sites 0x3180 / 0x3188 | `1502EC64 1502ED04 1502ED04 1502ED3C 1502ED3C 1502EE24 1502EE24` (func_1502EC34; round-29) |
| actor_draw_and_pose | 0x140 | 0x8 | 0x80096F38 | literals | `40233333 3CC90FDB` = 2.55f, 0.024543693f (func_1502EC34; round-29) |
| split_half_and_raptor_nest | 0x0 | 0xC | 0x800A08B0 | pool (func_150D13A0) | `3F7D70A4 3F7851EC 3F733333` (0.99, 0.97, 0.95); extern reads until 2026-12-24 |
| split_half_and_raptor_nest | 0xC | 0x4 | 0x800A08C0 | pool (func_150D149C) | `3E7EDFA4` (0.2489); extern read until 2026-12-24. The zero word `0x800A08BC` between the two pools is read by no code and is not placed |
| lights_and_zone_actions | 0x0 | 0x8 | 0x800A6520 | pool (func_1515F040, func_1515F0AC) | `46FFFE00 46FFFE00` (32767.0 twice; [record](game_second_batch_literals.md)); the unit's whole placement until 2026-12-24 |
| lights_and_zone_actions | 0x8 | 0x8 | 0x800A6530 | pools (func_1515F850, func_1515FC60) | `3D916873` (0.071), `3C23D70A` (0.01); extern reads until 2026-12-24. The zero words `0x800A6528` and `0x800A652C` between the two ranges are read by no code and are not placed |
| camera_overview | 0x0 | 0x8 | 0x800A3420 | pool (func_151219D0) | `461C4000 C61C4000` (10000.0, -10000.0; [record](game_14ee80_float_constants.md)); the unit's whole placement until 2026-12-24 |
| camera_overview | 0x8 | 0x4 | 0x800A3430 | pool (func_15121C00) | `3C8EFA35` (0.017453292); extern read until 2026-12-24. The zero words `0x800A3428` and `0x800A342C` between the two ranges are read by no code and are not placed |
| placed_object_update_and_draw | 0x0 | 0x8 | 0x800A2F50 | pool (func_15112520) | `42652EE0 3DCCCCCD` (57.295776, 0.1; [record](game_13f9d0_float_constants.md)); the unit's whole placement until 2026-12-24 |
| placed_object_update_and_draw | 0x8 | 0x4 | 0x800A2F60 | pool (func_1511473C) | `43360B61` (182.04445); extern read until 2026-12-24. The zero words `0x800A2F58` and `0x800A2F5C` between the two ranges are read by no code and are not placed |
| projection_footsteps_and_sparks | 0x0 | 0x4 | 0x80096560 | pool (func_15012370) | `469C4000` (20000.0); extern read until 2026-12-24 |
| projection_footsteps_and_sparks | 0x4 | 0x4 | 0x80096570 | pool (func_150124A0) | `3F7851EC` (0.97; [record](game_3f820_float_constant.md)); the unit's whole placement until 2026-12-24. The zero words `0x80096564`..`0x8009656C` between the two ranges are read by no code and are not placed |

The blood table hashes are SHA-256
`d321edfcf0ef657c343364be6b03428e24a84df3a377f3acee9bfa8fee19b509` and
`5147d2f64bc55d8d1c9690a7373e01ce362d5350f5b0823d7a904542926188c3`.
The [blood switch record](game_blood_jump_tables.md) describes those tables.
The 0x204/0x5C split follows its 0x81 and 0x17 entry counts. Both tables
keep their runtime addresses.

- **actor_movement_combat_and_animation:** The [existing constant record](game_83300_float_constants.md)
  covers the first pool. The second pool comes from `initial = -10000.0f` and
  the 3.3f store in `func_1505F188`, loaded at text offsets 0x9368/0x936C and
  0x9380/0x9394. The words between the pools (0x800994E8..0x8009962B) belong
  to other functions and keep their extern symbols. The object `.rodata` is
  0x20 bytes: 0x14 of payload and 12 zero alignment bytes, which the splitter
  checks. The former 0xC payload-size symbol is gone; the first pool section
  is now exactly 0xC.
  `func_150623F4` adds a third pool: it compares squared distances with
  `20000.0f` inside a loop, and the reference loads the word once into
  callee-saved `$fs1` (`lui`/`lwc1` at `1506262C`/`15062644`). With
  `extern f32 D_80099694` IDO keeps the address in an s-register and reloads
  the value every iteration; as a literal the function is `CURRENT (0)`. The
  ROM word at 0x80099694 is `469C4000`. The literal follows the two earlier
  pools at object offset 0x14, so the object `.rodata` stays 0x20 bytes: 0x18
  of payload and 8 zero alignment bytes. The words between
  (0x80099634..0x80099693) keep their extern symbols.
  Round-35: `func_150611E8` adds a fourth pool. Its `speed * 0.0025f` loads
  the former `D_8009968C` (`lui`/`lwc1` at `15061538`/`1506153C`); the ROM
  word at 0x8009968C is `3B23D70A` (0.0025). The function precedes
  `func_150623F4`, so its literal takes object offset 0x14 (section
  `.rodata.83300_14`, now at 0x8009968C) and the 20000.0 pool moves to offset
  0x18 (`.rodata.83300_18`, still at 0x80099694). The object `.rodata` stays
  0x20 bytes: 0x1C of payload and 4 zero alignment bytes. The word between
  them, 0x80099690 (`3B808081`, 1/255), belongs to another function and keeps
  its extern symbol.
  Round-37: `func_15058F24` adds a fifth pool. Its `offset * 0.6f` loads the
  former `D_800994A4` (`lui`/`lwc1` at `1505905C`/`15059070`); the ROM word at
  0x800994A4 is `3F19999A` (0.6). The function precedes every other literal
  owner, so its pool takes object offset 0 (`.rodata.83300_0`, now at
  0x800994A4) and the later pools move to offsets 0x4, 0x10, 0x18 and 0x1C at
  unchanged runtime addresses. The object `.rodata` stays 0x20 bytes, now all
  payload. The words 0x800994A8..0x800994DB belong to other functions and keep
  their extern symbols.
  `func_1505E874` adds the unit's first jump table: its 59-entry kind switch
  at 0x80099540 ([record](game_83300_jump_table.md)). The function lies between
  `func_1505A770` and `func_1505F188`, so the table follows the
  `func_1505A770` pool in object order and the three later pools follow it,
  all at unchanged runtime addresses.
  Round-39: `func_15055E50` adds a pool. Its `best = 1000000000.0f` and
  `+ 0.1f` load the former `D_80099438` and `D_8009943C` (`lui`/`lwc1` at
  `15055F18`/`15055F1C` and `15055F70`/`15055F74`); the ROM words are
  `4E6E6B28` (1e9) and `3DCCCCCD` (0.1). It is the first function of the unit,
  so its pool takes object offset 0 (`.rodata.83300_0`, at 0x80099438). With
  both changes the later ranges sit at offsets 0x8, 0xC, 0x18 (table), 0x104,
  0x10C and 0x110 (`.rodata.83300_8`, `_c`, `_18`, `_104`, `_10c`, `_110`) at
  unchanged runtime addresses. The object `.rodata` is 0x120 bytes: 0x114 of
  payload and 0xC zero alignment bytes. The words 0x80099440..0x800994A3 belong
  to other functions (`func_15056150` kept `extern D_80099440`) and kept their
  extern symbols until 2026-12-24, when they became literals (below).
  Round-45: `func_1505A9AC` loads nine literals from 0x800994E8..0x8009950B,
  directly after the `func_1505A770` words, so that range grows from 0xC to
  0x30 bytes (`.rodata.83300_c`). The later ranges move 0x24 in the object to
  offsets 0x3C (table), 0x128, 0x130 and 0x134 (`.rodata.83300_3c`, `_128`,
  `_130`, `_134`) at unchanged runtime addresses. The object `.rodata` is
  0x140 bytes: 0x138 of payload and 8 zero alignment bytes. The words
  0x8009950C..0x8009953F belong to other functions and keep their extern
  symbols.
  `func_1505F298` then adds a pool of 22 literals at 0x80099634..0x8009968B,
  the whole gap between the `func_1505F188` and `func_150611E8` pools and
  formerly 22 externs. It takes object offset 0x130 (`.rodata.83300_130`), and
  the last two pools move to 0x188 and 0x18C (`.rodata.83300_188`, `_18c`) at
  unchanged runtime addresses. The object `.rodata` is 0x190 bytes, all payload.
  `func_15058898` then adds seven literals at 0x80099488..0x800994A3, formerly
  externs. They end where the `func_15058F24` word starts and precede it in the
  object, so the range at offset 0x8 (`.rodata.83300_8`) now starts at
  0x80099488 and is 0x20 bytes. The later ranges move 0x1C in the object to
  offsets 0x28, 0x58 (table), 0x144, 0x14C, 0x1A4 and 0x1A8 (`.rodata.83300_28`,
  `_58`, `_144`, `_14c`, `_1a4`, `_1a8`) at unchanged runtime addresses. The
  object `.rodata` is 0x1B0 bytes: 0x1AC of payload and 4 zero alignment bytes.
  Of the words 0x80099440..0x800994A3 only 0x80099440..0x80099487 still belong
  to other functions.
- **blood:** `func_1513A48C` loads 0.07, -1.004, 0.254 and 23.446 from text
  offsets 0x6420..0x64A0. `func_1513A5E0` loads 0.0201, -0.43, 0.272 and
  20.187 from 0x657C..0x65EC, after its `scale` (4.0f, a `lui` immediate) and
  `repeated` (0.0201f) locals were replaced with literals. The two pools are
  adjacent in ROM and in the object, so they form one 0x20 range. The object
  `.rodata` is exactly 0x280 bytes.
  Round-23: the blood-burst emitters `func_15139D74` and `func_1513A6E0` each
  load `0.64900005f`, `-0.708f`, `0.208f`, `6.12f`, `-15.373001f` and
  `30.746002f` (first-use order, one word each); the checksum-validated ROM
  holds `3F2624DE BF353F7D 3E54FDF4 40C3D70A C175F7D0 41F5F7D0` at both
  0x800A4920..0x800A4937 and 0x800A4970..0x800A4987, and no other reference
  function reads them. The words 0x800A4938..0x800A494F stay extern reads of
  the matched `func_1513A24C`, so the pools are three ranges in text order:
  `.rodata.blood_47c` (0x18 at 0x800A4920), the existing spray pool renamed
  `.rodata.blood_494` (0x20, runtime address 0x800A4950 unchanged) and
  `.rodata.blood_4b4` (0x18 at 0x800A4970). The object `.rodata` is 0x4D0
  bytes: 0x4CC of payload and 4 zero alignment bytes. `Blood1380B4State`
  gains named `field_3B`, `field_14C` and `field_150` members in its padding
  (size and other offsets unchanged), and `func_1513A5E0` takes its second
  argument as `u8` (definition and prototype), which both emitters pass and
  which keeps that function at `CURRENT (0)`.
  Later in round-23 the remaining blood emitters joined, and contiguous ROM
  pools were merged into single ranges (the ranges above are the final
  layout; the object `.rodata` is exactly 0x5B0 bytes with no alignment tail):
  `func_15139768` (proto `arg4` now `u8`) loads `0.117000006f`,
  `-0.19700001f`, `0.64900005f`, `-15.373001f`, `30.746002f`, `6.12f`,
  `0.208f` and `-0.708f` from 0x800A4900..0x800A491F, directly before the
  `func_15139D74` words, so both form `.rodata.blood_504`. `func_1513ABB8`
  (proto `arg4` now `u8`) and `func_1513B0F8` load the same six burst words
  as `func_1513A6E0` from 0x800A4988..0x800A499F and 0x800A49A0..0x800A49B7,
  extending the spray pool to `.rodata.blood_53c` (0x68 at 0x800A4950).
  `func_1513B0F8` reuses `BloodParticlePacket` (its probe-local burst struct
  had the same 0x7C layout). `func_15138E98` (proto `u8` `arg2`/`arg4`) loads
  `3F2624DE C175F7D0 41F5F7D0 40C3D70A 3E54FDF4 BF353F7D 3F2624DE 40E4CCCC
  412E3D70 4240A1CB C1C0A1CB 3EA56042 BFB5E355` from 0x800A48C4..0x800A48F7;
  0x800A48F8..0x800A48FF stay extern reads of the raw `func_15139578`, so it is
  its own range. `func_151356D4` loads `0.001f` ×4, `0.0001f` ×2, `1300.0f`
  and `0.001f` (`3A83126F` ×4, `38D1B717` ×2, `44A28000`, `3A83126F`) from
  0x800A45B8..0x800A45D7, and `func_15135DD0` (`u8` colour arguments in the
  `func_151DB5D0`, `func_151DA6F8` and `func_151D9014` prototypes) loads
  `C61C4000 461C4000 3A83126F 3F8147AE 3D27EF9E 3A83126F 441A8000 3F81A9FC
  40866667 3FF33333 3A83126F 3E16872B BE9A9FBF` from the adjacent
  0x800A45D8..0x800A460B; 0x800A45B0..0x800A45B7 stay extern reads. The two
  table ranges follow: the 0x800A4650 and 0x800A4874 tables
  moved to object offsets 0x2B4 and 0x480 with their runtime addresses and
  HI16/LO16 sites unchanged.
  Round-31: `func_15136404` loads `3.1415927f`, `305.0f`, `0.000001f` and
  `5000.0f` (`40490FDB 43988000 358637BD 459C4000`) from 0x800A460C..0x800A461B,
  directly after the `func_15135DD0` words, so `.rodata.blood_260` grows to
  0x64. Every later range moves 0x10 in the object (sections renamed
  `.rodata.blood_2c4`, `_490`, `_4e0`, `_514` and `_54c`; runtime addresses
  and HI16/LO16 sites unchanged). The object `.rodata` is 0x5C0 bytes: 0x5B4 of
  payload and 0xC zero alignment bytes. Both `func_151D9B8C` prototypes in
  blood.c take `void *` and `u8` for the fourth and tenth arguments, as in
  particle_spread_and_emission.c.
  Round-32: `func_15136F50` loads `0.0929f`, `0.0643f`, `1.033618f`,
  `0.959544f`, `1.3000001f`, `1.9f` and `1999.0f` (`3DBE425B 3D83AFB8
  3F844D98 3F75A4AD 3FA66667 3FF33333 44F9E000`) from 0x800A4634..0x800A464F,
  directly before the func_15137610 table. 0x800A461C..0x800A4633 stay extern
  reads of raw functions, so the words form their own range,
  `.rodata.blood_2c4`. Every later range moves 0x1C in the object (sections
  renamed `.rodata.blood_2e0`, `_4ac`, `_4fc`, `_530` and `_568`; runtime
  addresses and HI16/LO16 sites unchanged). The object `.rodata` is 0x5D0
  bytes of payload with no alignment bytes. The blood.c `func_151DB5D0`
  prototype takes `u8` for its first argument, as its definition does.
- **game_1C1150:** `func_15194408` adds a five-case switch. The raw dispatch
  loads `jtbl_800A8280_game` at 0x1519442C/0x15194434 (text offsets
  0x78C/0x794). All five entries are 0x15194440, the shared spawn block. Its
  literals are loaded at 0x7F4/0x800, 0x804/0x808 and 0x830/0x838. The
  `func_15194794` table keeps 0x800A82BC, but its object offset moves from
  0x28 to 0x48. Its LO16 addend, base symbol and section names now use 0x48.
  The object `.rodata` is 0x60 bytes: 0x5C of payload and 4 zero alignment
  bytes.

- **ground_effects_and_render_helpers:** `func_1514470C` case 1 multiplies two random values by
  `6.2831855f`. The reference loads the word once (HI16/LO16 at unit text
  offsets 0x3068/0x306C) and uses it for both products. With
  `extern f32 D_800A56A0` the function scores CURRENT 80 (the constant and
  `radiusX` swap `$f2`/`$f16`); as a literal it is `CURRENT (0)`. The literal
  follows the five reviewed tables in the object, at offset 0x2A4, and the
  object `.rodata` stays 0x2B0 bytes: 0x2A8 of payload and 8 zero alignment
  bytes. The neighbouring words 0x800A5694..0x800A569F and 0x800A56A4 are read
  by other members through externs and are not part of this range.
- **ground_effects_and_render_helpers (round-45):** `func_15145740` loads two words once each:
  0x800A56B4 (`3C8EFA35`, 0.017453292, degrees to radians for the pitch) at
  0x1514580C/0x15145824 and 0x800A56B8 (`38C90FDB`, 0.0000958738, 1/65536 turn
  to radians for the yaw) at 0x15145898/0x151458A0. As literals they follow the
  `func_1514470C` word in the object, at offsets 0x2C0 and 0x2C4, and the
  object `.rodata` grows from 0x2C0 to 0x2D0 bytes: 0x2C8 of payload and 8 zero
  alignment bytes. The earlier ranges keep their offsets. The words between the
  two pools (0x800A56A4..0x800A56B3) and the next ones (0x800A56BC onwards) are
  read by other members through externs and are not part of either range.
- **actor_look_targets:** `func_1503B708` fills six vectors with `-99999.0f`
  (one load, text offset of the pair inside the function at +0xC/+0x10). The
  [existing constant record](game_64120_float_constant.md) covers the first
  word. The words 0x8009864C..0x8009865F belonged to an unmatched function
  and kept their extern symbols until round-45 (below).
- **actor_look_targets (round-33):** `func_15036F34` loads `1600000000.0f`
  (0x80098360), dispatches `lbu - 5` through the 177-entry table at
  0x80098364 (bound `sltiu 0xB1`, 13 instructions of local initialisation
  before its `beqz`), and returns `-99999.0f` from 0x80098628. It precedes
  `func_15038468` and `func_1503B708` in the file, so its three ranges take
  object offsets 0x0..0x2C7 and the two earlier pools move to 0x2CC and 0x2D0.
  The words 0x8009862C..0x80098647 belong to unmatched functions and keep
  their extern symbols. The object `.rodata` is 0x2E0 bytes: 0x2D4 of payload
  and 0xC zero alignment bytes; the table carries 177 `R_MIPS_32` text
  relocations and the table site pair is at text offsets 0x370 / 0x378.
- **actor_look_targets (round-34):** `func_150380C0` loads `-99999.0f` (0x8009863C,
  early return), `1600000000.0f` (0x80098640, unlimited radius) and
  `-99999.0f` again (0x80098644, no-target return). It sits between
  `func_15036F34` and `func_15038468` in the file, so its pool takes object
  offset 0x2CC and the two later pools move to 0x2D8 and 0x2DC. The object
  `.rodata` stays 0x2E0 bytes, now all payload. The words
  0x8009862C..0x8009863B still belong to other members through externs.
- **actor_look_targets (round-45):** `func_150379DC` loads `-99999.0f` (0x80098630,
  the default target), `1600000000.0f` (0x80098634, the starting best
  distance) and `250000.0f` (0x80098638, the node range, 500 squared).
  `func_15037880`, just before it in the file, already matched through an
  extern for 0x8009862C and now writes that word as `62500.0f` (250 squared).
  The two pools take object offsets 0x3D8 and 0x3DC, between the
  `func_15036F34` and `func_150380C0` words, and the three later pools move to
  0x3E8, 0x3F4 and 0x3F8. The object `.rodata` grows from 0x3F0 to 0x400
  bytes: 0x3FC of payload and 4 zero alignment bytes. The ranges
  0x80098628..0x8009864B are now contiguous.
- **actor_look_targets (round-45, second):** `func_1503A830` dispatches the actor type
  through the 31-entry table at 0x80098660 (types 0..0x1E; larger types use
  compares) and loads `45.0f / 127.0f` (0x800986DC), `30.0f / 127.0f`
  (0x800986E0), `-99999.0f` (0x800986E4) and `57.295776f` (0x800986E8). It sits
  directly before `func_1503B708` in the file, so its ranges take object
  offsets 0x3F8 and 0x474 and the `func_1503B708` word moves to 0x484 at an
  unchanged runtime address. The table site pair is at text offsets
  0x3CB8 / 0x3CC0. The object `.rodata` grows from 0x400 to 0x490 bytes: 0x488
  of payload and 8 zero alignment bytes. The ranges 0x80098660..0x800986EF are
  contiguous.
- **actor_look_targets (round-45, third):** `func_15038620` loads `-99999.0f` twice
  (0x8009864C, the unset-target test, and 0x80098650, the unset-angle test),
  `0.7111111f` (0x80098654, the stored yaw byte), `-99999.0f` (0x80098658, the
  early-return reset) and `0.7111111f` again (0x8009865C). It sits between
  `func_15038468` and `func_1503A830` in the file, so its pool takes object
  offset 0x3F8 and the three later ranges move to 0x40C, 0x488 and 0x498 at
  unchanged runtime addresses. The object `.rodata` grows from 0x490 to 0x4A0
  bytes: 0x49C of payload and 4 zero alignment bytes. The unit now owns
  0x80098254..0x800986EF without a gap.
- **impact_ring_and_stomp (round-39):** `func_150CA150` builds a radial emitter descriptor with the
  growth amount `21.800001f`, the speed `43.2f` and the emission rate `0.00008f`, read in source
  order from 0x800A05A0..0x800A05AB (ROM words `41AE6667 422CCCCD 38A7C5AC`). 0x800A0538..0x800A059F
  hold the literals of other functions (`func_150C8DB8` starts at 0x800A0538) and 0x800A05AC
  (`43C88000`, 401.0) belongs to a later function, so the object's first pool (0x0, 0xC) stays at
  0x800A052C and the new pool (0xC, 0xC) maps to 0x800A05A0. The object `.rodata` is 0x20 bytes:
  0x18 of payload and 8 zero alignment bytes.
- **impact_ring_and_stomp (round-40):** `func_150C8DB8` reads 14 words at 0x800A0538..0x800A056F in source
  order. The first ring reads `10894295.0f`, `0.03988662f`, `0.03713737f`, `110.230064f`,
  `0.054123953f`, `-0.058144543f`, `50.14429f`; the later rings read the same seven with the
  bound after the first u factor (`0.03988662f`, `10894295.0f`, ...), because the first ring tests
  the bound before its loop and the later rings load the hoisted factor first. The first pool
  grows to (0x0, 0x44) and stays at 0x800A052C; 0x800A0570..0x800A059F still belong to other
  functions, so the split before `func_150CA150`'s pool remains and that pool is now
  (0x44, 0xC), section `.rodata.f5d80_44`, at 0x800A05A0. The object `.rodata` is 0x50 bytes with
  no alignment tail. The raw reference spells two of these reads as bare `lui`/`lwc1` literal
  pairs (function offsets 0x3F4 and 0x428), which is why the linked proof admits a candidate's
  own-`.rodata` relocation opposite a bare reference literal for GAME.
- **detached_parts (round-30):** the split (`.rodata.6b320_0` at 0x80098918 and
  `.rodata.6b320_8` at 0x80098928) is retired. Once `func_1503EB78` uses the literals
  `0.02745098f` and `-0.3f`, the unit's object `.rodata` is the contiguous ROM range
  0x80098918..0x8009892F and is mapped as one section
  ([record](game_6b320_float_constants.md)).
- **zone_model_and_sprite_spawns (round-25):** the round-23 split (`.rodata.39750_0` and
  `.rodata.39750_1c`) is retired. Once `func_1500C2F0`, `func_1500C8D0` and
  `func_1500DE88` use literals, the unit's object `.rodata` is the whole ROM
  range 0x800960F0..0x800961C3 in order, so it is mapped as one INFO section
  ([record](game_39750_float_constants.md)).
- **game_49D30:** `func_1501F72C` scales its key time by `0.01f` once before
  its binary search loop. As an `extern` IDO reloads it inside the loop; as a
  literal it is hoisted and the function matches. The checksum-validated ROM
  holds `3C23D70A` at 0x800969D0 (HI16/LO16 at raw 0x1501F988/0x1501F990).
  The [existing constant record](game_49d30_float_constants.md) covers the
  first word. The words 0x800969C4..0x800969CF belong to the unmatched
  `func_1501EA18` and `func_1501EC38` and keep their extern symbols. The
  object `.rodata` is 0x10 bytes: 8 of payload and 8 zero alignment bytes.
  Round-24: `func_15022024` compares two selection values with the `-9999.0f`
  "unset" sentinel. The raw function loads it once from 0x80096A14 (ROM
  `C61C3C00`, HI16/LO16 at raw 0x150220E0/0x150220E4) and reuses it for
  both comparisons; as a literal the function matches (CURRENT 2593 with the
  extern). The word lands at object offset 0x8, so the unit gains a third
  sub-pool `.rodata.49d30_8` at 0x80096A14. The words 0x800969D4..0x80096A10
  and 0x80096A18.. stay extern reads of other members. The object `.rodata`
  is still 0x10 bytes, now 0xC of payload and 4 zero alignment bytes.
  Round-32: `func_1501EC38` resets its track fields to the `-9999.0f`
  sentinel. The checksum-validated ROM holds `C61C3C00` at 0x800969CC, the
  last word of the first ROM range; as a literal the function matches. The
  word lands at object offset 0x4, between the 999.0 and 0.01 words, so it
  becomes sub-pool `.rodata.49d30_4` at 0x800969CC; the 0.01 and
  `func_15022024` sub-pools move to `.rodata.49d30_8` (0x800969D0) and
  `.rodata.49d30_c` (0x80096A14) with unchanged ROM addresses. The words
  0x800969C4..0x800969CB stay extern reads of `func_1501EA18`. The object
  `.rodata` is 0x10 bytes of payload.
  Round-32: `func_15020388` accumulates spline segment lengths with three
  `0.01f` literals (loop initial value, entry check and step). The raw code
  loads them from 0x800969E0, 0x800969E4 and 0x800969E8 (HI16/LO16 at raw
  0x150204DC/0x150204E0 for the first); the checksum-validated ROM holds
  `3C23D70A` at all three. They land at object offset 0xC, between the
  `func_1501F72C` and `func_15022024` words, so they become sub-pool
  `.rodata.49d30_c` (0xC bytes) at 0x800969E0 and the `func_15022024` word
  moves to `.rodata.49d30_18` at 0x80096A14 with an unchanged ROM address.
  The words 0x800969D4..0x800969DF and 0x800969EC..0x80096A10 stay extern
  reads of other members. The object `.rodata` is 0x20 bytes: 0x1C of
  payload and 4 zero alignment bytes.
  Round-33: `func_1502178C` places a selected actor and loads four literals
  once before its loop: the `-9999.0f` unset sentinel, the `-10000.0f` floor
  sentinel, the `0.01f` scale factor and the `182.04445f` degrees-to-angle
  factor. The raw code loads them from 0x80096A00..0x80096A0C (HI16/LO16 at
  raw 0x1502182C/0x15021830 for the first and 0x15021B34/0x15021B9C for the
  last); the checksum-validated ROM holds `C61C3C00 C61C4000 3C23D70A
  43360B61` there. They land at object offset 0x18, between the
  `func_15020388` and `func_15022024` words, so they become sub-pool
  `.rodata.49d30_18` (0x10 bytes) at 0x80096A00 and the `func_15022024` word
  moves to `.rodata.49d30_28` at 0x80096A14 with an unchanged ROM address.
  The word 0x80096A10 stays an extern read of another member. The object
  `.rodata` is 0x30 bytes: 0x2C of payload and 4 zero alignment bytes.
  Round-36: `func_15022BA4` converts its rotation angle to radians with the
  `0.017453292f` literal before its sine/cosine calls. The raw code loads it
  from 0x80096A18 (HI16/LO16 at raw 0x15022FA0/0x15022FA4); the
  checksum-validated ROM holds `3C8EFA35` there. It lands at object offset
  0x2C, directly after the `func_15022024` word, so `.rodata.49d30_28` grows
  to 8 bytes at 0x80096A14 with an unchanged ROM address. The word 0x80096A1C
  stays an extern read of `func_150235DC`. The object `.rodata` is 0x30 bytes
  of payload.
  In round-42 `func_15020878` matched. Its arc-length loop steps by `0.01f`,
  loaded by `lui`/`lwc1` from 0x800969EC (`3C23D70A`). The C writes it as a
  literal. It compiles to object offset 0x18, directly after the three
  `func_15020388` words, so `.rodata.49d30_c` grows to 0x10 bytes at
  0x800969E0 and the later ranges become `.rodata.49d30_1c` and
  `.rodata.49d30_2c`, each at the same runtime address as before. The object
  `.rodata` is 0x34 bytes of payload and 12 zero alignment bytes.
  In round-44 `func_15020EC4` matched. It keeps `-9999.0f` in a saved float
  register, loaded by `lui`/`lwc1` from 0x800969F0 (`C61C3C00`), and scales
  three track values by `0.01f` loaded from 0x800969F4, 0x800969F8 and
  0x800969FC (`3C23D70A` each). The C writes them as literals. They compile to
  object offsets 0x1C to 0x28, directly after the `func_15020878` word, so
  `.rodata.49d30_c` grows to 0x20 bytes at 0x800969E0 and the later ranges
  become `.rodata.49d30_2c` and `.rodata.49d30_3c`, each at the same runtime
  address as before. The object `.rodata` is 0x44 bytes of payload and 12
  zero alignment bytes.
- **game_1F2730:** `func_151C577C` hoists eight literals out of loops that
  contain calls; as `extern` symbols IDO reloads them and the function does
  not match. The checksum-validated ROM holds the nine words `3DCCCCCD
  3E25E354 3E45A1CB 3DCCCCCD 3DCCCCCD 3F2E978E BED2F1AB 3F736BE3 3A83126F` at
  0x800AAACC..0x800AAAEF. The raw code loads every word except 0x800AAAD8
  (HI16/LO16 pairs in `asm/nonmatchings/game_1F2730/func_151C577C.s`); no
  function in any unit references 0x800AAAD8. Its value (0.1f) and position
  inside the function's first-use order suggest a literal of the original
  source whose use IDO removed, but no C form tried reproduces it, so the
  object pool has eight words and is split around it: 0xC bytes at 0x800AAACC
  and 0x14 bytes at 0x800AAADC. The unowned ROM word is supplied by the
  original data archive. The object `.rodata` is exactly 0x20 bytes. The
  matched `func_151C5E74` keeps CURRENT (0) after `func_151D9014`'s local
  prototype took a `u8` 15th parameter (it already passes a `u8` there).
  Round-25: `func_151C5280` scales a direction by `0.001f` and passes the
  reciprocal `0.0033333334f` to `func_151C229C`. The raw function loads them
  from 0x800AAAB4 and 0x800AAAB8 (ROM `3A83126F 3B5A740E`); with extern
  symbols the candidate scored CURRENT 441, with literals CURRENT (0). It is
  the first function in the unit, so its words take object offsets 0 and 4
  and the unit gains a new first sub-pool `.rodata.1f2730_0` at 0x800AAAB4;
  the `func_151C577C` ranges move to object offsets 0x8 and 0x14
  (`.rodata.1f2730_8`, `.rodata.1f2730_14`) with unchanged runtime addresses.
  The words 0x800AAABC..0x800AAAC8 stayed extern reads of the matched
  `func_151C5588` until 2026-12-24. They are now its literals `1001.0f`, `0.01f`, `0.1f` and `359.0f`, in its
  order of use (`lwc1` at 0x151C55AC, 0x151C55C0, 0x151C55EC and 0x151C561C); the function stands between
  `func_151C5280` and `func_151C577C`, so the first range now runs 0x800AAAB4..0x800AAAD7 (0x24 bytes at object
  offset 0x24, after the unit's tables). The four words after the second `func_151C577C` range,
  0x800AAAF0..0x800AAAFF, are the literals `0.703f` of `func_151C5F44` (0x151C604C) and `-0.208f`, `0.085f` and
  `0.970632f` of `func_151C61A0` (0x151C61C8, 0x151C61D0, 0x151C61D8), in function order; the second range now
  runs 0x800AAADC..0x800AAAFF (0x24 bytes at object offset 0x48). No other reference function reads any of the
  eight words, the three functions compile to the same code, and the object `.rodata` is 0x70 bytes with four
  zero alignment bytes after the last literal.
  Since 2026-12-25 the unit also writes 0x800AAAD8, and its `.rodata` is one piece, 0x800AAA90..0x800AAB00
  (0x70 bytes, no padding), so it left the split tool. The word came from where the locals are declared, not from
  a missing statement:
  - as1 reserves a literal's word when it reads the `li.s`. If it then finds the load dead, it deletes the
    instruction and keeps the word.
  - uopt keeps 1.0, 60.0 and 0.1 in saved registers for the first two loops and loads them again where the paths
    join behind the first loop. With `-g3`, a block that declares a local ends in a `.endb` marker, which makes
    one more basic block there, and the three loads stand in both blocks. as1 deletes the first set. 1.0 and 60.0
    are built with `lui`/`mtc1` and leave no trace; 0.1 leaves its word.
  - So `func_151C577C` declares the locals of each `if` arm inside that arm. No statement changed and the code is
    the same. The frame agrees: the fixed stack homes follow the order of the arms.

  What is not known: ten ways to divide the locals give the same code and the same `.rodata` (`dist` or the loop
  counter stands above the arms, the rest inside). The ROM shows that the first arm declares locals of its own, not
  which of the ten forms was the original. The source keeps the one that needs no renamed variable. Tried without
  effect: unused, overwritten or discarded values, `if (0)` and code behind a `return` (uopt removes them before
  the literal exists), and blocks in the second or third arm only. A dead statement or label behind the first loop
  also leaves the word, but would be fake code. Other matched units emit unread literals from the same double load:
  `func_151287E0` (`camera_angle_offsets`) and `func_151B42A4` (`holtenrope`).
- **game_90840:** `func_15064B94` loads 38 literals (0.4, 0.6, 2.6, 0.3,
  0.2 and 0.65, each use its own word, as IDO emits them) from
  0x800997E8..0x8009987F in first-use order; the full 0x98-byte range was
  compared with the checksum-validated ROM by `verify_game_rodata.py`. The
  [action table](game_90840_jump_table.md) keeps 0x800996D8 and object offset
  0; its HI16/LO16 sites are text offsets 0x450/0x458 in `func_150636F0`.
  Round-33 `func_150642AC` adds its 12-entry switch table on
  `field_31C->field_7B - 1` at 0x800997A0 (object offset 0xB8, HI16/LO16
  sites 0xF9C/0xFA4; targets 0x15064340..0x15064774 inside the function) and
  its six literals at 0x800997D0..0x800997E7 (object offset 0xE8), both
  compared word for word with the checksum-validated ROM. The words
  0x80099790..0x8009979F stay extern symbols of the matched `func_15063FA0`,
  so the table remains a separate range. `func_15065A5C`, the unit's last
  function, appends its 66-entry switch table on `desired - 1` at 0x80099880
  (object offset 0x198, HI16/LO16 sites 0x27E0/0x27E8; targets inside the
  function) and its 31 literals at 0x80099988..0x80099A03 (object offset
  0x2A0, in first-use order), both compared word for word with the
  checksum-validated ROM. The object `.rodata` is 0x320 bytes: 0x31C of
  payload and 0x4 zero alignment bytes.

- **game_131F30:** `func_151058B4` loads 0.0013, 0.0018999999, 7.3999996,
  10.13, 1.4860001 and -3.048 (written `+ -3.048f`) from 0x800A23EC..0x800A2403
  in first-use order; the checksum-validated ROM holds exactly those words and
  no other reference function reads them. The words 0x800A23C0..0x800A23EB stay
  extern symbols of the matched `func_1510558C`, so the unit's earlier
  `func_151050B0` pool at 0x800A23B4 and the new pool are two ranges. The
  object `.rodata` is 0x30 bytes: 0x24 of payload and 0xC zero alignment bytes.

- **game_173D40:** Six effect emitters matched once their `void *volatile`
  parameter hack became an early `return` on `arg0->0x1D4 == 0` (the raw
  reloads `arg0` from its home for the call argument because the test and
  the call sit in different blocks) and their extern floats became literals.
  `func_15146A98` loads 0.024999999, 0.0199, 7.9760003, -0.40300003, 0.284
  and 0.95355; `func_15146D60` loads 0.011764706 and 0.7111111; the three
  `func_15141F78` emitters each load 0.0076923077 and 0.7111111.
  `func_15147040` uses only `lui` immediates. The words 0x800A5720..0x800A5727
  and 0x800A5730..0x800A573B stay extern symbols of the matched
  `func_15146BF8` and `func_151470FC`, so the pools are three ranges. The
  object `.rodata` is 0x40 bytes: 0x38 of payload and 8 zero alignment bytes.

- **game_B4080:** `func_150896EC` converts a rail angle from degrees with the
  double literal `0.01745` inside a loop. As an `extern` IDO reloads it every
  iteration (CURRENT 1405); as a literal it is hoisted and the function
  matches. The checksum-validated ROM holds `3F91DE69 AD42C3CA` (exactly the
  double 0.01745, not pi/180) at 0x8009DA18, the 8-aligned word pair after
  this function's 999.0f (0x8009DA0C), 0.017f (0x8009DA10) and a padding word
  (0x8009DA14). The two floats stay extern symbols; the match is identical
  either way, and as literals the padding word would misplace the double in
  the object. The literal load (HI16/LO16 at text offsets 0x2D4C/0x2D54 of the
  integrated object) precedes the first table dispatch (0x3028), so the pool is
  object offset 0 and the three tables move from 0/0x20/0x11C to
  0x8/0x28/0x124. Their runtime addresses and dispatch sites are unchanged;
  base symbols, section names and `config/data/us.json` sections follow the
  new offsets. The object `.rodata` is 0x210 bytes: 0x208 of payload and 8
  zero alignment bytes.

- **path_racing_and_bots (nov14):** `func_1508B9BC` scores route weights with `0.8f` and `1/255`
  (`0.003921569f`). Its HI16/LO16 pairs address 0x8009DA60/0x8009DA64, which hold
  `3F4CCCCD 3B808081`; the deferred body scored CURRENT 3260 with externs and is
  `CURRENT (0)` with literals. They follow the 0x8009DA24 table in object order, so the
  layout gains a `(0x28, 0x8)` pool and the two later tables move to object offsets 0x30
  and 0x12C (`.rodata.b4080_30`, `.rodata.b4080_12c`); their runtime addresses and HI16/LO16
  sites are unchanged. 0x8009DA44..0x8009DA5F and 0x8009DA68.. stay extern reads.
- **path_racing_and_bots (round-39):** `func_1508A6FC` prints each player's `timers1574 / 60` with the
  string `"%d"`, at 0x8009DA20 (`25640000`) between the 0x8009DA18 double and the 0x8009DA24
  table. IDO emits the string first in the object, so it is object offset 0 and the double,
  which IDO 8-aligns after it, takes the zero word before it: the range (0x4, 0xC) holds the
  alignment word and the double and maps to the zero ROM word 0x8009DA14 and the double at
  0x8009DA18. Every later range moves by 0x8 (0x10/0x30/0x48/0x4C/0x54/0x58/0x154); runtime
  addresses and dispatch sites are unchanged. The object `.rodata` is 0x240 bytes: 0x238 of
  payload and 8 zero alignment bytes.
- **path_racing_and_bots (round-24):** `func_15089F9C` scores candidates by distance. It loads
  `750.0f`, `3500.0f` and `1500.0f` (distance bounds), `-1000000.0f` (initial best
  score), `-1.5707964f` (-pi/2) and `6.2831855f` (2pi) from 0x8009DA44..0x8009DA5B,
  which hold `443B8000 455AC000 44BB8000 C9742400 BFC90FDB 40C90FDB`; the deferred
  body scored CURRENT 1261 with externs and is `CURRENT (0)` with literals. The
  function precedes `func_1508B9BC`, so the words open a new `(0x28, 0x18)` pool
  right after the 0x8009DA24 table, contiguous with it in ROM. The later ranges move
  to object offsets 0x40, 0x48 and 0x144 (`.rodata.b4080_40`, `.rodata.b4080_48`,
  `.rodata.b4080_144`) with unchanged runtime addresses and HI16/LO16 sites. The
  object `.rodata` is now 0x230 bytes: 0x228 of payload and 8 zero alignment bytes.
  0x8009DA5C (`4CBEBC20`, read by another member) stays an extern read.
- **path_racing_and_bots (round-37):** `func_1508B3F8` seeds its closest-node search with
  `100000000.0f`, read from 0x8009DA5C (`4CBEBC20`, the former extern `D_8009DA5C`).
  The function sits between `func_15089F9C` and `func_1508B9BC`, so the word opens a
  `(0x40, 0x4)` pool and the later ranges move to object offsets 0x44, 0x4C, 0x50 and
  0x14C (`.rodata.b4080_44`, `.rodata.b4080_4c`, `.rodata.b4080_50`,
  `.rodata.b4080_14c`) with unchanged runtime addresses and HI16/LO16 sites. The
  object `.rodata` is 0x230 bytes of payload with no alignment tail.
- **path_racing_and_bots (round-45):** `func_1508DC24` scales a random number with `0.99999f`,
  read from 0x8009DA90 (`3F7FFF58`, the former extern `D_8009DA90`), the word before
  the 0x8009DA94 table. `func_1508CAD8`, which comes before it, reads eight floats
  from 0x8009DA6C..0x8009DA8B (the former externs `D_8009DA6C`-`D_8009DA88`) in
  first-use order: `0.016f`, `0.024767801f`, `0.016f` and `0.032f` (the aim lead factor
  for each weapon kind), `0.09815625f` and `0.175f` (wave step and amplitude), and
  `0.025690002f` and `0.017241f` (rate scale and base). 0x8009DA8C (`459C4000`, 5000.0)
  between the two pools stays an extern read of `func_1508D850`, so they are separate
  ranges, `(0x58, 0x20)` and `(0x78, 0x4)`. Both functions precede the last two table
  dispatches, so those tables move to object offsets 0x7C and 0x178
  (`.rodata.b4080_7c`, `.rodata.b4080_178`) with unchanged runtime addresses and
  HI16/LO16 sites. The object `.rodata` is 0x260 bytes: 0x25C of payload and 4 zero
  alignment bytes. The loop bound that the `func_1508DC24` reference names
  `D_800D121C` is the end of the 25-entry `D_800CC2D0` array
  (`D_800CC2D0 + 25 * 0x32C`); the linked-alias proof resolves it.
- **path_racing_and_bots (round-45, second pool):** `func_15087350`, the first function in the unit
  that loads literals, reads 0x8009D9E0..0x8009D9FF: `0.06f` and `-0.06f` (step clamp),
  `10000.0f` (initial previous distance), the double `0.01745` (degrees to radians),
  `30000.0f` (lap base of the sort score) and `10000.0f` (score cut for an actor whose bit is
  set in `D_800D18A0`). The ROM 8-aligns the double, so 0x8009D9EC is a zero word. In the
  object the `"%d"` string at offset 0 shifts the three floats to 0x4..0xF, the double follows at 0x10 without a gap,
  and the zero word has no object bytes: the ranges are `(0x4, 0xC)` and `(0x10, 0x10)`.
  The same happens at 0x8009DA14: the `func_150896EC` double now starts on an 8-byte
  boundary at 0x20, so its former alignment word leaves the object and its range is
  `(0x20, 0x8)` at 0x8009DA18. 0x8009DA00..0x8009DA13 stay extern reads of other members.
  Every later range moves by 0x18 (the section names follow the offsets) with unchanged
  runtime addresses and HI16/LO16 sites. The object `.rodata` is 0x280 bytes: 0x274 of
  payload and 12 zero alignment bytes.
- **game_11D830:** `func_150F1170` loads 0.109000005, 0.284, 0.986372,
  1.029834, 0.333, 0.514, 0.656 and 514.0 (each checked bit-for-bit against
  the ROM; `0.109f` would round to `3DDF3B64`) from 0x800A1878..0x800A1897 in
  first-use order. The [existing constant record](game_11d830_float_constant.md)
  covers the first pool. The words 0x800A1858..0x800A1877 belong to other
  functions and keep their extern symbols, so the unit's single `.rodata`
  placement became two ranges and `lightning_beam_and_actor_glow.o` joined
  `GAME_SPLIT_RODATA_OBJS`; the former payload-size symbol is gone. The object
  `.rodata` is 0x30 bytes: 0x24 of payload and 12 zero alignment bytes.
  On 2026-12-24 the 36 words that had stayed extern became literals of their only readers, each group where
  its function falls in function order: 0x800A1838..0x800A1853 (`func_150F03F8`, 7), 0x800A1858..0x800A185F
  (`func_150F0A24`, 2, after its 14.88), 0x800A1860..0x800A186F (`func_150F0BEC`, 4), 0x800A1870..0x800A1877
  (`func_150F0E48`, 2), 0x800A1898..0x800A18B7 (`func_150F16DC`, 8), and, after the tables,
  0x800A18E8..0x800A18F3 (`func_150F1A00`, 3), 0x800A18F4..0x800A18FB (`func_150F1B48`, 2) and
  0x800A18FC..0x800A191B (`func_150F1D10`, 8). Every function compiles to the same code. The four tables of
  `func_150F1D10` at 0x800A18C0..0x800A18E7 are defined in the unit as named `const` objects; the compiler writes
  them first, so the object `.rodata` is the tables (0x28), the 0x80 bytes of the first six functions and the
  0x34 bytes of the last three, 0xE0 bytes with four zero alignment bytes. The eight zero bytes
  0x800A18B8..0x800A18BF between the first literal range and the tables are not defined: they end an object on a
  16-byte address, so the unit holds the end of one original object and the start of the next, and where the
  source file divided is not recorded here beyond that. Checked on the object alone (code and the three ranges
  against the ROM); no link has run on this layout.

- **game_1E73B0:** `func_151BB61C` passes two nine-element tables to
  `func_15151D6C`: `const s32 indices[9]` (4, 4, 7, 8, 24, 25, 29, 30, 32) and
  `const f32 factors[9]` (1.0, 1.0, 0.15, 0.15, 1.0, 1.0, 0.097, 1.0, 0.2).
  IDO emits them as `.rodata` in declaration order, matching the
  checksum-validated ROM words at 0x800AA718..0x800AA75F. It also loads
  `0.020000001f` once and uses it twice (as an extern IDO reloads it). That
  word sits at 0x800AA7F4 between this function's other float constants,
  which stay extern symbols because each is used once and compiles the same
  either way. The unit had no rodata mapping; it became a split object with
  two ranges. The HI16/LO16 sites of this literal are standalone text offsets
  0x394/0x398, 0x3B0/0x3B4 and 0x3E4/0x3E8.
  `func_151BA084` (round-42) scales by the literal `2.002f` (word 400020C5 at
  0x800AA7B8, formerly `extern f32 D_800AA7B8`). IDO emits it directly before
  the `func_151BA518` literals, so the 0x48 range grew to 0x28 bytes at
  0x800AA7B8 and the last range moved to object offset 0x70.
  `func_151BA518` (matched later) owns nine float literals that IDO emits
  between the tables and that literal, in the order the function first uses
  them. The checksum-validated ROM holds exactly those words at
  0x800AA7BC..0x800AA7DF, and the function's raw HI16/LO16 pairs address
  them, so the object is now split into three ranges (0x0, 0x48 and 0x6C).
  The words between the ranges (0x800AA760..0x800AA7BB and
  0x800AA7E0..0x800AA7F3) belong to the unit's still-unmatched
  `func_151BA084` and to once-used constants of `func_151BB61C`, and stay
  extern symbols. The object `.rodata` is 0x70 bytes, all payload.

- **game_209B50:** `func_151DC97C` picks spark colours from two block-scope
  `const u8 [3][3]` tables (EF E0 CD / 9E 9C A0 / 9E 9C A0 and 30 30 30 /
  9A 69 D2 / D5 83 91). IDO pads each 9-byte table to a word, giving exactly
  the ROM words at 0x800AB500..0x800AB517 including their zero tails. Its
  loop-hoisted `403.0f`, `0.19100001f` and `0.15100001f` must be literals and
  sit at 0x800AB538..0x800AB543. The words between (0x800AB518..0x800AB537)
  belong to the unmatched `func_151DC6A0` and to this function's once-used
  floats, which stay extern symbols. The unit had no rodata mapping; it is now
  a split object with two ranges. The object `.rodata` is 0x30 bytes: 0x24 of
  payload and 12 zero alignment bytes.

`config/data/us.json` records one owner per address and input-section pair.
These units are now split objects, so `finish` compares their own rodata
symbolically, as it already does for the other split units. The integrated
build's ROM comparison and `verify_game_rodata.py` still cover every linked
byte.

- **fades_flashes_and_wipes (no longer split, round-33):** `func_151814FC` updates per-player fade levels. It keeps
  `0.9f` and `0.01f` in saved float registers across its loop (`$f26`/`$f24`,
  beside `1.0f` and `0.0f`). An `extern f32` would be reloaded after each call
  in the loop, so the C spells them as literals. It loads
  `0.009f`, `0.004f`, `0.05f` and `-0.009f` once each. The raw HI16/LO16 pairs
  address `0x800A7294..0x800A72A8`, and the six ROM words are those values in
  the same order. The two words before them (`0x800A728C`, `0x800A7290`:
  0.01, -399.0) belong to `func_15180580`; once it matched in round-33 its C
  literals fill the gap, so the object `.rodata` became one contiguous 0x2C
  payload and the unit returned to a single whole-object placement. Round-45
  extends that payload to 0x44 with the literals of `func_15181D00`,
  `func_15181D70`, `func_15181E18` and `func_15181EE0` (see
  [record](game_1ac2f0_float_constants.md)).

- **particle_spread_and_emission (no longer split, round-35):** its two pools (`3FB33333` ×2 at 0x800A5FF0 for
  `func_1514FF44`/`func_15150178`, `3FD9999A` ×2 at 0x800A5FFC for `func_15153CCC`/`func_15153F18`) were
  separated by the word 0x800A5FF8 (`3F0F9DB3`, 0.561) of `func_1515080C`. Once that function matched with the
  literal `0.56100005f`, the object `.rodata` is one contiguous 0x14 payload and the unit returned to a single
  whole-object placement (see [record](game_17caf0_float_constants.md)).

- **liquid_column (no longer split, round-37):** its two pools (`BE828F5D BE028F5D` at 0x800AAFC0 for
  `func_151CD674`, `3E49BA5F 3DCCCCCD 40A26FC1` at 0x800AAFE4 for `func_151CDB94`) were separated by the seven
  words 0x800AAFC8..0x800AAFE3 of `func_151CD7BC`. Once that function matched with its own literals, the object
  `.rodata` is one contiguous 0x30 payload and the unit returned to a single whole-object placement (see
  [record](game_1fa770_float_constants.md)).

- **zone_triggers (no longer split, round-45):** its `0.2f` literal at 0x8009F5A8 (`func_150A0D8C`) and the
  `func_150A25D4` switch table at 0x8009F648 were separated by the words 0x8009F5AC..0x8009F647. Once
  `func_150A11C4` matched with its two switch tables and its `182.04445f` literal, and `func_150A104C` and
  `func_150A1DA0` took their constants as the literals `-10000.0f` and `0.01f`, the object `.rodata` is one
  contiguous 0xCC payload and the unit returned to a single whole-object placement (see
  [record](game_cde80_float_constant.md)).

- **text_boxes (no longer split, round-45):** its `func_1516AA70` switch table and `0.33333334f` literal at
  0x800A6CD8..0x800A6D5B and the `func_1516CC58`/`func_1516D0CC` pools at 0x800A6DBC..0x800A6DEB were separated by the
  24 words 0x800A6D5C..0x800A6DBB of `func_1516B6BC`. Once that function matched with its own literals, the object
  `.rodata` is one contiguous 0x114 payload, including the zero alignment word 0x800A6DC4 before the double `-90.0`, and
  the unit returned to a single whole-object placement (see [record](game_197f20_float_constants.md)).

- **sky_render (no longer split, round-45):** its `func_151108C4` switch table and literals at
  0x800A2E00..0x800A2F1F were separated from the `func_15111858` pool at 0x800A2F24 and the `func_15111AF4` switch
  table at 0x800A2F30 by the word 0x800A2F20 (`469C4000`, 20000.0) of `func_15110CFC`. Once that function matched with
  the literal `20000.0f`, the object `.rodata` is one contiguous 0x148 payload and the unit returned to a single
  whole-object placement (see [record](game_13d350_float_constants.md)).

- **creature_flock_members (no longer split, 2026-12-24):** its table at 0x800A7170 and the `func_15174BF0` word at 0x800A7174
  were separated from the `func_15175958` and `func_1517725C` pools at 0x800A717C by the word 0x800A7178 (`3C23D70A`,
  0.01), which `func_15175390` read through an `extern`. `func_15175390` stands between the two functions and is
  the word's only reader; written as the literal `0.01f` its code is unchanged, the object `.rodata` is one
  contiguous 0x4C payload equal to ROM 0x800A7170-0x800A71BC, and the unit returned to a single whole-object
  placement, checked per object; no link has run on it yet (see [record](game_1a20a0_float_constants.md)).

- **menu_and_match_flow (no longer split, 2026-12-24):** its twelve ranges (the tables and strings at 0x800AB570, seven jump
  tables and four pools) were contiguous in the ROM except for the three words 0x800ABA2C-0x800ABA38 (`3F5EB852
  358637BD 3C360B61`: 0.87, 0.000001, 0.011111111), which `func_151E4EE8` read through `extern` declarations.
  `func_151E4EE8` stands between `func_151E3344` (pool ending at 0x800ABA2C) and `func_151E565C` (table at
  0x800ABA38) and is the only reader of the three words, in this order of use. Written as literals its code is
  unchanged, the object `.rodata` is 0x520 bytes equal to ROM 0x800AB570-0x800ABA90 (55 relocated table words
  resolved, no padding), and the unit returned to a single whole-object placement, checked per object; no link has
  run on it yet (see [record](game_20b0d0_jump_table.md)).

- **actor_look_targets (no longer split, 2026-12-24):** its fourteen ranges (the tables at 0x80097D90, three jump tables and
  ten pools) were contiguous in the ROM except for the word 0x80098250 (`C7C34F80`, -99999.0) between the tables and
  the `func_15036CE8` jump table, which `func_15036C70` read through an `extern`. `func_15036C70` is the unit's first
  function with a literal and the word's only reader (`lwc1` at 0x15036CA8). As a plain replacement of the `extern`
  name the constant's load moved one instruction later; written as the loop over the block's two arrays,
  `arg0->block->first[i] = -99999.0f; arg0->block->second[i] = -99999.0f;` for `i` from 0 to 2, the function
  compiles to the ROM's code with one pool word. The object `.rodata` is then 0x960 bytes equal to ROM
  0x80097D90-0x800986F0 (272 relocated table words resolved, no padding), and the unit returned to a single
  whole-object placement, checked per object; no link has run on it yet (see
  [record](game_64120_float_constant.md)).

- **blood (no longer split, 2026-12-24):** its ten ranges (two runs of tables, the strings of `func_15135670`,
  four switch tables and three literal ranges) were separated by one gap, the 20 fragment profiles at
  0x800A3FD8-0x800A4117. The unit defines the profile table now, with eight of its elements keeping a name of their
  own ([record](game_blood_fragment_profiles.md)). The object `.rodata` is one contiguous 0xD88 payload equal to
  ROM 0x800A3C30-0x800A49B7, and the unit returned to a single whole-object placement.
- **actor_ground_impact (no longer split, 2026-12-24):** its tables at 0x800A0640 and its literal ranges at 0x800A06C4 and
  0x800A06D0 were separated by the one word 0x800A06CC (`401.0f` of `func_150CC6B8`), an extern read until that
  function's size stores were written directly after the assignment. The object `.rodata` is one contiguous 0xBC
  payload and the unit returned to a single whole-object placement at 0x800A0640 (see
  [record](game_f9430_float_constants.md)).
- **impact_ring_and_stomp (no longer split, 2026-12-24):** its table at 0x800A0500 and its two literal ranges at 0x800A0528
  and 0x800A05B0 were separated by the one word 0x800A05AC (`401.0f` of `func_150CAA04`), an extern read until that
  function's size stores were written directly after the assignment. The object `.rodata` is one contiguous 0xDC
  payload and the unit returned to a single whole-object placement at 0x800A0500 (see
  [record](game_f5d80_float_constants.md)).
- **drifting_models (no longer split, 2026-12-24):** its four tables at 0x800A19F0 and the `func_150F4570` pool at
  0x800A1A64 were separated from the `func_150F4DEC` pool at 0x800A1A98 by the zero word 0x800A1A84 and the two doubles
  0x800A1A88 and 0x800A1A90 of `func_150F4A38`, which stayed extern while the object began with the `func_150F4570`
  words (as literals they would have stood four bytes too early). With the tables defined in front, the doubles are
  written as literals, the object `.rodata` is one contiguous 0xBC payload, including that zero alignment word, and the
  unit returned to a single whole-object placement, checked per object; no link has run on it yet (see
  [record](game_121a20_float_constants.md)).

- **placed_object_mesh_and_sway (no longer split, 2026-12-24):** its two switch tables (0x800A3198, 0x800A3218) and four literal
  ranges (0x800A31B8, 0x800A31CC, 0x800A31F8, 0x800A32F0) were separated by 22 words that its functions read
  through externs: `func_1511AF30`'s four at 0x800A3188, `func_1511B51C`'s four at 0x800A31BC, ten at 0x800A31D0
  (`func_1511BB04`, `func_1511BE5C`, `func_1511BEBC`, `func_1511C548`, `func_1511CB2C`), the double `0.01` of
  `func_1511D9E4` at 0x800A3208 and `func_1511DBC4`'s two at 0x800A3210. Written as literals they leave every
  function's code as it was, the object `.rodata` is one contiguous 0x194 payload equal to the ROM from 0x800A3188 to
  0x800A331C, and the unit returned to a single whole-object placement, checked per object; no link has run on it
  yet (see [record](game_1483e0_jump_table.md)).

- **zone_effect_setup (no longer split, 2026-12-24):** its ranges at 0x80096580, 0x800965E4, 0x80096630 and 0x80096688
  were separated by 18 words at 0x80096640 that six of its functions read through externs, and one more extern
  word followed at 0x800966B4 (`func_150151D4`). Written as literals, with the two `arg0->unk_20` reads of
  `func_150142EC` written directly, they leave every function's code as it was; the object `.rodata` is one
  contiguous 0x138 payload equal to the ROM from 0x80096580 to 0x800966B8, and the unit returned to a single
  whole-object placement, checked per object; no link has run on it yet (see
  [record](game_40490_float_constants.md)).

- **camera_camera (no longer split, 2026-12-24):** its tables at 0x800A34B0 and its literal ranges at 0x800A34D0 and
  0x800A3558 were separated by the 38 words that its functions read through extern symbols, last the two
  `0.017453292f` words of `func_15125A6C` (0x800A3550, 0x800A3554). All are literals now. The object `.rodata` is
  0x100 bytes equal to ROM 0x800A34B0-0x800A35AF with no padding, and the unit returned to a single whole-object
  placement ([record](game_rodata_extern_float_literals.md)).

- **actor_movement_combat_and_animation (no longer split, 2026-12-24):** its nine ranges (three tables at 0x80099420, seven literal pools and
  the `func_1505E874` switch table at 0x80099540) were separated by 45 words that 20 functions read through extern
  symbols: 0x80099440-0x80099487, 0x800994A8-0x800994DB, 0x8009950C-0x8009953F and 0x80099690. All 45 are now
  literals of their functions. Forty-three were replaced in place without a change to any function's code;
  `func_1505A184` (0x800994BC) and `func_1505D34C` (0x80099520) keep the ROM's code with an `angle` local once the
  locals that the ROM never stores are gone ([record](game_83300_float_constants.md#whole-placement-2026-12-24)).
  The object `.rodata` is 0x280 bytes: one contiguous 0x278 payload equal to ROM 0x80099420-0x80099697, then eight zero
  alignment bytes. The unit returned to a single whole-object placement, checked per object; no link has run on it yet.

- **player_aim_and_actions (no longer split, 2026-12-24):** its seven ranges (four tables at 0x800996A0, the action table at
  0x800996D8, the `func_150642AC` table at 0x800997A0 with the `func_150642AC` and `func_15064B94` pools at
  0x800997D0, and the `func_15065A5C` table and pool from 0x80099880) were separated only by the four words
  0x80099790-0x8009979F, which `func_15063FA0` read through extern symbols (`3C8EFA35 42652EE0 42652EE0 43360B61`:
  pi/180, 180/pi twice, 65536/360). `func_15063FA0` lies between `func_150636F0` (action table) and `func_150642AC`,
  so the order check passes; the four are now literals and the function's code is unchanged. The object `.rodata` is
  0x370 bytes: one contiguous 0x364 payload equal to ROM 0x800996A0-0x80099A03, then twelve zero alignment bytes (the
  ROM is zero there too). The unit returned to a single whole-object placement, checked per object; no link has run
  on it yet. The offsets in the older player_aim_and_actions paragraph above are those of the earlier split layouts.

- **twin_jets_zone_lights_and_million_display (split again, 2026-12-24):** the unit had left the split tool when its literals became one
  contiguous 0x64 payload at 0x800A1D60. Its six tables at 0x800A1CC0..0x800A1D1F and the initializer of the local
  `kinds` array of `func_150FAE18` at 0x800A1D20 are now defined in the unit, so the object `.rodata` is 0xE0 bytes:
  0x70 of tables, 0x64 of literals and 12 zero alignment bytes. In the ROM the two parts are not adjacent: the 0x30
  bytes 0x800A1D30..0x800A1D5F between them are the four points of the data-only file `game_data_800A1D30.c`, which
  only `screen_fade_and_joint_fire` reads. The layout is one `const` range, `.rodata.127060_0` at 0x800A1CC0, and the pool
  `.rodata.127060_70` at 0x800A1D60. The initializer has no name; the section-relative reference to it (one
  HI16/LO16 pair of `func_150FAE18`, addend 0x60) is accepted because the unit has a single `const` range, and it is
  rebased on `__game_rodata_127060_0_base`. The 25 literal pairs are rebased on `__game_rodata_127060_70_base`. This
  is the one layout whose two pieces would be a single whole placement if the bytes between them were the unit's
  own (0x110 bytes equal to 0x800A1CC0..0x800A1DCF on a scratch copy that defines the points after
  `func_150FAE18`); whose they are is not shown ([row](game_rodata_tables.md), [file](game_data_files.md)). Checked
  per object; no link has run on it yet (see [record](game_127060_float_constants.md)).

- **patch_drips_fade_and_flash (split, 2026-12-24):** the unit's two tables at 0x800A0F70..0x800A0F9F, which `func_150E06D8`
  addresses, are now defined in the unit, so the object `.rodata` is 0x60 bytes: 0x30 of tables, 0x24 of literals and
  12 zero alignment bytes. In the ROM the two parts are not adjacent: the 0x14 bytes 0x800A0FA0..0x800A0FB3 between
  them are `harbour_draw_and_yaw`'s constant pair and literals, placed whole. The layout is one `const` range,
  `.rodata.10d7b0_0` at 0x800A0F70, and the pool `.rodata.10d7b0_30` at 0x800A0FB4. Both tables have names, so the
  three address pairs of `func_150E06D8` are relocated against the names; the nine literal pairs are rebased on
  `__game_rodata_10d7b0_30_base`. `harbour_draw_and_yaw`'s last literal (0x800A0FB0) is followed by this
  unit's first (0x800A0FB4) off a 16-byte address, which only one object gives: `harbour_draw_and_yaw` and `patch_drips_fade_and_flash` are
  parts of one original object (the `.data` at 0x80088980 shows the same for `level_update_harbour` to `patch_drips_fade_and_flash`,
  [file](game_data_files.md)). The tables in front start and end on 16-byte addresses, so their place agrees with
  that without showing it. The units are not merged; compiled as one file with the tables defined before
  `harbour_draw_and_yaw`'s pair, the object's `.rodata` is the ROM's 0x800A0F70..0x800A0FD7 and eight zero bytes (with the
  pair first, as the order of the code would give, it is not). Checked per object; no link has run on it yet (see
  [record](game_10d7b0_float_constants.md)).

- **game_114B80 and game_115F30 (no longer units, 2026-12-24):** each had two rows in the table above, for the
  pools at 0x800A1350 and 0x800A1374 and at 0x800A1384 and 0x800A13B8. Both had left the split tool before, when
  the words between their pools became literals ([complete pools](game_rodata_complete_pools.md)), and the rows had
  stayed. The two are now part of `tracer_streams_and_blasts`
  ([merge](../boundaries/game/families/game_raw_actor_classification_emitter.md#merged-object-at-0xe68b00xe9890)),
  whose object `.rodata` is one contiguous 0x258 payload at 0x800A1190, tables first and then the literals of the
  five former units, with a single whole-object placement; the GAME image built with it is byte-identical to the ROM's (see
  [record](game_113d60_float_constants.md)).

- **split_half_and_raptor_nest (split, 2026-12-24):** the unit's four extern floats became literals: `0.99f`, `0.97f` and
  `0.95f` of `func_150D13A0` (0x800A08B0..0x800A08BB) and `0.2489f` of `func_150D149C` (0x800A08C0). No other
  reference code names an address in 0x800A08A8..0x800A08CF and no function's code changed. The object's `.rodata`
  is the four words in one run of 0x10 bytes; in the ROM a zero word (0x800A08BC) stands between the third and the
  fourth, and both runs start on a 16-byte address. One object would write the four words without a gap, so the
  unit holds two original objects, each with its own aligned `.rodata`. The layout is two pools,
  `.rodata.fe850_0` at 0x800A08B0 and `.rodata.fe850_c` at 0x800A08C0; no unit boundary is changed, and where the
  second object starts is not registered (of the three later functions only `func_150D1410` starts on a 16-byte
  code address). The zero words 0x800A08A8..0x800A08AF, 0x800A08BC and 0x800A08C4..0x800A08CF are alignment
  padding, read by no code, and are not placed. Checked per object (code with the literal pairs resolved at the
  two placements, and both pieces against the ROM); no link has run on it yet.

- **lights_and_zone_actions (split, 2026-12-24):** the unit's two extern floats became literals: `0.071f` of
  `func_1515F850` (0x800A6530) and `0.01f` of `func_1515FC60` (0x800A6534). No other reference code names an
  address in 0x800A6528..0x800A653F and no function's code changed. The object's `.rodata` is four words in one
  run of 0x10 bytes: the two `32767.0f` of `func_1515F040` and `func_1515F0AC`, which the unit owned, and the two
  new ones. In the ROM eight zero bytes (0x800A6528..0x800A652F) stand between the second and the third word and
  both runs start on a 16-byte address. One object would write the four words without a gap, so the unit holds
  two original objects, each with its own aligned `.rodata`; the second starts after `func_1515F0AC` and at
  or before `func_1515F850`, and where exactly is not registered. The layout is two pools, `.rodata.18a8f0_0` at
  0x800A6520 and `.rodata.18a8f0_8` at 0x800A6530; no unit boundary is changed. The zero bytes
  0x800A6528..0x800A652F and 0x800A6538..0x800A653F are alignment padding, read by no code, and are not placed.
  Checked per object (code with the literal pairs resolved at the two placements, and both pieces against the
  ROM); no link has run on it yet.

- **camera_overview (split, 2026-12-24):** the unit's extern float became a literal: `0.017453292f` of
  `func_15121C00` (0x800A3430). No other reference code names the word and the function's code is unchanged. The
  object's `.rodata` is three words in one run: the two seeds of `func_151219D0`, which the unit owned, and the new
  one. In the ROM eight zero bytes (0x800A3428..0x800A342F) stand between the second and the third word and both
  runs start on a 16-byte address. One object would write the three words without a gap, so the unit holds two
  original objects: `func_151219D0` in the first and `func_15121C00` in the second (which of the two holds the
  unit's third function, `func_15121C64`, is not shown by this). The layout is two pools, `.rodata.14ee80_0` at
  0x800A3420 and `.rodata.14ee80_8` at 0x800A3430; no unit boundary is changed. The zero bytes
  0x800A3428..0x800A342F and 0x800A3434..0x800A343F are alignment padding, read by no code, and are not placed.
  Checked per object; no link has run on it yet (see [record](game_14ee80_float_constants.md)).

- **placed_object_update_and_draw (split, 2026-12-24):** the unit's extern float became a literal: `182.04445f` of
  `func_1511473C` (0x800A2F60). No other reference code names the word and the function's code is unchanged. The
  object's `.rodata` is three words in one run: the two of `func_15112520`, which the unit owned, and the new one.
  In the ROM eight zero bytes (0x800A2F58..0x800A2F5F) stand between the second and the third word and both runs
  start on a 16-byte address. One object would write the three words without a gap, so the unit holds two
  original objects; the second starts after `func_15112520` and at or before `func_1511473C`, and where exactly
  is not registered. The layout is two pools, `.rodata.13f9d0_0` at 0x800A2F50 and `.rodata.13f9d0_8` at
  0x800A2F60; no unit boundary is changed. The zero bytes 0x800A2F58..0x800A2F5F and 0x800A2F64..0x800A2F6F are
  alignment padding, read by no code, and are not placed. Checked per object; no link has run on it yet (see
  [record](game_13f9d0_float_constants.md)).

- **projection_footsteps_and_sparks (split, 2026-12-24):** the unit's extern float became a literal: `20000.0f` of `func_15012370`
  (0x80096560), its first function. No other reference code names the word and the function's code is unchanged.
  The object's `.rodata` is two words in one run: the new one and the `0.97f` of `func_150124A0`, the unit's last
  function, which the unit owned at 0x80096570. In the ROM twelve zero bytes stand between the two and both
  start on a 16-byte address; one object would write them without a gap, so the unit holds two original objects.
  The second starts at `func_15012470` or at `func_150124A0` (both start on 16-byte code addresses; neither is
  preceded by padding words), and which is not registered. The layout is two pools, `.rodata.3f820_0` at
  0x80096560 and `.rodata.3f820_4` at 0x80096570: here the new word stands before the piece the unit had, as its
  function stands before the other in the code. No unit boundary is changed. The zero bytes
  0x80096564..0x8009656F and 0x80096574..0x8009657F are alignment padding, read by no code, and are not placed.
  Checked per object; no link has run on it yet (see [record](game_3f820_float_constant.md)).

## Full-unit proof

`linked_aliases.prepare_game` proves a split GAME unit as the build links it.
The unsplit object's rodata relocations and text references are checked first,
as for a single placement. `split_game_rodata.split` then splits the object,
and each `.rodata.<unit>_<offset>` sub-pool is linked at its reviewed address.
Each `__game_rodata_<unit>_<offset>_base` symbol is defined as that address minus
the offset. `game_rodata_split_placements` accepts a unit only when:

- its object rodata extent equals the `LAYOUTS` extent;
- the script has no whole-unit `.rodata` input;
- every range has one placement, one exact `SIZEOF` assertion and one base
  definition with the matching offset;
- every address is word aligned.

The complete linked `.text` must equal the unit's ROM bytes, which proves every
rebased HI16/LO16 pair. Each linked sub-pool must also equal ROM game data at
its address.

This lets `finish` prove terminal padding in split units. `func_15195738` is
the last member of `actor_impact_effects`. Its 120-byte span ends in 8 zero alignment
bytes that only the complete object contains, so it reached `CURRENT (0)` once
the unit could be linked.

- **game_58F80:** `func_1502EAFC` matched as a six-case `switch`, so the
  object now emits its jump table after the reviewed `func_1502DB20` table.
  The raw dispatch (`sltiu at,t7,6`, then `lui`/`lw` of `jtbl_80096F04_game` at
  text offsets 0x3040/0x3048) addresses `0x80096F04`, whose six ROM words are the
  case targets listed above. The 12 bytes between the tables
  (`0x80096EF8`..`0x80096F03`: 0.1, 0.1, 20000.0) were then still read
  through externs, so the unit is split at 0x100. The object
  `.rodata` is 0x120 bytes: 0x118 of payload and 8 zero alignment bytes.
  In round-29 `func_1502EC34` matched as a seven-case `switch` (cases 1..7);
  its raw dispatch (`lui`/`lw` of `jtbl_80096F1C_game` at text offsets
  0x3180/0x3188, addresses 0x1502EC50/0x1502EC58) addresses `0x80096F1C`,
  directly after the `func_1502EAFC` table, and its seven ROM words are the
  case targets in the table above. The compiled table follows at object
  offset 0x118 and becomes `.rodata.58f80_118`; the object `.rodata` is now
  0x140 bytes. The two words after the table, `0x80096F38` = `40233333`
  (2.55f) and `0x80096F3C` = `3CC90FDB` (0.024543693f), are read only by
  `func_1502EC34` in the reference asm; the C writes them as literals, which
  compile to object offsets 0x134/0x138 and become the literal sub-pool
  `.rodata.58f80_134` (0x13C of payload and 4 zero alignment bytes).
  In round-33 `func_1502E4C4` matched. Its view loop passes `20000.0f` to
  `func_150A6360`, loaded by `lui`/`lwc1` at `1502E74C`/`1502E77C` from
  `0x80096F00` (`469C4000`). The C writes it as a literal. It compiles to
  object offset 0x100, between the `func_1502DB20` table and the
  `func_1502EAFC` table, so the later ranges move up by 4. The sections are
  now `.rodata.58f80_100` (the literal, at `0x80096F00`), `.rodata.58f80_104`,
  `.rodata.58f80_11c` and `.rodata.58f80_138`, each at the same runtime address
  as before. The object `.rodata` is 0x140 bytes of payload with no alignment
  tail. The two words at `0x80096EF8`/`0x80096EFC` (0.1f, 0.1f) are still read
  through externs by the unmatched `func_1502DF38`.
  In round-42 `func_1502DF38` matched. Its two zero-scale fallbacks each load
  `0.1f` (`3DCCCCCD`) from `0x80096EF8` and `0x80096EFC`. The C writes both as
  literals. They compile to object offsets 0x100 and 0x104, so the later
  ranges move up by 8: `.rodata.58f80_100` is now these two words at
  `0x80096EF8`, followed by `.rodata.58f80_108`, `.rodata.58f80_10c`,
  `.rodata.58f80_124` and `.rodata.58f80_140`, each at the same runtime
  address as before. The object `.rodata` is 0x148 bytes of payload and 8
  zero alignment bytes.

## Validation

On the real compiled objects, the splitter reproduces `.text` byte for byte and
rebinds exactly the sites listed above. The four `finish` runs each reported
`CURRENT (0)` and `AGENT_ACTION: STOP_MATCHED`, with source-unit layout,
progress and whitespace gates passed. See the pull request that adds this
record for the tested commit and the clean `verify-batch` result.

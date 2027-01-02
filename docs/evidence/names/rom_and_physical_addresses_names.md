# ROM offsets and physical matrix addresses

[Names and their evidence](README.md)

These US names await review.

These values are absolute symbols. The loader adds offsets before
reading from the ROM. The display list commands instead take a
physical RDRAM address. The declarations and casts keep the forms
that put the constants in the address relocations.

The first two spawn ranges have sizes 0xF0 and 0x300. Dividing by
the [record size](../data-layout/us_spawn_records.md) gives five
and sixteen entries. The next byte begins the flat archive.
[The loader](../../../src/game/system/flat_asset_cache_and_tint.c) walks the size table
from that address. A separate [directory lookup](../../../src/game/system/asset_directory.c)
starts after the flat archive and its alignment gap.

## ROM

| Was | Name | Evidence |
| --- | --- | --- |
| `D_2D4B0` | `gGraphicsMicrocodeRomBase` | [microcode_load](../../../src/game/cutscenes/cutscene_tracks.c) adds this number to both text and data starts for the primary and alternate ranges. |
| `D_1A33F0` | `gSpawnDefaultPrefixRomStart` | [spawns_load_level](../../../src/game/levels/spawn_data.c) reads from here up to the next prefix in the default case. |
| `D_1A34E0` | `gSpawnMatchPrefixRomStart` | The eight named match cases select this longer prefix instead. It ends at the first flat asset. |
| `D_1A37E0` | `gFlatAssetRomStart` | `flat_asset_rom_address` starts here and adds the stored sizes of all earlier slots. [The size reader](../../../src/game/levels/level_model_and_collision.c) starts the same running address here. |
| `D_AB1950` | `gAssetDirectoryRomStart` | The directory walkers all start at the [asset table](../../../config/rzip_layouts.json) of the US ROM. A path of depth zero returns this position. |

## Physical matrix addresses

| Was | Name | Evidence |
| --- | --- | --- |
| `D_89470` | `gMatrixIdentityPhysical` | [The shadow draw](../../../src/game/rendering/projected_shadows.c) writes this address after 0xDA380003. It is the physical address of `gMatrixIdentity`. Two static modelview loads use it too. |
| `D_C3E98` | `gActorModelIdentityPhysical` | [actor_draw_model](../../../src/game/actors/actor_draw_and_pose.c) calls `guMtxIdent` at 0x800C3E98 then issues the same matrix command with the physical address. |

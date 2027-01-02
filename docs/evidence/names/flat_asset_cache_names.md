# Flat asset references and level scratch memory

[Names and their evidence](README.md)

These US names await review.

See the [load and release scan](../../../src/game/system/flat_asset_cache_and_tint.c),
[normal release](../../../src/game/system/texture_list_release.c) and
[delayed and immediate release](../../../src/game/placed_objects/texture_bindings_and_release.c).

## Loading and release

The state byte in `gFlatAssetUsers` has separate semantics. The low
values count down, while 0x40 indicates a pending decode with an
input buffer and offset. The scan decodes into the cache entry, frees
the input and clears that bit.

The display list loader visits texture image commands (0xFD) until
end of list (0xDF). When asked for a list, it records each asset
index once using a bitmap. `display_list_release_textures` reads the
count followed by the halfword indices. The two-word tint commands
write primitive and environment colors with their respective alpha
arguments.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D9F58` | `gFlatAssetScanFirst` | Low end of an inclusive range. Loading and release lower this index. flat_assets_reset initializes it to 0xFFFF. |
| `D_800D9F5C` | `gFlatAssetScanLast` | High end, -1 for no pending range. The release scan clears both bounds and requeues surviving entries. |
| `D_800DBDBA` | `gFlatAssetScanTicks` | Loading uncached data sets 5. Each eligible scan counts down once. While nonzero, a pending range is scanned even when gFlatAssetScanRestricted is set. |
| `D_800DBDBC` | `gFlatAssetReleaseIndex` | The release loop writes -1 at entry to the range, the asset index before each free on expiry and -2 after the loop. |

## Scratch memory

The [boot loader](../../../src/main/init_1050.c) passes the area set
by [memory_set_limits](../../../src/main/init_3930.c) to the
[decoder](../../../src/main/init_6240.s). At `0x8000625C` the third
argument becomes the base of the decoding tables.
[Collision setup](../../../src/game/levels/level_model_and_collision.c) and the
[visibility routine](../../../src/game/rendering/visibility_triangle_filter.s) show the second
use of that memory. The assembly keeps its address labels.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D3668` | `gVisibilityTriangleMarks` | One byte per triangle. The visibility code in visibility_triangle_filter.s starts here. The reader in projected_shadows.c accepts a triangle when its byte is 1. |
| `D_800D366C` | `gVisibilityTriangleMarksEnd` | The exclusive end is the start plus the maximum triangle count rounded up to eight. visibility_triangle_filter.s clears the span. |
| `func_150081E4` | `level_clear_transient_pointers` | During level_load, clears the mark pointer, trigger volume and flare pointers, motion trails, falling health pieces and the air gauge display list. |

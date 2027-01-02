# Asset directory reads and relocation

[Names and their evidence](README.md)

These US names await review.

[Asset loading](../../../src/game/system/asset_directory.c) walks a
path one component at a time. A directory entry consists of
two words. The low 28 bits of the second give a stored length,
the top bit marks a final entry and bits 28 to 30 select
compression. The offset in the first word is relative to the
directory being read. The same entry layout appears in the
[US directory evidence](../data-layout/us_asset_directory_reconstruction.md).

Resolving an address, allocating a result and reading into memory
provided by a caller are distinct operations. The names follow
the destination and return value in each path.

## Entry cache

The cache compares the entry address with its high bit set.
A hit moves an entry to the end even when the miss count has
not advanced. The counter is stored, but a hit is determined
by the address comparison alone.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800C3D60` | `gAssetTableMissCount` | Incremented only after all sixteen addresses fail to match. Both a refill and a promoted hit record the current value. |
| `D_800C3D68` | `gAssetTableCache` | Sixteen entries at a stride of 0x10. Each stores a tagged ROM address, the counter and the two directory words. |
| `D_800C3E58` | `gAssetTableCacheTail` | The address of slot 15. On a hit the code copies the saved entry here after shifting subsequent entries down. |
| `func_1502AB04` | `asset_cache_table_entries` | Discards a prefix and appends the given number of consecutive eight-byte directory entries at the end. A miss supplies two. |

## Directory paths

[Actor model assignment](../../../src/game/actors/actor_spawning_and_shots.c)
saves the address of the animation directory. [Animation startup](../../../src/game/actors/actor_movement_combat_and_animation.c)
reads two entries at the descriptor index, directly from this
address or by walking the longer path. The slice helper adds
the base even to a zero-size record. The in-memory relocation
pass used by asset_load_relocated handles zero sizes separately.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502B020` | `asset_find_rom_address` | Follows a counted path. Optionally writes the low 28 size bits and returns the target ROM address or null for an empty path component. |
| `func_1502AF04` | `asset_read_directory_slice` | Reads a run of entries via a 16-byte aligned transfer, adds the directory base to every offset and returns a pointer into the supplied area. |
| `func_1502B110` | `asset_read_directory_slice_by_path` | Uses the supplied root or the main directory and walks all but the final component. That last component is the starting index of the slice. |
| `func_1502B4A8` | `asset_relocate_directory` | A zero count requests a scan to the first high-bit terminator. Strips flag bits and adds the base except on offset -1 or zero length, where it stores zero. |

## Reading into a caller buffer

[Spawn loading](../../../src/game/levels/spawn_data.c) uses the
size query before allocation, then passes the address just
past the prefix to the reader. [Ground sprites](../../../src/game/zones/zone_lights_and_ground_sprites.c)
pass the choice array and its size. The final transfer length
rounds up to a multiple of 16, so the limit alone does not
describe the number of bytes transferred.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1502B9B4` | `asset_get_path_load_size` | Returns an even byte count for an uncompressed entry. For compression code 1 reads the first word from the asset and returns it directly. |
| `func_1502B8E0` | `asset_load_path_into` | Resolves the path before handing the destination, size flags and optional limit to asset_read_into. |
| `func_1502B224` | `asset_read_into` | Rounds the stored size to even, applies a nonzero limit before the transfer alignment and reads into the caller buffer or via a temporary compressed buffer. Returns the resulting size. |

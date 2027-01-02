# Collision layers and per-view visibility rows

[Names and their evidence](README.md)

These US names await review.

The [triangle reader](../../../src/game/levels/level_geometry.c) writes through
pointers selected by [the layer switch](../../../src/game/collision/collision_surfaces.s).
[Level construction](../../../src/game/levels/level_model_and_collision.c) uses layers 0 and 1
for level lists and layer 2 for placed objects. The fourth slot is allocated
in the tables. These names make no assumption about its use.

The [view update](../../../src/game/collision/ground_queries_and_spatial_tree.c) chooses a leaf with
integer camera coordinates. Compare the [stream indexer](../../../src/game/rendering/visibility_row_index.s)
and the [row decoder](../../../src/game/rendering/view_box_and_visibility.s) to distinguish the
compressed stream from the row starts and decoding tree.

## Display lists and layer storage

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D2C28` | `gCollisionSegmentBases` | The vertex command indexes these 16 words with address bits 24 through 27. game_main zeroes slot 0. |
| `D_800D2C2C` | `gCollisionSegmentOneBase` | Alias of slot 1, cleared immediately before the placed-object pass. |
| `D_800D2C68` | `gCollisionVertexSegment` | The reader subtracts this byte shifted left 24 when resolving a segmented vertex address. The object pass sets 1 and restores 0. |
| `D_800B0DC8` | `gCollisionTriangleLimit` | The base returned by memory_alloc plus the level's requested triangle storage size. The allocation cursor starts at the base. |
| `D_800B0DE4` | `gCollisionTotalTriangles` | Cleared before allocation and incremented by the final count at each collision_layer_end. |
| `D_800DBDE8` | `gCollisionLayerBounds` | The layer allocator reserves eight bytes per triangle here. The layer selector installs this pointer in gCollisionTriangleBounds for minimum and maximum X and Z. |
| `D_800DBDF8` | `gCollisionLayerHeights` | The next four bytes per triangle hold the minimum and maximum Y selected through gCollisionTriangleHeights. |
| `D_800DBE1C` | `gCollisionLayerCountsFromOne` | Alias at gCollisionLayerCounts + 1. collision_get_max_triangles seeds from slot 0 and visits the next three words up to gVisibilityRowBytes. |
| `D_800DBE20` | `gCollisionLayerCount2` | Alias of the placed-object layer's count, cleared by collision_alloc_triangles. |
| `D_800DBE24` | `gCollisionLayerCount3` | Last count slot. The next halfword begins the visibility fields. |
| `D_800DBE63` | `gCollisionUseFullBounds` | When set, the triangle reader writes the full signed halfword range on all three axes in place of per-vertex extrema. |

## Camera leaf and visibility decoding

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DBDC0` | `gViewLeafCameraIndex` | view_update_leaf saves the argument used to select the camera and the visibility row slot. |
| `D_800DBDC4` | `gViewLeafIndex` | Saves the result of spatial_tree_leaf_index before the row comparison. |
| `D_800DBDC8` | `gViewLeaf` | Saves the spatial_tree_find_leaf result passed to the index lookup. |
| `D_800DBDCC` | `gViewLeafX` | Camera X truncated to the integer search coordinate, stored back as float. |
| `D_800DBDD0` | `gViewLeafZ` | Camera Z truncated in the same way. |
| `D_800DBE30` | `gVisibilityRowIndices` | Four halfwords. A change in the camera's leaf index updates that slot and calls visibility_decode_row for that view. |
| `D_800DBE32` | `gVisibilityRowIndex1` | Alias of slot 1 cleared during collision_tree_alloc. |
| `D_800DBE34` | `gVisibilityRowIndex2` | Alias of slot 2 cleared in the same sequence. |
| `D_800DBE36` | `gVisibilityRowIndex3` | Alias of slot 3 immediately before gCollisionCount. |
| `D_800BE5D0` | `gVisibilityStream` | The indexer stores the compressed input. A missing stream clears this pointer and the decoder checks it before reading. |
| `D_800BE5D4` | `gVisibilityRowStarts` | The indexer records one start position per row. The decoder indexes these words with the per-view row number. |
| `D_800BE5D8` | `gVisibilityDecodeTree` | Codebook expansion builds this tree and the decoder follows its branches for each symbol. |

## Address bounds

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15001B08` | `collision_tree_alloc_end` | actor_create_death_drips uses this empty routine's address as the exclusive upper bound of the interval beginning at collision_tree_alloc. |
| `func_1500310C` | `level_load_header_end` | pulsing_model_2_create uses this address as the upper bound of the scan from level_load_header. |

# Heap allocation requests

[Names and their evidence](README.md)

These US names await review.

[The allocator](../../../src/main/init_3C40.c) saves the five arguments in order before any early return. A failed request therefore updates these words too. They describe the incoming request, including the original unrounded size.

The four-argument wrapper supplies zero for fromEnd and forwards its last argument as failureMode. [Startup](../../../src/main/init_1050.c) requests both frame buffers from the other end with tag 0xFF and alignment index 3.

## Request fields

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800380C0` | `gHeapRequestBytes` | The incoming byte count before the eight-byte minimum and alignment adjustments. |
| `D_800380C4` | `gHeapRequestTag` | The tag is shifted into the top byte of the block's taggedSize. |
| `D_800380C8` | `gHeapRequestAlignmentIndex` | Selects one of five offset and mask pairs. Index 2 also rounds the requested size to a multiple of 16. |
| `D_800380CC` | `gHeapRequestFromEnd` | Zero scans forward from the free list head. Nonzero scans backward from its tail and places the allocation at the high end. |
| `D_800380D0` | `gHeapRequestFailureMode` | Mode 1 rejects the request early when the largest free block is below 0x7800. On exhaustion mode 0 reports a heap lockup. |

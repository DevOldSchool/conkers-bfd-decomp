#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_3BD0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void memory_init(void) {
    gHeapFirstBlock = &gHeapStart.header;
    gHeapFirstBlock->next = 0;
    gHeapFirstBlock->prev = 0;
    gHeapFirstBlock->taggedSize = gHeapEnd - (u32)&gHeapStart - 0x14;
    ((AllocatorFreeBlock *)gHeapFirstBlock)->nextFree = 0;
    ((AllocatorFreeBlock *)gHeapFirstBlock)->prevFree = 0;
    gHeapFreeHead = gHeapFreeTail = (AllocatorFreeBlock *)gHeapFirstBlock;
    gHeapLargestBlock = (AllocatorFreeBlock *)gHeapFirstBlock;
}

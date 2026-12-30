#include "types.h"
#include "globals.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/main/init_3C40.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

s32 osSetIntMask(s32);

s32 memory_alloc_block(s32, s32, s32, s32, s32);

s32 memory_alloc(s32 bytes, s32 tag, s32 alignmentIndex, s32 failureMode) {
    return memory_alloc_block(bytes, tag, alignmentIndex, 0, failureMode);
}

/* Size of the largest free block. */
s32 gHeapLargestSize = 0x10000000;
void func_850AD770(void);
void memory_find_largest_block(void);

s32 memory_alloc_block(s32 bytes, s32 tag, s32 alignmentIndex, s32 fromEnd, s32 failureMode) {
    AllocatorBlock *allocated;
    AllocatorFreeBlock *block;
    u32 remainder;
    u32 size;
    AllocatorFreeBlock *nextFree;
    AllocatorBlock *previous;
    AllocatorBlock *following;
    AllocatorBlock *oldNext;
    AllocatorFreeBlock *prevFree;
    s32 offset;
    s32 mask;
    s16 offsets[5] = { 3, 7, 0xF, 0x3F, 0x1FFF };
    s16 masks[5] = { ~3, ~7, ~0xF, ~0x3F, ~0x1FFF };
    s32 interruptMask;

    gHeapRequestBytes = bytes;
    gHeapRequestTag = tag;
    gHeapRequestAlignmentIndex = alignmentIndex;
    gHeapRequestFromEnd = fromEnd;
    gHeapRequestFailureMode = failureMode;
    if (alignmentIndex == 2) {
        bytes = (bytes + 0xF) & ~0xF;
    }
    if (bytes < 8) {
        bytes = 8;
    }
    bytes = (bytes + 3) & ~3;
    offset = offsets[alignmentIndex];
    mask = masks[alignmentIndex];
    if (failureMode == 1 && gHeapLargestSize < 0x7800) {
        return 0;
    }
    interruptMask = osSetIntMask(1);
    if (fromEnd == 0) {
        block = gHeapFreeHead;
    } else {
        block = gHeapFreeTail;
    }
    for (;;) {
        if (block == 0) {
            osSetIntMask(interruptMask);
            if (failureMode == 0) {
                gLastActivity = ACTIVITY_MAIN_CODE_LOCKUP | LOCKUP_HEAP_OUT_OF_MEMORY;
                func_850AD770();
            }
            return 0;
        }
        size = block->header.taggedSize;
        /* The aligned payload address; the block header sits just below it. */
        allocated = (AllocatorBlock *)(((s32)block + offset + sizeof(AllocatorBlock)) & mask);
        if ((u32)((u8 *)block + size + sizeof(AllocatorBlock)) >= (u32)allocated + bytes) {
            break;
        }
        if (fromEnd == 0) {
            block = block->nextFree;
        } else {
            block = block->prevFree;
        }
    }
    if (fromEnd == 0) {
        // RULE-EXCEPTION: in-place update, reference keeps allocated in $a3 from 0x80003E2C (addiu $a3,$v0,-12); repeating the alignment expression here instead scores 245; allocated = allocated - 1 also scores 0
        allocated--;
        following = (AllocatorBlock *)((u32)allocated + bytes + sizeof(AllocatorBlock));
        remainder = (u32)block + size -
                    ((u32)allocated + bytes);
    } else {
        allocated = (AllocatorBlock *)((((u32)block + size -
                                        bytes + sizeof(AllocatorBlock)) & mask) - sizeof(AllocatorBlock));
        following = block->header.next;
        remainder = (u32)allocated - (u32)block;
    }
    previous = block->header.prev;
    nextFree = block->nextFree;
    prevFree = block->prevFree;
    if (fromEnd == 0) {
        if (remainder >= sizeof(AllocatorFreeBlock)) {
            following->next = block->header.next;
            following->taggedSize = remainder - sizeof(AllocatorBlock);
            if (following->next != 0) {
                following->next->prev = following;
            }
            remainder = 0;
            ((AllocatorFreeBlock *)following)->nextFree = nextFree;
            ((AllocatorFreeBlock *)following)->prevFree = prevFree;
            if (nextFree != 0) {
                nextFree->prevFree = (AllocatorFreeBlock *)following;
            } else {
                gHeapFreeTail = (AllocatorFreeBlock *)following;
            }
            if (prevFree != 0) {
                prevFree->nextFree = (AllocatorFreeBlock *)following;
            } else {
                gHeapFreeHead = (AllocatorFreeBlock *)following;
            }
        } else {
            following = block->header.next;
            if (nextFree != 0) {
                nextFree->prevFree = prevFree;
            } else {
                gHeapFreeTail = prevFree;
            }
            if (prevFree != 0) {
                prevFree->nextFree = nextFree;
            } else {
                gHeapFreeHead = nextFree;
            }
        }
        if (previous == 0) {
            gHeapFirstBlock = allocated;
        } else {
            previous->next = allocated;
            previous->taggedSize = (previous->taggedSize & 0xFF000000) |
                                   ((u32)allocated - (u32)previous - sizeof(AllocatorBlock));
        }
        allocated->next = following;
        allocated->prev = previous;
        allocated->taggedSize = ((u32)tag << 24) | (remainder + bytes);
        if (following != 0) {
            following->prev = allocated;
        }
    } else if (remainder >= sizeof(AllocatorFreeBlock)) {
        allocated->next = block->header.next;
        allocated->prev = &block->header;
        allocated->taggedSize = ((u32)tag << 24) |
                               ((u32)((u8 *)block + size + sizeof(AllocatorBlock)) - (u32)allocated - sizeof(AllocatorBlock));
        oldNext = allocated->next;
        if (oldNext != 0) {
            oldNext->prev = allocated;
        }
        block->header.next = allocated;
        block->header.taggedSize = remainder - sizeof(AllocatorBlock);
    } else {
        allocated = (AllocatorBlock *)((((u32)block + offset + sizeof(AllocatorBlock)) & mask) - sizeof(AllocatorBlock));
        allocated->next = following;
        allocated->prev = previous;
        allocated->taggedSize = ((u32)tag << 24) |
                               ((u32)((u8 *)block + size + sizeof(AllocatorBlock)) - (u32)allocated - sizeof(AllocatorBlock));
        if (nextFree != 0) {
            nextFree->prevFree = prevFree;
        } else {
            gHeapFreeTail = prevFree;
        }
        if (prevFree != 0) {
            prevFree->nextFree = nextFree;
        } else {
            gHeapFreeHead = nextFree;
        }
        if (previous == 0) {
            gHeapFirstBlock = allocated;
        } else {
            previous->next = allocated;
            previous->taggedSize = (previous->taggedSize & 0xFF000000) |
                                   ((u32)allocated - (u32)previous - sizeof(AllocatorBlock));
        }
        if (allocated->next != 0) {
            allocated->next->prev = allocated;
        }
        if (allocated->prev != 0) {
            allocated->prev->next = allocated;
        }
    }
    if (block == gHeapLargestBlock) {
        memory_find_largest_block();
    }
    osSetIntMask(interruptMask);
    return (s32)(allocated + 1);
}
void memory_free(void *arg0) {
    AllocatorFreeBlock *block;
    AllocatorFreeBlock *neighbor;
    AllocatorFreeBlock *cursor;
    s32 merged;
    volatile s32 mask; // volatile: the ROM stores it to its home (sw $v0,0x1C($sp) at 0x800040A0) and loads it back (lw $a0,0x1C($sp) at 0x8000423C); without it 617

    if (arg0 != 0) {
        cursor = (AllocatorFreeBlock *)((AllocatorBlock *)arg0 - 1);
        block = cursor;
        merged = 0;
        mask = osSetIntMask(1);
        neighbor = (AllocatorFreeBlock *)cursor->header.prev;
        *(u8 *)&cursor->header.taggedSize = 0;
        if ((neighbor != 0) && ((neighbor->header.taggedSize >> 24) == 0)) {
            neighbor->header.next = cursor->header.next;
            neighbor->header.taggedSize += cursor->header.taggedSize + 0xC;
            if (neighbor->header.next != 0) {
                neighbor->header.next->prev = &neighbor->header;
            }
            block = neighbor;
            merged = 1;
        }
        neighbor = (AllocatorFreeBlock *)block->header.next;
        if ((neighbor != 0) && ((neighbor->header.taggedSize >> 24) == 0)) {
            block->header.next = neighbor->header.next;
            block->header.taggedSize += neighbor->header.taggedSize + 0xC;
            if (block->header.next != 0) {
                block->header.next->prev = &block->header;
            }
            block->nextFree = neighbor->nextFree;
            if (block->nextFree != 0) {
                block->nextFree->prevFree = block;
            }
            cursor = neighbor->prevFree;
            if (cursor == 0) {
                gHeapFreeHead = block;
                block->prevFree = 0;
            } else if (cursor != block) {
                block->prevFree = cursor;
                if (block->prevFree != 0) {
                    block->prevFree->nextFree = block;
                }
            }
            merged = 1;
        }
        if (merged == 0) {
            cursor = gHeapFreeHead;
            if (cursor == 0) {
                block->nextFree = 0;
                block->prevFree = 0;
                gHeapFreeHead = block;
            } else if ((u32)block < (u32)cursor) {
                block->nextFree = cursor;
                block->prevFree = 0;
                cursor->prevFree = block;
                gHeapFreeHead = block;
            } else {
                for (;;) {
                    if (cursor->nextFree == 0) {
                        block->nextFree = 0;
                        block->prevFree = cursor;
                        cursor->nextFree = block;
                        break;
                    }
                    if ((u32)block < (u32)cursor->nextFree) {
                        block->nextFree = cursor->nextFree;
                        block->prevFree = cursor;
                        block->nextFree->prevFree = block;
                        cursor->nextFree = block;
                        break;
                    }
                    cursor = cursor->nextFree;
                }
            }
        }
        if (block->nextFree == 0) {
            gHeapFreeTail = block;
        }
        if ((u32)gHeapLargestSize < block->header.taggedSize) {
            gHeapLargestSize = block->header.taggedSize;
            gHeapLargestBlock = block;
        }
        osSetIntMask(mask);
    }
}
void memory_free(void *);
s32 osSetIntMask(s32);
void hud_init_layouts(void);

void memory_age_blocks(void) {
    u32 tag;
    AllocatorBlock *block;
    s32 mask;

    mask = osSetIntMask(1);
    block = gHeapFirstBlock;
    if (block != 0) {
        do {
            tag = block->taggedSize >> 24;
            if (tag == 2) {
                memory_free(block + 1);
            } else if ((tag == 3) || (tag == 4)) {
                block->taggedSize = ((tag - 1) << 24) |
                    (block->taggedSize & 0xFFFFFF);
            }
            block = block->next;
        } while (block != 0);
    }
    osSetIntMask(mask);
}
void memory_free_temporary(void) {
    u32 tag;
    AllocatorBlock *block;
    s32 mask;

    mask = osSetIntMask(1);
    block = gHeapFirstBlock;
    hud_init_layouts();
    if (block != 0) {
        do {
            tag = block->taggedSize >> 24;
            if ((tag == 1) || (tag == 2) || (tag == 3) || (tag == 4)) {
                memory_free(block + 1);
            }
            block = block->next;
        } while (block != 0);
    }
    osSetIntMask(mask);
}
s32 osSetIntMask(s32);

void memory_set_tag(void *arg0, s32 arg1) {
    s32 mask;
    AllocatorBlock *block;

    mask = osSetIntMask(1);
    block = (AllocatorBlock *)((u32)arg0 - sizeof(AllocatorBlock));
    block->taggedSize = (block->taggedSize & 0xFFFFFF) | ((u32)arg1 << 24);
    osSetIntMask(mask);
}
void memory_find_largest_block(void) {
    s32 maximum;
    AllocatorFreeBlock *largest;
    s32 size;
    AllocatorFreeBlock *block;

    block = gHeapFreeHead;
    maximum = 0;
    if (block != 0) {
        do {
            size = block->header.taggedSize;
            if (maximum < size) {
                maximum = size;
                largest = block;
            }
            block = block->nextFree;
        } while (block != 0);
    }
    gHeapLargestBlock = largest;
    gHeapLargestSize = maximum;
}

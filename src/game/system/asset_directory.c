#include "types.h"
#include "../lib/ultralib/include/compiler/ido/stdarg.h"
#include "globals.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/game/system/asset_directory.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void level_after_fog_init_noop(void) {

}
void level_before_model_load_noop(s32 level) {

}
typedef struct AssetTableWords {
    s32 offset;
    s32 sizeFlags;
} AssetTableWords;

typedef struct AssetTableCacheEntry {
    s32 address;
    s32 missCount;
    AssetTableWords values;
} AssetTableCacheEntry;

void bcopy(void *, void *, s32);
extern AssetTableCacheEntry gAssetTableCache[];

void asset_cache_table_entries(s32 count, s32 *words, s32 missCount, s32 address) {
    register s32 replaceCount = count;
    s32 index;

    if (replaceCount != 0) {
        bcopy(&gAssetTableCache[replaceCount], gAssetTableCache,
                       ((-replaceCount) << 4) + 0x100);
    }
    index = 0x10 - replaceCount;
    if ((u32)index < 0x10U) {
        do {
            gAssetTableCache[index].values = *(AssetTableWords *)words;
            gAssetTableCache[index].missCount = missCount;
            gAssetTableCache[index].address = address;
            words += 2;
            address += 8;
            index++;
        } while (index != 0x10);
    }
}
void rom_read(s32, s32, s32, s32);
extern AssetTableCacheEntry gAssetTableCacheTail;

s32 asset_read_table_entry(u8 *directory, s32 entry, s32 *sizeFlagsOut) {
    union { u64 alignment; u8 bytes[64]; } transfer;
    s32 *values;
    s32 result;
    s32 aligned;
    u32 index;
    u32 shift;
    AssetTableCacheEntry saved;

    directory = (u8 *)(((u32)directory + ((u32)entry << 3)) | 0x80000000U);
    for (index = 0; index != 16; index++) {
        if ((s32)directory == gAssetTableCache[index].address) {
            saved = gAssetTableCache[index];
            for (shift = index; shift < 15U; shift++) {
                gAssetTableCache[shift] = gAssetTableCache[shift + 1];
            }
            gAssetTableCacheTail = saved;
            gAssetTableCache[15].missCount = gAssetTableMissCount;
            *sizeFlagsOut = gAssetTableCache[15].values.sizeFlags;
            return gAssetTableCache[15].values.offset;
        }
    }
    aligned = (s32)&transfer.bytes[8] & ~15;
    gAssetTableMissCount++;
    rom_read((s32)directory & 0x7FFFFFF0, aligned,
                   (((s32)directory & 14) + 31) & ~15, 1);
    values = (s32 *)(aligned + ((u32)directory & 15));
    result = values[0];
    *sizeFlagsOut = values[1];
    asset_cache_table_entries(2, values, gAssetTableMissCount, (s32)directory);
    return result;
}

void rom_read(s32, s32, s32, s32);

s32 asset_read_directory_slice(u8 *directory, s32 buffer, s32 first, s32 count) {
    typedef struct { u32 address; u32 sizeFlags; } AssetSliceEntry;
    u32 i;
    s32 source;
    s32 aligned;
    AssetSliceEntry *entries;

    first <<= 3;
    source = (s32)directory + first;
    aligned = (buffer + 8) & ~0xF;
    rom_read(source & ~0xF, aligned, ((source & 0xE) + (count << 3) + 0xF) & ~0xF, 1);
    entries = (AssetSliceEntry *)(aligned + (source & 0xFU));
    for (i = 0; i < (u32)count; i++) {
        entries[i].address += (u32)directory;
    }
    return aligned + (source & 0xFU);
}
s32 asset_read_table_entry(u8 *, s32, s32 *);

u8 *asset_find_rom_address(s32 *sizeOut, s32 depth, ...) {
    va_list cursor;
    s32 component;
    u8 *address;
    s32 storedSize;

    storedSize = 1;
    address = gAssetDirectoryRomStart;
    va_start(cursor, depth);
    for (; depth != 0; depth--) {
        component = va_arg(cursor, s32);
        if (storedSize != 0) {
            address += asset_read_table_entry(address, component, &storedSize);
        }
        storedSize &= 0x0FFFFFFF;
    }
    va_end(cursor);
    if (sizeOut != 0) {
        *sizeOut = storedSize & 0x0FFFFFFF;
    }
    if (storedSize == 0) {
        return 0;
    }
    return address;
}

s32 asset_read_directory_slice(u8 *, s32, s32, s32);

s32 asset_read_directory_slice_by_path(u8 *directory, s32 count, s32 buffer, u32 depth, ...) {
    va_list cursor;
    s32 component;
    s32 storedSize;
    s32 result;

    storedSize = 1;
    result = 0;
    if (directory == 0) {
        directory = gAssetDirectoryRomStart;
    }
    va_start(cursor, depth);
    for (; depth > 1; depth--) {
        component = va_arg(cursor, s32);
        if (storedSize != 0) {
            directory += asset_read_table_entry(directory, component, &storedSize);
        }
        storedSize &= 0x0FFFFFFF;
    }
    component = va_arg(cursor, s32);
    if (storedSize != 0) {
        result = asset_read_directory_slice(directory, buffer, component, count);
    }
    va_end(cursor);
    return result;
}
void memory_free(s32);
s32 func_10006240(const void *, void *, void *);
void game_raise_syscall(void);
s32 memory_alloc(s32, s32, s32, s32);

s32 asset_read_into(u8 *source, s32 destination, s32 sizeFlags, s32 limit) {
    s32 compression;
    u32 transferSize;
    s32 expectedSize;
    s32 buffer;
    u32 size;

    size = ((sizeFlags & 0x0FFFFFFF) + 1) & ~1;
    if ((limit != 0) && ((u32)limit < size)) {
        size = limit;
    }
    compression = sizeFlags & 0x70000000;
    transferSize = (size + 0xF) & ~0xF;
    if (compression == 0x10000000) {
        buffer = memory_alloc(size, 1, 2, 2);
        if (buffer == 0) {
            return 0;
        }
        rom_read((s32)source, buffer, transferSize, 1);
        expectedSize = *(s32 *)buffer & 0x7FFFFFFF;
        if ((size = func_10006240((void *)buffer, (void *)destination, (void *)D_8003809C)) != expectedSize) {
            gLastActivity = ACTIVITY_MAIN_CODE_LOCKUP | LOCKUP_DOWNLOAD_SIZE_MISMATCH;
            game_raise_syscall();
        }
        memory_free(buffer);
    } else {
        rom_read((s32)source, destination, transferSize, 1);
    }
    return size;
}
s32 asset_read(u8 *source, s32 sizeFlags, u32 *sizeOut) {
    u32 size;
    s32 input;
    s32 result;

    size = ((sizeFlags & 0x0FFFFFFF) + 1) & ~1;
    input = memory_alloc(size, 1, 2, 2);
    result = input;
    if (input == 0) {
        return 0;
    }
    rom_read((s32)source, input, (size + 0xF) & ~0xF, 1);
    if ((sizeFlags & 0x70000000) == 0x10000000) {
        *sizeOut = *(s32 *)input & 0x7FFFFFFF;
        if (*sizeOut != 0) {
            result = 0;
            if (*sizeOut < 1000000) {
                result = memory_alloc(*sizeOut, 1, 2, 2);
                if (result != 0) {
                    size = func_10006240((void *)input, (void *)result, (void *)D_8003809C);
                } else {
                    size = 0;
                }
            } else {
                size = 0;
            }
        } else {
            result = 0;
            size = 0;
        }
        memory_free(input);
    }
    *sizeOut = size;
    return result;
}
typedef struct {
    s32 offset;
    u32 sizeFlags;
} AssetDirectoryEntry;

s32 asset_relocate_directory(AssetDirectoryEntry *entries, s32 count) {
    s32 i;

    if (count == 0) {
        while (!(entries[count++].sizeFlags & 0x80000000)) {
        }
    }
    for (i = 0; i < count; i++) {
        entries[i].sizeFlags &= 0x0FFFFFFF;
        if ((entries[i].offset == -1) || (entries[i].sizeFlags == 0)) {
            entries[i].offset = 0;
        } else {
            entries[i].offset += (u32)entries;
        }
    }
    return count;
}
s32 asset_read(u8 *, s32, u32 *);

s32 asset_load(u32 *sizeOut, s32 depth, ...) {
    u8 *address;
    va_list cursor;
    u32 *size;
    u32 localSize;
    s32 index;
    s32 sizeFlags;
    s32 result;

    size = &localSize;
    if (sizeOut != 0) {
        size = sizeOut;
    }
    *size = 1;
    address = gAssetDirectoryRomStart;
    va_start(cursor, depth);
    if (depth != 0) {
        do {
            index = va_arg(cursor, s32);
            if (*size != 0) {
                address += asset_read_table_entry(address, index, &sizeFlags);
            }
            *size = sizeFlags & 0x0FFFFFFF;
        } while (--depth != 0);
    }
    va_end(cursor);
    if (*size != 0) {
        result = asset_read(address, sizeFlags, size);
    } else {
        result = 0;
    }
    return result;
}
s32 asset_relocate_directory(AssetDirectoryEntry *, s32);

s32 asset_load_relocated(u32 *sizeOut, s32 entryCount, s32 *countOut, s32 depth, ...) {
    u8 *address;
    va_list cursor;
    u32 localSize;
    u32 *size;
    s32 index;
    s32 sizeFlags;
    s32 result;

    size = &localSize;
    if (sizeOut != 0) {
        size = sizeOut;
    }
    *size = 1;
    address = gAssetDirectoryRomStart;
    va_start(cursor, depth);
    if (depth != 0) {
        do {
            index = va_arg(cursor, s32);
            if (*size != 0) {
                address += asset_read_table_entry(address, index, &sizeFlags);
            }
            *size = sizeFlags & 0x0FFFFFFF;
        } while (--depth != 0);
    }
    va_end(cursor);
    if (*size != 0) {
        result = asset_read(address, sizeFlags, size);
        if ((*size != 0) && (result != 0)) {
            entryCount = asset_relocate_directory((AssetDirectoryEntry *)result, entryCount);
        } else {
            entryCount = 0;
        }
        if (countOut != 0) {
            *countOut = entryCount;
        }
    } else {
        result = 0;
    }
    return result;
}

s32 asset_load_path(s32 *dataOut, s32 depth, ...) {
    va_list cursor;
    u8 *address;
    s32 index;
    u32 size;
    s32 sizeFlags;

    size = 1;
    address = gAssetDirectoryRomStart;
    va_start(cursor, depth);
    for (; depth != 0; depth--) {
        index = va_arg(cursor, s32);
        if (size != 0) {
            address += asset_read_table_entry(address, index, &sizeFlags);
        }
        size = sizeFlags & 0x0FFFFFFF;
    }
    va_end(cursor);
    if (size != 0) {
        *dataOut = asset_read(address, sizeFlags, &size);
    } else {
        *dataOut = 0;
    }
    return size;
}
s32 asset_read_table_entry(u8 *, s32, s32 *);
s32 asset_read_into(u8 *, s32, s32, s32);

s32 asset_load_path_into(s32 destination, s32 limit, s32 depth, ...) {
    u8 *address;
    va_list cursor;
    s32 result;
    s32 index;
    s32 sizeFlags;

    result = 1;
    address = gAssetDirectoryRomStart;
    va_start(cursor, depth);
    for (; depth != 0; depth--) {
        index = va_arg(cursor, s32);
        if (result != 0) {
            address += asset_read_table_entry(address, index, &sizeFlags);
        }
        result = sizeFlags & 0x0FFFFFFF;
    }
    va_end(cursor);
    if (result != 0) {
        result = asset_read_into(address, destination, sizeFlags, limit);
    }
    return result;
}
s32 asset_get_path_load_size(s32 depth, ...) {
    u8 *address;
    va_list cursor;
    s32 result;
    s32 index;
    s32 sizeFlags;
    u64 buffer[3];
    s32 *data;

    result = 1;
    address = gAssetDirectoryRomStart;
    va_start(cursor, depth);
    for (; depth != 0; depth--) {
        index = va_arg(cursor, s32);
        if (result != 0) {
            address += asset_read_table_entry(address, index, &sizeFlags);
        }
        result = sizeFlags & 0x0FFFFFFF;
    }
    va_end(cursor);
    if (result != 0) {
        result = ((sizeFlags & 0x0FFFFFFF) + 1) & ~1;
        if ((sizeFlags & 0x70000000) == 0x10000000) {
            data = (s32 *)&buffer[0];
            if ((s32)data & 8) {
                data = (s32 *)&buffer[1];
            }
            rom_read((s32)address, (s32)data, 0x10, 1);
            result = *data;
        }
    }
    return result;
}

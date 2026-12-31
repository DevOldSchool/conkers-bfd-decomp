#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_139FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */


void view_update_tint(s32 viewport) {
    s32 index;
    s32 step;
    s32 value;
    s32 target;
    s32 enabled;
    s32 magnitude;
    f32 wave;
    s32 adjustment;

    if (gCameras[viewport].specialFlags & 1) {
        enabled = gViewTintOverrides[viewport][0];
        step = gFrameTicks * 2;
        for (index = 0; index < 3; index++) {
            value = gViewTintCurrent[viewport][index];
            if (enabled != 0) {
                target = gViewTintOverrides[viewport][index];
            } else {
                target = gViewTintBase[index];
            }
            if (target - value != 0) {
                if (target - value < 0) {
                    magnitude = -(target - value);
                } else {
                    magnitude = target - value;
                }
                if (magnitude < step) {
                    value = target;
                } else if (target - value < 0) {
                    value -= step;
                } else {
                    value += step;
                }
                gViewTintCurrent[viewport][index] = value;
            }
            wave = gViewTintAmplitudes[viewport][index] * math_cos_byte(gViewTintPhases[viewport][index] >> 4);
            adjustment = (s32)wave + value - 127;
            if (adjustment >= 0) {
                gViewPrimitiveColors[viewport][index] += adjustment;
            } else {
                gViewEnvironmentColors[viewport][index] -= adjustment;
            }
            if (gViewPrimitiveColors[viewport][index] >= 128) {
                gViewPrimitiveColors[viewport][index] = 127;
            }
            if (gViewEnvironmentColors[viewport][index] >= 128) {
                gViewEnvironmentColors[viewport][index] = 127;
            }
            gViewTintPhases[viewport][index] += gViewTintRates[viewport][index];
            gViewTintPhases[viewport][index] &= 0xFFF;
        }
        gViewTintOverrides[viewport][0] = 0;
    }
}



typedef struct TintColorCommand {
    u32 w0;
    u32 w1;
} TintColorCommand;

TintColorCommand *render_set_tint_colors(TintColorCommand *commands, s32 primitiveAlpha, s32 environmentAlpha,
                                         s32 view) {
    { TintColorCommand *command = commands++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0xF2, 8, 8) | _SHIFTL(0, 0,
        8); command->w1 = _SHIFTL(gViewPrimitiveColors[view][0], 24, 8) | _SHIFTL(gViewPrimitiveColors[view][1],
        16, 8) | _SHIFTL(gViewPrimitiveColors[view][2], 8, 8) | _SHIFTL(primitiveAlpha, 0, 8); }
    { TintColorCommand *command = commands++; command->w0 = _SHIFTL(0xFB, 24,
        8); command->w1 = _SHIFTL(gViewEnvironmentColors[view][0], 24,
        8) | _SHIFTL(gViewEnvironmentColors[view][1], 16, 8) | _SHIFTL(gViewEnvironmentColors[view][2], 8,
        8) | _SHIFTL(environmentAlpha, 0, 8); }
    return commands;
}
void *memory_alloc(s32, s32, s32, s32);
s32 flat_asset_load(s32, s32 *, s32, s32);

typedef struct TextureImageCommand {
    s8 type;
    u8 unk_1[3];
    s32 value;
} TextureImageCommand;

s32 display_list_load_textures(TextureImageCommand *commands, s32 skipSegmented, s32 retain, s32 minimumState,
                               s16 **idsOut) {
    s32 resource;
    s32 index;
    s32 size;
    s32 flags;
    s32 kind;
    s32 failure;
    s32 address;
    u8 *byte;
    s32 count;
    s16 *list;
    s32 mask;
    s32 id;
    s32 bit;
    u8 bitmap[971];

    failure = 0;
    if (idsOut != NULL) {
        for (index = 0; index < 971; index++) {
            bitmap[index] = 0;
        }
        count = 0;
    }
    for (index = 0; (commands + index)->type != -0x21; index++) {
        switch ((commands + index)->type) {
        case -3:
            resource = (commands + index)->value;
            if (skipSegmented != 0 && (resource & 0xFF000000)) {
                continue;
            }
            if ((u32)(resource & 0xFF000000) < 0x06000000) {
                flags = resource >> 22;
                kind = resource & 0x0F000000;
                resource &= 0xF03FFFFF;
                if (kind == 0) {
                    address = flat_asset_load(resource, &size, minimumState, retain);
                    (commands + index)->value = address;
                    if (idsOut != NULL) {
                        bit = 1 << (resource & 7);
                        if (!(bitmap[resource >> 3] & bit)) {
                            bitmap[resource >> 3] |= bit;
                            count++;
                        }
                    }
                } else {
                    flags = 0;
                }
                if (address == (s32)0x80000000) {
                    failure = 1;
                }
                if (flags != 0) {
                    if (flags & 1) {
                        (commands + index)->value += size - 0x200;
                    } else if (flags & 2) {
                        (commands + index)->value += size - 0x20;
                    }
                    (commands + index)->value |= (flags & 0x3C) << 22;
                }
            }
            break;
        default:
            break;
        }
    }
    if (idsOut != NULL) {
        list = memory_alloc((count + 1) << 1, 1, 0, 2);
        *idsOut = list;
        if (list != NULL) {
            *list = count;
            list++;
            mask = 1;
            index = 0;
            id = 0;
            if (count != 0) {
                byte = bitmap;
                do {
                    if (*byte & mask) {
                        list[index] = id;
                        index++;
                    }
                    if (mask != 0x80) {
                        mask <<= 1;
                    } else {
                        mask = 1;
                        byte++;
                    }
                    id++;
                } while (index != count);
            }
        }
    }
    return failure == 0;
}
void memory_free(s32);
void rom_read(s32, s32, s32, s32);
/* func_80006240 in main returns the number of bytes written. */
s32 func_10006240(const void *, void *, void *);
u8 *flat_asset_rom_address(s32);
u8 *memory_alloc_block(s32, s32, s32, s32, s32);

s32 flat_asset_load(s32 resourceIndex, s32 *sizeOut, s32 minimumState, s32 retain) {
    s32 resourceSize;
    s32 romAddress;
    u8 *output;
    s32 odd;
    u8 *buffer;
    s32 workspace;

    if (resourceIndex < gFlatAssetScanFirst) {
        gFlatAssetScanFirst = resourceIndex;
    }
    if (gFlatAssetScanLast < resourceIndex) {
        gFlatAssetScanLast = resourceIndex;
    }
    if (resourceIndex >= 0x1E52 || resourceIndex < 0) {
        return 0x80000000;
    }
    resourceSize = gFlatAssetSizes[resourceIndex];
    if (resourceSize == 0) {
        gFlatAssetData[resourceIndex] = 0x80000000;
    } else if (gFlatAssetData[resourceIndex] == -1) {
        gFlatAssetScanTicks = 5;
        workspace = D_8003809C;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
        // so its condition and position are a guess (other deleted tests also match); without it resourceSize is in $v0 instead
        // of $v1 at 0x1510D15C-0x1510D170 and 0x1510D1DC (score 35).
        if (workspace == 0) {
        }
        if (minimumState == 0x3F) {
            minimumState = 0x3E;
        }
        romAddress = (s32)flat_asset_rom_address(resourceIndex);
        if (romAddress & 1) {
            romAddress--;
            odd = 1;
        } else {
            odd = 0;
        }
        if ((resourceSize + odd) & 1) {
            resourceSize++;
        }
        buffer = memory_alloc_block((resourceSize + odd + 15) & ~15, 1, 2, 1, 2);
        if (buffer == NULL) {
            return 0x80000000;
        }
        rom_read(romAddress, (s32)buffer, (resourceSize + odd + 15) & ~15, 1);
        // RULE-EXCEPTION: reuse (maintainer ruling 2026-12-22, MATCH-PENDING), resourceSize holds the unpacked size after the
        // packed size, here and at *sizeOut; the reload at 0x1510D1E4 (lw $a0) needs it. Separate locals for both
        // uses score 283 (frame 0x58); passing gFlatAssetUnpackedSizes[resourceIndex] directly here scores 468.
        resourceSize = gFlatAssetUnpackedSizes[resourceIndex];
        output = memory_alloc_block(resourceSize, 1, 1, 0, 2);
        if (output == NULL) {
            memory_free((s32)buffer);
            return 0x80000000;
        }
        func_10006240(buffer + odd, output, (void *)D_8003809C);
        memory_free((s32)buffer);
        // RULE-EXCEPTION: pointer read through its address, output is stored at 0x1510D2A0 and reloaded at 0x1510D2C0 and
        // 0x1510D2D4; (s32)output scores 400
        gFlatAssetData[resourceIndex] = *(s32 *)&output;
        D_800D9F68[resourceIndex] = 0;
    }
    if (sizeOut != NULL) {
        // RULE-EXCEPTION: reuse, resourceSize holds the unpacked size again (lhu $a0 at 0x1510D30C); a direct
        // *sizeOut = gFlatAssetUnpackedSizes[resourceIndex] scores 115, a separate local 268 (frame 0x58).
        resourceSize = gFlatAssetUnpackedSizes[resourceIndex];
        *sizeOut = resourceSize;
    }
    if (gFlatAssetUsers[resourceIndex] < minimumState) {
        gFlatAssetUsers[resourceIndex] = minimumState;
    }
    if (retain != 0) {
        if (D_800D9F68[resourceIndex] < 0xFF) {
            D_800D9F68[resourceIndex]++;
        }
    }
    return gFlatAssetData[resourceIndex];
}

/* Descriptive role: flat_asset_rom_address.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
u8 *flat_asset_rom_address(s32 resourceIndex) {
    u8 *romAddress;
    s32 sizeIndex;

    romAddress = gFlatAssetRomStart;
    sizeIndex = 0;
    while (sizeIndex < resourceIndex) {
        romAddress += gFlatAssetSizes[sizeIndex];
        sizeIndex++;
    }
    return romAddress;
}
void game_raise_syscall(void);

/* With bit 0x40 set, the destination holds the packed buffer and its byte offset
 * until the decoder overwrites them. flat_asset_release_immediate frees the same first word. */
typedef struct FlatAssetPendingDecode {
    u8 *buffer;
    s32 offset;
} FlatAssetPendingDecode;

void flat_asset_release_unused(void) {
    s32 end;
    s32 start;
    s32 index;

    if (gFlatAssetScanLast != -1 && (gFlatAssetScanTicks || gFlatAssetScanRestricted == 0)) {
        if (gFlatAssetScanTicks) {
            gFlatAssetScanTicks--;
        }
        start = gFlatAssetScanFirst;
        end = gFlatAssetScanLast;
        gFlatAssetScanFirst = 0xFFFF;
        gFlatAssetScanLast = -1;
        if (start < 0 || end >= 0x1E53) {
            gLastActivity = 0x0C000046;
            game_raise_syscall();
        }
        gFlatAssetReleaseIndex = -1;
        for (index = start; index <= end; index++) {
            if (gFlatAssetUsers[index] != 0) {
                if (gFlatAssetUsers[index] < 4) {
                    gFlatAssetUsers[index]--;
                    if (gFlatAssetUsers[index] == 0) {
                        gFlatAssetReleaseIndex = index;
                        memory_free(gFlatAssetData[index]);
                        gFlatAssetData[index] = -1;
                    } else {
                        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): start holds the old low
                        // bound, then a copy of the current high bound that only the deleted test below reads. The ROM frame is
                        // 0x60 (0x1510D404), one fewer local. gFlatAssetScanLast is loaded at 0x1510D534
                        // above the low bound compare. It does not show which local was shared; a separate local scores 81
                        // (frame 0x68), and no copy scores 103.
                        start = gFlatAssetScanLast;
                        if (index < gFlatAssetScanFirst) {
                            gFlatAssetScanFirst = index;
                        }
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
                        // test here, so its wording and position are a guess; without it -1 is not kept in $s6 (0x1510D414), end + 1
                        // is not spilled to 0x40($sp) (0x1510D4E4) and the frame shrinks to 0x40 (score 2304).
                        if (start == -1) {
                        }
                        if (gFlatAssetScanLast < index) {
                            gFlatAssetScanLast = index;
                        }
                    }
                } else if (gFlatAssetUsers[index] & 0x40) {
                    u8 *buffer;
                    s32 offset;

                    buffer = ((FlatAssetPendingDecode *)gFlatAssetData[index])->buffer;
                    offset = ((FlatAssetPendingDecode *)gFlatAssetData[index])->offset;
                    func_10006240(buffer + offset, (void *)gFlatAssetData[index], (void *)D_8003809C);
                    memory_free((s32)buffer);
                    gFlatAssetUsers[index] &= ~0x40;
                    if (index < gFlatAssetScanFirst) {
                        gFlatAssetScanFirst = index;
                    }
                    if (gFlatAssetScanLast < index) {
                        gFlatAssetScanLast = index;
                    }
                }
            }
        }
        gFlatAssetReleaseIndex = -2;
    }
}

/* Descriptive role: flat_asset_update_nonzero_state.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void flat_asset_update_nonzero_state(s32 resourceIndex, s32 stateBits) {
    s8 *resourceState;
    s8 previousState;

    resourceState = &gFlatAssetUsers[resourceIndex];
    previousState = *resourceState;
    if (previousState != 0) {
        *resourceState = (previousState & 0x40) | stateBits;
    }
}

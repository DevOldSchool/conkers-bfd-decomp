#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_305D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

extern s32 D_800B0E30;
extern u8 *D_800B0E34;
extern Gfx *D_800B0E00[4];
extern s32 D_800D3300[];
void func_15001460(s8 *);
void func_15001970(void);
void func_15002754(void);
void func_1510F800(s32);

typedef struct {
    s32 start;
    s32 end;
    s32 unk8;
} Game305D0Reloc;

void func_15003120(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;

    ((s32 *)D_800B0E30)[arg0] = arg2;
    D_800B0E34[arg0] = 0;
    if (arg2 != 0) {
        ((Game305D0Reloc **)D_800B0E30)[arg0] = (Game305D0Reloc *)((u8 *)((Game305D0Reloc **)D_800B0E30)[arg0] + arg1);
        for (i = 0; ((Game305D0Reloc **)D_800B0E30)[arg0][i].start != 0; i++) {
            ((Game305D0Reloc **)D_800B0E30)[arg0][i].start += arg1;
            ((Game305D0Reloc **)D_800B0E30)[arg0][i].end += arg1;
        }
        D_800B0E34[arg0] = i;
    }
}
typedef struct {
    u32 commands;
    u8 pad4[4];
    u32 field8;
    u8 padC[4];
    u32 resource;
    u8 pad14[0xC];
    s32 field20;
    u8 pad24[4];
} Game305D0Asset;

typedef struct {
    Game305D0Asset *asset;
    s32 present;
} Game305D0AssetEntry;

typedef struct {
    u8 pad0[0x4B];
    u8 assetList;
} Game305D0Scene;

extern Vtx *D_800B0E10[4];
extern s32 D_800B0E20[4];
extern u32 D_800B0E40[4];
extern u8 D_800B0E38;
extern Game305D0AssetEntry *D_800B0E50;
extern Game305D0Scene *D_800B0DF0;
extern s32 *D_80082B20[5];
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_15003120(s32, s32, s32);
void func_150034B4(void);
void func_150039BC(s32);
void func_150049A4(void *, s32, s32);
void *func_1502B6BC(u32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(s32, s32, s32, s32, void *);
s32 func_1510D0EC(s32, s32 *, s32, s32);

void func_150031EC(s32 level) {
    Game305D0AssetEntry *entries;
    Game305D0Asset *asset;
    s32 count;
    s32 success;
    u32 index;
    s32 i;
    Gfx *commands;
    s32 ignored;
    s32 value;
    s32 offset;

    if (level >= 0x45) {
        level = 0;
    }
    entries = func_1502B6BC(&success, 0, &count, 2, 4, level);
    D_800B0E50 = entries;
    for (i = 1; i < 4; i++) {
        D_800B0E00[i] = NULL;
        D_800B0E10[i] = NULL;
        D_800B0E40[i] = 0;
    }
    func_150034B4();
    if (success != 0) {
        D_800B0E30 = (s32)func_10003C40(count * 4, 1, 0, 0);
        D_800B0E34 = func_10003C40(count, 1, 0, 0);
        func_100226F0(D_800B0E34, count);
        func_100226F0((void *)D_800B0E30, count);
        D_800B0E38 = count;
        for (index = 0; index < count; index++) {
            asset = entries[index].asset;
            if ((asset != NULL) && (entries[index].present != 0)) {
                if (asset->commands != 0) {
                    asset->commands += (u32)asset;
                }
                if (asset->field8 != 0) {
                    asset->field8 += (u32)asset;
                }
                if (asset->resource != 0) {
                    asset->resource += (u32)asset;
                }
                func_15003120(index, (s32)asset, asset->field20);
                if (index < 4) {
                    D_800B0E00[index] = (Gfx *)asset->commands;
                    // RULE-EXCEPTION: re-read, commands is reloaded from the slot just stored (register-only: storing a commands local first scores 190, temporaries from 0x15003374 lui $t5,%hi(D_800B0E10) shift down one)
                    commands = D_800B0E00[index];
                    D_800B0E10[index] = (Vtx *)(asset + 1);
                    D_800B0E40[index] = ((u32)commands - (u32)(asset + 1)) >> 4;
                    D_800B0E20[index] = asset->field8;
                    if (index == 0) {
                        func_150039BC(asset->resource);
                        commands = D_800B0E00[index];
                    }
                    func_150049A4(commands, (s32)D_800B0E10[index] + 0xFF000000U, (s32)asset);
                    func_1510CE60((s32)D_800B0E00[index], 0, 1, 0x3F, 0);
                } else {
                    func_150049A4((void *)asset->commands, 0, (s32)asset);
                }
            }
        }
    }
    if (D_800B0DF0->assetList != 0) {
        value = D_80082B20[D_800B0DF0->assetList][0];
        offset = 1;
        while (value != 0) {
            func_1510D0EC(value, &ignored, 0x3E, 0);
            value = D_80082B20[D_800B0DF0->assetList][offset];
            offset++;
        }
    }
}
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800BE9F0;
extern s32 D_800D9F58;
extern s32 D_800D9F5C;
extern u8 D_800D9F60;

void func_150034B4(void) {
    s32 i;

    for (i = 0; i < 0x1E52; i++) {
        D_800B0E58[i] = -1;
        D_800BC448[i] = 0;
    }
    D_800D9F58 = 0xFFFF;
    D_800D9F5C = -1;
    if ((D_800BE9F0 != 1) && (D_800BE9F0 != 0x32)) {
        D_800D9F60 = 0;
        return;
    }
    D_800D9F60 = 1;
}
void func_10004074(s32);
void *func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
extern u8 D_1A37E0[];
extern u16 D_80091D20[];
extern u16 D_800B87A0[];

void func_15003570(void) {
    u8 *buffer;
    u32 romAddress;
    s32 i;
    s32 odd;
    s32 compressedSize;
    s32 header;

    buffer = func_10003C40(0x10, 1, 2, 0);
    romAddress = (u32)&D_1A37E0;
    for (i = 0; i < 0x1E52; i++) {
        compressedSize = D_80091D20[i];
        if (romAddress & 1) {
            romAddress--;
            odd = 1;
        } else {
            odd = 0;
        }
        // RULE-EXCEPTION: compiler-deleted, the table read above and this sum are never used (only 0x10 bytes are loaded); they colour the size-table pointer before the output pointer (0x15003608 lhu $t6,0x0($s2), 0x15003630 sh $v1,-0x2($s3)); without the sum $s2 and $s3 swap (score 75), without the read too 85; a separate size local or compressedSize++ in the odd branch gives the same code
        compressedSize += odd;
        func_10004514(romAddress, (s32)buffer, 0x10, 1);
        header = (buffer[odd] << 24) + (buffer[odd + 1] << 16) + (buffer[odd + 2] << 8) + buffer[odd + 3];
        D_800B87A0[i] = header;
        romAddress += D_80091D20[i] + odd;
    }
    func_10004074((s32)buffer);
}
typedef struct {
    u8 pad0[0x1C];
    s32 resource;
    u8 pad20[0x2F];
    u8 flags;
    u8 pad50[6];
    s16 length;
    s16 start;
    u8 pad5A[0x46];
} Game305D0Record;

void func_150026E8(s32);
s32 func_15002878(void);
extern u32 D_8003809C;
extern u32 D_800D2C2C;
extern u8 D_800D2C68;
extern u8 *D_800D3668;
extern s32 D_800D366C;
extern s32 D_800DBE38;
extern s16 *(*D_800DBE3C)[3];
extern u8 D_800DBE62;
extern s32 D_800DBEF0;
extern Game305D0Record *D_800DBEF4;

void func_15003668(s32 arg0) {
    s32 size;
    s32 offset;
    s32 secondOffset;
    s32 index;
    s32 start;
    Game305D0Record *record;

    D_800DBE62 = 0;
    func_15001970();
    D_800D2C68 = 0;
    func_150026C4(0);
    func_15002724((s32)D_800B0E00[0]);
    func_15002754();
    func_15001460((s8 *)D_800B0E00[0]);
    func_150026E8(0);
    func_150026C4(1);
    func_15002724((s32)D_800B0E00[3]);
    func_15002754();
    func_15001460((s8 *)D_800B0E00[3]);
    func_150026E8(1);
    func_150026C4(2);
    for (index = 0, offset = 0; index < D_800DBEF0; index++, offset += 0xA0) {
        record = (Game305D0Record *)((u32)D_800DBEF4 + offset);
        if ((record->flags & 0x60) != 0x20) {
            func_15002724(record->resource);
        }
    }
    func_15002754();
    D_800D2C68 = 1;
    D_800D2C2C = 0;
    index = 0;
    for (secondOffset = 0; index < D_800DBEF0; index++, secondOffset += 0xA0) {
        record = (Game305D0Record *)((u32)D_800DBEF4 + secondOffset);
        if ((record->flags & 0x60) != 0x20) {
            start = D_800DBE38;
            record->start = D_800DBE38;
            func_15001460((s8 *)((Game305D0Record *)((u32)D_800DBEF4 + secondOffset))->resource);
            ((Game305D0Record *)((u32)D_800DBEF4 + secondOffset))->length = D_800DBE38 - start;
        } else {
            record->start = 0;
            ((Game305D0Record *)((u32)D_800DBEF4 + secondOffset))->length = 0;
        }
    }
    func_150026E8(2);
    D_800D2C68 = 0;
    D_800D3300[0] = 0;
    D_800D3300[1] = (s32)D_800DBE3C << 8;
    func_1510F800(0);
    size = (func_15002878() + 7) & ~7;
    D_800D3668 = (u8 *)D_8003809C;
    D_800D366C = (s32)(D_800D3668 + size);
    func_1510F800(2);
}
void func_15001A08(void);
void func_15001BC8(s32, s16 *, s16 *);
void func_15001CEC(s32);
void func_150025FC(void);
extern s16 D_800DBE2A;
extern s16 D_800DBE2C;
extern u8 D_800DBE62;

void func_150038A0(void) {
    func_15001A08();
    func_15001BC8(0, &D_800DBE2A, &D_800DBE2C);
    func_15001BC8(1, 0, 0);
    func_15001CEC(2);
    func_1510F800(0);
    func_150025FC();
    D_800DBE62 = 1;
}
/* Descriptive role: flat_asset_find_cached_index.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
s32 func_1500390C(s32 cachedAddress) {
    s32 resourceIndex;

    for (resourceIndex = 0; resourceIndex < 0x1E52; resourceIndex++) {
        if (cachedAddress == D_800B0E58[resourceIndex]) {
            return resourceIndex;
        }
    }
    return -1;
}
void func_150039B0(s32 arg0) {

}
extern s32 *D_800DBE5C;

void func_150039BC(s32 arg0) {
    s32 v;

    v = arg0;
    D_800DBE5C = (s32 *)v;
    if (v != 0) {
        v = (s32)(((u32)v + 8U) & 0xFFFFFFFFFFFFFFFFu);
        D_800DBE5C = (s32 *)v;
    }
}

/*
 * This unit's .data section, 0x80082B20-0x80082B34 plus end-of-object padding to 0x80082B40:
 * the per-scene asset lists func_150031EC indexes by D_800B0DF0->assetList (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern s32 D_8009016C[], D_80090184[], D_800901C4[], D_80090150[];
s32 *D_80082B20[5] = { NULL, D_8009016C, D_80090184, D_800901C4, D_80090150 };

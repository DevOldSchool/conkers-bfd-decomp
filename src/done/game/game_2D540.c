#include "types.h"

/*
 * Reviewed source unit: src/game/game_2D540.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void func_15000090(void) {
    func_1000DEC4();
}
typedef struct Game2D540Track {
    s16 id;
    u16 volume;
    u16 fade;
} Game2D540Track;

typedef struct Game2D540MusicConfig {
    Game2D540Track tracks[2];
    u8 mode;
    u8 unkD;
} Game2D540MusicConfig;

typedef struct Game2D540Scene {
    u16 unk_0;
    u16 unk_2;
    u8 unk_4[0x28];
    Game2D540MusicConfig music;
} Game2D540Scene;

void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
extern void *D_800B0DF0;
void func_1000DF68(s32, s32, s32);
void func_1000E2F4(s32);
void func_1000E40C(s32, s32);
s32 func_1000E46C(s32, s32, s32, s32);
s32 func_1000B548(s32 (*)[]);
void func_10017944(s32, s32);
extern s8 D_80041F00;
extern s32 D_80041F04;
extern s32 D_80041F08;
extern s32 D_80041F0C;
extern u8 D_800BE9B4;
extern s32 D_800BE9F8;
extern u8 *D_800D2E4C;

void func_150000B0(void) {
    Game2D540MusicConfig config;
    s32 active;
    s32 j;
    s32 ids[3];
    s32 i;
    s32 playing;
    s32 keep;

    playing = 0;
    keep = 0;
    D_80041F00 = 0;
    if (D_800B0DF0) {
        config = ((Game2D540Scene *)D_800B0DF0)->music;
    } else {
        config.mode = 1;
        config.tracks[0].volume = 0;
        config.tracks[1].volume = 0;
        config.unkD = 2;
        config.tracks[0].id = 0;
        config.tracks[1].id = 0;
    }
    D_80041F04 = 0;
    D_80041F08 = 0;
    D_80041F0C = 0;
    if (config.tracks[0].id == 1 && (D_800D2E4C[4] & 0x80)) {
        config.tracks[0].id = 0x46;
        config.tracks[0].fade = 0x10;
    }
    switch (config.mode) {
    case 2:
        keep = 1;
    case 0:
    case 4:
        func_1000DEC4();
        break;
    case 3:
        keep = 1;
    case 1:
        if (D_800BE9B4 == 2) {
            func_1000DEC4();
        } else if (D_800BE9F8 != 0x22) {
            keep = 0;
            config.tracks[0].id = -1;
            config.tracks[1].id = -1;
        }
        break;
    }
    active = i = func_1000B548(&ids);
    for (; i < 3; i++) {
        ids[i] = -1;
    }
    if (config.mode == 4 && config.tracks[1].id >= 0) {
        for (i = 0; i < 3; i++) {
            if (config.tracks[1].id == ids[i]) {
                if (config.tracks[0].id >= 0) {
                    for (j = 0; j < 3; j++) {
                        if (config.tracks[0].id == ids[j]) {
                            config.tracks[1].id = 0;
                        }
                    }
                }
                if (config.tracks[1].id >= 0) {
                    config.tracks[0].id = config.tracks[1].id;
                    config.tracks[0].fade = config.tracks[1].fade;
                    config.tracks[0].volume = config.tracks[1].volume;
                }
            }
        }
        if (config.tracks[1].id >= 0) {
            config.tracks[1].id = 0;
        }
    }
    func_1000E2F4(0);
    if (!keep) {
        for (i = 0; i < 3; i++) {
            if (ids[i] != -1) {
                if (config.tracks[0].id == ids[i]) {
                    func_1000E46C(config.tracks[0].id, 0, config.tracks[0].fade, 0);
                    func_1000E46C(config.tracks[0].id, 100, config.tracks[0].fade ^ 0xFFFF, 0);
                    func_1000E40C(config.tracks[0].id, config.tracks[0].volume);
                    func_1000DF68(config.tracks[0].id, 0x7FFF, 0);
                    ids[i] = -1;
                    config.tracks[0].id = -1;
                    active--;
                } else if (config.tracks[1].id == ids[i]) {
                    func_1000E46C(config.tracks[1].id, 0, config.tracks[1].fade, 0);
                    func_1000E46C(config.tracks[1].id, 100, config.tracks[1].fade ^ 0xFFFF, 0);
                    func_1000E40C(config.tracks[1].id, config.tracks[1].volume);
                    func_1000DF68(config.tracks[1].id, 0x7FFF, 0);
                    ids[i] = -1;
                    config.tracks[1].id = -1;
                    active--;
                }
            }
        }
    }
    if (config.tracks[0].id >= 0) {
        playing = 1;
    }
    if (config.tracks[1].id >= 0) {
        playing++;
    }
    if (active != 0 && playing < active) {
        // RULE-EXCEPTION: reuse, j holds the number of extra tracks to stop here (inner index above, found slot below); a separate count local moves the playing and keep homes (0x150000D8 sw $zero,68(sp) becomes 64(sp)) and scores 158 to 239 by declaration position, counting active down in place scores 520
        j = active - playing;
        for (i = 2; i >= 0 && j != 0; i--) {
            if (ids[i] != -1) {
                func_1000DE1C(ids[i], 4);
                ids[i] = -1;
                j--;
            }
        }
    }
    if (config.tracks[0].id >= 0) {
        j = -1;
        for (i = 0; i < 3; i++) {
            if (ids[i] != -1) {
                j = i;
            }
        }
        if (j == -1) {
            if (config.tracks[0].id > 0) {
                func_1000D96C(config.tracks[0].id, 0, 0);
            }
        } else {
            if (config.tracks[0].id > 0) {
                func_1000D96C(config.tracks[0].id, ids[j], 5);
            } else {
                func_1000DE1C(ids[j], 4);
            }
            ids[j] = -1;
        }
        if (config.tracks[0].id > 0) {
            func_1000E46C(config.tracks[0].id, 0, config.tracks[0].fade, 0);
            func_1000E40C(config.tracks[0].id, config.tracks[0].volume);
        }
    }
    j = -1;
    if (config.tracks[1].id >= 0) {
        for (i = 0; i < 3; i++) {
            if (ids[i] != -1) {
                j = i;
            }
        }
        if (j == -1) {
            if (config.tracks[1].id > 0) {
                func_1000D96C(config.tracks[1].id, 0, 0);
            }
        } else {
            if (config.tracks[1].id > 0) {
                func_1000D96C(config.tracks[1].id, ids[j], 5);
            } else {
                func_1000DE1C(ids[j], 4);
            }
            ids[j] = -1;
        }
        if (config.tracks[1].id > 0) {
            func_1000E46C(config.tracks[1].id, 0, config.tracks[1].fade, 0);
            func_1000E40C(config.tracks[1].id, config.tracks[1].volume);
        }
    }
    func_10017944(1, config.unkD);
}
void func_15000940(s32);
void *func_1515D480(s32);
extern s32 D_80082FA0;
extern void *D_800B0DF0;
extern f32 D_800D3670, D_800D9B1C, D_800D9B20;
extern f32 D_800D9AC0[], D_800D9AF8[];
extern u8 D_800D9B68[4][3], D_800D9B78[4][3];
extern u8 D_800D9B84[], D_800D9B88[];
extern u8 D_800D9BD0[];
extern s32 D_800D9E10[];
extern u8 D_800D9E20;
extern u8 D_800D9AF0, D_800D9B18, D_800D9B8B, D_800D9B8C;

void func_150006E0(s32 arg0) {
    s32 i;
    s32 j;
    u8 *first;
    u8 *second;

    D_800D9B20 = (f32)(u32)*(u16 *)((u8 *)D_800B0DF0 + 2);
    D_800D9B1C = (f32)(u32)*(u16 *)D_800B0DF0;
    D_800D3670 = 100.0f - D_800D9B1C;
    func_15000940(arg0);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 3; i++) {
            D_800D9B68[j][i] = 0;
            D_800D9B78[j][i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        D_800D9B84[i] = 0;
        D_800D9B88[i] = 0;
    }
    D_800D9B8B = 0xFF;
    D_800D9B8C = 0xFF;
    D_800D9E20 = 0xB;
    for (i = 0; i <= D_80082FA0; i++) {
        D_800D9E10[i] = (s32)func_1515D480(D_800D9E20);
    }
    for (j = 0; j <= D_80082FA0; j++) {
        for (i = 0; i < 2; i++) {
            D_800D9BD0[j * 16 + i * 8 + 0] = D_800D9BD0[j * 16 + i * 8 + 4] = 0xFF;
            D_800D9BD0[j * 16 + i * 8 + 1] = D_800D9BD0[j * 16 + i * 8 + 5] = 0xFF;
            D_800D9BD0[j * 16 + i * 8 + 2] = D_800D9BD0[j * 16 + i * 8 + 6] = 0xFF;
        }
    }
    for (j = 0; j <= D_80082FA0; j++) {
        D_800D9AC0[j * 3] = -1.0f;
    }
    D_800D9AF0 = 0;
    for (j = 0; j <= D_80082FA0; j++) {
        D_800D9AF8[j * 2] = -1.0f;
    }
    D_800D9B18 = 0;
}

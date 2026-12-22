#include "types.h"
#define F3DEX_GBI_2
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_197F20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

typedef struct Game197F20CameraConfig Game197F20CameraConfig;
typedef void (*Game197F20Callback)(Game197F20CameraConfig *, s32, s32);

struct Game197F20CameraConfig {
    s32 flags;
    u8 pad4[4];
    u8 count;
    u8 index9;
    u8 padA[2];
    f32 posC;
    f32 pos10;
    f32 pos14;
    f32 *x;
    f32 *y;
    f32 *zoom;
    u8 unk_24[2];
    u16 unk_26;
    u8 unk_28[3];
    u8 unk_2B;
    Game197F20Callback callback;
};

typedef struct Game197F20Camera {
    u8 pad0[0xD];
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    Game197F20CameraConfig *config;
    u8 unk_14;
    u8 state;
    s16 unk_16;
    s16 unk_18;
    u8 unk_1A;
    u8 unk_1B[3];
    u8 unk_1E;
    u8 initialised;
    s8 unk_20;
    u8 unk_21[3];
    u8 *unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    f32 width;
    f32 height;
    f32 outX;
    f32 outY;
    f32 drawX;
    f32 drawY;
    f32 screenX;
    f32 screenY;
    f32 angle;
    f32 x;
    f32 y;
    f32 baseX;
    f32 baseY;
    f32 yaw;
    f32 unk_70;
} Game197F20Camera;

extern struct108 *D_800DBFF0;
extern u8 D_800C35EA;
extern u8 D_800CC4B3[];
extern u8 D_800BE9A0;
extern f32 D_800BE9A4;
extern u16 D_800BE710;
extern u8 D_800D1994;
void func_150428D4(void *, s32 *, s32 *, s32 *);
s32 func_151F2CDC(void);
u8 *func_1516C878(void *arg0, s32 arg1, s16 arg2);
void func_1516CC58(Game197F20Camera *arg0);

#define CAMERA_MODE(config) ((config)->flags & 0xF00)

void func_1516AA70(Game197F20Camera *arg0) {
    Game197F20Callback callback;
    struct108 *player;
    s32 width;
    s32 height;
    s32 depth;
    s32 instant;

    player = D_800DBFF0;
    instant = arg0->config->flags & 0x400;

    if (arg0->config->unk_2B != 0 && D_800C35EA != 1) {
        arg0->config->count = 0;
        func_1516972C(arg0);
        return;
    }
    arg0->outX = arg0->x;
    arg0->outY = arg0->y;
    switch (arg0->state) {
    case 1:
        arg0->unk_16 = 0;
        arg0->unk_18 = 0;
        if (instant) {
            arg0->unk_2C = 1.0f;
        } else {
            arg0->unk_2C = 0.33333334f;
        }
        if (arg0->config->flags & 2) {
            arg0->unk_1B[0] = arg0->unk_1B[1] = arg0->unk_1B[2] = 0;
            arg0->unk_1E = 2;
            arg0->unk_16 = 4;
            arg0->unk_18 = 10;
            arg0->state = 8;
            arg0->unk_28 = 1.0f;
            func_1516CC58(arg0);
            arg0->unk_E = 1;
            arg0->unk_70 = arg0->x;
        } else {
            arg0->state = 2;
        }
        arg0->unk_30 = 1.0f;
        arg0->unk_34 = 1.0f;
        arg0->unk_1A = 0;
        break;
    case 2:
        func_150428D4(arg0->unk_24, &width, &height, &depth);
        arg0->unk_30 = width >> 1;
        arg0->unk_34 = height >> 1;
        arg0->unk_28 += arg0->unk_2C * D_800BE9A4;
        if (instant) {
            arg0->unk_18 = 0;
        }
        if (arg0->unk_28 > 0.75f && arg0->unk_18 == 0) {
            arg0->unk_18 = 10;
        }
        if (arg0->unk_18 != 0) {
            arg0->unk_18 -= D_800BE9A0;
            arg0->unk_18 = (arg0->unk_18 < 0) ? 0 : arg0->unk_18;
            arg0->unk_1A = (10.0f - arg0->unk_18) / 10.0f * 255.0f;
        }
        if (arg0->unk_28 > 1.0f) {
            arg0->unk_28 = 1.0f;
            arg0->state = 4;
            arg0->unk_16 = 180;
        }
        arg0->unk_E = 1;
        break;
    case 4:
        if (instant) {
            arg0->unk_16 = 0;
        }
        arg0->unk_16 -= D_800BE9A0 * 45;
        arg0->unk_16 = (arg0->unk_16 < 0) ? 0 : arg0->unk_16;
        arg0->unk_18 -= D_800BE9A0;
        arg0->unk_18 = (arg0->unk_18 < 0) ? 0 : arg0->unk_18;
        arg0->unk_1A = (10.0f - arg0->unk_18) / 10.0f * 255.0f;
        if (arg0->unk_16 == 0) {
            arg0->state = 0x10;
        }
        break;
    case 8:
        arg0->unk_16 -= D_800BE9A0;
        arg0->unk_16 = (arg0->unk_16 < 0) ? 0 : arg0->unk_16;
        arg0->unk_1B[arg0->unk_1E] = (4 - (f32)arg0->unk_16) / 4 * 170;
        if (arg0->unk_16 == 0) {
            if (--arg0->unk_1E > 100) {
                arg0->state = 0x10;
                arg0->unk_18 = 10;
            } else {
                arg0->unk_16 = 4;
            }
        }
        break;
    case 0x40:
        arg0->unk_16 -= D_800BE9A0;
        arg0->unk_16 = (arg0->unk_16 < 0) ? 0 : arg0->unk_16;
        if (instant) {
            arg0->unk_16 = 0;
        }
        arg0->unk_1A = arg0->unk_16 / 10.0f * 255.0f;
        if (arg0->unk_16 == 0) {
            arg0->unk_20++;
            if (arg0->unk_20 < arg0->config->count) {
                arg0->unk_24 = func_1516C878(arg0->config, arg0->unk_20, arg0->unk_D);
                arg0->unk_18 = 10;
                arg0->state = 0x10;
                arg0->config->flags |= 0x2000;
                callback = arg0->config->callback;
                if (callback != NULL) {
                    callback(arg0->config, arg0->unk_20 - 1, arg0->state);
                }
                arg0->config->flags &= ~0x2000;
            } else {
                arg0->unk_18 = 5;
                arg0->state = 0x80;
                arg0->unk_28 = 1.0f;
                arg0->unk_2C = 0.25f;
            }
        }
        if (!instant) {
            break;
        }
    case 0x10:
        func_150428D4(arg0->unk_24, &width, &height, &depth);
        arg0->unk_30 = width >> 1;
        arg0->unk_34 = height >> 1;
        arg0->unk_18 -= D_800BE9A0;
        arg0->unk_18 = (arg0->unk_18 < 0) ? 0 : arg0->unk_18;
        if (instant) {
            arg0->unk_18 = 0;
        }
        arg0->unk_1A = (10.0f - arg0->unk_18) / 10.0f * 255.0f;
        if (arg0->unk_18 == 0) {
            arg0->unk_16 = arg0->config->unk_26;
            arg0->state = 0x20;
            arg0->config->flags |= 0x4000;
        }
        if (!instant) {
            break;
        }
    case 0x20: {
        s32 advance;

        advance = 0;
        // RULE-EXCEPTION: compiler-deleted, the (u16) cast costs one ugen temp that as1 deletes; the reference's
        // andi t3 at 0x1516B320 is one temp later than without it (score 675); `& 0xFFFF` also scores 0
        if ((u16)arg0->config->flags & 0x4000) {
            callback = arg0->config->callback;
            if (callback != NULL) {
                callback(arg0->config, arg0->unk_20, arg0->state);
            }
            arg0->config->flags &= ~0x4000;
        }
        arg0->unk_16 -= D_800BE9A0;
        arg0->unk_16 = (arg0->unk_16 < 0) ? 0 : arg0->unk_16;
        // RULE-EXCEPTION: compiler-deleted, the (u16) cast costs one ugen temp that as1 deletes; the reference's
        // andi t8 at 0x1516B398 is one temp later than without it (score 615); `& 0xFFFF` also scores 0
        if (((u16)arg0->config->flags & 0x10) && arg0->unk_14 == 0) {
            if (!(arg0->config->flags & 0x20) || func_151F2CDC() == 0) {
                if ((arg0->config->flags & 0x80) && arg0->unk_20 + 1 == arg0->config->count) {
                    if (D_800BE710 & 0x4000) {
                        arg0->unk_20 = -1;
                        advance = 1;
                        D_800D1994 = 0;
                    } else if (D_800BE710 & 0x8000) {
                        advance = 1;
                    }
                } else if (D_800BE710 & 0x8000) {
                    advance = 1;
                } else if (!(arg0->config->flags & 0x40) && (D_800BE710 & 0x4000)) {
                    advance = 1;
                    arg0->unk_20 = arg0->config->count;
                }
            }
        }
        if (CAMERA_MODE(arg0->config) & 0x100) {
            arg0->config->flags &= ~0x100;
            advance = 1;
        }
        if (!(CAMERA_MODE(arg0->config) & 0x200) && advance) {
            arg0->unk_16 = 10;
            arg0->state = 0x40;
        }
    }
        break;
    case 0x80:
        if (arg0->config->flags & 2) {
            arg0->unk_18 -= D_800BE9A0;
            arg0->unk_18 = (arg0->unk_18 < 0) ? 0 : arg0->unk_18;
            arg0->unk_1B[0] = arg0->unk_18 / 5.0f * 85.0f;
            arg0->unk_1B[2] = arg0->unk_1B[1] = arg0->unk_1B[0];
        } else {
            arg0->unk_28 -= arg0->unk_2C * D_800BE9A4;
        }
        if (arg0->unk_28 < 0.0f || arg0->unk_18 == 0) {
            arg0->unk_28 = 0.0f;
            arg0->state = 0;
            arg0->unk_20 = 0;
            arg0->config->flags |= 0x1000;
            callback = arg0->config->callback;
            if (callback != NULL) {
                callback(arg0->config, arg0->unk_20, arg0->state);
            }
            arg0->config->flags &= ~0x1000;
            D_800CC4B3[arg0->config->index9 * 0x32C] = 0;
            *(s16 *)player->pad6CC = 0;
            arg0->config->count = 0;
            func_1516972C(arg0);
        }
        break;
    }
    func_1516CC58(arg0);
}
typedef struct Game197F20Sprite {
    u8 pad0[6];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 padB[2];
    u8 flip;
    u8 padE[2];
    void *data;
} Game197F20Sprite;

s32 func_15094F70(s32, void *, s32, void *, s32, s32, s32, s32, s32);
s32 func_15095A48(s32, void *, f32, f32);
Gfx *func_1516C934(Gfx *, Game197F20Camera *, u8, u8, u8, u8);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern u16 D_8009055C[];
extern u16 D_8009056C[];
extern u16 D_8009057C[];
extern u16 D_8009058C[];
extern u16 D_8009059C[];
extern s32 D_800A4AC8[][2];
extern u8 D_800BE9C0;
extern u8 *D_800BE9C8[];
extern s32 D_800BEBA4;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern u8 D_800E0BDC;

Gfx *func_1516B6BC(Gfx *arg0, Game197F20Camera *arg1, s16 arg2) {
    Game197F20Sprite sprite;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x80($sp) that no instruction touches; without this local score
    // 204. Reading arg1->width directly in both scaleX expressions with the local unused gives the same bytes, so where it is
    // assigned is a guess
    f32 width;
    f32 offsetX;
    f32 offsetY;
    s32 dim;
    s32 scale;
    s32 full;
    Gfx *original = arg0;
    // RULE-EXCEPTION: compiler-deleted reads (maintainer ruling 2026-12-22, MATCH-PENDING): texWidth and texHeight are read here
    // and never used. The ROM has no instruction for these reads; it only reserves two homes that no instruction touches
    // (frame 0x98) and keeps the converted D_8009055C[3] and [4] in $f0 and $f2 and the camera width in $f14. The same reads
    // next to the D_800D2DA8 store give the same bytes, so the names and the position are a guess. Without them the frame is
    // 0x90 (score 1067); declared but unread scores 135. The rule checker does not flag them.
    f32 texWidth = D_8009055C[3];
    f32 texHeight = D_8009055C[4];

    if (arg1->config->flags & 4) {
        dim = 1;
    } else {
        dim = 0;
    }
    if (arg1->unk_E == 0) {
        return arg0;
    }
    if (D_800E0BDC == 0) {
        return arg0;
    }
    D_800D2DA8 = D_800D2DA9 = D_800D2DAA = 0;
    scale = D_800E0BDC + 1;
    sprite.flip = 0;
    sprite.alpha = (scale * 64) >> 8;
    width = arg1->width;
    sprite.scaleX = ((2.0f * width + 1.0f) / D_8009055C[3]) * 2355.2f * arg1->unk_28;
    sprite.scaleY = ((arg1->height + 1.0f) / D_8009055C[4]) * 4259.84f * arg1->unk_28;
    offsetX = D_8009057C[3] * (arg1->width / D_8009055C[3]) * 0.25f * arg1->unk_28;
    offsetY = D_8009057C[4] * (arg1->height / D_8009055C[4]) * 0.5f * arg1->unk_28;
    arg1->drawX = func_15047C00(arg1->angle + 3.1415927f) * (arg1->width * 0.5f) * 1.15f * arg1->unk_28 + arg1->outX - offsetX;
    arg1->drawY = func_15047D60(arg1->angle + 3.1415927f) * (arg1->height * 0.5f) * 1.04f * arg1->unk_28 + arg1->outY - offsetY;
    gDPPipeSync(arg0++);
    gDPSetCombine(arg0++, 0x30B261, 0xFF67FFFF);
    gDPSetOtherMode(arg0++, 0x2C0F, D_800A4AC8[25][0] | D_800A4AC8[25][1] | 4);
    if (arg1->config->flags & 2) {
        sprite.alpha = arg1->unk_1B[0] * 64.0f / 255.0f;
        sprite.alpha = (sprite.alpha * scale) >> 8;
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009056C, 0, &sprite, 0, 0, 0, 2, 3);
    } else {
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009055C, 0, &sprite, 0, 0, 0, 2, 3);
    }
    if (dim == 0) {
        arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->drawX + 5.0f, arg1->drawY + -5.0f);
    }
    if (arg1->angle > 0.0f && arg1->angle < 3.1415927f) {
        sprite.flip &= ~2;
    } else {
        sprite.flip |= 2;
    }
    if (arg1->angle > 1.5707964f && arg1->angle < 4.712389f) {
        sprite.flip |= 1;
    } else {
        sprite.flip &= ~1;
    }
    full = (D_800BEBA4 < ((s32)((u8 *)arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    if (full != 0) {
        return original;
    }
    if (arg1->config->flags & 2) {
        if (arg1->state == 1) {
            arg1->unk_70 = arg1->x;
        }
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        sprite.alpha = arg1->unk_1B[1] * 64.0f / 255.0f;
        sprite.alpha = (sprite.alpha * scale) >> 8;
        if (arg1->angle > 1.5707964f) {
            arg1->unk_70 += ((arg1->outX + offsetX) - arg1->unk_70) * 0.3f;
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->unk_70, arg1->outY - offsetY);
        } else {
            arg1->unk_70 += ((arg1->outX - offsetX) - arg1->unk_70) * 0.3f;
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->unk_70, arg1->outY - offsetY);
        }
        sprite.scaleX /= 2;
        sprite.scaleY /= 2;
        sprite.alpha = arg1->unk_1B[2] * 64.0f / 255.0f;
        sprite.alpha = (sprite.alpha * scale) >> 8;
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        if (arg1->angle > 1.5707964f) {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX - 2.5f, arg1->outY + -2.5f);
        } else {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX + 2.5f, arg1->outY + -2.5f);
        }
    } else {
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009057C, 0, &sprite, 0, 0, 0, 2, 3);
        if (dim == 0) {
            if (arg1->angle > 1.5707964f) {
                arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, (arg1->outX + offsetX) - 2.5f, (arg1->outY - offsetY) + -2.5f);
            } else {
                arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, (arg1->outX - offsetX) + 2.5f, (arg1->outY - offsetY) + -2.5f);
            }
        }
    }
    full = (D_800BEBA4 < ((s32)((u8 *)arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    if (full != 0) {
        return original;
    }
    if (dim != 0) {
        D_800D2DA8 = D_800D2DA9 = D_800D2DAA = 0;
    } else {
        D_800D2DA8 = arg1->config->unk_28[0];
        D_800D2DA9 = arg1->config->unk_28[1];
        D_800D2DAA = arg1->config->unk_28[2];
    }
    sprite.flip = 0;
    if (dim != 0) {
        sprite.alpha = 0x55;
    } else {
        sprite.alpha = 0xFF;
    }
    sprite.alpha = (sprite.alpha * scale) >> 8;
    gDPPipeSync(arg0++);
    gDPSetCombine(arg0++, 0x30B261, 0xFF67FFFF);
    gDPSetOtherMode(arg0++, 0x2C0F, D_800A4AC8[25][0] | D_800A4AC8[25][1] | 4);
    if (arg1->angle > 0.0f && arg1->angle < 3.1415927f) {
        sprite.flip &= ~2;
    } else {
        sprite.flip |= 2;
    }
    if (arg1->angle > 1.5707964f && arg1->angle < 4.712389f) {
        sprite.flip |= 1;
    } else {
        sprite.flip &= ~1;
    }
    sprite.scaleX = (arg1->width / D_8009055C[3]) * 2355.2f * arg1->unk_28;
    sprite.scaleY = (arg1->height / D_8009055C[4]) * 4259.84f * arg1->unk_28;
    if (arg1->config->flags & 2) {
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        sprite.alpha = arg1->unk_1B[1];
        sprite.alpha = (sprite.alpha * scale) >> 8;
        arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->unk_70, arg1->outY - offsetY);
        sprite.scaleX /= 2;
        sprite.scaleY /= 2;
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        sprite.alpha = arg1->unk_1B[2];
        sprite.alpha = (sprite.alpha * scale) >> 8;
        if (arg1->angle > 1.5707964f) {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX, arg1->outY);
        } else {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX, arg1->outY);
        }
    } else if (arg1->config->flags & 8) {
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009059C, 0, &sprite, 0, 0, 0, 2, 3);
        if (arg1->angle > 1.5707964f) {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX + offsetX, arg1->outY - offsetY);
        } else {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX - offsetX, arg1->outY - offsetY);
        }
    } else {
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009057C, 0, &sprite, 0, 0, 0, 2, 3);
        if (arg1->angle > 1.5707964f) {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX + offsetX, arg1->outY - offsetY);
        } else {
            arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, arg1->outX - offsetX, arg1->outY - offsetY);
        }
    }
    width = arg1->width;
    sprite.scaleX = ((2.0f * width) / D_8009055C[3]) * 2355.2f * arg1->unk_28;
    sprite.scaleY = (arg1->height / D_8009055C[4]) * 4259.84f * arg1->unk_28;
    if (arg1->config->flags & 2) {
        sprite.alpha = arg1->unk_1B[0];
        sprite.alpha = (sprite.alpha * scale) >> 8;
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009056C, 0, &sprite, 0, 0, 0, 2, 3);
    } else {
        arg0 = (Gfx *)func_15094F70((s32)arg0, D_8009055C, 0, &sprite, 0, 0, 0, 2, 3);
    }
    arg0 = (Gfx *)func_15095A48((s32)arg0, &sprite, (s32)arg1->drawX, (s32)arg1->drawY);
    full = (D_800BEBA4 < ((s32)((u8 *)arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    if (full != 0) {
        return original;
    }
    return func_1516C934(arg0, arg1, 0, 0, 0, (arg1->unk_1A * scale) >> 8);
}
extern s32 D_800DD254;
extern s32 D_800DD258;

u8 *func_1516C878(void *arg0, s32 arg1, s16 arg2) {
    s32 count;
    u8 *cursor;
    s32 value;

    switch (arg2) {
    case 0:
        cursor = ((u8 *(*)[2])D_800DD254)[*(s32 *)((u8 *)arg0 + 4)][0];
        break;
    case 1:
        cursor = ((u8 *(*)[2])D_800DD258)[*(s32 *)((u8 *)arg0 + 4)][0];
        break;
    case 2:
        cursor = *(u8 **)((u8 *)arg0 + 4);
        break;
    }
    count = 0;
    if (arg1 > 0) {
        value = *cursor;
        do {
            count += 1;
            if (value != 0) {
                do {
                    value = cursor[1];
                    cursor += 1;
                } while (value != 0);
            }
            if (value == 0) {
                do {
                    value = cursor[1];
                    cursor += 1;
                } while (value == 0);
            }
        } while (count != arg1);
    }
    return cursor;
}
Gfx *func_150417AC(Gfx *, f32, f32, u8 *, u8, u8, u8, u8, f32, f32, s32);
extern Gfx D_800859A0[];

Gfx *func_1516C934(Gfx *arg0, Game197F20Camera *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    Gfx *original;
    s32 index;
    u8 line[80];
    s32 first;
    s32 count;
    f32 x;
    f32 y;
    f32 offset;
    Game197F20Camera *text;

    index = 0;
    count = 0;
    // RULE-EXCEPTION: interchangeable, the reference keeps this copy in $t0 (0x1516C98C move $t0,$s2) and the newline loop
    // reads through it (0x1516C9EC lw $t9,0x24($t0)); without the copy the frame is 0x118 instead of 0x120
    text = arg1;
    original = arg0;
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
    // so its wording and position are a guess; `arg1 != NULL` or a flags test gives the same bytes. Without it
    // 0x1516C994 li $s7,10 moves up to 0x1516C94C and 0x1516C9F0 addu $v0,$t9,$s3 disappears (score 802)
    if (arg1 == NULL) {
    }
    {
        u8 *src;

        x = arg1->screenX - arg1->unk_30;
        y = arg1->screenY - arg1->unk_34;
        gSPDisplayList(arg0++, D_800859A0);
        first = 1;
        while (text->unk_24[index] == '\n') {
            index++;
        }
        do {
            if ((D_800BEBA4 < ((s32)((u8 *)arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0) {
                return original;
            }
            // RULE-EXCEPTION: interchangeable, 0x1516CA4C adds the index first (addu $a0,$s3,$v1);
            // &text->unk_24[index] adds the pointer first (score 10)
            src = (u32)index + text->unk_24;
            // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
            // here, so its wording and position are a guess; `arg1->unk_30 > arg1->unk_34` gives the same bytes.
            // Without it arg1 leaves $s2, and y and 4096.0f swap $f20 and $f22 (score 946)
            if (y > arg1->screenY + arg1->height) {
            }
            line[count] = *src;
            if (line[count] == '\n') {
                line[count] = '\0';
            }
            if (line[count] == '\0') {
                s32 width;
                s32 height;
                s32 spacing;
                s32 flags;

                func_150428D4(line, &width, &height, &spacing);
                if (!first) {
                    y += height;
                } else {
                    first = 0;
                }
                flags = arg1->config->flags;
                if (flags & 0x20000) {
                    offset = arg1->unk_30 - (width >> 1) - 1.0f;
                } else {
                    offset = 0.0f;
                }
                if (flags & 0x40000) {
                    arg0 = func_150417AC(arg0, x + offset + 1.0f, y, line, 255, 255, 255, arg5, 4096.0f, 4096.0f, count);
                } else if (!(flags & 4)) {
                    arg0 = func_150417AC(arg0, x + offset + 1.0f, y, line, 0, 0, 0, arg5, 4096.0f, 4096.0f, count);
                } else {
                    arg0 = func_150417AC(arg0, x + offset, y, line, arg2, arg3, arg4, arg5, 4096.0f, 4096.0f, count);
                }
                count = 0;
                y += spacing;
            } else {
                count++;
            }
        } while (text->unk_24[index++] != '\0');
        return arg0;
    }
}
typedef struct Game197F20Heading {
    f32 value;
    u8 pad4[0x328];
} Game197F20Heading;

extern Game197F20Heading D_800CC310[];
extern u16 D_8009055C[];
extern u16 D_8009057C[];
void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void func_1516D0CC(Game197F20Camera *, f32 *, f32 *, f32 *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);

void func_1516CC58(Game197F20Camera *arg0) {
    f32 x;
    f32 y;
    f32 z;
    f32 value;
    s32 offsetX;
    s32 offsetY;
    Game197F20CameraConfig *config = arg0->config;
    f32 scale;

    if (config->flags & 0x8000) {
        scale = *config->x * 0.01f;
        arg0->x = *(f32 *)((u8 *)D_800BE628 + 4) * scale;
        scale = *config->y * 0.01f;
        scale = 1.0f - scale;
        arg0->y = *(f32 *)((u8 *)D_800BE628 + 8) * scale;
        value = *config->zoom * 0.01f;
        value = (value < 0.0f) ? 0.0f : ((value > 1.0f) ? 1.0f : value);
        value = 70.0f * value + 55.0f;
        value *= 0.017453292f;
        arg0->angle = value;
        if (config->flags & 0x10000) {
            func_1516D0CC(arg0, &arg0->x, &arg0->y, &arg0->angle);
        }
    } else {
        func_1501A764(0, config->posC, config->pos10, config->pos14, &x, &y, &z);
        if (arg0->initialised == 0) {
            arg0->baseX = x;
            arg0->baseY = y;
            arg0->yaw = D_800CC310[arg0->config->index9].value - D_800DBFF0->unk37C - 180.0f;
            arg0->initialised = 1;
        }
        value = arg0->yaw;
        arg0->x = arg0->baseX;
        arg0->y = arg0->baseY;
        if (value < 0.0f) {
            value += 360.0f;
        }
        if (value > 180.0f) {
            value -= 360.0f;
        }
        if (value > 90.0f) {
            value = 180.0f - value;
        } else if (value < -90.0) {
            value = -180.0f - value;
        }
        value = value / -180.0f + 0.5f;
        value = 70.0f * value + 55.0f;
        value *= 0.017453292f;
        arg0->angle = value;
        func_1516D0CC(arg0, &arg0->x, &arg0->y, &arg0->angle);
    }
    arg0->outX = arg0->x;
    arg0->outY = arg0->y;
    offsetX = D_8009057C[3] * (arg0->width / D_8009055C[3]) * 0.25f;
    offsetY = D_8009057C[4] * (arg0->height / D_8009055C[4]) * 0.5f;
    arg0->screenX = (s32)(func_15047C00(arg0->angle + 3.1415927f) * (arg0->width * 0.5f) * 1.15f + arg0->x - offsetX);
    arg0->screenY = func_15047D60(arg0->angle + 3.1415927f) * (arg0->height * 0.5f) * 1.04f + arg0->y - offsetY;
}
extern u16 D_80090562;
extern u16 D_80090582;

void func_1516D0CC(Game197F20Camera *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 offset;
    f32 x;

    offset = arg0->width / D_80090562 * D_80090582 * 0.25f * arg0->unk_28;
    x = *arg1 + func_15047C00(arg0->angle + 3.1415927f) * (arg0->width * 0.5f) * 1.15f * arg0->unk_28 - offset;
    top = *arg2 - arg0->height;
    bottom = *arg2;
    left = x - arg0->width * 0.5f;
    right = arg0->width * 0.5f + x;
    if (arg0 != NULL) {
        if (top < D_800BE628->top) {
            *arg2 = D_800BE628->top + arg0->height;
        } else if (D_800BE628->bottom < bottom) {
            *arg2 = D_800BE628->bottom;
        }
        if (left < D_800BE628->left) {
            *arg1 -= left - D_800BE628->left;
        } else if (D_800BE628->right < right) {
            *arg1 += D_800BE628->right - right;
        }
        *arg1 = (s32)*arg1;
        *arg2 = (s32)*arg2;
    }
}
void func_1516D2D8(void) {

}

void func_1516D2E0(void *arg0) {
    if ((arg0 != 0) && (*(u8 *)((u8 *)arg0 + 0) == 0x51)) {
        *(s8 *)(*(u8 **)((u8 *)arg0 + 0x10) + 8) = 0;
        func_1516972C(arg0);
        *(s8 *)((u8 *)arg0 + 0x15) = 0;
    }
}
typedef struct {
    s32 field_0;
    u8 pad_4[4];
    u8 field_8;
} Game197F20Data;

typedef struct {
    u8 field_0;
    u8 pad_1[0xF];
    Game197F20Data *field_10;
    u8 pad_14[0xC];
    u8 field_20;
} Game197F20State;

void func_1516D328(Game197F20State *arg0) {
    if ((arg0 != 0) && (arg0->field_0 == 0x51)) {
        arg0->field_10->field_0 |= 0x100;
        arg0->field_10->field_0 &= ~0x400;
        arg0->field_20 = arg0->field_10->field_8;
    }
}
void *func_1516D378(void *arg0) {
    s32 *temp_v1;

    if ((arg0 != 0) && (*(u8 *)((u8 *)arg0 + 0) == 0x51)) {
        temp_v1 = *(s32 **)((u8 *)arg0 + 0x10);
        *temp_v1 |= 0x100;
        temp_v1 = *(s32 **)((u8 *)arg0 + 0x10);
        *temp_v1 &= ~0x400;
        return arg0;
    }
    return 0;
}
void *func_1516D3C4(void *arg0) {
    s32 *temp_v1;

    if ((arg0 != 0) && (*(u8 *)((u8 *)arg0 + 0) == 0x51)) {
        temp_v1 = *(s32 **)((u8 *)arg0 + 0x10);
        *temp_v1 |= 0x500;
        return arg0;
    }
    return 0;
}

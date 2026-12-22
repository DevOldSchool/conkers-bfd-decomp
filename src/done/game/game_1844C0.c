#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1844C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Raw identity-matrix entry reads only a0. Legacy callers also forward
 * an unused a1, so retain an unspecified argument list for those calls. */
void func_150A7BC0();

void *func_10022EC0(void *, const void *, u32);
/* Raw callee forwards full-width a0 and stores full-width a1. */
s32 func_1503F62C(s32, s32, void *, void *, void **, void *, void *);
void *func_1515D480(s32);
extern s32 D_80082FA0;

s32 func_15157010(s32 arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 var_s0;
    s32 var_s1;
    s32 temp_v0_2;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_v0;

    temp_v0_2 = *(u8 *)arg0;
    var_s0 = 0x36;
    if (temp_v0_2 & 0x80) {
        var_s0 = 0x5B;
    } else if (temp_v0_2 & 0x10) {
        var_s0 = 0x4C;
    }
    temp_v0 = func_15167A68(var_s0, arg7, arg5 + 0x120, 1, (u8) (s32) (u8) arg6, 1U);
    if (temp_v0 == 0) {
        return 0;
    }
    func_10022EC0(temp_v0 + 0x10, (u8 *) arg0, 0x58);
    func_1503F62C(*(s32 *)((u8 *)(temp_v0) + 0x18), *(s32 *)((u8 *)(temp_v0) + 0x1C), temp_v0 + 0x6C, temp_v0 + 0x70, (void **)(temp_v0 + 0x74), temp_v0 + 0x78, temp_v0 + 0x68);
    temp_s0 = temp_v0 + 0x7C;
    func_150A7BC0(temp_s0);
    temp_s1 = temp_v0 + 0xBC;
    func_150A7BC0(temp_s1);
    *(u8 **)(*(u8 **)(temp_v0 + 0x68) + 0x3E0) = temp_s0;
    *(u8 **)(*(u8 **)(temp_v0 + 0x68) + 0x3E4) = temp_s1;
    func_1503F5B8(*(void **)((u8 *)(temp_v0) + 0x68), 1, arg1, arg2, 0.0f, 0);
    *(s32 *)((u8 *)(temp_v0) + 0xFC) = arg3;
    *(s32 *)((u8 *)(temp_v0) + 0x118) = arg4;
    *(s8 *)((u8 *)(temp_v0) + 0x100) = 0;
    var_s1 = 0;
    temp_s0 = temp_v0;
    do {
        var_s1 += 1;
        temp_s0 += 4;
        *(s32 *)((u8 *)(temp_s0) + 0x100) = 0;
    } while (var_s1 < 4);
    *(u8 **)((u8 *)(temp_v0) + 0x114) = 0;
    if (arg3 != 0) {
        var_s1 = 0;
        temp_s0 = temp_v0;
        if (D_80082FA0 >= 0) {
            do {
                *(void **)((u8 *)(temp_s0) + 0x104) = func_1515D480(arg3);
                var_s1 += 1;
                temp_s0 += 4;
            } while (D_80082FA0 >= var_s1);
        }
        *(u8 **)((u8 *)(temp_v0) + 0x114) = func_1515D440();
    }
    return (s32) temp_v0;
}
void func_100043B4(void *, s32);
extern s32 D_80082FA0;

void func_151571C4(void *arg0) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (((s32 *)((u8 *)arg0 + 0x104))[i] != 0) {
            func_100043B4((void *)((s32 *)((u8 *)arg0 + 0x104))[i], 4);
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0x114) != 0) {
        func_100043B4((void *)*(s32 *)((u8 *)arg0 + 0x114), 4);
    }
}
extern void func_151571C4(void *arg0);
extern void func_1518CA04(s32 arg0);

void func_15157248(void *arg0) {
    func_151571C4(arg0);
    func_1518CA04(*(s32 *)((u8 *)arg0 + 0x18));
    func_1503F7B8(*(void **)((u8 *)arg0 + 0x68));
    func_15169804(arg0);
}
void func_1515728C(void *arg0) {
    func_151571C4(arg0);
    func_1518CA04(*(s32 *)((u8 *)arg0 + 0x18));
    func_1503F7B8(*(void **)((u8 *)arg0 + 0x68));
    func_15169824(arg0);
}
extern s32 D_800BE9E4;
void func_1503F4B0(void *);

typedef struct Game1844C0Effect {
    u8 unk_0[0x10];
    u8 flags;
    s8 updateCallback;
    s8 drawCallback;
    u8 unk_13[3];
    s16 timer;
    u8 unk_18[0x43 - 0x18];
    u8 alpha;
    u8 unk_44[0x64 - 0x44];
    s16 fadeTime;
    s16 fadeStep;
    void *model;
} Game1844C0Effect;

extern s32 (*D_8008AD90[])(Game1844C0Effect *);
extern s32 (*D_8008ADA0[])(Game1844C0Effect *);

void func_151572D0(Game1844C0Effect *effect) {
    s32 result;
    u8 stopped;

    stopped = 0;
    if (effect->flags & 1) {
        effect->timer -= D_800BE9E4;
        if (effect->timer < 0) {
            stopped = 1;
        }
    }
    if (!stopped) {
        if (effect->updateCallback != -1) {
            result = D_8008AD90[effect->updateCallback](effect);
            if (result == 0) {
                stopped = 1;
            }
        }
        if (effect->drawCallback != -1) {
            result = D_8008ADA0[effect->drawCallback](effect);
            if (result == 0) {
                stopped = 1;
            }
        }
    }
    if (!stopped) {
        func_1503F4B0(effect->model);
    }
    if (!stopped && (effect->flags & 0x20)) {
        s16 timer = effect->timer;

        if (timer < effect->fadeTime) {
            // RULE-EXCEPTION: reuse, result holds the callback status then the fade alpha; the reference computes the alpha into $v0 (0x151573EC mflo $v0) with the timer in $v1; a separate alpha local scores 30 (v0/v1 swapped)
            result = timer * effect->fadeStep;
            if (result < effect->alpha) {
                effect->alpha = result;
            }
        }
    }
    if (stopped) {
        func_1516972C(effect);
    }
}
typedef struct Game1844C0Mask {
    s16 pad0;
    s16 bits;
} Game1844C0Mask;

typedef struct Game1844C0RenderPreset {
    s32 first, second;
} Game1844C0RenderPreset;

typedef struct Game1844C0RenderActor {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11[2];
    s8 preCallback;
    s8 postCallback;
    u8 pad15[0xB];
    s32 state;
    s32 geometry0;
    s32 geometry1;
    s32 presetIndex;
    u8 pad30[3];
    u8 combine;
    s32 flags34;
    s32 flags38;
    s8 colorMode0;
    s8 colorMode1;
    u8 pad3E[2];
    u8 color1[4];
    u8 color0[4];
    u8 pad48[4];
    s32 owner;
    u8 generation;
    u8 attachmentMode;
    u8 pad52[2];
    u8 position[0xC];
    Game1844C0Mask *mask;
    u8 pad64[4];
    u8 *textures;
    u32 *lists;
    u8 listCount;
    u8 pad71[3];
    u32 segment4;
    u8 pad78[0x84];
    u8 attachments[4];
} Game1844C0RenderActor;

typedef Gfx *(*Game1844C0PreCallback)(Gfx *, Game1844C0RenderActor *, s16, u8 *, u8 *);
typedef Gfx *(*Game1844C0PostCallback)(Gfx *, Game1844C0RenderActor *, s16, u8 *);
extern Game1844C0PreCallback D_8008ADBC[];
extern Game1844C0PostCallback D_8008ADCC[];
extern Game1844C0RenderPreset D_800A4AC8[];
extern u8 D_800BE9C0;
extern u8 D_80083740[];
extern u8 D_800838C0[];
extern u8 D_80083A40[];
extern u8 D_80083BC0[];
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 func_151462C8(s32, void *, u8, s32, u8, s16, void *, u8, s32);

Gfx *func_15157420(Gfx *arg0, Game1844C0RenderActor *arg1, s16 arg2) {
    s32 attached;
    u8 sync;
    s16 red0;
    s16 green0;
    s16 blue0;
    s16 alpha0;
    s16 red1;
    s16 green1;
    s16 blue1;
    s16 alpha1;

    sync = 1;
    if (arg1->preCallback != -1) {
        u8 proceed;
        arg0 = D_8008ADBC[arg1->preCallback](arg0, arg1, arg2, &sync, &proceed);
        if (proceed == 0) {
            return arg0;
        }
    }
    if ((arg1->flags & 8) && arg1->mask != NULL && !(arg1->mask->bits & (1 << arg2))) {
        return arg0;
    }
    arg0 = func_15142B7C(arg0, arg1->geometry0, arg1->geometry1);
    func_151441A4(&red0, &green0, &blue0, &alpha0,
        arg1->color1[0], arg1->color1[1], arg1->color1[2], arg1->color1[3],
        arg1->color0[0], arg1->color0[1], arg1->color0[2], arg1->color0[3],
        255, arg1->colorMode0);
    func_151442FC(&red1, &green1, &blue1, &alpha1,
        arg1->color1[0], arg1->color1[1], arg1->color1[2], arg1->color1[3],
        arg1->color0[0], arg1->color0[1], arg1->color0[2], arg1->color0[3],
        255, arg1->colorMode1);
    arg0 = func_15142C10(arg0, red1, green1, blue1, alpha1, &sync);
    arg0 = func_15142CF0(arg0, 0, 0, red0, green0, blue0, alpha0, &sync);
    arg0 = func_1513F4E4(arg0, arg1->combine, &sync);
    arg0 = func_15142FBC(arg0, arg1->state | 0x80000 | 0x2000 | 0xC00 | arg1->flags34 | arg1->flags38,
                        D_800A4AC8[arg1->presetIndex].first | D_800A4AC8[arg1->presetIndex].second, &sync);
    if (arg1->flags & 2) {
        if (arg1->flags & 4) {
            attached = 1;
        } else {
            attached = 0;
        }
        arg0 = (Gfx *)func_151462C8((s32)arg0, arg1->attachments, arg1->attachmentMode,
            arg1->owner, arg1->generation, arg2, arg1->position, attached, 0);
    }
    gDPPipeSync(arg0++);
    gDPSetFogColor(arg0++, 0, 0, 0, 255);
    gSPSegment(arg0++, 3, *(u32 *)(arg1->textures + D_800BE9C0 * 4 + 0x3E8));
    gSPSegment(arg0++, 1, arg1->segment4);
    if (arg1->color1[3] < 0xFF || arg1->color0[3] < 0xFF) {
        gSPSegment(arg0++, 8, (arg1->flags & 0x40) ? D_80083A40 : D_80083740);
    } else {
        gSPSegment(arg0++, 8, (arg1->flags & 0x40) ? D_80083BC0 : D_800838C0);
    }
    {
        s32 i;
        for (i = 0; i < arg1->listCount; i++) {
            gSPDisplayList(arg0++, arg1->lists[i]);
        }
    }
    if (arg1->postCallback != -1) {
        arg0 = D_8008ADCC[arg1->postCallback](arg0, arg1, arg2, &sync);
    }
    return arg0;
}

s32 func_15157860(s32 arg0) {
    func_150A7BC0((s32)((u8 *)arg0 + (D_800BE9C0 << 6) + 0x7C), arg0);
    return 1;
}
void func_15169260(void *arg0, s32 arg1, s32 arg2, u8 arg3);
extern s32 D_800A6060[];
void *func_10022EC0(void *, const void *, u32);
s32 func_15157010(s32, s32, f32, s32, s32, s32, s32, s32);

s32 func_15157898(void *arg0, void *arg1, s32 arg2, f32 arg3, s32 arg4,
                  s32 arg5, s32 arg6, u8 arg7, s32 arg8) {
    s32 temp_v0;

    temp_v0 = func_15157010((s32)arg0, arg2, arg3, arg4, arg5, arg6 + 0x38,
                            (s32)arg7, arg8);
    if (temp_v0 == 0) {
        return 0;
    }
    {
        s32 sp2C = temp_v0;
    func_10022EC0((void *)(temp_v0 + 0x120), arg1, 0x38);
    return sp2C;
    }
}
/* Call context: func_150A8050: unique active project prototype */
void func_150A8050(void *, f32, f32, f32);

s32 func_15157918(u8 *arg0) {
    f32 *rotation;

    rotation = (f32 *)(arg0 + 0x120);
    func_150A8050(((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0], rotation[0], rotation[1], rotation[2]);
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][12] = *(f32 *)(arg0 + 0x54);
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][13] = *(f32 *)(arg0 + 0x58);
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][14] = *(f32 *)(arg0 + 0x5C);
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][0] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][1] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][2] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][4] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][5] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][6] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][8] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][9] *= rotation[3];
    ((f32 (*)[16])(arg0 + 0x7C))[D_800BE9C0][10] *= rotation[3];
    return 1;
}
/* Slot 0 of D_8008AD90 receives the live owner. The selected constructor
 * paths reserve 0x158 bytes and copy 0x38 bytes at +0x120. These partial
 * views name only observed fields; unknown bytes remain opaque. The local
 * vector is the actual 12-byte velocity snapshot. Timing globals and the
 * live owner remain stable apart from these writes during normal execution,
 * with matching nontrapping binary32 operations.
 */

typedef struct Game1844C0MotionOwnerPrefix {
    u8 unknown00[0x54];
    f32 positionX54;
    f32 positionY58;
    f32 positionZ5C;
} Game1844C0MotionOwnerPrefix;

typedef struct Game1844C0MotionExtension {
    f32 value00;
    f32 value04;
    f32 value08;
    u8 unknown0C[4];
    Vec3f velocity10;
    f32 rate1C;
    f32 rate20;
    f32 rate24;
    f32 acceleration28;
    f32 damping2C;
    u8 flags30;
} Game1844C0MotionExtension;

extern f32 D_800BE9A4;
extern f32 D_800BE9A8;

s32 func_15157AA8(Game1844C0MotionOwnerPrefix *arg0) {
    Game1844C0MotionExtension *motion;
    Vec3f initialVelocity;
    u32 remaining;
    f32 accelerationX;
    f32 accelerationY;
    f32 accelerationZ;

    motion = (Game1844C0MotionExtension *)((u8 *)arg0 + 0x120);
    if (motion->flags30 & 1U) {
        initialVelocity = motion->velocity10;
        if (motion->flags30 & 8U) {
            remaining = (u32)D_800BE9E4;
            if (remaining != 0U) {
                do {
                    motion->velocity10.x = motion->velocity10.x * motion->damping2C;
                    motion->velocity10.z = motion->velocity10.z * motion->damping2C;
                    remaining -= 1U;
                } while (remaining != 0U);
            }
        }
        if (motion->flags30 & 4U) {
            motion->velocity10.y = motion->velocity10.y + motion->acceleration28 * D_800BE9A4;
            accelerationY = motion->acceleration28;
        } else {
            accelerationY = 0.0f;
        }
        accelerationX = (motion->velocity10.x - initialVelocity.x) * D_800BE9A8;
        accelerationZ = (motion->velocity10.z - initialVelocity.z) * D_800BE9A8;
        arg0->positionX54 = arg0->positionX54 + (initialVelocity.x + (0.5f * accelerationX) * D_800BE9A4) * D_800BE9A4;
        arg0->positionY58 = arg0->positionY58 + (initialVelocity.y + (0.5f * accelerationY) * D_800BE9A4) * D_800BE9A4;
        arg0->positionZ5C = arg0->positionZ5C + (initialVelocity.z + (0.5f * accelerationZ) * D_800BE9A4) * D_800BE9A4;
    }
    if (motion->flags30 & 2U) {
        motion->value00 = motion->value00 + motion->rate1C * D_800BE9A4;
        motion->value04 = motion->value04 + motion->rate20 * D_800BE9A4;
        motion->value08 = motion->value08 + motion->rate24 * D_800BE9A4;
    }
    return 1;
}
void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_15157D88(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, (s32) arg2, arg0 + 0x4C, arg0 + 0x50, arg0);
}
s32 func_15157DC8(s32 arg0) {
    func_15157DEC((u8 *)arg0, (u8 *)(arg0 + 0x120));
    return 1;
}
void func_15157DEC(u8 *arg0, u8 *arg1) {
    u8 *temp_v0;

    func_150A8050((u8 *)((s32)arg0 + (D_800BE9C0 << 6) + 0x7C),
                   *(f32 *)(arg1 + 0), *(f32 *)(arg1 + 4), *(f32 *)(arg1 + 8));
    *(f32 *)(arg0 + (D_800BE9C0 << 6) + 0xAC) = *(f32 *)(arg0 + 0x54);
    *(f32 *)(arg0 + (D_800BE9C0 << 6) + 0xB0) = *(f32 *)(arg0 + 0x58);
    *(f32 *)(arg0 + (D_800BE9C0 << 6) + 0xB4) = *(f32 *)(arg0 + 0x5C);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x7C) *= *(f32 *)(arg1 + 0xC);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x80) *= *(f32 *)(arg1 + 0xC);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x84) *= *(f32 *)(arg1 + 0xC);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x8C) *= *(f32 *)(arg1 + 0x10);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x90) *= *(f32 *)(arg1 + 0x10);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x94) *= *(f32 *)(arg1 + 0x10);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0x9C) *= *(f32 *)(arg1 + 0xC);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0xA0) *= *(f32 *)(arg1 + 0xC);
    temp_v0 = (u8 *)((u32)arg0 + (D_800BE9C0 << 6));
    *(f32 *)(temp_v0 + 0xA4) *= *(f32 *)(arg1 + 0xC);
}
typedef struct Game1844C0DisplayCommand {
    u32 word0;
    void *word1;
} Game1844C0DisplayCommand;

typedef struct Game1844C0Matrix {
    u8 bytes[0x40];
} Game1844C0Matrix;

extern u8 D_80089470;
extern Game1844C0Matrix D_800DCC10[];

Game1844C0DisplayCommand *func_15157F80(Game1844C0DisplayCommand *arg0, s32 arg1,
                                       s32 arg2, s32 arg3, u8 *arg4) {
    { Game1844C0DisplayCommand *command = arg0++; command->word0 = 0xDA380003; command->word1 = &D_80089470; }
    { Game1844C0DisplayCommand *command = arg0++; command->word0 = 0xDA380007; command->word1 = &D_800DCC10[arg2]; }
    *arg4 = 1;
    return arg0;
}
extern s32 D_800BE628;
extern u8 *D_800DC2A0[];

Game1844C0DisplayCommand *func_15157FE8(Game1844C0DisplayCommand *arg0, s32 arg1, s32 arg2, s32 arg3) {
    { Game1844C0DisplayCommand *command = arg0++; command->word0 = 0xDA380007; command->word1 = (u8 *)D_800BE628 + (arg2 * 0x180) + (D_800BE9C0 << 6) + 0x100; }
    { Game1844C0DisplayCommand *command = arg0++; command->word0 = 0xDA380005; command->word1 = D_800DC2A0[D_800BE9C0] + (arg2 << 6); }
    return arg0;
}
void func_15158078(s32 arg0, u8 arg1) {
    func_15169260(&D_800A6060, 3, arg0, arg1);
}

typedef s32 (*Game1844C0Update)(Game1844C0Effect *);

s32 func_151BECB8(void *);
s32 func_151B8C54(u8 *);
s32 func_150FB29C(u8 *);
s32 func_151BEB20(u8 *);
s32 func_151D6E60(u8 *);
s32 func_150FB188(void *);
s32 func_150C52CC(s32);
s32 func_151BEC94(s32, s32, s32, s32, s8 *);
s32 func_151D710C(void *, u8 *, s32, s32, s8 *);
void func_150FB1E8(s32, s32, s32, s32, s32);

/*
 * This unit's complete .data section, 0x8008AD60-0x8008ADD0: two display
 * lists that native code does not reference (the records at 0x8008BF9C,
 * 0x8008C414 and 0x8008C720, which carry this unit's callbacks, point at them)
 * and the update, draw, pre-draw and post-draw callback tables. game_F2730
 * also calls D_8008ADA8, the third draw entry.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008AD60[] = {
    gsDPPipeSync(),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_8008AD80[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

Game1844C0Update D_8008AD90[] = {
    (Game1844C0Update)func_15157AA8,
    (Game1844C0Update)func_151BECB8,
    (Game1844C0Update)func_151B8C54,
    (Game1844C0Update)func_150FB29C,
};
Game1844C0Update D_8008ADA0[] = {
    (Game1844C0Update)func_15157860,
    (Game1844C0Update)func_15157918,
    (Game1844C0Update)func_151BEB20,
    (Game1844C0Update)func_151D6E60,
    (Game1844C0Update)func_150FB188,
    (Game1844C0Update)func_15157DC8,
    (Game1844C0Update)func_150C52CC,
};
Game1844C0PreCallback D_8008ADBC[] = {
    (Game1844C0PreCallback)func_151BEC94,
    (Game1844C0PreCallback)func_151D710C,
    (Game1844C0PreCallback)func_150FB1E8,
    (Game1844C0PreCallback)func_15157F80,
};
Game1844C0PostCallback D_8008ADCC[] = {
    (Game1844C0PostCallback)func_15157FE8,
};

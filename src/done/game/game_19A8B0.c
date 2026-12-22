#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_19A8B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

typedef struct Game19A8B0Link {
    u8 pad0[4];
    s16 status;
} Game19A8B0Link;

typedef struct Game19A8B0Motion {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s16 velocityY;
    u8 pad1A[5];
    u8 alpha;
    u8 pad20[3];
    u8 kind;
    u8 active;
    u8 yFraction;
    s8 velocityXHigh;
    u8 velocityXLow;
    s8 velocityZHigh;
    u8 velocityZLow;
    u8 xFraction;
    u8 zFraction;
    u8 sizeHigh;
    u8 sizeLow;
    u8 pad2E[2];
    struct Game19A8B0Link *link;
} Game19A8B0Motion;

void func_1516D99C(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);

void func_1516D4E8(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, s16 arg23, s16 arg24, u8 arg25, s16 arg26, s32 arg27, s32 arg28, u8 arg29, s32 arg30);

s32 func_151EF610();

extern u8 D_800BE9A0;
extern u8 D_800DD2A0[4];
extern u8 D_800DD2A1;
extern u8 D_800DD2A2;
extern u8 D_800DD2A3;

void func_1516D400(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 4; i++) {
        if (D_800DD2A0[i] < 0xFF) {
            v = D_800DD2A0[i] + D_800BE9A0;
            if (v >= 0x100) {
                v = 0xFF;
            }
            D_800DD2A0[i] = v;
        }
    }
}

void *func_150448D0(s32, void *, s32, s32, s32, s32, s32, s32, s32);

void func_1516D4E8(s16 arg0, s16 arg1, s16 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, u8 arg19, u8 arg20, u8 arg21, u8 arg22, s16 arg23, s16 arg24, u8 arg25, s16 arg26, s32 arg27, s32 arg28, u8 arg29, s32 arg30) {
    Game19A8B0Motion *result;
    s32 kind;

    kind = arg27 ? 0x67 : 0x12;
    result = func_15167A68(kind, arg30, 0x34, 0, arg29, 1);
    if (result != 0) {
        result->x = arg0;
        result->y = arg1;
        result->z = arg2;
        result->pad1A[0] = arg3;
        result->pad1A[1] = arg4;
        result->pad1A[2] = arg5;
        result->pad1A[3] = arg6;
        result->pad1A[4] = arg7;
        result->alpha = arg8;
        result->pad20[0] = arg9;
        result->pad20[1] = arg10;
        result->pad20[2] = arg11;
        result->kind = arg12;
        result->scaleX = arg23;
        result->scaleY = arg24;
        result->active = arg25;
        result->velocityY = arg26;
        result->yFraction = 0;
        result->velocityXHigh = arg13;
        result->velocityXLow = arg14;
        result->velocityZHigh = arg15;
        result->velocityZLow = arg16;
        result->xFraction = arg17;
        result->zFraction = arg18;
        result->sizeHigh = arg19;
        result->sizeLow = arg20;
        result->pad2E[0] = arg21;
        result->pad2E[1] = arg22;
        if (arg28 != 0) {
            result->link = func_150448D0(-1, 0, arg28, 0x14, 0x14, 0x14, 0, (s32)&result->x, (s32)&result->scaleX);
            return;
        }
        result->link = 0;
    }
}

extern s32 D_800BE9E4;
extern s32 (*D_8008CBA0[])(Game19A8B0Motion *);

void func_1516D678(Game19A8B0Motion *arg0) {
    s32 value;
    Game19A8B0Link *link;

    value = arg0->active;
    if (value != 0) {
        value -= D_800BE9E4;
        if (value < 0) {
            value = 0;
        }
        arg0->active = value;
    }
    if (D_8008CBA0[arg0->kind](arg0) == 1) {
        link = arg0->link;
        if (link != 0) {
            link->status = 0;
        }
        func_1516972C(arg0);
        return;
    }
    value = arg0->y;
    value <<= 8;
    value += arg0->yFraction;
    value += arg0->velocityY * D_800BE9E4;
    arg0->y = value >> 8;
    value = (u8)value;
    arg0->yFraction = value;
}
typedef struct Game19A8B0Resource {
    u8 pad0[0xA];
    u8 type;
} Game19A8B0Resource;

typedef struct Game19A8B0Command {
    u32 word0;
    u32 word1;
} Game19A8B0Command;

typedef struct Game19A8B0Sprite {
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 padB[2];
    u8 flags;
    u8 unk_E[2];
    s32 unk_10;
} Game19A8B0Sprite;

extern Game19A8B0Resource *D_8008CA4C[];
extern u32 D_800D2C9C;
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern u8 D_800D2DAB;
extern s16 D_800DD1BC;
extern s16 D_800DD1C8;
extern s16 D_800DD1CA;
extern s16 D_800DD1CC;
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void *func_15142FBC(void *, s32, s32, u8 *);
void *func_15095760(void *, Game19A8B0Sprite *);

Game19A8B0Command *func_1516D738(Game19A8B0Command *arg0, Game19A8B0Motion *arg1, s32 arg2) {
    Game19A8B0Sprite sprite;
    Game19A8B0Resource *resources[2];
    s32 sync;
    s32 frame;
    Game19A8B0Resource *resource;
    s32 mode;
    s32 red;
    s32 green;
    s32 blue;
    s32 renderFlags;

    sync = 0;
    D_800D2DAB = 0;
    resource = D_8008CA4C[arg1->pad1A[0]];
    resources[0] = resource;
    frame = arg1->pad1A[1];
    // RULE-EXCEPTION: empty test, compiler-deleted; uopt drops both branches but keeps the shared index
    // load as a register candidate in $v1, which as1 then deletes as dead: the reference colours frame
    // $t0 (0x1516D77C lbu $t0,0x1B($s0)) with $v0 holding the resource and $v1 never appearing, and its
    // frame is 0x98 where the named locals alone give 0x90; without the test the score is 854; any
    // upper bound, and two equality tests on the index, also score 0
    if (arg1->pad1A[0] < 0 || arg1->pad1A[0] > 1) {
    }
    arg0 = (Game19A8B0Command *)func_15142E24((s32)arg0, (s32)resources[0], frame << 8,
        2, 0x100, 0x100, 0, 6, (s32)&sprite, (u8 *)&sync, 3);
    mode = resources[0]->type == 5 ? 2 : 1;
    if (mode != D_800DD1BC) {
        if (sync == 0) {
            { Game19A8B0Command *command = arg0++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
            sync = 1;
        }
        D_800DD1BC = mode;
        if (mode == 1) {
            renderFlags = 0;
            { Game19A8B0Command *command = arg0++; command->word0 = 0xFC30B261; command->word1 = 0x5566FF7F; }
        } else {
            renderFlags = 0x100000;
            { Game19A8B0Command *command = arg0++; command->word0 = 0xFC30B5FF; command->word1 = 0x5FFEFE38; }
        }
    }
    arg0 = func_15142FBC(arg0, renderFlags | D_800D2C9C | 0x2000 | 0xC00, 0x5049DC, (u8 *)&sync);
    sprite.x = arg1->x;
    sprite.y = arg1->y;
    sprite.z = arg1->z;
    sprite.scaleX = arg1->scaleX;
    sprite.scaleY = arg1->scaleY;
    sprite.alpha = arg1->alpha;
    sprite.flags = 0;
    D_800D2DA8 = arg1->pad1A[2];
    D_800D2DA9 = arg1->pad1A[3];
    D_800D2DAA = arg1->pad1A[4];
    red = arg1->pad20[0];
    green = arg1->pad20[1];
    blue = arg1->pad20[2];
    if (red != D_800DD1C8 || green != D_800DD1CA || blue != D_800DD1CC) {
        D_800DD1C8 = red;
        D_800DD1CA = green;
        D_800DD1CC = blue;
        if (sync == 0) {
            { Game19A8B0Command *command = arg0++; command->word0 = _SHIFTL(0xE7, 24, 8); command->word1 = 0; }
        }
        { Game19A8B0Command *command = arg0++; command->word0 = 0xFB000000; command->word1 = _SHIFTL(red, 24, 8) | _SHIFTL(green, 16, 8) | _SHIFTL(blue, 8, 8) | _SHIFTL(0, 0, 8); }
    }
    return func_15095760(arg0, &sprite);
}

typedef struct Game19A8B0Emitter {
    u8 type;
    u8 owner;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D;
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s16 scaleTargetX;
    s16 scaleTargetY;
    s16 angle;
    u16 spread;
    u16 timer;
    u16 flags;
    u8 data[0x25];
    u8 pad49[3];
} Game19A8B0Emitter;

// arg41 is a u8: lbu 0xC7($sp) + slti 4 at 0x1516DB40 and sb 3 to its home at 0x1516DB54; func_1516FE1C stores it as its own li 1 at 0x1516FF30.
void func_1516D99C(s16 arg0, s16 arg1, s16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31, s32 arg32, s32 arg33, s32 arg34, s32 arg35, s32 arg36, s32 arg37, s32 arg38, s32 arg39, s32 arg40, u8 arg41, s32 arg42, s32 arg43, s32 arg44, s32 arg45, s32 arg46, u8 arg47, s32 arg48) {
    s32 var_a0;
    u16 timer;
    Game19A8B0Emitter *temp_v0;

    if (arg44 != 0) {
        var_a0 = 0x66;
    } else {
        var_a0 = 0x11;
    }
    temp_v0 = func_15167A68(var_a0, arg48, 0x4C, 0, (u8) (s32) arg47, 1U);
    if (temp_v0 != 0) {
        temp_v0->x = arg0;
        temp_v0->y = arg1;
        temp_v0->z = arg2;
        temp_v0->scaleX = ((s16 *)&arg27)[1];
        temp_v0->scaleY = ((s16 *)&arg28)[1];
        temp_v0->scaleTargetX = ((s16 *)&arg29)[1];
        temp_v0->scaleTargetY = ((s16 *)&arg30)[1];
        temp_v0->data[0x0] = ((u8 *)&arg3)[3];
        temp_v0->data[0x1] = ((u8 *)&arg4)[3];
        temp_v0->data[0x2] = ((u8 *)&arg5)[3];
        temp_v0->data[0x3] = ((u8 *)&arg6)[3];
        temp_v0->data[0x4] = ((u8 *)&arg7)[3];
        temp_v0->data[0x6] = ((u8 *)&arg9)[3];
        temp_v0->data[0x7] = ((u8 *)&arg10)[3];
        temp_v0->data[0x8] = ((u8 *)&arg11)[3];
        temp_v0->data[0x5] = ((u8 *)&arg8)[3];
        temp_v0->data[0x9] = ((u8 *)&arg12)[3];
        temp_v0->data[0xA] = ((u8 *)&arg13)[3];
        temp_v0->data[0xB] = ((u8 *)&arg14)[3];
        temp_v0->data[0xC] = ((u8 *)&arg15)[3];
        temp_v0->data[0xD] = ((u8 *)&arg16)[3];
        temp_v0->data[0xE] = ((u8 *)&arg17)[3];
        temp_v0->data[0xF] = ((u8 *)&arg18)[3];
        temp_v0->data[0x10] = ((u8 *)&arg19)[3];
        temp_v0->data[0x11] = ((u8 *)&arg20)[3];
        temp_v0->data[0x12] = ((u8 *)&arg21)[3];
        temp_v0->data[0x13] = ((u8 *)&arg22)[3];
        temp_v0->data[0x14] = ((u8 *)&arg23)[3];
        temp_v0->data[0x15] = ((u8 *)&arg24)[3];
        temp_v0->data[0x16] = ((u8 *)&arg25)[3];
        timer = ((u16 *)&arg31)[1];
        temp_v0->data[0x17] = ((u8 *)&arg26)[3];
        temp_v0->timer = timer;
        temp_v0->data[0x18] = timer;
        temp_v0->data[0x19] = ((u8 *)&arg32)[3];
        temp_v0->data[0x1A] = ((u8 *)&arg33)[3];
        temp_v0->data[0x1B] = ((u8 *)&arg34)[3];
        temp_v0->data[0x1C] = ((u8 *)&arg35)[3];
        temp_v0->angle = ((s16 *)&arg36)[1];
        temp_v0->spread = ((u16 *)&arg37)[1];
        temp_v0->flags = ((u16 *)&arg38)[1];
        temp_v0->data[0x1D] = ((u8 *)&arg39)[3];
        temp_v0->data[0x1E] = 0;
        temp_v0->data[0x1F] = ((u8 *)&arg40)[3];
        if ((arg44 != 0) && (arg41 >= 4)) {
            arg41 = 3;
        }
        temp_v0->data[0x20] = arg41;
        temp_v0->data[0x21] = ((u8 *)&arg42)[3];
        temp_v0->data[0x22] = ((u8 *)&arg43)[3];
        temp_v0->data[0x23] = ((u8 *)&arg45)[3];
        temp_v0->data[0x24] = ((u8 *)&arg46)[3];
    }
}

typedef struct Game19A8B0Actor {
    s32 unk_0;
    u8 unk_4[0x10];
    f32 unk_14;
    u8 unk_18[0x24];
    f32 unk_3C;
    u8 unk_40[0x36];
    u16 unk_76;
    u8 unk_78[0x15C];
    f32 (*unk_1D4)[4][4];
    u8 unk_1D8[0x154];
} Game19A8B0Actor;

typedef union Game19A8B0Velocity {
    s32 word;
    u8 bytes[4];
} Game19A8B0Velocity;

extern Game19A8B0Actor D_800CC2D0[];
extern s16 D_800A6E30[][7];
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15170034(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3);

void func_1516DB90(void *arg0) {
    Game19A8B0Emitter *emitter;
    s32 i;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x17C that no instruction touches; without this local the frame is 0x180 not 0x188 (score 474)
    s32 offset;
    s32 velocityY;
    f32 distance;
    Game19A8B0Velocity velocity;
    s32 velocityXHigh;
    s32 velocityXLow;
    s32 velocityZHigh;
    s32 velocityZLow;
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x150 that no instruction touches; without this local the frame keeps 0x188 only by alignment and the homes below shift (score 275)
    f32 headingCos;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x14C that no instruction touches; without this local the frame keeps 0x188 only by alignment and the homes below shift (score 275)
    f32 headingSin;
    f32 sine;
    // RULE-EXCEPTION: reuse, magnitude holds the flag-8 speed scale and the random radius of the 0x19/0x1A offsets in one saved float register; a separate speed local drops a saved float register (frame 0x188 -> 0x180) and scores 1752
    f32 magnitude;
    f32 cosine;
    f32 startX;
    f32 startY;
    f32 startZ;
    f32 endX;
    f32 endY;
    f32 endZ;
    f32 dx;
    f32 dy;
    f32 dz;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha2;
    u8 red1;
    u8 green1;
    u8 blue1;
    u8 red0;
    u8 green0;
    u8 blue0;
    u32 random;
    u8 heading;
    u8 angle;
    u8 chance;
    s32 threshold;
    s32 timer;
    s32 alternate;
    s32 counter;

    emitter = arg0;
    if (emitter->type == 0x11) {
        alternate = 0;
    } else {
        alternate = 1;
    }
    counter = emitter->data[0x1E];
    counter -= D_800BE9E4;
    while (counter < 0) {
        if (emitter->data[0x1D] != 0) {
            counter += emitter->data[0x1D];
        } else {
            counter = 0;
        }
        for (i = 0; i < emitter->data[0x20]; i++) {
            if (emitter->data[0x1F] != 0) {
                chance = func_150ADA20() & 0xFF;
                if (emitter->flags & 4) {
                    // RULE-EXCEPTION: in-place update, the reference stores the raw count to the home before scaling it (0x1516DC98 sw $v0,0x104($sp); 0x1516DCC0 sw $t9,0x104($sp)); one expression scores 2425
                    threshold = emitter->data[0x1F];
                    threshold = emitter->timer * threshold / emitter->data[0x18];
                } else {
                    threshold = emitter->data[0x1F];
                }
            }
            if (emitter->data[0x1F] == 0 || chance < threshold) {
                if (emitter->data[0x1B] == 0xFF) {
                    if (emitter->flags & 0x10) {
                        s16 *shortPosition = (s16 *)((u16)emitter->y | (emitter->x << 16));

                        x = shortPosition[0];
                        y = shortPosition[1] + emitter->z;
                        z = shortPosition[2];
                    } else if (emitter->flags & 0x20) {
                        f32 *floatPosition = (f32 *)((u16)emitter->y | (emitter->x << 16));

                        x = floatPosition[0];
                        y = floatPosition[1] + emitter->z;
                        z = floatPosition[2];
                    } else {
                        x = emitter->x;
                        y = emitter->y;
                        z = emitter->z;
                    }
                } else {
                    if (D_800CC2D0[emitter->data[0x1B]].unk_1D4 == NULL) {
                        continue;
                    }
                    startX = D_800A6E30[emitter->x][0];
                    startY = D_800A6E30[emitter->x][1];
                    startZ = D_800A6E30[emitter->x][2];
                    endX = D_800A6E30[emitter->x][3];
                    endY = D_800A6E30[emitter->x][4];
                    endZ = D_800A6E30[emitter->x][5];
                    if (D_800A6E30[emitter->x][6] != 0) {
                        endZ += func_150ADA20() & D_800A6E30[emitter->x][6];
                    }
                    func_150A7960(D_800CC2D0[emitter->data[0x1B]].unk_1D4[emitter->data[0x23]], startX, startY, startZ, &startX, &startY, &startZ);
                    func_150A7960(D_800CC2D0[emitter->data[0x1B]].unk_1D4[emitter->data[0x23]], endX, endY, endZ, &endX, &endY, &endZ);
                    dx = (endX - startX) * 8.0f;
                    dy = (endY - startY) * 8.0f;
                    dz = (endZ - startZ) * 8.0f;
                    velocityY = dy;
                    heading = 0x40 - D_800CC2D0[emitter->data[0x1B]].unk_76;
                    headingCos = func_15048A40(heading);
                    dx -= D_800CC2D0[emitter->data[0x1B]].unk_3C * headingCos * 64.0f;
                    headingSin = func_150489B0(heading);
                    dz -= D_800CC2D0[emitter->data[0x1B]].unk_3C * headingSin * 64.0f;
                    velocity.word = dx;
                    velocityXHigh = velocity.bytes[2];
                    velocityXLow = velocity.bytes[3];
                    velocity.word = dz;
                    velocityZHigh = velocity.bytes[2];
                    velocityZLow = velocity.bytes[3];
                    x = startX;
                    y = startY;
                    z = startZ;
                }
                if (emitter->flags & 8) {
                    func_15170034(emitter->flags, &dx, &dy, &dz);
                    magnitude = emitter->data[0x21] * 16;
                    distance = emitter->data[0x22];
                    // RULE-EXCEPTION: operand order, distance is multiplied first here but second for x/z (0x1516E1B0 mul.s $f10,$f22,$f18; 0x1516E1F4 mul.s $f18,$f0,$f22); dy * distance scores 20
                    y = y + distance * dy;
                    // RULE-EXCEPTION: operand order, dy = magnitude * dy against dx *= magnitude below; dy *= magnitude scores 1225 (0x1516E18C lui $at,0x4F80 moves), magnitude * dx below scores 30 (0x1516E214 mul.s $f0,$f0,$f20)
                    dy = magnitude * dy;
                    velocityY = dy;
                    func_150ADA20();
                    x = x + dx * distance;
                    z = z + dz * distance;
                    dx *= magnitude;
                    dz *= magnitude;
                    velocity.word = dx;
                    velocityXHigh = velocity.bytes[2];
                    velocityXLow = velocity.bytes[3];
                    velocity.word = dz;
                    velocityZHigh = velocity.bytes[2];
                    velocityZLow = velocity.bytes[3];
                }
                if (emitter->data[0x19] != 0) {
                    angle = func_150ADA20();
                    cosine = func_15048A40(angle);
                    sine = func_150489B0(angle);
                    magnitude = (u32)(emitter->data[0x19] * (func_150ADA20() & 0xFFFF)) * (1.0f / 65536.0f);
                    x = x + magnitude * cosine;
                    z = z + magnitude * sine;
                }
                if (emitter->data[0x1A] != 0) {
                    angle = func_150ADA20() & 0xFF;
                    cosine = func_15048A40(angle);
                    magnitude = (u32)(emitter->data[0x1A] * (func_150ADA20() & 0xFFFF)) * (1.0f / 65536.0f);
                    offset = magnitude * cosine;
                    y += offset;
                }
                scaleX = emitter->scaleX;
                scaleY = emitter->scaleY;
                if (emitter->scaleTargetX != 0) {
                    random = func_150ADA20() % emitter->scaleTargetX;
                } else {
                    random = 0;
                }
                if (emitter->flags & 1) {
                    scaleX += random;
                    scaleY += random;
                } else {
                    scaleX += random;
                    if (emitter->scaleTargetY != 0) {
                        scaleY += func_150ADA20() % emitter->scaleTargetY;
                    }
                }
                if (!(emitter->flags & 8) && !(emitter->flags & 0x80)) {
                    velocityY = emitter->angle;
                    if (emitter->spread != 0) {
                        velocityY += func_150ADA20() % emitter->spread;
                    }
                    velocityXHigh = emitter->data[0xA];
                    if (emitter->data[0x14] != 0) {
                        velocityXHigh += func_150ADA20() % emitter->data[0x14];
                        if (velocityXHigh >= 0x100) {
                            velocityXHigh = 0xFF;
                        }
                    }
                    velocityXLow = emitter->data[0xB];
                    if (emitter->data[0x15] != 0) {
                        velocityXLow += func_150ADA20() % emitter->data[0x15];
                        if (velocityXLow >= 0x100) {
                            velocityXLow = 0xFF;
                        }
                    }
                    velocityZHigh = emitter->data[0xC];
                    if (emitter->data[0x16] != 0) {
                        velocityZHigh += func_150ADA20() % emitter->data[0x16];
                        if (velocityZHigh >= 0x100) {
                            velocityZHigh = 0xFF;
                        }
                    }
                    velocityZLow = emitter->data[0xD];
                    if (emitter->data[0x17] != 0) {
                        velocityZLow += func_150ADA20() % emitter->data[0x17];
                        if (velocityZLow >= 0x100) {
                            velocityZLow = 0xFF;
                        }
                    }
                }
                // RULE-EXCEPTION: once-used copies, the reference preloads the ten colour bytes into v0,v1,t0-t5,ra,s1 before the argument stores (0x1516E5C8-0x1516E5EC lbu); passing the fields directly scores 28753
                red2 = emitter->data[0xE];
                green2 = emitter->data[0xF];
                blue2 = emitter->data[0x10];
                alpha2 = emitter->data[0x11];
                red1 = emitter->data[6];
                green1 = emitter->data[7];
                blue1 = emitter->data[8];
                red0 = emitter->data[2];
                green0 = emitter->data[3];
                blue0 = emitter->data[4];
                func_1516D4E8(x, y, z, emitter->data[0], emitter->data[1], red0, green0, blue0,
                    emitter->data[5], red1, green1, blue1, emitter->data[9],
                    velocityXHigh, velocityXLow, velocityZHigh, velocityZLow, red2, green2,
                    blue2, alpha2, emitter->data[0x12], emitter->data[0x13], scaleX, scaleY,
                    emitter->data[0x1C], velocityY, alternate, emitter->data[0x24], emitter->unk_C, emitter->owner);
            }
        }
    }
    emitter->data[0x1E] = counter;
    timer = emitter->timer;
    if (timer != 0xFFFF) {
        timer -= D_800BE9E4;
        if (timer > 0) {
            emitter->timer = timer;
            return;
        }
        func_1516972C(emitter);
    }
}
void func_1516E778(u32 arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    func_1516D99C((s16)(arg0 >> 16), (s16)(arg0 & 0xFFFF), 0, (u8) arg2,
        0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0,
        8, 8, 1, 0, 0, 0, 0, 0x155, 0x155, 0x155, 0x155, arg1,
        0x1E, 0, 0xFF, 0x28, 0x168, 0x18, 0x21, 4, 0, 1,
        0, 0, 0, 0, 0, arg3, arg4);
}
extern u8 D_800A6E00[];
extern u8 D_800A6E0C[];

s32 func_1516E8CC(Game19A8B0Motion *arg0) {
    s32 value;
    s32 progress;
    s32 index;
    u8 *threshold;
    u8 *color;
    void *cursor;
    f32 amount;
    f32 remaining;

    cursor = arg0;
    value = arg0->alpha;
    if (arg0->active != 0) {
        if (value != 0xFF) {
            value += D_800BE9E4 << 5;
            if (value >= 0x100) {
                value = 0xFF;
            }
            arg0->alpha = value;
        }
    } else if (value != 0) {
        value -= D_800BE9E4 * 0x10;
        if (value < 0) {
            value = 0;
        }
        arg0->alpha = value;
    }
    if (arg0->active == 0 && value == 0) {
        return 1;
    }
    value = arg0->scaleX;
    value += D_800BE9E4 * 0xA;
    arg0->scaleY = value;
    arg0->scaleX = value;
    progress = arg0->active;
    if (arg0->active == 0) {
        progress = arg0->active + (arg0->alpha >> 5);
    } else {
        progress += 8;
    }
    index = (u8)arg0->velocityXHigh;
    if (index < (u8)arg0->velocityXHigh + 8) {
        threshold = D_800A6E00 + index;
        do {
            if (progress >= *threshold) {
                amount = (f32)(progress - *threshold) / (f32)(threshold[-1] - *threshold);
                cursor = D_800A6E0C + index * 3;
                color = cursor;
                remaining = 1.0f - amount;
                arg0->pad1A[2] = (u32)((f32)(u32)color[0] * remaining + (f32)(u32)color[-3] * amount);
                arg0->pad1A[3] = (u32)((f32)(u32)color[1] * remaining + (f32)(u32)color[-2] * amount);
                arg0->pad1A[4] = (u32)((f32)(u32)color[2] * remaining + (f32)(u32)color[-1] * amount);
                break;
            }
            index++;
            threshold++;
        } while (index < (u8)((Game19A8B0Motion *)cursor)->velocityXHigh + 8);
    }
    return 0;
}

void func_1516ECA4(void) {
}

extern s32 D_800BE9E4;



s32 func_1516ECAC(Game19A8B0Motion *arg0) {
    s32 size;
    s32 product;
    s32 var_v1;

    var_v1 = arg0->alpha;
    if (arg0->active != 0) {
        if (var_v1 != 0xFF) {
            var_v1 += D_800BE9E4 << 7;
            if ((s32) var_v1 >= 0x100) {
                var_v1 = 0xFF;
            }
            arg0->alpha = var_v1;
        }
    } else if (var_v1 != 0) {
        var_v1 -= D_800BE9E4 * (u8)arg0->velocityXHigh;
        if ((s32) var_v1 < 0) {
            var_v1 = 0;
        }
        arg0->alpha = var_v1;
    }
    if ((arg0->active == 0) && (var_v1 == 0)) {
        return 1;
    }
    size = (arg0->sizeHigh << 8) | arg0->sizeLow;
    product = size * var_v1;
    arg0->scaleY = product >> 7;
    arg0->scaleX = product >> 7;
    return 0;
}
extern u8 D_800CC2D4[];

void func_1516ED68(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    s32 state;

    state = *(u8 *)((u32)D_800CC2D4 + (u32)arg0 * 0x32CU);
    if (state != 0x3A) {
        return;
    }
    func_1516D99C(5, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 8,
        0, 0, 0, 0, 0, 0, 0, 0x124, 0x124, 0, 0, arg1,
        0, 0, arg0, 0xC, 0, 0, 0x81, 2, 0, 1,
        0, 0, 0, 5, 0, arg2, arg3);
}
void func_1516EED4(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    if (arg0 < 4 && D_800DD2A0[arg0] >= arg1) {
        D_800DD2A0[arg0] = 0;
        func_1516D99C(0, 0, 0, 4, 0, 0xFF, 0xFF, 0xFF,
            0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0x200, 0x200, 0, 0, 0x1E,
            0, 0, arg0, 0x14, 0, 0, 0x81, 8, 0, 1,
            0, 0, 0, 0xC, 0, arg2, arg3);
    }
}
typedef struct Game19A8B0Table {
    u8 value[11];
} Game19A8B0Table;

extern Game19A8B0Table D_8008CBC4;
extern Game19A8B0Table D_8008CBD0;
extern Game19A8B0Table D_8008CBDC;
extern Game19A8B0Table D_8008CBE8;
void func_1516F94C(s32, s32);

s32 func_1516F024(Game19A8B0Motion *arg0) {
    s32 unused[2];
    s32 alpha;
    s32 limit;
    s32 mode;
    Game19A8B0Table damping;
    Game19A8B0Table growth;
    Game19A8B0Table maximum;
    Game19A8B0Table fade;
    s32 size;

    damping = D_8008CBC4;
    growth = D_8008CBD0;
    maximum = D_8008CBDC;
    fade = D_8008CBE8;
    mode = arg0->sizeHigh;
    alpha = arg0->alpha;
    if (arg0->active != 0) {
        limit = maximum.value[mode];
        if (alpha != limit) {
            alpha += D_800BE9E4 * 0x10;
            if (limit < alpha) {
                alpha = limit;
            }
            arg0->alpha = alpha;
        }
    } else if (alpha != 0) {
        alpha -= D_800BE9E4 * fade.value[mode];
        if (alpha < 0) {
            alpha = 0;
        }
        arg0->alpha = alpha;
    }
    if (arg0->active == 0 && alpha == 0) {
        return 1;
    }
    func_1516F864(arg0);
    size = arg0->scaleX;
    size += D_800BE9E4 * growth.value[mode];
    arg0->scaleY = size;
    arg0->scaleX = size;
    if (mode == 3) {
        arg0->velocityY = 0x64;
    }
    func_1516F94C((s32)arg0, damping.value[mode]);
    return 0;
}

void func_1516F1C0(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    func_1516D99C(2, 0, 0, 0x2D, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        0xA, 0xA, arg0, 0x3C, 0, 0, 0x81, 4, 0, 1,
        0, 0, 0, 4, 2, arg2, arg3);
}
void func_1516F2F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    func_1516D99C(3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 2,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, arg1,
        4, 4, (u8) arg0, 0x10, 0, 0, 0x81, 4, 0, 1,
        0, 0, 0, 1, 0, arg4, arg5);
    func_1516D99C(3, 0, 0, 0x2B, 0, 0xFF, 0xFF, 0xFF,
        0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 3,
        0, 0, 0, 0, 0, 0, 0, 0x50, 0x50, 0, 0, 7,
        4, 4, (u8) arg0, arg2, 0, 0, 0x81, 5, 0, 1,
        0, 0, 0, 1, arg3, arg4, arg5);
}
extern u8 D_1000EBC4;

void func_1516F548(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7, s32 arg8, u8 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, u8 arg15, s32 arg16) {
    func_1516D99C(arg0, arg1, arg2, 0xD, 0, 0x67, 0x17, 0xD,
        0, 0, 0x12, 0, 2, arg4, 0, arg6, 0, 0, 0, arg10,
        0, 0, 0, 0, 0, 0, 0, (s16)((arg7 << 12) / 4096), (s16)((arg7 << 12) / 4096),
        (s16)((arg8 << 12) / 4096), (s16)((arg8 << 12) / 4096), (u16)arg3, arg9,
        0x14, 0xFF, 0x10, (s16)arg5, 0xC8, 1, 0, 0, 1,
        0, 0, 0, 0, 0, arg15, arg16);
    func_1516D99C(arg0, arg1, arg2,
        0xD, 0, 0x67, 0x17, 0xD, 0, 0, 0x12, 0, 2,
        arg4, 0, arg6, 0, 0, 0, arg11, 0, 0, 0, 0, 0, 0, 0,
        (s16)((arg7 << 12) / 4096), (s16)((arg7 << 12) / 4096), (s16)((arg8 << 12) / 4096), (s16)((arg8 << 12) / 4096),
        (u16)arg3, arg9, 0x14, 0xFF, 0x10, (s16)arg5,
        0xC8, 1, 6, 0, 1, 0, 0, 0, 0, 0, arg15, arg16);
    func_1000FA64(7, arg0, arg1, arg2,
        0x36B0, 0x3E8, 0x64, &D_1000EBC4, arg3, 0, 0, 0);
}

extern s32 D_800BE9E4;



void func_1516F864(Game19A8B0Motion *arg0) {
    s32 x;
    s32 velocity;
    s32 z;

    x = arg0->x;
    x <<= 8;
    x += arg0->xFraction;
    velocity = arg0->velocityXHigh;
    velocity <<= 8;
    velocity += arg0->velocityXLow;
    x += velocity * D_800BE9E4;
    arg0->x = x >> 8;
    x = (u8)x;
    arg0->xFraction = x;
    z = arg0->z;
    z <<= 8;
    z += arg0->zFraction;
    velocity = arg0->velocityZHigh;
    velocity <<= 8;
    velocity += arg0->velocityZLow;
    z += velocity * D_800BE9E4;
    arg0->z = z >> 8;
    z = (u8)z;
    arg0->zFraction = z;
}

void func_1516F8EC(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0x26);
    temp_v0 <<= 8;
    temp_v0 += *(u8 *)((u8 *)arg0 + 0x27);
    temp_v0 *= arg1;
    temp_v0 >>= 8;
    *(s8 *)((u8 *)arg0 + 0x26) = (s8)(temp_v0 >> 8);
    temp_v0 = (u8)temp_v0;
    *(u8 *)((u8 *)arg0 + 0x27) = temp_v0;
}
void func_1516F91C(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0x28);
    temp_v0 <<= 8;
    temp_v0 += *(u8 *)((u8 *)arg0 + 0x29);
    temp_v0 *= arg1;
    temp_v0 >>= 8;
    *(s8 *)((u8 *)arg0 + 0x28) = (s8)(temp_v0 >> 8);
    temp_v0 = (u8)temp_v0;
    *(u8 *)((u8 *)arg0 + 0x29) = temp_v0;
}
void func_1516F94C(s32 arg0, s32 arg1) {
    func_1516F8EC((void *)arg0, arg1);
    func_1516F91C((void *)arg0, arg1);
}
void func_1516F984(s32 arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_v0;

    func_1516F94C(arg0, arg1);
    temp_t6 = arg1;
    temp_v0 = *(s16 *)((u8 *)arg0 + 0x18);
    temp_v0 = (temp_v0 * temp_t6) >> 8;
    *(s16 *)((u8 *)arg0 + 0x18) = (s16)temp_v0;
}
s32 func_1516F9C4(Game19A8B0Motion *arg0) {
    s32 alpha;
    s32 scale;

    alpha = arg0->alpha;
    if (arg0->active != 0) {
        if (alpha != 0xFF) {
            alpha += D_800BE9E4 * 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            arg0->alpha = alpha;
        }
    } else {
        if (alpha != 0) {
            alpha -= D_800BE9E4 * 8;
            if (alpha < 0) {
                alpha = 0;
            }
            arg0->alpha = alpha;
        }
        scale = alpha << 9;
        arg0->scaleY = scale >> 8;
        arg0->scaleX = scale >> 8;
    }
    if (arg0->active == 0 && alpha == 0) {
        return 1;
    }
    func_1516F864(arg0);
    func_1516F984((s32)arg0, 0xF0);
    return 0;
}
void func_1516FA88(s16 arg0, s16 arg1, s16 arg2, s32 arg3, u8 arg4, s32 arg5) {
    func_1516D99C(arg0, arg1, arg2, 0x1B, 0, 0xFF, 0xFF, 0xFF,
        0, 0xFF, 0xFF, 0xFF, 3, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0x400, 0x400, 0, 0, 2,
        0, 0, 0xFF, 0xF, 0, 0, 9, 0, 0xFF, 0xA, 0x5A,
        5, arg3, 0, 0, arg4, arg5);
}
typedef struct Game19A8B0Color {
    u8 pad0[0x14];
    s16 scaleX;
    s16 scaleY;
    u8 pad18[4];
    u8 red, green, blue, alpha;
    u8 pad20[4];
    u8 active;
    u8 pad25;
    u8 fromRed, fromGreen, fromBlue;
    u8 toRed, toGreen, toBlue;
    u8 phase;
    s8 scaleXStep, scaleYStep;
    u8 fadeShift;
} Game19A8B0Color;

s32 func_1516FBCC(Game19A8B0Color *arg0) {
    s32 value;
    s16 scale;
    s32 color;
    s32 target;

    value = arg0->alpha;
    if (arg0->active != 0) {
        if (value != 0xFF) {
            value += D_800BE9E4 * 0x10;
            if (value >= 0x100) {
                value = 0xFF;
            }
            arg0->alpha = value;
        }
    } else if (value != 0) {
        value -= D_800BE9E4 << arg0->fadeShift;
        if (value < 0) {
            value = 0;
        }
        arg0->alpha = value;
    }
    if (arg0->active == 0 && value == 0) {
        return 1;
    }
    value = arg0->scaleXStep;
    value *= D_800BE9E4;
    arg0->scaleX += value;
    value = arg0->scaleYStep;
    value *= D_800BE9E4;
    scale = arg0->scaleX;
    arg0->scaleY += value;
    if (scale <= 0 || scale <= 0) {
        arg0->scaleY = 0;
        arg0->scaleX = arg0->scaleY;
        return 1;
    }
    value = arg0->phase;
    value += D_800BE9E4;
    if (value >= 0x80) {
        value = 0x7F;
    }
    color = arg0->fromRed;
    arg0->phase = value;
    value *= 2;
    target = arg0->toRed;
    arg0->red = (((target - color) * value) >> 8) + color;
    color = arg0->fromGreen;
    target = arg0->toGreen;
    arg0->green = (((target - color) * value) >> 8) + color;
    color = arg0->fromBlue;
    target = arg0->toBlue;
    arg0->blue = (((target - color) * value) >> 8) + color;
    return 0;
}
s32 func_1516FD50(Game19A8B0Motion *arg0) {
    s32 alpha;
    s32 scale;

    alpha = arg0->alpha;
    if (arg0->active != 0) {
        if (alpha != 0xFF) {
            alpha += D_800BE9E4 * 0x10;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            arg0->alpha = alpha;
        }
    } else {
        if (alpha != 0) {
            alpha -= D_800BE9E4 * 8;
            if (alpha < 0) {
                alpha = 0;
            }
            arg0->alpha = alpha;
        }
        scale = alpha << 9;
        arg0->scaleY = scale >> 8;
        arg0->scaleX = scale >> 8;
    }
    if (arg0->active == 0 && alpha == 0) {
        return 1;
    }
    func_1516F864(arg0);
    arg0->velocityY += (s8)arg0->sizeHigh;
    return 0;
}

void func_1516FE1C(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    s32 kind;
    s16 upper;
    s16 lower;
    Game19A8B0Actor *actor;
    s32 mode;
    s32 index;
    s32 flags;

    actor = &D_800CC2D0[arg0];
    flags = 0;
    index = 0;
    if (actor->unk_0 == 1) {
        upper = 4;
        lower = 0;
        kind = 0x19;
        mode = 1;
    } else {
        upper = (s32)&actor->unk_14 >> 16;
        lower = (s32)&actor->unk_14 & 0xFFFF;
        // RULE-EXCEPTION: reuse, the value stays in $a0 (li a0,255 at 0x1516FEC8, andi s4,a0,0xff at 0x1516FED4); a separate local scores 1039
        arg0 = 0xFF;
        mode = 0x21;
        // RULE-EXCEPTION: uninitialised read, kind is never stored on this path (lw s2,0xFC(sp) at 0x1516FED0); initialising it scores 272
    }
    do {
        if (index == 1) {
            kind = 0x1B;
            flags = 8;
        }
        func_1516D99C(upper, lower, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, flags, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0xAA, 0xAA, 0xAA, 0xAA, arg1 & 0xFFFF, 0x1E, 0,
            arg0 & 0xFF, 0x1E, 0x168, 0x18, mode & 0xFFFF, 4,
            0, 1, 0, 0, 0, kind, 0, arg2, arg3);
        index++;
    } while (index != 2);
}

void func_15170034(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 mask;
    f32 other;
    f32 sine;
    f32 cosine;
    s32 angle;

    mask = (arg0 & 0x40) ? 0x3F : 0x7F;
    angle = func_150ADA20() & mask;
    *arg2 = func_150489B0(angle);
    cosine = func_15048A40(angle);
    angle = func_150ADA20() & 0xFF;
    sine = func_150489B0(angle);
    other = func_15048A40(angle);
    *arg1 = cosine * other;
    *arg3 = cosine * sine;
}
typedef struct Game19A8B0Vec3 {
    f32 x, y, z;
} Game19A8B0Vec3;

typedef struct Game19A8B0Float3 {
    f32 value[3];
} Game19A8B0Float3;

typedef struct Game19A8B0Color3 {
    u8 value[3][3];
} Game19A8B0Color3;

extern Game19A8B0Float3 D_8008CBF4;
extern Game19A8B0Float3 D_8008CC00;
extern Game19A8B0Color3 D_8008CC0C;

void func_151700D8(Game19A8B0Vec3 *arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, u8 arg8, s32 arg9) {
    s32 i;
    s32 j;
    s32 k;
    Game19A8B0Vec3 *vertex;
    s32 mx;
    s32 my;
    s32 mz;
    s32 baseLife;
    s32 lifeRange;
    s32 sizeBase;
    s32 life;
    s32 size;
    f32 t;
    f32 x;
    u8 mxHi;
    u8 mxLo;
    u8 mzHi;
    u8 mzLo;
    s32 sizeRange;
    f32 step;
    f32 y;
    f32 z;
    u32 rnd;
    u32 rnd0;
    s32 count;
    Game19A8B0Float3 base = D_8008CBF4; // The ROM copies this table too (0x15170130-0x1517015C) and never reads it.
    Game19A8B0Float3 range = D_8008CC00;
    Game19A8B0Color3 colors = D_8008CC0C;

    baseLife = 731.0f * arg4;
    lifeRange = 836.0f * arg4;
    sizeBase = 143.0f * arg4;
    sizeRange = range.value[arg5] * arg4;
    vertex = arg0;
    for (i = 0; i < 4; i++, vertex++) {
        if (i != 3) {
            j = i + 1;
        } else {
            j = 0;
        }
        if (i == 0 || i == 2) {
            count = arg6;
        } else {
            count = arg7;
        }
        mx = (((vertex->x + arg0[j].x) * 0.5f) - arg1) * 2.0f;
        // RULE-EXCEPTION: compiler-deleted store: my is never read, and its value is a guess (a plain read of vertex->y
        // gives the same bytes). It loads vertex->y before vertex->z: without it 0x15170328 lwc1 $f12,0x4($s5) loads
        // $f14 instead, and y and z swap $f12 and $f14 (score 30).
        my = (vertex->y + arg0[j].y) * 0.5f;
        mz = (((vertex->z + arg0[j].z) * 0.5f) - arg2) * 2.0f;
        mxHi = (mx >> 8) & 0xFF;
        mxLo = mx & 0xFF;
        mzHi = (mz >> 8) & 0xFF;
        mzLo = mz & 0xFF;
        for (k = 0; k < count; k++) {
            step = 1.0f / (f32)(count - 1);
            t = k * step;
            x = vertex->x + (arg0[j].x - vertex->x) * t;
            y = vertex->y + (arg0[j].y - vertex->y) * t;
            z = vertex->z + (arg0[j].z - vertex->z) * t;
            // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
            // here, so its wording and position are a guess; the opposite test, or a deleted store guarded by either,
            // gives the same bytes. Without it 0x15170130 addiu $v0,$sp,0x120 writes $v1, i
            // stays in $v0 instead of $a1, and the reload and save of i at 0x15170334 and 0x15170348 disappear
            // (score 6867).
            if (i) {
            }
            rnd0 = func_150ADA20();
            size = (rnd0 & 0x1F) + 0xF;
            rnd = func_150ADA20();
            life = rnd % lifeRange + baseLife;
            rnd0 = func_150ADA20();
            func_1516D4E8((s16)x, (s16)y, (s16)z, 0xD, 0, colors.value[arg5][0], colors.value[arg5][1],
                colors.value[arg5][2], 0, 0, 0, 0,
                2, mxHi, mxLo, mzHi, mzLo, 0, 0, arg3, 0, 0, 0, (s16)life, (s16)life, size,
                rnd0 % sizeRange + sizeBase, 0, 0, arg8, arg9);
        }
    }
}
extern u16 D_800CC34A;

void func_15170500(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, s32 arg6) {
    f32 x;
    f32 y;
    f32 z;
    u8 angle;
    f32 factor;
    f32 cosine;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 random;

    if (arg4 == 0) {
        arg3 = D_800CC34A;
    }
    random = func_151EF610() % 50;
    angle = arg3;
    x = func_150489B0(angle);
    cosine = func_15048A40(angle);
    z = -cosine;
    y = 0.0f;
    factor = func_150489B0((u8)random);
    x *= factor;
    z *= factor;
    y += y;
    x += x;
    z += z;
    if (arg4 != 0) {
        vx = (s32) (x * 256.0f);
        vz = (s32) (z * 256.0f);
        vy = (s32) (y * 256.0f);
        func_1516D4E8((s16) arg0, (s16) arg1, (s16) arg2, 0x2A, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 6, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 1, 0x200, 0x166, 0xFF, vy - 0x32, 0, 0, (u8) (s32) arg5, arg6);
        return;
    }
    vx = (s32) (x * 256.0f);
    vz = (s32) (z * 256.0f);
    vy = (s32) (y * 256.0f);
    func_1516D99C((s16) arg0, (s16) arg1, (s16) arg2, 0x2A, 0, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 6, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x200, 0x166, 0, 0, 0x14, 0, 0, 0xFF, 0xFF, vy - 0x32, 0xC8, 9, 1, 0, 1, 0x32, 0x14, 0, 0, 0, (u8) (s32) arg5, arg6);
}


s32 func_151707E0(Game19A8B0Motion *arg0) {
    s32 unused;
    s32 func_151EF610(void);
    s32 value;
    s32 x;
    s32 z;

    value = arg0->alpha;
    if (arg0->active != 0) {
        if (value == 0) {
            arg0->active = (func_150ADA20() % 25U) + 0xC8;
        }
        if (value != 0xFE) {
            value += (u32)D_800BE9E4 << 6;
            if (value >= 0xFF) {
                value = 0xFE;
            }
            arg0->alpha = value;
        }
    } else if (value != 0) {
        value -= (u32)D_800BE9E4 * 0x10;
        if (value < 0) {
            value = 0;
        }
        arg0->alpha = value;
    }
    if (arg0->active == 0 && value == 0) {
        return 1;
    }
    func_1516F864(arg0);
    if (arg0->pad2E[1] != 0) {
        func_1516F8EC(arg0, (func_151EF610() % 32) + 0xE6);
        func_1516F91C(arg0, (func_151EF610() % 32) + 0xE6);
    } else {
        x = arg0->velocityXHigh;
        x *= 256;
        x += arg0->velocityXLow;
        z = arg0->velocityXHigh;
        z *= 256;
        z += arg0->velocityXLow;
        if (x * x + z * z >= 0x7D1) {
            func_1516F8EC(arg0, (func_151EF610() % 32) + 0xDC);
            func_1516F91C(arg0, (func_151EF610() % 32) + 0xDC);
        }
    }
    arg0->velocityY = 0;
    return 0;
}


void func_151709B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, u8 arg5, s32 arg6) {
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    s16 sx = arg0;
    s16 sy = arg1;
    s16 sz = arg2;

    for (i = 0; i < arg3; i++) {
        func_15170034(0x40, &x, &y, &z);
        x *= arg4;
        y *= 2.0f * arg4;
        z *= arg4;
        vx = (s32)x;
        vz = (s32)z;
        vy = (s32)y;
        func_1516D4E8(sx, sy, sz, 0x2F, 0, 0xFF, 0xFF, 0xFF, 0, 0xFF, 0, 0, 7, vx >> 8, vx & 0xFF, vz >> 8, vz & 0xFF, 0, 0, 0, 0, 0, 0, 0x200, 0x200, 0x28, vy, 0, 0, arg5, arg6);
    }
}

/*
 * This unit's complete .data section, 0x8008CB70-0x8008CC15 plus end-of-object padding to 0x8008CC20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * The two display lists are the start and end lists of this unit's entries in game_1944C0's table.
 * The byte tables and vectors after the callback table are copied whole into the frames of
 * func_1516F024 and func_151700D8, the code IDO emits for local initializers.
 */
extern Gfx D_800873D0[];
extern Gfx D_80087408[];

Gfx D_8008CB70[] = {
    gsSPDisplayList(D_800873D0),
    gsDPSetCombineLERP(PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0,
                       PRIMITIVE, ENVIRONMENT, TEXEL0, ENVIRONMENT, PRIMITIVE, 0, TEXEL0, 0),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsSPEndDisplayList(),
};

Gfx D_8008CB90[] = {
    gsSPDisplayList(D_80087408),
    gsSPEndDisplayList(),
};
s32 (*D_8008CBA0[])(Game19A8B0Motion *) = {
    func_1516E8CC,
    func_1516ECAC,
    func_1516F024,
    func_1516F9C4,
    (s32 (*)(Game19A8B0Motion *))func_1516FBCC,
    func_1516FD50,
    func_151707E0,
    (s32 (*)(Game19A8B0Motion *))func_1516A648,
    (s32 (*)(Game19A8B0Motion *))func_150BF0F4,
};
Game19A8B0Table D_8008CBC4 = { { 250, 250, 235, 235, 250, 250, 220, 210, 210, 220, 210 } };
Game19A8B0Table D_8008CBD0 = { { 16, 7, 7, 7, 20, 8, 40, 40, 40, 20, 20 } };
Game19A8B0Table D_8008CBDC = { { 255, 255, 255, 255, 190, 170, 120, 200, 60, 120, 200 } };
Game19A8B0Table D_8008CBE8 = { { 8, 2, 10, 1, 8, 10, 255, 10, 2, 255, 10 } };
Game19A8B0Float3 D_8008CBF4 = { { 143.0f, 30.0f, 30.0f } };
Game19A8B0Float3 D_8008CC00 = { { 571.0f, 130.0f, 130.0f } };
Game19A8B0Color3 D_8008CC0C = { { { 134, 106, 60 }, { 200, 190, 180 }, { 255, 210, 128 } } };

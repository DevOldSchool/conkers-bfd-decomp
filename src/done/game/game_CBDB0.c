#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_CBDB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct GameCBDB0Object {
    f32 field0;
    f32 field4;
    f32 x;
    u8 padC[4];
    s16 field10, field12, field14;
    u8 pad16[0x22];
    s32 field38;
    s32 field3C;
    u8 pad40[0xF];
    u8 flags4F;
    u8 pad50[0xA];
    s16 field5A, field5C, field5E;
    f32 field60, field64, field68;
    u8 pad6C[2];
    u8 field6E;
    u8 flags6F;
    u8 pad70[2];
    u8 field72;
    u8 flags73;
    u8 pad74[4];
    s32 field78;
    s32 values[3];
    s16 field88;
    u8 field8A;
    u8 pad8B[7];
    u8 field92;
} GameCBDB0Object;

typedef struct GameCBDB0Actor {
    s32 id;
    u8 pad4[0x328];
} GameCBDB0Actor;

typedef struct GameCBDB0Query {
    s32 args[5];
} GameCBDB0Query;

typedef struct GameCBDB0Preset {
    s32 field0;
    s32 field4;
    s32 field8;
} GameCBDB0Preset;

s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086D48(s32);
void func_15173C90(s32, s32, s32);
void func_150E4928(GameCBDB0Object *);
extern GameCBDB0Preset D_80088C90[];

s32 func_1509E900(s32 arg0, s32 arg1, GameCBDB0Query *arg2) {
    GameCBDB0Object *object;
    f32 x;
    f32 y;
    f32 z;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x2c that no instruction touches; without this local the frame is 0x38 not 0x40 (score 81); an s32 *args alias of arg2->args also scores 0
    f32 *scaled;

    object = func_151149AC(arg0);
    if (object == NULL) {
        return 0;
    }
    switch (arg1) {
    case 0:
        object->field6E = 0;
        if (object->field38 != 0) {
            object->flags6F |= 0xF;
        }
        return 1;
    case 1:
        object->field6E = 1;
        return 1;
    case 2:
        if (arg2->args[2] != 0x7FFFFFFF) {
            object->field10 = arg2->args[2];
        }
        if (arg2->args[3] != 0x7FFFFFFF) {
            object->field12 = arg2->args[3];
        }
        if (arg2->args[4] != 0x7FFFFFFF) {
            object->field14 = arg2->args[4];
        }
        return 1;
    case 12: {
        s32 index;

        index = func_15086D48(arg2->args[2]);
        if (index != -1) {
            func_15086CBC(index, &x, &y, &z);
            object->field10 = x;
            object->field12 = arg2->args[3] + (s16)y;
            object->field14 = z;
        }
        return 1;
    }
    case 3:
        scaled = (f32 *)object->values;
        if (arg2->args[2] != 2013265920.0f) {
            scaled[0] = arg2->args[2] / 65536.0f;
        }
        if (arg2->args[3] != 2013265920.0f) {
            scaled[1] = arg2->args[3] / 65536.0f;
        }
        if (arg2->args[4] != 2013265920.0f) {
            scaled[2] = arg2->args[4] / 65536.0f;
        }
        return 1;
    case 4:
        if (arg2->args[2] != 0x7FFFFFFF) {
            object->values[0] = arg2->args[2];
        }
        if (arg2->args[3] != 0x7FFFFFFF) {
            object->values[1] = arg2->args[3];
        }
        if (arg2->args[4] != 0x7FFFFFFF) {
            object->values[2] = arg2->args[4];
        }
        return 1;
    case 5:
        object->field3C = arg2->args[2];
        return 1;
    case 6:
        object->flags73 &= ~3;
        object->flags73 |= arg2->args[2] & 3;
        return 1;
    case 7:
        if (arg2->args[2] != 0) {
            object->flags73 |= 4;
        } else {
            object->flags73 &= ~4;
        }
        return 1;
    case 8:
        object->field3C &= 0xFFFF;
        object->field3C |= arg2->args[2] << 16;
        object->values[0] = arg2->args[3];
        return 1;
    case 9:
        func_150E4928(object);
        break;
    case 10:
        object->field38 = D_80088C90[arg2->args[2]].field0;
        object->field78 = D_80088C90[arg2->args[2]].field4;
        object->field92 = D_80088C90[arg2->args[2]].field8;
        break;
    case 11:
        func_15173C90(arg2->args[2], arg2->args[3], object->field72);
        break;
    case 13:
        object->flags4F = (object->flags4F & ~arg2->args[3]) | arg2->args[2];
        break;
    case 14:
        if (arg2->args[2] != 0x7FFFFFFF) {
            object->field5A = arg2->args[2];
        }
        if (arg2->args[3] != 0x7FFFFFFF) {
            object->field5C = arg2->args[3];
        }
        if (arg2->args[4] != 0x7FFFFFFF) {
            object->field5E = arg2->args[4];
        }
        break;
    case 15:
        if (arg2->args[2] != 0x7FFFFFFF) {
            object->field60 = arg2->args[2];
        }
        if (arg2->args[3] != 0x7FFFFFFF) {
            object->field64 = arg2->args[3];
        }
        if (arg2->args[4] != 0x7FFFFFFF) {
            object->field68 = arg2->args[4];
        }
        break;
    case 16:
        if (arg2->args[2] != 0x7FFFFFFF) {
            object->field0 = arg2->args[2];
        }
        if (arg2->args[3] != 0x7FFFFFFF) {
            object->field4 = arg2->args[3];
        }
        if (arg2->args[4] != 0x7FFFFFFF) {
            object->x = arg2->args[4];
        }
        break;
    case 17:
        object->field88 = arg2->args[2];
        break;
    case 18:
        object->field8A = arg2->args[2];
        break;
    }
    return 0;
}

s32 func_15084000(s32);
s32 func_151140C4(GameCBDB0Object *);
s32 func_15114050(GameCBDB0Object *, s32);
extern GameCBDB0Actor D_800CC2D0[];

s32 func_1509ED74(s32 arg0, s32 arg1, GameCBDB0Query *arg2) {
    GameCBDB0Object *object;
    s32 i;
    s32 result;

    object = func_151149AC(arg0);
    if (object == NULL) {
        return 0;
    }
    switch (arg1) {
    case 19:
        return func_15114050(object, -1);
    case 20:
        return func_15114050(object, func_15084000(arg2->args[2] & 0xFFFF0FFF));
    case 21:
        for (i = 0; i < 25; i++) {
            if (D_800CC2D0[i].id == arg2->args[2] && func_15114050(object, i) != 0) {
                return 1;
            }
        }
        return 0;
    case 22:
        if ((object->flags4F & 4) == 4) {
            return 1;
        }
        return 0;
    case 23:
        result = func_151140C4(object);
        if (result < 0) {
            return 0;
        }
        return result | 0x2000;
    case 24:
        return object->flags4F;
    case 25:
        if (object->values[2] == object->values[0]) {
            return 1;
        }
        return 0;
    case 26:
        return object->field3C;
    case 27:
        return object->flags73 & 3;
    case 28:
        return object->field6E == 0;
    case 29:
        return object->field10;
    case 30:
        return object->field12;
    case 31:
        return object->field14;
    case 32:
        return object->x;
    case 33:
        if (arg2->args[2] == 0) {
            return object->values[0];
        }
        if (arg2->args[2] == 1) {
            return object->values[1];
        }
        if (arg2->args[2] == 2) {
            return object->values[2];
        }
        break;
    case 34:
        if (arg2->args[2] == 0) {
            return *(f32 *)&object->values[0];
        }
        if (arg2->args[2] == 1) {
            return *(f32 *)&object->values[1];
        }
        if (arg2->args[2] == 2) {
            return *(f32 *)&object->values[2];
        }
        break;
    case 35:
        return (object->flags73 & 4) != 0;
    }
    return 0;
}

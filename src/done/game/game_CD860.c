#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_CD860.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

void func_150A3444(s32, s16, s16, s16);
void func_151C970C(s32, void *);
void func_150A2864(u32, s32);
void func_150A2940(s32, s32, s32);
void func_150A3398(s32, u16, s32, s32, s32, s32);
extern struct178 *D_800D3098;

typedef struct {
    u8 pad0[8];
    s32 value;
    s32 flag;
} GameCD860Query;

extern struct127 D_800CC2D0[26];
extern u8 D_800C35EA[2];
struct127 *func_1505EEF4(s32);
s32 func_150A29C8(u32, u32);
s32 func_150A2D84(s32, s32);
s32 func_150A2EE4(s32, s32);
s32 func_150A2FA4(s32, s32);
s32 func_150A2CA4(s32);
void func_150A3330(s32, s32 *, s32 *, s32 *, s32 *);

s32 func_150A03B0(s32 arg0, u32 arg1, void *arg2) {
    s32 temp_v0;
    s32 var_a0;
    s32 var_v0;

    switch (arg1) {
    case 0:
        func_150A2864(arg0, 0);
        return 1;
    case 1:
        func_150A2864(arg0, 1);
        return 1;
    case 2:
        func_150A2940(arg0, *(s32 *)((u8 *)arg2 + 8), *(s32 *)((u8 *)arg2 + 0xC));
        return 1;
    case 3:
        func_150A3444(arg0, *(s16 *)((u8 *)arg2 + 0xA),
                        *(s16 *)((u8 *)arg2 + 0xE),
                        *(s16 *)((u8 *)arg2 + 0x12));
        break;
    case 4:
        func_150A3398(arg0, *(u16 *)((u8 *)arg2 + 0xA),
                        *(s32 *)((u8 *)arg2 + 0xC),
                        *(s32 *)((u8 *)arg2 + 0x10),
                        *(s32 *)((u8 *)arg2 + 0x14),
                        *(s32 *)((u8 *)arg2 + 0x18));
        break;
    case 5:
        temp_v0 = *(s32 *)((u8 *)arg2 + 8);
        if (temp_v0 == 0x3E7) {
            var_a0 = 2;
        } else {
            if (temp_v0 != 0) {
                var_v0 = 0;
            } else {
                var_v0 = 1;
            }
            var_a0 = var_v0;
        }
        func_151C970C(var_a0, &D_800D3098[arg0]);
        break;
    }
    return 0;
}
s32 func_150A04D8(s32 arg0, u32 arg1, GameCD860Query *arg2) {
    switch (arg1) {
    case 6: {
        s32 ret;
        s32 id;
        s32 result;
        s32 type;

        id = arg2->value & 0xFFFF0FFF;
        type = arg2->value & 0xF000;
        switch (type) {
        case 0x2000: {
            struct127 *actor;

            actor = func_1505EEF4(id);
            if (actor == 0) {
                return 0;
            }
            result = func_150A29C8(actor - D_800CC2D0, arg0);
        }
            break;
        case 0x9000:
            result = func_150A2D84(id, arg0);
            break;
        }
        if (result == 0) {
            ret = 1;
        } else {
            ret = 0;
        }
        return ret;
    }
    case 8: {
        s32 a, b, c, d;

        func_150A3330(arg0, &a, &b, &c, &d);
        if (c != 0 && D_800C35EA[0] == 0) {
            return 1;
        }
        break;
    }
    case 9: {
        s32 a, b, c, d;

        func_150A3330(arg0, &a, &b, &c, &d);
        if (c != 0 && D_800C35EA[0] == 1) {
            return 1;
        }
        break;
    }
    case 10: {
        s32 x;
        s32 z;

        x = D_800D3098[arg0].unk0;
        z = D_800D3098[arg0].unk4;
        return (x << 16) | (z & 0xFFFF);
    }
    case 11:
    case 12: {
        struct127 *actor;
        s32 index;

        actor = D_800CC2D0;
        for (index = 0; index < 25; index++, actor++) {
            if (arg2->value == actor->interaction_state && func_150A29C8(index, arg0) == 0) {
                if (arg1 == 11) {
                    return actor->unk13F | 0x2000;
                }
                return actor->unique_id;
            }
        }
        return 0;
    }
    case 7:
        return D_800D3098[arg0].unk_14;
    case 13: {
        s32 value;
        s32 id;
        s32 result;
        s32 type;
        struct127 *actor;

        id = arg2->value & 0xFFFF0FFF;
        type = arg2->value & 0xF000;
        switch (type) {
        case 0x2000:
            actor = func_1505EEF4(id);
            result = func_150A2EE4(actor - D_800CC2D0, arg0);
            break;
        case 0x9000:
            result = func_150A2FA4(id, arg0);
            break;
        }
        return result;
    }
    case 14:
        return D_800D3098[arg0].unk_2;
    case 15:
        if (func_150A2CA4(arg0) == -1) {
            return 0;
        }
        return 1;
    case 16:
        if (func_150A2CA4(arg0) == -1) {
            s32 index;

            for (index = 0; index < D_8008FD90; index++) {
                if (func_150A2D84(index, arg0) == 0) {
                    if (D_800D3840 == 2) {
                        return 1;
                    }
                    if (arg2->flag != 0) {
                        if (D_800CC2D0[index].unk31C->unk78 != 3 &&
                            func_150A2D84(index, arg2->value & 0xFFFF0FFF) == 0) {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            }
            return 0;
        }
        return 1;
    case 17:
        if (arg2->value == 0) {
            return D_800D3098[arg0].unk_17;
        }
        if (arg2->value == 1) {
            return D_800D3098[arg0].unk_18.w;
        }
        if (arg2->value == 2) {
            return D_800D3098[arg0].unk_1C.w;
        }
        if (arg2->value == 3) {
            return D_800D3098[arg0].unk_20;
        }
        break;
    case 18:
        return D_800D3098[arg0].unk_10;
    }
    return 0;
}

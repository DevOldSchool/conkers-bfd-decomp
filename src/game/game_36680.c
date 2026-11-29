#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_36680.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1500AF08
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100226F0(void *, s32);
void func_1515D4D4(s32, s32, s32, u8);

extern u8 D_800DCD24[3];
extern u8 D_800DCD28[3];
extern u8 D_800DCD30[4][3];
extern u8 D_800DCD3C;
extern u8 D_800DCD3D;
extern u8 D_800DCD40[0x38];
extern void *D_800DCD78;
extern s32 D_800DCD7C;
extern s32 D_800DCD80;
extern s32 D_800DCD84;

void func_150091D0(void) {
    s32 i;
    D_800DCD78 = 0;
    D_800DCD7C = 1;
    D_800DCD80 = 0;
    D_800DCD84 = 0;
    func_1515D4D4(0xFF, 0xFF, 0xFF, 0);
    D_800DCD24[0] = 0;
    D_800DCD24[1] = 0;
    D_800DCD24[2] = 0;
    D_800DCD28[0] = 0xFF;
    D_800DCD28[1] = 0xFF;
    D_800DCD28[2] = 0xFF;
    for (i = 0; i < 4; i++) {
        D_800DCD30[i][0] = 0x7F;
        D_800DCD30[i][1] = 0;
        D_800DCD30[i][2] = 0;
    }
    D_800DCD3C = 0;
    D_800DCD3D = 0;
    func_100226F0(D_800DCD40, sizeof(D_800DCD40));
}
void func_15009334(u32);
extern u32 D_800D3094;

void func_150092DC(void) {
    u32 var_s0;

    var_s0 = 0;
    if (D_800D3094 != 0) {
        do {
            func_15009334(var_s0);
            var_s0 += 1;
        } while (var_s0 < D_800D3094);
    }
}
typedef struct Game36680Point {
    s16 position[3];
    u8 pad6[0xF];
    u8 type;
    u8 flags;
    u8 pad17;
    u32 color;
    u32 settings;
    u32 action;
    u8 pad24[0x10];
} Game36680Point;

typedef struct Game36680PointLink {
    struct Game36680PointLink *next;
    Game36680Point *point;
} Game36680PointLink;

extern Game36680Point *D_800D3098;
void *func_10003C40(s32, s32, s32, s32);
void func_1500AB5C(s32);
void func_1500A94C(s32, s32);

void func_15009334(u32 index) {
    s32 type;
    s32 bgr[3];
    u32 color;
    s16 x;
    s16 y;
    s16 z;
    s32 settings;
    s32 strength;
    s32 enabled;
    s32 duration;
    void *light;
    s32 callback;

    type = D_800D3098[index].type >> 2;
    switch (type) {
    case 9:
    case 10:
    case 16:
        color = D_800D3098[index].color;
        bgr[2] = color & 0xFF;
        bgr[1] = (color >> 8) & 0xFF;
        bgr[0] = (color >> 16) & 0xFF;
        D_800D3098[index].flags |= 4;
        switch (type) {
        case 10:
            func_1515D4D4(bgr[2], bgr[1], bgr[0], 0);
            if (D_800D3098[index].action != 0) {
                func_1500AB5C(D_800D3098[index].action);
            }
            break;
        case 9:
            x = D_800D3098[index].position[0];
            y = D_800D3098[index].position[1];
            z = D_800D3098[index].position[2];
            settings = (D_800D3098[index].settings >> 8) & 0xFF;
            strength = (D_800D3098[index].color >> 24) & 0x7F;
            enabled = (D_800D3098[index].color >> 31) & 1;
            callback = D_800D3098[index].action & 0xFFFF;
            duration = (D_800D3098[index].action >> 16) & 0xFFFF;
            light = func_1515D5AC(x, y, z, settings, bgr[2], bgr[1], bgr[0], strength, enabled, duration);
            if (light != 0 && callback != 0) {
                func_1500A94C((s32)light, callback);
            }
            break;
        case 16:
            D_800DCD24[0] = bgr[2];
            D_800DCD24[1] = bgr[1];
            D_800DCD24[2] = bgr[0];
            D_800DCD28[0] = D_800D3098[index].settings & 0xFF;
            D_800DCD28[1] = (D_800D3098[index].settings >> 8) & 0xFF;
            D_800DCD28[2] = (D_800D3098[index].settings >> 16) & 0xFF;
            D_800DCD3C = (D_800D3098[index].settings >> 24) & 0xFF;
            D_800DCD3D = (D_800D3098[index].color >> 24) & 0xFF;
            break;
        }
        break;
    case 15: {
        Game36680PointLink *link = func_10003C40(sizeof(Game36680PointLink), 1, 0, 0);
        link->point = &D_800D3098[index];
        link->next = (Game36680PointLink *)D_800DCD80;
        D_800DCD80 = (s32)link;
    } break;
    case 24: {
        Game36680PointLink *link = func_10003C40(sizeof(Game36680PointLink), 1, 0, 0);
        link->point = &D_800D3098[index];
        link->next = (Game36680PointLink *)D_800DCD84;
        D_800DCD84 = (s32)link;
    } break;
    }
}

void func_150095D8(s32 arg0, u8 arg1) {
    func_1516127C(arg0, 0xFF, 1);
}

void func_15009600(s32 arg0, u8 arg1) {
    func_15161334(arg0, 0xFF, 1);
}
typedef struct {
    s8 field_0;
    s8 field_1;
    s16 field_2;
    u8 field_4;
} Game36680LightDescriptor;

typedef struct {
    u8 bytes[4];
} Game36680PackedLightIndices;

void *func_1516037C();
extern Game36680PackedLightIndices D_80082BE0;

void func_15009628(s32 arg0, s32 arg1) {
    Game36680LightDescriptor descriptor;
    Game36680PackedLightIndices packed = D_80082BE0;

    descriptor.field_0 = 0;
    descriptor.field_1 = -1;
    descriptor.field_2 = 0x12C;
    descriptor.field_4 = packed.bytes[arg1 - 3];
    func_1516037C(&descriptor, arg0, 0, 0xFF, 1);
}

void func_1500969C(s32 arg0, u8 arg1) {
    func_15161408(arg0, 0xFF, 1);
}
typedef struct {
    u8 bytes[5];
} Game36680PackedLightIndices5;

extern Game36680PackedLightIndices5 D_80082BE4;

void func_150096C4(s32 arg0, s32 arg1) {
    Game36680LightDescriptor descriptor;
    Game36680PackedLightIndices5 packed = D_80082BE4;

    descriptor.field_0 = 0;
    descriptor.field_1 = -1;
    descriptor.field_2 = 0x12C;
    descriptor.field_4 = packed.bytes[arg1 - 8];
    func_1516037C(&descriptor, arg0, 0, 0xFF, 1);
}


void func_15009740(s32 arg0, u8 arg1) {
    func_15161494(arg0, 0xFF, 1);
}
void *func_151615F8();

void func_15009768(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 0, 0, 0xE, 0xFF, 1);
}

void func_150097A4(s32 arg0, u8 arg1) {
    func_15161540(arg0, 0xFF, 1);
}
void func_150121C0(s32 arg0);

void func_150097CC(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = (s32) func_151615F8(arg0, 0, 2, 0xE, 0xFF, 1);
    if (temp_v0 != 0) {
        func_150121C0(temp_v0);
    }
}
void func_151B8DB0(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_15009818(void *arg0, u8 arg1) {
    func_151B8DB0(arg0, 0, 0xFF, 1);
}
void func_15009844(void *arg0, u8 arg1) {
    func_151B8DB0(arg0, 1, 0xFF, 1);
}
void func_15108850(s32 arg0);

void func_15009870(s32 arg0, s32 arg1) {
    func_15108850(arg0);
}
void func_15009894(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 1, 0, 0xE, 0xFF, 1);
}
void *func_15162034(s32 arg0, u8 arg1, s32 arg2);

void func_150098D0(s32 arg0, u8 arg1) {
    func_15162034(arg0, 0xFF, 1);
}
void *func_151623F4(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s8 arg4, s16 arg5, u8 arg6, s32 arg7);

void func_150098F8(s32 arg0, u8 arg1) {
    func_151623F4(arg0, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
void *func_15162740(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void func_15009944(s32 arg0, u8 arg1) {
    func_15162740(arg0, 1, 6, 0, 0x12C, 2, 0xFF, 1);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_1516295C(s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_80095B48[];
extern u8 D_80095B4C[];
extern u8 D_80095B50[];

void func_15009990(void *arg0, s32 arg1) {
    s32 temp_v0;
    u8 sp40[1];

    sp40[0] = D_80095B50[arg1];
    temp_v0 = func_1516295C((s32)arg0, D_80095B48[arg1], D_80095B4C[arg1], 2, 0x12C, 0xC, -1, 0, -1, 1, 1, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0((u8 *)temp_v0 + 0x48, sp40, 1);
    }
}
extern u8 D_80095B27[];

void func_15009A38(s32 arg0, s32 arg1) {
    Game36680LightDescriptor sp20;

    sp20.field_0 = 2;
    sp20.field_1 = -1;
    sp20.field_2 = 0x12C;
    sp20.field_4 = D_80095B27[arg1];
    func_1516037C(&sp20, arg0, 0, 0xFF, 1);
}
void *func_15162FAC(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s8 arg5, u8 arg6, s32 arg7);

void func_15009AA0(s32 arg0, u8 arg1) {
    func_15162FAC(arg0, 1, 0, 2, 0x12C, 0xD, 0xFF, 1);
}
void func_15009AEC(s32 arg0, u8 arg1) {
    func_15162740(arg0, 2, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009B38(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0x14, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009B84(s32 arg0, u8 arg1) {
    func_15162740(arg0, 3, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680LightParameters {
    s32 index;
    f32 offset;
    f32 radius;
} Game36680LightParameters;

s32 func_15187EC0(s32, f32, u8, u8, u8, u8, u8, u8);
/* These callers consume the allocation pointer left by func_1516037C. */
void *func_1516387C(s32, u8, s8, s16, u8, s32, u8, s32);

void func_15009BD0(s32 arg0, s32 arg1) {
    void *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 90.0f;
    parameters.index = func_15187EC0(0, 0.0f, 0, 0, 0, 220, 220, 255);
    result = func_1516387C(arg0, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &parameters, 12);
    }
}
void func_15009C7C(s32 arg0, s32 arg1) {
    void *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 50.0f;
    parameters.index = func_15187EC0(0, 0.0f, 0, 0, 0, 220, 220, 255);
    result = func_1516387C(arg0, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &parameters, 12);
    }
}
void *func_15163604(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4, s32 arg5, u8 arg6, s32 arg7);

void func_15009D28(s32 arg0, u8 arg1) {
    func_15163604(arg0, 1, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_15009D6C(s32 arg0, u8 arg1) {
    func_15163604(arg0, 2, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_15009DB0(s32 arg0, u8 arg1) {
    func_15162740(arg0, 4, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009DFC(s32 arg0, u8 arg1) {
    func_15162740(arg0, 5, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_15009E48(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 1, 1, 0xE, 0xFF, 1);
}
void func_15009E84(s32 arg0, u8 arg1) {
    func_15163604(arg0, 3, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1516381C(s32, u8, u8, s32);

void func_15009EC8(void *arg0, u8 arg1) {
    func_1516381C((s32) arg0, 0x20, 0xFF, 1);
}
void func_15009EF4(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 1, 3, 0x23, 0xFF, 1);
}
void func_15009F30(s32 arg0, u8 arg1) {
    func_15163604(arg0, 4, 0x24, 0x12C, 0, 0, 0xFF, 1);
}
void func_15009F74(s32 arg0, s32 arg1) {
    void *result;
    Game36680LightParameters parameters;

    parameters.offset = 0.0f;
    parameters.radius = 60.0f;
    parameters.index = func_15187EC0(1, 0.1f, 100, 100, 100, 255, 100, 100);
    result = func_1516387C(arg0, 2, 0x10, 0x12C, 0, 12, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, &parameters, 12);
    }
}
void func_1500A028(s32 arg0, u8 arg1) {
    func_15163604(arg0, 5, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A06C(s32 arg0, u8 arg1) {
    func_15163604(arg0, 6, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A0B0(s32 arg0, u8 arg1) {
    func_15162740(arg0, 7, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A0FC(s32 arg0, u8 arg1) {
    func_15162740(arg0, 9, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A148(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0xA, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A194(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0xB, 0x26, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A1E0(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 1, 4, 0xE, 0xFF, 1);
}
void func_1500A21C(s32 arg0, u8 arg1) {
    func_15163604(arg0, 7, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A260(s32 arg0, u8 arg1) {
    func_15162FAC(arg0, 2, 0, 2, 0x12C, 0xD, 0xFF, 1);
}
typedef struct Game36680FourBytes {
    u32 word;
} Game36680FourBytes;
extern Game36680FourBytes D_80095B70;

void func_1500A2AC(void *arg0, s32 arg1) {
    Game36680FourBytes sp1C;

    sp1C = D_80095B70;
    func_151B8DB0(arg0, *((u8 *)&sp1C + arg1 - 0x33), 0xFF, 1);
}
void *func_15164208(s32, u8, u8, s32);
typedef struct Game36680TwoBytes {
    u16 half;
} Game36680TwoBytes;
extern Game36680TwoBytes D_80095B74;

void func_1500A2F4(s32 arg0, s32 arg1) {
    Game36680TwoBytes sp1C;

    sp1C = D_80095B74;
    func_15164208(arg0, *((u8 *)&sp1C + arg1 - 0x38), 0xFF, 1);
}
void func_1500A33C(s32 arg0, u8 arg1) {
    func_15163604(arg0, 8, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A380(s32 arg0, u8 arg1) {
    func_15163604(arg0, 9, 0x28, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A3C4(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0xF, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A410(s32 arg0, u8 arg1) {
    func_15163604(arg0, 0xA, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A454(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 0, 5, 0xE, 0xFF, 1);
}
void func_1500A490(s32 arg0, u8 arg1) {
    func_15163604(arg0, 0xB, 5, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A4D4(s32 arg0, u8 arg1) {
    func_15163604(arg0, 0xC, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A518(s32 arg0, u8 arg1) {
    func_15163604(arg0, 0xD, 0x29, 0x12C, 0, 0, 0xFF, 1);
}
void func_1500A55C(s32 arg0, u8 arg1) {
    func_151623F4(arg0, 1, 0x16, 0, -1, 0x12C, 0xFF, 1);
}
void func_1500A5A8(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0x11, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A5F4(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0x12, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A640(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0x13, 6, 0, 0x12C, 2, 0xFF, 1);
}
void func_1500A68C(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0x15, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680SixIndices {
    u8 bytes[6];
} Game36680SixIndices;

typedef struct Game36680LightAttachment {
    f32 offset;
    f32 scale;
    s32 object;
    f32 x;
    f32 y;
    f32 z;
} Game36680LightAttachment;

s32 func_150B060C(u8, void *);
extern Game36680SixIndices D_80082BEC;
extern s32 D_800BE9F0;

void func_1500A6D8(s32 arg0, s32 arg1) {
    Game36680LightDescriptor descriptor;
    Game36680LightAttachment attachment;
    s32 row;
    Game36680SixIndices indices = D_80082BEC;
    void *result;

    row = (D_800BE9F0 == 6) ? 1 : 0;
    if (func_150B060C(indices.bytes[row * 3 + arg1 - 0x49], &attachment) != 0) {
        descriptor.field_0 = 0;
        descriptor.field_1 = 0x17;
        descriptor.field_2 = 0x12C;
        descriptor.field_4 = 0;
        result = func_1516037C(&descriptor, arg0, 0x18, 255, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x18, &attachment, 0x18);
        }
    }
}
void func_1500A79C(s32 arg0, u8 arg1) {
    func_15162740(arg0, 0x16, 6, 0, 0x12C, 2, 0xFF, 1);
}
typedef struct Game36680AttachmentObject {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
} Game36680AttachmentObject;

extern Game36680SixIndices D_80082BF4;

void func_1500A7E8(s32 arg0, s32 arg1) {
    Game36680LightDescriptor descriptor;
    Game36680LightAttachment attachment;
    s32 unused;
    Game36680SixIndices indices = D_80082BF4;
    void *result;

    attachment.object = (s32)func_151149AC(indices.bytes[arg1 - 0x50]);
    if (attachment.object != 0) {
        attachment.offset = -400.0f;
        attachment.scale = 4.0f;
        attachment.x = ((Game36680AttachmentObject *)attachment.object)->x;
        attachment.y = ((Game36680AttachmentObject *)attachment.object)->y;
        attachment.z = ((Game36680AttachmentObject *)attachment.object)->z;
        descriptor.field_0 = 0;
        descriptor.field_1 = 0x17;
        descriptor.field_2 = 0x12C;
        descriptor.field_4 = 0;
        result = func_1516037C(&descriptor, arg0, 0x18, 255, 1);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x18, &attachment, 0x18);
        }
    }
}
void func_1500A8C8(s32 arg0, u8 arg1) {
    func_151615F8(arg0, 0, 6, 0xE, 0xFF, 1);
}
void func_1500A904(s32 arg0, s32 arg1) {
    func_151615F8(arg0, 1, (arg1 - 0x50) & 0xFF, 0xE, 0xFF, 1);
}
typedef void (*Func1500A94CCallback)(s32 arg0, s32 arg1);
extern Func1500A94CCallback D_80082BFC[];

void func_1500A94C(s32 arg0, s32 arg1) {
    Func1500A94CCallback temp_v0;

    if ((arg1 > 0) && (arg1 < 0x59)) {
        temp_v0 = D_80082BFC[arg1];
        if (temp_v0 != 0) {
            temp_v0(arg0, arg1);
        }
    }
}
s32 func_10024770(void);
extern f32 D_80095BB8;
extern f32 D_80095BBC;
extern f32 D_80095BC0;
extern f32 D_80095BC4;
extern f32 D_80095BC8;
extern f32 D_80095BCC;
extern f32 D_80095BD0;
extern f32 D_80095BD4;
extern f32 D_80095BD8;

void func_1500A990(s32 arg0) {
    f32 parameters[12];
    f32 fraction;
    s32 seed;
    void *result;

    parameters[0] = 35.0f;
    parameters[1] = 35.0f;
    parameters[2] = 60.0f;
    parameters[3] = 34.0f;
    parameters[4] = 30.0f;
    parameters[5] = 50.0f;
    seed = func_10024770();
    fraction = (f32)((func_150ADA20() * seed) & 0xFFFFU) * D_80095BB8;
    parameters[6] = (fraction + fraction) * D_80095BBC;
    seed = func_10024770();
    fraction = (f32)((func_150ADA20() * seed) & 0xFFFFU) * D_80095BC0;
    parameters[7] = (fraction + fraction) * D_80095BC4;
    seed = func_10024770();
    fraction = (f32)((func_150ADA20() * seed) & 0xFFFFU) * D_80095BC8;
    parameters[8] = (fraction + fraction) * D_80095BCC;
    parameters[9] = D_80095BD0;
    parameters[10] = D_80095BD4;
    parameters[11] = D_80095BD8;
    result = func_15149130(0x12C, -1, 0x2D, -1, 0, 0, 0x30, 255, 1);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, parameters, 0x30);
    }
}
typedef void (*Func1500AB5CCallback)(s32 arg0);
extern Func1500AB5CCallback D_80082D60[];

void func_1500AB5C(s32 arg0) {
    Func1500AB5CCallback temp_v0;

    if ((arg0 > 0) && (arg0 < 6)) {
        temp_v0 = D_80082D60[arg0];
        if (temp_v0 != 0) {
            temp_v0(arg0);
        }
    }
}

void func_100226F0(void *, s32);
void func_1502B8E0(void *, s32, s32, s32, s32, s32);
extern u8 D_800BE4A0[0x3C];
extern u8 D_800DD478[0x618];
extern u8 D_800DDA90[0xF0];

void func_1500ABA0(s32 arg0) {
    func_100226F0(D_800BE4A0, sizeof(D_800BE4A0));
    func_1502B8E0(D_800BE4A0, sizeof(D_800BE4A0), 3, 0xC, arg0, 0xA);
    func_100226F0(D_800DDA90, sizeof(D_800DDA90));
    func_100226F0(D_800DD478, sizeof(D_800DD478));
}
typedef struct Game36680ResourceState {
    void *data;
    s32 size;
    s32 cursor;
    u8 active;
    u8 padD[3];
} Game36680ResourceState;

typedef struct Game36680ResourceChoice {
    u16 id;
    u16 flags;
} Game36680ResourceChoice;

typedef struct Game36680ResourceInfo {
    u8 flags;
    u8 frames;
    u16 length;
    s16 x;
    s16 y;
    u8 width;
    u8 pad9;
} Game36680ResourceInfo;

/* The second argument counts variadic resource-path components. */
void *func_1502B020(s32 *, s32, ...);
extern Game36680ResourceInfo D_80095CE0[];
extern u16 D_800BE478[];
extern s16 D_800DDB80[][2];

void func_1500AC14(void) {
    s32 i;
    u32 id;
    s32 size;
    u32 length;

    for (i = 0; i < 15; i++) {
        ((Game36680ResourceState *)D_800DDA90)[i].data = NULL;
        ((Game36680ResourceState *)D_800DDA90)[i].cursor = 0;
        ((Game36680ResourceState *)D_800DDA90)[i].size = 0;
        ((Game36680ResourceState *)D_800DDA90)[i].active = 0;
        id = ((Game36680ResourceChoice *)D_800BE4A0)[i].id;
        if (id != 0xFF && (D_800BE478[i] != 0 || ((Game36680ResourceChoice *)D_800BE4A0)[i].id == 0x3B)) {
            ((Game36680ResourceState *)D_800DDA90)[i].data = func_1502B020(&size, 2, 0, id);
            ((Game36680ResourceState *)D_800DDA90)[i].size = (size + 15) & ~15;
            length = D_80095CE0[id].length;
            if (size == 0 || length == 0) {
                length = 0;
                ((Game36680ResourceState *)D_800DDA90)[i].data = NULL;
            }
            D_800DDB80[i][0] = (D_80095CE0[id].width << 5) - 1;
            D_800DDB80[i][1] = ((length / D_80095CE0[id].width) << 6) / 5 - 1;
        }
    }
}
extern u8 D_80095CC4[];
extern s16 D_800BE438[][2];
extern u8 D_800DDBC0[];
extern u8 D_800DDBD0[];
extern u8 D_800DDBE0[];
extern u8 D_800DDBF0[];
extern u8 D_800DDC20[][2];
extern u8 D_800DDC80[];
extern s32 D_800DDC00;
extern s32 D_800DDC04;
extern s32 D_800DDC08;

void func_1500AD84(s32 arg0, s32 arg1, s32 arg2) {
    Game36680ResourceInfo *info;
    u8 *cursor;
    s32 flags;

    if (arg1 != 255) {
        cursor = &D_800DDBD0[arg0];
        info = &D_80095CE0[arg1];
        *cursor = info->frames;
        flags = info->flags;
        if (flags & 0x10) {
            *cursor -= 1;
            D_800DDBE0[arg0] = *cursor;
        } else {
            D_800DDBE0[arg0] = 0;
        }
        if (flags & 0x80) {
            D_800DDBF0[arg0] = 2;
        } else {
            D_800DDBF0[arg0] = 1;
        }
        cursor = (u8 *)D_800BE438[arg0];
        ((s16 *)cursor)[0] = info->x;
        ((s16 *)cursor)[1] = info->y;
        D_800DDBC0[arg0] = arg1;
        D_800DDC80[arg0] = arg2 & 0xFF7F;
        if (arg2 & 0x80) {
            D_800DDC00 |= 1 << arg0;
        }
        if (flags & 1) {
            D_800DDC04 |= 1 << arg0;
        }
        if (flags & 8) {
            D_800DDC08 |= 1 << arg0;
        }
    } else {
        D_800DDBD0[arg0] = 0;
    }
    arg1 = D_80095CC4[arg0];
    D_800BE478[arg0] = 0;
    cursor = D_800DDC20[arg0];
    cursor[0] = arg1;
    cursor[1] = arg1;
}
typedef struct Game36680Record {
    s16 x;
    s16 y;
    s16 z;
    u8 type;
    u8 frame;
    u8 resource;
    u8 pad9;
    u8 alpha;
    u8 padB;
    s8 scaleX;
    s8 scaleY;
} Game36680Record;

typedef struct Game36680RecordHeader {
    u8 pad0[0x18];
    u16 count;
} Game36680RecordHeader;

extern Game36680RecordHeader *D_800B0DF0;
extern Game36680Record *D_800DDD18;
s32 func_151EF610(void);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1500AF08 */
u32 func_1500AF08(u32 arg0, s32 arg1, s32 arg2, s16 arg3, s16 arg4,
                  s16 arg5, s32 arg6, u8 arg7, s32 arg8) {
    s16 scale;

    if (arg0 >= D_800B0DF0->count - 1) {
        return D_800B0DF0->count - 1;
    }
    D_800DDD18[arg0].x = arg3;
    D_800DDD18[arg0].y = arg4;
    D_800DDD18[arg0].z = arg5;
    if (D_800DDBD0[arg1] >= 2) {
        if ((1 << arg1) & D_800DDC00) {
            D_800DDD18[arg0].frame = (arg1 << 2) + (arg8 & 1);
        } else {
            D_800DDD18[arg0].frame = (arg0 & 3) + (arg1 << 2);
        }
    } else {
        D_800DDD18[arg0].frame = 0x3C;
    }
    D_800DDD18[arg0].type = (arg2 << 5) | arg1;
    D_800DDD18[arg0].alpha = arg7;
    D_800DDD18[arg0].resource = D_800DDBC0[arg1];
    if (arg6 != 0) {
        scale = func_151EF610() % arg6 + arg6 - arg6 + 0x100;
        D_800DDD18[arg0].scaleX = (D_800BE438[arg1][0] * scale) >> 10;
        if (D_80095CE0[D_800DDBC0[arg1]].flags & 4) {
            scale = scale + (func_151EF610() % arg6) * 4;
        }
        D_800DDD18[arg0].scaleY = (D_800BE438[arg1][1] * scale) >> 10;
    } else {
        D_800DDD18[arg0].scaleX = D_800BE438[arg1][0] >> 2;
        D_800DDD18[arg0].scaleY = D_800BE438[arg1][1] >> 2;
    }
    return arg0 + 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1500AF08 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_36680/func_1500AF08.s")
extern f32 D_80095C64[][2];
u32 func_1500AF08(u32, s32, s32, s16, s16, s16, s32, u8, s32);

#define LERP(a, b, t) ((a) + (t) * (f32)((b) - (a)))
#define FLERP(a, b, t) ((a) + (t) * ((b) - (a)))
u32 func_1500B1F4(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = D_80095C64[0];
        do {
            result = func_1500AF08(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                128, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    return arg4;
}

typedef struct {
    Vec3f points[3];
} Game36680Triangle;

void func_15049350(Game36680Triangle);
extern f32 *D_80082D80[];
extern u16 D_800BE430;
extern f32 D_800CC210, D_800CC214, D_800CC218, D_800CC21C;

u32 func_1500B3B0(s16 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    f32 centerX;
    f32 centerY;
    f32 centerZ;
    u32 index;
    f32 x;
    f32 y;
    f32 z;
    Game36680Triangle triangle;

    centerX = 0.0f;
    centerY = 0.0f;
    centerZ = 0.0f;
    for (index = 0; index < 3; index++) {
        triangle.points[index].x = arg5[index][0];
        triangle.points[index].y = arg5[index][1];
        triangle.points[index].z = arg5[index][2];
        centerX += triangle.points[index].x / 3.0f;
        centerY += triangle.points[index].y / 3.0f;
        centerZ += triangle.points[index].z / 3.0f;
    }
    func_15049350(triangle);
    for (index = 1; index <= D_80082D80[arg0][0] * 2;) {
        x = D_80082D80[arg0][index++] + centerX;
        z = D_80082D80[arg0][index++] + centerZ;
        if (D_800CC214 != 0.0f) {
            y = (D_800CC21C - D_800CC210 * x - D_800CC218 * z) / D_800CC214;
        } else {
            y = centerY;
        }
        arg4 = func_1500AF08(arg4, arg2, arg3, (s16)(s32)x, (s32)y, (s32)z,
                            0x80, ((u8 *)&arg1)[3], (s32)D_800BE430 >> arg2);
    }
    D_800BE430 ^= 1 << arg2;
    return arg4;
}

u32 func_1500B714(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    u16 volume;
    s32 x;
    s32 y;
    s32 z;

    volume = arg0;
    x = (arg5[0][0] + arg5[1][0] + arg5[2][0]) / 3;
    y = (arg5[0][1] + arg5[1][1] + arg5[2][1]) / 3;
    z = (arg5[0][2] + arg5[1][2] + arg5[2][2]) / 3;
    arg4 = func_1500AF08(arg4, arg2, arg3, (s16)x, (s16)y, (s16)z, 0x80, arg1, arg4);
    if ((f32)(u16)arg0 > 62.5f) {
        volume = 62;
    }
    func_1000FA64(0x4D, (s16)x, (s16)y, (s16)z, 0x8000, volume, volume >> 3, 0, 0, 0, 0, 0);
    return arg4;
}
void func_1500B8F4(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = D_80095C64[0];
        do {
            result = func_1500AF08(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                0, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    D_800DDBD0[arg2] = 0x57;
}
void func_1500BAB8(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = D_80095C64[0];
        do {
            result = func_1500AF08(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                0, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    D_800DDBD0[arg2] = 8;
}

void func_1500BC7C(s16 arg0, u8 arg1, s32 arg2, s32 arg3, u32 arg4, s16 **arg5) {
    f32 *weights;
    s32 n;
    s32 index;
    u32 result;

    index = 0;
    n = arg0;
    if (n != 0) {
        weights = D_80095C64[0];
        do {
            result = func_1500AF08(arg4, arg2, arg3,
                (s16)FLERP(LERP(arg5[0][0], arg5[1][0], weights[0]), arg5[2][0], weights[1]),
                FLERP(LERP(arg5[0][1], arg5[1][1], weights[0]), arg5[2][1], weights[1]),
                FLERP(LERP(arg5[0][2], arg5[1][2], weights[0]), arg5[2][2], weights[1]),
                0, arg1, arg4);
            index++;
            weights += 2;
            arg4 = result;
        } while (index != n);
    }
    D_800DDBD0[arg2] = 0x21;
}
extern s32 D_800DDD0C;
extern s32 D_800DDD10[];

void func_1500BE40(s32 arg0) {
    D_800DDD10[0] = 0;
    D_800DDD10[1] = 0;
    D_800DDD0C = 0x6E;
}
/* Call context: func_1500BE40: unique active project prototype */
extern s8 D_8008CEB0;
extern s32 D_800DDC00;
extern s32 D_800DDC04;
extern s32 D_800DDC08;
extern s8 D_800DDD1C;
extern s32 D_800DDD20;

void func_1500BE68(void) {
    D_800DDD1C = 0;
    D_8008CEB0 = 0;
    D_800DDC04 = D_800DDC00 = D_800DDC08 = 0;
    D_800DDD20 = 0;
    func_1500BE40(0);
}
typedef struct {
    s32 (*create)(s32, s32, s32, s32, s32, s16 **);
    u8 pad04[8];
} Game36680Creator;

typedef struct {
    s16 creator;
    s16 count;
} Game36680CreationChoice;

void func_1500AD84(s32, s32, s32);
void func_1510F800(s32);
void func_1517B89C(s32, s32);
extern u8 D_80038080;
extern s32 D_8008CEB4;
extern Game36680Creator D_8008CEB8[];
extern Game36680CreationChoice D_8008CF00[][8];
extern s16 **D_800DBE3C;
extern s32 D_800DBE4C;
extern u32 *D_800DBE5C;
extern u8 D_800DDC10[];
extern s16 D_800DDC90[];

void func_1500BEC0(void) {
    s32 i;
    s32 resource;
    s32 variant;
    u32 packed;
    Game36680ResourceChoice *choice;
    s16 *phase;
    u8 *frames;

    func_1500BE68();
    if (D_800B0DF0->count != 0 && (D_800BE9F0 != 6 || D_80038080 != 0) && D_800BE9F0 != 0x1D) {
        i = 0;
        choice = (Game36680ResourceChoice *)D_800BE4A0;
        for (; i < 15; i++) {
            func_1500AD84(i, choice->id, choice->flags);
            choice++;
        }
        *(Game36680Record **)&D_800DDD18 = func_10003C40(D_800B0DF0->count * 14, 1, 2, 0);
        func_1510F800(0);
        if (D_800DBE5C != 0) {
            for (i = 0; i < D_800DBE4C; i++) {
                packed = D_800DBE5C[i];
                if (packed & 0xF0000) {
                    resource = ((packed >> 16) & 15) - 1;
                    variant = (packed >> 20) & 7;
                    D_800DDD20 = D_8008CEB8[D_8008CF00[D_800DDC80[resource]][variant].creator].create(
                        D_8008CF00[D_800DDC80[resource]][variant].count, (u8)variant, resource, ((packed >> 5) & 3) ^ 3,
                        D_800DDD20, (s16 **)(i * 12 + (u8 *)D_800DBE3C));
                    D_800BE478[resource]++;
                }
            }
        }
        for (i = 0; i < D_800DDD20; i++) {
            D_800DDD18[i].padB = 0;
        }
        D_8008CEB4 = 0;
        func_1517B89C(0, D_800DDD20 - 1);
        for (i = 0, phase = D_800DDC90; i != 60; i++, phase++) {
            resource = i >> 2;
            frames = &D_800DDBD0[resource];
            if (*frames != 0) {
                *phase = (func_151EF610() % *frames) << 8;
            } else {
                *phase = 0;
            }
            D_800DDC10[resource] = func_151EF610();
        }
    }
}

/*
 * This unit's complete .data section, 0x80082BE0-0x80082D8C plus end-of-object padding to 0x80082D90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game36680PackedLightIndices D_80082BE0 = { { 1, 2, 3, 4 } };
Game36680PackedLightIndices5 D_80082BE4 = { { 10, 9, 12, 11, 13 } };
Game36680SixIndices D_80082BEC = { { 7, 8, 9, 8, 9, 10 } };
Game36680SixIndices D_80082BF4 = { { 2, 3, 4, 5, 6, 7 } };
Func1500A94CCallback D_80082BFC[] = {
    NULL, (Func1500A94CCallback)func_150095D8,
    (Func1500A94CCallback)func_15009600, func_15009628,
    func_15009628, func_15009628,
    func_15009628, (Func1500A94CCallback)func_1500969C,
    func_150096C4, func_150096C4,
    func_150096C4, func_150096C4,
    func_150096C4, (Func1500A94CCallback)func_15009740,
    (Func1500A94CCallback)func_15009768, (Func1500A94CCallback)func_150097A4,
    func_150097CC, (Func1500A94CCallback)func_15009818,
    (Func1500A94CCallback)func_15009844, func_15009870,
    (Func1500A94CCallback)func_15009894, (Func1500A94CCallback)func_150098D0,
    (Func1500A94CCallback)func_150098F8, (Func1500A94CCallback)func_15009944,
    (Func1500A94CCallback)func_15009990, (Func1500A94CCallback)func_15009990,
    (Func1500A94CCallback)func_15009990, (Func1500A94CCallback)func_15009990,
    (Func1500A94CCallback)func_15009AA0, (Func1500A94CCallback)func_15009AEC,
    (Func1500A94CCallback)func_15009B84, func_15009BD0,
    func_15009C7C, (Func1500A94CCallback)func_15009D28,
    (Func1500A94CCallback)func_15009D6C, (Func1500A94CCallback)func_15009DB0,
    (Func1500A94CCallback)func_15009DFC, (Func1500A94CCallback)func_15009E48,
    (Func1500A94CCallback)func_15009E84, (Func1500A94CCallback)func_15009EC8,
    (Func1500A94CCallback)func_15009EF4, (Func1500A94CCallback)func_15009F30,
    func_15009F74, (Func1500A94CCallback)func_1500A028,
    (Func1500A94CCallback)func_1500A06C, (Func1500A94CCallback)func_1500A0B0,
    (Func1500A94CCallback)func_1500A0FC, (Func1500A94CCallback)func_1500A148,
    (Func1500A94CCallback)func_1500A194, (Func1500A94CCallback)func_1500A1E0,
    (Func1500A94CCallback)func_1500A21C, (Func1500A94CCallback)func_1500A2AC,
    (Func1500A94CCallback)func_1500A2AC, (Func1500A94CCallback)func_1500A2AC,
    (Func1500A94CCallback)func_1500A2AC, (Func1500A94CCallback)func_1500A260,
    func_1500A2F4, func_1500A2F4,
    (Func1500A94CCallback)func_1500A33C, (Func1500A94CCallback)func_1500A380,
    (Func1500A94CCallback)func_1500A3C4, (Func1500A94CCallback)func_1500A410,
    (Func1500A94CCallback)func_1500A454, (Func1500A94CCallback)func_1500A490,
    (Func1500A94CCallback)func_1500A4D4, (Func1500A94CCallback)func_1500A55C,
    (Func1500A94CCallback)func_1500A5A8, (Func1500A94CCallback)func_1500A5F4,
    (Func1500A94CCallback)func_1500A640, func_15009A38,
    func_15009A38, func_15009A38,
    func_15009A38, func_1500A6D8,
    func_1500A6D8, func_1500A6D8,
    (Func1500A94CCallback)func_15009B38, (Func1500A94CCallback)func_1500A518,
    (Func1500A94CCallback)func_1500A68C, (Func1500A94CCallback)func_1500A79C,
    func_1500A7E8, func_1500A7E8,
    func_1500A7E8, func_1500A7E8,
    func_1500A7E8, func_1500A7E8,
    (Func1500A94CCallback)func_1500A8C8, func_1500A904,
    func_1500A904,
};
Func1500AB5CCallback D_80082D60[] = {
    NULL, func_15162110, func_1500A990, func_15011F20,
    func_150120B0, func_15011FA0, NULL, NULL,
};
extern f32 D_80095BE0[], D_80095BFC[], D_80095C28[];
f32 *D_80082D80[] = { D_80095BE0, D_80095BFC, D_80095C28 };

#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_203E20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

/* The score text of func_151D6BFC, which copies its four bytes as one word, then the money format func_151D7000 (game_204310) prints.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800AB250[4] = "500";
const u8 D_800AB254[5] = "$ %d";

extern void func_150D6730(s32 arg0, u8 arg1, s32 arg2);

void func_151D6970(s32 arg0, s32 arg1) {
    if ((D_800BE9F0 == D_BACKGROUNDS_W1_VOLCANO_RACE) || (D_800BE9F0 == D_BACKGROUNDS_WMP_VOLCANO_RACE)) {
        func_150D6730(arg0, 0xFF, 1);
    }
}
typedef struct Game203E20Primary {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    s16 field38;
    s16 field3A;
    u8 field3C;
    u8 pad3D[3];
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
} Game203E20Primary;

typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
    s16 field14;
    s16 field16;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    u8 field2C;
    s8 field2D;
    u8 pad2E[2];
    f32 field30;
    f32 field34;
    s8 field38;
    s8 field39;
    u8 pad3A[2];
    f32 field3C;
    s8 field40;
    u8 pad41[3];
    f32 field44;
} Game203E20Secondary;

void func_1504715C(void *, void *);
void func_15153F18(s16 *, void *, void *, u8, s32);
void func_15150178(s16 *, f32 *, void *, u8, s32);

void func_151D69B4(PlacedObject *arg0, struct127 *arg1) {
    struct { u32 words[9]; } hit;
    Game203E20Primary primary;

    func_1504715C(&hit, arg1);
    primary.position[0] = (f32)arg0->x;
    primary.position[1] = (f32)arg0->y;
    primary.position[2] = (f32)arg0->z;
    primary.field14 = 2.49f;
    primary.field2C = 3;
    primary.field2E = 3;
    primary.field02 = 0xFF;
    primary.field04 = -0x2B;
    primary.field06 = 0x20;
    primary.field00 = 0;
    primary.field30 = 3;
    primary.field32 = 2;
    primary.field34 = 0x28;
    primary.field36 = 0x14;
    primary.field38 = 0x9B;
    primary.field3A = 0x64;
    primary.field44 = 0x10;
    primary.field46 = 0xF;
    primary.field48 = 0;
    primary.field3C = 9;
    primary.field18 = 2.03f;
    primary.field1C = 0.60800004f;
    primary.field20 = 0.257f;
    primary.field24 = 17.0f;
    primary.field28 = 3.5f;
    primary.field40 = 0.4f;
    func_15153F18(&primary.field00, &primary.position[0], &hit, 0xFF, 1);
    {
        Game203E20Secondary secondary;

        secondary.position[0] = (f32)arg0->x;
        secondary.position[1] = (f32)arg0->y;
        secondary.position[2] = (f32)arg0->z;
        secondary.field14 = 0xF;
        secondary.field16 = 6;
        secondary.field00 = 0;
        secondary.field02 = 0xFF;
        secondary.field04 = -0x40;
        secondary.field06 = 0xC;
        secondary.field20 = 0x3C;
        secondary.field22 = 0x2D;
        secondary.field2C = 0xC8;
        secondary.field2D = 0x37;
        secondary.field38 = 1;
        secondary.field39 = 9;
        secondary.field3C = 1.0f;
        secondary.field40 = 0;
        secondary.field44 = secondary.field3C;
        secondary.field18 = 10.0f;
        secondary.field1C = 6.0f;
        secondary.field24 = -1.506f;
        secondary.field28 = 0.814f;
        secondary.field30 = 44.0f;
        secondary.field34 = 88.0f;
        func_15150178(&secondary.field00, &secondary.position[0], &hit, 0xFFU, 1);
    }
}
typedef struct {
    s8 type, field1, field2, field3, field4, pad5;
    s16 lifetime;
    s32 field8, fieldC, field10, field14, field18, field1C, field20, field24, field28;
    u8 field2C, field2D, pad2E[2];
    u8 colors[8];
    u8 field38, pad39[3];
    void *owner;
    u8 mode, enabled, pad42[2];
    Vec3f position;
    u8 pad50[4];
    s16 field54, field56;
} Game203E20Spawn;
typedef struct {
    void *owner;
    u8 mode, pad5[3];
    s32 weight;
    s16 fieldC, fieldE;
} Game203E20Payload;
typedef struct {
    s32 variant;
    Game203E20Payload payload;
} Game203E20SpawnWork;

void *func_10022EC0(void *, const void *, u32);
s32 func_150859AC(s16, s16);
s32 func_15157010(s32, s32, f32, s32, s32, s32, s32, s32);
void *func_1509B570(s32);
void *func_150CFF10(u8, u8 *, s16, s32, s8, u8, u8, s32);

void func_151D6BFC(struct127 *arg0, u8 arg1, s32 arg2) {
    Game203E20Spawn packet;
    void *state;

    packet.type = 0x27;
    packet.field1 = -1;
    packet.field2 = 3;
    packet.field3 = 1;
    packet.field4 = -1;
    packet.lifetime = 0x96;
    packet.field8 = 0xA5;
    packet.fieldC = 0x17;
    packet.field14 = 0x220405;
    packet.field18 = 0x40200;
    packet.field2D = 8;
    packet.field1C = 1;
    packet.field20 = 0x38;
    packet.field24 = 0x80;
    packet.field38 = 0;
    packet.field10 = 0;
    packet.field2C = 0;
    packet.field28 = 0x20;
    packet.colors[0] = 0xFF;
    packet.colors[1] = 0xFF;
    packet.colors[2] = 0xFF;
    packet.colors[3] = 0xFF;
    packet.colors[4] = 0xFF;
    packet.colors[5] = 0xFF;
    packet.colors[6] = 0xFF;
    packet.colors[7] = 0xFF;
    packet.owner = arg0;
    packet.mode = arg0->unique_id;
    packet.enabled = 1;
    packet.position = D_800A5480;
    packet.field54 = 8;
    packet.field56 = 0x1F;
    func_15157010((s32)&packet, 0, 1.0f, 0, 0, 0, arg1, arg2);
    {
        Game203E20SpawnWork work;
        void *object;
        s32 amount;

        work.payload.owner = arg0;
        work.variant = *(s32 *)D_800AB250;
        work.payload.mode = arg0->unique_id;
        work.payload.fieldC = 8;
        work.payload.fieldE = 0x1F;
        work.payload.weight = func_150859AC(0, 6);
        state = func_1509B570(0x83);
        if (state != 0) {
            amount = ((s32 *)state)[25] + 1;
            if (amount == 0xFF) {
                work.payload.weight += 100;
            } else if (amount == 0) {
                work.payload.weight = 0;
            } else if (amount < 3) {
                s32 scaled = work.payload.weight * amount;

                work.payload.weight = scaled / 3;
            }
        } else {
            work.payload.weight = 0;
        }
        object = func_150CFF10(0x63, (u8 *)&work, 0x96, 0x10, 3, 1, arg1, arg2);
        if (object != 0) {
            func_10022EC0(((GameFD1D0TextCursor *)((TimedEffect *)object + 1))->state, &work.payload, 0x10);
        }
    }
}

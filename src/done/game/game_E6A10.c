#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_E6A10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

extern f32 D_8009FDD4;
extern f32 D_8009FDD8;
extern f32 D_8009FDDC;
extern f32 D_800BE9A4;

s32 func_150B9560(void *arg0) {
    f32 *p = (f32 *)((u8 *)arg0 + 0x110);
    f32 scale;

    if (*(s16 *)((u8 *)arg0 + 0x1C) < 0x50) {
        *p += D_8009FDD4 * D_800BE9A4;
        *(f32 *)((u8 *)arg0 + 0x38) -= *p;
    }
    if (*(s16 *)((u8 *)arg0 + 0x1C) >= 0x73) {
        scale = D_8009FDD8;
        *(f32 *)((u8 *)arg0 + 0x2C) *= scale;
        *(f32 *)((u8 *)arg0 + 0x30) *= scale;
    } else if (*(s16 *)((u8 *)arg0 + 0x1C) < 0x41) {
        *(f32 *)((u8 *)arg0 + 0x30) += D_8009FDDC;
    }
    return 1;
}
typedef struct GameE6A10Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
    u8 pad29[0x33];
    s8 field_5C;
} GameE6A10Object;

s32 func_150B95FC(GameE6A10Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x20) {
        arg0->field_5C = value * 8;
    }

    return 1;
}
s32 func_150B961C(GameE6A10Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x40) {
        arg0->field_28 = value * 4;
    }

    return 1;
}
typedef struct GameE6A10Splash {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    f32 radius;
    u8 pad14[0xC];
    Vec3f position;
    u8 pad2C[0xC];
    Vec3f origin;
    Vec3f velocity;
    u8 pad50[0x10];
    s32 flags;
    s16 field64;
    u8 pad66[0xB];
    u8 field71;
    u8 pad72;
    u8 field73;
    u8 pad74;
    u8 field75;
    u8 pad76[2];
    u8 field78;
    u8 pad79[0x97];
    f32 floorY;
    u8 field114[0x14];
    s32 field128;
    u8 pad12C[0x20];
    s32 field14C;
    u8 pad150[0x18];
    s32 field168;
} GameE6A10Splash;
typedef struct GameE6A10Target {
    s32 active;
    u8 pad04[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 state;
    f32 speed;
    u8 pad40[0x36];
    u16 yaw;
} GameE6A10Target;
typedef struct GameE6A10Descriptor {
    u8 kind;
    u8 field01;
    s16 mode;
    s16 lifetime;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 scale14;
    f32 scale18;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    u8 pad48[8];
    s32 field50;
    s16 field54;
    s16 field56;
} GameE6A10Descriptor;
typedef struct GameE6A10Particle {
    u8 pad000[0x128];
    f32 field128[2];
} GameE6A10Particle;
typedef struct GameE6A10Burst {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, pad3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, pad57;
    s32 field58, field5C;
    s32 flags[7];
    u8 field7C, field7D, pad7E[2];
    s16 field80, field82;
    s32 field84;
} GameE6A10Burst;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_10022EC0(void *, const void *, u32);
s32 func_15046C80(f32 *, u16, f32, void *);
void *func_15083E90(u8);
f32 func_150ADA68(void);
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
void func_15151A38(GameE6A10Burst *, u8, s32);
extern GameE6A10Target *D_80088720;
extern Vec3f D_80088724;
extern GameE6A10Target *D_80088730;
extern s32 D_80088740;
extern f32 D_8009FDE0;
extern f32 D_8009FDEC;
extern f32 D_8009FDF0;
extern f32 D_8009FDF4;
extern f32 D_8009FDF8;
extern f32 D_8009FDFC;
extern u8 D_800A4AA0[];

s32 func_150B963C(GameE6A10Splash *arg0) {
    f32 distance;
    f32 z;
    f32 y;
    f32 x;
    f32 sine;
    f32 cosine;
    Vec3f probe;

    if (D_80088730 == NULL || D_80088730->active == 0 || D_80088730->state != 1) {
        D_80088730 = func_15083E90(1);
    }
    if (D_80088730 != NULL) {
        x = D_80088730->position.x;
        y = D_80088730->position.y;
        z = D_80088730->position.z;
        distance = (arg0->origin.x - x) * (arg0->origin.x - x) + (arg0->origin.y - y) * (arg0->origin.y - y) +
                   (arg0->origin.z - z) * (arg0->origin.z - z);
        if (distance < arg0->radius * arg0->radius + D_8009FDE0) {
            if (D_80088730->speed > 15.0f && (func_150ADA20() & 1)) {
                // RULE-EXCEPTION: block-scope externs, these declarations open a -g3 block here; declared at file scope
                // 0x150B9870 is `beqz` with `li t2,25` in its delay slot, not `beqzl` with `addiu a0,sp,116` (630)
                extern f32 D_8009FDE4;
                extern f32 D_8009FDE8;

                sine = func_151423D8(D_80088730->yaw >> 8);
                cosine = func_151423D8((D_80088730->yaw >> 8) + 0x40);
                arg0->field71 = 1;
                arg0->flags |= 0x7D;
                arg0->field73 = 1;
                arg0->field75 = 1;
                arg0->field78 = 0;
                arg0->velocity.x = D_80088730->speed * sine * D_8009FDE4;
                arg0->velocity.y = func_150ADA68() * 15.0f + 10.0f;
                arg0->velocity.z = D_80088730->speed * cosine * D_8009FDE8;
                arg0->field64 = 0x12C;
                arg0->flags |= 0x80;
                arg0->position.x = 0.0f;
                arg0->position.y = 0.0f;
                arg0->position.z = 0.0f;
                return 1;
            }
            probe.x = arg0->origin.x;
            probe.y = arg0->origin.y + 100.0f;
            probe.z = arg0->origin.z;
            if (func_15046C80(&probe.x, 0, arg0->origin.y - 2000.0f, &arg0->floorY) != 0) {
                probe.y = arg0->floorY;
                {
                GameE6A10Descriptor descriptor;
                GameE6A10Particle *object;
                f32 rate;

                descriptor.field54 = 0x19;
                descriptor.field56 = 0xA;
                descriptor.kind = 4;
                descriptor.field01 = 0;
                descriptor.mode = 0x3B02;
                descriptor.lifetime = (func_150ADA20() % 31U) + 0x28;
                descriptor.field08 = 0;
                descriptor.field0C = 0;
                descriptor.color[0] = 0xFF;
                descriptor.color[1] = 0xFF;
                descriptor.color[2] = 0xFF;
                descriptor.color[3] = 0xFF;
                descriptor.scale14 = descriptor.scale18 = (func_150ADA68() * 25.0f + 25.0f) * D_8009FDEC;
                descriptor.position = probe;
                descriptor.flags = 0x0C5C0001;
                descriptor.field44 = 0xFF;
                descriptor.field45 = 0xFF;
                descriptor.field46 = 0;
                descriptor.field47 = 7;
                descriptor.velocity.x = 0.0f;
                descriptor.velocity.y = 0.0f;
                descriptor.velocity.z = 0.0f;
                descriptor.acceleration.x = 0.0f;
                descriptor.acceleration.y = 0.0f;
                descriptor.acceleration.z = 0.0f;
                rate = (func_150ADA68() * 80.0f + 50.0f) * D_8009FDF0;
                descriptor.field50 = arg0->field128;
                object = func_1513D594((s32)&descriptor, (s32)D_800A4AA0, 0x18, 0, 0,
                                       (func_150ADA20() & 1) * 2 + (func_150ADA20() & 1), func_150ADA20() & 0xFF,
                                       500.0f, 500.0f, 0, (s32)arg0->field114, arg0->field14C,
                                       arg0->field168, 0, 8, arg0->field0C, arg0->field01);
                if (object != NULL) {
                    func_10022EC0(object->field128, &rate, 8);
                }
                }
            }
            {
                GameE6A10Burst burst;

                burst.position = arg0->origin;
                burst.sizeBase = 3.0f;
                burst.sizeRange = D_8009FDF4;
                burst.countBase = 6;
                burst.countRange = 6;
                burst.yawRange = 0xFF;
                burst.pitchBase = -0x40;
                burst.pitchRange = 0x1E;
                burst.yawBase = 0;
                burst.fadeBase = 3;
                burst.fadeRange = 3;
                burst.lifeBase = 0x1E;
                burst.lifeRange = 0x14;
                burst.green = 1;
                burst.enabled = 0x21;
                burst.red = 0x48;
                burst.callbacks[0] = 1;
                burst.callbacks[1] = 0;
                burst.callbacks[2] = 0;
                burst.callbacks[3] = 0;
                burst.callbacks[4] = 0;
                burst.callbacks[5] = 0;
                burst.blue = 0;
                burst.alphaBase = 0x9A;
                burst.alphaRange = 0x65;
                burst.growthBase = D_8009FDF8;
                burst.growthRange = D_8009FDFC;
                burst.speedBase = 5.0f;
                burst.speedRange = 7.0f;
                burst.field58 = arg0->field14C;
                burst.field5C = arg0->field168;
                burst.flags[0] = 0;
                burst.flags[1] = 0x220005;
                burst.flags[2] = 0x1D0600;
                burst.flags[3] = 1;
                burst.flags[4] = 0x3B;
                burst.flags[5] = 0x80;
                burst.flags[6] = 0x20;
                burst.field7C = 0;
                burst.field7D = 7;
                burst.field80 = 0xA;
                burst.field82 = 0x19;
                burst.field84 = arg0->field128;
                func_15151A38(&burst, arg0->field0C, arg0->field01);
            }
            func_10010F88(D_80088740, 25000, 0, 0, 0, arg0->origin.x, arg0->origin.y, arg0->origin.z, 1000, 4000);
            return 0;
        }
    }
    if (D_80088720 == NULL || D_80088720->active == 0 || D_80088720->state != 1) {
        D_80088720 = func_15083E90(1);
    }
    if (D_80088720 != NULL) {
        D_80088724.x = D_80088720->position.x;
        D_80088724.y = D_80088720->position.y + 50.0f;
        D_80088724.z = D_80088720->position.z;
    }
    arg0->position.x += 0.2f * (D_80088724.x - arg0->position.x);
    arg0->position.y += 0.2f * (D_80088724.y - arg0->position.y);
    arg0->position.z += 0.2f * (D_80088724.z - arg0->position.z);
    return 1;
}
typedef struct {
    u8 pad0[0x18];
    s32 field_18;
    s32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
} GameE6A10TransformCommand;

void func_15142600(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

s32 func_150B9D14(void *arg0, GameE6A10TransformCommand *arg1) {
    func_15142600(arg0, arg1->field_18, arg1->field_1C, arg1->field_2C,
        arg1->field_30, arg1->field_34, arg1->field_38, arg1->field_3C,
        arg1->field_40, arg1->field_20, arg1->field_24, arg1->field_28);
    return 1;
}

typedef struct GameE6A10SpawnPacket {
    s32 kind;
    s16 duration;
    u8 count;
    u8 pad_7;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    u8 field_14;
    u8 field_15;
    s16 pad_16;
    s32 flags;
    u8 pad_1C[8];
} GameE6A10SpawnPacket;

void func_150B9D8C(void *arg0) {
    s32 unused0;
    s32 unused1;
    GameE6A10SpawnPacket packet;
    s32 random2;

    if (*(s16 *)((u8 *)arg0 + 0x98) == -1) {
        s32 random1;
        s32 random0;

        packet.count = 4;
        packet.field_8 = 0;
        packet.field_C = 0;
        packet.kind = 0x11;
        packet.duration = 0x64;
        packet.field_10 = 0xFF;
        packet.field_11 = *(s32 *)((u8 *)arg0 + 0x90);
        packet.field_12 = 0;
        packet.field_13 = 0;
        packet.field_14 = 0;
        packet.field_15 = 0xFF;
        packet.flags = 0x30001;
        random0 = func_150ADA20();
        random1 = func_150ADA20();
        random2 = func_150ADA20();
        func_1513C4EC(&packet, 0, 2, 0, (f32) *(s16 *)((u8 *)arg0 + 0x9C),
            (f32) (*(s16 *)((u8 *)arg0 + 0xA6) + 2),
            (f32) *(s16 *)((u8 *)arg0 + 0xA0), ((f32) *(s16 *)((u8 *)arg0 + 0xA2)), ((f32) *(s16 *)((u8 *)arg0 + 0xA2)),
            random0 & 0xFF, ((random2 & 1) * 2) + (random1 & 1),
            3, 0xFF, 0, *(u8 *)((u8 *)arg0 + 0xC), *(u8 *)((u8 *)arg0 + 1));
    }
}

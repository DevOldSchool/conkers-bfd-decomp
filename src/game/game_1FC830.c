#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1FC830.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151CF380
 * - func_151CFA4C
 * - func_151D014C
 * - func_151D10E4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game1FC830RibbonOffset {
    f32 x;
    f32 z;
} Game1FC830RibbonOffset;

typedef struct Game1FC830RibbonPoint {
    Vec3f position;
    u8 padC[8];
    f32 width;
    Game1FC830RibbonOffset offset;
    f32 directionX;
    f32 directionZ;
} Game1FC830RibbonPoint;

typedef struct Game1FC830RibbonTarget {
    u8 pad0[0x1D4];
    s32 active;
} Game1FC830RibbonTarget;

void func_151D5D60(void *, s16, s32, void **, u8 *);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151CF380 */
Gfx *func_151CF380(u8 *arg0, Gfx *arg1, s16 arg2) {
    Game1FC830RibbonTarget **state;
    Vec3f next;
    Vec3f first;
    s32 index;
    s32 previous;
    Game1FC830RibbonPoint *points;
    u8 flag;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstWidth;
    f32 nextWidth;
    Game1FC830RibbonOffset nextOffset;
    Game1FC830RibbonOffset firstOffset;
    Vtx_t *vtx;

    if (*(s8 *)(arg0 + 0x2C) < 2) {
        return arg1;
    }
    state = *(Game1FC830RibbonTarget ***)(arg0 + 0x98);
    points = *(Game1FC830RibbonPoint **)(arg0 + 0x94);
    if (*state != NULL && (*state)->active == 0) {
        return arg1;
    }
    func_151D5D60(arg0 + 0x84, arg2, (arg0[0x25] * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    flag = 1;
    arg1 = func_15142C10(arg1, 0xED, 0xD2, 0x85, 0xC8, &flag);
    arg1 = func_15142B7C(arg1, 0x200005, 0x1F0600);
    arg1 = func_1513F4E4(arg1, 0x54, &flag);
    arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
    previous = *(s8 *)(arg0 + 0x2E) - 1;
    if (previous < 0) {
        previous = arg0[0x25] - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = arg0[0x25] - 1;
    }
    first = points[previous].position;
    firstWidth = points[previous].width;
    firstX = firstWidth * points[previous].directionX;
    firstZ = firstWidth * points[previous].directionZ;
    firstOffset = points[previous].offset;
    next = points[index].position;
    nextWidth = points[index].width;
    nextX = nextWidth * points[index].directionX;
    nextZ = nextWidth * points[index].directionZ;
    nextOffset = points[index].offset;
    vtx->ob[0] = first.x + firstOffset.x + firstX;
    vtx->ob[1] = first.y;
    vtx->ob[2] = first.z + firstOffset.z + firstZ;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = first.x - firstOffset.x + firstX;
    vtx->ob[1] = first.y;
    vtx->ob[2] = first.z - firstOffset.z + firstZ;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->ob[0] = next.x + nextOffset.x + nextX;
        vtx->ob[1] = next.y;
        vtx->ob[2] = next.z + nextOffset.z + nextZ;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - nextOffset.x + nextX;
        vtx->ob[1] = next.y;
        vtx->ob[2] = next.z - nextOffset.z + nextZ;
        vtx->flag = 0;
        vtx++;
        gSPVertex(arg1++, vtx - 4, 4, 0);
        gSP2Triangles(arg1++, 0, 1, 2, 0, 1, 3, 2, 0);
        previous = index;
        index--;
        if (index < 0) {
            index = arg0[0x25] - 1;
        }
        if (previous != *(s8 *)(arg0 + 0x2D)) {
            first = points[previous].position;
            next = points[index].position;
            nextWidth = points[index].width;
            nextX = nextWidth * points[index].directionX;
            nextZ = nextWidth * points[index].directionZ;
            nextOffset = points[index].offset;
            firstOffset = points[previous].offset;
        }
    } while (previous != *(s8 *)(arg0 + 0x2D));
    return arg1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151CF380 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FC830/func_151CF380.s")
void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151CF844(void *arg0, s32 arg1, u8 arg2) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    if (*(s32 *)temp_v0 != 0) {
        func_15169850(arg1, (s32) arg2, (s32) temp_v0, (s32) temp_v0 + 4, (s32) arg0);
    }
}

f32 func_150ADA68(void);
f32 func_15047D60(f32);
f32 func_15047C00(f32);
s32 func_15046C80(Vec3f *, u16, f32, Game71820Hit *);
f32 func_15144AA8(s32);
s32 func_15144B34(s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800AB020;
extern f32 D_800AB024;
extern Game71820Hit D_800D9860;

void func_151CF898(void *arg0, f32 arg1, f32 arg2) {
    void *entity;
    Vec3f position;
    f32 *camera;
    f32 yaw;
    f32 angle;
    f32 distance;
    struct {
        Vec3f position;
        f32 extra;
    } effect;
    void *result;

    entity = *(void **)((u8 *)arg0 + 0x318);
    if (entity != 0 && func_150ADA68() < D_800AB020) {
        camera = (f32 *)func_15144B34(*(u8 *)((u8 *)entity + 0x23D));
        yaw = func_15144AA8(*(u8 *)((u8 *)entity + 0x23D));
        angle = ((func_150ADA68() * 80.0f) + (yaw - 40.0f)) * D_800AB024;
        distance = func_150ADA68() * 2000.0f;
        position.x = camera[0] - (func_15047D60(angle) * distance);
        position.y = arg1;
        position.z = camera[2] - (func_15047C00(angle) * distance);
        if (func_15046C80(&position, 0, arg2, &D_800D9860) != 0) {
            position.y = D_800D9860.height;
            effect.position = position;
            effect.extra = 0.0f;
            result = func_15149130((s16)((func_150ADA20() % 131U) + 0x33), -1, 0x20, -1, 1, 0, 0x10, 0xFF, 1);
            if (result != 0) {
                func_10022EC0((u8 *)result + 0x28, &effect, 0x10);
            }
        }
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FC830/func_151CFA4C.s")

void func_151D0024(void *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = *(u8 *)((u8 *)arg0 + 0x3B);
    func_151494E0(&sp, 0x18);
}
void *func_10022EC0(void *, const void *, u32);

void func_151D0058(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    struct {
        void *object;
        u8 object_type;
        u8 pad_5;
        u16 field_6;
        f32 value;
        u8 random;
        u8 type;
        u8 pad_E[2];
        u32 pad_10;
    } packet;
    void *result;

    packet.object = arg0;
    packet.object_type = *(u8 *)((u8 *)arg0 + 0x3B);
    packet.value = (*(f32 *)((u8 *)arg0 + 0x150) +
                    *(f32 *)((u8 *)arg0 + 0x14C)) * 0.5f;
    packet.type = (u8)arg1;
    packet.random = (func_150ADA20() % 56U) + 0xC8;
    packet.field_6 = *(u16 *)((u8 *)arg0 + 0x84);
    result = func_15149130(0x12C, -1, 0x61, 4, 0, 0x31, 0x10, arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x10);
    }
}
void func_151D0128(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x28);
    if (*(u16 *)(temp_v0 + 0x84) != *(u16 *)(arg0 + 0x2E)) {
        *(s16 *)(arg0 + 0xE) = -1;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FC830/func_151D014C.s")
/* Call context: func_1516972C: unique active declaration in the allowed source */

void func_151D08F0(void *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0;
    s32 temp_v1;

    temp_v0 = (u8 *)arg0 + 0x28;
    if ((arg2 == 0) || (arg2 == 0x18)) {
        temp_v1 = *(s32 *)arg1;
        if ((temp_v1 == *(s32 *)temp_v0) ||
            (*(u8 *)(temp_v0 + 4) == *(u8 *)(arg1 + 4))) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)(arg1 + 4);
            *(u8 *)(temp_v0 + 4) = *(u8 *)(arg1 + 9);
            return;
        }
        if (*(s32 *)(arg1 + 4) == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = *(s32 *)arg1;
            *(u8 *)(temp_v0 + 4) = *(u8 *)(arg1 + 8);
        }
    }
}
typedef struct Game1FC830Emitter {
    u8 flags;
    u8 unk_01[3];
    Vec3f direction;
    Vec3i origin;
    Vec3i target;
    f32 range;
} Game1FC830Emitter;

typedef struct Game1FC830BurstConfig {
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 speedBase;
    f32 speedRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_26[2];
    f32 sizeBase;
    f32 sizeRange;
    u8 mode;
    u8 kind;
    u8 unk_32[2];
    f32 variantChance;
    u8 flag;
    u8 unk_39[3];
    f32 flagChance;
} Game1FC830BurstConfig;

typedef struct Game1FC830SprayConfig {
    Vec3f position;
    f32 magnitudeBase, magnitudeRange;
    f32 scaleBase, scaleRange;
    f32 directionBase, directionRange;
    s16 countBase, countRange;
    s16 variantBase, variantRange;
    s16 lifeBase, lifeRange;
    s16 modeBase, modeRange;
    u8 kind;
    u8 unk_35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} Game1FC830SprayConfig;

typedef struct Game1FC830SparkPacket {
    s32 flags;
    s32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    s32 unk_0C;
    s32 unk_10;
    u8 unk_14;
    u8 unk_15;
    u8 unk_16;
    u8 unk_17;
    u8 unk_18;
    u8 unk_19;
    u8 unk_1A;
    u8 unk_1B;
    u8 unk_1C;
    u8 unk_1D;
    s16 unk_1E;
    s16 unk_20;
    s16 unk_22;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    Vec3f position;
    Vec3i origin;
    Vec3f direction;
    f32 speed;
    s32 unk_58;
    s32 unk_5C;
    s8 unk_60;
    s8 unk_61;
    s8 unk_62;
    s8 unk_63;
    s8 unk_64;
    s8 unk_65;
    u8 unk_66;
    u8 unk_67;
    s16 unk_68;
    u8 unk_6A[2];
    f32 unk_6C;
} Game1FC830SparkPacket;

typedef struct Game1FC830Spark {
    u8 unk_00[0xA8];
    void *unk_A8;
} Game1FC830Spark;

void func_15145EA4(f32 **, f32 **, s32, s32);
void func_1504715C(Game71820Hit *, void *);
void func_1514FF44(void *, Game1FC830BurstConfig *, s32, u8, s32);
void func_15153CCC(void *, Game1FC830SprayConfig *, void *, u8, s32);
s32 func_1514F6E8(void *);
void func_1514F808(u8 *, f32, f32 *);
void *func_151CEAAC(void *, s32, u8, u8, s32);
extern Vec3f D_800AAF84;
extern Vec3f D_800AAF90;
extern Vec3i D_800A5480;

void func_151D09A8(Game1FC830RibbonTarget *arg0, u8 arg1, s32 arg2) {
    Vec3f position;
    Vec3f offset;
    Game71820Hit frame;
    Game1FC830Emitter emitter;

    if (arg0->active != 0) {
        {
            f32 *sources[2];
            f32 *outputs[2];

            sources[0] = &D_800AAF84.x;
            sources[1] = &D_800AAF90.x;
            outputs[0] = &position.x;
            outputs[1] = &offset.x;
            func_15145EA4(sources, outputs, arg0->active + 0x80, 2);
            offset.x -= position.x;
            offset.y -= position.y;
            offset.z -= position.z;
        }
        func_1504715C(&frame, arg0);
        emitter.flags = 0;
        emitter.direction = offset;
        emitter.origin = emitter.target = D_800A5480;
        {
            Game1FC830BurstConfig burst;

            burst.position = position;
            burst.countBase = 6;
            burst.countRange = 8;
            burst.directionBase = 0.04f;
            burst.directionRange = 0.03f;
            burst.lifeBase = 0x1E;
            burst.lifeRange = 0x1E;
            burst.speedBase = -1.4670001f;
            burst.speedRange = 0.75600004f;
            burst.alphaBase = 0x9B;
            burst.alphaRange = 0x64;
            burst.sizeBase = 403.0f;
            burst.sizeRange = 455.0f;
            burst.mode = 1;
            burst.kind = 2;
            burst.variantChance = 0.0f;
            burst.flag = 1;
            burst.flagChance = 0.0f;
            emitter.range = 750.0f;
            func_1514FF44(&emitter, &burst, (s32)&frame, arg1, arg2);
        }
        {
            Game1FC830SprayConfig spray;

            spray.position = position;
            spray.countBase = 0xF;
            spray.countRange = 8;
            spray.variantBase = 3;
            spray.variantRange = 2;
            spray.lifeBase = 0x1E;
            spray.lifeRange = 0x19;
            spray.modeBase = 0x9B;
            spray.modeRange = 0x64;
            spray.chance = 0.0f;
            spray.field3C = 0x10;
            spray.field3E = 0xF;
            spray.field40 = 0;
            spray.kind = 2;
            /* RULE-EXCEPTION: same-value store, the reference stores 750.0f to emitter.range again at 0x151D0C78 (swc1 $fs1,0x1A8($sp)); dropping it scores 1021 */
            emitter.range = 750.0f;
            spray.magnitudeBase = 10.0f;
            spray.magnitudeRange = 25.0f;
            spray.scaleBase = 1.253f;
            spray.scaleRange = 0.823f;
            spray.directionBase = 0.035f;
            spray.directionRange = 0.031999998f;
            func_15153CCC(&emitter, &spray, &frame, arg1, arg2);
        }
        if (func_1514F6E8(&emitter) != 0) {
            s32 count;
            Game1FC830SparkPacket packet;
            f32 spread;
            Game1FC830Spark *result;

            emitter.range = 1000.0f;
            count = func_150ADA20() % 6U + 5;
            packet.unk_1D = 0x3E;
            packet.unk_08 = 0x2203;
            packet.flags = 0x200005;
            packet.unk_04 = 0;
            packet.unk_0C = 0;
            packet.unk_10 = 0;
            packet.unk_14 = 0;
            packet.unk_15 = 0;
            packet.unk_16 = 0;
            packet.unk_17 = 0xFF;
            packet.unk_18 = 0;
            packet.unk_19 = 0;
            packet.unk_1A = 0;
            packet.unk_1B = 0;
            packet.unk_1C = 0xFF;
            packet.position = position;
            packet.origin = D_800A5480;
            packet.unk_22 = 1;
            packet.unk_58 = 0xC007;
            packet.unk_24 = 1.0f;
            packet.unk_0A = func_150ADA20() % 11U + 0x28;
            packet.unk_1E = 1;
            packet.unk_20 = 0xFF;
            packet.unk_60 = 6;
            packet.unk_61 = 8;
            packet.unk_64 = -1;
            packet.unk_62 = -1;
            packet.unk_63 = -1;
            packet.unk_65 = 0xB;
            packet.unk_5C = 0;
            packet.unk_66 = 0xFF;
            packet.unk_68 = 0;
            packet.unk_2C = 0.0f;
            packet.unk_28 = 0.0f;
            packet.unk_6C = 10000.0f;
            while (count != 0) {
                spread = func_150ADA68() * 0.04f + 0.049999997f;
                func_1514F808((u8 *)&emitter, spread, &packet.direction.x);
                packet.speed = func_150ADA68() * 1.34f + -2.329f;
                result = func_15130280(&packet, 1, NULL, 4, arg1, arg2);
                if (result != NULL) {
                    result->unk_A8 = func_151CEAAC(NULL, (s32)result, 0, arg1, arg2);
                }
                count--;
            }
        }
    }
}
void func_151D0ED8(void *arg0) {
    void **field_A8 = (void **)((u8 *)arg0 + 0xA8);

    if (*field_A8 != 0) {
        func_1516972C((void *)*field_A8);
    }
}

void func_151D0F08(void *arg0) {
    func_151D0ED8(*(void **)&arg0);
    func_1513173C(arg0);
}
void func_151D0F34(void *arg0) {
    func_151D0ED8(arg0);
    func_1513175C(arg0);
}

typedef s32 (*Game1FC830PositionCallback)(void *, Vec3i *);
extern Game1FC830PositionCallback D_8008FC30[];
extern Vec3i D_800A5480;

typedef struct Game1FC830ParticlePacket {
    void *object;
    u8 object_type;
    u8 pad5[3];
    s32 field_08;
    Vec3i position;
    Vec3i callback_position;
    Vec3i default_position;
    f32 field_30;
    u8 type;
    u8 pad35[3];
    u8 tail_pad[4];
} Game1FC830ParticlePacket;

void func_151D0F60(void *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Game1FC830ParticlePacket packet;
    register void *result;

    packet.object = arg0;
    packet.object_type = *(u8 *)((u8 *)arg0 + 0x3B);
    packet.field_08 = 0;
    if (D_8008FC30[arg1](arg0, &packet.callback_position) == 0) {
        packet.callback_position = D_800A5480;
    }
    packet.position = packet.callback_position;
    packet.default_position = D_800A5480;
    packet.field_30 = 0.0f;
    packet.type = arg1;
    result = func_15149130(0x12C, -1, 0x5F, -1, 0, 0x48, 0x38, arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x38);
    }
}
s32 func_151D1074(void *arg0, void *arg1) {
    *(f32 *)((u8 *)arg1 + 0) = (f32) *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg1 + 4) = (f32) (*(f32 *)((u8 *)arg0 + 0x180) + 8.0f);
    *(f32 *)((u8 *)arg1 + 8) = (f32) *(f32 *)((u8 *)arg0 + 0x1C);
    return 1;
}
s32 func_151D10E4(s32 arg0, s32 arg1, u8 arg2);

void func_151D10A4(s32 arg0, s32 arg1) {
    func_151D10E4(arg0, arg1, 0);
}
void func_151D10C4(s32 arg0, s32 arg1) {
    func_151D10E4(arg0, arg1, 1);
}
typedef struct {
    u8 pad_0[0x1D4];
    s32 field_1D4;
} Game1FC830State;

void func_15143134(f32 *, f32 *, s32);
extern f32 D_800AAF9C[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151D10E4 CURRENT (845) */
s32 func_151D10E4(s32 arg0, s32 arg1, u8 arg2) {
    s32 temp_v0;

    temp_v0 = *(s32 *)((u8 *)arg0 + 0x1D4);
    if (temp_v0 == 0) {
        return 0;
    }
    func_15143134((f32 *)((u8 *)D_800AAF9C + (arg2 * 0xC)), (f32 *)arg1, temp_v0);
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151D10E4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1FC830/func_151D10E4.s")
s32 func_1510F8CC(s32);
void func_151D13E0();
void func_151D1448(u8 *);

void func_151D1138(void *arg0) {
    Game1FC830ParticlePacket *packet;
    void *actor;
    u8 failed;
    s32 mode;

    packet = (Game1FC830ParticlePacket *)((u8 *)arg0 + 0x28);
    actor = packet->object;
    failed = 0;
    if (*(s32 *)actor == 0 || packet->object_type != *((u8 *)actor + 0x3B)) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        return;
    }
    packet->position = packet->callback_position;
    if (D_8008FC30[packet->type](actor, &packet->callback_position) == 0) {
        failed = 1;
        packet->callback_position = packet->position;
    }
    *(f32 *)&packet->default_position.x = *(f32 *)&packet->callback_position.x - *(f32 *)&packet->position.x;
    *(f32 *)&packet->default_position.y = *(f32 *)&packet->callback_position.y - *(f32 *)&packet->position.y;
    *(f32 *)&packet->default_position.z = *(f32 *)&packet->callback_position.z - *(f32 *)&packet->position.z;
    packet->field_30 = func_15143E64(&packet->default_position);
    mode = func_1510F8CC(*(s32 *)((u8 *)actor + 0x184));
    if (packet->field_30 > 300.0f || packet->field_30 <= 0.0f ||
        *(f32 *)((u8 *)actor + 0x28) != 0.0f || *((u8 *)actor + 0xAD) != 0 ||
        mode == 5 || mode == 6 || mode == 9 || mode == 13 || mode == 14) {
        failed = 1;
    }
    if (failed != 0) {
        func_151D13E0(arg0);
        return;
    }
    if (packet->field_08 == 0) {
        func_151D1448(arg0);
    }
}

void func_151D1328(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, (s32) arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void func_151D13E0();

void func_151D1368() {
    func_151D13E0();
}

void func_151D1388(void *arg0) {
    func_151D1368(arg0);
    func_1514933C(arg0);
}

void func_151D13B4(void *arg0) {
    func_151D1368(arg0);
    func_15149368(arg0);
}
typedef struct Game1FC830ActorState {
    s32 active;
} Game1FC830ActorState;

typedef struct Game1FC830Actor {
    u8 pad0[0x1C];
    s16 timer;
    u16 flags;
    u8 pad20[0x10];
    s8 mode;
    u8 pad31[0x67];
    Game1FC830ActorState * volatile state;
} Game1FC830Actor;

typedef struct Game1FC830ActorLink {
    u8 pad0[8];
    Game1FC830Actor *actor;
} Game1FC830ActorLink;

typedef struct Game1FC830ActorContext {
    u8 pad0[0x28];
    Game1FC830ActorLink link;
} Game1FC830ActorContext;

void func_151D13E0(Game1FC830ActorContext *arg0) {
    Game1FC830ActorState *temp_v1;
    Game1FC830ActorLink *temp_v0;
    s32 temp_t3;

    temp_v0 = &arg0->link;
    if (temp_v0->actor != 0) {
        temp_t3 = 0x28;
        temp_v1 = temp_v0->actor->state;
        temp_v0->actor->mode = 0;
        temp_v0->actor->flags &= 0xFFFD;
        temp_v0->actor->flags |= 8;
        temp_v0->actor->flags |= 1;
        temp_v0->actor->timer = temp_t3;
        temp_v1->active = 0;
        temp_v0->actor = 0;
    }
}
extern s32 D_80082FA0;
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void func_151D1448(u8 *arg0) {
    u8 *link;
    struct {
        Vec3i position;
        s16 type;
        s16 subtype;
        s32 mode;
        u8 flag;
        u8 value;
        u8 pad_16[2];
        s32 reserved;
        u8 *object;
        f32 zero;
        u8 color;
        u8 pad_25[3];
        f32 range;
        f32 width;
        f32 height;
        f32 extent;
        f32 source_value;
    } packet;
    u8 *state;
    u8 *result;

    link = arg0 + 0x28;
    state = *(u8 **)link;
    packet.object = arg0;
    packet.color = 0xFF;
    packet.zero = 0.0f;
    if (state[4] == 0x25) {
        packet.range = 800.0f;
        packet.width = 36.0f;
        packet.height = 50.0f;
        packet.extent = 200.0f;
    } else {
        if (D_80082FA0 > 0) {
            packet.range = 260.0f;
        } else {
            packet.range = 500.0f;
        }
        packet.width = 40.0f;
        packet.height = 40.0f;
        packet.extent = 180.0f;
    }
    packet.source_value = *(f32 *)(*(u8 **)link + 0x14C);
    packet.value = 0x19;
    packet.position = *(Vec3i *)(link + 0x18);
    packet.type = 0x12C;
    packet.subtype = 0x36;
    packet.mode = 0x13;
    packet.flag = 6;
    packet.reserved = 0;
    result = func_15147A80(&packet, (void *)0x20, 0x28, 0, 0x11, 0x12, 0, 0, 0, arg0[0xC], arg0[1]);
    if (result != 0) {
        func_10022EC0(*(void **)(result + 0x98), &packet.object, 0x20);
        *(u8 **)(link + 8) = result;
    }
}

/*
 * This unit's complete .data section, 0x8008FC30-0x8008FC3C plus end-of-object padding to 0x8008FC40.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1FC830PositionCallback D_8008FC30[] = {
    (Game1FC830PositionCallback)func_151D1074,
    (Game1FC830PositionCallback)func_151D10A4,
    (Game1FC830PositionCallback)func_151D10C4,
};

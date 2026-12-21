#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1FC830.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151D014C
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

typedef struct Game1FC830Ribbon {
    u8 unk_00[0x25];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x55];
    u8 unk_84[0x10];
    Game1FC830RibbonPoint *points;
    Game1FC830RibbonTarget **target;
} Game1FC830Ribbon;

Gfx *func_151CF380(Game1FC830Ribbon *arg0, Gfx *arg1, s16 arg2) {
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

    if (arg0->count < 2) {
        return arg1;
    }
    state = arg0->target;
    points = arg0->points;
    if (*state != NULL && (*state)->active == 0) {
        return arg1;
    }
    func_151D5D60(arg0->unk_84, arg2, (arg0->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    flag = 1;
    arg1 = func_15142C10(arg1, 0xED, 0xD2, 0x85, 0xC8, &flag);
    arg1 = func_15142B7C(arg1, 0x200005, 0x1F0600);
    arg1 = func_1513F4E4(arg1, 0x54, &flag);
    arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
    previous = arg0->head - 1;
    if (previous < 0) {
        previous = arg0->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = arg0->capacity - 1;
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
            index = arg0->capacity - 1;
        }
        if (previous != arg0->tail) {
            // RULE-EXCEPTION: compiler-deleted, nothing after the pre-loop vertices reads first or firstOffset, so this in-loop refresh of both is dead; without first the score is 6026, without firstOffset 4856, without both 7422 (frame 0x90 not 0xa0)
            first = points[previous].position;
            // RULE-EXCEPTION: compiler-deleted, dead recompute whose loads end the uopt block after nextZ, giving the reference frame 0xa0 (two temp words) and its address registers; without it the frame is 0x98 (score 1059); a firstWidth/firstX/firstZ triple also scores 0
            firstX = points[previous].width * points[previous].directionX;
            // RULE-EXCEPTION: compiler-deleted, second half of the dead recompute above; without it the frame is 0x98 (score 1059)
            firstZ = points[previous].width * points[previous].directionZ;
            next = points[index].position;
            nextWidth = points[index].width;
            nextX = nextWidth * points[index].directionX;
            nextZ = nextWidth * points[index].directionZ;
            nextOffset = points[index].offset;
            firstOffset = points[previous].offset;
        }
    } while (previous != arg0->tail);
    return arg1;
}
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
typedef struct Game1FC830ImpactOwner {
    u8 unk_00[0x14];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 kind;
    u8 unk_3C[0x110];
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0x80];
    void *unk_1D4;
} Game1FC830ImpactOwner;

typedef struct Game1FC830ImpactParticle {
    f32 scale[4];
    Vec3f angles;
    f32 unk_1C[3];
    Vec3f position;
    f32 motion[7];
    u32 flags;
    s16 life;
    s16 resource;
    u8 mode;
    u8 unk_59[3];
    s32 surface;
    u8 values[12];
    void *owner;
    u8 ownerKind;
    u8 unk_71;
    s16 unk_72;
    s16 unk_74;
    u8 unk_76[6];
} Game1FC830ImpactParticle;

typedef struct Game1FC830ImpactSpray {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, unk_3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, unk_57;
    s32 words58[9];
    u8 bytes7C[4];
    s16 unk_80, unk_82;
    s32 unk_84;
} Game1FC830ImpactSpray;

typedef struct Game1FC830ImpactBurst {
    s32 countBase, countRange;
    Vec3f origin;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 maxDistance;
    f32 sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    u8 kind;
} Game1FC830ImpactBurst;

typedef struct Game1FC830ImpactResources {
    s32 ids[7];
} Game1FC830ImpactResources;

void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15143134(f32 *, f32 *, s32);
void func_15143794(s16, s16, f32, void *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_15151A38(Game1FC830ImpactSpray *, u8, s32);
void func_15150D1C(Game1FC830ImpactBurst *, u8, s32);
void func_1504715C(Game71820Hit *, void *);
void func_151A9834(f32 *, f32, f32, f32 *, s32, u8, s32, u8, s32);
extern f32 D_800AAEEC[][3];
extern Game1FC830ImpactResources D_800AAF40;

void func_151CFA4C(Game1FC830ImpactOwner *arg0, u8 arg1, s32 arg2) {
    Vec3f angles;
    Vec3f position;
    Vec3f first;
    Vec3f second;

    position.x = arg0->position.x;
    position.y = arg0->position.y + 200.0f;
    position.z = arg0->position.z;
    if (arg0->unk_1D4) {
        func_1503F404((s32)arg0->unk_1D4, (s32)&first.x, (s32)&first.y, (s32)&first.z,
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z, (s32)&second.x,
                      (s32)&second.y, (s32)&second.z);
        {
            Game1FC830ImpactParticle particle;
            Game1FC830ImpactResources resources;
            u8 i;

            resources = D_800AAF40;
            particle.scale[0] = 1.0f;
            particle.scale[1] = 0.64900005f;
            particle.scale[3] = (arg0->unk_14C + arg0->unk_150) * 0.5f;
            particle.scale[2] = particle.scale[3];
            particle.angles = angles;
            particle.unk_1C[0] = 1.0f;
            particle.unk_1C[1] = 0.0f;
            particle.unk_1C[2] = 1.0f;
            particle.motion[4] = 0.0f;
            particle.mode = 0;
            particle.surface = 0;
            particle.values[0] = 0xFF;
            particle.values[2] = 0;
            particle.values[4] = 0;
            particle.values[5] = 0;
            particle.values[6] = 0;
            particle.values[7] = 0;
            particle.values[10] = 1;
            particle.owner = arg0;
            particle.ownerKind = arg0->kind;
            particle.unk_72 = 0xC;
            particle.unk_74 = 0x15;
            particle.flags = 0x39E9;
            particle.values[1] = 0xD;
            particle.values[8] = 2;
            particle.values[3] = 7;
            for (i = 0; i < 7; i++) {
                particle.resource = resources.ids[i];
                func_15143134(D_800AAEEC[i], &particle.position.x, (s32)arg0->unk_1D4);
                func_15143794(func_150ADA20() & 0xFF, func_150ADA20() % 25 - 0x40,
                              func_150ADA68() * 11.45f + 16.93f, particle.motion);
                particle.motion[3] = func_150ADA68() * 19.752f + -9.876f;
                particle.motion[5] = func_150ADA68() * 19.752f + -9.876f;
                particle.motion[6] = func_150ADA68() * 0.518f + -1.539f;
                particle.life = func_150ADA20() % 101 + 100;
                func_15132A4C(&particle, 3, 0xFF, 0, arg1, arg2);
            }
        }
        {
            Game1FC830ImpactSpray spray;

            spray.position = position;
            spray.sizeBase = 8.0f;
            spray.sizeRange = 13.0f;
            spray.growthBase = 0.8f;
            spray.growthRange = 0.4f;
            spray.speedBase = 23.0f;
            spray.speedRange = 7.0f;
            spray.countBase = 0xD;
            spray.countRange = 6;
            spray.yawBase = 0;
            spray.yawRange = 0xFF;
            spray.pitchBase = -0x40;
            spray.pitchRange = 0x32;
            spray.fadeBase = 3;
            spray.fadeRange = 2;
            spray.lifeBase = 0x28;
            spray.lifeRange = 0x19;
            spray.green = 9;
            spray.enabled = 1;
            spray.red = 0x48;
            spray.callbacks[0] = 1;
            spray.callbacks[1] = 0;
            spray.callbacks[2] = 0;
            spray.callbacks[3] = 0;
            spray.callbacks[4] = 0;
            spray.callbacks[5] = 0;
            spray.blue = 0;
            spray.alphaBase = 0x96;
            spray.alphaRange = 0x69;
            spray.words58[0] = 3;
            spray.words58[1] = 0xFF;
            spray.words58[2] = 0;
            spray.words58[3] = 0x220005;
            spray.words58[4] = 0x1D0600;
            spray.words58[5] = 3;
            spray.words58[6] = 0x3B;
            spray.words58[7] = 0x80;
            spray.words58[8] = 0x20;
            spray.bytes7C[0] = 0;
            spray.bytes7C[1] = 7;
            spray.unk_80 = 0xA;
            spray.unk_82 = 0x19;
            func_15151A38(&spray, arg1, arg2);
        }
        {
            Game1FC830ImpactBurst burst;

            burst.countBase = 0xF;
            burst.countRange = 6;
            burst.origin = position;
            burst.angleBase = 0;
            burst.angleRange = 0xFF;
            burst.pitchBase = -0x1D;
            burst.pitchRange = 0x28;
            burst.lifeBase = 0x78;
            burst.lifeRange = 0x78;
            burst.kind = 2;
            burst.maxDistance = 375.0f;
            burst.sizeBase = 20.0f;
            burst.sizeRange = 40.0f;
            func_15150D1C(&burst, arg1, arg2);
        }
        {
            Game71820Hit hit;
            u8 mode;

            func_1504715C(&hit, arg0);
            mode = 2;
            func_151A9834(&position.x, position.y - 2000.0f, 200.0f, &hit.height, (func_150ADA20() & 3) + 7, 0,
                          (s32)&mode, arg1, arg2);
        }
    }
}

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
typedef struct Game1FC830ArcOwner {
    s32 active;
    u8 unk_4[0x37];
    u8 unk_3B;
    u8 unk_3C[0x198];
    f32 (*matrices)[4][4];
} Game1FC830ArcOwner;

typedef struct Game1FC830ArcState {
    Game1FC830ArcOwner *owner;
    u8 id;
    u8 unk_5[0x3];
    f32 width;
    u8 alpha;
    u8 kind;
} Game1FC830ArcState;

typedef struct Game1FC830Arc {
    u8 unk_0[0xE];
    s16 unk_E;
    u8 unk_10[0x4];
    u8 buffers[0x14];
    Game1FC830ArcState state;
} Game1FC830Arc;

Gfx *func_15142E24(Gfx *, u8 *, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
extern u8 D_80091154[];
extern f32 D_800AAF5C[][3];
extern f32 D_800AAF74;
extern u8 D_800AAF80[];
extern f32 D_800AB050;
extern f32 D_800AB054;
extern f32 D_800AB058;
extern f32 D_800AB05C;
extern f32 D_800AB060;
extern f32 D_800AB064;
extern f32 D_800AB068;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151D014C CURRENT (13614) */
Gfx *func_151D014C(Gfx *arg0, Game1FC830Arc *arg1, s16 arg2) {
    Game1FC830ArcOwner *owner;
    Vtx_t *vtx;
    Game1FC830ArcState *state;
    u8 flag;
    f32 lenSq;
    f32 k;
    f32 angle;
    f32 nextAngle;
    Vec3f side;
    f32 texV;
    Vec3f start;
    Vec3f end;
    Vec3f dir;
    f32 nextTexV;
    f32 dx;
    f32 dy;
    Vec3f pos;
    f32 dz;
    f32 distance;
    f32 length;
    f32 wobble;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    f32 sx;
    f32 sy;
    f32 sz;
    s32 i;
    Vec3f *camera;
    f32 k1;
    f32 k2;
    s32 v;

    owner = arg1->state.owner;
    state = &arg1->state;
    if (owner->active == 0 || owner->unk_3B != state->id) {
        arg1->unk_E = -1;
        return arg0;
    }
    if (owner->matrices == NULL) {
        return arg0;
    }
    func_151D5D60(arg1->buffers, arg2, 28 * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return arg0;
    }
    flag = 1;
    func_15143134(D_800AAF5C[state->kind], &start.x, (s32)&owner->matrices[2]);
    func_15143134(&D_800AAF74, &end.x, (s32)&owner->matrices[D_800AAF80[state->kind]]);
    camera = (Vec3f *)func_15144B34(arg2);
    arg0 = func_15142B7C(arg0, 0x200005, 0x60600);
    arg0 = func_15142E24(arg0, D_80091154, 0, 0, 0, 0, 0x7F, 0, 0, &flag, 3);
    arg0 = func_1513F4E4(arg0, 0x3B, &flag);
    arg0 = func_15142C10(arg0, 0xFF, 0xFF, 0xFF, state->alpha, &flag);
    arg0 = func_15142FBC(arg0, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &flag);
    dir.x = end.x - start.x;
    dir.y = end.y - start.y;
    dir.z = end.z - start.z;
    length = func_15143E64(&dir);
    dx = dir.x * 0.5f + start.x - camera->x;
    dy = dir.y * 0.5f + start.y - camera->y;
    dz = dir.z * 0.5f + start.z - camera->z;
    nx = dir.y * dz - dy * dir.z;
    ny = dir.z * dx - dz * dir.x;
    nz = dir.x * dy - dx * dir.y;
    lenSq = nx * nx + ny * ny + nz * nz;
    if (lenSq == 0.0f) {
        side.x = 0.0f;
        side.y = 0.0f;
        side.z = 0.0f;
    } else {
        k = 35.0f * state->width / sqrtf(lenSq);
        side.x = nx * k;
        side.y = ny * k;
        side.z = nz * k;
    }
    stepX = dir.x * D_800AB050;
    stepY = dir.y * D_800AB050;
    stepZ = dir.z * D_800AB050;
    if (length < 20.0f) {
        wobble = 0.0f;
    } else if (length < 70.0f) {
        wobble = (length - 20.0f) * D_800AB054 * D_800AB058;
    } else {
        wobble = D_800AB05C;
    }
    pos = start;
    distance = 0.0f;
    angle = 0.0f;
    texV = 0.0f;
    for (i = 0; i != 6; i++) {
        k1 = 1.0f - func_15047D60(angle) * wobble;
        sx = side.x * k1;
        vtx->ob[0] = sx + pos.x;
        vtx->ob[1] = side.y * k1 + pos.y;
        vtx->ob[2] = side.z * k1 + pos.z;
        v = texV;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = 0xFF;
        vtx->tc[0] = 0;
        vtx->tc[1] = v;
        vtx++;
        vtx->ob[0] = pos.x - sx;
        vtx->ob[1] = pos.y - side.y * k1;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = 0xFF;
        vtx->tc[0] = 0x7C0;
        vtx->tc[1] = v;
        vtx->ob[2] = pos.z - side.z * k1;
        vtx++;
        nextAngle = angle + D_800AB060;
        k2 = 1.0f - func_15047D60(nextAngle) * wobble;
        sx = side.x * k2;
        vtx->ob[0] = pos.x + stepX - sx;
        sy = side.y * k2;
        vtx->ob[1] = pos.y + stepY - sy;
        sz = side.z * k2;
        vtx->ob[2] = pos.z + stepZ - sz;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = 0xFF;
        vtx->tc[0] = 0x7C0;
        nextTexV = texV + D_800AB064;
        v = nextTexV;
        vtx->tc[1] = v;
        vtx++;
        vtx->ob[0] = pos.x + stepX + sx;
        vtx->ob[1] = pos.y + stepY + sy;
        vtx->ob[2] = pos.z + stepZ + sz;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = 0xFF;
        vtx->tc[0] = 0;
        vtx->tc[1] = v;
        vtx++;
        gSPVertex(arg0++, vtx - 4, 4, 0);
        gSP2Triangles(arg0++, 0, 1, 2, 0, 1, 3, 2, 0);
        angle = nextAngle;
        texV = nextTexV;
        pos.x += stepX;
        pos.y += stepY;
        pos.z += stepZ;
        distance += D_800AB068;
    }
    return arg0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151D014C */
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
void func_15143134(f32 *, f32 *, s32);
extern Vec3f D_800AAF9C[];

s32 func_151D10E4(s32 arg0, s32 arg1, u8 arg2) {
    if (((Game1FC830ImpactOwner *)arg0)->unk_1D4 == NULL) {
        return 0;
    }
    func_15143134(&D_800AAF9C[arg2].x, (f32 *)arg1, (s32)((Game1FC830ImpactOwner *)arg0)->unk_1D4);
    return 1;
}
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

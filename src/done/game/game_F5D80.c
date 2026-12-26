#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_view.h"
#include "game_collision.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F5D80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_composite_effect.md
 */

/* The cross-section of a ring effect: five (along, lift) pairs, which func_150C8DB8 scales by the
 * effect's size. It reaches them through D_80088820 = { 5, D_800A0500 }.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_800A0500[5][2] = {
    { 0.0f, 0.0f }, { -1.0f, 3.0f }, { -3.0f, 5.0f }, { -8.0f, 5.0f }, { -18.0f, 0.0f },
};

void *memcpy(void *, const void *, u32);
f32 func_15047D60(f32);
f32 func_15047C00(f32);

typedef struct GameF5D80RingVertexPair {
    Vtx_t v[2];
} GameF5D80RingVertexPair;

typedef struct GameF5D80RadialDesc {
    Vec3f position;
    u8 flags;
    s8 checkCallback;
    u8 pad0E[2];
    f32 speed;
    s32 segments;
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 pad22[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 pad2E[2];
} GameF5D80RadialDesc;

typedef struct GameF5D80RadialEffect {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 flags;
    s8 checkCallback;
    u8 pad1E[2];
    f32 speed;
    s32 segments;
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 pad32[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 pad3E[2];
    f32 size, radius, spacing;
    s16 duration;
    u8 pad4E[2];
    f32 pending;
    Vtx_t *vertices[2];
    u8 unk_05C[0x304];
    f32 (*unk_360)[2];
    void *unk_364;
    f32 unk_368[1][2];
} GameF5D80RadialEffect;

void *func_150C88D0(GameF5D80RadialDesc *arg0, s32 arg1, u8 arg2, s32 group) {
    GameF5D80RadialEffect *effect;
    s32 index;

    effect = effect_create(0x31, group,
                           arg1 + arg0->segments * sizeof(f32[2]) +
                               arg0->segments * 5 * sizeof(GameF5D80RingVertexPair) + 0x408,
                           1, arg2, 1);
    if (effect == NULL) {
        return NULL;
    }
    memcpy(&effect->x, arg0, sizeof(GameF5D80RadialDesc));
    effect->unk_360 = effect->unk_368;
    effect->vertices[0] = (Vtx_t *)&effect->unk_368[arg0->segments];
    effect->vertices[1] = (Vtx_t *)&effect->unk_368[arg0->segments] + 5 + arg0->segments * 5;
    effect->unk_364 = (GameF5D80RingVertexPair *)&effect->unk_368[arg0->segments] + 5 + arg0->segments * 5;
    effect->size = 0.0f;
    effect->radius = 0.0f;
    effect->spacing = 6.2831855f / effect->segments;
    effect->pending = 0.0f;
    effect->duration = effect->remaining;
    {
        f32 angle = 0.0f;

        if (effect->segments > 0) {
            index = 0;
            do {
                effect->unk_360[index][0] = func_15047D60(angle);
                effect->unk_360[index][1] = func_15047C00(angle);
                index++;
                angle += effect->spacing;
            } while (index < effect->segments);
        }
    }
    return effect;
}

void func_150C8A68(GameF5D80RadialEffect *arg0) {
    s32 bias;
    u8 expired;

    expired = 0;
    if (arg0->flags & 1) {
        arg0->remaining -= gFrameTicks;
        if (arg0->remaining < 0) {
            expired = 1;
        }
    }
    if (!expired) {
        f32 oldRadius;
        u8 angle;
        f32 cosine;
        f32 sine;
        f32 position[3];

        oldRadius = arg0->radius;
        arg0->radius += arg0->speed * gFrameTimeStep;
        if (arg0->growUntil < arg0->remaining) {
            // RULE-EXCEPTION: once-used local, the (s16) difference as an expression scores 220 (register choice from 0x150C8AB0 lui a0,%hi(gFrameTimeStep))
            s16 elapsed = arg0->duration - arg0->remaining;

            arg0->size = elapsed * arg0->growRate;
        }
        if (arg0->remaining < arg0->shrinkFrom) {
            arg0->size = arg0->remaining * arg0->shrinkRate;
        }
        if (arg0->emitCallback != -1) {
            arg0->pending += arg0->emissionRate * gFrameTimeStep * (6.2831855f * arg0->radius);
            while (arg0->pending > 1.0f) {
                bias = gCameras[gViewCurrent].viewYaw * 0.7111111f;
                angle = func_150ADA20() % 81U + bias - 0x28;
                cosine = effect_cos_byte(angle - 0x40);
                sine = effect_cos_byte(angle);
                position[0] = arg0->x + cosine * arg0->radius;
                position[1] = arg0->y;
                position[2] = arg0->z + sine * arg0->radius;
                // RULE-EXCEPTION: operand order, z term first; x first scores 1020 (0x150C8C7C lwc1 $ft2,0x74($sp) reloads position[0] before the position[2] store)
                if (position[2] * position[2] + position[0] * position[0] < 10894295.0f) {
                    D_80088858[arg0->emitCallback](arg0, position, angle, cosine, sine);
                }
                arg0->pending -= 1.0f;
            }
        }
        if (arg0->updateCallback != -1) {
            D_80088864[arg0->updateCallback](arg0, oldRadius);
        }
        if (arg0->checkCallback != -1 && D_80088860[arg0->checkCallback](arg0) == 0) {
            expired = 1;
        }
    }
    if (expired) {
        effect_destroy(arg0);
    }
}
typedef struct GameF5D80List {
    s32 count;
    const u8 *items;
} GameF5D80List;

extern GameF5D80List D_80088820;
s32 func_1510D0EC(s32, s32 *, s32, s32);
void func_150CCD90(f32, f32 *, f32 *, f32 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *func_150C8DB8(Gfx *gdl, void *arg1, s16 arg2) {
    // RULE-EXCEPTION: once-used copy, the handler views its void * argument as the effect (0x150C8DC8 or $s6,$a1,$zero); a GameF5D80RadialEffect * parameter used directly scores 2645
    GameF5D80RadialEffect *effect = arg1;
    s32 size;
    u8 changed;
    s32 image;
    s32 count;
    s32 segment;
    s32 j;
    s32 texture;

    // RULE-EXCEPTION: frame, mode has the lowest named home and its block keeps the render-state setup apart from the texture load: passing the expression directly makes the frame 0x1B0 not 0x1B8 (0x150C8DB8 addiu sp,sp,-440) and scores 400, mode at function scope 130
    {
        s32 mode;

        changed = 1;
        count = 0;
        gdl = render_set_geometry_mode(gdl, 0x200205, 0x70400);
        gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &changed);
        gdl = render_set_prim_color(gdl, 0xF2, 0, 0xFF, 0xFF, 0xFF, 0xFF, &changed);
        gdl = render_set_combine_mode(gdl, 0x21, &changed);
        mode = D_800A4AC8[14][0] | D_800A4AC8[14][1];
        gdl = render_set_other_mode(gdl, 0x1DACA0, mode, &changed);
    }
    // RULE-EXCEPTION: frame, texture has its own home; passing *D_80090B60[67].image.table directly makes the frame 0x1B0 not 0x1B8 (0x150C8DB8 addiu sp,sp,-440) and scores 148
    texture = *D_80090B60[67].image.table;
    image = func_1510D0EC(texture, &size, 3, 0);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureImage(gdl++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, image);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x3EF, 0);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 2, 0, 1, 0, 0, 6, 0, 0, 5, 0);
    gDPSetTileSize(gdl++, 1, 0x402, 0x402, 0x47E, 0x4FE);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 128, 2, 0, 0, 5, 1, 0, 4, 1);
    gDPSetTileSize(gdl++, 2, 0x202, 0x202, 0x23E, 0x27E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 160, 3, 0, 0, 4, 2, 0, 3, 2);
    gDPSetTileSize(gdl++, 3, 0x102, 0x102, 0x11E, 0x13E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 176, 4, 0, 0, 3, 3, 0, 2, 3);
    gDPSetTileSize(gdl++, 4, 0x82, 0x82, 0x8E, 0x9E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 184, 5, 0, 0, 2, 4, 0, 1, 4);
    gDPSetTileSize(gdl++, 5, 0x42, 0x42, 0x46, 0x4E);
    gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_4b, 2, 188, 0, 0, 0, 5, 15, 0, 5, 15);
    gDPSetTileSize(gdl++, 0, 0x802, 0x802, 0x87E, 0x87E);
    gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, size + image - 0x20);
    gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_4b, 0, 256, 6, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadSync(gdl++);
    gDPLoadTLUTCmd(gdl++, 6, 15);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 4, G_TX_RENDERTILE, G_ON);
    {
        Vtx_t *vertices;

        {
            f32 dirX;
            f32 dirZ;


            dirX = effect->unk_360[0][0];
            dirZ = effect->unk_360[0][1];
            // RULE-EXCEPTION: statement position, the reference clears the counter here, between the direction loads and the vertex pointer load (0x150C9150 or $s2,$zero,$zero), not at the loop below; for (segment = 0; ...) there scores 925
            segment = 0;
            vertices = effect->vertices[gFrameBufferIndex];
            {
                f32 centerX;
                f32 centerZ;
                s32 inside;
                f32 distance;

            centerX = effect->x + effect->radius * dirX;
            centerZ = effect->z + effect->radius * dirZ;
            // RULE-EXCEPTION: frame, the first ring names distance, offsetX, offsetZ, u and v where the later rings compute in place: the reference frame is 0x1B8 and without the five locals it is 0x1A0 (score 308); without distance 160, without the offsets 114, without u and v 94
            distance = centerX * centerX + centerZ * centerZ;
            if (distance < 10894295.0f) {
                inside = 1;
            } else {
                inside = 0;
            }
            for (j = 0; j < D_80088820.count; j++) {
                f32 along;
                f32 lift;
                f32 height;
                f32 y;
                f32 x;
                f32 z;
                f32 u;
                f32 v;
                f32 offsetX;
                f32 offsetZ;

                // RULE-EXCEPTION: R4, the pair table is indexed as bytes (0x150C91F4 sll $t4,$s1,3 inside the loop); a typed pair pointer is strength-reduced and scores 5203, ((f32 *)items)[j << 1] 1110
                along = ((const f32 *)(D_80088820.items + (j << 3)))[0] * effect->size;
                lift = ((const f32 *)(D_80088820.items + (j << 3)))[1] * effect->size;
                if (inside) {
                    height = lift;
                } else {
                    height = 0.0f;
                }
                offsetX = along * dirX;
                offsetZ = along * dirZ;
                x = centerX + offsetX;
                // RULE-EXCEPTION: in-place update, the reference adds effect->y to the height register (0x150C9248 add.s $f2,$f16,$f4); height + effect->y scores 30 (operands swapped), here and in the later rings
                y = height;
                y += effect->y;
                z = centerZ + offsetZ;
                vertices[count].ob[0] = x;
                vertices[count].ob[1] = y;
                vertices[count].ob[2] = z;
                u = x * 0.03988662f + z * 0.03713737f + 110.230064f;
                v = x * 0.054123953f + z * -0.058144543f + 50.14429f;
                vertices[count].tc[0] = -(u * 32.0f);
                vertices[count].tc[1] = -(v * 32.0f);
                {
                    f32 red;
                    f32 green;
                    f32 blue;

                    func_150CCD90(z, &red, &green, &blue);
                    vertices[count].cn[0] = red;
                    vertices[count].cn[1] = green;
                    vertices[count].cn[2] = blue;
                }
                if (inside) {
                    vertices[count].cn[3] = 0xFF;
                } else {
                    vertices[count].cn[3] = 0;
                }
                count++;
            }
            }
        }
        for (; segment < effect->segments; segment++) {
            s32 index;
            f32 dirX;
            f32 dirZ;

            index = (segment + 1 == effect->segments) ? 0 : segment + 1;
            dirX = effect->unk_360[index][0];
            dirZ = effect->unk_360[index][1];
            {
                f32 centerX;
                f32 centerZ;
                s32 inside;

            centerX = effect->x + effect->radius * dirX;
            centerZ = effect->z + effect->radius * dirZ;
            if (centerX * centerX + centerZ * centerZ < 10894295.0f) {
                inside = 1;
            } else {
                inside = 0;
            }
            for (j = 0; j < D_80088820.count; j++) {
                f32 along;
                f32 lift;
                f32 height;
                f32 y;
                f32 x;
                f32 z;

                along = ((const f32 *)(D_80088820.items + (j << 3)))[0] * effect->size;
                lift = ((const f32 *)(D_80088820.items + (j << 3)))[1] * effect->size;
                if (inside) {
                    height = lift;
                } else {
                    height = 0.0f;
                }
                // RULE-EXCEPTION: in-place update, the reference adds the offsets to the centre registers (0x150C95D4 add.s $f0,$f20,$f4; 0x150C95E4 add.s $f12,$f22,$f10); centerX + along * dirX scores 30 (operands swapped)
                x = centerX;
                x += along * dirX;
                y = height;
                y += effect->y;
                z = centerZ;
                z += along * dirZ;
                vertices[count].ob[0] = x;
                vertices[count].ob[1] = y;
                vertices[count].ob[2] = z;
                vertices[count].tc[0] = -((x * 0.03988662f + z * 0.03713737f + 110.230064f) * 32.0f);
                vertices[count].tc[1] = -((x * 0.054123953f + z * -0.058144543f + 50.14429f) * 32.0f);
                {
                    f32 red;
                    f32 green;
                    f32 blue;

                    func_150CCD90(z, &red, &green, &blue);
                    vertices[count].cn[0] = red;
                    vertices[count].cn[1] = green;
                    vertices[count].cn[2] = blue;
                }
                if (inside) {
                    vertices[count].cn[3] = 0xFF;
                } else {
                    vertices[count].cn[3] = 0;
                }
                count++;
            }
            }
            {
                s32 vertexCount;
                s32 first;

                vertexCount = D_80088820.count * 2;
                // RULE-EXCEPTION: frame, first has its own home; indexing with count - vertexCount directly makes the frame 0x1B0 not 0x1B8 and scores 184
                first = count - vertexCount;
                gSPVertex(gdl++, &effect->vertices[gFrameBufferIndex][first], vertexCount, 0);
                for (j = 0; j < D_80088820.count - 1; j++) {
                    gSP1Triangle(gdl++, j, j + 1, j + D_80088820.count + 1, 0);
                    gSP1Triangle(gdl++, j, j + D_80088820.count + 1, j + D_80088820.count, 0);
                }
            }
        }
    }
    return gdl;
}
typedef struct GameF5D80Vector {
    f32 values[3];
} GameF5D80Vector;

typedef struct GameF5D80Particle {
    s32 geometrySet, geometryClear;
    s16 modes, duration;
    s32 frame, frameSpeed;
    u8 color0[4], color1[4];
    u8 intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    GameF5D80Vector position;
    f32 offset[3];
    f32 velocity[3];
    f32 gravity;
    s32 flags;
    u8 pad5C[4];
    u8 field60, field61;
    s8 updateCallback, expiredCallback;
    u8 pad64[0xC];
} GameF5D80Particle;

typedef struct GameF5D80Emitter {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 mode;
    u8 padD[0x13];
    f32 scale;
} GameF5D80Emitter;

f32 func_150ADA68(void);
void *func_15130374(s32, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

void func_150C99B4(GameF5D80Emitter *arg0, GameF5D80Vector *arg1, u8 arg2, s32 arg3) {
    GameF5D80Particle packet;
    f32 fraction;
    s16 angle;
    f32 magnitude;
    s32 flip0;
    s32 flip1;

    packet.texture = 0x26;
    packet.modes = 0xC01;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.duration = func_150ADA20() % 81U + 25;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.field60 = 5;
    packet.field61 = 5;
    packet.color0[0] = 0;
    packet.color0[1] = 0;
    packet.color0[2] = 0;
    packet.color0[3] = 0xFF;
    packet.color1[0] = 0;
    packet.color1[1] = 0;
    packet.color1[2] = 0;
    packet.color1[3] = func_150ADA20() % 156U + 100;
    packet.intensity = 0xFF;
    packet.halfWidth = packet.halfHeight = func_150ADA68() * 500.0f + 500.0f;
    packet.position = *arg1;
    packet.offset[0] = 0.0f;
    packet.offset[1] = 0.0f;
    packet.offset[2] = 0.0f;
    packet.gravity = (func_150ADA68() * 550.0f + -1416.0f) * 0.001f;
    packet.fadeTime = 20;
    packet.fadeRate = 12;
    packet.field22 = 0;
    packet.field24 = 1.0f;
    flip0 = (func_150ADA20() & 1) ? 0x40 : 0;
    flip1 = (func_150ADA20() & 1) ? 0x80 : 0;
    packet.flags = 7 | flip1 | flip0 | 0x200;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    angle = func_150ADA20() % 11U - 18;
    fraction = func_150ADA68();
    magnitude = (f32)fraction * (arg0->scale * 0.24300002f) + arg0->scale * 0.961f;
    math_spherical_to_vector(arg2, angle, magnitude, &packet.velocity);
    func_15130374((s32)&packet, 1, 0, arg0->mode, arg0->group);
}
typedef struct GameF5D80Wave {
    u8 pad00[0x10];
    f32 x;
    u8 pad14[4];
    f32 z;
    u8 pad1C[0x28];
    f32 radius;
} GameF5D80Wave;
s32 func_1505D024(void *, s32, u16, s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

void func_150C9BDC(GameF5D80Wave *arg0, s32 arg1) {
    struct127 *actor;
    f32 dx, dz, distance, delta;
    s32 i;

    for (i = 0; i < 25; i++) {
        actor = gActors + i;
        if ((actor->interaction_state != 0) && (actor->heightAboveGround < 20.0f) &&
            (actor->immune == 0) &&
            ((actor->id == 0x53) || (actor->interaction_state == 1))) {
            dx = actor->x_position - arg0->x;
            dz = actor->z_position - arg0->z;
            distance = sqrtf(dx * dx + dz * dz) - 100.0f;
            if ((actor->id == 0x53) && (actor->carriedActor == 0)) {
                distance -= 150.0f;
            }
            delta = arg0->radius - distance;
            if ((delta >= 0.0f) && (delta < 250.0f)) {
                if (actor->id == 0x53) {
                    actor->disable_run = 0xA;
                    actor->scriptCommand = 0;
                    actor->scriptKey = 0x13;
                    if (gActors[actor->unk124].parentIndexPlusOne != 0) {
                        actor->scriptKey = 0x14;
                    }
                } else {
                    func_1505D024(actor, 0x6000E, actor->facingAngle, -1);
                }
            }
        }
    }
}
typedef struct GameF5D80Burst {
    f32 field0, field4, size0, size1;
    f32 rotation[3], scale[3];
    GameF5D80Vector position;
    f32 velocity[3];
    f32 rotationRate[3], gravity;
    s32 flags;
    s16 lifetime;
    u16 resource;
    u8 callbackSet, pad59[3];
    s32 visibility;
    u8 alpha, updateCallback, updateCallback2, groundCallback, field64, wallCallback;
    u8 expiredCallback, special, matrixCallback, pad69, field6A, pad6B;
    s32 actor;
    u8 actorKey, pad71;
    s16 fadeTime, fadeRate;
    u8 pad76[6];
} GameF5D80Burst;

void func_150CCD90(f32, f32 *, f32 *, f32 *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_150C9DC4(GameF5D80Emitter *arg0, GameF5D80Vector *arg1,
                   u8 arg2, s32 arg3) {
    GameF5D80Burst packet;

    {
        f32 first;
        f32 second;
        f32 third;
        func_150CCD90(arg1->values[2], &first, &second, &third);
    }
    packet.position = *arg1;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation[0] = func_150ADA68() * 360.0f;
    packet.rotation[1] = func_150ADA68() * 360.0f;
    packet.rotation[2] = func_150ADA68() * 360.0f;
    packet.resource = 0x20;
    packet.field4 = 0.2f;
    packet.rotationRate[1] = 0.0f;
    packet.field0 = 1.0f;
    math_spherical_to_vector(arg2, (s16)((func_150ADA20() % 26U) - 0x2D),
                 ((func_150ADA68() * 81.0f) + 60.0f) * arg0->scale * 0.01f,
                 packet.velocity);
    packet.rotationRate[0] = ((func_150ADA68() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationRate[2] = ((func_150ADA68() * 260.0f) + -130.0f) * 0.1f;
    packet.lifetime = (func_150ADA20() % 41U) + 0x28;
    packet.gravity = ((func_150ADA68() * 1533.0f) + -2500.0f) * 0.001f;
    packet.size0 = packet.size1 = ((func_150ADA68() * 400.0f) + 199.0f) * 0.001f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = (func_150ADA20() % 101U) + 0x9B;
    packet.updateCallback = 7;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.field64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.special = 0;
    packet.matrixCallback = 0;
    packet.field6A = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    func_15132A4C(&packet, 3, 0xFF, 0, arg0->mode, arg0->group);
}

s32 func_150CA07C(ModelEffect *arg0) {
    f32 *rate = &gFrameTimeStep;

    arg0->position.x += arg0->velocity.x * *rate;
    arg0->position.y += (arg0->velocity.y * *rate) + (arg0->gravity * *rate * *rate * 0.5f);
    arg0->position.z += arg0->velocity.z * *rate;
    arg0->velocity.y += arg0->gravity * *rate;
    arg0->rotation.x += arg0->rotationSpeed.x * *rate;
    arg0->rotation.y += arg0->rotationSpeed.y * *rate;
    arg0->rotation.z += arg0->rotationSpeed.z * *rate;
    return 1;
}
f32 func_150ADA68(void);
void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

typedef struct GameF5D80Sprite {
    s32 flags;
    s16 duration;
    u8 type, mode;
    s32 field8, fieldC;
    u8 selector, alpha, red, green, blue, flag15, flag16, flag17;
    s32 field18, field1C;
    u8 field20;
    s16 field22, field24;
} GameF5D80Sprite;

void func_1504715C(Game71820Hit *, void *);
s32 func_15046C80(Vec3f *, u16, f32, Game71820Hit *);
void func_1512D748(struct108 *, s32, s32);
void func_15193CA0(void *, u8, u8, s32);
void *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void func_150CA930(Vec3f *);

void func_150CA150(struct127 *arg0) {
    Vec3f pos;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    Game71820Hit ground;
    u8 hit;
    u32 *start;
    u32 *end;
    u32 *p;
    u32 sum;
    GameF5D80RadialDesc packet;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xE0 that no instruction touches; without this local the frame is 0x160 not 0x168 (score 805)
    s32 found;

    hit = 0;
    if (arg0 != NULL) {
        func_1504715C(&ground, arg0);
        func_1512D748(&gCameras[D_800BE9E8], 7, 1);
        pos.x = arg0->x_position;
        pos.y = arg0->y_position + 100.0f;
        pos.z = arg0->z_position;
        found = func_15046C80(&pos, 0, arg0->y_position - 300.0f, &ground);
        if (found != 0) {
            hit = 1;
            pos.y = ground.height;
        } else {
            pos.y = arg0->groundY;
        }
        end = (u32 *)func_151942B0;
        start = (u32 *)func_15193CA0;
        sum = 0;
        for (p = start; p < end; p++) {
            sum ^= ~*p;
        }
        if (sum != 0x79844C6B) {
            D_800C3E7C = 0;
        }
        func_150CCD90(pos.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
        func_151D5404(&pos, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
        {
            // RULE-EXCEPTION: frame, the reference reserves a home at 0xDC that no instruction touches; without this block local the frame is 0x160 not 0x168 (score 1877)
            f32 scale = 21.800001f;

            packet.position = pos;
            packet.speed = 43.2f;
            packet.flags = 1;
            packet.checkCallback = -1;
            packet.segments = 0xD;
            packet.remaining = 0x65;
            packet.growUntil = 0x58;
            packet.growRate = scale / (packet.remaining - packet.growUntil);
            packet.shrinkFrom = 0x13;
            packet.shrinkRate = scale / packet.shrinkFrom;
            packet.emitCallback = 1;
            packet.updateCallback = 0;
            packet.emissionRate = 0.00008f;
            func_150C88D0(&packet, 0, 0xFF, 1);
        }
        if (hit != 0) {
            GameF5D80Sprite sprite;
            f32 fraction;
            u32 selectorRoll;
            f32 radius;
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 size;
            u32 countRoll;
            s16 colors[4][5];
            s16 count;
            u8 color[3];

            angle = -0x40 - (arg0->facingAngle >> 8);
            sine = effect_cos_byte(angle);
            cosine = effect_cos_byte(angle - 0x40);
            fraction = func_150ADA68();
            // RULE-EXCEPTION: frame, the reference reserves a home at 0x98 that no instruction touches; radius alone gives frame 0x160 (score 2135), an unused f32 size scores 1250; radius = size = also scores 0
            size = radius = (fraction * 96.0f + 352.0f) * 0.5f;
            sprite.flags = 0x701;
            func_150ADA20();
            sprite.duration = 0x408;
            sprite.field8 = 0;
            sprite.fieldC = 0;
            selectorRoll = func_150ADA20();
            sprite.selector = selectorRoll % 41U + 0xB4;
            sprite.alpha = 0xFF;
            sprite.red = 0xFF;
            sprite.green = 0xFF;
            sprite.blue = 0xFF;
            sprite.flag15 = 0xFF;
            sprite.field18 = 0x260001;
            sprite.flag16 = 0;
            sprite.flag17 = 6;
            colors[0][3] = 0xFF;
            colors[0][4] = 0;
            colors[1][3] = 0xFF;
            colors[1][4] = 0;
            colors[2][3] = 0xFF;
            colors[2][4] = 0;
            colors[3][3] = 0xFF;
            colors[3][4] = 0;
            sprite.type = 0x51;
            colors[0][0] = r;
            colors[1][0] = r;
            colors[2][0] = r;
            colors[3][0] = r;
            colors[0][1] = g;
            colors[1][1] = g;
            colors[2][1] = g;
            colors[3][1] = g;
            colors[0][2] = b;
            colors[1][2] = b;
            colors[2][2] = b;
            colors[3][2] = b;
            func_1513C5B0(&sprite, colors, 0xC, 0,
                          radius * sine + pos.x - radius * cosine, pos.y + 10.0f,
                          radius * sine + pos.z + radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            sprite.type = 0x52;
            func_1513C5B0(&sprite, colors, 0xC, 0,
                          radius * sine + pos.x - -1.0f * radius * cosine, pos.y + 10.0f,
                          -1.0f * radius * sine + pos.z + radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            sprite.type = 0x53;
            func_1513C5B0(&sprite, colors, 0xC, 0,
                          -1.0f * radius * sine + pos.x - radius * cosine, pos.y + 10.0f,
                          radius * sine + pos.z + -1.0f * radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            sprite.type = 0x54;
            func_1513C5B0(&sprite, colors, 0xC, 0,
                          -1.0f * radius * sine + pos.x - -1.0f * radius * cosine, pos.y + 10.0f,
                          -1.0f * radius * sine + pos.z + -1.0f * radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            func_150CA930(&pos);
            countRoll = func_150ADA20();
            count = countRoll % 21U + 0xA;
            color[0] = r;
            color[1] = g;
            color[2] = b;
            func_1514C678(pos.x, pos.y, pos.z, func_150ADA68() * 81.0f + 150.0f,
                          0, 0xFF, count, 0x14, 0, 0.0f, (s32)color, 0xFF);
        }
    }
}

void func_150CA930(Vec3f *arg0) {
    s16 sp3E;

    sp3E = (s16)((func_150ADA20() % 21U) + 0xA);
    func_1514C678(arg0->x,
                  arg0->y,
                  arg0->z,
                  (func_150ADA68() * 59.0f) + 170.0f,
                  0, 0xFF, (s32)sp3E, 0x13, 0, 0.0f, 0, 0xFF);
}
s32 func_150CA9D0(QuadEffect *arg0) {
    s16 timer;
    s32 temp_v1;

    timer = arg0->timer;
    if (timer < 0x20) {
        temp_v1 = timer * 8;
        if (temp_v1 < (s32)arg0->alpha) {
            arg0->alpha = (u8) temp_v1;
        }
    }
    return 1;
}


void *func_15130374(s32, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

s32 func_150CAA04(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    SpriteEffect *temp_v0;
    GameF5D80Particle packet;
    f32 size;
    f32 sp2C;
    f32 fraction;
    u32 sp24;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.duration = (func_150ADA20() % 26U) + 0x19;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color1[0] = 0xB0;
    packet.color1[1] = 0xA0;
    packet.color1[2] = 0x2A;
    packet.color0[0] = 0x40;
    packet.color0[1] = 0xB;
    packet.color0[2] = 0x6A;
    packet.color0[3] = 0xFF;
    packet.color1[3] = (func_150ADA20() % 156U) + 0x64;
    packet.intensity = 0xFF;
    packet.field60 = 3;
    packet.field61 = 3;
    size = (func_150ADA68() * 401.0f) + 800.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.values[0] = arg2;
    packet.position.values[1] = arg3;
    packet.position.values[2] = arg4;
    sp24 = func_150ADA20();
    fraction = func_150ADA68();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 12U) - 0x15), ((fraction * 300.0f) + 498.0f) * 0.1f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (func_150ADA20() & 1) {
        packet.flags |= 0x40;
    }
    if (func_150ADA20() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 9;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x19;
    packet.fadeRate = 0xA;
    packet.field22 = 0x20;
    packet.field24 = 1.04f;
    sp2C = 0.95100003f;
    temp_v0 = func_15130374((s32) &packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}

s32 func_150CAC28(SpriteEffect *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(arg0 + 1);
    remaining = gFrameTicks;
    while (remaining != 0) {
        arg0->velocity.x *= *factor;
        arg0->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
typedef struct GameF5D80EffectPacket {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    s8 callbackSet;
    u8 pad59[0x3];
    s32 visibility;
    u8 alpha;
    s8 updateCallback;
    s8 updateCallback2;
    s8 groundCallback;
    s8 field64;
    s8 wallCallback;
    s8 expiredCallback;
    s8 field67;
    s8 matrixCallback;
    u8 pad69[0x1];
    s8 field6A;
    u8 pad6B[0x1];
    s32 actor;
    s8 actorKey;
    u8 pad71[0x1];
    s16 fadeTime;
    s16 fadeRate;
    u8 unknown76[0xA];
} GameF5D80EffectPacket;

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

s32 func_150CADD0(s32 arg0, s32 arg1, f32 positionX, f32 positionY, f32 positionZ,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    GameF5D80EffectPacket packet;
    f32 fraction;
    u32 random;

    packet.positionX = positionX;
    packet.positionY = positionY;
    packet.positionZ = positionZ;
    packet.scaleZ = packet.scaleY = packet.scaleX = 1.0f;
    packet.flags = 0x29E8;
    packet.rotationZ = packet.rotationY = packet.rotationX = 0.0f;
    packet.rotationSpeedY = 0.0f;
    packet.field0 = 1.0f;
    packet.field56 = 0x20;
    packet.field4 = 0.2f;
    random = func_150ADA20();
    fraction = func_150ADA68();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16)((random % 21U) - 0x28),
                 ((fraction * 204.0f) + 500.0f) * 0.1f, &packet.velocityX);
    packet.rotationSpeedX = ((func_150ADA68() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationSpeedZ = ((func_150ADA68() * 260.0f) + -130.0f) * 0.1f;
    packet.timer = (func_150ADA20() % 51U) + 0x32;
    packet.gravity = ((func_150ADA68() * 1008.0f) + -3085.0f) * 0.001f;
    packet.field8 = packet.fieldC = ((func_150ADA68() * 601.0f) + 200.0f) * 0.001f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = (func_150ADA20() % 76U) + 0xB4;
    packet.updateCallback = 4;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.field64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.field67 = 0;
    packet.matrixCallback = 0;
    packet.field6A = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    func_15132A4C(&packet, 3, 0xFF, 0, ((u8 *)&arg14)[3], 0);
    return 1;
}
s32 func_150CB008(ModelEffect *arg0) {
    f32 *rate = &gFrameTimeStep;

    arg0->position.x += arg0->velocity.x * *rate;
    arg0->position.y += (arg0->velocity.y * *rate) + (arg0->gravity * *rate * *rate * 0.5f);
    arg0->position.z += arg0->velocity.z * *rate;
    arg0->velocity.y += arg0->gravity * *rate;
    arg0->rotation.x += arg0->rotationSpeed.x * *rate;
    arg0->rotation.y += arg0->rotationSpeed.y * *rate;
    arg0->rotation.z += arg0->rotationSpeed.z * *rate;
    return 1;
}

/*
 * This unit's complete .data section, 0x80088820-0x80088868 plus end-of-object padding to 0x80088870.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

GameF5D80List D_80088820 = { 5, (const u8 *)D_800A0500 };

Gfx D_80088828[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_80088848[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

void (*D_80088858[])(void *, f32 *, u8, f32, f32) = {
    (void (*)(void *, f32 *, u8, f32, f32))func_150C99B4,
    (void (*)(void *, f32 *, u8, f32, f32))func_150C9DC4,
};
s32 (*D_80088860[])(void *) = { NULL };
void (*D_80088864[])(void *, f32) = { (void (*)(void *, f32))func_150C9BDC };

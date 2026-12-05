#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_10A350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 func_150ADA68(void);
extern f32 D_800BE9A4;
extern s32 D_800BE9E4;

typedef struct Game10A350Emission {
    s32 texture;
    char pad4[8];
    s16 frame;
    s16 frame_rate;
    s16 position[3];
    s16 velocity_x;
    s16 velocity_z;
    char pad1A[2];
    u8 fraction_x;
    u8 fraction_y;
    u8 fraction_z;
    s8 callback;
    s16 velocity_y;
    s16 acceleration;
    s16 width;
    s16 height;
    s16 lifetime;
    s8 fade;
    char pad2B;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 environment[3];
    char pad33;
    u16 flags;
    char pad36[2];
} Game10A350Emission;

typedef struct Game10A350Record {
    Vec3f position;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 color;
    u8 pad17;
} Game10A350Record;

typedef struct Game10A350State {
    f32 swayX;
    u8 angleX;
    u8 pad5;
    s16 angleXRange;
    f32 swayZ;
    u8 angleZ;
    u8 padD;
    s16 angleZRange;
    f32 x;
    f32 z;
    f32 gravity;
    f32 rate;
    f32 count;
    u8 pad24[5];
    u8 alpha;
    u8 pad2A[2];
    f32 widthBase;
    f32 widthRange;
    u8 widthAngle;
    u8 pad35;
    s16 widthAngleRange;
    f32 speed;
    u8 colorStep;
    u8 pad3D;
    s16 colorStepRange;
    u8 color;
    u8 pad41[0x23];
    f32 spawnRate;
    f32 spawnCount;
    f32 radius;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    s16 lifetime;
    s16 accelBase;
    f32 accelRange;
    s16 fadeBase;
    s16 fadeRange;
    s16 sizeBase;
    u8 pad8A[2];
    f32 sizeRange;
    s32 texture;
    s32 frameRate;
    s8 callback;
    u8 pad99[0x7F];
    s16 timer;
} Game10A350State;

typedef struct Game10A350Actor {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[3];
    Vec3f position;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F;
    s8 active;
    u8 pad31[0x53];
    u8 unk_84[0x10];
    Game10A350Record *records;
    Game10A350State *state;
} Game10A350Actor;

s32 func_150DCEA0(Game10A350Actor *arg0) {
    Game10A350State *state;
    Game10A350Record *records;
    u8 angle2;
    s32 index;
    f32 stepScale;
    f32 inverse;
    f32 scale;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 speed;

    state = arg0->state;
    records = arg0->records;
    state->angleX += (func_150ADA20() % (u32)(state->angleXRange + 1)) * D_800BE9E4;
    state->angleZ += (func_150ADA20() % (u32)(state->angleZRange + 1)) * D_800BE9E4;
    state->count += state->rate * D_800BE9A4;
    if (state->count > 0.99999f) {
        inverse = 1.0f / state->count;
        {
            Game10A350Emission packet;
            f32 stepX;
            f32 stepZ;
            f32 sine1;
            f32 cosine1;
            f32 sine2;
            f32 cosine2;
            u8 angle;
            s32 ok;

            scale = D_800BE9A4;
            stepScale = D_800BE9A4 * inverse;
            x = state->x;
            z = state->z;
            dx = ((func_151423D8((u8)(state->angleX - 0x40)) * state->swayX) + arg0->position.x) - state->x;
            dz = ((func_151423D8((u8)(state->angleZ - 0x40)) * state->swayZ) + arg0->position.z) - state->z;
            if (state->count > 1.0f) {
                stepX = dx * inverse;
                stepZ = dz * inverse;
                do {
                    state->spawnCount += state->spawnRate;
                    if (state->spawnCount > 1.0f) {
                        packet.fraction_x = 0;
                        packet.fraction_z = 0;
                        packet.fraction_y = 0;
                        packet.red = 0xFF;
                        packet.green = 0xFF;
                        packet.blue = 0xFF;
                        packet.environment[0] = 0;
                        packet.environment[1] = 0;
                        packet.environment[2] = 0;
                        packet.alpha = 0xFF;
                        packet.callback = state->callback;
                        packet.flags = 0x12;
                        packet.frame = 0;
                        ok = 1;
                        packet.frame_rate = state->frameRate;
                        packet.texture = state->texture;
                        packet.position[1] = (s16)arg0->position.y;
                        packet.lifetime = state->lifetime;
                        do {
                            speed = func_150ADA68() * state->speedRange + state->speedBase;
                            angle = func_150ADA20();
                            sine1 = func_151423D8(angle);
                            cosine1 = func_151423D8((u8)(angle - 0x40));
                            angle2 = ((func_150ADA20() % (u32)(state->pitchRange + 1)) + state->pitchBase);
                            sine2 = func_151423D8(angle2);
                            cosine2 = func_151423D8((u8)(angle2 - 0x40));
                            packet.position[0] = (s16)(arg0->position.x + state->radius * cosine1);
                            packet.position[2] = (s16)(arg0->position.z + state->radius * sine1);
                            packet.velocity_x = (s16)(speed * sine2 * cosine1);
                            packet.velocity_y = (s16)(-speed * cosine2);
                            packet.velocity_z = (s16)(speed * sine2 * sine1);
                            packet.acceleration = (s16)(func_150ADA68() * state->accelRange + state->accelBase);
                            packet.fade = (func_150ADA20() % (u32)(state->fadeRange + 1)) + state->fadeBase;
                            packet.width = packet.height = (s32)(func_150ADA68() * state->sizeRange + state->sizeBase);
                            if (func_15167D84(&packet, 0, 0, -1, arg0->fieldC, arg0->field1) == NULL) {
                                ok = 0;
                            }
                            state->spawnCount -= 1.0f;
                        } while (state->spawnCount > 1.0f && ok != 0);
                        while (state->spawnCount > 1.0f) {
                            state->spawnCount -= 1.0f;
                        }
                    }
                    records[arg0->tail].position.x = x;
                    records[arg0->tail].position.y = arg0->position.y;
                    records[arg0->tail].position.z = z;
                    records[arg0->tail].speed = state->speed;
                    state->widthAngle += func_150ADA20() % (u32)(state->widthAngleRange + 1);
                    records[arg0->tail].width = func_151423D8((u8)(state->widthAngle - 0x40)) * state->widthRange + state->widthBase;
                    records[arg0->tail].alpha = state->alpha;
                    records[arg0->tail].color = state->color;
                    state->color += state->colorStep + (func_150ADA20() % (u32)(state->colorStepRange + 1));
                    records[arg0->tail].speed += state->gravity * scale;
                    records[arg0->tail].position.y += records[arg0->tail].speed * scale;
                    arg0->tail++;
                    if (arg0->tail == arg0->capacity) {
                        arg0->tail = 0;
                    }
                    arg0->count++;
                    if (arg0->tail == arg0->head) {
                        arg0->head++;
                        if (arg0->head == arg0->capacity) {
                            arg0->head = 0;
                        }
                        arg0->count--;
                    }
                    x += stepX;
                    z += stepZ;
                    scale -= stepScale;
                    state->count -= 1.0f;
                } while (state->count > 1.0f);
            }
        }
        state->x = x;
        state->z = z;
    }
    state->timer -= D_800BE9E4;
    if (state->timer < 0) {
        index = arg0->tail - 1;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0x3F;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0x7F;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        records[index].alpha = 0xBE;
        arg0->active = 0;
        arg0->flags &= ~2;
    }
    return 1;
}
typedef struct Game10A350RibbonState {
    u8 unk_0[0x28];
    u8 color;
    u8 unk_29[0x18];
    u8 textureIndex;
    u8 modes;
    u8 unk_43[0x1D];
    u8 orientation;
} Game10A350RibbonState;

typedef struct Game10A350TextureInfo {
    u8 unk_0[6];
    u16 width;
    u16 height;
    u8 unk_A[2];
} Game10A350TextureInfo;

void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern Game10A350TextureInfo D_80090B60[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;
extern f32 D_800DD1D8[];
extern f32 D_800DD1E8[];

// RULE-EXCEPTION: redundant test, the reference tests the axis at every site (beqz t8 at 0x150DDBA4) and stores the same value on both paths; as one macro line, a multi-line if/else scores 60 (0x150DDB44 or a1,a2 moves after sll v0,a2,6) and a plain store scores 21857
#define RIBBON_SET_TC(v, i, x) if (i) (v)->tc[i] = (x); else (v)->tc[i] = (x)

Gfx *func_150DD640(Game10A350Actor *arg0, Gfx *arg1, s16 arg2) {
    Vtx_t *vtx;
    Game10A350Record *points;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Game10A350RibbonState *state;
    u8 axis[2];
    u8 nextTexture;
    u8 curTexture;
    u8 flag;
    u8 blend;
    u8 combine;
    f32 scaleZ;
    f32 scaleX;

    if (arg0->count >= 2) {
        func_151D5D60(arg0->unk_84, arg2, (arg0->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            state = (Game10A350RibbonState *)arg0->state;
            points = arg0->records;
            flag = 1;
            blend = state->modes & 0xF;
            combine = (state->modes & 0xF0) >> 4;
            scaleZ = D_800DD1D8[arg2];
            scaleX = D_800DD1E8[arg2];
            if (state->orientation == 2) {
                axis[0] = 1;
                axis[1] = 0;
            } else {
                axis[0] = 0;
                axis[1] = 1;
            }
            arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)(D_80090B60 + state->textureIndex), 0, 0, 0, 0, state->textureIndex, 0, 0, &flag, 3);
            arg1 = func_15142C10(arg1, state->color, state->color, state->color, 0xFF, &flag);
            arg1 = func_1513F4E4(arg1, combine, &flag);
            arg1 = func_15142B7C(arg1, 1, 0x160600);
            arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[blend][0] | D_800A4AC8[blend][1], &flag);
            if (arg0->flags & 2) {
                index = arg0->tail - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = arg0->position;
                next = points[index].position;
                nextTexture = points[index].color;
                curTexture = nextTexture;
            } else {
                previous = arg0->tail - 1;
                if (previous < 0) {
                    previous = arg0->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = points[previous].position;
                next = points[index].position;
                curTexture = points[previous].color;
                nextTexture = points[index].color;
            }
            vtx->ob[0] = cur.x + points[index].width * scaleX;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z - points[index].width * scaleZ;
            RIBBON_SET_TC(vtx, axis[0], curTexture << 6);
            vtx->tc[axis[1]] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            // RULE-EXCEPTION: uninitialised read, on the flags & 2 path the reference loads previous from its unset home (lw v0,0x98(sp) at 0x150DD83C); setting previous there scores 6395
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - points[index].width * scaleX;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z + points[index].width * scaleZ;
            RIBBON_SET_TC(vtx, axis[0], curTexture << 6);
            RIBBON_SET_TC(vtx, axis[1], (D_80090B60[state->textureIndex].width - 1) << 6);
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                vtx->ob[0] = next.x + points[index].width * scaleX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z - points[index].width * scaleZ;
                RIBBON_SET_TC(vtx, axis[0], nextTexture << 6);
                vtx->tc[axis[1]] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - points[index].width * scaleX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z + points[index].width * scaleZ;
                RIBBON_SET_TC(vtx, axis[0], nextTexture << 6);
                RIBBON_SET_TC(vtx, axis[1], (D_80090B60[state->textureIndex].width - 1) << 6);
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 4, 4, 0);
                gSP1Triangle(arg1++, 0, 1, 2, 0);
                gSP1Triangle(arg1++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[axis[0]] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[axis[0]] -= 0x4000;
                    vtx++;
                }
                curTexture = nextTexture;
                previous = index;
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                // RULE-EXCEPTION: write-only store, the reference copies points[previous] to cur at 0x150DDE50-0x150DDE6C; dropping it scores 5753
                cur = points[previous].position;
                next = points[index].position;
                nextTexture = points[index].color;
            } while (previous != arg0->head);
        }
    }
    return arg1;
}

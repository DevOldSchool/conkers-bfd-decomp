#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_1897A0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void *func_1515C2F0(void *arg0, void *arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    void *temp_v0;
    void *sp3C;

    *(s32 *)((u8 *)arg0 + 0x10) = 0xA;
    temp_v0 = func_15147A80(arg0, (u8 *)arg1 + 0x40, 0x10, 8, 8, 8, 0, 0,
                            arg3, arg4, arg5);
    if (temp_v0 == 0) {
        return 0;
    }
    sp3C = temp_v0;
    func_10022EC0(*(void **)((u8 *)temp_v0 + 0x98), (void *)arg2, 0x3C);
    return sp3C;
}
extern f32 D_800BE9A4;
typedef s32 (*Game1897A0UpdateCallback)(void *);
extern Game1897A0UpdateCallback D_8008B080[];

typedef struct Game1897A0Position {
    s32 values[3];
} Game1897A0Position;

typedef struct Game1897A0TrailPoint {
    Vec3f position;
    f32 width;
} Game1897A0TrailPoint;

typedef struct Game1897A0TrailSettings {
    f32 width;
    f32 velocityX;
    u8 unk_08[4];
    f32 velocityZ;
    f32 gravity;
    u8 flags;
    u8 colorMode;
    u8 alphaMode;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 intensity;
    u8 blend;
    u8 renderMode;
    u8 combineMode;
    u8 unk_22[2];
    s32 geometry;
    s32 geometryMask;
    u8 unk_2C[0xC];
    s8 callbackIndex;
} Game1897A0TrailSettings;

typedef struct Game1897A0Trail {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[9];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F[0x25];
    Vec3f unk_54;
    u8 unk_60[0x24];
    void *buffers[4];
    Game1897A0TrailPoint *points;
    Game1897A0TrailSettings *settings;
} Game1897A0Trail;

s32 func_1515C388(Game1897A0Trail *arg0) {
    Game1897A0TrailSettings *settings = arg0->settings;
    u8 callbackFailed = 0;
    Game1897A0TrailPoint *points = arg0->points;
    Vec3f initial;
    s32 index;

    if (arg0->count) {
        // RULE-EXCEPTION: write-only copy initial, the reference stores the tail point to 0x28($sp) (0x1515C3BC..0x1515C3D0)
        initial = points[arg0->tail].position;
        index = arg0->tail;
        if (index != arg0->head) {
            do {
                // RULE-EXCEPTION: interchangeable, base then index gives addu $v0,$a3,$t6 at 0x1515C3FC; `&points[index]` swaps the operands (scores 10); the twin func_151488C4 forms its point the same way round
                Game1897A0TrailPoint *point = points;

                point += index;
                point->position.x += settings->velocityX * D_800BE9A4;
                point->position.y += point->width * D_800BE9A4 + settings->gravity * D_800BE9A4 * D_800BE9A4 * 0.5f;
                point->position.z += settings->velocityZ * D_800BE9A4;
                point->width += settings->gravity * D_800BE9A4;
                index++;
                if (index == arg0->capacity) {
                    index = 0;
                }
            } while (index != arg0->head);
        }
    }
    if (settings->callbackIndex != -1) {
        callbackFailed = D_8008B080[settings->callbackIndex](arg0) == 0;
    }
    if (arg0->count > 0) {
        arg0->unk_54 = points[arg0->tail].position;
    } else {
        arg0->unk_54.x = 0.0f;
        arg0->unk_54.y = 0.0f;
        arg0->unk_54.z = 0.0f;
    }
    if (callbackFailed != 0) {
        return 0;
    }
    return 1;
}
extern s32 D_800BE9E4;
typedef s32 (*Game1897A0ActionCallback)(void *, void *);
extern Game1897A0ActionCallback D_8008B084[];

s32 func_1515C534(void *arg0) {
    struct Actor {
        u8 pad00[0x1C];
        s16 time;
        u8 pad1E[0x7A];
        void *settings;
    };
    struct Settings {
        f32 value;
        u8 pad04[0x10];
        u8 flags;
        u8 pad15[5];
        u8 intensity;
        u8 pad1B[0x11];
        s16 start;
        s16 slope;
        s16 end;
        u8 paused;
        u8 pad33;
        f32 attenuation;
        u8 pad38;
        s8 callbackIndex;
    } *settings;
    struct Actor *actor = arg0;
    s32 callbackFailed;
    u32 count;

    settings = actor->settings;
    callbackFailed = 0;
    if (settings->callbackIndex != -1) {
        callbackFailed = (D_8008B084[settings->callbackIndex](arg0, settings) == 0) & 0xFF;
    }
    if (callbackFailed == 0) {
        if (settings->flags & 4) {
            s16 time = actor->time;
            s32 newValue;

            if (time < settings->start) {
                newValue = time * settings->slope;
                if (newValue < settings->intensity) {
                    settings->intensity = newValue;
                }
            }
        }
        if ((settings->flags & 8) && actor->time < settings->end && settings->paused == 0) {
            count = D_800BE9E4;
            if (count != 0) {
                do {
                    settings->value *= settings->attenuation;
                    count--;
                } while (count != 0);
            }
        }
    }
    if (callbackFailed != 0) {
        return 0;
    }
    return 1;
}
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
void func_151D5D60(void **, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 D_80090E78[];
extern s32 D_800A4AC8[28][2];
extern u32 D_800D2C9C;

Gfx *func_1515C6F4(Game1897A0Trail *arg0, Gfx *gdl, s16 viewport) {
    Vtx *vertices;
    Game1897A0TrailSettings *settings;
    u8 changed;
    Vec3f current;
    Vec3f previous;
    Game1897A0TrailPoint *points;
    s32 index;
    Vec3f *eye;
    s32 next;
    s32 stepS;
    s32 stepAlpha;
    s32 s;
    s32 fade;
    f32 dx, dy, dz;
    f32 ex, ey, ez;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;
    f32 nx, ny, nz;
    f32 lengthSq;
    s32 fadeAlpha;

    if (arg0->count >= 2) {
        func_151D5D60(arg0->buffers, viewport, (arg0->capacity * 2 + 10) * sizeof(Vtx), (void **)&vertices, NULL);
        if (vertices != NULL) {
            settings = arg0->settings;
            changed = 1;
            eye = (Vec3f *)&D_800DBFF0[viewport].unk2F8;
            points = arg0->points;
            func_151441A4(&red, &green, &blue, &alpha, settings->red, settings->green, settings->blue,
                          settings->intensity, settings->red2, settings->green2, settings->blue2,
                          settings->alpha, settings->blend, settings->colorMode);
            func_151442FC(&red2, &green2, &blue2, &alpha2, settings->red, settings->green, settings->blue,
                          settings->intensity, settings->red2, settings->green2, settings->blue2,
                          settings->alpha, settings->blend, settings->alphaMode);
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)D_80090E78, 0, 0, 0, 0, 0x42, 0, 0, &changed, 0x3E);
            gdl = func_1513F4E4(gdl, settings->combineMode, &changed);
            gdl = func_15142B7C(gdl, settings->geometry, settings->geometryMask);
            gdl = func_15142CF0(gdl, 0, 0, red, green, blue, alpha, &changed);
            gdl = func_15142C10(gdl, red2, green2, blue2, alpha2, &changed);
            gdl = func_15142FBC(gdl, ((settings->flags & 1) ? 0x100000 : 0) | 0x80000 | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
                                D_800A4AC8[settings->renderMode][0] | D_800A4AC8[settings->renderMode][1], &changed);
            index = arg0->head - 1;
            index = (index < 0) ? arg0->capacity - 1 : index;
            next = index - 1;
            next = (next < 0) ? arg0->capacity - 1 : next;
            previous = points[index].position;
            current = points[next].position;
            stepS = 0x800 / (arg0->count - 1);
            stepAlpha = 0xFF / (arg0->count - 1);
            dx = previous.x - current.x;
            dy = previous.y - current.y;
            dz = previous.z - current.z;
            ex = previous.x - eye->x;
            ey = previous.y - eye->y;
            ez = previous.z - eye->z;
            nx = dy * ez - ey * dz;
            ny = dz * ex - ez * dx;
            nz = dx * ey - ex * dy;
            lengthSq = nx * nx + ny * ny + nz * nz;
            if (lengthSq == 0.0f) {
                nx = 0.0f;
                ny = 0.0f;
                nz = 0.0f;
            } else {
                f32 scale;

                scale = settings->width / sqrtf(lengthSq);
                nx *= scale;
                ny *= scale;
                nz *= scale;
            }
            vertices->v.ob[0] = previous.x + nx;
            vertices->v.ob[1] = previous.y + ny;
            vertices->v.ob[2] = previous.z + nz;
            vertices->v.tc[0] = 0;
            vertices->v.tc[1] = 0x3FF;
            vertices->v.cn[0] = 0xFF;
            vertices->v.cn[1] = 0xFF;
            vertices->v.cn[2] = 0xFF;
            vertices->v.cn[3] = 0;
            vertices->v.flag = 0;
            vertices++;
            vertices->v.ob[0] = previous.x - nx;
            vertices->v.ob[1] = previous.y - ny;
            vertices->v.ob[2] = previous.z - nz;
            vertices->v.tc[0] = 0;
            vertices->v.tc[1] = 0;
            vertices->v.cn[0] = 0xFF;
            vertices->v.cn[1] = 0xFF;
            vertices->v.cn[2] = 0xFF;
            vertices->v.cn[3] = 0;
            vertices->v.flag = 0;
            vertices++;
            s = stepS;
            fade = stepAlpha;
            do {
                index = next;
                dx = previous.x - current.x;
                dy = previous.y - current.y;
                dz = previous.z - current.z;
                ex = current.x - eye->x;
                ey = current.y - eye->y;
                ez = current.z - eye->z;
                nx = dy * ez - ey * dz;
                ny = dz * ex - ez * dx;
                nz = dx * ey - ex * dy;
                lengthSq = nx * nx + ny * ny + nz * nz;
                if (lengthSq == 0.0f) {
                    nx = 0.0f;
                    ny = 0.0f;
                    nz = 0.0f;
                } else {
                    f32 scale;

                    scale = settings->width / sqrtf(lengthSq);
                    nx *= scale;
                    ny *= scale;
                    nz *= scale;
                }
                fadeAlpha = (settings->alpha * fade) >> 8;
                fade += stepAlpha;
                vertices->v.ob[0] = current.x + nx;
                vertices->v.ob[1] = current.y + ny;
                vertices->v.ob[2] = current.z + nz;
                vertices->v.tc[0] = s;
                vertices->v.tc[1] = 0x3FF;
                vertices->v.cn[0] = 0xFF;
                vertices->v.cn[1] = 0xFF;
                vertices->v.cn[2] = 0xFF;
                vertices->v.cn[3] = fadeAlpha;
                vertices->v.flag = 0;
                vertices++;
                vertices->v.ob[0] = current.x - nx;
                vertices->v.ob[1] = current.y - ny;
                vertices->v.ob[2] = current.z - nz;
                vertices->v.tc[0] = s;
                s += stepS;
                vertices->v.tc[1] = 0;
                vertices->v.cn[0] = 0xFF;
                vertices->v.cn[1] = 0xFF;
                vertices->v.cn[2] = 0xFF;
                vertices->v.cn[3] = fadeAlpha;
                vertices->v.flag = 0;
                vertices++;
                gSPVertex(gdl++, vertices - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (--next < 0) {
                    next = arg0->capacity - 1;
                }
                previous = current;
                current = points[next].position;
            } while (index != arg0->tail);
        }
    }
    return gdl;
}

s32 func_1515CF9C(Game1897A0Trail *arg0, u8 *arg1) {
    s8 count;

    count = arg0->count;
    if (count < arg0->capacity - 1) {
        Game1897A0TrailPoint *points = arg0->points;

        arg0->count = count + 1;
        points[arg0->head].position = arg0->position;
        points[arg0->head].width = *(f32 *)(arg1 + 8);
        arg0->head++;
        if (arg0->head == arg0->capacity) {
            arg0->head = 0;
        }
    } else {
        *(s8 *)(arg1 + 0x39) = -1;
    }
    return 1;
}
s32 func_1515D030(void *arg0, s32 arg1) {
    s32 var_v1;
    s8 temp_v0;

    temp_v0 = *(s8 *)((u8 *)arg0 + 0x2C);
    var_v1 = 1;
    if (temp_v0 >= 3) {
        *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (temp_v0 - 1);
        *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(s8 *)((u8 *)arg0 + 0x2E) - 1);
        if (*(s8 *)((u8 *)arg0 + 0x2E) < 0) {
            *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(u8 *)((u8 *)arg0 + 0x25) - 1);
        }
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

s32 func_1515D088(void *arg0) {
    s32 temp_v0;
    struct { void *owner; f32 value; s8 selector; } packet;

    packet.selector = (s8)*(s32 *)((u8 *)arg0 + 0x18);
    temp_v0 = (u8)packet.selector;
    if ((temp_v0 < 0) || (temp_v0 >= 2)) {
        return 0;
    }
    packet.owner = arg0;
    packet.value = 0.0f;
    temp_v0 = (s32)func_151491F4(0x12C, -1, 0x11, 0, 0xD, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0((u8 *)temp_v0 + 0x28, &packet, 0xC);
    }
    return temp_v0;
}

typedef struct Game1897A0EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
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
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1897A0EmitterParticle;

typedef struct Game1897A0EmitterSettings {
    f32 field0;
    f32 field4;
    s32 field8;
    s32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    s32 field28;
    s32 field2C;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    s16 field38;
    f32 field3C;
} Game1897A0EmitterSettings;

typedef struct Game1897A0EmitterState {
    s16 *origin;
    f32 accumulator;
    u8 selector;
} Game1897A0EmitterState;

typedef struct Game1897A0EmitterOwner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x1B];
    Game1897A0EmitterState state28;
} Game1897A0EmitterOwner;

void func_15143794(s16, s16, f32, void *);
void func_15152B38(void *, u8, s32);
f32 func_150ADA68();
extern Game1897A0EmitterSettings D_800A64A0[];

void func_1515D130(Game1897A0EmitterOwner *arg0) {
    Game1897A0EmitterSettings *settings;
    Game1897A0EmitterState *state;
    Game1897A0EmitterParticle descriptor;
    s32 random;

    settings = &D_800A64A0[arg0->state28.selector];
    state = &arg0->state28;
    state->accumulator += settings->field0 + func_150ADA68() * settings->field4;
    if (state->accumulator > 1.0f) {
        do {
            descriptor.field0 = settings->field8;
            descriptor.field4 = settings->fieldC;
            descriptor.field14 = settings->field10;
            descriptor.field18 = settings->field14;
            descriptor.field1C = settings->field18;
            descriptor.field20 = settings->field1C;
            descriptor.field24 = settings->field20;
            descriptor.field28 = settings->field24;
            descriptor.field2C = 0;
            descriptor.field2E = 0xFF;
            descriptor.field30 = -0x3F;
            descriptor.field32 = 0x50;
            descriptor.field34 = settings->field28;
            descriptor.field38 = settings->field2C;
            descriptor.field3C = settings->field30;
            descriptor.field3E = settings->field32;
            descriptor.field40 = 1;
            descriptor.fields42[0] = 0xC;
            descriptor.fields42[1] = 2;
            descriptor.fields42[2] = 3;
            descriptor.fields42[3] = 0xB4;
            descriptor.fields42[4] = 0;
            descriptor.fields42[5] = 0;
            descriptor.fields42[6] = 0x9B;
            descriptor.fields42[7] = 0x32;
            descriptor.fields42[8] = 0x64;
            descriptor.fields42[9] = 0;
            descriptor.fields42[10] = 0x64;
            descriptor.fields42[11] = 0xFF;
            descriptor.fields42[12] = 0xFF;
            descriptor.fields42[13] = 0xFF;
            descriptor.fields42[14] = 0xFF;
            descriptor.fields42[15] = 0;
            descriptor.fields42[16] = 0;
            descriptor.fields42[17] = 0;
            descriptor.fields42[18] = 0;
            descriptor.fields42[19] = 0xFF;
            descriptor.fields42[20] = 0;
            descriptor.fields42[21] = 1;
            descriptor.fields42[22] = 0x24;
            descriptor.field5C = 0x200005;
            descriptor.field60 = 0x60600;
            descriptor.field64 = settings->field34;
            descriptor.field66 = settings->field36;
            descriptor.field68 = settings->field38;
            descriptor.field6A = 0;
            descriptor.field6C = settings->field3C;
            descriptor.fields70[0] = -1;
            descriptor.fields70[1] = 0;
            random = func_150ADA20();
            func_15143794((s16)(random & 0xFF),
                         (s16)(0x40 - (func_150ADA20() & 0x7F)),
                         (f32)state->origin[3], &descriptor.position8);
            descriptor.position8.x += (f32)state->origin[0];
            descriptor.position8.y += (f32)state->origin[1];
            descriptor.position8.z += (f32)state->origin[2];
            func_15152B38(&descriptor, arg0->fieldC, arg0->field1);
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

/*
 * This unit's complete .data section, 0x8008B080-0x8008B08C plus end-of-object padding to 0x8008B090.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1897A0UpdateCallback D_8008B080[] = { NULL };
Game1897A0ActionCallback D_8008B084[] = {
    (Game1897A0ActionCallback)func_1515CF9C,
    (Game1897A0ActionCallback)func_1515D030,
};

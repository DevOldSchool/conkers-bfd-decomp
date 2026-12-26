#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1897A0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void *memcpy(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void *func_1515C2F0(void *arg0, void *arg1, s32 arg2, s32 arg3, u8 arg4, s32 group) {
    TrailEffect *temp_v0;
    TrailEffect *sp3C;

    ((TrailEffectParams *)arg0)->callbackSet = 0xA;
    temp_v0 = func_15147A80(arg0, (void *)((s32)arg1 + 0x40), 0x10, 8, 8, 8, 0, 0,
                            arg3, arg4, group);
    if (temp_v0 == 0) {
        return 0;
    }
    sp3C = temp_v0;
    memcpy(temp_v0->data, (void *)arg2, 0x3C);
    return sp3C;
}

typedef struct Game1897A0TrailPoint {
    Vec3f position;
    f32 velocityY;
} Game1897A0TrailPoint;

typedef struct Game1897A0TrailSettings {
    f32 width;
    f32 velocityX;
    f32 velocityY;          // start value of a point's vertical speed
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
    s16 fadeOutStart;       // with flag 4, alpha is at most timer * fadeOutRate once the falling timer is below this
    s16 fadeOutRate;
    s16 widthDecayStart;    // with flag 8, width is multiplied by widthDecayFactor once the timer is below this
    u8 widthDecayPaused;
    u8 pad33;
    f32 widthDecayFactor;   // gFrameTicks times per update
    s8 callbackIndex;       // into D_8008B080, -1 for none
    s8 updateCallbackIndex; // into D_8008B084, -1 for none
} Game1897A0TrailSettings;

s32 func_1515C388(TrailEffect *arg0) {
    Game1897A0TrailSettings *settings = arg0->data;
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
                point->position.x += settings->velocityX * gFrameTimeStep;
                point->position.y += point->velocityY * gFrameTimeStep + settings->gravity * gFrameTimeStep * gFrameTimeStep * 0.5f;
                point->position.z += settings->velocityZ * gFrameTimeStep;
                point->velocityY += settings->gravity * gFrameTimeStep;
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
typedef s32 (*Game1897A0ActionCallback)(void *, void *);

s32 func_1515C534(TrailEffect *arg0) {
    Game1897A0TrailSettings *settings;
    s32 callbackFailed;
    u32 count;

    settings = arg0->data;
    callbackFailed = 0;
    if (settings->updateCallbackIndex != -1) {
        callbackFailed = (D_8008B084[settings->updateCallbackIndex](arg0, settings) == 0) & 0xFF;
    }
    if (callbackFailed == 0) {
        if (settings->flags & 4) {
            s16 time = arg0->timer;
            s32 newValue;

            if (time < settings->fadeOutStart) {
                newValue = time * settings->fadeOutRate;
                if (newValue < settings->alpha) {
                    settings->alpha = newValue;
                }
            }
        }
        if ((settings->flags & 8) && arg0->timer < settings->widthDecayStart && settings->widthDecayPaused == 0) {
            count = gFrameTicks;
            if (count != 0) {
                do {
                    settings->width *= settings->widthDecayFactor;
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
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
void func_151D5D60(void **, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Gfx *func_1515C6F4(TrailEffect *arg0, Gfx *gdl, s16 viewport) {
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
            settings = arg0->data;
            changed = 1;
            eye = &gCameras[viewport].position;
            points = arg0->points;
            func_151441A4(&red, &green, &blue, &alpha, settings->red, settings->green, settings->blue,
                          settings->intensity, settings->red2, settings->green2, settings->blue2,
                          settings->alpha, settings->blend, settings->colorMode);
            func_151442FC(&red2, &green2, &blue2, &alpha2, settings->red, settings->green, settings->blue,
                          settings->intensity, settings->red2, settings->green2, settings->blue2,
                          settings->alpha, settings->blend, settings->alphaMode);
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[66], 0, 0, 0, 0, 0x42, 0, 0, &changed, 0x3E);
            gdl = render_set_combine_mode(gdl, settings->combineMode, &changed);
            gdl = render_set_geometry_mode(gdl, settings->geometry, settings->geometryMask);
            gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &changed);
            gdl = render_set_env_color(gdl, red2, green2, blue2, alpha2, &changed);
            gdl = render_set_other_mode(gdl, ((settings->flags & 1) ? 0x100000 : 0) | 0x80000 | D_800D2C9C | 0x2000 | 0xC00 | 0x80 | 0x20,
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

s32 func_1515CF9C(TrailEffect *arg0, Game1897A0TrailSettings *arg1) {
    s8 count;

    count = arg0->count;
    if (count < arg0->capacity - 1) {
        Game1897A0TrailPoint *points = arg0->points;

        arg0->count = count + 1;
        points[arg0->head].position = arg0->position;
        points[arg0->head].velocityY = arg1->velocityY;
        arg0->head++;
        if (arg0->head == arg0->capacity) {
            arg0->head = 0;
        }
    } else {
        arg1->updateCallbackIndex = -1;
    }
    return 1;
}
s32 func_1515D030(TrailEffect *arg0, s32 arg1) {
    s32 var_v1;
    s8 temp_v0;

    temp_v0 = arg0->count;
    var_v1 = 1;
    if (temp_v0 >= 3) {
        arg0->count = (s8) (temp_v0 - 1);
        arg0->head = (s8)(arg0->head - 1);
        if (arg0->head < 0) {
            arg0->head = (s8)(arg0->capacity - 1);
        }
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

s32 func_1515D088(struct178 *arg0) {
    s32 temp_v0;
    struct { void *owner; f32 value; s8 selector; } packet;

    packet.selector = (s8)arg0->unk_18.w;
    temp_v0 = (u8)packet.selector;
    if ((temp_v0 < 0) || (temp_v0 >= 2)) {
        return 0;
    }
    packet.owner = arg0;
    packet.value = 0.0f;
    temp_v0 = (s32)timer_callback_object_create_without_draw_callback(0x12C, -1, 0x11, 0, 0xD, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy((TimedEffect *)temp_v0 + 1, &packet, 0xC);
    }
    return temp_v0;
}

typedef struct Game1897A0EmitterParticle {
    s32 countBase;
    s32 countRange;
    Vec3f position8;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 kind;
    u8 fields42[23];
    s32 flags;
    s32 mode;
    s16 duration;
    s16 period;
    s16 repeat;
    u8 field6A;
    f32 scale;
    s8 fields70[4];
} Game1897A0EmitterParticle;

typedef struct Game1897A0EmitterSettings {
    f32 field0;
    f32 field4;
    s32 countBase;
    s32 countRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 duration;
    s16 period;
    s16 repeat;
    f32 scale;
} Game1897A0EmitterSettings;

/* The settings of the two emitter kinds: func_1515D130 takes the row of the effect's selector, and
 * func_1515D088 creates the effect only for selector 0 or 1. Row 0 is all zero.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1897A0EmitterSettings D_800A64A0[2] = {
    { 0.0f, 0.0f, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0.0f },
    { 0.0f, 0.033f, 5, 15, 6.0f, 9.0f, -2.2050002f, 0.753f, 20.1f, 10.1f, 3, 4, 16, 9, 6, 42, 6, 0.99000007f },
};

typedef struct Game1897A0EmitterState {
    s16 *origin;
    f32 accumulator;
    u8 selector;
} Game1897A0EmitterState;

typedef struct Game1897A0EmitterOwner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x1B];
    Game1897A0EmitterState state28;
} Game1897A0EmitterOwner;

void math_spherical_to_vector(s16, s16, f32, void *);
void func_15152B38(void *, u8, s32);
f32 func_150ADA68();

void func_1515D130(Game1897A0EmitterOwner *arg0) {
    const Game1897A0EmitterSettings *settings;
    Game1897A0EmitterState *state;
    Game1897A0EmitterParticle descriptor;
    s32 random;

    settings = &D_800A64A0[arg0->state28.selector];
    state = &arg0->state28;
    state->accumulator += settings->field0 + func_150ADA68() * settings->field4;
    if (state->accumulator > 1.0f) {
        do {
            descriptor.countBase = settings->countBase;
            descriptor.countRange = settings->countRange;
            descriptor.sizeBase = settings->sizeBase;
            descriptor.sizeRange = settings->sizeRange;
            descriptor.spreadBase = settings->spreadBase;
            descriptor.spreadRange = settings->spreadRange;
            descriptor.speedBase = settings->speedBase;
            descriptor.speedRange = settings->speedRange;
            descriptor.yawBase = 0;
            descriptor.yawRange = 0xFF;
            descriptor.pitchBase = -0x3F;
            descriptor.pitchRange = 0x50;
            descriptor.burstBase = settings->burstBase;
            descriptor.burstRange = settings->burstRange;
            descriptor.lifeBase = settings->lifeBase;
            descriptor.lifeRange = settings->lifeRange;
            descriptor.kind = 1;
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
            descriptor.flags = 0x200005;
            descriptor.mode = 0x60600;
            descriptor.duration = settings->duration;
            descriptor.period = settings->period;
            descriptor.repeat = settings->repeat;
            descriptor.field6A = 0;
            descriptor.scale = settings->scale;
            descriptor.fields70[0] = -1;
            descriptor.fields70[1] = 0;
            random = func_150ADA20();
            math_spherical_to_vector((s16)(random & 0xFF),
                         (s16)(0x40 - (func_150ADA20() & 0x7F)),
                         (f32)state->origin[3], &descriptor.position8);
            descriptor.position8.x += (f32)state->origin[0];
            descriptor.position8.y += (f32)state->origin[1];
            descriptor.position8.z += (f32)state->origin[2];
            func_15152B38(&descriptor, arg0->fieldC, arg0->group);
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

/*
 * This unit's complete .data section, 0x8008B080-0x8008B08C plus end-of-object padding to 0x8008B090.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008B080[])(void *) = { NULL };
s32 (*D_8008B084[])(void *, void *) = {
    (Game1897A0ActionCallback)func_1515CF9C,
    (Game1897A0ActionCallback)func_1515D030,
};

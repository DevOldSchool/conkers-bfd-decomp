#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12E540.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15101378
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100111C8(u16);

void func_15101090(void *arg0) {
    u8 *p;

    p = (u8 *)arg0 + 0x110;
    if (*(u16 *)(p + 0x90) != 0) {
        func_100111C8(*(u16 *)(p + 0x90));
    }
    if (*(void **)(p + 0x28) != NULL) {
        func_1516972C(*(void **)(p + 0x28));
    }
    if (*(void **)(p + 0x2C) != NULL) {
        func_1516972C(*(void **)(p + 0x2C));
    }
    if (*(void **)(p + 0x24) != NULL) {
        func_1516972C(*(void **)(p + 0x24));
    }
    if (*(void **)(p + 0x30) != NULL) {
        func_1516972C(*(void **)(p + 0x30));
    }
    if (*(void **)(p + 0x34) != NULL) {
        func_1516972C(*(void **)(p + 0x34));
    }
    func_1513CA6C(arg0);
}

void func_15101148(void *arg0) {
    u8 *p;

    p = (u8 *)arg0 + 0x110;
    if (*(void **)(p + 0x28) != NULL) {
        func_1516979C(*(void **)(p + 0x28));
    }
    if (*(void **)(p + 0x2C) != NULL) {
        func_1516979C(*(void **)(p + 0x2C));
    }
    if (*(void **)(p + 0x24) != NULL) {
        func_1516979C(*(void **)(p + 0x24));
    }
    if (*(void **)(p + 0x30) != NULL) {
        func_1516979C(*(void **)(p + 0x30));
    }
    if (*(void **)(p + 0x34) != NULL) {
        func_1516979C(*(void **)(p + 0x34));
    }
    func_1513CAA0(arg0);
}

void func_151011E8(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x124) + 0x110;
    *(s32 *)(temp_v0 + 0x28) = 0;
    func_1513CA6C(arg0);
}

void func_15101210(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x124) + 0x110;
    *(s32 *)(temp_v0 + 0x28) = 0;
    func_1513CAA0(arg0);
}

void func_15101238(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x18) + 0x110;
    *(s32 *)(temp_v0 + 0x2C) = 0;
    func_151617C4(arg0);
}

void func_15101260(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x18) + 0x110;
    *(s32 *)(temp_v0 + 0x2C) = 0;
    func_151617E4(arg0);
}

void func_15101288(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xD0) + 0x110;
    *(s32 *)(temp_v0 + 0x24) = 0;
    func_1513173C(arg0);
}

void func_151012B0(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xD0) + 0x110;
    *(s32 *)(temp_v0 + 0x24) = 0;
    func_1513175C(arg0);
}

void func_151012D8(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x170) + 0x110;
    *(s32 *)(temp_v0 + 0x30) = 0;
    func_151411A4(arg0);
}

void func_15101300(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x170) + 0x110;
    *(s32 *)(temp_v0 + 0x30) = 0;
    func_151411C4(arg0);
}
void func_15101328(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xA8) + 0x110;
    *(s32 *)(temp_v0 + 0x34) = 0;
    func_1513173C(arg0);
}
void func_15101350(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xA8) + 0x110;
    *(s32 *)(temp_v0 + 0x34) = 0;
    func_1513175C(arg0);
}
typedef struct Game12E540Hit1378 {
    s16 unk_0[9];
} Game12E540Hit1378;

typedef struct Game12E540Matrix1378 {
    f32 m[4][4];
} Game12E540Matrix1378;

typedef struct Game12E540Aim1378 {
    u8 unk_0[0xB4];
    f32 distance;
    Vec3f point;
    u8 unk_C4[0x24];
    Vec3f direction;
    Game12E540Hit1378 hit;
    u8 unk_106[0x3];
    u8 kind;
} Game12E540Aim1378;

typedef struct Game12E540Owner1378 {
    s32 active;
    u8 unk_4[0x37];
    u8 unk_3B;
    u8 unk_3C[0x38];
    u8 unk_74;
    u8 unk_75[0x15F];
    Game12E540Matrix1378 *matrices;
    u8 unk_1D8[0x144];
    Game12E540Aim1378 *aim;
} Game12E540Owner1378;

typedef struct Game12E540Beam1378 {
    u8 unk_0[0x38];
    f32 unk_38;
    f32 unk_3C;
    Vec3f position;
    u8 unk_4C[0x5C];
    f32 unk_A8;
    f32 unk_AC;
    u8 unk_B0[0x24];
    u8 flags;
} Game12E540Beam1378;

typedef struct Game12E540MarkState1378 {
    u8 flags;
    u8 unk_1;
    Game12E540Hit1378 hit;
} Game12E540MarkState1378;

typedef struct Game12E540Mark1378 {
    u8 unk_0[0x34];
    Vec3f position;
    u8 unk_40[0xD0];
    Game12E540MarkState1378 state;
} Game12E540Mark1378;

typedef struct Game12E540LightData1378 {
    u8 unk_0[0x9];
    u8 hidden;
    u8 unk_A[0x4];
    s16 x;
    s16 y;
    s16 z;
} Game12E540LightData1378;

typedef struct Game12E540Light1378 {
    u8 unk_0[0x14];
    Game12E540LightData1378 *data;
} Game12E540Light1378;

typedef struct Game12E540Trail1378 {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0xC];
    s32 unk_58;
    u8 unk_5C[0x118];
    u8 flags;
} Game12E540Trail1378;

typedef struct Game12E540FlareState1378 {
    u8 unk_0[0x4];
    u8 flags;
} Game12E540FlareState1378;

typedef struct Game12E540Flare1378 {
    u8 unk_0[0x40];
    Vec3f position;
    u8 unk_4C[0x5C];
    Game12E540FlareState1378 state;
} Game12E540Flare1378;

typedef struct Game12E540State1378 {
    Game12E540Owner1378 *owner;
    u8 id;
    u8 unk_5[0x3];
    Vec3f unk_8;
    Vec3f unk_14;
    u8 bone;
    u8 unk_21[0x2];
    u8 flags;
    Game12E540Beam1378 *beam;
    Game12E540Mark1378 *mark;
    Game12E540Light1378 *light;
    Game12E540Trail1378 *trail;
    Game12E540Flare1378 *flare;
    f32 scale;
    u8 unk_3C[0x8];
    f32 distance;
} Game12E540State1378;

typedef struct Game12E540Emitter1378 {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0xC4];
    Game12E540State1378 state;
} Game12E540Emitter1378;

s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void func_15143134(f32 *, f32 *, s32);
extern u8 D_800C35EA;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15101378 CURRENT (11081) */
s8 func_15101378(Game12E540Emitter1378 *arg0) {
    s8 result;
    s32 kind;
    Game12E540Owner1378 *owner;
    u8 found;
    Game12E540Hit1378 hit;
    Vec3f delta;
    u8 visible;
    Game12E540Matrix1378 *matrix;
    Vec3f offset;
    s32 surface;
    f32 inverse;
    Game12E540Aim1378 *aim;
    Game12E540MarkState1378 *markState;
    Game12E540State1378 *state;
    Game12E540Mark1378 *mark;
    Game12E540Flare1378 *flare;
    Game12E540Light1378 *light;

    result = 1;
    owner = arg0->state.owner;
    state = &arg0->state;
    if (owner->active == 0 || owner->unk_3B != state->id) {
        result = 0;
    } else {
        visible = 1;
        kind = 0;
        if (owner->matrices != NULL && (D_800C35EA != 1 || (owner->unk_74 & 0xF) != 0xF)) {
            matrix = &owner->matrices[state->bone];
            func_15143134(&state->unk_8.x, &arg0->start.x, (s32)matrix);
            if (state->flags & 2) {
                aim = owner->aim;
                kind = aim->kind;
                if (kind != 0) {
                    arg0->end = aim->point;
                    state->distance = owner->aim->distance;
                    hit = owner->aim->hit;
                    delta.x = arg0->end.x - arg0->start.x;
                    delta.y = arg0->end.y - arg0->start.y;
                    delta.z = arg0->end.z - arg0->start.z;
                } else {
                    visible = 0;
                    kind = 2;
                    state->distance = 2000.0f;
                    delta.x = owner->aim->direction.x * 2000.0f;
                    delta.y = owner->aim->direction.y * 2000.0f;
                    delta.z = owner->aim->direction.z * 2000.0f;
                    arg0->end.x = arg0->start.x + delta.x;
                    arg0->end.y = arg0->start.y + delta.y;
                    arg0->end.z = arg0->start.z + delta.z;
                }
            } else {
                func_15143134(&state->unk_14.x, &offset.x, (s32)matrix);
                offset.x -= arg0->start.x;
                offset.y -= arg0->start.y;
                offset.z -= arg0->start.z;
                if (func_150AC9C0(arg0->start.x, arg0->start.y, arg0->start.z, offset.x, offset.y, offset.z, &surface,
                                  hit.unk_0, &arg0->end.x, &arg0->end.y, &arg0->end.z, NULL, NULL, NULL, 0.0f) != 0) {
                    delta.x = arg0->end.x - arg0->start.x;
                    delta.y = arg0->end.y - arg0->start.y;
                    delta.z = arg0->end.z - arg0->start.z;
                    found = 1;
                    state->distance = func_15143E64(&delta);
                } else {
                    found = 0;
                }
                kind = found;
            }
        }
        if (kind != 0) {
            state->flags |= 1;
            mark = state->mark;
            if (mark != NULL) {
                if (kind == 1 && visible) {
                    if (state->distance > 40.0f) {
                        inverse = 1.0f / state->distance;
                        mark->position.x = arg0->end.x - delta.x * inverse * 20.0f;
                        mark->position.y = arg0->end.y - delta.y * inverse * 20.0f;
                        mark->position.z = arg0->end.z - delta.z * inverse * 20.0f;
                    } else {
                        mark->position = arg0->end;
                    }
                    markState = &mark->state;
                    markState->hit = hit;
                    markState->flags |= 1;
                } else {
                    markState = &mark->state;
                    markState->flags &= 0xFFFE;
                }
            }
            flare = state->flare;
            if (flare != NULL) {
                if ((kind == 2 || kind == 3) && visible) {
                    flare->position = arg0->end;
                    flare->state.flags |= 1;
                } else {
                    flare->state.flags &= ~1;
                }
            }
            light = state->light;
            if (light != NULL) {
                light->data->x = arg0->end.x;
                light->data->y = arg0->end.y;
                light->data->z = arg0->end.z;
                if (visible) {
                    light->data->hidden = 0;
                } else {
                    light->data->hidden = 1;
                }
            }
            if (state->beam != NULL) {
                state->beam->position = arg0->start;
                state->beam->unk_38 = state->beam->unk_A8 * state->scale;
                state->beam->flags |= 1;
                state->beam->unk_3C = state->beam->unk_AC * state->scale;
            }
            if (state->trail != NULL) {
                state->trail->start = arg0->start;
                state->trail->end = arg0->end;
                state->trail->flags |= 1;
                state->trail->unk_58 &= ~4;
            }
        } else {
            state->flags &= 0xFFFE;
            if (state->mark != NULL) {
                state->mark->state.flags &= ~1;
            }
            if (state->light != NULL) {
                state->light->data->hidden = 1;
            }
            if (state->beam != NULL) {
                state->beam->flags &= ~1;
            }
            if (state->trail != NULL) {
                state->trail->flags &= ~1;
            }
            if (state->flare != NULL) {
                state->flare->state.flags &= ~1;
            }
        }
    }
    return result;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15101378 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_12E540/func_15101378.s")
void *func_10022EC0(void *, const void *, u32);
f32 func_15047D60(f32);
s32 func_15144B34(s32);
void func_15145548(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct Game12E540Target {
    u8 unk_0[0x197];
    u8 unk_197;
} Game12E540Target;

typedef struct Game12E540Owner {
    u8 unk_0[0x31C];
    Game12E540Target *unk_31C;
} Game12E540Owner;

typedef struct Game12E540BeamState {
    Game12E540Owner *owner;
    u8 unk_4[0x1E];
    u8 unk_22;
    u8 flags;
    u8 unk_24[0x14];
    f32 width;
    u8 unk_3C[8];
    f32 maxLength;
    f32 unk_48;
    f32 unk_4C;
    f32 phase;
    u8 unk_54[4];
    f32 unk_58;
} Game12E540BeamState;

typedef struct Game12E540Beam {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x74];
    Vtx_t vertexTemplate[4];
    Vtx_t *buffers[4];
    Game12E540BeamState state;
} Game12E540Beam;

Vtx_t *func_151019C4(Game12E540Beam *arg0, s16 arg1) {
    s32 w;
    Vtx_t *vtx;
    Vtx_t *start;
    Vec3f *camera;
    Vec3f dir;
    Vec3f out;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 nz;
    f32 ny;
    f32 nx;
    f32 lenSq;
    s32 e;
    s32 s;
    Vec3f p0;
    Vec3f p1;
    f32 len;
    u8 fresh;
    Game12E540BeamState *state;
    s32 d;

    state = &arg0->state;
    if (arg1 == state->unk_22 && (state->owner == NULL || state->owner->unk_31C->unk_197 != 0)) {
        return NULL;
    }
    if (state->flags & 1) {
        f32 k;

        func_151D5D60(arg0->buffers, arg1, sizeof(arg0->vertexTemplate), (void **)&vtx, &fresh);
        start = vtx;
        if (vtx != NULL) {
            if (fresh) {
                func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, sizeof(arg0->vertexTemplate));
                func_10022EC0(arg0->buffers[arg1] + 4, arg0->vertexTemplate, sizeof(arg0->vertexTemplate));
            }
        } else {
            return NULL;
        }
        camera = (Vec3f *)func_15144B34(arg1);
        p0 = arg0->start;
        if (3508.0f < state->maxLength) {
            f32 scale = 3508.0f / state->maxLength;
            dir.x = (arg0->end.x - p0.x) * scale;
            dir.y = (arg0->end.y - p0.y) * scale;
            dir.z = (arg0->end.z - p0.z) * scale;
            p1.x = p0.x + dir.x;
            p1.y = p0.y + dir.y;
            p1.z = p0.z + dir.z;
            len = 3508.0f;
        } else {
            p1 = arg0->end;
            dir.x = p1.x - p0.x;
            dir.y = p1.y - p0.y;
            dir.z = p1.z - p0.z;
            len = state->maxLength;
        }
        func_15145548(&p0, &dir, camera, &out, NULL);
        dx = out.x - camera->x;
        dy = out.y - camera->y;
        dz = out.z - camera->z;
        nx = dir.y * dz - dy * dir.z;
        ny = dir.z * dx - dz * dir.x;
        nz = dir.x * dy - dx * dir.y;
        lenSq = nx * nx + ny * ny + nz * nz;
        if (lenSq == 0.0f) {
            nx = 0.0f;
            ny = 0.0f;
            nz = 0.0f;
        } else {
            k = state->width / sqrtf(lenSq);
            nx *= k;
            ny *= k;
            nz *= k;
        }
        {
            f32 wave = func_15047D60(state->phase);
            f32 amp = state->unk_48 + state->unk_4C * wave;

            s = state->unk_58;
            e = state->unk_58 + len * amp;
            d = e - s;
        }
        if (e >= 0x8000 || s < -0x8000) {
            w = s;
            while (w > 0x2000) {
                w -= 0x2000;
            }
            while (w < 0) {
                w += 0x2000;
            }
            s = w - 0x8000;
            e = w + d - 0x8000;
        }
        vtx->ob[0] = p1.x + nx;
        vtx->ob[1] = p1.y + ny;
        vtx->ob[2] = p1.z + nz;
        vtx->tc[1] = 0;
        vtx->tc[0] = e;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p1.x - nx;
        vtx->ob[1] = p1.y - ny;
        vtx->ob[2] = p1.z - nz;
        vtx->tc[1] = 0x7C0;
        vtx->tc[0] = e;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p0.x - nx;
        vtx->ob[1] = p0.y - ny;
        vtx->ob[2] = p0.z - nz;
        vtx->tc[1] = 0x7C0;
        vtx->tc[0] = s;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p0.x + nx;
        vtx->ob[1] = p0.y + ny;
        vtx->ob[2] = p0.z + nz;
        vtx->tc[1] = 0;
        vtx->tc[0] = s;
        vtx->flag = 0;
        return start;
    }
    return NULL;
}

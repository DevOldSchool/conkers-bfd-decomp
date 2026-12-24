#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12E540.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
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

/* The payload of the beam that holds the others; each of them clears its pointer here when it ends. */
typedef struct Game12E540Children {
    u8 unk_00[0x24];
    SpriteEffect *unk_24;
    BeamEffect *unk_28;
    LightEffect *unk_2C;
    FlareBeamEffect *unk_30;
    SpriteEffect *unk_34;
} Game12E540Children;

/* The payloads of those effects; `parent` is the beam. */
typedef struct Game12E540BeamPayload {
    u8 unk_00[0x14];
    BeamEffect *parent;
} Game12E540BeamPayload;

typedef struct Game12E540SpritePayload {
    u8 unk_00[0x28];
    BeamEffect *parent;
} Game12E540SpritePayload;

void func_151011E8(BeamEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(((Game12E540BeamPayload *)(arg0 + 1))->parent + 1);
    children->unk_28 = NULL;
    func_1513CA6C(arg0);
}

void func_15101210(BeamEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(((Game12E540BeamPayload *)(arg0 + 1))->parent + 1);
    children->unk_28 = NULL;
    func_1513CAA0(arg0);
}

void func_15101238(LightEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(*(BeamEffect **)(arg0 + 1) + 1);
    children->unk_2C = NULL;
    func_151617C4(arg0);
}

void func_15101260(LightEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(*(BeamEffect **)(arg0 + 1) + 1);
    children->unk_2C = NULL;
    func_151617E4(arg0);
}

void func_15101288(SpriteEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(((Game12E540SpritePayload *)(arg0 + 1))->parent + 1);
    children->unk_24 = NULL;
    func_1513173C(arg0);
}

void func_151012B0(SpriteEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(((Game12E540SpritePayload *)(arg0 + 1))->parent + 1);
    children->unk_24 = NULL;
    func_1513175C(arg0);
}

void func_151012D8(FlareBeamEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(*(BeamEffect **)(arg0 + 1) + 1);
    children->unk_30 = NULL;
    func_151411A4(arg0);
}

void func_15101300(FlareBeamEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(*(BeamEffect **)(arg0 + 1) + 1);
    children->unk_30 = NULL;
    func_151411C4(arg0);
}
void func_15101328(SpriteEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(*(BeamEffect **)(arg0 + 1) + 1);
    children->unk_34 = NULL;
    func_1513173C(arg0);
}
void func_15101350(SpriteEffect *arg0) {
    Game12E540Children *children;

    children = (Game12E540Children *)(*(BeamEffect **)(arg0 + 1) + 1);
    children->unk_34 = NULL;
    func_1513175C(arg0);
}
void *func_10022EC0(void *, const void *, u32);
f32 func_15047D60(f32);
Vec3f *func_15144B34(s32);
void func_15145548(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void func_15143134(const f32 *, f32 *, s32);

typedef struct Game12E540Hit {
    s16 data[9];
} Game12E540Hit;

typedef struct Game12E540Target {
    u8 unk_0[0xB4];
    f32 range;
    Vec3f point;
    u8 unk_C4[0xE8 - 0xC4];
    Vec3f dir;
    Game12E540Hit hit;
    u8 unk_106[0x109 - 0x106];
    u8 locked;
    u8 unk_10A[0x197 - 0x10A];
    u8 unk_197;
} Game12E540Target;

typedef f32 Game12E540Matrix[4][4];

typedef struct Game12E540Owner {
    s32 active;
    u8 unk_4[0x3B - 0x4];
    u8 id;
    u8 unk_3C[0x74 - 0x3C];
    u8 flags;
    u8 unk_75[0x1D4 - 0x75];
    Game12E540Matrix *model;
    u8 unk_1D8[0x31C - 0x1D8];
    Game12E540Target *unk_31C;
} Game12E540Owner;

typedef struct Game12E540LinkState {
    u8 flags;
    u8 unk_1;
    Game12E540Hit hit;
} Game12E540LinkState;

typedef struct Game12E540Link {
    u8 unk_0[0x34];
    Vec3f position;
    u8 unk_40[0x110 - 0x40];
    Game12E540LinkState state;
} Game12E540Link;

typedef struct Game12E540TipState {
    u8 unk_0[4];
    u8 flags;
} Game12E540TipState;

typedef struct Game12E540Tip {
    u8 unk_0[0x40];
    Vec3f position;
    u8 unk_4C[0xA8 - 0x4C];
    Game12E540TipState state;
} Game12E540Tip;

typedef struct Game12E540Glow {
    u8 unk_0[0x38];
    f32 scaleX;
    f32 scaleY;
    Vec3f position;
    u8 unk_4C[0xA8 - 0x4C];
    f32 baseX;
    f32 baseY;
    u8 unk_B0[0xD4 - 0xB0];
    u8 flags;
} Game12E540Glow;

typedef struct Game12E540Trail {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x58 - 0x4C];
    s32 flags;
    u8 unk_5C[0x174 - 0x5C];
    u8 active;
} Game12E540Trail;

typedef struct Game12E540BeamState {
    Game12E540Owner *owner;
    u8 id;
    u8 unk_5[3];
    Vec3f start;
    Vec3f end;
    u8 joint;
    u8 unk_21;
    u8 unk_22;
    u8 flags;
    Game12E540Glow *glow;
    Game12E540Link *link;
    LightEffect *light;
    Game12E540Trail *trail;
    Game12E540Tip *tip;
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

s8 func_15101378(Game12E540Beam *arg0) {
    s8 result;
    Game12E540BeamState *state;
    Game12E540Owner *owner;
    u8 mode;
    Game12E540Hit hitData;
    Vec3f delta;
    u8 valid;

    result = 1;
    owner = arg0->state.owner;
    state = &arg0->state;
    if (owner->active == 0 || owner->id != state->id) {
        result = 0;
    } else {
        valid = 1;
        if (owner->model != NULL && (D_800C35EA[0] != 1 || (owner->flags & 0xF) != 0xF)) {
            Game12E540Matrix *matrix = &owner->model[state->joint];

            func_15143134(&state->start.x, &arg0->start.x, (s32)matrix);
            if (state->flags & 2) {
                mode = owner->unk_31C->locked;
                if (mode != 0) {
                    arg0->end = owner->unk_31C->point;
                    state->maxLength = owner->unk_31C->range;
                    hitData = owner->unk_31C->hit;
                    delta.x = arg0->end.x - arg0->start.x;
                    delta.y = arg0->end.y - arg0->start.y;
                    delta.z = arg0->end.z - arg0->start.z;
                } else {
                    valid = 0;
                    mode = 2;
                    state->maxLength = 2000.0f;
                    delta.x = owner->unk_31C->dir.x * 2000.0f;
                    delta.y = owner->unk_31C->dir.y * 2000.0f;
                    delta.z = owner->unk_31C->dir.z * 2000.0f;
                    arg0->end.x = arg0->start.x + delta.x;
                    arg0->end.y = arg0->start.y + delta.y;
                    arg0->end.z = arg0->start.z + delta.z;
                }
            } else {
                Vec3f end;
                s32 surface;

                func_15143134(&state->end.x, &end.x, (s32)matrix);
                end.x -= arg0->start.x;
                end.y -= arg0->start.y;
                end.z -= arg0->start.z;
                if (func_150AC9C0(arg0->start.x, arg0->start.y, arg0->start.z, end.x, end.y, end.z, &surface,
                                  hitData.data, &arg0->end.x, &arg0->end.y, &arg0->end.z, NULL, NULL, NULL, 0.0f) != 0) {
                    mode = 1;
                    delta.x = arg0->end.x - arg0->start.x;
                    delta.y = arg0->end.y - arg0->start.y;
                    delta.z = arg0->end.z - arg0->start.z;
                    state->maxLength = func_15143E64(&delta);
                } else {
                    mode = 0;
                }
            }
        } else {
            mode = 0;
        }
        if (mode != 0) {
            state->flags |= 1;
            if (state->link != NULL) {
                Game12E540Link *link = state->link;
                Game12E540LinkState *linkState = &link->state;
                f32 length;

                if (mode == 1 && valid) {
                    length = state->maxLength;
                    if (length > 40.0f) {
                        f32 inv = 1.0f / length;
                        // RULE-EXCEPTION: frame, the reference spills state at sp+0x5C below 19 untouched homes
                        // (0x60-0xA8); offset fills three of them, without it the frame is 0xE0, not 0xF0 (score 688)
                        Vec3f offset;

                        offset.x = delta.x * inv * 20.0f;
                        link->position.x = arg0->end.x - offset.x;
                        offset.y = delta.y * inv * 20.0f;
                        link->position.y = arg0->end.y - offset.y;
                        offset.z = delta.z * inv * 20.0f;
                        link->position.z = arg0->end.z - offset.z;
                    } else {
                        link->position = arg0->end;
                    }
                    linkState->hit = hitData;
                    linkState->flags |= 1;
                } else {
                    linkState->flags &= ~1;
                }
            }
            if (state->tip != NULL) {
                Game12E540Tip *tip = state->tip;
                Game12E540TipState *tipState = &tip->state;

                if ((mode == 2 || mode == 3) && valid) {
                    tip->position = arg0->end;
                    tipState->flags |= 1;
                } else {
                    tipState->flags &= ~1;
                }
            }
            if (state->light != NULL) {
                LightEffect *light = state->light;

                light->light->position[0] = arg0->end.x;
                light->light->position[1] = arg0->end.y;
                light->light->position[2] = arg0->end.z;
                if (valid) {
                    light->light->disabled = 0;
                } else {
                    light->light->disabled = 1;
                }
            }
            if (state->glow != NULL) {
                Game12E540Glow *glow = state->glow;

                glow->position = arg0->start;
                glow->scaleX = glow->baseX * state->width;
                glow->scaleY = glow->baseY * state->width;
                glow->flags |= 1;
            }
            if (state->trail != NULL) {
                Game12E540Trail *trail = state->trail;

                trail->start = arg0->start;
                trail->end = arg0->end;
                trail->flags &= ~4;
                trail->active |= 1;
            }
        } else {
            state->flags &= ~1;
            // RULE-EXCEPTION: frame, linkState and tipState below fill two of the untouched homes at sp+0x60-0xA8;
            // without both the frame is 0xE8, not 0xF0 (score 352)
            if (state->link != NULL) {
                Game12E540Link *link = state->link;
                Game12E540LinkState *linkState = &link->state;

                linkState->flags &= ~1;
            }
            if (state->light != NULL) {
                LightEffect *light = state->light;

                light->light->disabled = 1;
            }
            if (state->glow != NULL) {
                Game12E540Glow *glow = state->glow;

                glow->flags &= ~1;
            }
            if (state->trail != NULL) {
                Game12E540Trail *trail = state->trail;

                trail->active &= ~1;
            }
            if (state->tip != NULL) {
                Game12E540Tip *tip = state->tip;
                Game12E540TipState *tipState = &tip->state;

                tipState->flags &= ~1;
            }
        }
    }
    return result;
}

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
        camera = func_15144B34(arg1);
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

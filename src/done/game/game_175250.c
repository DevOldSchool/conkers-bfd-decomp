#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_175250.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parametric_elements.md
 */

void *memcpy(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

typedef struct {
    s32 values[7];
    s8 unk_1C;
    s8 unk_1D;
    u8 unk_1E[2];
} Struct15147DA0;

void *func_15147DA0(void *arg0, void *arg1, s32 arg2, s32 update, s32 callback,
                    s32 endCallback, s32 hitCallback, s32 hitCallback3, s32 arg8, s32 arg9,
                    s32 arg10, void *arg11, s32 arg12, u8 arg13, s32 group) {
    TrailEffect *effect;
    TrailMotion *motion;

    ((TrailEffectParams *)arg0)->callbackSet = 1;
    effect = func_15147A80(arg0, (void *)(arg2 + 0x48), 0x14, 1, 0, 1,
                           arg9, arg10, arg12, arg13, group);
    if (effect == 0) {
        return 0;
    }
    motion = effect->data;
    memcpy(motion, arg1, 0x20);
    motion->update = update;
    motion->callback = callback;
    motion->endCallback = endCallback;
    motion->hitCallback = hitCallback;
    motion->hitCallback3 = hitCallback3;
    motion->unk_25 = arg8;
    *(Struct15147DA0 *)&motion->renderFlags = *(Struct15147DA0 *)arg11;
    return effect;
}
typedef s32 (*Game175250Callback)();

s8 func_15147EB8(TrailEffect *arg0) {
    TrailMotion *motion = arg0->data;
    s8 state = 0;
    u8 index;
    TrailMotionPoint *points;

    index = motion->update;
    if (index != 0) {
        if (D_8008A3E0[index](arg0) == 0) {
            state = 1;
        }
    }
    index = motion->callback;
    // RULE-EXCEPTION: mixed zero spellings, !state here and state == 0 below keep IDO from sharing one sltiu; one spelling hoists sltiu a3,a2,1 above the flags test (reference bnez a2 at 0x15147F58) and scores 1244
    if (index != 0 && !state) {
        if (D_8008A3F8[index](arg0) == 0) {
            state = 1;
        }
    }
    if ((motion->flags & 0x40) && state == 0) {
        s16 count;
        s32 product;

        count = arg0->timer;
        if (count < motion->fadeOutStart) {
            product = count * motion->fadeOutRate;
            if (product < motion->alpha) {
                motion->alpha = product;
            }
        }
    }
    if (state != 0) {
        index = motion->endCallback;
        if (index != 0) {
            D_8008A42C[index](arg0, state == 0, state);
        }
    }
    points = arg0->points;
    if (arg0->count > 0) {
        // RULE-EXCEPTION: (u32) byte arithmetic as in func_151488C4; points + arg0->tail swaps addu t8,v0,t7 at 0x15147FEC (scores 10)
        arg0->unk_54 = *(Vec3f *)((u32)points + arg0->tail * 0x14);
    } else {
        arg0->unk_54.x = 0.0f;
        arg0->unk_54.y = 0.0f;
        arg0->unk_54.z = 0.0f;
    }
    return state == 0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct Game175250Vertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game175250Vertex;

typedef struct Game175250Color {
    s16 alpha, blue, green, red;
} Game175250Color;

void func_151D5D60(void **, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
u32 func_1514306C(s32, s32, s32, u8);
s32 func_150950D4(Gfx *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *func_1514803C(TrailEffect *arg0, Gfx *gdl, s16 arg2) {
    TrailMotion *motion;
    Game175250Vertex *vtx;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    TrailMotionPoint *points;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 length;
    Game175250Color first;
    Game175250Color second;
    u32 texture;

    motion = arg0->data;
    if (arg0->count >= 2) {
        func_151D5D60(arg0->buffers, arg2, (arg0->capacity * 2 - 2) * sizeof(Game175250Vertex), (void **)&vtx, NULL);
        if (vtx == NULL) {
            return gdl;
        }
        // RULE-EXCEPTION: redundant test, the reference tests vtx again after the early return (0x151480CC beqz $v0); without it scores 1840
        if (vtx != NULL) {
            if (gFrameBufferIndex != 0) {
                vtx += arg0->capacity * 2 - 2;
            }
            flag = 1;
            camera = camera_get_position(arg2);
            points = arg0->points;
            texture = func_1514306C(0, motion->texture, 0, 2);
            if (texture != D_800DD1B0) {
                D_800915A4.image = D_80091564[motion->texture];
                gdl = (Gfx *)func_150950D4(gdl, &D_800915A4, 0, 0, 0, 0, 2, 0x100, 0x100, (motion->flags & 0x80) ? 0x3E : 3);
                D_800DD1B0 = texture;
            }
            func_151441A4(&first.red, &first.green, &first.blue, &first.alpha, 0, 0, 0, 0, 0, 0, 0,
                          motion->alpha, motion->intensity, motion->primMode);
            func_151442FC(&second.red, &second.green, &second.blue, &second.alpha, 0, 0, 0, 0, 0, 0, 0,
                          motion->alpha, motion->intensity, motion->envMode);
            gdl = render_set_geometry_mode(gdl, motion->geometrySet, motion->geometryClear);
            gdl = render_set_env_color(gdl, second.red, second.green, second.blue, second.alpha, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, first.red, first.green, first.blue, first.alpha, &flag);
            gdl = render_set_combine_mode(gdl, motion->combineMode, &flag);
            gdl = render_set_other_mode(gdl, motion->renderFlags | 0x80000 | D_800D2C9C | 0x2000 | 0xC00 | motion->renderFlags2 | motion->renderFlags3,
                                 D_800A4AC8[motion->renderMode][0] | D_800A4AC8[motion->renderMode][1], &flag);
            previous = arg0->head - 1;
            if (previous < 0) {
                previous = arg0->capacity - 1;
            }
            index = previous - 1;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            // RULE-EXCEPTION: byte arithmetic on points as in func_15147EB8; &points[i] swaps addu v0,t5,t9 at 0x15148378 (scores 40)
            cur = *(Vec3f *)((u8 *)points + previous * 0x14);
            next = *(Vec3f *)((u8 *)points + index * 0x14);
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
            if (length == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = motion->width / length;

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->x = cur.x + normal.x;
            vtx->y = cur.y + normal.y;
            vtx->z = cur.z + normal.z;
            vtx->t = (points + previous)->textureOffset + 0x4000;
            vtx->s = 0x43C0;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0xFF;
            vtx->flag = 0;
            vtx++;
            vtx->x = cur.x - normal.x;
            vtx->y = cur.y - normal.y;
            vtx->z = cur.z - normal.z;
            vtx->t = (points + previous)->textureOffset + 0x4000;
            vtx->s = 0x4000;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0xFF;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                if (length == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    f32 scale = motion->width / length;

                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->x = next.x + normal.x;
                vtx->y = next.y + normal.y;
                vtx->z = next.z + normal.z;
                vtx->t = (points + index)->textureOffset + 0x4000;
                vtx->s = 0x43C0;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->x = next.x - normal.x;
                vtx->y = next.y - normal.y;
                vtx->z = next.z - normal.z;
                vtx->t = (points + index)->textureOffset + 0x4000;
                vtx->s = 0x4000;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0xFF;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = *(Vec3f *)((u8 *)points + previous * 0x14);
                next = *(Vec3f *)((u8 *)points + index * 0x14);
            } while (previous != arg0->tail);
        }
    }
    return gdl;
}

s32 func_151488C4(TrailEffect *arg0) {
    TrailMotionPoint *points;
    TrailMotion *motion;
    s32 phase;
    struct {
        u16 step;
        u8 pad2[2];
    } interval;
    s32 index;
    s32 count;
    s32 phaseIndex;
    TrailMotionPoint *point;

    points = arg0->points;
    motion = arg0->data;
    index = arg0->tail;
    if (index != arg0->head) {
        do {
            point = (TrailMotionPoint *)((u32)points + index * 0x14);
            index++;
            point->velocityY -= motion->gravity * gFrameTimeStep;
            point->position.x += motion->velocityX * gFrameTimeStep;
            point->position.y += point->velocityY * gFrameTimeStep;
            point->position.z += motion->velocityZ * gFrameTimeStep;
            if (index == arg0->capacity) {
                index = 0;
            }
        } while (index != arg0->head);
    }
    count = arg0->count;
    if (count < arg0->capacity - 1) {
        phase = (motion->flags & 0x20) ? 0x1000 : 0;
        if (count != 0) {
            interval.step = 0x1000 / count;
        }
        arg0->count = count + 1;
        points[arg0->head].position = arg0->position;
        points[arg0->head].velocityY = motion->velocityY;
        arg0->head++;
        if (arg0->head == arg0->capacity) {
            arg0->head = 0;
        }
        phaseIndex = arg0->tail;
        if (phaseIndex != arg0->head) {
            do {
                points[phaseIndex].textureOffset = phase;
                if (motion->flags & 0x20) {
                    phase = (phase - interval.step) & 0xFFFF;
                } else {
                    phase += interval.step;
                    phase &= 0xFFFF;
                }
                phaseIndex++;
                if (phaseIndex == arg0->capacity) {
                    phaseIndex = 0;
                }
            } while (phaseIndex != arg0->head);
        }
    } else if (motion->flags & 0x17) {
        motion->update = 3;
    } else {
        motion->update = 2;
    }
    return 1;
}

s32 func_15148AF4(TrailEffect *arg0) {
    s32 var_a1;
    TrailMotionPoint *point;
    TrailMotion *motion;
    u8 *records = arg0->points;

    motion = arg0->data;
    var_a1 = arg0->head;
    do {
        var_a1 -= 1;
        if (var_a1 < 0) {
            var_a1 = arg0->capacity - 1;
        }
        point = (TrailMotionPoint *)((s32)records + (var_a1 * 0x14));
        point->velocityY = (f32) (point->velocityY - (motion->gravity * gFrameTimeStep));
        point->position.x = (f32) (point->position.x + (motion->velocityX * gFrameTimeStep));
        point->position.y = (f32) (point->position.y + (point->velocityY * gFrameTimeStep));
        point->position.z = (f32) (point->position.z + (motion->velocityZ * gFrameTimeStep));
    } while (var_a1 != arg0->tail);
    return 1;
}

typedef s32 (*Game175250HitCallback)(void *, f32, f32, f32, f32, void *);
s32 func_15046C80(f32 *, u16, f32, void *);

s32 func_15148BA4(TrailEffect *arg0) {
    s32 index;
    TrailMotion *motion;
    s32 points;
    Vec3f oldPosition;
    Vec3f position;
    u8 callback;

    motion = arg0->data;
    points = (s32)arg0->points;
    index = arg0->head;
    if (motion->flags & 7) {
        oldPosition = *(Vec3f *)((u32)points + arg0->tail * 0x14);
    }
    do {
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        ((TrailMotionPoint *)((u32)points + index * 0x14))->velocityY -= motion->gravity * gFrameTimeStep;
        ((TrailMotionPoint *)((u32)points + index * 0x14))->position.x += motion->velocityX * gFrameTimeStep;
        ((TrailMotionPoint *)((u32)points + index * 0x14))->position.y += ((TrailMotionPoint *)((u32)points + index * 0x14))->velocityY * gFrameTimeStep;
        ((TrailMotionPoint *)((u32)points + index * 0x14))->position.z += motion->velocityZ * gFrameTimeStep;
    } while (index != arg0->tail);
    if (motion->flags & 0x17) {
        if (((TrailMotionPoint *)((u32)points + arg0->tail * 0x14))->position.y < oldPosition.y) {
            position.x = ((TrailMotionPoint *)((u32)points + arg0->tail * 0x14))->position.x;
            position.y = oldPosition.y;
            position.z = ((TrailMotionPoint *)((u32)points + arg0->tail * 0x14))->position.z;
            if (func_15046C80(&position.x, 0, ((TrailMotionPoint *)((u32)points + arg0->tail * 0x14))->position.y,
                              &arg0->ground) != 0) {
                if (arg0->ground.active == 3) {
                    callback = motion->hitCallback3;
                    if (callback != 0 &&
                        D_8008A450[callback](arg0, oldPosition.x, oldPosition.y,
                                             oldPosition.z, arg0->ground.height,
                                             arg0->ground.points) == 0) {
                        return 0;
                    }
                } else {
                    callback = motion->hitCallback;
                    if (callback != 0 &&
                        D_8008A430[callback](arg0, oldPosition.x, oldPosition.y,
                                             oldPosition.z, arg0->ground.height,
                                             arg0->ground.points) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

s32 func_15148DE0(TrailEffect *arg0) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    u16 step;
    u16 value;
    s32 i;

    if (arg0->count >= 3) {
        arg0->count--;
        points = arg0->points;
        motion = arg0->data;
        i = arg0->tail;
        step = 0x1000 / arg0->count;
        value = (motion->flags & 0x20) ? 0x1000 : 0;
        if (--arg0->head < 0) {
            arg0->head = arg0->capacity - 1;
        }
        while (i != arg0->head) {
            points[i].textureOffset = value;
            if (motion->flags & 0x20) {
                value -= step;
            } else {
                value += step;
            }
            if (++i == arg0->capacity) {
                i = 0;
            }
        }
        return 1;
    }
    return 0;
}
s32 func_15148EF8(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3) {
    TrailMotion *motion;

    motion = arg0->data;
    motion->update = 4;
    return 1;
}

typedef struct Game175250PrimaryPacket {
    f32 x;
    f32 y;
    f32 z;
    s16 timer;
    s16 flags;
    s32 callbackSet;
    u8 pad14;
    s8 capacity;
    u8 pad16[2];
} Game175250PrimaryPacket;

typedef struct Game175250SecondaryPacket {
    f32 width;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    u8 pad14[4];
    u8 flags;
    u8 texture;
    u8 intensity;
    u8 alpha;
    u8 pad1C[4];
} Game175250SecondaryPacket;

void func_15148F1C(u8 texture, f32 arg1, f32 arg2, f32 arg3, s32 arg4,
                    s32 arg5, s32 arg6, f32 arg7, s16 timer, f32 width,
                    f32 gravity, u8 arg11) {
    f32 amount;
    Game175250PrimaryPacket primary;
    Game175250SecondaryPacket secondary;
    f32 channel0;
    f32 channel1;
    f32 channel2;
    f32 channel3;
    Struct15147DA0 colors;

    channel0 = effect_cos_byte((u8)arg6);
    channel1 = effect_cos_byte((u8)(arg6 - 0x40));
    channel2 = effect_cos_byte((u8)arg5);
    channel3 = effect_cos_byte((u8)(arg5 - 0x40));

    primary.callbackSet = 1;
    primary.flags = 1;
    secondary.intensity = 0xFF;
    secondary.flags = 8;
    secondary.texture = texture;
    if (texture == 0xA) {
        secondary.flags = 0x28;
    }

    primary.x = arg1;
    primary.y = arg2;
    primary.z = arg3;
    secondary.width = width;
    secondary.gravity = gravity;
    amount = arg7 * channel0;
    secondary.velocityX = amount * channel3;
    secondary.velocityY = -arg7 * channel1;
    secondary.alpha = 0xFF;
    secondary.velocityZ = amount * channel2;
    primary.capacity = arg4 + 3;
    primary.timer = timer;

    colors.values[0] = 0;
    colors.values[1] = 1;
    colors.values[2] = 0x160600;
    colors.values[3] = 3;
    colors.values[4] = 0x10;
    colors.values[5] = 0x80;
    colors.values[6] = 0x20;
    colors.unk_1C = 0;
    colors.unk_1D = 9;
    func_15147DA0(&primary, &secondary, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                  &colors, 0, arg11, 1);
}
s32 func_151490C8(TrailEffect *arg0) {
    s32 var_v1;
    TrailMotion *motion;

    motion = arg0->data;
    var_v1 = arg0->timer * 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    motion->alpha = var_v1;
    // The ROM tests the stored byte unsigned (andi 0xFF; bgez), so this branch is never taken.
    if ((var_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
void func_15149104(void *arg0) {
    func_151478F4(arg0);
}

s32 func_1518C0B8(TrailEffect *);
s32 func_1518C540(TrailEffect *);
s32 func_150AED9C(TrailEffect *);
s32 func_150AF1C0(TrailEffect *);
s32 func_150C251C(TrailEffect *);
s32 func_150C1978(TrailEffect *);
s32 func_150B378C(TrailEffect *);
s32 func_151AC3CC(TrailEffect *);
s32 func_151AADBC(TrailEffect *);
s32 func_15189EBC(TrailEffect *);
s32 func_150BDB3C(TrailEffect *);
s32 func_1514B844(TrailEffect *);
s32 func_1518C57C(TrailEffect *, s32, s32, s32, f32);
s32 func_150DDFAC(TrailEffect *, s32, s32, s32, f32, void *);
s32 func_150DE12C(TrailEffect *, s32, s32, s32, f32, void *);
s32 func_150B37C8(TrailEffect *, s32, s32, s32, f32, s32);
s32 func_151AC408(TrailEffect *, s32, s32, s32, f32, s32);
s32 func_151DA938(TrailEffect *, s32, s32, s32, f32, s32);
s32 func_1518C69C(TrailEffect *, s32, s32, s32, f32, s32);
s32 func_151AC550(TrailEffect *, s32, s32, s32, f32, s32);
s32 func_15189FD0(s32, s32, s32, s32);
s32 func_151DAA88(TrailEffect *, s32, s32, s32, f32, s32);

/*
 * This unit's complete .data section, five callback tables at
 * 0x8008A3E0-0x8008A464 plus end-of-object padding to 0x8008A470.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008A3E0[])() = {
    NULL,
    (Game175250Callback)func_151488C4,
    (Game175250Callback)func_15148AF4,
    (Game175250Callback)func_15148BA4,
    (Game175250Callback)func_15148DE0,
    (Game175250Callback)func_1518C0B8,
};
s32 (*D_8008A3F8[])() = {
    NULL,
    (Game175250Callback)func_1518C540,
    (Game175250Callback)func_150AED9C,
    (Game175250Callback)func_150AF1C0,
    (Game175250Callback)func_150C251C,
    (Game175250Callback)func_150C1978,
    (Game175250Callback)func_151490C8,
    (Game175250Callback)func_150B378C,
    (Game175250Callback)func_151AC3CC,
    (Game175250Callback)func_151AADBC,
    (Game175250Callback)func_15189EBC,
    (Game175250Callback)func_150BDB3C,
    (Game175250Callback)func_1514B844,
};
s32 (*D_8008A42C[])() = {
    NULL,
};
s32 (*D_8008A430[])(void *, f32, f32, f32, f32, void *) = {
    NULL,
    (Game175250HitCallback)func_15148EF8,
    (Game175250HitCallback)func_1518C57C,
    (Game175250HitCallback)func_150DDFAC,
    (Game175250HitCallback)func_150DE12C,
    (Game175250HitCallback)func_150B37C8,
    (Game175250HitCallback)func_151AC408,
    (Game175250HitCallback)func_151DA938,
};
s32 (*D_8008A450[])(void *, f32, f32, f32, f32, void *) = {
    NULL,
    (Game175250HitCallback)func_1518C69C,
    (Game175250HitCallback)func_151AC550,
    (Game175250HitCallback)func_15189FD0,
    (Game175250HitCallback)func_151DAA88,
};

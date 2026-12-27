#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FEA80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 */

typedef struct Game1FEA80Body {
    u8 *model;
    u8 unk_04[0x14];
    Vec3f position;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 speed;
} Game1FEA80Body;

typedef struct Game1FEA80Owner {
    u8 unk_00[0x28];
    Game1FEA80Body body;
} Game1FEA80Owner;

typedef struct {
    Game1FEA80Owner *owner;
    f32 texture;
    u8 unk_08[4];
    f32 limit;
    f32 widthBase;
    f32 widthScale;
    f32 alphaScale;
    f32 ownerScale;
} Game1FEA80TrailState;

typedef struct Game1FEA80Vec2 {
    f32 x, z;
} Game1FEA80Vec2;

typedef struct {
    Vec3f position;
    f32 length;
    f32 inverseLength;
    u8 alpha;
    u8 pad15[3];
    f32 texture;
    f32 width;
    Game1FEA80Vec2 direction;
} Game1FEA80TrailPoint;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 math_wrap_range(f32, f32, f32);

typedef struct Game1FEA80TrailActor {
    u8 pad00[0x10];
    Vec3f position;
    s16 field1C;
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x65];
    Game1FEA80TrailPoint *points;
    Game1FEA80TrailState *state;
} Game1FEA80TrailActor;

s32 func_151D15D0(Game1FEA80TrailActor *arg0) {
    Game1FEA80TrailState *state;
    Game1FEA80TrailPoint *points;
    Game1FEA80Owner *owner;
    Game1FEA80Body *body;

    state = arg0->state;
    points = arg0->points;
    owner = state->owner;
    body = &owner->body;
    if (gFrameTicks > 0) {
        arg0->position = body->position;
        arg0->flags |= 4;
        {
            // RULE-EXCEPTION: block scope, the reference loads arg0->tail (lb $t3,46($a0) at 0x151D1624) only after the flags store; with these locals declared at the top of the if body the assembler moves it ahead of the store
            Game1FEA80TrailPoint *current = &points[arg0->tail];
            f32 length;

            current->position = arg0->position;
            current->length = body->speed;
            length = sqrtf(body->velocityX * body->velocityX + body->velocityZ * body->velocityZ);
            if (length == 0.0f) {
                current->inverseLength = 1.0f;
            } else {
                current->inverseLength = 1.0f / length;
            }
            current->width = 100.0f;
            current->texture = state->texture;
            current->alpha = 255;
            state->texture += current->length * 21.85f;
            state->texture = math_wrap_range(state->texture, 8192.0f, 0.0f);
            if (length) {
                current->direction.x = -body->velocityZ * current->inverseLength;
                current->direction.z = body->velocityX * current->inverseLength;
            } else {
                current->direction.x = 0.0f;
                current->direction.z = 0.0f;
            }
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
            if (arg0->count >= 3) {
                Game1FEA80TrailPoint *middle;
                Game1FEA80TrailPoint *older;
                s16 index, previous;
                f32 nextX;
                f32 nextZ;
                Game1FEA80Vec2 previousDirection;
                f32 currentInverse;
                f32 previousInverse;
                Game1FEA80Vec2 normal;
                f32 magnitude;

                index = arg0->tail - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                previous = index - 1;
                if (previous < 0) {
                    previous = arg0->capacity - 1;
                }
                if (current->length) {
                    middle = &points[index];
                    if (middle->length) {
                        older = &points[previous];
                        // RULE-EXCEPTION: frame, the ROM never touches sp+0x40, this local's home; reading current->inverseLength directly moves the homes of normal, magnitude and body up 4 bytes
                        currentInverse = current->inverseLength;
                        previousInverse = middle->inverseLength;
                        nextX = (current->position.x - middle->position.x) * currentInverse;
                        nextZ = (current->position.z - middle->position.z) * currentInverse;
                        previousDirection.x = (older->position.x - middle->position.x) * previousInverse;
                        previousDirection.z = (older->position.z - middle->position.z) * previousInverse;
                        normal.x = -(nextZ - previousDirection.z);
                        normal.z = nextX - previousDirection.x;
                        magnitude = normal.x * normal.x + normal.z * normal.z;
                        if (magnitude > 0.0001f) {
                            f32 inverse = 1.0f / sqrtf(magnitude);

                            normal.x *= inverse;
                            normal.z *= inverse;
                            middle->direction = normal;
                        } else {
                            middle->direction.x = 0.0f;
                            middle->direction.z = 0.0f;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

s32 func_151D197C(Game1FEA80TrailActor *arg0) {
    Game1FEA80TrailState *state;
    Game1FEA80TrailPoint *points;
    f32 total;
    f32 inverse;
    s32 count;

    state = arg0->state;
    points = arg0->points;
    if (state->owner != NULL) {
        Actor *model = (Actor *)state->owner->body.model;

        state->ownerScale = model->xz_scale;
    }
    count = arg0->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        Game1FEA80TrailPoint *point;

        total = 0.0f;
        index = arg0->tail - 1;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        if (index != arg0->head) {
            limit = state->limit;
            do {
                current = index;
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                point = &points[current];
                total += point->length;
                if (limit < total) {
                    if (point->length != 0) {
                        Game1FEA80TrailPoint *next;
                        f32 ratio;
                        f32 nx, ny, nz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / point->length;
                        next = &points[index];
                        nx = next->position.x;
                        ny = next->position.y;
                        nz = next->position.z;
                        dx = nx - point->position.x;
                        dy = ny - point->position.y;
                        dz = nz - point->position.z;
                        next->position.x = nx - dx * ratio;
                        next->position.y = ny - dy * ratio;
                        next->position.z = nz - dz * ratio;
                        point->length *= 1.0f - ratio;
                    }
                    if (index != arg0->head) {
                        do {
                            arg0->head++;
                            if (arg0->head == arg0->capacity) {
                                arg0->head = 0;
                            }
                            arg0->count--;
                        } while (index != arg0->head);
                    }
                    limit = state->limit;
                    total = limit;
                }
            } while (index != arg0->head);
            count = arg0->count;
        }
        if (total != 0) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (count >= 2) {
        f32 remaining;
        f32 widthFactor;
        f32 alphaFactor;
        s32 index;

        index = arg0->tail;
        remaining = total;
        widthFactor = state->widthScale * state->ownerScale * inverse;
        alphaFactor = state->alphaScale * inverse;
        do {
            Game1FEA80TrailPoint *point;

            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            point = &points[index];
            point->width = state->widthBase * state->ownerScale + remaining * widthFactor;
            point->alpha = remaining * alphaFactor;
            remaining -= point->length;
        } while (index != arg0->head);
    }
    if ((arg0->flags & 1) && (arg0->flags & 8)) {
        state->unk_08[0] = arg0->field1C * 6;
    }
    return 1;
}
typedef struct Game1FEA80RibbonVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Game1FEA80RibbonVertex;

typedef struct Game1FEA80RibbonState {
    u8 pad0[8];
    u8 alpha;
} Game1FEA80RibbonState;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *func_151D1C98(u8 *arg0, Gfx *gdl, s16 arg2) {
    Game1FEA80RibbonState *state;
    Vec3f next;
    Vec3f first;
    Game1FEA80TrailPoint *points;
    s32 index;
    s32 previous;
    u8 flag;
    u8 nextAlpha;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstTexture;
    f32 nextTexture;
    u16 firstAlpha;
    Game1FEA80RibbonVertex *vtx;

    if (((TrailEffect *)arg0)->count < 2) {
        return gdl;
    }
    state = ((TrailEffect *)arg0)->data;
    points = ((TrailEffect *)arg0)->points;
    double_buffer_get(((TrailEffect *)arg0)->buffers, arg2, (((TrailEffect *)arg0)->capacity * 2 + 10) * sizeof(Game1FEA80RibbonVertex), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[188], 0, 0, 0, 0, 0xBC, 0, 0, &flag, 3);
    gdl = render_set_geometry_mode(gdl, 0x220005, 0x1D0600);
    gdl = render_set_combine_mode(gdl, 0x4C, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
    previous = ((TrailEffect *)arg0)->head - 1;
    if (previous < 0) {
        previous = ((TrailEffect *)arg0)->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = ((TrailEffect *)arg0)->capacity - 1;
    }
    first = points[previous].position;
    firstX = points[previous].width * points[previous].direction.x;
    firstZ = points[previous].width * points[previous].direction.z;
    firstAlpha = (points[previous].alpha * state->alpha) >> 8;
    firstTexture = points[previous].texture;
    next = points[index].position;
    nextX = points[index].width * points[index].direction.x;
    nextZ = points[index].width * points[index].direction.z;
    nextAlpha = (points[index].alpha * state->alpha) >> 8;
    nextTexture = points[index].texture;
    vtx->x = first.x + firstX;
    vtx->y = first.y;
    vtx->z = first.z + firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstTexture;
    vtx->s = 0x7FF;
    vtx->flag = 0;
    vtx++;
    vtx->x = first.x - firstX;
    vtx->y = first.y;
    vtx->z = first.z - firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstTexture;
    vtx->s = 0;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->x = next.x + nextX;
        vtx->y = next.y;
        vtx->z = next.z + nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextTexture;
        vtx->s = 0x7FF;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - nextX;
        vtx->y = next.y;
        vtx->z = next.z - nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextTexture;
        vtx->s = 0;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 1, 3, 2, 0);
        if (firstTexture < nextTexture) {
            memcpy(vtx, vtx - 2, 0x20);
            vtx[-2].t -= 0x2000;
            vtx++;
            vtx[-2].t -= 0x2000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = ((TrailEffect *)arg0)->capacity - 1;
        }
        if (previous != ((TrailEffect *)arg0)->tail) {
            next = points[index].position;
            nextX = points[index].width * points[index].direction.x;
            firstTexture = points[previous].texture;
            nextZ = points[index].width * points[index].direction.z;
            nextTexture = points[index].texture;
            nextAlpha = (points[index].alpha * state->alpha) >> 8;
        }
    } while (previous != ((TrailEffect *)arg0)->tail);
    return gdl;
}
typedef struct Game1FEA80Leaf {
    u8 pad0[0x30];
    s32 field_30;
} Game1FEA80Leaf;

typedef struct Game1FEA80Object {
    u8 pad0[0x98];
    Game1FEA80Leaf **data;
} Game1FEA80Object;

void func_151D223C(Game1FEA80Object *arg0) {
    register Game1FEA80Leaf **link = arg0->data;
    register Game1FEA80Leaf *leaf = *link;

    if (leaf) {
        leaf->field_30 = 0;
    }
}
void func_151D2258(Game1FEA80Object *arg0) {
    func_151D223C(arg0);
    trail_effect_free_later(arg0);
}
void func_151D2284(Game1FEA80Object *arg0) {
    func_151D223C(arg0);
    trail_effect_free(arg0);
}

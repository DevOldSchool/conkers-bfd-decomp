#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_18A8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

extern void *memory_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void bzero(void *arg0, s32 arg1);

void *light_alloc_ambient(void) {
    void *ambient;

    ambient = memory_alloc(0x10, 1, 2, 0);
    bzero(ambient, 0x10);
    return ambient;
}
/* Call context: memory_alloc: unique active project prototype */
void * memory_alloc(s32, s32, s32, s32);

void *light_alloc_array(s32 count) {
    void *allocation;

    allocation = memory_alloc((count * 0x60), 1, 2, 0);
    bzero(allocation, (count * 0x60));
    return allocation;
}

void light_set_ambient(s32 red, s32 green, s32 blue, u8 priority) {
    if (priority >= gAmbientLightPriority) {
        gAmbientLightColor[0] = red;
        gAmbientLightColor[1] = green;
        gAmbientLightColor[2] = blue;
        gAmbientLightChanged = 1;
        gAmbientLightPriority = priority;
    }
}
PointLight *point_light_alloc(void) {
    PointLight *node;
    PointLight *cursor;

    node = memory_alloc(0x34, 1, 2, 2);
    if (node != 0) {
        bzero(node, 0x34);
        if (gPointLights != 0) {
            cursor = gPointLights;
            while (cursor->next != NULL) {
                cursor = cursor->next;
            }
            cursor->next = node;
        } else {
            gPointLights = node;
        }
        node->next = NULL;
    }
    return node;
}
PointLight *point_light_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

PointLight *point_light_create_for_zone(s32 x, s32 y, s32 z, s32 range, s32 red, s32 green, s32 blue,
                                        s32 objectMask, s32 disabled, u8 group) {
    return point_light_create(x, y, z, range, red, green, blue, objectMask, disabled, (u8) (s32) group);
}
PointLight *point_light_create(s32 x, s32 y, s32 z, s32 range, s32 red, s32 green, s32 blue, s32 objectMask,
                               s32 disabled, u8 group) {
    PointLight *light;

    light = point_light_alloc();
    if (light != 0) {
        light->unk_4 = 0;
        light->color[0] = red;
        light->color[1] = green;
        light->color[2] = blue;
        light->objectMask = objectMask;
        light->disabled = disabled;
        light->group = group;
        light->hiddenViews = 0;
        light->position[0] = x;
        light->position[1] = y;
        light->position[2] = z;
        light->range = range;
        light->unk_2C[0] = 0x7F;
        light->unk_2C[1] = 0;
        light->unk_2C[2] = 0;
    }
    return light;
}
void point_lights_reset_views(void) {
    PointLight *light;

    light = gPointLights;
    if (light != 0) {
        do {
            light->visibleViews = 0;
            light->cacheMask = 0;
            light = light->next;
        } while (light != 0);
    }
}
void level_after_reflection_queue_noop(void) {

}
void view_update_light_scales(s32);

typedef struct Game18A8F0Command {
    u32 w0;
    u32 w1;
} Game18A8F0Command;

#define GAME18A8F0_FIX_INT(x) ((x) >> 16)
#define GAME18A8F0_FIX_FRAC(x) ((x) & 0xFFFF)
#define GAME18A8F0_PACK16(hi, lo) (((hi) << 16) | ((lo) & 0xFFFF))
Game18A8F0Command *view_begin_lighting(Game18A8F0Command *arg0, s32 arg1) {
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB020000; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    view_update_light_scales((s32)&gViews[arg1].matrices[gFrameBufferIndex]);
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100000; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(gViewLightScales[0]), GAME18A8F0_FIX_INT(gViewLightScales[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100008; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(gViewLightScales[0]), GAME18A8F0_FIX_INT(gViewLightScales[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100004; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(gViewLightScales[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10000C; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_INT(gViewLightScales[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100010; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(gViewLightScales[0]), GAME18A8F0_FIX_FRAC(gViewLightScales[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100018; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(gViewLightScales[0]), GAME18A8F0_FIX_FRAC(gViewLightScales[1])); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100014; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(gViewLightScales[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10001C; command->w1 = GAME18A8F0_PACK16(GAME18A8F0_FIX_FRAC(gViewLightScales[2]), 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100020; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100024; command->w1 = GAME18A8F0_PACK16(gViewLightScales[3], 0); }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB100028; command->w1 = 0; }
    { Game18A8F0Command *command = arg0++; command->w0 = 0xDB10002C; command->w1 = GAME18A8F0_PACK16(gViewLightScales[3], 0); }
    return arg0;
}
/* light_alloc_array reserves 0x60 bytes per light for two frame buffers.
 * Both light passes use a 0x30-byte DMA stride, twice the F3DEX2 light slot in DMEM. */
typedef struct Game18A8F0LightOutput {
    u8 color[3];
    u8 unk_3;
    u8 colorCopy[3];
    u8 unk_7;
    s8 direction[3];
    u8 unk_B;
    u8 range;
    u8 unk_D[0x13];
    s16 position[3];
    u8 unk_26[0x2];
    s16 positionCopy[3];
    u8 unk_2E[0x2];
} Game18A8F0LightOutput; /* 0x30 */

void light_get_ambient_at(s32, s32, s32, s32, u8 *, u32, s32);
void light_get_directional_at(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
void light_write_point_light(PointLight *, s32, Game18A8F0LightOutput *, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)

Gfx *lights_draw_nearest(Gfx *gdl, s32 viewport, s32 x, s32 y, s32 z, u32 arg5,
                   Game18A8F0LightOutput *lights, s32 maxLights, Ambient *ambient, u8 *countOut,
                   s32 mask, u8 *history, s32 flags, PointLight **listOut) {
    s32 i;
    s32 k;
    s32 count;
    s32 extra;
    s32 viewMask;
    s16 pos[3];
    u8 col[3];
    u8 col2[3];
    PointLight *node;
    PointLight *nodes[11];
    s32 dist[11];
    s32 d;
    u8 colB[3];
    u8 colC[3];
    u8 scaleB;
    u8 scaleC;
    f32 len;
    f32 dir[3];
    s32 lp[3];
    f32 *src;

    light_get_ambient_at(x, y, z, mask, col, arg5, flags);
    // RULE-EXCEPTION: named mask (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM computes 1 << viewport again before
    // each light loop (0x1515DC78, 0x1515E0BC) and does not show this local; writing the shift out moves the stack
    // slots (score 316).
    viewMask = 1 << viewport;
    if (flags & 2) {
        light_get_directional_at(x, y, z, mask, colB, colC, &scaleB, &scaleC);
        for (i = 0; i < 3; i++) {
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): level holds the colour raised
            // by scaleB, then the same colour raised by scaleC. The ROM puts both in $v0 (0x1515D9EC, 0x1515DA14), which does not
            // prove one shared local; two separate locals score 235.
            u8 level;

            level = (((0xFF - col[i]) * scaleB) >> 8) + col[i];
            col2[i] = (colB[i] * level) >> 8;
            level = (((0xFF - col[i]) * scaleC) >> 8) + col[i];
            col[i] = (colC[i] * level) >> 8;
        }
    }
    for (i = 0; i < 3; i++) {
        if (history != NULL) {
            if (!(flags & 8)) {
                col[i] = (col[i] + history[i] * 3) >> 2;
            }
            history[i] = col[i];
        }
        ambient->l.col[i] = ambient->l.colc[i] = col[i];
    }
    for (i = 0; i < maxLights; i++) {
        dist[i] = 0x7FFFFFFF;
    }
    if (!(flags & 1)) {
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
    } else {
        dir[0] = gCameras[viewport].lookAt.x - gCameras[viewport].position.x;
        dir[1] = gCameras[viewport].lookAt.y - gCameras[viewport].position.y;
        dir[2] = gCameras[viewport].lookAt.z - gCameras[viewport].position.z;
        len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        if (len != 0.0f) {
            pos[0] = dir[0] * (1000.0f / len) + x;
            pos[1] = dir[1] * (1000.0f / len) + y;
            pos[2] = dir[2] * (1000.0f / len) + z;
        } else {
            pos[0] = x;
            pos[1] = y;
            pos[2] = z;
        }
    }
    count = 0;
    for (node = gPointLights; node != NULL; node = node->next) {
        if (((node->visibleViews & viewMask) || (flags & 0x20) || !(node->objectMask & 1)) && (node->objectMask & mask) &&
            node->disabled == 0 && !(node->hiddenViews & viewMask)) {
            if (node->unk_4 == 0) {
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
                // here, so its wording and position are a guess. The ROM computes maxLights - 1 at 0x1515DCF0, before
                // flags & 4 at 0x1515DCF8; without this test the two swap places and gdl and flags trade $s3 and $s2
                // (score 600).
                if (maxLights - 1 > 0) {
                }
                lp[0] = node->position[0];
                if (lp[0] != -0x8000) {
                    lp[1] = node->position[1];
                    lp[2] = node->position[2];
                } else {
                    // With the -0x8000 marker, the two signed coordinates hold the halves of an address.
                    src = (f32 *)(((u32)node->position[1] << 16) | (node->position[2] & 0xFFFF));
                    lp[0] = src[0];
                    lp[1] = src[1];
                    lp[2] = src[2];
                }
                // The three products and their sum keep the low word. The range test is signed.
                d = (s32)((u32)(pos[0] - lp[0]) * (pos[0] - lp[0]) +
                          (u32)(pos[1] - lp[1]) * (pos[1] - lp[1]) +
                          (u32)(pos[2] - lp[2]) * (pos[2] - lp[2]));
                if (!(flags & 4) && (node->range << 17) < d) {
                    d = 0x7FFFFFFF;
                }
            }
            // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
            // here, so its wording and position are a guess. The ROM computes flags & 4 at 0x1515DCF8, in the delay slot of
            // the unk_4 test, so also for nodes that never use it; without this test it is computed only
            // inside the unk_4 == 0 block (score 650).
            if (flags & 4) {
            }
            for (i = 0; i < maxLights - 1; i++) {
                if (d < dist[i]) {
                    for (k = maxLights - 2; k > i; k--) {
                        dist[k] = dist[k - 1];
                        nodes[k] = nodes[k - 1];
                    }
                    dist[i] = d;
                    nodes[i] = node;
                    if (count != maxLights - 1) {
                        count++;
                    }
                    break;
                }
            }
        }
    }
    if (maxLights != 0) {
        if (count & 1) {
            extra = 1;
            if (listOut != NULL) {
                listOut[count] = NULL;
            }
        } else {
            extra = 0;
        }
        if (countOut != NULL) {
            if (extra != 0) {
                *countOut = (count + extra + 1) | 0x80;
            } else {
                *countOut = count + extra + 1;
            }
        }
        gMoveWd(gdl++, G_MW_NUMLIGHT, G_MWO_NUMLIGHT, (count + extra) * sizeof(*lights) + sizeof(*lights));
    } else {
        if (countOut != NULL) {
            *countOut = count;
        }
        gMoveWd(gdl++, G_MW_NUMLIGHT, G_MWO_NUMLIGHT, count * sizeof(*lights));
    }
    if (maxLights != 0) {
        Game18A8F0LightOutput *light = &lights[gFrameBufferIndex * maxLights + count];

        light->direction[0] = gViewLightDirections[viewport][0];
        light->direction[1] = gViewLightDirections[viewport][1];
        light->direction[2] = gViewLightDirections[viewport][2];
        if (flags & 2) {
            light->color[0] = light->colorCopy[0] = col2[0];
            light->color[1] = light->colorCopy[1] = col2[1];
            light->color[2] = light->colorCopy[2] = col2[2];
        } else {
            light->color[0] = light->colorCopy[0] = 0;
            light->color[1] = light->colorCopy[1] = 0;
            light->color[2] = light->colorCopy[2] = 0;
        }
        light -= count;
        for (i = 0; i < count; i++) {
            node = nodes[i];
            if (listOut != NULL) {
                listOut[i] = node;
            }
            if (flags & 0x20) {
                node->visibleViews |= viewMask;
            }
            if (node->unk_4 != 0) {
                goto emit_light;
            }
            light_write_point_light(node, viewport, light, x, y, z, flags);
emit_light:
            gDma2p(gdl++, G_MOVEMEM, light, sizeof(*lights), G_MV_LIGHT, i * sizeof(*lights) + G_MVO_L2);
            light++;
        }
        if (extra != 0) {
            gDma2p(gdl++, G_MOVEMEM, gBlackLight, sizeof(*lights), G_MV_LIGHT, i * sizeof(*lights) + G_MVO_L2);
        }
        gDma2p(gdl++, G_MOVEMEM, &lights[gFrameBufferIndex * maxLights + i], sizeof(*lights), G_MV_LIGHT,
               (i + extra + 1) * sizeof(*lights) + G_MVO_L0);
        gDma2p(gdl++, G_MOVEMEM, ambient, sizeof(*lights), G_MV_LIGHT,
               (i + extra + 2) * sizeof(*lights) + G_MVO_L0);
    }
    return gdl;
}
Zone *light_find_zone_at(s32, s32, s32, s32, LevelPointLink *);
void light_get_directional_at(s32, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);

void light_get_ambient_at(s32 arg0, s32 y, s32 arg2, s32 arg3, u8 *arg4, u32 arg5, s32 arg6) {
    Zone *result;
    s32 i;
    s32 value;
    u8 tint[3];
    u8 colorA[3];
    u8 colorB[3];
    u8 amountA;
    u8 amountB;
    u8 *out;
    s32 scale;
    u8 level;

    result = light_find_zone_at(arg0, y, arg2, arg3, gAmbientLightZones);
    if (result != NULL) {
        arg4[0] = result->unk_18.w & 0xFF;
        arg4[1] = (result->unk_18.w >> 8) & 0xFF;
        arg4[2] = (result->unk_18.w >> 16) & 0xFF;
    } else {
        scale = 0x100 - (((arg5 >> 5) & 3) << 6);
        out = arg4;
        for (i = 0; i < 3; i++) {
            *out++ = (gAmbientLightColor[i] * scale) >> 8;
        }
    }
    if (arg6 & 0x10) {
        light_get_directional_at(arg0, y, arg2, arg3, colorA, colorB, &amountA, &amountB);
        out = arg4;
        for (i = 0; i < 3; i++) {
            level = (((0xFF - *out) * amountA) >> 8) + *out;
            tint[i] = (colorA[i] * level) >> 8;
            level = (((0xFF - *out) * amountB) >> 8) + *out;
            *out = (colorB[i] * level) >> 8;
            value = *out + ((tint[i] * 7) >> 3);
            if (value >= 0x100) {
                value = 0xFF;
            }
            *out = value;
            out++;
        }
    }
}

void light_get_directional_at(s32 arg0, s32 y, s32 arg2, s32 arg3, u8 *arg4,
                   u8 *arg5, u8 *arg6, u8 *arg7) {
    Zone *temp_v0;

    temp_v0 = light_find_zone_at(arg0, y, arg2, 0, gDirectionalLightZones);
    if (temp_v0 != 0) {
        arg4[0] = temp_v0->unk_18.w & 0xFF;
        arg4[1] = (temp_v0->unk_18.w >> 8) & 0xFF;
        arg4[2] = (temp_v0->unk_18.w >> 16) & 0xFF;
        arg5[0] = temp_v0->unk_1C.w & 0xFF;
        arg5[1] = (temp_v0->unk_1C.w >> 8) & 0xFF;
        arg5[2] = (temp_v0->unk_1C.w >> 16) & 0xFF;
        *arg6 = (temp_v0->unk_1C.w >> 24) & 0xFF;
        *arg7 = (temp_v0->unk_18.w >> 24) & 0xFF;
    } else {
        arg4[0] = gDirectionalLightColor[0];
        arg4[1] = gDirectionalLightColor[1];
        arg4[2] = gDirectionalLightColor[2];
        arg5[0] = gDirectionalAmbientColor[0];
        arg5[1] = gDirectionalAmbientColor[1];
        arg5[2] = gDirectionalAmbientColor[2];
        *arg6 = gDirectionalLightAmount;
        *arg7 = gDirectionalAmbientAmount;
    }
}

Gfx *lights_write_commands(Gfx *arg0, const Game18A8F0LightOutput *arg1, u8 arg2, u8 arg3, const Ambient *arg4) {
    s32 count;
    s32 special;
    s32 index;

    count = arg3 & 0x7F;
    if (count != arg3) {
        special = 1;
    } else {
        special = 0;
    }
    gMoveWd(arg0++, G_MW_NUMLIGHT, G_MWO_NUMLIGHT, count * sizeof(*arg1));
    for (index = 0; index < count - special - 1; index++) {
        gDma2p(arg0++, G_MOVEMEM, &arg1[gFrameBufferIndex * arg2 + index], sizeof(*arg1), G_MV_LIGHT,
               index * sizeof(*arg1) + G_MVO_L2);
    }
    if (special != 0) {
        gDma2p(arg0++, G_MOVEMEM, gBlackLight, sizeof(*arg1), G_MV_LIGHT, index * sizeof(*arg1) + G_MVO_L2);
    }
    gDma2p(arg0++, G_MOVEMEM, &arg1[gFrameBufferIndex * arg2 + index], sizeof(*arg1), G_MV_LIGHT,
           (index + special + 1) * sizeof(*arg1) + G_MVO_L0);
    gDma2p(arg0++, G_MOVEMEM, arg4, sizeof(*arg1), G_MV_LIGHT,
           (index + special + 2) * sizeof(*arg1) + G_MVO_L0);
    return arg0;
}

void light_get_ambient_at(s32, s32, s32, s32, u8 *, u32, s32);


void light_tint_color_at(s32 arg0, s32 x, s32 y, s32 z, s32 mode,
                   u8 *color, u32 flags, s32 options) {
    Vec3f *pos;
    Vec3f *rgb;
    Vec3f position;
    Vec3f channels;
    f32 intensity, dist, amount;
    s32 count, index, value;
    s32 lights;
    PointLight **slot;
    PointLight *light;

    light_get_ambient_at(x, y, z, mode, color, flags, options);
    channels.x = color[0];
    channels.y = color[1];
    channels.z = color[2];
    index = 0;
    lights = gLevelLightCount & 0x7F;
    count = lights - 1;
    pos = &position;
    rgb = &channels;
    if (count > 0) for (slot = gLevelLights;;) {
        light = *slot;
        index++;
        if (light != 0) {
            position.x = light->position[0];
            position.y = light->position[1];
            position.z = light->position[2];
            intensity = light->range * 2048.0f;
            dist = (pos->z - (f32)z) * (pos->z - (f32)z) +
                   ((pos->x - (f32)x) * (pos->x - (f32)x) +
                    (pos->y - (f32)y) * (pos->y - (f32)y));
            amount = intensity / dist;
            if (amount > 1.0f) amount = 1.0f;
            rgb->x += amount * light->color[0];
            rgb->y += amount * light->color[1];
            rgb->z += amount * light->color[2];
        }
        slot++;
        if (index == count) break;
    }
    value = channels.x;
    if (value >= 256) value = 255;
    color[0] = value;
    value = channels.y;
    if (value >= 256) value = 255;
    color[1] = value;
    value = channels.z;
    if (value >= 256) value = 255;
    color[2] = value;
}

s32 zone_test_actor(Actor *, Zone *, s32);

Zone *light_find_zone_at(s32 arg0, s32 y, s32 arg2, s32 arg3, LevelPointLink *arg4) {
    Actor actor;
    Zone *entry;

    actor.x_position = (f32)arg0;
    actor.y_position = (f32)y;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.old_x_position = (f32)arg0;
    actor.z_position = (f32)arg2;
    actor.old_z_position = (f32)arg2;
    if (arg4 != 0) {
        do {
            entry = arg4->point;
            if ((entry->disabled == 0) &&
                ((arg3 == 0) || (((entry->unk_18.w >> 24) & arg3) != 0)) &&
                (((entry->kindAndShape >> 2) == 0x18) ||
                 ((entry->unk_18.w >> 31) == 0)) &&
                (zone_test_actor(&actor, entry, 0) == 0)) {
                return arg4->point;
            }
            arg4 = arg4->next;
        } while (arg4 != 0);
    }
    return 0;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic (sqrtf)


void light_write_point_light(PointLight *light, s32 slot, Game18A8F0LightOutput *output, s32 x, s32 y,
                   s32 z, s32 flags) {
    s32 i;
    f32 transformed[3];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    s32 normal[3];
    s32 position[3];
    f32 *source;

    position[0] = light->position[0];
    if (position[0] != -0x8000) {
        position[1] = light->position[1];
        position[2] = light->position[2];
    } else {
        source = (f32 *)(((u32)light->position[1] << 16) | (light->position[2] & 0xFFFF));
        position[0] = source[0];
        position[1] = source[1];
        position[2] = source[2];
    }
    if (flags & 2) {
        dx = position[0] - x;
        dy = position[1] - y;
        dz = position[2] - z;
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        if (distance) {
            // RULE-EXCEPTION: reuse, distance becomes the scale; the reference has exactly four words (0x6C..0x60) between transformed (0x70) and normal (0x54), a separate scale local grows the frame to 0x88 (scores 2341)
            distance = 127.0f / distance;
            dx *= distance;
            dy *= distance;
            dz *= distance;
        } else {
            dx = 127.0f;
            dy = 0.0f;
            dz = 0.0f;
        }
        normal[0] = dx;
        normal[1] = dy;
        normal[2] = dz;
    } else {
        normal[0] = 0;
        normal[1] = 0;
        normal[2] = 127;
    }
    if (light->cacheMask & (1 << slot)) {
        position[0] = light->cache[slot][0];
        position[1] = light->cache[slot][1];
        position[2] = light->cache[slot][2];
    } else {
        matrix_transform_point(gViewMatricesFloat + (slot << 6),
                     position[0], position[1], position[2],
                     &transformed[0], &transformed[1], &transformed[2]);
        position[0] = transformed[0];
        position[1] = transformed[1];
        position[2] = transformed[2];
        light->cache[slot][0] = position[0];
        light->cache[slot][1] = position[1];
        light->cache[slot][2] = position[2];
        light->cacheMask |= (1 << slot);
    }
    for (i = 0; i < 3; i++) {
        output->color[i] = light->color[i];
        output->colorCopy[i] = light->color[i];
        output->direction[i] = normal[i];
        output->position[i] = position[i];
        output->positionCopy[i] = position[i];
    }
    output->range = light->range;
}

f32 matrix_get_fixed_element(s32, s32);
void light_scale_set_fixed(f32, s32);
void light_scale_set_integer(f32, s32);
void view_update_light_scales(s32 arg0) {
    light_scale_set_fixed(1.0f / matrix_get_fixed_element(arg0, 0), 0);
    light_scale_set_fixed(1.0f / matrix_get_fixed_element(arg0, 5), 1);
    light_scale_set_fixed(1.0f / matrix_get_fixed_element(arg0, 0xA), 2);
    light_scale_set_integer(-matrix_get_fixed_element(arg0, 0xE), 3);
}
f32 matrix_get_fixed_element(s32 matrix, s32 index) {
    s32 value;
    s16 *halfword;

    halfword = (s16 *)matrix + index;
    value = *halfword;
    halfword = halfword + 0x10;
    value = *(u16 *)halfword | (value * 0x10000);
    return (f32)value * 0.000015258789f;
}

void light_scale_set_fixed(f32 arg0, s32 arg1) {
    f32 var_fv0;

    var_fv0 = 32767.0f;
    if (var_fv0 <= arg0) {
        arg0 = var_fv0;
    } else if (arg0 < -32768.0f) {
        arg0 = -32768.0f;
    }
    arg0 *= 65536.0f;
    gViewLightScales[arg1] = (s32) arg0;
}

void light_scale_set_integer(f32 arg0, s32 arg1) {
    f32 var_fv0;

    var_fv0 = 32767.0f;
    if (arg0 >= var_fv0) {
        arg0 = var_fv0;
    } else if (arg0 < -32768.0f) {
        arg0 = -32768.0f;
    }
    gViewLightScales[arg1] = (s32) arg0;
}
void memory_free(s32);

void point_light_free(PointLight *arg0) {
    PointLight *var_a1;
    PointLight *var_v0;

    var_a1 = gPointLights;
    var_v0 = 0;
    if (var_a1 != arg0) {
        do {
            var_v0 = var_a1;
            var_a1 = var_a1->next;
        } while (var_a1 != arg0);
    }
    if (var_v0 != 0) {
        var_v0->next = var_a1->next;
    } else {
        gPointLights = var_a1->next;
    }
    memory_free((s32)var_a1);
}
void point_light_set_group_disabled(s32 arg0, u8 disabled) {
    PointLight *var_v0;

    var_v0 = gPointLights;
    if (var_v0 != 0) {
        do {
            if (arg0 == var_v0->group) {
                var_v0->disabled = disabled;
            }
            var_v0 = var_v0->next;
        } while (var_v0 != 0);
    }
}
f32 zone_get_area(Zone *);
extern void *memory_alloc_block(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

WeightedZone *weighted_zone_create(s32 zone) {
    WeightedZone *entry;

    entry = memory_alloc_block(0x10, 1, 2, 0, 1);
    if (entry == 0) {
        return 0;
    }
    entry->zone = (Zone *)zone;
    if (zone != 0) {
        entry->volume = zone_get_volume((Zone *)zone);
    } else {
        entry->volume = 0.0f;
    }
    if (zone != 0) {
        entry->area = zone_get_area((Zone *)zone);
    } else {
        entry->area = 0.0f;
    }
    entry->next = NULL;
    return entry;
}
void weighted_zone_prepend(WeightedZone **head, WeightedZone *entry) {
    entry->next = *head;
    *head = entry;
}

void zone_dispatch_action(Actor *actor, Zone *zone) {
    void (*handler)(void *, void *);
    s32 action;

    action = zone->unk_18.w;
    if ((action >= 0) && (action < 0xC)) {
        handler = gZoneActionHandlers[action];
        if (handler != 0) {
            handler(actor, zone);
        }
    }
}
s32 actor_take_hit(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void zone_apply_hit_6001d(Actor *actor, s32 arg1) {
    actor_take_hit(actor, 0x6001D, actor->facingAngle, -1);
}
typedef struct ZoneActionActor {
    u8 unk_0[0x3B];
    u8 uniqueId;
} ZoneActionActor;

typedef struct ZoneActionSelection {
    u8 unk_0[0x1C];
    s32 selection;
} ZoneActionSelection;

void zone_select_ambient_light(ZoneActionActor *actor, ZoneActionSelection *zone) {
    s32 selection;

    if (actor->uniqueId == 1) {
        selection = zone->selection;
        if ((selection >= 0) && (selection < 3)) {
            gZoneAmbientHandlers[selection]();
        }
    }
}

void zone_ambient_preset_0(Actor *arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = gAmbientLightColor[0];
    g = gAmbientLightColor[1];
    b = gAmbientLightColor[2];
    if (gZoneAmbientRed != 97.0f) {
        gZoneAmbientRed += (97.0f - gZoneAmbientRed) * 0.5f;
        r = (u8)(u32)gZoneAmbientRed;
    }
    if (gZoneAmbientGreen != 96.0f) {
        gZoneAmbientGreen += (96.0f - gZoneAmbientGreen) * 0.5f;
        g = (u8)(u32)gZoneAmbientGreen;
    }
    if (gZoneAmbientBlue != 98.0f) {
        gZoneAmbientBlue += (98.0f - gZoneAmbientBlue) * 0.5f;
        b = (u8)(u32)gZoneAmbientBlue;
    }
    light_set_ambient(r, g, b, 0);
}
void zone_ambient_preset_1(s32 arg0, s32 arg1) {
    u8 r;
    u8 g;
    u8 b;

    r = gAmbientLightColor[0];
    g = gAmbientLightColor[1];
    b = gAmbientLightColor[2];
    if (gZoneAmbientRed != 229.0f) {
        gZoneAmbientRed += (229.0f - gZoneAmbientRed) * 0.5f;
        r = (u8)(u32)gZoneAmbientRed;
    }
    if (gZoneAmbientGreen != 253.0f) {
        gZoneAmbientGreen += (253.0f - gZoneAmbientGreen) * 0.5f;
        g = (u8)(u32)gZoneAmbientGreen;
    }
    if (gZoneAmbientBlue != 160.0f) {
        gZoneAmbientBlue += (160.0f - gZoneAmbientBlue) * 0.5f;
        b = (u8)(u32)gZoneAmbientBlue;
    }
    light_set_ambient(r, g, b, 0);
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                        /* extern */

void zone_pulse_ambient_light(s32 arg0, s32 arg1) {
    f32 wave;
    f32 red;
    f32 green;
    f32 blue;
    u8 color[3];

    color[0] = gAmbientLightColor[0];
    color[1] = gAmbientLightColor[1];
    color[2] = gAmbientLightColor[2];
    wave = sinf(gZoneAmbientPhase);
    red = (wave * 29.5f) + 127.5f;
    green = (wave * 71.0f) + 109.0f;
    blue = (wave * 26.0f) + 26.0f;
    gZoneAmbientPhase += 0.071f * gFrameTimeStep;
    gZoneAmbientPhase = math_wrap_two_pi(gZoneAmbientPhase);
    if (red != gZoneAmbientRed) {
        gZoneAmbientRed += (red - gZoneAmbientRed) * 0.5f;
        color[0] = (u8) (u32) gZoneAmbientRed;
    }
    if (green != gZoneAmbientGreen) {
        gZoneAmbientGreen += (green - gZoneAmbientGreen) * 0.5f;
        color[1] = (u8) (u32) gZoneAmbientGreen;
    }
    if (blue != gZoneAmbientBlue) {
        gZoneAmbientBlue += (blue - gZoneAmbientBlue) * 0.5f;
        color[2] = (u8) (u32) gZoneAmbientBlue;
    }
    light_set_ambient((s32) color[0], (s32) color[1], (s32) color[2], 0);
}
void zone_check_action_2_selection(ZoneActionActor *actor, ZoneActionSelection *zone) {
    s32 index;

    if (actor->uniqueId == 1) {
        index = zone->selection;
        // The ROM performs only half of this empty test (ruling of 2026-12-23): `index < 3` leaves no instruction and follows
        // zone_select_ambient_light; the ROM does not show the bound, others give the same bytes. `index >= 0` alone or no test loses the
        // other half too (score 725).
        // rom-evidence: lw $v0,0x1C($a1) at 0x1515FB80 and bltz $v0 at 0x1515FB84 load the selection and test index >= 0
        if ((index >= 0) && (index < 3)) {
        }
    }
}
void zone_apply_hit_6002d(Actor *actor, s32 arg1) {
    actor_take_hit(actor, 0x6002D, actor->facingAngle, -1);
}
typedef struct ElectricRectangleHitSource {
    u8 unk_0[0x98];
    Actor *sourceActor;
} ElectricRectangleHitSource;

ElectricRectangleHitSource *electric_rectangle_find_by_zone(s32);

void zone_apply_hit_6002e(Actor *target, s32 zone) {
    ElectricRectangleHitSource *result;
    Actor *actor = 0;
    s32 sourceIndex;

    result = electric_rectangle_find_by_zone(zone);
    if (result != 0) {
        actor = result->sourceActor;
    }
    if (actor != 0) {
        sourceIndex = actor - gActors;
    } else {
        sourceIndex = -1;
    }
    actor_take_hit(target, 0x6002E, target->facingAngle, sourceIndex);
}
s32 actor_take_hit(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void zone_apply_hit_33(s32 actor, s32 arg1) {
    actor_take_hit((void *)actor, 0x33, 0xC000, -1);
}
void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void actor_hide_body(u8 *);
void player_die(u8 *, s32);
s32 math_approximate_distance(s32, s32, s32, s32);

void zone_burst_player(Actor *actor, Zone *zone) {
    s32 distance;
    f32 limit;
    f32 scaled;

    if (actor->extension != 0 && actor->extension->deathStage == 0) {
        if (zone->unk_1C.w != 0) {
            scaled = (f32)zone->unk_1C.w * 0.01f;
            distance = math_approximate_distance(zone->x, zone->z,
                                     (s32)actor->x_position,
                                     (s32)actor->z_position);
            limit = (f32)zone->halfWidth * scaled - (f32)actor->collisionRadius;
            if ((f32)distance < limit) {
                return;
            }
        }
        actor_take_hit(actor, 0x2F, 0, -1);
        actor_burst_into_parts(actor, 1, 1, 1, 1, 0, 0xFF, 1);
        actor_hide_body((u8 *)actor);
        player_die((u8 *)actor, 6);
    }
}

/*
 * This unit's complete .data section, 0x8008B090-0x8008B0CC plus end-of-object padding to 0x8008B0D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gZoneActionHandlers[])(void *, void *) = {
    (void (*)(void *, void *))zone_apply_hit_6001d,
    (void (*)(void *, void *))zone_select_ambient_light,
    (void (*)(void *, void *))zone_check_action_2_selection,
    (void (*)(void *, void *))zone_create_ground_vapor,
    (void (*)(void *, void *))zone_apply_hit_60034,
    (void (*)(void *, void *))zone_apply_hit_6002d,
    (void (*)(void *, void *))zone_burst_player,
    (void (*)(void *, void *))zone_apply_hit_33,
    (void (*)(void *, void *))zone_apply_hit_6002e,
    (void (*)(void *, void *))zone_send_timed_effect_event,
    NULL,
    (void (*)(void *, void *))zone_request_drifting_models,
};
void (*gZoneAmbientHandlers[])(void) = {
    (void (*)(void))zone_ambient_preset_0,
    (void (*)(void))zone_ambient_preset_1,
    (void (*)(void))zone_pulse_ambient_light,
};

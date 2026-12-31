#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_vec.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/rendering/projected_shadows.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct ShadowViewMatrix {
    f32 values[16];
} ShadowViewMatrix;

s32 shadow_measure_actor(s32 actorIndex, f32 *extentX, f32 *extentY, f32 *extentZ) {
    s32 kind;
    Actor *actor;
    s32 count;
    s32 i;
    f32 x;
    f32 y;
    f32 z;

    actor = &gActors[actorIndex];
    kind = actor->id;
    *extentZ = 0.0f;
    *extentY = 0.0f;
    *extentX = 0.0f;
    if (actor->jointMatrices == NULL || gActorMatricesFixed != 0) {
        return 0;
    }
    count = model_get_joint_count(kind);
    for (i = 0; i < count; i++) {
        // RULE-EXCEPTION: copy of actor->jointMatrices, the reference reloads lw $v1,0x1D4($t0) once per iteration (0x15184200, 0x151842AC) and indexes from it; indexing actor->jointMatrices directly scores 220 with frame 0x38
        f32 (*matrices)[4][4] = actor->jointMatrices;

        // RULE-EXCEPTION: in-place update, x/y/z hold the matrix translation and are then reduced in place (0x1518421C sub.s $f0,$f0,$f4 subtracts into the loaded register); the joined subtraction scores 140
        x = matrices[i][3][0];
        y = matrices[i][3][1];
        z = matrices[i][3][2];
        x -= actor->x_position;
        y -= actor->y_position;
        z -= actor->z_position;
        if (x < 0.0f) {
            x = -x;
        }
        if (*extentX < x) {
            *extentX = x;
        }
        if (y < 0.0f) {
            y = -y;
        }
        if (*extentY < y) {
            *extentY = y;
        }
        if (z < 0.0f) {
            z = -z;
        }
        if (*extentZ < z) {
            *extentZ = z;
        }
    }
    if (*extentX == 0.0f || *extentY == 0.0f || *extentZ == 0.0f) {
        // RULE-EXCEPTION: reuse, x and y (loop distances) hold the converted size and the radius (0x15184314 cvt.s.w $fv0; 0x15184318 mul.s $fv1; 0x1518434C cvt.s.w $fv0 again); fresh locals score 125, the 17 other x/y/z assignments 10-35
        x = gModelDescriptors[actor->id]->collisionRadius;
        y = actor->xz_scale * x;
        *extentZ = y;
        *extentX = y;
        x = gModelDescriptors[actor->id]->collisionHalfHeight + gModelDescriptors[actor->id]->collisionCenterY;
        *extentY = actor->y_scale * x;
    }
    // RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset on this path (0x151842E4 bc1fl to the epilogue) while the early exit sets it (0x151841C4 or $v0,$zero,$zero); the void form scores 1465
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void matrix_look_at_view(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void guPerspectiveF(void *, void *, f32, f32, f32, f32, f32);
f32 math_atan2(f32, f32);
void matrix_to_fixed(void *, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_multiply(void *, void *, void *);
void matrix_scale(void *, f32, f32, f32);
f32 vector_magnitude(void *);
s32 math_approximate_length(s32, s32, s32);
extern ShadowViewMatrix gShadowViewMatrices[];

f32 shadow_prepare_projection(s32 actorIndex, s32 slot, f32 extentX, f32 extentY, f32 extentZ, f32 previousDistance) {
    Vec3f delta;
    f32 pos[3];
    f32 target[3];
    f32 sx;
    f32 sy;
    f32 sz;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    f32 bestDistance;
    f32 scale;
    s32 i;
    f32 projection[16];
    f32 scaleMatrix[16];
    f32 minY;
    s32 done;
    f32 dist;
    PointLight *light;
    f32 lightPos[3];
    s32 count;
    f32 s;
    f32 ratio;
    f32 elem;

    done = 0;
    bestDistance = 5000.0f;
    pos[0] = gActors[actorIndex].x_position;
    pos[1] = gActors[actorIndex].y_position;
    pos[2] = gActors[actorIndex].z_position;
    scale = 2.0f;
    count = 0;
    if (gShadowSkipPointLights == 0) {
        for (light = gPointLights; light != NULL; light = light->next) {
            if (light->unk_4 == 0 && light->disabled == 0) {
                lightPos[0] = light->position[0];
                lightPos[1] = light->position[1];
                lightPos[2] = light->position[2];
                dist = math_approximate_length(lightPos[0] - pos[0], lightPos[1] - pos[1], lightPos[2] - pos[2]);
                if (dist < bestDistance && previousDistance < dist) {
                    bestDistance = dist;
                    count++;
                    target[0] = lightPos[0];
                    target[1] = lightPos[1];
                    target[2] = lightPos[2];
                }
            }
        }
    }
    if (count == 0) {
        if (previousDistance != 0.0f) {
            return 0.0f;
        }
        if (gShadowFallbackLightOffset[1] <= 0.0f) {
            gShadowFallbackLightOffset[0] = 100.0f;
            gShadowFallbackLightOffset[1] = 600.0f;
            gShadowFallbackLightOffset[2] = -200.0f;
        }
        bestDistance = 1.0f;
        target[0] = pos[0] + gShadowFallbackLightOffset[0] * gShadowDistanceScale;
        target[1] = pos[1] + gShadowFallbackLightOffset[1] * gShadowDistanceScale;
        target[2] = pos[2] + gShadowFallbackLightOffset[2] * gShadowDistanceScale;
    }
    if (*(s32 *)gCameraSnapFrames != 0 || gShadowPassesPerActor >= 2) {
        gShadowLightPositions[slot][0] = target[0];
        gShadowLightPositions[slot][1] = target[1];
        gShadowLightPositions[slot][2] = target[2];
    } else {
        gShadowLightPositions[slot][0] += (target[0] - gShadowLightPositions[slot][0]) * 0.3f;
        gShadowLightPositions[slot][1] += (target[1] - gShadowLightPositions[slot][1]) * 0.3f;
        gShadowLightPositions[slot][2] += (target[2] - gShadowLightPositions[slot][2]) * 0.3f;
    }
    vector_subtract(pos, gShadowLightPositions[slot], &delta);
    gShadowLightDistance = vector_magnitude(&delta);
    if (gShadowLightDistance < 200.0f) {
        f32 x;

        s = 200.0f / gShadowLightDistance;
        gShadowLightDistance = 200.0f;
        x = delta.x * s;
        gShadowLightPositions[slot][0] += x - delta.x;
        delta.x = x;
        gShadowLightPositions[slot][1] += delta.y * s - delta.y;
        delta.y *= s;
        gShadowLightPositions[slot][2] += delta.z * s - delta.z;
        delta.z *= s;
    }
    if (gShadowLimitLightSlope != 0) {
        minY = sqrtf(delta.x * delta.x + delta.z * delta.z) * 0.57735f;
        if (minY < 10.0f) {
            minY = 10.0f;
        }
    } else {
        minY = 10.0f;
    }
    if (delta.y < minY) {
        gShadowLightPositions[slot][1] += minY - delta.y;
        delta.y = minY;
        dist = math_approximate_length(delta.x, delta.y, delta.z);
        ratio = gShadowLightDistance / dist;
        gShadowLightDistance = dist;
        gShadowLightPositions[slot][0] += delta.x * ratio - delta.x;
        gShadowLightPositions[slot][1] += delta.y * ratio - delta.y;
        gShadowLightPositions[slot][2] += delta.z * ratio - delta.z;
    }
    if (5000.0f * gShadowDistanceScale < gShadowLightDistance) {
        gShadowFarZ = 0.0f;
        gShadowNearZ = gShadowFarZ;
        return 0.0f;
    }
    if (gShadowReducedProjectionMask != 0) {
        extentY *= 0.25f;
        gShadowFarZ = -(gShadowReach * gShadowDistanceScale * 0.5f) - gShadowLightDistance;
    } else {
        gShadowFarZ = -gShadowReach * gShadowDistanceScale - gShadowLightDistance;
    }
    matrix_look_at_view(gShadowViewMatrices[slot].values, gShadowLightPositions[slot][0],
                  gShadowLightPositions[slot][1], gShadowLightPositions[slot][2],
                  pos[0], pos[1], pos[2], 0.0f, 1.0f, 0.0f);
    maxY = 0.0f;
    maxX = 0.0f;
    maxZ = -1000000.0f;
    for (i = 0; i < 8; i++) {
        matrix_transform_point(&gShadowViewMatrices[slot],
                               pos[0] + gShadowBoxCorners[i][0] * extentX,
                               pos[1] + gShadowBoxCorners[i][1] * extentY,
                               pos[2] + gShadowBoxCorners[i][2] * extentZ, &sx, &sy, &sz);
        if (sz == 0.0f) {
            sz = 0.0001f;
        }
        sx /= sz;
        sy /= sz;
        if (sx < 0.0f) {
            sx = -sx;
        }
        if (maxX < sx) {
            maxX = sx;
        }
        if (sy < 0.0f) {
            sy = -sy;
        }
        if (maxY < sy) {
            maxY = sy;
        }
        if (maxZ < sz) {
            maxZ = sz;
        }
    }
    if (maxX < 0.01f || maxY < 0.01f) {
        gShadowFarZ = 0.0f;
        gShadowNearZ = gShadowFarZ;
        return 0.0f;
    }
    gShadowProjectionScaleX = 1.0f / maxX;
    gShadowProjectionScaleY = 1.0f / maxY;
    if (gShadowProjectionScaleX < 1.0f) {
        gShadowProjectionScaleX = 1.0f;
    }
    if (gShadowProjectionScaleY < 1.0f) {
        gShadowProjectionScaleY = 1.0f;
    }
    if (maxZ < -1.0f) {
        gShadowNearZ = maxZ;
        do {
            f32 v = 1.0f;

            guPerspectiveF(projection, &gShadowPerspectiveNorm[slot],
                           math_atan2(1.0f, gShadowProjectionScaleY) * 57.295776f,
                           math_atan2(1.0f, gShadowProjectionScaleX) * 57.295776f,
                           -gShadowNearZ, -gShadowFarZ, scale);
            matrix_multiply(&gShadowViewMatrices[slot], projection, projection);
            for (i = 0; i < 16; i++) {
                elem = projection[i];
                if (elem < 0.0f) {
                    elem = -elem;
                }
                if (v < elem) {
                    v = elem;
                }
            }
            if (v < 32767.0f) {
                done = 1;
            } else {
                scale *= 0.5f;
            }
        } while (done == 0);
        matrix_scale(scaleMatrix, 0.5f, 0.5f, 1.0f);
        matrix_multiply(projection, scaleMatrix, projection);
        matrix_to_fixed(projection, (s32)(gShadowProjectionMatrices + (slot << 7) + (gFrameBufferIndex << 6)));
    } else {
        gShadowFarZ = 0.0f;
        gShadowNearZ = gShadowFarZ;
        return 0.0f;
    }
    gShadowTextureAddress = ((s32)gShadowTextureBuffer + 0x3F) & ~0x3F;
    gShadowBaseAlpha = 0xFF - (gActors[actorIndex].ambientColor[0] >> 1);
    if (gShadowBaseAlpha > 185.0f) {
        gShadowBaseAlpha = 185.0f;
    }
    if (gActors[actorIndex].rootOffsetY < -10.0f) {
        gShadowBaseAlpha += gShadowBaseAlpha * (gActors[actorIndex].rootOffsetY + 10.0f) * 0.02f;
        if (gShadowBaseAlpha <= 5.0f) {
            return 0.0f;
        }
    }
    return bestDistance;
}

s32 math_approximate_length(s32, s32, s32);
s32 shadow_measure_actor(s32, f32 *, f32 *, f32 *);

s32 shadow_get_caster_distance_and_extents(s32 actorIndex, s32 view, f32 *extentX, f32 *extentY, f32 *extentZ) {
    f32 x;
    f32 y;
    f32 z;
    s32 distance;
    f32 scale;

    x = gActors[actorIndex].x_position;
    y = gActors[actorIndex].y_position;
    z = gActors[actorIndex].z_position;
    distance = math_approximate_length((s32)(x - gCameras[view].position.x),
                                       (s32)(y - gCameras[view].position.y),
                                       (s32)(z - gCameras[view].position.z));
    if (distance >= 0x7D1) {
        gShadowFarZ = 0.0f;
        gShadowNearZ = gShadowFarZ;
        return 0;
    }
    shadow_measure_actor(actorIndex, extentX, extentY, extentZ);
    scale = 1.3f;
    *extentX *= scale;
    *extentY *= scale;
    *extentZ *= scale;
    if ((*extentX == 0.0f) || (*extentY == 0.0f) || (*extentZ == 0.0f)) {
        gShadowFarZ = 0.0f;
        gShadowNearZ = gShadowFarZ;
        return 0;
    }
    return distance;
}
typedef struct ShadowCommand {
    u32 w0;
    u32 w1;
} ShadowCommand;

void *view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_set_color_image(void *);
void *actor_draw_model(void *, s32, s32, f32 (*)[4][4], s32, s32 *, s32, s32);
void *view_load_matrices(void *, s32);

void *shadow_draw_actor_to_texture(ShadowCommand *gdl, s32 actorIndex, s32 slot, s32 viewport) {
    s32 detailIndex;
    s32 bounds[3];

    if (gActors[actorIndex].playerIndex == 0xFF) {
        detailIndex = gActors[actorIndex].representationIndex + 1;
    } else {
        detailIndex = gActors[actorIndex].representationIndex;
    }
    { ShadowCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { ShadowCommand *command = gdl++; command->w0 = 0xFF48003F; command->w1 = gShadowTextureAddress; }
    { ShadowCommand *command = gdl++; command->w0 = 0xDE000000; command->w1 = (u32)gShadowTextureSetupList; }
    { ShadowCommand *command = gdl++; command->w0 = 0xDB0E0000; command->w1 = gShadowPerspectiveNorm[slot]; }
    { ShadowCommand *command = gdl++; command->w0 = 0xDC080008; command->w1 = (u32)gShadowTextureViewport; }
    { ShadowCommand *command = gdl++; command->w0 = 0xDA380007; command->w1 = (u32)(gShadowProjectionMatrices + (slot << 7) + (gFrameBufferIndex << 6)); }
    { ShadowCommand *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentityPhysical; }
    bounds[0] = bounds[1] = bounds[2] = 0;
    gdl = actor_draw_model(gdl, actorIndex, viewport, gActors[actorIndex].jointMatrices,
                           actor_get_view_opacity(&gActors[actorIndex], viewport), bounds, 3, 1);
    { ShadowCommand *command = gdl++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    { ShadowCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (detailIndex < 2) {
        { ShadowCommand *command = gdl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF87C; }
        { ShadowCommand *command = gdl++; command->w0 = 0xFA000000; command->w1 = 0xFFFFFFFF; }
        { ShadowCommand *command = gdl++; command->w0 = 0xEF003C3F; command->w1 = 0x0F0A4000; }
        { ShadowCommand *command = gdl++; command->w0 = 0xFD900000; command->w1 = gShadowTextureAddress; }
        { ShadowCommand *command = gdl++; command->w0 = 0xF5900000; command->w1 = 0x07018060; }
        { ShadowCommand *command = gdl++; command->w0 = 0xE6000000; command->w1 = 0; }
        { ShadowCommand *command = gdl++; command->w0 = 0xF3000000; command->w1 = 0x077FF100; }
        { ShadowCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
        { ShadowCommand *command = gdl++; command->w0 = 0xF5881000; command->w1 = 0x00018060; }
        { ShadowCommand *command = gdl++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
        { ShadowCommand *command = gdl++; command->w0 = 0xE40FC0FC; command->w1 = 0; }
        { ShadowCommand *command = gdl++; command->w0 = 0xE1000000; command->w1 = 0x00100010; }
        { ShadowCommand *command = gdl++; command->w0 = 0xF1000000; command->w1 = 0x04000400; }
        if (detailIndex == 0) {
            { ShadowCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { ShadowCommand *command = gdl++; command->w0 = 0xFD900000; command->w1 = gShadowTextureAddress; }
            { ShadowCommand *command = gdl++; command->w0 = 0xF5900000; command->w1 = 0x07018060; }
            { ShadowCommand *command = gdl++; command->w0 = 0xE6000000; command->w1 = 0; }
            { ShadowCommand *command = gdl++; command->w0 = 0xF3000000; command->w1 = 0x077FF100; }
            { ShadowCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { ShadowCommand *command = gdl++; command->w0 = 0xF5881000; command->w1 = 0x00018060; }
            { ShadowCommand *command = gdl++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
            { ShadowCommand *command = gdl++; command->w0 = 0xE40FC0FC; command->w1 = 0; }
            { ShadowCommand *command = gdl++; command->w0 = 0xE1000000; command->w1 = 0x00100010; }
            { ShadowCommand *command = gdl++; command->w0 = 0xF1000000; command->w1 = 0x04000400; }
        }
        { ShadowCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    }
    { ShadowCommand *command = gdl++; command->w0 = 0xD9FFFFFF; command->w1 = 0x00200001; }
    gdl = render_set_color_image(gdl);
    gdl = view_set_scissor(gdl, gViewCurrent, 0, 0, 0, 0);
    gdl = view_load_matrices(gdl, viewport);
    gActors[actorIndex].unk123 = 1;
    return gdl;
}
/* The collector supplies a source vertex pointer. Clipping replaces it with the
 * three coordinates interpolated along each edge and copied to Vtx.v.ob. */
typedef struct ShadowClipVertex {
    f32 x;
    f32 y;
    f32 z;
    union {
        s16 position[3];
        s16 *source;
    } coords;
} ShadowClipVertex;

ShadowClipVertex *shadow_intersect_min_y(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = (a->z - a->y) /
        ((b->y - a->y) - (b->z - a->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = out->z = a->y + (b->y - a->y) * ratio;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}
s32 shadow_inside_min_y(ShadowClipVertex *vertex) {
    return vertex->z < vertex->y;
}
ShadowClipVertex *shadow_intersect_max_x(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = (a->z + a->x) /
        ((a->x - b->x) + (a->z - b->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = -out->x;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}
s32 shadow_inside_max_x(ShadowClipVertex *vertex) {
    return vertex->x < -vertex->z;
}
ShadowClipVertex *shadow_intersect_max_y(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = (a->z + a->y) /
        ((a->y - b->y) + (a->z - b->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = -out->y;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}
s32 shadow_inside_max_y(ShadowClipVertex *vertex) {
    return vertex->y < -vertex->z;
}
ShadowClipVertex *shadow_intersect_min_x(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = (a->z - a->x) /
        ((b->x - a->x) - (b->z - a->z));
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = out->x;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}
s32 shadow_inside_min_x(ShadowClipVertex *vertex) {
    return vertex->z < vertex->x;
}

ShadowClipVertex *shadow_intersect_far(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = (gShadowFarZ - a->z) / (b->z - a->z);
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = gShadowFarZ;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}

s32 shadow_inside_far(ShadowClipVertex *vertex) {
    return gShadowFarZ < vertex->z;
}

ShadowClipVertex *shadow_intersect_near(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = (gShadowNearZ - a->z) / (b->z - a->z);
    out->x = a->x + (b->x - a->x) * ratio;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = gShadowNearZ;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}

s32 shadow_inside_near(ShadowClipVertex *vertex) {
    return vertex->z < gShadowNearZ;
}
ShadowClipVertex *shadow_intersect_zero_x(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = a->x / (a->x - b->x);
    out->x = 0.0f;
    out->y = a->y + (b->y - a->y) * ratio;
    out->z = a->z + (b->z - a->z) * ratio;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}
s32 shadow_is_nonpositive_x(ShadowClipVertex *vertex) {
    return vertex->x <= 0.0f;
}
ShadowClipVertex *shadow_intersect_zero_y(ShadowClipVertex *a, ShadowClipVertex *b, ShadowClipVertex *out) {
    f32 ratio;

    ratio = a->y / (a->y - b->y);
    out->y = 0.0f;
    out->x = a->x + (b->x - a->x) * ratio;
    out->z = a->z + (b->z - a->z) * ratio;
    out->coords.position[0] = (s32)((f32)(b->coords.position[0] - a->coords.position[0]) * ratio + (f32)a->coords.position[0]);
    out->coords.position[1] = (s32)((f32)(b->coords.position[1] - a->coords.position[1]) * ratio + (f32)a->coords.position[1]);
    out->coords.position[2] = (s32)((f32)(b->coords.position[2] - a->coords.position[2]) * ratio + (f32)a->coords.position[2]);
    return out + 1;
}
s32 shadow_is_nonpositive_y(ShadowClipVertex *vertex) {
    return vertex->y <= 0.0f;
}
s32 shadow_is_positive_x(ShadowClipVertex *vertex) {
    return vertex->x > 0.0f;
}
s32 shadow_is_positive_y(ShadowClipVertex *vertex) {
    return vertex->y > 0.0f;
}
typedef ShadowClipVertex *(*ShadowIntersection)(ShadowClipVertex *, ShadowClipVertex *, ShadowClipVertex *);
typedef s32 (*ShadowPlaneTest)(ShadowClipVertex *);

extern ShadowIntersection gShadowClipIntersections[];
extern ShadowPlaneTest gShadowClipTests[];

ShadowClipVertex *shadow_clip_against_plane(ShadowClipVertex *vertices, s32 count, s32 plane,
                                            ShadowClipVertex *out) {
    s32 (*inside)(ShadowClipVertex *);
    ShadowClipVertex *(*intersect)(ShadowClipVertex *, ShadowClipVertex *, ShadowClipVertex *);
    ShadowClipVertex *previous;
    ShadowClipVertex *current;
    s32 index;

    previous = vertices + count - 1;
    intersect = gShadowClipIntersections[plane];
    inside = gShadowClipTests[plane];
    current = vertices;
    index = 0;
    if (count > 0) {
        do {
            if (inside(current) != 0) {
                if (inside(previous) != 0) {
                    out++;
                    out[-1] = *current;
                } else {
                    out = intersect(previous, current, out);
                    *out++ = *current;
                }
            } else if (inside(previous) != 0) {
                out = intersect(previous, current, out);
            }
            index++;
            previous = current;
            current++;
        } while (index != count);
    }
    return out;
}
s32 shadow_clip_polygon(ShadowClipVertex *verts, s32 count, s32 maxVerts, Vtx *out, s32 *quadEnd, s32 split) {
    ShadowClipVertex buffers[2][26];
    s32 i;
    s32 j;
    f32 scale;
    s16 *position;
    ShadowClipVertex *dst;
    ShadowClipVertex *src;
    s32 ends[3];
    ShadowClipVertex *rec;
    s32 *quad;

    src = verts;
    dst = buffers[0];
    for (i = 0; i < count; i++) {
        position = verts[i].coords.source;
        *dst = *src;
        dst->coords.position[0] = position[0];
        dst->coords.position[1] = position[1];
        dst->coords.position[2] = position[2];
        dst++;
        src++;
    }
    for (i = 0; i < 6; i++) {
        dst = shadow_clip_against_plane(buffers[i & 1], count, i, buffers[(i & 1) ^ 1]);
        count = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(ShadowClipVertex);
    }
    ends[0] = 0;
    quadEnd[0] = 0;
    if (split) {
        for (j = 0; j < 2; j++) {
            dst = shadow_clip_against_plane(buffers[i & 1], count, j + 6, &buffers[(i & 1) ^ 1][ends[j]]);
            ends[j + 1] = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(ShadowClipVertex);
        }
        i++;
        for (j = 0, quad = quadEnd; j < 4;) {
            count = ends[1] - ends[0];
            dst = shadow_clip_against_plane(&buffers[i & 1][ends[0]], count, (j++ >> 1) + 8, &buffers[(i & 1) ^ 1][*quad++]);
            *quad = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(ShadowClipVertex);
            count = ends[2] - ends[1];
            dst = shadow_clip_against_plane(&buffers[i & 1][ends[1]], count, (j++ >> 1) + 8, &buffers[(i & 1) ^ 1][*quad++]);
            *quad = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(ShadowClipVertex);
        }
        count = *quad;
        i++;
    } else {
        quadEnd[4] = count;
        quadEnd[3] = count;
        quadEnd[2] = count;
        quadEnd[1] = count;
    }
    rec = buffers[i & 1];
    for (i = 0; i < count; i++) {
        out[i].v.ob[0] = rec->coords.position[0];
        out[i].v.ob[1] = rec->coords.position[1];
        out[i].v.ob[2] = rec->coords.position[2];
        scale = 1020.0f / rec->z;
        rec->x *= scale;
        rec->y *= scale;
        out[i].v.tc[0] = 1024.0f - rec->x;
        out[i].v.tc[1] = rec->y + 1024.0f;
        out[i].v.cn[0] = 0;
        out[i].v.cn[1] = 0;
        out[i].v.cn[2] = 0;
        out[i].v.cn[3] = gShadowBaseAlpha - (rec->z - gShadowNearZ) / (gShadowFarZ - gShadowNearZ) * gShadowBaseAlpha;
        out[i].v.flag = 0;
        rec++;
    }
    return count;
}
void collision_select_layer(s32);
void bzero(void *, s32);
s32 collision_collect_overlapping_leaves(s32, s32, s32, void **);
s32 shadow_emit_level_receivers(u32 *, s32, s32, s32);

s32 shadow_collect_level_receivers(s32 centerX, s32 centerZ, s32 radius, s32 output, s32 viewMatrix, s32 outputLimit) {
    void *items[16];
    s32 count;
    u32 bits[187];
    u8 *data;
    u32 index;
    u32 maximum;
    u8 code;

    maximum = 0;
    collision_select_layer(0);
    count = collision_collect_overlapping_leaves(centerX, centerZ, radius, items);
    if (count != 0) {
        bzero(bits, 0x2EC);
        while (count != 0) {
            data = items[count - 1];
            index = 0;
            count--;
            data += 0xE;
            if (gShadowRequireMarkedTriangles != 0) {
                code = *data;
                while (code != 0) {
                    if (*data & 0x80) {
                        index = *data++ << 8;
                        index |= *data++;
                        index &= 0x7FFF;
                    } else {
                        index += *data++;
                    }
                    if (index < 0x1760 && gVisibilityTriangleMarks[index] == 1) {
                        bits[index >> 5] |= 1 << (index & 0x1F);
                        if (maximum < index) {
                            maximum = index;
                        }
                    }
                    code = *data;
                }
            } else {
                code = *data;
                while (code != 0) {
                    if (*data & 0x80) {
                        index = *data++ << 8;
                        index |= *data++;
                        index &= 0x7FFF;
                    } else {
                        index += *data++;
                    }
                    if (index < 0x1760) {
                        bits[index >> 5] |= 1 << (index & 0x1F);
                        if (maximum < index) {
                            maximum = index;
                        }
                    }
                    code = *data;
                }
            }
        }
        gShadowReceiverTriangles = (s32)gCollisionTriangles;
        gShadowTriangleBitmapEnd = &bits[maximum >> 5] + 1;
        gShadowReceiverMinX = centerX - radius;
        gShadowReceiverMaxX = centerX + radius;
        gShadowReceiverMinZ = centerZ - radius;
        gShadowReceiverMaxZ = centerZ + radius;
        return (shadow_emit_level_receivers(bits, output, viewMatrix, outputLimit) - output) / 20;
    }
    return 0;
}
typedef struct Game1B1600Owner {
    u8 unk_00[0x95];
    u8 busy;
    u8 unk_96[2];
    u8 locked;
} Game1B1600Owner;

void *memory_alloc(s32, s32, s32, s32);
s32 shadow_collect_placed_object_receivers(s32, s32, s32, s32, s32, s32, s32);
void memory_free(void *);
void *memcpy(void *, const void *, u32);
s32 actor_prepare_representation_model(Actor *, s32, s32, s32);
u8 actor_get_override_or_last_automatic_model(Actor *, s32 *);

/* Rare's packed four-triangle command (0x10): twelve 5-bit vertex indices, the third split across the words. */
#define gSP4Triangles(pkt, v00, v01, v02, v10, v11, v12, v20, v21, v22, v30, v31, v32)          \
    {                                                                                           \
        Gfx *_g = (Gfx *)(pkt);                                                                 \
                                                                                                \
        _g->words.w0 = _SHIFTL(0x10, 24, 8) | _SHIFTL(v00, 23, 5) | _SHIFTL(v01, 18, 5) |       \
                       _SHIFTL((v02) >> 2, 15, 3) | _SHIFTL(v10, 10, 5) | _SHIFTL(v11, 5, 5) |  \
                       _SHIFTL(v12, 0, 5);                                                      \
        _g->words.w1 = _SHIFTL(v02, 30, 2) | _SHIFTL(v20, 25, 5) | _SHIFTL(v21, 20, 5) |       \
                       _SHIFTL(v22, 15, 5) | _SHIFTL(v30, 10, 5) | _SHIFTL(v31, 5, 5) |         \
                       _SHIFTL(v32, 0, 5);                                                      \
    }

Gfx *shadow_draw_all(Gfx *gdl, s32 view) {
    ShadowClipVertex *records;
    u32 receiverVertexCount;
    Vtx *vtx;
    u32 total;
    s32 batch;
    s32 split;
    u32 pass;
    Gfx *pending;
    s32 j;
    s32 k;
    s32 ends[5];
    s32 i;
    s32 drawn;
    s32 left;
    s32 base;
    Gfx *head;
    u32 model;
    s32 kind;
    u32 mask;
    f32 extentX;
    f32 extentY;
    f32 extentZ;
    f32 previousDistance;
    Gfx *start;
    s32 overflow;

    drawn = 0;
    start = gdl;
    if (view != 0) {
        return gdl;
    }
    if (gShadowMaxVertices < gShadowVertexBudget) {
        gShadowVertexBudget = gShadowMaxVertices;
        gShadowReach *= 0.8f;
    } else {
        if (gSceneHeader->shadowLevel == 0) {
            gSceneHeader->shadowLevel = 400;
        }
        if (gShadowVertexBudget < gShadowReachRecoveryThreshold) {
            gShadowReach += (gSceneHeader->shadowLevel - gShadowReach) * 0.95f;
        }
        if (gShadowVertexBudget < gShadowMinVertices) {
            gShadowVertexBudget = gShadowMinVertices;
        }
    }
    vtx = memory_alloc(gShadowVertexBudget * sizeof(Vtx) + 0x1C0, 3, 1, 1);
    if (vtx == NULL) {
        return gdl;
    }
    records = memory_alloc(gShadowVertexBudget * sizeof(ShadowClipVertex), 2, 1, 1);
    if (records == NULL) {
        memory_free(vtx);
        return gdl;
    }
    memcpy(&gShadowReceiverViewports[view], &gViews[gViewCurrent].viewports[gFrameBufferIndex], sizeof(Vp));
    gShadowReceiverViewports[view].vp.vtrans[2] = (gShadowReceiverViewports[view].vp.vtrans[2] * gShadowViewportDepthScale) >> 10;
    head = gdl;
    total = 0;
    mask = 1 << view;
    for (i = 0; i < 25; i++) {
        // RULE-EXCEPTION: interchangeable, the first view test spells out 1 << view and the second uses mask: the ROM
        // computes hiddenViews & bit twice (0x151869E8 and 0x15186A08), and one spelling in both tests shares the AND
        // (score 11364). Setting mask inside the loop, or comparing the second AND with 1 << view, also scores 0.
        if (gActors[i].interaction_state == 0 || gActors[i].jointMatrices == NULL || (gActors[i].hiddenViews & (1 << view)) ||
            gActors[i].drawType != 0 || (gActors[i].drawFlags & 0x10) != 0x10 || (gActors[i].hiddenViews & mask) == mask ||
            gActors[i].animationId.uh == 0x2D8 ||
            (gActors[i].extension != NULL && (((struct Game1B1600Owner *)gActors[i].extension)->busy != 0 || ((struct Game1B1600Owner *)gActors[i].extension)->locked != 0)) ||
            (gShadowExcludedActors & (1 << i))) {
            continue;
        }
        if (gActors[i].parentIndexPlusOne != 0 && gActors[i].id != 0x62) {
            continue;
        }
        if (gActors[i].automaticRepresentationCount != 0) {
            model = actor_get_override_or_last_automatic_model(&gActors[i], &kind);
            actor_prepare_representation_model(&gActors[i], model, kind, 0);
        } else {
            model = gActors[i].id;
            kind = 0;
        }
        if (gModelAltDisplayLists[model] == NULL) {
            continue;
        }
        if (shadow_get_caster_distance_and_extents(i, view, &extentX, &extentY, &extentZ) == 0) {
            continue;
        }
        previousDistance = 0.0f;
        for (pass = 0; pass < gShadowPassesPerActor && drawn < 8 && total < gShadowVertexBudget; pass++) {
            previousDistance = shadow_prepare_projection(i, drawn, extentX, extentY, extentZ, previousDistance);
            if (previousDistance == 0.0f) {
                break;
            }
            receiverVertexCount = shadow_collect_placed_object_receivers(
                (s32)gActors[i].x_position, (s32)gActors[i].z_position, 0xE6, (s32)records,
                (s32)&gShadowViewMatrices[drawn], (s32)&records[gShadowVertexBudget - 2],
                shadow_collect_level_receivers(
                    (s32)gActors[i].x_position, (s32)gActors[i].z_position, 0xE6, (s32)records,
                    (s32)&gShadowViewMatrices[drawn], (s32)&records[gShadowVertexBudget - 2]));
            if (receiverVertexCount == 0) {
                continue;
            }
            gdl = shadow_draw_actor_to_texture((ShadowCommand *)gdl, i, drawn, view);
            if (gActors[i].playerIndex != 0xFF && gActors[i].representationIndex < 2) {
                split = 1;
            } else if (gActors[gActors[i].owner].parentIndexPlusOne == i + 1 &&
                       gActors[gActors[i].owner].playerIndex != 0xFF && gActors[i].id == 0x53) {
                split = 1;
            } else {
                split = 0;
            }
            gSPDisplayList(gdl++, gShadowReceiverSetupList);
            gSPViewport(gdl++, &gShadowReceiverViewports[view]);
            gDPSetOtherMode(gdl++, 0x082C3F, 0x5049D8);
            gDPLoadTextureBlock(gdl++, gShadowTextureAddress, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP,
                                G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            pending = gdl++;
            for (j = 0, batch = 0; j < receiverVertexCount && total < gShadowVertexBudget; j++) {
                if (j % 3 != 2) {
                    continue;
                }
                shadow_clip_polygon(&records[j - 2], 3, 0x1A, vtx, ends, split);
                for (k = 0; k < 4; k++) {
                    left = ends[k + 1] - ends[k];
                    batch += left;
                    vtx += left;
                    total += left;
                    if (batch > 16) {
                        gSPVertex(pending, &vtx[-batch], batch - left, 0);
                        pending = gdl++;
                        batch = left;
                    }
                    base = batch - left;
                    left -= 2;
                    while (left > 0) {
                        if (left >= 4) {
                            gSP4Triangles(gdl++, base, base + left - 3, base + left - 2, base, base + left - 2, base + left - 1,
                                          base, base + left, base + left + 1, base, base + left - 1, base + left);
                            left -= 4;
                        } else if (left >= 2) {
                            gSP2Triangles(gdl++, base, base + left, base + left + 1, 0, base, base + left - 1, base + left, 0);
                            left -= 2;
                        } else {
                            gSP1Triangle(gdl++, base, base + left, base + left + 1, 0);
                            left -= 1;
                        }
                    }
                }
            }
            if (batch != 0) {
                gSPVertex(pending, &vtx[-batch], batch, 0);
            } else {
                gdl = pending;
            }
            gDPPipeSync(gdl++);
            drawn++;
        }
    }
    if (drawn != 0) {
        gdl = view_load_matrices(gdl, view);
        gSPViewport(gdl++, &gViews[gViewCurrent].viewports[gFrameBufferIndex]);
    } else {
        gdl = head;
    }
    if (total >= gShadowVertexBudget) {
        gShadowVertexBudget = total + 0x30;
    } else {
        gShadowVertexBudget = total;
    }
    gShadowExcludedActors = 0;
    gShadowReducedProjectionMask = 0;
    memory_free(records);
    overflow = (gDisplayListLimit < gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (overflow) {
        return start;
    }
    return gdl;
}

void shadow_init_level(s32 level) {
    gShadowMaxVertices = 0x258;
    gShadowReachRecoveryThreshold = 0xB4;
    gShadowMinVertices = 0x5A;
    gShadowViewportDepthScale = 0x3F8;
    gShadowSkipPointLights = 0;
    gShadowPassesPerActor = 1;
    gShadowDistanceScale = 1.0f;
    gShadowLimitLightSlope = 1;
    gShadowRequireMarkedTriangles = 1;
    switch (level) {
    case 33:
        gShadowMaxVertices = 0x12C0;
        gShadowReachRecoveryThreshold = gShadowMaxVertices - 1;
        gShadowMinVertices = gShadowMaxVertices - 2;
        gShadowViewportDepthScale = 0x3F2;
        gShadowSkipPointLights = 1;
        gShadowPassesPerActor = 4;
        gShadowLimitLightSlope = 0;
        return;
    case 34:
        gShadowMaxVertices = 0x960;
        gShadowReachRecoveryThreshold = gShadowMaxVertices - 1;
        gShadowMinVertices = gShadowMaxVertices - 2;
        gShadowPassesPerActor = 4;
        gShadowLimitLightSlope = 0;
        return;
    case 20:
        gShadowRequireMarkedTriangles = 0;
        return;
    case 41:
        gShadowMaxVertices = 0x4B0;
        gShadowReachRecoveryThreshold = 0x258;
        gShadowMinVertices = 0x12C;
        return;
    }
}
/* Call context: placed_object_build_vertices: unique active project prototype */
void placed_object_build_vertices(s32, void *, s32);

s32 shadow_emit_placed_receivers(void *, s32, s32, s32);
void collision_select_layer(s32);

s32 shadow_collect_placed_object_receivers(s32 centerX, s32 centerZ, s32 searchRadius, s32 output, s32 viewMatrix, s32 outputLimit, s32 vertexCount) {
    PlacedObject *entry;
    s32 count;
    s32 i;
    s32 radius;

    if (gPlacedObjectCount == 0) {
        return vertexCount;
    }
    collision_select_layer(2);
    output += vertexCount * 0x14;
    gShadowReceiverMinX = centerX - searchRadius;
    gShadowReceiverMaxX = centerX + searchRadius;
    gShadowReceiverMinZ = centerZ - searchRadius;
    gShadowReceiverMaxZ = centerZ + searchRadius;
    count = 0;
    for (i = 0; i < gPlacedObjectCount; i++) {
        entry = &gPlacedObjects[i];
        if (entry->disabled != 0) {
            continue;
        }
        if (entry->flags & 0x60) {
            continue;
        }
        radius = (entry->depth < entry->width) ? entry->width : entry->depth;
        if (gShadowReceiverMaxX < entry->x - radius) {
            continue;
        }
        if (entry->x + radius < gShadowReceiverMinX) {
            continue;
        }
        if (gShadowReceiverMaxZ < entry->z - radius) {
            continue;
        }
        if (entry->z + radius < gShadowReceiverMinZ) {
            continue;
        }
        gCollisionFirstObjectList[count] = i;
        count++;
    }
    if (count != 0) {
        placed_object_build_vertices(count, gCollisionFirstObjectList, 0);
        gShadowReceiverTriangles = (s32)gCollisionTriangles;
        gShadowReceiverObjectCount = count;
        vertexCount += (shadow_emit_placed_receivers(gCollisionFirstObjectList, output, viewMatrix,
                                                     outputLimit) - output) / 20;
    }
    return vertexCount;
}

/*
 * This unit's complete .data section, 0x8008D3E0-0x8008D4E8 plus end-of-object padding to 0x8008D4F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

/* shadow_draw_all reads and writes this word; IDO places the viewport on the next 8-byte boundary. */
s32 gShadowVertexBudget = 0;
Vp gShadowTextureViewport[] = {
    { { { 128, 128, 511, 0 }, { 128, 128, 511, 0 } } },
};
/* The eight corners of a unit cube. */
s8 gShadowBoxCorners[8][3] = {
    { 1, 1, 1 }, { 1, 1, -1 }, { 1, -1, -1 }, { 1, -1, 1 },
    { -1, 1, 1 }, { -1, 1, -1 }, { -1, -1, -1 }, { -1, -1, 1 },
};
/* shadow_draw_all draws every shadow with this list; its address also ends the loop over gShadowBoxCorners. */
Gfx gShadowReceiverSetupList[] = {
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, SHADE, 1, TEXEL0, SHADE, 0,
                       0, 0, 0, SHADE, 1, TEXEL0, SHADE, 0),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_FRONT | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};
/* Unreferenced by native code: eight zero bytes. */
u32 D_8008D440[2] = { 0, 0 };
Gfx gShadowTextureSetupList[] = {
    gsDPSetFillColor(0xFFFFFFFF),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_FILL | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_NOOP2),
    gsSPClearGeometryMode(G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 65, 65),
    gsDPFillRectangle(0, 0, 63, 63),
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 1, 1, 63, 63),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_NOOP2),
    gsSPEndDisplayList(),
};
/* Six frustum planes, then the two X halves and the two Y halves.
 * Each intersection function pairs with the test at the same index. */
ShadowIntersection gShadowClipIntersections[] = {
    (ShadowIntersection)shadow_intersect_min_y,
    (ShadowIntersection)shadow_intersect_max_x,
    (ShadowIntersection)shadow_intersect_max_y,
    (ShadowIntersection)shadow_intersect_min_x,
    (ShadowIntersection)shadow_intersect_far,
    (ShadowIntersection)shadow_intersect_near,
    (ShadowIntersection)shadow_intersect_zero_x,
    (ShadowIntersection)shadow_intersect_zero_x,
    (ShadowIntersection)shadow_intersect_zero_y,
    (ShadowIntersection)shadow_intersect_zero_y,
};
ShadowPlaneTest gShadowClipTests[] = {
    shadow_inside_min_y,
    shadow_inside_max_x,
    shadow_inside_max_y,
    shadow_inside_min_x,
    shadow_inside_far,
    shadow_inside_near,
    shadow_is_nonpositive_x,
    shadow_is_positive_x,
    shadow_is_positive_y,
    shadow_is_nonpositive_y,
};

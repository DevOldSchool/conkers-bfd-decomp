#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/view_projection.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 */

void guOrtho(void *, f32, f32, f32, f32, f32, f32, f32);


void views_set_clip_planes(s32 arg0) {
    gNearPlane = (f32)gFogNearPlane;
    gFarPlane = (f32)gFogFarPlane;
    gVisibilityFarClipLimit = 100.0f - gFarPlane;
    guOrtho(&gViewOrthoMatrix, -gViews->halfWidth, gViews->halfWidth,
                  -gViews->halfHeight, gViews->halfHeight, 1.0f, 10000.0f, 1.0f);
}
f32 cosf(f32);
f32 sinf(f32);
void view_build_projection(s32, void *, f32, f32, f32, f32, f32);

void view_set_field_of_view(s32 view, f32 offsetX, f32 offsetY, f32 scale, f32 nearOverride) {
    f32 nearPlane;
    f32 farPlane;
    u16 *normalization;

    gViews[view].fovX =
        gViews[view].baseFovX + offsetX + gCutsceneFovOffset;
    gViews[view].fovY =
        gViews[view].baseFovY + offsetY + gCutsceneFovOffset;
    {
        f32 angle;
        f32 cosine;
        f32 projection;

        angle = gViews[view].fovX * 0.008726646f;
        cosine = cosf(angle);
        projection = (cosine * gViews[view].halfWidth) / sinf(angle);
        gViews[view].zoomedSpriteScaleX = gViews[view].spriteScaleX * projection *
                                                gViews[view].tangentPerPixelX * scale;
        angle = gViews[view].fovY * 0.008726646f;
        cosine = cosf(angle);
        projection = (cosine * gViews[view].halfHeight) / sinf(angle);
        gViews[view].zoomedSpriteScaleY = gViews[view].spriteScaleY * projection *
                                                gViews[view].tangentPerPixelY * scale;
    }
    if (gCutsceneNearPlane != 0.0f) {
        nearPlane = gCutsceneNearPlane;
    } else if (nearOverride != 0.0f) {
        nearPlane = nearOverride;
    } else {
        nearPlane = gNearPlane;
    }
    if (gCutsceneFarPlane != 0.0f) {
        farPlane = gCutsceneFarPlane;
    } else {
        farPlane = gFarPlane;
    }
    normalization = &gViews[view].normalization;
    view_build_projection(view, normalization,
                  gViews[view].fovY,
                  gViews[view].fovX,
                  nearPlane, farPlane, scale);
}
void view_set_field_of_view(s32, f32, f32, f32, f32);

void view_set_field_of_view_twice(s32 view, f32 offsetX, f32 offsetY, f32 scale) {
    f32 *pending;

    view_set_field_of_view(view, offsetX, offsetY, scale, 0.0f);
    pending = ((f32 (*)[3])gViewPendingFieldOfView)[view];
    pending[0] = scale;
    pending[1] = offsetX;
    pending[2] = offsetY;
    gViewFieldOfViewPending = 1;
}
void views_apply_field_of_view(void) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if (gViewPendingFieldOfView[i * 3] != -1.0f) {
            view_set_field_of_view(i, gViewPendingFieldOfView[i * 3 + 1], gViewPendingFieldOfView[i * 3 + 2], gViewPendingFieldOfView[i * 3], 0.0f);
            gViewPendingFieldOfView[i * 3] = -1.0f;
        }
    }
    gViewFieldOfViewPending = 0;
}
void view_build_projection(s32, void *, f32, f32, f32, f32, f32);

void view_set_clip_planes(s32 view, f32 near, f32 far) {
    f32 *pending;

    if (near == 0.0f) {
        near = gNearPlane;
    }
    if (far == 0.0f) {
        far = gFarPlane;
    }
    view_build_projection(view, &gViews[view].normalization, gViews[view].fovY,
        gViews[view].fovX, near, far, gViews[view].projectionScale);
    pending = ((f32 (*)[2])gViewPendingClipPlanes)[view];
    pending[0] = near;
    pending[1] = far;
    gViewClipPlanesPending = 1;
}
void views_apply_clip_planes(void) {
    f32 *entry;
    s32 index;

    for (index = 0; index <= gViewLastIndex; index++) {
        entry = &gViewPendingClipPlanes[index * 2];
        if (entry[0] != -1.0f) {
            view_build_projection(index, &gViews[index].normalization,
                          gViews[index].fovY,
                          gViews[index].fovX,
                          entry[0], entry[1], gViews[index].projectionScale);
            entry[0] = -1.0f;
        }
    }
    gViewClipPlanesPending = 0;
}
void matrix_to_fixed(void *, s32);
void guPerspectiveF(void *, void *, f32, f32, f32, f32, f32);

void view_build_projection(s32 view, void *perspNorm, f32 fovY, f32 fovX, f32 near, f32 far, f32 scale) {
    guPerspectiveF(gViews[view].matrix, perspNorm, fovY, fovX, near, far, scale);
    matrix_to_fixed(gViews[view].matrix,
                  (s32)&gViews[view].matrices[gFrameBufferIndex]);
}

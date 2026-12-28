#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_138520.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 */

void guOrtho(void *, f32, f32, f32, f32, f32, f32, f32);


void views_set_clip_planes(s32 arg0) {
    gNearPlane = (f32)D_800DD2F2;
    gFarPlane = (f32)D_800DD2F4;
    D_800D3670 = 100.0f - gFarPlane;
    guOrtho(&D_800D9B28, -gViews->field0C, gViews->field0C,
                  -gViews->field10, gViews->field10, 1.0f, 10000.0f, 1.0f);
}
f32 cosf(f32);
f32 sinf(f32);
void view_build_projection(s32, void *, f32, f32, f32, f32, f32);

void view_set_field_of_view(s32 arg0, f32 arg1, f32 arg2, f32 scale, f32 arg4) {
    f32 field_of_view;
    f32 depth;
    u16 *normalization;

    gViews[arg0].value_x =
        gViews[arg0].scale_x + arg1 + gCutsceneFovOffset;
    gViews[arg0].value_y =
        gViews[arg0].scale_y + arg2 + gCutsceneFovOffset;
    {
        f32 angle;
        f32 cosine;
        f32 projection;

        angle = gViews[arg0].value_x * 0.008726646f;
        cosine = cosf(angle);
        projection = (cosine * gViews[arg0].field0C) / sinf(angle);
        gViews[arg0].zoomedSpriteScaleX = gViews[arg0].spriteScaleX * projection *
                                                gViews[arg0].tangentPerPixelX * scale;
        angle = gViews[arg0].value_y * 0.008726646f;
        cosine = cosf(angle);
        projection = (cosine * gViews[arg0].field10) / sinf(angle);
        gViews[arg0].zoomedSpriteScaleY = gViews[arg0].spriteScaleY * projection *
                                                gViews[arg0].tangentPerPixelY * scale;
    }
    if (gCutsceneNearPlane != 0.0f) {
        field_of_view = gCutsceneNearPlane;
    } else if (arg4 != 0.0f) {
        field_of_view = arg4;
    } else {
        field_of_view = gNearPlane;
    }
    if (gCutsceneFarPlane != 0.0f) {
        depth = gCutsceneFarPlane;
    } else {
        depth = gFarPlane;
    }
    normalization = &gViews[arg0].normalization;
    view_build_projection(arg0, normalization,
                  gViews[arg0].value_y,
                  gViews[arg0].value_x,
                  field_of_view, depth, scale);
}
void view_set_field_of_view(s32, f32, f32, f32, f32);

void view_set_field_of_view_twice(s32 arg0, f32 arg1, f32 arg2, f32 scale) {
    f32 *temp_v0;

    view_set_field_of_view(arg0, arg1, arg2, scale, 0.0f);
    temp_v0 = ((f32 (*)[3])gViewPendingFieldOfView)[arg0];
    temp_v0[0] = scale;
    temp_v0[1] = arg1;
    temp_v0[2] = arg2;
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

void view_set_clip_planes(s32 arg0, f32 near, f32 far) {
    f32 *temp_v0;

    if (near == 0.0f) {
        near = gNearPlane;
    }
    if (far == 0.0f) {
        far = gFarPlane;
    }
    view_build_projection(arg0, &gViews[arg0].normalization, gViews[arg0].value_y,
        gViews[arg0].value_x, near, far, gViews[arg0].field84);
    temp_v0 = ((f32 (*)[2])gViewPendingClipPlanes)[arg0];
    temp_v0[0] = near;
    temp_v0[1] = far;
    gViewClipPlanesPending = 1;
}
void views_apply_clip_planes(void) {
    f32 *entry;
    s32 index;

    for (index = 0; index <= gViewLastIndex; index++) {
        entry = &gViewPendingClipPlanes[index * 2];
        if (entry[0] != -1.0f) {
            view_build_projection(index, &gViews[index].normalization,
                          gViews[index].value_y,
                          gViews[index].value_x,
                          entry[0], entry[1], gViews[index].field84);
            entry[0] = -1.0f;
        }
    }
    gViewClipPlanesPending = 0;
}
void matrix_to_fixed(void *, s32);
void guPerspectiveF(void *, void *, f32, f32, f32, f32, f32);

void view_build_projection(s32 arg0, void *perspNorm, f32 fovy, f32 aspect, f32 near, f32 far, f32 scale) {
    guPerspectiveF(gViews[arg0].matrix, perspNorm, fovy, aspect, near, far, scale);
    matrix_to_fixed(gViews[arg0].matrix,
                  (s32)&gViews[arg0].matrices[gFrameBufferIndex]);
}

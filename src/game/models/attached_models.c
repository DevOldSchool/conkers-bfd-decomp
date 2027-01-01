#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/models/attached_models.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

void animation_start(Actor *, AnimationRoute *, AnimationPlayback *, s32, s32, s32, s32,
                   f32, f32, f32, f32, s32);

void *memory_alloc(s32, s32, s32, s32);
void memory_free(s32);
void animation_read_frame_data(void *, void *, s32);
void animation_build_matrices(void *, void *, void *, s32, s32, s16 *, s32, s32);
void matrix_array_to_fixed(void *, u16);
void animation_advance(s32, f32, void *, s32);

typedef struct {
    f32 (*matrices)[4][4];
    u8 pad4[4];
    s16 value;
    u8 padA[2];
    void *allocation;
} AttachedModelMatrixLocals;

void attached_model_build_matrices(AttachedModel *model) {
    AttachedModelMatrixLocals locals;
    void *temp_v0;

    locals.allocation = 0;
    if (model->parentMatrix[gFrameBufferIndex] != 0) {
        temp_v0 = memory_alloc(0x320, 1, 2, 2);
        locals.allocation = temp_v0;
        animation_read_frame_data(model, 0, (s32)temp_v0);
        locals.value = 0x1000;
        temp_v0 = model->parentMatrix[gFrameBufferIndex];
        locals.matrices = model->matrices[gFrameBufferIndex];
        animation_build_matrices(&locals.matrices, temp_v0, model,
                       model->joints,
                       model->jointCount, &locals.value, 0, 0);
        matrix_array_to_fixed(model->matrices[gFrameBufferIndex],
                      model->jointCount);
        model->matricesReady = 1;
    }
    animation_advance((s32)model, gFrameTimeStep, 0, 0);
    if (locals.allocation != 0) {
        memory_free((s32)locals.allocation);
    }
}

void attached_model_start_animation(AttachedModel *model, s32 forceRestart, s32 animationId, f32 animationSpeed,
                                    f32 blendDuration, s32 stopAtEnd) {
    animation_start(0, 0, &model->animation, 0, forceRestart, animationId, model->animationSet, animationSpeed,
                    blendDuration, 0.0f, 0.0f, stopAtEnd);
}
void bzero(void *, s32);
s32 shared_model_acquire(s32, void *, void *, void **, void *, s32, s32);

s32 attached_model_create(s32 modelId, s32 animationSet, void *displayListsOut, void *partCountOut,
                          void **verticesOut, void *arg5, AttachedModel **modelOut) {
    s32 count;
    void *ptr;

    if ((*modelOut = memory_alloc(0x3F8, 1, 2, 2)) == NULL) {
        return 1;
    }
    bzero(*modelOut, 0x40);
    (*modelOut)->animation.previousFrameStride = 1;
    (*modelOut)->animation.frameStride = 1;
    shared_model_acquire(modelId, displayListsOut, partCountOut, verticesOut, arg5, (s32)&(*modelOut)->joints,
                         (s32)&count);
    (*modelOut)->jointCount = count;
    (*modelOut)->animationSet = animationSet;
    (*modelOut)->matricesReady = 0;
    (*modelOut)->matrices[0] = memory_alloc(count << 6, 1, 2, 2);
    (*modelOut)->matrices[1] = memory_alloc(count << 6, 1, 2, 2);
    ptr = (*modelOut)->matrices[0];
    if (ptr == NULL || (*modelOut)->matrices[1] == NULL) {
        if (ptr == NULL) {
            memory_free((s32)ptr);
        }
        ptr = (*modelOut)->matrices[1];
        if (ptr == NULL) {
            memory_free((s32)ptr);
        }
        memory_free((s32)*modelOut);
        return 1;
    }
    attached_model_start_animation(*modelOut, 1, 0, 1.0f, 0.0f, 0);
    return 0;
}
extern void memory_set_tag();

void attached_model_release(AttachedModel *model) {
    memory_set_tag(model->matrices[0], 4);
    memory_set_tag(model->matrices[1], 4);
    memory_free((s32)model);
}

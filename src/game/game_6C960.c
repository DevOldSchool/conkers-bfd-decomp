#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6C960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

void animation_start(Actor *, AnimationRoute *, struct197 *, s32, s32, s32, s32,
                   f32, f32, f32, f32, s32);

void *memory_alloc(s32, s32, s32, s32);
void memory_free(s32);
void func_1502D824(void *, void *, s32);
void animation_build_matrices(void *, void *, void *, s32, s32, s16 *, s32, s32);
void matrix_array_to_fixed(void *, u16);
void func_1507BDB0(s32, f32, void *, s32);

typedef struct {
    f32 (*matrices)[4][4];
    u8 pad4[4];
    s16 value;
    u8 padA[2];
    void *allocation;
} Game6C960F4B0Locals;

void func_1503F4B0(AttachedModel *model) {
    Game6C960F4B0Locals locals;
    void *temp_v0;

    locals.allocation = 0;
    if (model->parentMatrix[gFrameBufferIndex] != 0) {
        temp_v0 = memory_alloc(0x320, 1, 2, 2);
        locals.allocation = temp_v0;
        func_1502D824(model, 0, (s32)temp_v0);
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
    func_1507BDB0((s32)model, gFrameTimeStep, 0, 0);
    if (locals.allocation != 0) {
        memory_free((s32)locals.allocation);
    }
}

void func_1503F5B8(AttachedModel *arg0, s32 arg1, s32 arg2, f32 animationSpeed,
                   f32 arg4, s32 arg5) {
    animation_start(0, 0, &arg0->animation, 0, arg1, arg2, arg0->animationSet, animationSpeed,
                  arg4, 0.0f, 0.0f, arg5);
}
void bzero(void *, s32);
s32 func_1502FE10(s32, void *, void *, void **, void *, s32, s32);

s32 func_1503F62C(s32 arg0, s32 animationSet, void *arg2, void *arg3,
                   void **arg4, void *arg5, AttachedModel **arg6) {
    s32 count;
    void *ptr;

    if ((*arg6 = memory_alloc(0x3F8, 1, 2, 2)) == NULL) {
        return 1;
    }
    bzero(*arg6, 0x40);
    (*arg6)->animation.previousFrameStride = 1;
    (*arg6)->animation.frameStride = 1;
    func_1502FE10(arg0, arg2, arg3, arg4, arg5, (s32)&(*arg6)->joints, (s32)&count);
    (*arg6)->jointCount = count;
    (*arg6)->animationSet = animationSet;
    (*arg6)->matricesReady = 0;
    (*arg6)->matrices[0] = memory_alloc(count << 6, 1, 2, 2);
    (*arg6)->matrices[1] = memory_alloc(count << 6, 1, 2, 2);
    ptr = (*arg6)->matrices[0];
    if (ptr == NULL || (*arg6)->matrices[1] == NULL) {
        if (ptr == NULL) {
            memory_free((s32)ptr);
        }
        ptr = (*arg6)->matrices[1];
        if (ptr == NULL) {
            memory_free((s32)ptr);
        }
        memory_free((s32)*arg6);
        return 1;
    }
    func_1503F5B8(*arg6, 1, 0, 1.0f, 0.0f, 0);
    return 0;
}
extern void memory_set_tag();

void func_1503F7B8(AttachedModel *arg0) {
    memory_set_tag(arg0->matrices[0], 4);
    memory_set_tag(arg0->matrices[1], 4);
    memory_free((s32)arg0);
}

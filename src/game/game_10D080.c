#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_10D080.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

s32 func_150DF8C0(s32);
s32 flat_asset_load(s32, s32 *, s32, s32);

/* placed_object_update_harbour_yaw approaches the first rate below 11 degrees and the negative
 * of the second rate above 55 degrees. Loading and negating the second word in code identifies
 * the pair as one constant object.
 * Extent: docs/evidence/data-layout/game_rodata_extern_float_literals.md
 */
const f32 D_800A0FA0[2] = { 0.55f, 0.55f };

typedef struct { u32 w0; u32 w1; } Game10D080Command;
void *level_w2_harbour_draw(Game10D080Command *arg0) {
    s32 i;
    s32 segment;
    s32 workspace[2];
    s32 source;
    s32 result;

    for (i = 0, segment = 2; i != 3; i++, segment++) {
        if (func_150DF8C0(i) != 0) {
            result = gLevelTextureFrame;
            source = D_80090324[result + 9];
        } else {
            source = D_80090324[8];
        }
        result = flat_asset_load(source, workspace, 3, 0);
        { Game10D080Command *command = arg0++; command->w0 = ((segment * 4) & 0xFFFF) | 0xDB060000; command->w1 = result; }
    }
    return arg0;
}

void placed_object_update_harbour_yaw(PlacedObject *object) {
    f32 angleOrLimit;
    f32 turn;

    turn = object->spinY * (f32)gFrameTicks;
    object->angleY += turn;
    angleOrLimit = object->angleY;
    if (angleOrLimit < 11.0f) {
        turn = D_800A0FA0[0];
        object->unk_7C.f = turn;
    } else if (object->angleY > 55.0f) {
        angleOrLimit = D_800A0FA0[1];
        turn = -angleOrLimit;
        object->unk_7C.f = turn;
    } else {
        turn = object->unk_7C.f;
    }
    if (object->spinY < turn) {
        object->spinY = (object->spinY + 0.05f);
        if (turn < object->spinY) {
            object->spinY = turn;
        }
    } else if (turn < object->spinY) {
        object->spinY = (object->spinY - 0.05f);
        if (object->spinY < turn) {
            object->spinY = turn;
        }
    }
}

void func_150DFDA4(Actor *arg0) {
    f32 (*temp_v0)[4];

    temp_v0 = arg0->jointMatrices[1];
    temp_v0[3][0] = arg0->x_position;
    temp_v0[3][1] = 2706.0f;
    temp_v0[3][2] = arg0->z_position;
}

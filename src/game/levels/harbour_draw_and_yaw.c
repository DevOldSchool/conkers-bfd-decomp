#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/harbour_draw_and_yaw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

s32 harbour_texture_zone_disabled(s32);
s32 flat_asset_load(s32, s32 *, s32, s32);

/* placed_object_update_harbour_yaw approaches the first rate below 11 degrees and the negative
 * of the second rate above 55 degrees. Loading and negating the second word in code identifies
 * the pair as one constant object.
 * Extent: docs/evidence/data-layout/game_rodata_extern_float_literals.md
 */
const f32 gHarbourYawSpeedLimits[2] = { 0.55f, 0.55f };

typedef struct { u32 w0; u32 w1; } HarbourSegmentCommand;
void *level_w2_harbour_draw(HarbourSegmentCommand *gdl) {
    s32 i;
    s32 segment;
    s32 workspace[2];
    s32 source;
    s32 result;

    for (i = 0, segment = 2; i != 3; i++, segment++) {
        if (harbour_texture_zone_disabled(i) != 0) {
            result = gLevelTextureFrame;
            source = gLevelSegmentTextureIds[result + 9];
        } else {
            source = gLevelSegmentTextureIds[8];
        }
        result = flat_asset_load(source, workspace, 3, 0);
        { HarbourSegmentCommand *command = gdl++; command->w0 = ((segment * 4) & 0xFFFF) | 0xDB060000; command->w1 = result; }
    }
    return gdl;
}

void placed_object_update_harbour_yaw(PlacedObject *object) {
    f32 angleOrLimit;
    f32 turn;

    turn = object->spinY * (f32)gFrameTicks;
    object->angleY += turn;
    angleOrLimit = object->angleY;
    if (angleOrLimit < 11.0f) {
        turn = gHarbourYawSpeedLimits[0];
        object->unk_7C.f = turn;
    } else if (object->angleY > 55.0f) {
        angleOrLimit = gHarbourYawSpeedLimits[1];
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

void harbour_set_joint_1_position(Actor *actor) {
    f32 (*joint)[4];

    joint = actor->jointMatrices[1];
    joint[3][0] = actor->x_position;
    joint[3][1] = 2706.0f;
    joint[3][2] = actor->z_position;
}

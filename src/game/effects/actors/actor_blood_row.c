#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_blood_row.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void matrix_transform_offset(const f32 *, f32 *, s32);
f32 random_fraction(void);
void blood_create_along_direction(f32 *, f32 *, f32, u8, s32);

/* A joint and the two ends of a line in its space. */
typedef struct {
    /* 0x00 */ u8 joint;
    /* 0x04 */ f32 start[3];
    /* 0x10 */ f32 end[3];
} JointLine; /* size 0x1C */

/* Lines indexed by arg1 of actor_create_blood_from_row.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const JointLine sBloodJointLines[27] = {
    { 8, { 0.0f, 11.0f, -25.0f }, { 0.0f, 11.0f, -60.0f } },
    { 8, { 37.0f, 0.0f, 0.0f }, { 70.0f, 0.0f, 0.0f } },
    { 8, { -37.0f, 0.0f, 0.0f }, { -70.0f, 0.0f, 0.0f } },
    { 8, { 0.0f, 34.0f, 0.0f }, { 0.0f, 77.0f, 0.0f } },
    { 8, { 0.0f, 29.0f, 20.0f }, { 0.0f, 62.0f, 44.0f } },
    { 1, { -23.0f, 1.0f, -7.0f }, { -37.0f, 1.0f, -23.0f } },
    { 1, { 23.0f, 1.0f, -7.0f }, { 37.0f, 1.0f, -23.0f } },
    { 1, { 0.0f, -9.0f, 18.0f }, { 0.0f, -17.0f, 43.0f } },
    { 1, { 0.0f, 1.0f, 22.0f }, { 0.0f, 1.0f, 50.0f } },
    { 1, { 0.0f, 15.0f, 20.0f }, { 0.0f, 22.0f, 44.0f } },
    { 2, { 0.0f, 22.0f, 13.0f }, { 0.0f, 36.0f, 34.0f } },
    { 1, { 19.0f, -7.0f, -2.0f }, { 39.0f, -7.0f, -23.0f } },
    { 1, { 10.0f, 13.0f, -4.0f }, { 2.0f, 23.0f, -20.0f } },
    { 1, { 4.0f, 21.0f, -6.0f }, { 12.0f, 27.0f, -30.0f } },
    { 2, { -5.0f, 26.0f, -4.0f }, { -13.0f, 37.0f, -30.0f } },
    { 17, { 0.0f, 0.0f, 0.0f }, { 23.0f, 17.0f, -2.0f } },
    { 22, { 0.0f, 0.0f, 0.0f }, { -7.0f, 19.0f, 13.0f } },
    { 18, { -16.0f, 9.0f, -4.0f }, { -16.0f, 47.0f, -4.0f } },
    { 23, { 26.0f, 0.0f, 0.0f }, { 55.0f, 0.0f, 0.0f } },
    { 27, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 40.0f } },
    { 27, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -42.0f } },
    { 31, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 40.0f } },
    { 31, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, -42.0f } },
    { 34, { 0.0f, -4.0f, -37.0f }, { 0.0f, -21.0f, -76.0f } },
    { 35, { 0.0f, 6.0f, -45.0f }, { 0.0f, -22.0f, -79.0f } },
    { 36, { 0.0f, 24.0f, -46.0f }, { 0.0f, 24.0f, -91.0f } },
    { 37, { 0.0f, 47.0f, -46.0f }, { 0.0f, 47.0f, -73.0f } },
};

void actor_create_blood_from_row(Actor *actor, u8 row, u8 eventKey, s32 group) {
    f32 start[3];
    f32 end[3];
    s32 jointMatrix;
    f32 (*jointMatrices)[4][4];
    const JointLine *line;

    if (actor != 0) {
        jointMatrices = actor->jointMatrices;
        if ((jointMatrices != NULL) && ((actor->hiddenViews & 0xF) != 0xF)) {
            line = &sBloodJointLines[row];
            jointMatrix = (s32)jointMatrices[line->joint];
            matrix_transform_offset((f32 *)line->start, start, jointMatrix);
            matrix_transform_offset((f32 *)line->end, end, jointMatrix);
            blood_create_along_direction(start, end,
                          ((random_fraction() * 170.0f) + 71.0f) * 0.01f,
                          eventKey, group);
        }
    }
}

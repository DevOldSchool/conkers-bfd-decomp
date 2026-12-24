#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_108AE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

s32 func_150DB630(BeamEffect *arg0) {
    f32 value;
    Game108320Payload *source;

    source = (Game108320Payload *)(arg0 + 1);
    if (*((Game108320Payload *)(arg0 + 1))->alpha > 255.0f) {
        arg0->alpha = 0xFF;
    } else {
        value = *source->alpha;
        if (value < 0.0f) {
            arg0->alpha = 0;
        } else {
            arg0->alpha = (u32)value;
        }
    }
    return 1;
}

typedef struct Game108AE0Vertex {
    s16 x, y, z, flag;
    u8 attributes[8];
} Game108AE0Vertex;

typedef struct Game108AE0Owner {
    u8 pad0[0xC0];
    Game108AE0Vertex template[4];
    u8 *buffers[4];
    Game108320Payload values;
} Game108AE0Owner;

void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);

void *func_150DB714(Game108AE0Owner *owner, s16 bufferIndex) {
    void *vertices;
    void *result;
    f32 cosine;
    s32 angle;
    f32 sine;
    f32 offsetX;
    f32 offsetZ;
    Game108320Payload *values;
    u8 fresh;

    func_151D5D60(owner->buffers, bufferIndex, 0x40, &vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(owner->buffers[bufferIndex], owner->template, 0x40U);
            func_10022EC0(owner->buffers[bufferIndex] + 0x40, owner->template, 0x40U);
        }
    } else {
        return 0;
    }
    angle = (s32)(*(owner->values.yaw) * 0.7111111f);
    values = &owner->values;
    sine = func_151423D8((u8)angle);
    cosine = func_151423D8((u8)(angle - 0x40));
    offsetX = *values->halfWidth * sine;
    offsetZ = -*values->halfWidth * cosine;
    ((Game108AE0Vertex *)vertices)[0].x = (s32)(values->position->x + offsetX);
    ((Game108AE0Vertex *)vertices)[0].y = (s32)(values->position->y + *values->halfHeight);
    ((Game108AE0Vertex *)vertices)[0].z = (s32)(values->position->z + offsetZ);
    ((Game108AE0Vertex *)vertices)[0].flag = 0;
    ((Game108AE0Vertex *)vertices)[1].x = (s32)(values->position->x + offsetX);
    ((Game108AE0Vertex *)vertices)[1].y = (s32)(values->position->y - *values->halfHeight);
    ((Game108AE0Vertex *)vertices)[1].z = (s32)(values->position->z + offsetZ);
    ((Game108AE0Vertex *)vertices)[1].flag = 0;
    ((Game108AE0Vertex *)vertices)[2].x = (s32)(values->position->x - offsetX);
    ((Game108AE0Vertex *)vertices)[2].y = (s32)(values->position->y - *values->halfHeight);
    ((Game108AE0Vertex *)vertices)[2].z = (s32)(values->position->z - offsetZ);
    ((Game108AE0Vertex *)vertices)[2].flag = 0;
    ((Game108AE0Vertex *)vertices)[3].x = (s32)(values->position->x - offsetX);
    ((Game108AE0Vertex *)vertices)[3].y = (s32)(values->position->y + *values->halfHeight);
    ((Game108AE0Vertex *)vertices)[3].z = (s32)(values->position->z - offsetZ);
    ((Game108AE0Vertex *)vertices)[3].flag = 0;
    return result;
}

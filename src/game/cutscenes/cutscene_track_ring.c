#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_track_ring.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

s32 cutscene_track_ring_update_alpha(BeamEffect *beam) {
    f32 alpha;
    TrackRingValues *source;

    source = (TrackRingValues *)(beam + 1);
    if (*((TrackRingValues *)(beam + 1))->alpha > 255.0f) {
        beam->alpha = 0xFF;
    } else {
        alpha = *source->alpha;
        if (alpha < 0.0f) {
            beam->alpha = 0;
        } else {
            beam->alpha = (u32)alpha;
        }
    }
    return 1;
}

typedef struct TrackRingVertex {
    s16 x, y, z, flag;
    u8 attributes[8];
} TrackRingVertex;

typedef struct TrackRingGeometry {
    u8 unk_0[0xC0];
    TrackRingVertex templateVertices[4];
    u8 *buffers[4];
    TrackRingValues values;
} TrackRingGeometry;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *cutscene_track_ring_vertices(TrackRingGeometry *owner, s16 bufferIndex) {
    void *vertices;
    void *result;
    f32 axisZ;
    s32 angle;
    f32 axisX;
    f32 offsetX;
    f32 offsetZ;
    TrackRingValues *values;
    u8 fresh;

    double_buffer_get(owner->buffers, bufferIndex, 0x40, &vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(owner->buffers[bufferIndex], owner->templateVertices, 0x40U);
            memcpy(owner->buffers[bufferIndex] + 0x40, owner->templateVertices, 0x40U);
        }
    } else {
        return 0;
    }
    angle = (s32)(*(owner->values.yaw) * 0.7111111f);
    values = &owner->values;
    axisX = effect_cos_byte((u8)angle);
    axisZ = effect_cos_byte((u8)(angle - 0x40));
    offsetX = *values->halfWidth * axisX;
    offsetZ = -*values->halfWidth * axisZ;
    ((TrackRingVertex *)vertices)[0].x = (s32)(values->position->x + offsetX);
    ((TrackRingVertex *)vertices)[0].y = (s32)(values->position->y + *values->halfHeight);
    ((TrackRingVertex *)vertices)[0].z = (s32)(values->position->z + offsetZ);
    ((TrackRingVertex *)vertices)[0].flag = 0;
    ((TrackRingVertex *)vertices)[1].x = (s32)(values->position->x + offsetX);
    ((TrackRingVertex *)vertices)[1].y = (s32)(values->position->y - *values->halfHeight);
    ((TrackRingVertex *)vertices)[1].z = (s32)(values->position->z + offsetZ);
    ((TrackRingVertex *)vertices)[1].flag = 0;
    ((TrackRingVertex *)vertices)[2].x = (s32)(values->position->x - offsetX);
    ((TrackRingVertex *)vertices)[2].y = (s32)(values->position->y - *values->halfHeight);
    ((TrackRingVertex *)vertices)[2].z = (s32)(values->position->z - offsetZ);
    ((TrackRingVertex *)vertices)[2].flag = 0;
    ((TrackRingVertex *)vertices)[3].x = (s32)(values->position->x - offsetX);
    ((TrackRingVertex *)vertices)[3].y = (s32)(values->position->y + *values->halfHeight);
    ((TrackRingVertex *)vertices)[3].z = (s32)(values->position->z - offsetZ);
    ((TrackRingVertex *)vertices)[3].flag = 0;
    return result;
}

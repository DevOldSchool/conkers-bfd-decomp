#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/trails/ribbon_trail_wave.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct {
    f32 x, y, z, distance;
    u8 unk_10[4];
    f32 wave;
    u8 unk_18[0x10];
} RibbonWavePoint;

typedef struct {
    u8 unk_0[0x20];
    f32 limit, phase;
} RibbonWaveConfig;

typedef struct {
    u8 unk_0[0x25];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x65];
    RibbonWavePoint *points;
    RibbonWaveConfig *config;
} RibbonWaveRing;

f32 sinf(f32);

s32 ribbon_trail_trim_and_wave(RibbonWaveRing *trail) {
    RibbonWaveConfig *config;
    RibbonWavePoint *points;
    s32 count;

    count = trail->count;
    config = trail->config;
    points = trail->points;
    if (count >= 2) {
        f32 total;
        f32 limit;
        s32 index;
        s32 current;
        RibbonWavePoint *point;

        total = 0.0f;
        index = trail->head - 1;
        if (index < 0) index = trail->capacity - 1;
        if (index != trail->tail) {
            limit = config->limit;
            do {
                current = index;
                index--;
                if (index < 0) index = trail->capacity - 1;
                point = &points[current];
                total += point->distance;
                if (limit < total) {
                    if (point->distance != 0) {
                        RibbonWavePoint *previous;
                        f32 ratio;
                        f32 px, py, pz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / point->distance;
                        previous = &points[index];
                        px = previous->x; py = previous->y; pz = previous->z;
                        dx = px - point->x; dy = py - point->y; dz = pz - point->z;
                        previous->x = px - dx * ratio;
                        previous->y = py - dy * ratio;
                        previous->z = pz - dz * ratio;
                        point->distance *= 1.0f - ratio;
                    }
                    if (index != trail->tail) {
                        do {
                            trail->tail++;
                            if (trail->tail == trail->capacity) {
                                trail->tail = 0;
                            }
                            trail->count--;
                        } while (index != trail->tail);
                    }
                    limit = config->limit;
                    total = limit;
                }
            } while (index != trail->tail);
            count = trail->count;
        }
    }
    if (count >= 2) {
        f32 amplitude;
        f32 phase;
        s32 index;

        amplitude = 0.0f;
        index = trail->head;
        phase = config->phase;
        do {
            RibbonWavePoint *point;
            f32 result;
            f32 distance;

            index--;
            if (index < 0) index = trail->capacity - 1;
            point = &points[index];
            result = sinf(phase);
            point->wave = result * amplitude;
            distance = point->distance;
            amplitude += distance * 0.037499998f;
            phase += distance * 0.0122f;
        } while (index != trail->tail);
    }
    config->phase += -0.70900005f * gFrameTimeStep;
    return 1;
}

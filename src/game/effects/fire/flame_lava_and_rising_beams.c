#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/flame_lava_and_rising_beams.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct ProgressBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} ProgressBeamVertex;

typedef struct ProgressBeam {
    u8 unk_0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    f32 range;
    u8 unk_50[0x70];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} ProgressBeam;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *beam_build_vertices_to_progress(ProgressBeam *beam, s16 view) {
    ProgressBeamVertex *vertices;
    void *result;
    Vec3f *eye;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    f32 distance;
    f32 limit;
    u8 fresh;

    double_buffer_get(beam->buffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(beam->buffers[view], beam->vertexTemplate, 0x40);
            memcpy(beam->buffers[view] + 0x40, beam->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    dx = beam->end.x - beam->start.x;
    dy = beam->end.y - beam->start.y;
    dz = beam->end.z - beam->start.z;
    tip.x = beam->start.x + dx * beam->progress;
    tip.y = beam->start.y + dy * beam->progress;
    tip.z = beam->start.z + dz * beam->progress;
    eye = &gCameras[view].position;
    dx = tip.x - beam->start.x;
    dy = tip.y - beam->start.y;
    dz = tip.z - beam->start.z;
    distance = dx * dx + dy * dy + dz * dz;
    limit = beam->range * beam->range;
    if (distance < limit) {
        f32 factor;

        factor = 1.0f - sqrtf(distance) / beam->range;
        dx += dx * factor;
        dy += dy * factor;
        dz += dz * factor;
    }
    vx = beam->start.x - eye->x;
    vy = beam->start.y - eye->y;
    vz = beam->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 scale;

        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = beam->start.x + nx;
    vertices->y = beam->start.y + ny;
    vertices->z = beam->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = beam->start.x - nx;
    vertices->y = beam->start.y - ny;
    vertices->z = beam->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 scale;

        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}
typedef struct {
    Vec3f position;
    f32 maxWidth;
    f32 maxHeight;
    f32 minWidth;
    f32 minHeight;
    f32 peakHeight;
    s16 maxFrameSpeed;
    s16 minFrameSpeed;
    s16 timer;
    u8 color[4];
    s16 flags;
    u8 alpha;
    u8 intensity;
    u8 updateCallback;
    u8 expiredCallback;
    s32 extraSize;
    u8 finalUpdate;
    u8 unk_35[3];
    f32 accelerationY;
    f32 ceilingY;
    f32 shrinkRate;
    f32 growthRate;
} CircleFlameParams;

void *flame_create(f32 *, u8, u8, u8, u8, s32);
f32 random_fraction(void);

void flames_create_in_circle(f32 x, f32 y, f32 z, f32 radiusLimit, s16 count,
                   f32 xScaleBase, f32 xScaleRange, f32 yScaleBase, f32 yScaleRange,
                   s16 lifeBase, s16 lifeRange, u8 expiredCallback) {
    CircleFlameParams particle;
    f32 radius;
    f32 xScale;
    f32 sine;
    f32 cosine;
    f32 yScale;
    u8 angle;

    if (count > 0) {
        particle.maxFrameSpeed = 0x6231; particle.minFrameSpeed = 0x1A4D;
        particle.color[0] = 0;
        particle.color[1] = 0;
        particle.color[2] = 0;
        particle.color[3] = 0xFF;
        particle.flags = 1;
        particle.alpha = 0xFF;
        particle.intensity = 0xFF;
        particle.extraSize = 0;
        particle.updateCallback = 0;
        particle.expiredCallback = expiredCallback;
        particle.finalUpdate = 0xF;
        particle.position.y = y;
        particle.accelerationY = 0.0f;
        particle.shrinkRate = 0.045f;
        particle.growthRate = 0.7f;
        do {
            angle = random_u32() & 0xFF;
            sine = effect_cos_byte(angle - 0x40);
            cosine = effect_cos_byte(angle);
            radius = random_fraction() * radiusLimit;
            xScale = random_fraction() * xScaleRange + xScaleBase;
            yScale = random_fraction();
            particle.position.x = radius * sine + x;
            particle.position.z = radius * cosine + z;
            particle.maxWidth = 22.6f * xScale;
            particle.minWidth = 13.786f * xScale;
            yScale = yScale * yScaleRange + yScaleBase;
            particle.maxHeight = 57.969f * yScale;
            particle.minHeight = 42.714f * yScale;
            particle.peakHeight = 118.763f * yScale;
            particle.timer = random_u32() % (u32)(lifeRange + 1) + lifeBase;
            flame_create(&particle.position.x, 0xA, 0, 0, 0xFF, 1);
            count -= 1;
        } while (count != 0);
    }
}

void flame_create_short_lived(Vec3f *position, s32 eventKey, s32 group) {
    CircleFlameParams particle;
    f32 xScale;
    f32 yScale;
    f32 random_y;

    particle.maxFrameSpeed = 0x6231; particle.minFrameSpeed = 0x1A4D;
    particle.position = *position;
    particle.color[0] = 0;
    particle.color[1] = 0;
    particle.color[2] = 0;
    particle.color[3] = 0xFF;
    particle.intensity = 0xFF;
    particle.updateCallback = 0;
    particle.expiredCallback = 1;
    particle.extraSize = 0;
    particle.flags = 1;
    particle.finalUpdate = 0x1C;
    particle.ceilingY = 0.0f;
    particle.shrinkRate = 0.080000006f;
    particle.growthRate = 0.4f;
    xScale = (random_fraction() * 501.0f + 999.0f) * 0.001f;
    random_y = random_fraction();
    particle.maxWidth = 22.6f * xScale;
    particle.minWidth = 13.786f * xScale;
    yScale = (random_y * 1007.0f + 1505.0f) * 0.001f;
    particle.maxHeight = 57.969f * yScale;
    particle.minHeight = 42.714f * yScale;
    particle.peakHeight = 118.763f * yScale;
    particle.timer = random_u32() % 17U + 0x10;
    particle.accelerationY = (random_fraction() * 347.0f + 50.0f) * 0.001f;
    particle.alpha = random_u32() % 156U + 0x64;
    flame_create(&particle.position.x, 10, 0, 0, ((u8 *)&eventKey)[3], group);
}

typedef struct ShrinkingFlame {
    u8 unk_0[0x2C];
    f32 width, height, x, y;
    u8 unk_3C[0x10];
    f32 accelerationY, velocityY;
    u8 unk_54[0xFC];
    f32 shrinkRate;
} ShrinkingFlame;

s32 flame_shrink_with_acceleration(ShrinkingFlame *flame) {
    f32 *dt = &gFrameTimeStep;

    flame->width = flame->width - (flame->width * flame->shrinkRate);
    flame->height = flame->height - (flame->height * flame->shrinkRate);
    flame->y += (flame->velocityY * *dt) + (((0.5f * flame->accelerationY) * *dt) * *dt);
    flame->velocityY += flame->accelerationY * *dt;
    if ((flame->width < 10.0f) || (flame->height < 10.0f)) {
        return 0;
    }
    return 1;
}

void flames_create_around_point(Vec3f *center, u8 eventKey, s32 group) {
    f32 count;
    CircleFlameParams particle;
    f32 xScale;
    f32 yScale;

    count = (random_fraction() * 20.0f + 29.0f) * 0.0001f * 5541.7695f;
    if (count > 1.0f) {
        particle.maxFrameSpeed = 0x6231;
        particle.minFrameSpeed = 0x1A4D;
        particle.position.y = center->y;
        particle.ceilingY = 0.0f;
        particle.color[0] = 0;
        particle.color[1] = 0;
        particle.color[2] = 0;
        particle.color[3] = 0xFF;
        particle.intensity = 0xFF;
        particle.updateCallback = 0;
        particle.expiredCallback = 1;
        particle.extraSize = 0;
        particle.flags = 1;
        particle.finalUpdate = 0x1C;
        do {
            math_polar_to_xy((s16)(random_u32() & 0xFF), random_fraction() * 42.0f,
                          &particle.position.x, &particle.position.z);
            particle.position.x += center->x;
            particle.position.z += center->z;
            particle.shrinkRate = (random_fraction() * 16.0f + 29.0f) * 0.001f;
            particle.growthRate = (random_fraction() * 600.0f + 400.0f) * 0.001f;
            xScale = (random_fraction() * 1205.0f + 304.0f) * 0.001f;
            yScale = (random_fraction() * 1006.0f + 504.0f) * 0.001f;
            particle.maxWidth = 22.6f * xScale;
            particle.minWidth = 13.786f * xScale;
            particle.maxHeight = 57.969f * yScale;
            particle.minHeight = 42.714f * yScale;
            particle.peakHeight = 118.763f * yScale;
            particle.timer = random_u32() % 31U + 0x14;
            particle.accelerationY = random_fraction() * 497.0f * 0.001f;
            particle.alpha = random_u32() % 156U + 0x64;
            flame_create(&particle.position.x, 10, 0, 0, eventKey, group);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

typedef struct LavaTrailEmission {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, motionFlags, unk_3A[2];
    s32 callbacks[6];
    u8 intensity, alpha;
} LavaTrailEmission;

s32 collision_find_ground(f32 *, u16, f32, void *);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);
void motion_trail_emit(void *, u8);

void lava_impact_create_effects(Vec3f *origin, s32 ground, u8 eventKey, s32 group) {
    Vec3f position;

    position = *origin;
    {
        Vec3f probe;
        ColoredTrailEmission burst;
        LavaTrailEmission debris;
        BeamEffectParams packet;

        probe.x = origin->x;
        probe.y = origin->y + 200.0f;
        probe.z = origin->z;
        if (collision_find_ground(&probe.x, 0, origin->y - 200.0f, (void *)ground) != 0) {
            burst.countBase = 10;
            burst.countRange = 0;
            burst.widthBase = 9.900001f;
            burst.widthRange = 21.0f;
            burst.gravityBase = -3.0000002f;
            burst.gravityRange = 1.016f;
            burst.speedBase = 30.0f;
            burst.speedRange = 30.4f;
            burst.yawBase = 0;
            burst.yawRange = 0xFF;
            burst.pitchBase = -0x3F;
            burst.pitchRange = 0x2B;
            burst.capacityBase = 4;
            burst.capacityRange = 5;
            burst.lifeBase = 0x1E;
            burst.lifeRange = 0x1E;
            burst.trailFlags = 1;
            burst.motionFlags = 0xC;
            burst.primMode = 2;
            burst.envMode = 3;
            burst.secondColorBase[0] = 0xB4;
            burst.secondColorBase[1] = 0;
            burst.secondColorBase[2] = 0;
            burst.secondColorBase[3] = 0x9B;
            burst.secondColorRange[0] = 0x32;
            burst.secondColorRange[1] = 0x64;
            burst.secondColorRange[2] = 0;
            burst.secondColorRange[3] = 0x64;
            burst.colorBase[0] = 0xFF;
            burst.colorBase[1] = 0xFF;
            burst.colorBase[2] = 0xFF;
            burst.colorBase[3] = 0xFF;
            burst.colorRange[0] = 0;
            burst.colorRange[1] = 0;
            burst.colorRange[2] = 0;
            burst.colorRange[3] = 0;
            burst.intensityBase = 0xFF;
            burst.intensityRange = 0;
            burst.renderMode = 1;
            burst.combineMode = 0x24;
            burst.geometrySet = 0x200005;
            burst.geometryClear = 0x60600;
            burst.fadeOutStart = 0x14;
            burst.fadeOutRate = 0xC;
            burst.widthDecayStart = 1;
            burst.widthDecayPaused = 0;
            burst.widthDecayFactor = 1.0;
            burst.pointCallback = -1;
            burst.lengthCallback = 0;
            burst.unk_72 = -1;
            burst.unk_73 = -1;
            burst.position = position;
            colored_trail_emit(&burst, eventKey, group);
            debris.position = position;
            debris.widthBase = 3.99f;
            debris.widthRange = 8.11f;
            debris.gravityBase = 0.60200006f;
            debris.gravityRange = 0.407f;
            debris.speedBase = 10.139999f;
            debris.speedRange = 10.2699995f;
            debris.countBase = 8;
            debris.countRange = 8;
            debris.yawBase = 0;
            debris.yawRange = 0xFF;
            debris.pitchBase = -0x40;
            debris.pitchRange = 0x2C;
            debris.capacityBase = 5;
            debris.capacityRange = 4;
            debris.lifeBase = 0x42;
            debris.lifeRange = 0x1E;
            debris.texture = 0xA;
            debris.motionFlags = 0x21;
            debris.callbacks[0] = 1;
            debris.callbacks[1] = 0xC;
            debris.callbacks[2] = 0;
            debris.callbacks[3] = 0;
            debris.callbacks[4] = 0;
            debris.callbacks[5] = 0;
            debris.intensity = 0xFF;
            debris.alpha = random_u32() % 101U + 0x9B;
            motion_trail_emit(&debris, 0xFF);
            flames_create_around_point(&position, eventKey, group);
            {
                f32 height = position.y + 10.0f;
                packet.texture = 0x38;
                packet.modes = 1;
                packet.timer = 0x32;
                packet.frame = 0;
                packet.frameSpeed = 0x6666;
                packet.colorAlpha = 0xFF;
                packet.width = 1.0f;
                packet.height = 1.0f;
                packet.position.x = position.x;
                packet.position.y = height;
                packet.position.z = position.z;
                packet.unk_28.x = 0.0f;
                packet.unk_28.y = 0.0f;
                packet.unk_28.z = 0.0f;
                packet.unk_34.y = 1.0f;
                packet.unk_34.z = 1.0f;
                packet.flags = 0x400C0001;
                packet.unk_34.x = 0.2f;
                packet.alpha = random_u32() % 101U + 0x64;
                packet.intensity = 0xFF;
                packet.unk_46 = 0;
                packet.unk_47 = 6;
                packet.red = random_u32() % 51U + 0xB4;
                packet.green = random_u32() % 101U;
                packet.blue = random_u32() % 1U;
                beam_effect_create_on_ground(&packet, 0, 0x12, 0x1D, 0,
                              (random_u32() & 1) + (random_u32() & 1),
                              random_u32() & 0xFF, 100.0f, 100.0f, 0, ground + 4,
                              0, 0, eventKey, group);
            }
        }
    }
}
s32 lava_trail_fade(TrailEffect *trail) {
    s16 timer;
    s32 alphaLimit;
    TrailMotion *motion;

    motion = trail->data;
    timer = trail->timer;
    if (timer < 0x10) {
        alphaLimit = timer * 0x10;
        if (alphaLimit < motion->alpha) {
            motion->alpha = alphaLimit;
        }
    }
    return 1;
}

s32 lava_ground_beam_grow(BeamEffect *beam) {
    f32 step;

    step = beam->unk_4C.x * gFrameTimeStep;
    beam->width = (beam->width + step);
    beam->height = (beam->height + step);
    return 1;
}
s32 lava_ground_beam_fade(BeamEffect *beam) {
    s16 timer;
    s32 alphaLimit;

    timer = beam->timer;
    if (timer < 0x10) {
        alphaLimit = timer * 0x10;
        if (alphaLimit < (s32)beam->alpha) {
            beam->alpha = (u8) alphaLimit;
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void *rising_beam_create(Vec3f *position, f32 *size, s16 lifetime, u8 alpha,
                     Vec3f *initialVelocity, f32 acceleration, f32 retention, f32 tipBlend,
                     u8 updateCallback, u8 updateCallback2, u8 expiredCallback, s32 texture, u8 options,
                     s16 fadeTime, s16 fadeRate, s32 extraBytes, u8 eventKey, s32 group) {
    BeamEffect *result;
    BeamEffectParams particle;
    RisingBeamMotion motion;
    s32 optionFlag;
    s32 timed;
    s32 flagsOrFlip;

    if (initialVelocity != NULL) {
        motion.velocity = *initialVelocity;
    } else {
        motion.velocity.x = 0.0f;
        motion.velocity.y = 0.0f;
        motion.velocity.z = 0.0f;
    }
    motion.parameters.x = acceleration;
    motion.values[7] = 0.0f;
    motion.values[8] = 0.0f;
    motion.values[12] = 0.0f;
    particle.frameSpeed = 0x3E3F;
    motion.values[13] = 15935.0f;
    motion.values[11] = 15935.0f;
    motion.parameters.y = retention;
    motion.parameters.z = tipBlend;
    motion.values[9] = 6733.0f;
    motion.values[10] = 18404.0f;
    motion.values[0] = size[0] * 15.045272f;
    motion.values[2] = size[0] * 5.8676558f;
    motion.values[4] = size[0] * 12.111444f;
    particle.width = 0.0f;
    motion.values[1] = size[1] * 0.396174f;
    motion.values[3] = size[1] * 0.1042563f;
    motion.values[6] = size[1] * 0.5197371f;
    motion.values[5] = size[1] * 0.34404588f;
    particle.height = 0.0f;
    particle.callbackSet = 0;
    particle.texture = texture;
    particle.modes = 0x2203;
    if (lifetime == -1) particle.timer = 300;
    else particle.timer = lifetime;
    particle.frame = 0;
    particle.red = 255;
    particle.green = 255;
    particle.blue = 255;
    particle.colorAlpha = 255;
    particle.position = *position;
    particle.unk_28.x = position->x;
    particle.unk_28.y = position->y + 100.0f;
    particle.unk_28.z = position->z;
    particle.unk_34.x = 1.0f;
    particle.unk_34.y = 1.0f;
    particle.unk_34.z = 1.0f;
    optionFlag = (options & 1) ? 0x800000 : 0;
    timed = (lifetime == -1) ? 0 : 1;
    flagsOrFlip = (options & 2) ? 0x2000000 : 0;
    particle.flags = flagsOrFlip | timed | 0x40000 | 0x80000 | 0x200000 | 0x400000 | optionFlag | 0x40000000;
    particle.alpha = alpha;
    particle.intensity = 255;
    particle.unk_46 = 0;
    particle.unk_47 = 7;
    particle.visibility = 0;
    particle.fadeTime = fadeTime;
    particle.fadeRate = fadeRate;
    if (random_u32() & 1) flagsOrFlip = 1;
    else flagsOrFlip = 0;
    result = beam_effect_create_with_colors(&particle, (s32)gBeamDefaultColors,
        updateCallback, updateCallback2, expiredCallback,
        0x1C, flagsOrFlip | 2, 0, 0, extraBytes + 0x50, eventKey, group);
    if (result != NULL) {
        memcpy((u8 *)(result + 1), &motion, 0x50);
    }
    return result;
}

s32 rising_beam_vary_size_and_frame_speed(BeamEffect *beam, RisingBeamMotion *motion) {
    f32 width;
    f32 height;
    f32 frameSpeed;

    motion->values[7] = motion->values[7] - gFrameTimeStep;
    if (motion->values[7] < 0.0f) {
        motion->values[7] = (f32) (random_fraction() * 4.0f);
        motion->values[4] = motion->values[0] + motion->values[2] * random_fraction();
    }
    width = beam->width;
    beam->width += (motion->values[4] - width) * 0.35f;
    motion->values[8] = motion->values[8] - gFrameTimeStep;
    if (motion->values[8] < 0.0f) {
        motion->values[8] = (f32) (random_fraction() * 9.0f);
        if (random_u32() & 1) {
            motion->values[5] = motion->values[1] + motion->values[3] * random_fraction();
        } else {
            motion->values[5] = motion->values[1] + motion->values[6] * random_fraction();
        }
    }
    height = beam->height;
    beam->height += (motion->values[5] - height) * 0.4f;
    motion->values[12] = motion->values[12] - gFrameTimeStep;
    if (motion->values[12] < 0.0f) {
        motion->values[12] = (f32) (random_fraction() * 7.0f);
        motion->values[11] = motion->values[9] + motion->values[10] * random_fraction();
    }
    frameSpeed = motion->values[13];
    motion->values[13] += (motion->values[11] - frameSpeed) * 0.4f;
    beam->frameSpeed = (s32)motion->values[13];
    return 1;
}

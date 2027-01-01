#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/liquid_stream_draw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 random_fraction(void);

typedef struct StreamRibbonPoint {
    Vec3f position;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 texCoord;
    u8 unk_17;
} StreamRibbonPoint;

typedef struct StreamRibbonState {
    f32 swayX;
    u8 angleX;
    u8 unk_5;
    s16 angleXRange;
    f32 swayZ;
    u8 angleZ;
    u8 unk_D;
    s16 angleZRange;
    f32 lastX;
    f32 lastZ;
    f32 gravity;
    f32 pointRate;
    f32 pendingPoints;
    u8 unk_24[4];
    u8 ribbonColor;
    u8 alpha;
    u8 unk_2A[2];
    f32 widthBase;
    f32 widthRange;
    u8 widthAngle;
    u8 unk_35;
    s16 widthAngleRange;
    f32 speed;
    u8 texStep;
    u8 unk_3D;
    s16 texStepRange;
    u8 texCoord;
    u8 textureIndex;
    u8 modes;
    u8 unk_43[0x1D];
    u8 orientation;
    u8 unk_61[3];
    f32 dropRate;
    f32 pendingDrops;
    f32 dropRadius;
    s16 dropPitchBase;
    s16 dropPitchRange;
    f32 dropSpeedBase;
    f32 dropSpeedRange;
    s16 dropLifetime;
    s16 dropGravityBase;
    f32 dropGravityRange;
    s16 dropFadeBase;
    s16 dropFadeRange;
    s16 dropSizeBase;
    u8 unk_8A[2];
    f32 dropSizeRange;
    s32 dropTexture;
    s32 dropFrameStep;
    s8 dropCallback;
    u8 unk_99[0x7F];
    s16 emissionTimer;
} StreamRibbonState;

typedef struct StreamRibbon {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 oldest;
    s8 nextPoint;
    u8 unk_2F;
    s8 updateCallback2;
    u8 unk_31[0x53];
    u8 buffers[0x10];
    StreamRibbonPoint *records;
    StreamRibbonState *state;
} StreamRibbon;

s32 liquid_stream_emit(StreamRibbon *stream) {
    StreamRibbonState *state;
    StreamRibbonPoint *records;
    u8 pitch;
    s32 index;
    f32 stepScale;
    f32 inverse;
    f32 scale;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 speed;

    state = stream->state;
    records = stream->records;
    state->angleX += (random_u32() % (u32)(state->angleXRange + 1)) * gFrameTicks;
    state->angleZ += (random_u32() % (u32)(state->angleZRange + 1)) * gFrameTicks;
    state->pendingPoints += state->pointRate * gFrameTimeStep;
    if (state->pendingPoints > 0.99999f) {
        inverse = 1.0f / state->pendingPoints;
        {
            MovingEffectParams packet;
            f32 stepX;
            f32 stepZ;
            f32 yawCosine;
            f32 yawSine;
            f32 pitchCosine;
            f32 pitchSine;
            u8 yaw;
            s32 ok;

            scale = gFrameTimeStep;
            stepScale = gFrameTimeStep * inverse;
            x = state->lastX;
            z = state->lastZ;
            dx = ((effect_cos_byte((u8)(state->angleX - 0x40)) * state->swayX) + stream->position.x) - state->lastX;
            dz = ((effect_cos_byte((u8)(state->angleZ - 0x40)) * state->swayZ) + stream->position.z) - state->lastZ;
            if (state->pendingPoints > 1.0f) {
                stepX = dx * inverse;
                stepZ = dz * inverse;
                do {
                    state->pendingDrops += state->dropRate;
                    if (state->pendingDrops > 1.0f) {
                        packet.fx = 0;
                        packet.fy = 0;
                        packet.fz = 0;
                        packet.red = 0xFF;
                        packet.green = 0xFF;
                        packet.blue = 0xFF;
                        packet.env0 = 0;
                        packet.env1 = 0;
                        packet.env2 = 0;
                        packet.alpha = 0xFF;
                        packet.callback = state->dropCallback;
                        packet.flags = 0x12;
                        packet.frame = 0;
                        ok = 1;
                        packet.step = state->dropFrameStep;
                        packet.source = (void *)state->dropTexture;
                        packet.y = (s16)stream->position.y;
                        packet.lifetime = state->dropLifetime;
                        do {
                            speed = random_fraction() * state->dropSpeedRange + state->dropSpeedBase;
                            yaw = random_u32();
                            yawCosine = effect_cos_byte(yaw);
                            yawSine = effect_cos_byte((u8)(yaw - 0x40));
                            pitch = ((random_u32() % (u32)(state->dropPitchRange + 1)) + state->dropPitchBase);
                            pitchCosine = effect_cos_byte(pitch);
                            pitchSine = effect_cos_byte((u8)(pitch - 0x40));
                            packet.x = (s16)(stream->position.x + state->dropRadius * yawSine);
                            packet.z = (s16)(stream->position.z + state->dropRadius * yawCosine);
                            packet.vx = (s16)(speed * pitchCosine * yawSine);
                            packet.vy = (s16)(-speed * pitchSine);
                            packet.vz = (s16)(speed * pitchCosine * yawCosine);
                            packet.gravity =
                                (s16)(random_fraction() * state->dropGravityRange + state->dropGravityBase);
                            packet.fade = (random_u32() % (u32)(state->dropFadeRange + 1)) + state->dropFadeBase;
                            packet.scaleX = packet.scaleY =
                                (s32)(random_fraction() * state->dropSizeRange + state->dropSizeBase);
                            if (moving_effect_create(&packet, 0, 0, -1, stream->eventKey, stream->group) == NULL) {
                                ok = 0;
                            }
                            state->pendingDrops -= 1.0f;
                        } while (state->pendingDrops > 1.0f && ok != 0);
                        while (state->pendingDrops > 1.0f) {
                            state->pendingDrops -= 1.0f;
                        }
                    }
                    records[stream->nextPoint].position.x = x;
                    records[stream->nextPoint].position.y = stream->position.y;
                    records[stream->nextPoint].position.z = z;
                    records[stream->nextPoint].speed = state->speed;
                    state->widthAngle += random_u32() % (u32)(state->widthAngleRange + 1);
                    records[stream->nextPoint].width =
                        effect_cos_byte((u8)(state->widthAngle - 0x40)) * state->widthRange + state->widthBase;
                    records[stream->nextPoint].alpha = state->alpha;
                    records[stream->nextPoint].texCoord = state->texCoord;
                    state->texCoord += state->texStep + (random_u32() % (u32)(state->texStepRange + 1));
                    records[stream->nextPoint].speed += state->gravity * scale;
                    records[stream->nextPoint].position.y += records[stream->nextPoint].speed * scale;
                    stream->nextPoint++;
                    if (stream->nextPoint == stream->capacity) {
                        stream->nextPoint = 0;
                    }
                    stream->count++;
                    if (stream->nextPoint == stream->oldest) {
                        stream->oldest++;
                        if (stream->oldest == stream->capacity) {
                            stream->oldest = 0;
                        }
                        stream->count--;
                    }
                    x += stepX;
                    z += stepZ;
                    scale -= stepScale;
                    state->pendingPoints -= 1.0f;
                } while (state->pendingPoints > 1.0f);
            }
        }
        state->lastX = x;
        state->lastZ = z;
    }
    state->emissionTimer -= gFrameTicks;
    if (state->emissionTimer < 0) {
        index = stream->nextPoint - 1;
        if (index < 0) {
            index = stream->capacity - 1;
        }
        records[index].alpha = 0;
        index--;
        if (index < 0) {
            index = stream->capacity - 1;
        }
        records[index].alpha = 0x3F;
        index--;
        if (index < 0) {
            index = stream->capacity - 1;
        }
        records[index].alpha = 0x7F;
        index--;
        if (index < 0) {
            index = stream->capacity - 1;
        }
        records[index].alpha = 0xBE;
        stream->updateCallback2 = 0;
        stream->flags &= ~2;
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

// RULE-EXCEPTION: redundant test, the reference tests the axis at every site (beqz t8 at 0x150DDBA4) and stores the same value on both paths; as one macro line, a multi-line if/else scores 60 (0x150DDB44 or a1,a2 moves after sll v0,a2,6) and a plain store scores 21857
#define RIBBON_SET_TC(v, i, x) if (i) (v)->tc[i] = (x); else (v)->tc[i] = (x)

Gfx *liquid_stream_draw(StreamRibbon *stream, Gfx *gdl, s16 view) {
    Vtx_t *vtx;
    StreamRibbonPoint *points;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    StreamRibbonState *state;
    u8 axis[2];
    u8 nextTexCoord;
    u8 curTexCoord;
    u8 flag;
    u8 blend;
    u8 combine;
    f32 scaleZ;
    f32 scaleX;

    if (stream->count >= 2) {
        double_buffer_get(stream->buffers, view, (stream->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            state = stream->state;
            points = stream->records;
            flag = 1;
            blend = state->modes & 0xF;
            combine = (state->modes & 0xF0) >> 4;
            scaleZ = gViewYawSin[view];
            scaleX = gViewYawCos[view];
            if (state->orientation == 2) {
                axis[0] = 1;
                axis[1] = 0;
            } else {
                axis[0] = 0;
                axis[1] = 1;
            }
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)(gTextureSources + state->textureIndex), 0, 0, 0, 0, state->textureIndex, 0, 0, &flag, 3);
            gdl = render_set_env_color(gdl, state->ribbonColor, state->ribbonColor, state->ribbonColor, 0xFF, &flag);
            gdl = render_set_combine_mode(gdl, combine, &flag);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[blend][0] | gRenderModes[blend][1], &flag);
            if (stream->flags & 2) {
                index = stream->nextPoint - 1;
                if (index < 0) {
                    index = stream->capacity - 1;
                }
                cur = stream->position;
                next = points[index].position;
                nextTexCoord = points[index].texCoord;
                curTexCoord = nextTexCoord;
            } else {
                previous = stream->nextPoint - 1;
                if (previous < 0) {
                    previous = stream->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = stream->capacity - 1;
                }
                cur = points[previous].position;
                next = points[index].position;
                curTexCoord = points[previous].texCoord;
                nextTexCoord = points[index].texCoord;
            }
            vtx->ob[0] = cur.x + points[index].width * scaleX;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z - points[index].width * scaleZ;
            RIBBON_SET_TC(vtx, axis[0], curTexCoord << 6);
            vtx->tc[axis[1]] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            // RULE-EXCEPTION: uninitialised read, on the flags & 2 path the reference loads previous from its unset home (lw v0,0x98(sp) at 0x150DD83C); setting previous there scores 6395
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - points[index].width * scaleX;
            vtx->ob[1] = cur.y;
            vtx->ob[2] = cur.z + points[index].width * scaleZ;
            RIBBON_SET_TC(vtx, axis[0], curTexCoord << 6);
            RIBBON_SET_TC(vtx, axis[1], (gTextureSources[state->textureIndex].width - 1) << 6);
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                vtx->ob[0] = next.x + points[index].width * scaleX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z - points[index].width * scaleZ;
                RIBBON_SET_TC(vtx, axis[0], nextTexCoord << 6);
                vtx->tc[axis[1]] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - points[index].width * scaleX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z + points[index].width * scaleZ;
                RIBBON_SET_TC(vtx, axis[0], nextTexCoord << 6);
                RIBBON_SET_TC(vtx, axis[1], (gTextureSources[state->textureIndex].width - 1) << 6);
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (curTexCoord < nextTexCoord) {
                    memcpy(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[axis[0]] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[axis[0]] -= 0x4000;
                    vtx++;
                }
                curTexCoord = nextTexCoord;
                previous = index;
                index--;
                if (index < 0) {
                    index = stream->capacity - 1;
                }
                // RULE-EXCEPTION: write-only store, the reference copies points[previous] to cur at 0x150DDE50-0x150DDE6C; dropping it scores 5753
                cur = points[previous].position;
                next = points[index].position;
                nextTexCoord = points[index].texCoord;
            } while (previous != stream->oldest);
        }
    }
    return gdl;
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/effects/scenery/creature_flock_members.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_debris_family.md
 */

/* The brightness for each value of bits 5 and 6 of a surface's flags, which creature_flock_spawn_from_slam,
 * creature_flock_spawn_in_range and creature_flock_draw_member read.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gCreatureFlockSurfaceBrightness[4] = { 0, 42, 84, 127 };

typedef struct CreatureFlockMember {
    u8 kind;
    u8 unk_1[0xF];
    s32 matrices[2][16];
    u8 group, phase;
    s16 flags;
    Vtx *model;
    f32 x, y, z;
    s16 timer, enabled;
    f32 pitch, yaw, roll, velocity, yawStep, unk_BC, scale;
    u8 unk_C4[4];
    f32 baseHeight;
    f32 angleStep;
    s16 homeX, homeY, homeZ, range, minRange, heightRange, turnTimer, climbTimer;
    f32 targetYaw, targetHeight;
    u32 surfaceFlags;
    u8 brightness;
    u8 modelIndex;
    u16 sound;
    u8 opacity;
    u8 fading;
} CreatureFlockMember;
u16 sound_start_at_position(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

void creature_flock_spawn_from_slam(s32 count, s32 group, s32 homeX, s32 homeY, s32 homeZ, s32 view, f32 baseScale,
                                    f32 scaleVariation, s32 spawnFlags) {
    f32 height;
    s32 baseAngle;
    s32 pitch;
    s32 x, z;
    s32 angle;
    s32 modelIndex;
    s32 index;
    s32 range;
    u32 flags;
    f32 delta[3];
    CreatureFlockMember *actor;
    s16 *(*surface)[3];

    height = (f32)homeY;
    delta[0] = (f32)homeX - gCameras[view].position.x;
    delta[1] = height - gCameras[view].position.y;
    delta[2] = (f32)homeZ - gCameras[view].position.z;
    baseAngle = (s32)vector_get_yaw_degrees(delta);
    index = 0;
    if (count > 0) {
        do {
            actor = effect_create(0xA, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            x = (s32)(random_u32() & 0x7F) + homeX - 0x3F;
            z = (s32)(random_u32() & 0x7F) + homeZ - 0x3F;
            actor->group = group;
            actor->flags = 3;
            actor->y = height;
            actor->x = (f32)x;
            actor->z = (f32)z;
            actor->timer = random_u32() % 15U + 0xA;
            actor->enabled = 1;
            angle = (s32)(random_u32() & 0x1F) + baseAngle - 0xF;
            if (angle < 0) angle += 0x168;
            else if (angle >= 0x168) angle -= 0x168;
            pitch = (s32)(random_u32() & 0x1F) - 0xF;
            actor->roll = 0.0f;
            actor->velocity = -1.0f;
            actor->pitch = (f32)pitch;
            actor->yaw = (f32)angle;
            actor->yawStep = (f32)((s32)(random_u32() & 0xFF) - 0x80) * 0.01f;
            actor->unk_BC = 0.0f;
            actor->scale = (f32)(s32)(random_u32() & 0xFFFF) * 0.000030517578125f * scaleVariation + baseScale;
            modelIndex = random_u32() & 1;
            actor->model = gCreatureFlockModels[modelIndex].downVertices;
            actor->modelIndex = modelIndex;
            if (index == 0) actor->sound = sound_start_at_position(0, 0xA2, 0x7D00, 0, 0, 0, x, homeY, z, 0x3E8,
                 0xFA0);
            else actor->sound = 0;
            actor->surfaceFlags = 0;
            if (spawnFlags & 1) {
                actor->flags |= 0x80;
                actor->baseHeight = (f32)collision_get_level_height(x, homeY, z, (s32 *)&surface);
                if (surface != NULL) {
                    range = surface - gCollisionTriangles;
                    flags = ((u32 *)gCollisionSurfaceFlags)[range];
                } else {
                    flags = 0;
                }
                actor->surfaceFlags = flags;
                actor->brightness = gCreatureFlockSurfaceBrightness[(flags >> 5) & 3];
            } else actor->brightness = 0;
            actor->opacity = 0;
            actor->fading = 0;
            index++;
        } while (index != count);
    }
}
s32 collision_find_level_surfaces(s32, s32);
void collision_select_layer(s32);

void creature_flock_spawn_at_surface(s32 memberCount, s32 group, s32 homeX, s32 homeY,
                   s32 homeZ, s32 diameter, s32 arg6, s32 startFlying,
                   f32 baseScale, f32 scaleVariation) {
    f32 height;
    s32 initialX;
    s32 initialHeight;
    s32 x;
    s32 z;
    s32 radius;
    s32 minimum;
    s32 count;
    s32 i;
    s32 index;
    CreatureFlockMember *actor;

    initialX = homeX;
    initialHeight = homeY;
    if (startFlying == 0) collision_select_layer(0);
    index = 0;
    if (memberCount > 0) {
        do {
            actor = effect_create(0x13, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            radius = diameter >> 1;
            height = (f32)initialHeight;
            x = (random_u32() % (u32)diameter) + initialX - radius;
            z = (random_u32() % (u32)diameter) + homeZ - radius;
            actor->group = group;
            actor->x = (f32)x;
            actor->y = height;
            actor->z = (f32)z;
            actor->timer = random_u32() % 3U + 4;
            actor->enabled = 0;
            actor->pitch = (f32)((s32)(random_u32() & 0x1F) - 0xF);
            actor->yaw = (f32)(random_u32() % 360U);
            actor->roll = (f32)((s32)(random_u32() & 0x1F) - 0xF);
            actor->velocity = 0.0f;
            actor->unk_BC = 0.0f;
            actor->yawStep = 3.0f;
            actor->scale = (f32)(s32)(random_u32() & 0xFFFF) * 0.000030517578125f * scaleVariation + baseScale;
            actor->model = (Vtx *)gCreatureFlockModel7DownVertices;
            actor->modelIndex = 7;
            count = collision_find_level_surfaces(x, z);
            if (count == 0) {
                effect_free_now(actor);
            } else {
                minimum = gSurfaceCandidates[0].height;
                for (i = 1; i < count; i++) {
                    if (gSurfaceCandidates[i].height < minimum) {
                        minimum = gSurfaceCandidates[i].height;
                    }
                }
                minimum >>= 8;
                actor->baseHeight = (f32)minimum;
                if (startFlying == 0) {
                    actor->phase = 0;
                    actor->y = (f32)(minimum + 10);
                    actor->flags = 1;
                } else {
                    actor->phase = 2;
                    actor->flags = 4;
                    actor->targetHeight = (f32)((s32)(random_u32() & 0x7F) + minimum + 300);
                    actor->y = (f32)((s32)(random_u32() & 0x7F) + minimum + 300);
                }
                actor->angleStep = 0;
                actor->homeX = initialX;
                actor->homeZ = homeZ;
                actor->range = radius;
                actor->targetYaw = 0;
                actor->turnTimer = 0;
                actor->surfaceFlags = 0;
                actor->brightness = 0;
                actor->opacity = 0;
                actor->fading = 0;
            }
            index++;
        } while (index != memberCount);
    }
}
void creature_flock_spawn_in_range(s32 count, s32 group, s32 homeX, s32 homeY, s32 homeZ, s32 outerRange, s32 view,
                                   s32 heightRange,
                   s32 minRange, s32 flagsForMember, s32 baseType, u32 typeCount, s32 firstModel, s32 modelMask,
                       s32 phase,
                   f32 baseScale, f32 scaleVariation, s32 spawnFlags) {
    s32 x;
    s32 y;
    s32 z;
    s32 index;
    CreatureFlockMember *actor;
    s32 angle;
    s32 baseAngle;
    s32 range;
    u32 flags;
    f32 delta[3];
    u32 slot;
    s16 *(*surface)[3];

    if (!(flagsForMember & 0x40) || heightRange > 0) {
        if (flagsForMember & 0x10000) {
            delta[0] = (f32)homeX - gCameras[view].position.x;
            delta[1] = (f32)homeY - gCameras[view].position.y;
            delta[2] = (f32)homeZ - gCameras[view].position.z;
            baseAngle = (s32)vector_get_yaw_degrees(delta);
        }
        for (index = 0; index < count; index++) {
            if (typeCount != 0) {
                slot = random_u32() % typeCount;
            } else {
                slot = 0;
            }
            actor = effect_create(baseType + slot, 0, 0xF8, 1, 0xFF, 1);
            if (actor == NULL) return;
            range = outerRange - minRange;
            x = (s32)random_u32() % range;
            y = homeY;
            x = (x < 0) ? x - minRange : x + minRange;
            x += homeX;
            z = (s32)random_u32() % range;
            z = (z < 0) ? z - minRange : z + minRange;
            z += homeZ;
            if (phase == 0 || (spawnFlags & 1)) {
                actor->baseHeight = (f32)collision_get_level_height(x, homeY, z, (s32 *)&surface);
            }
            if (phase == 0) {
                y = (s32)actor->baseHeight;
            } else if (heightRange != 0) {
                y += random_u32() % (u32)heightRange;
            }
            actor->group = group;
            actor->flags = flagsForMember;
            actor->phase = phase;
            actor->x = (f32)x;
            actor->y = (f32)y;
            actor->z = (f32)z;
            actor->timer = random_u32() % 15U + 0xA;
            actor->enabled = 0;
            if (flagsForMember & 0x10000) {
                angle = (s32)(random_u32() & 0x1F) + baseAngle - 0xF;
                if (angle < 0) angle += 0x168;
                else if (angle >= 0x168) angle -= 0x168;
            } else {
                angle = random_u32() % 360U;
            }
            if (flagsForMember & 0x20000) {
                actor->pitch = (f32)((s32)(random_u32() & 0x1F) - 0xF);
                actor->velocity = -1.0f;
            } else {
                actor->pitch = 0.0f;
                actor->velocity = 0.0f;
            }
            actor->roll = 0.0f;
            actor->yaw = (f32)angle;
            actor->yawStep = (f32)((s32)(random_u32() & 0xFF) - 0x80) * 0.01f;
            actor->unk_BC = 0.0f;
            actor->scale = (f32)(s32)(random_u32() & 0xFFFF) * 0.000030517578125f * scaleVariation + baseScale;
            if (modelMask != -1) {
                if (modelMask != 0) slot = random_u32() & modelMask;
                else slot = 0;
            }
            slot += firstModel;
            actor->model = gCreatureFlockModels[slot].downVertices;
            actor->modelIndex = slot;
            actor->homeX = homeX;
            actor->homeY = homeY;
            actor->homeZ = homeZ;
            actor->range = outerRange;
            actor->minRange = minRange;
            actor->heightRange = heightRange;
            actor->turnTimer = 0;
            actor->climbTimer = 0;
            actor->surfaceFlags = 0;
            actor->targetYaw = 0;
            if (index == 0) {
                if (baseType == 0xA) {
                    actor->sound = sound_start_at_position(0, 0xA2, 0x7D00, 0, 0, 0, x, y, z, 0x3E8, 0xFA0);
                }
            } else {
                actor->sound = 0;
            }
            if (spawnFlags & 1) {
                actor->flags |= 0x80;
                if (surface != NULL) {
                    range = surface - gCollisionTriangles;
                    flags = ((u32 *)gCollisionSurfaceFlags)[range];
                } else {
                    flags = 0;
                }
                actor->surfaceFlags = flags;
                actor->brightness = gCreatureFlockSurfaceBrightness[(flags >> 5) & 3];
            } else {
                actor->brightness = 0;
            }
            actor->opacity = 0;
            actor->fading = 0;
        }
    }
}
s32 sound_is_playing(u16);
void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 math_atan2(f32, f32);
f32 math_cos(f32);
f32 math_sin(f32);
s32 math_approximate_distance(s32, s32, s32, s32);
s32 view_point_outside_frustum(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void creature_flock_update_member(CreatureFlockMember *actor) {
    s32 speed;
    f32 dir[3];
    f32 angles[3];
    f32 sine;
    f32 sinYaw;
    f32 cosPitch;
    f32 cosine;
    s32 range;
    f32 limit;
    u32 flags;
    f32 cosYaw;
    u32 model;
    f32 step;
    f32 delta[3];
    s16 *(*surface)[3];
    FlyerPreset *state;
    ModelSlot *models;
    s32 alpha;
    f32 dx;
    f32 dz;
    u16 sound;

    if (gCreatureFlockModels[actor->modelIndex].resource == NULL || gCreatureFlockSetupLists[actor->modelIndex] == 0) {
        effect_destroy(actor);
        return;
    }
    alpha = actor->opacity;
    model = actor->modelIndex;
    if ((model == 8 || model == 9) && gLevel == LEVEL_THE_WINDMILL && gCutsceneState[0] != 0 && gCutsceneIndex[0] == 0xF) {
        actor->flags &= ~8;
        if (gCutsceneState[0] == 0 || gCutsceneIndex[0] != 0xF) {
            effect_destroy(actor);
            return;
        }
        if (gCutsceneTime[0] >= 0x3C && !(actor->flags & 0x200)) {
            actor->flags = (actor->flags & ~0x4C) | 0x200;
            dx = actor->x - -3478.0f;
            dz = actor->z - 3858.0f;
            actor->velocity = 1.5707964f - math_atan2(dx, dz);
            actor->yawStep = 0.0115f;
            actor->unk_BC = sqrtf(dx * dx + dz * dz);
        }
    }
    if (actor->fading == 0) {
        if ((actor->flags & 8) && gCreatureFlockActive[actor->group] == 0) {
            actor->fading = 1;
        } else if (alpha != 0xFF) {
            alpha += gFrameTicks * 4;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            actor->opacity = alpha;
        }
    } else {
        if (alpha == 0) {
            effect_destroy(actor);
            return;
        }
        alpha -= gFrameTicks * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        actor->opacity = alpha;
    }
    models = &gCreatureFlockModels[actor->modelIndex];
    state = &gCreatureFlockPresets[actor->modelIndex];
    gCreatureFlockModelStates[actor->modelIndex] = 1;
    sound = actor->sound;
    if (sound != 0) {
        if (sound_is_playing(sound) != 0) {
            sound_update_position(actor->sound, 0x7D00, 0, 0, 0, actor->x, actor->y, actor->z, 1000, 4000);
        } else {
            actor->sound = 0;
        }
    }
    if (actor->flags & 4) {
        s32 flee;
        s32 dist;
        s32 angle;

        dist = math_approximate_distance(actor->x, actor->z, actor->homeX, actor->homeZ);
        if ((actor->flags & 0x10) && dist < actor->minRange) {
            flee = 1;
        } else {
            flee = 0;
        }
        if (actor->range < dist || flee) {
            delta[0] = actor->homeX - actor->x;
            delta[2] = actor->z - actor->homeZ;
            angle = vector_get_yaw_byte(delta);
            if (flee) {
                angle += 0x80;
            }
            if (angle >= 0x100) {
                angle -= 0x100;
            }
            actor->targetYaw = angle * 1.40625f;
            actor->turnTimer = state->turnDelay;
            actor->phase = 3;
        }
        if (actor->phase == 3) {
            step = gFrameTicks * 0.5f;
            if (actor->targetYaw < actor->yaw) {
                step = -step;
            }
            if (fabsf(actor->targetYaw - actor->yaw) >= 180.0f) {
                step = -step;
            }
            if ((step > 0.0f && actor->yawStep < 0.0f) || (step < 0.0f && actor->yawStep > 0.0f)) {
                actor->phase = 2;
            } else {
                actor->yawStep += step;
            }
        }
        if (actor->phase == 2) {
            if (actor->yawStep != 0.0f) {
                if (actor->yawStep > 0.0f) {
                    actor->yawStep -= gFrameTicks * 0.5f;
                    if (actor->yawStep < 0.0f) {
                        actor->yawStep = 0.0f;
                    }
                } else {
                    actor->yawStep += gFrameTicks * 0.5f;
                    if (actor->yawStep > 0.0f) {
                        actor->yawStep = 0.0f;
                    }
                }
            }
            actor->turnTimer -= gFrameTicks;
            if (actor->turnTimer <= 0) {
                actor->targetYaw = random_u32() % 360U;
                actor->turnTimer = state->turnTime;
                actor->phase = 3;
            }
        }
        if (state->yawStepLimit < fabsf(actor->yawStep)) {
            if (actor->yawStep > 0.0f) {
                actor->yawStep = state->yawStepLimit;
            } else {
                actor->yawStep = -state->yawStepLimit;
            }
        }
    }
    if (actor->flags & 0x80) {
        actor->baseHeight = collision_get_level_height(actor->x, actor->y, actor->z, (s32 *)&surface);
        if (surface != NULL) {
            range = surface - gCollisionTriangles;
            flags = ((u32 *)gCollisionSurfaceFlags)[range];
        } else {
            flags = 0;
        }
        actor->surfaceFlags = flags;
    }
    if (actor->flags & 0x40) {
        if (actor->climbTimer >= 0) {
            actor->climbTimer -= gFrameTicks;
            if (actor->climbTimer <= 0) {
                actor->climbTimer = -1;
                actor->targetHeight = (f32)(random_u32() % (u32)actor->heightRange) + actor->homeY;
                if (actor->y < actor->targetHeight) {
                    actor->velocity = -1.0f;
                } else {
                    actor->velocity = 1.0f;
                }
            } else if (actor->pitch > 0.0f) {
                actor->velocity = -1.0f;
            } else if (actor->pitch < 0.0f) {
                actor->velocity = 1.0f;
            }
        } else if ((actor->velocity > 0.0f && actor->y < actor->targetHeight) ||
                   (actor->velocity < 0.0f && actor->targetHeight < actor->y)) {
            actor->climbTimer = 0x78;
            actor->velocity = -actor->velocity;
        }
    }
    if (!(actor->flags & 0x200)) {
        actor->pitch += actor->velocity;
        actor->pitch = (actor->pitch < -state->pitchLimit) ? -state->pitchLimit : (state->pitchLimit < actor->pitch) ? state->pitchLimit : actor->pitch;
        if (0.2f < fabsf(actor->yawStep)) {
            actor->yaw += actor->yawStep;
            if (actor->yaw < 0.0f) {
                actor->yaw += 360.0f;
            } else if (actor->yaw >= 360.0f) {
                actor->yaw -= 360.0f;
            }
            if (!(actor->flags & 0x20)) {
                actor->unk_BC = -actor->yawStep;
                actor->roll += actor->unk_BC;
                actor->roll = (actor->roll < -state->rollLimit) ? -state->rollLimit : (state->rollLimit < actor->roll) ? state->rollLimit : actor->roll;
            }
        } else {
            // RULE-EXCEPTION: int zeros, both roll tests use the mtc1 $zero,$f14 at 0x151761C0; 0.0f in both scores 1955
            if (actor->roll > 0) {
                actor->unk_BC = -1.0f;
            } else if (actor->roll < 0) {
                actor->unk_BC = 1.0f;
            }
            actor->roll += actor->unk_BC;
            if (fabsf(actor->roll) < 0.2f) {
                // RULE-EXCEPTION: int zero, the reference stores that $f14 zero (swc1 $f14 at 0x15176374); 0.0f scores 2460
                actor->roll = 0;
            }
        }
        actor->timer += actor->enabled;
        actor->timer = (actor->timer < state->minSpeed) ? state->minSpeed : (state->maxSpeed < actor->timer) ? state->maxSpeed : actor->timer;
    }
    if (!(actor->flags & 1)) {
        // RULE-EXCEPTION: int zero, the reference tests pitch against the mtc1 $zero,$f14 at 0x151761C0 shared with the roll tests; 0.0f here scores 1015
        if (actor->pitch >= 0) {
            // RULE-EXCEPTION: frame, limit fills its reference home at sp+0x94; reading state->unk_20 directly moves the alpha/dx/dz homes (sw v1,104(sp) at 0x15175A88) and scores 412, an unused declaration also 412
            limit = state->unk_20;
            if (actor->model == models->upVertices && state->unk_18 < limit && -limit < state->unk_18) {
                actor->model = models->downVertices;
            }
        } else {
            limit = state->unk_20;
            if (actor->model == models->downVertices && state->unk_18 < limit && -limit < state->unk_18) {
                actor->model = models->upVertices;
            }
        }
    } else {
        // RULE-EXCEPTION: empty else (ruling of 2026-12-25), what the arm held is not known; without it 3590
        // rom-leftover: 0x15176490 b to 0x15176498, the instruction after its delay slot, ends the flap block
    }
    if (actor->flags & 0x200) {
        f32 frames;

        frames = gFrameTicks;
        actor->velocity += actor->yawStep * frames;
        actor->yawStep += 0.00519f;
        if (0.14999999f < actor->yawStep) {
            actor->yawStep = 0.14999999f;
        }
        actor->unk_BC -= 3.2f * frames;
        if (actor->unk_BC < 60.0f) {
            actor->unk_BC = 60.0f;
        }
        sine = math_sin(actor->velocity);
        cosine = math_cos(actor->velocity);
        actor->x = actor->unk_BC * cosine + -3478.0f;
        actor->z = actor->unk_BC * sine + 3858.0f;
        actor->y -= 100.0f / ((actor->unk_BC - 60.0f) + 4.0f);
        if (actor->y < -3100.0f || gCutsceneState[0] == 0 || gCutsceneIndex[0] != 0xF) {
            effect_destroy(actor);
            return;
        }
    } else {
        angles[0] = actor->pitch * 0.017453292f;
        angles[1] = actor->yaw * 0.017453292f;
        angles[2] = actor->roll * 0.017453292f;
        sine = math_sin(angles[0]);
        sinYaw = math_sin(angles[1]);
        cosPitch = math_cos(angles[0]);
        cosYaw = math_cos(angles[1]);
        dir[0] = cosPitch * sinYaw;
        dir[1] = -sine;
        dir[2] = cosPitch * cosYaw;
        speed = actor->timer * gFrameTicks;
        actor->x += dir[0] * speed;
        actor->y += dir[1] * speed;
        actor->z += dir[2] * speed;
    }
    if (actor->kind == 0x13 && gCreatureFlockSoundTimers[actor->group] == 0) {
        sound_play(0x10, 0x7FFF, (s16)(random_u32() & 0x7F), 0, 0, actor->x, actor->y, actor->z, 500, 4000);
        gCreatureFlockSoundTimers[actor->group] = (random_u32() & 0x3F) + 0x1E;
    }
    if ((actor->flags & 2) &&
        view_point_outside_frustum((f32 *)gViewMatricesFloat, actor->x, actor->y, actor->z, gNearPlane, gFarPlane,
                                   gViewScaleX, gViewScaleY, NULL, NULL) != 0 &&
        (gPlayerState.viewMode != 1 ||
         view_point_outside_frustum((f32 *)gSecondViewMatrixFloat, actor->x, actor->y, actor->z, gNearPlane, gFarPlane,
                                    gViewScaleX, gViewScaleY, NULL, NULL) != 0)) {
        effect_destroy(actor);
    }
}

typedef struct CreatureTakeoffState {
    u8 unk_0[0x90];
    u8 group, phase;
    s16 flags;
    u8 unk_94[4];
    f32 x, y, z;
    u8 unk_A4[4];
    f32 angle, yaw;
    u8 unk_B0[4];
    f32 velocity, yawStep;
    u8 unk_BC[0xC];
    f32 baseHeight, angleStep;
    u8 unk_D0[0x14];
    f32 targetHeight;
    u8 unk_E8[5];
    u8 model;
} CreatureTakeoffState;
s32 math_approximate_distance(s32, s32, s32, s32);

void creature_flock_update_takeoff(CreatureTakeoffState *actor) {
    if (gCreatureFlockActive[actor->group] != 0) {
        gCreatureFlockModelStates[actor->model] = 1;
        switch (actor->phase) {
        case 0: {
            s32 dist;

            dist = math_approximate_distance((s32)gActors[0].x_position, (s32)gActors[0].z_position, (s32)actor->x, (s32)actor->z);
            if (dist < 400) {
                actor->phase = 1;
                actor->velocity = -1 - (s32)(random_u32() & 3);
                actor->angle = -8.0f;
            } else {
                s32 chance;

                if (0.0f != actor->angleStep) {
                    actor->angle += actor->angleStep;
                    if (actor->angleStep < 0.0f) {
                        actor->yaw += actor->yawStep;
                    }
                    if (actor->angle > 45.0f) {
                        actor->angleStep = -5.0f;
                    // RULE-EXCEPTION: mixed zero spelling, the reference materialises a separate zero here (0x151769AC mtc1 $zero,$ft1); 0.0f reuses $fv1 and scores 455
                    } else if ((actor->angleStep < 0) && (actor->angle > 25.0f)) {
                        chance = random_u32() & 0xFF;
                        if (chance < 51) {
                            actor->angleStep = 5.0f;
                        }
                    }
                    if (actor->angle <= 10.0f) {
                        actor->angleStep = 0.0f;
                    }
                } else {
                    s32 rand;

                    rand = random_u32() & 0xFF;
                    if (rand < 25) {
                        actor->angleStep = 5.0f;
                        if (rand < 13) {
                            actor->yawStep = (s32)(random_u32() % 6U) - 3;
                        } else {
                            actor->yawStep = 0.0f;
                        }
                    }
                }
            }
            break;
        }
        case 1:
            if (actor->y >= 300.0f + actor->baseHeight) {
                actor->phase = 2;
                actor->flags &= 0xFFFE;
                actor->flags |= 4;
                actor->targetHeight = (f32)(s32)(random_u32() & 0x7F) + (300.0f + actor->baseHeight);
            }
            creature_flock_update_member((CreatureFlockMember *)actor);
            return;
        // RULE-EXCEPTION: redundant case labels, the reference tests 2 and 3 before the default branch (0x151768AC beq $v0,$at; 0x151768B4 beql $v0,$at); default alone scores 1275
        case 2:
        case 3:
        default:
            if (actor->y < actor->targetHeight) {
                actor->velocity = -1.5f;
            // RULE-EXCEPTION: mixed zero spelling, the reference loads this zero after the join (0x15176B34 mtc1 $zero,$ft4); 0.0f moves it into both predecessors and scores 420
            } else if (actor->angle < 0) {
                actor->velocity = 1.5f;
            }
            creature_flock_update_member((CreatureFlockMember *)actor);
            return;
        }
    } else {
        effect_destroy(actor);
    }
}
typedef struct CreatureFadeState {
    u8 unk_0[0x90];
    u8 group, phase;
    u8 unk_92[2];
    Vtx *model;
    f32 x, y, z;
    u8 unk_A4[0x24];
    f32 floor;
    u8 unk_CC[6];
    s16 delayBase;
    u8 unk_D4[6];
    s16 delayRange;
    u8 unk_DC[8];
    f32 delay;
    u8 unk_E8[5];
    u8 slot;
    u8 unk_EE[2];
    u8 alpha;
    u8 fading;
} CreatureFadeState;

void creature_update_fade(CreatureFadeState *actor) {
    s32 alpha;

    if (gCreatureFlockModels[actor->slot].resource == NULL || gCreatureFlockSetupLists[actor->slot] == 0) {
        effect_destroy(actor);
        return;
    }
    alpha = actor->alpha;
    if (actor->fading == 0) {
        if (gCreatureFlockActive[actor->group] == 0) {
            actor->fading = 1;
        } else if (alpha != 0xFF) {
            alpha += gFrameTicks * 4;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            actor->alpha = alpha;
        }
    } else {
        if (alpha == 0) {
            effect_destroy(actor);
            return;
        }
        alpha -= gFrameTicks * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        actor->alpha = alpha;
    }
    gCreatureFlockModelStates[actor->slot] = 1;
    switch (actor->phase) {
    case 0:
        if (math_approximate_distance(gActors[0].x_position, gActors[0].z_position, actor->x, actor->z) < 0xC8) {
            actor->phase = 2;
            actor->delay = (f32)(random_u32() % actor->delayRange) + actor->delayBase;
            actor->model = gCreatureFlockModels[actor->slot].downVertices;
        } else {
            actor->model = gCreatureFlockModels[actor->slot].upVertices;
        }
        break;
    case 4:
        if (actor->y < actor->floor) {
            effect_destroy(actor);
            return;
        }
    default:
    case 2:
    case 3:
        creature_flock_update_member((CreatureFlockMember *)actor);
        break;
    }
}
void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);
void matrix_multiply(void *, void *, void *);
void *render_set_other_mode(void *, s32, s32, u8 *);

void *creature_flock_draw_member(u32 *gdl, CreatureFlockMember *state, s16 view) {
    s32 model;
    f32 second[4][4];
    f32 first[4][4];
    s32 color[3];
    s32 brightness;
    s32 target;

    model = state->modelIndex;
    if (gCreatureFlockModels[model].resource == NULL || gCreatureFlockSetupLists[model] == 0) {
        return gdl;
    }
    matrix_rotate(first, 0.0f, state->yaw, 0.0f);
    matrix_rotate(second, state->pitch, 0.0f, state->roll);
    matrix_multiply(second, first, first);
    first[3][0] = state->x;
    first[3][1] = state->y;
    first[3][2] = state->z;
    first[0][0] *= state->scale;
    first[0][1] *= state->scale;
    first[0][2] *= state->scale;
    first[1][0] *= state->scale;
    first[1][1] *= state->scale;
    first[1][2] *= state->scale;
    first[2][0] *= state->scale;
    first[2][1] *= state->scale;
    first[2][2] *= state->scale;
    matrix_to_fixed(first, (s32)state->matrices[gFrameBufferIndex]);
    { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)state->matrices[gFrameBufferIndex]; }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDB060004; g[1] = (u32)state->model; }
    { u32 *g = gdl; gdl += 2; g[0] = 0xE7000000; g[1] = 0; }
    brightness = state->brightness;
    target = gCreatureFlockSurfaceBrightness[(state->surfaceFlags >> 5) & 3];
    if (brightness != target) {
        if (brightness < target) {
            brightness += gFrameTicks * 4;
            if (target < brightness) {
                brightness = target;
            }
        } else {
            brightness -= gFrameTicks * 4;
            if (brightness < 0) {
                brightness = 0;
            }
        }
        state->brightness = brightness;
    }
    color[0] = color[1] = color[2] = brightness;
    {
        u8 loaded;

        loaded = 0;
        gdl = render_set_other_mode(gdl, 0x82CA0, 0x504A50, &loaded);
    }
    { u32 *g = gdl; gdl += 2; g[0] = 0xFB000000; g[1] = _SHIFTL(color[0], 24, 8) | _SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8) | _SHIFTL(state->opacity, 0, 8); }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = (u32)gCreatureFlockModels[state->modelIndex].displayList; }
    return gdl;
}
typedef struct CreatureDrawMatrix {
    f32 m[4][4];
} CreatureDrawMatrix;

void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);
s32 view_point_outside_frustum(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);

void *creature_flock_draw_takeoff(u32 *gdl, CreatureFlockMember *member, s16 view) {
    CreatureDrawMatrix packet;
    s32 culled;

    culled = view_point_outside_frustum((f32 *)(gViewMatricesFloat + (view << 6)),
                      member->x, member->y, member->z,
                      gNearPlane, 4000.0f, gViewScaleX, gViewScaleY, 0, 0);
    if (culled == 0) {
        switch (member->phase) {
        case 0:
            matrix_rotate(&packet, member->pitch, member->yaw, member->roll);
            packet.m[3][0] = member->x;
            packet.m[3][1] = member->y;
            packet.m[3][2] = member->z;
            matrix_to_fixed(&packet, (s32)member->matrices[gFrameBufferIndex]);
            { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)member->matrices[gFrameBufferIndex]; }
            { u32 *g = gdl; gdl += 2; g[0] = 0xDB060004; g[1] = (u32)gCreatureFlockModels[10].upVertices; }
            { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = (u32)gCreatureFlockModels[10].displayList; }
            break;
        case 1:
        case 2:
        case 3:
        default:
            gdl = creature_flock_draw_member(gdl, member, view);
            break;
        }
    }
    return gdl;
}



f32 math_cos(f32);
f32 math_sin(f32);

void creature_flock_flap_two_pairs(u8 slot) {
    s16 x;
    s16 y;
    f32 trig;
    FlyerPreset *state;
    f32 radians;
    Vtx *model;
    f32 cs;

    state = &gCreatureFlockPresets[slot];
    model = gCreatureFlockModels[slot].downVertices;
    radians = state->unk_24 * 0.017453292f;
    state->unk_18 = math_sin(radians) * state->amplitude;
    radians = state->unk_18 * 0.017453292f;
    trig = math_sin(radians);
    cs = math_cos(radians);
    x = state->radius * cs;
    y = state->radius * trig;
    model[10].v.ob[0] = -x;
    model[11].v.ob[0] = -x;
    model[17].v.ob[0] = x;
    model[18].v.ob[0] = x;
    model[17].v.ob[1] = y;
    model[18].v.ob[1] = y;
    model[10].v.ob[1] = y;
    model[11].v.ob[1] = y;
    radians = (state->unk_24 - 30.0f) * 0.017453292f;
    state->unk_18 = math_sin(radians) * state->amplitude;
    radians = state->unk_18 * 0.017453292f;
    trig = math_sin(radians);
    cs = math_cos(radians);
    x = state->secondRadius * cs;
    y = state->secondRadius * trig;
    model[14].v.ob[0] = -x;
    model[19].v.ob[0] = x;
    model[14].v.ob[1] = y;
    model[19].v.ob[1] = y;
    state->unk_24 += state->unk_1C;
    if (state->unk_24 >= 360.0f) {
        state->unk_24 -= 360.0f;
    }
}

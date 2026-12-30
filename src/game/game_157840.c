#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "game_main_loop.h"
#include "game_157840.h"

/*
 * Reviewed source unit: src/game/game_157840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* hoist-externs: leave, IDO orders this unit's own .bss (gCameraTargetScreenX to gCameraTargetDepth
 * and camera_swing_past_obstacle's static) by the number of symbols the file declares, modulo 256, so a changed
 * globals.h in view can move it. Its globals come from game_157840.h and game_main_loop.h. game_functions.h
 * stays in view, because tests/test_overlay_headers.py requires it for the three shared functions
 * called here, so its size still counts: with 84 to 88 more declarations in view, or 168 to 172
 * fewer, the storage moves; no other count does.
 * Evidence: docs/evidence/data-layout/game_unit_defined_globals.md */

void actor_get_size(void *, s16 *, s16 *, s16 *);
s32 collision_triangle_height(f32, f32, s32, void *, f32 *);
void collision_query_ground_with_fallback_mode(void *, s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32, f32, f32, f32,
                                               u16, Actor *, f32, f32, s32);
void camera_update_special_flags(u8 *);
void camera_update_pitch(void *);
s32 camera_test_actor_depth(void *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#define CAMERA_MAX(a, b) ((a) < (b) ? (b) : (a))
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

typedef struct Game1512A390Target {
    u8 pad00[0x18];
    f32 yPosition;
    u8 pad1C[0xC];
    f32 height;
    u8 pad2C[0x55];
    u8 unk_81;
    u8 pad82[0x2B];
    u8 inWater;
    u8 padAE[0x54];
    u8 unk_102;
    u8 pad103[0x15];
    f32 waterY;
    u8 pad11C[0x1B];
    u8 unk_137;
    u8 pad138[0x44];
    f32 ceilingY;
    f32 groundY;
} Game1512A390Target;

typedef struct Game1512A390Owner {
    u8 pad00[0x4E];
    u8 unk_4E;
    u8 pad4F[0xC5];
    s16 unk_114;
} Game1512A390Owner;

typedef struct Game1512A390Camera {
    u8 pad000[0x2C];
    s32 movementMode;
    u8 pad030[0x54];
    s32 unk_84;
    u8 pad088[0x1B4];
    u8 snapUpdates;
    u8 pad23D[0x6B];
    f32 focusY;
    u8 pad2AC[8];
    f32 previousActorPositionY;
    u8 pad2B8[0x40];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    u8 pad304[4];
    f32 previousPositionY;
    u8 pad30C[0x3C];
    f32 targetHeight;
    f32 defaultHeight;
    u8 pad350[4];
    f32 baseY;
    u8 pad358[4];
    f32 unk_35C;
    f32 waterY;
    f32 waterYOverride;
    u8 pad368[0x68];
    Game1512A390Target *actor;
    Game1512A390Owner *unk_3D4;
    u8 pad3D8[0x218];
    s32 unk_5F0;
    u8 pad5F4[0x4C];
    s32 attributes;
    s16 *(*floorTriangle)[3];
    s16 floorVertices[3][3];
    u8 pad65A[0x1A];
    f32 targetFocusFollowFraction;
    u8 pad678[0x50];
    s32 zoneCommandApplied;
    u8 pad6CC[0x64];
    s16 zoneCameraHeight;
    u8 pad732[0x82];
    f32 timeStep;
    u8 pad7B8[0x3C];
    u16 blend;
    u8 pad7F6[0x52];
    u8 unk_848;
    u8 pad849[0x7B];
    f32 targetBaseYOffset;
    f32 baseYOffsetVelocity;
    f32 baseYOffset;
    s32 ropeDirection;
    u8 pad8D4[0x54];
    f32 railMagnitudeY;
    u8 pathActive;
} Game1512A390Camera;

void camera_update_floor(Game1512A390Camera *camera) {
    f32 targetHeight;
    s32 hasOwner;
    s16 rotX;
    s16 rotY;
    s16 rotZ;
    f32 ownerYaw;
    f32 height;

    targetHeight = camera->actor->height;
    if (camera->unk_3D4 != NULL) {
        hasOwner = camera->unk_3D4->unk_4E;
        ownerYaw = camera->unk_3D4->unk_114;
    } else {
        hasOwner = 0;
        actor_get_size(camera->actor, &rotX, &rotY, &rotZ);
        ownerYaw = rotX;
    }
    if (!camera->unk_84 & 0x40) {
        camera->unk_35C = camera->baseY = camera->actor->groundY;
        return;
    }
    if (camera->snapUpdates != 0 || (camera->unk_84 & 0x400000) || (camera->unk_5F0 & 0x40) ||
        collision_triangle_height(camera->positionX, camera->positionZ, (s32)camera->floorTriangle,
                                  camera->floorVertices, &camera->unk_35C) == 0) {
        collision_query_ground_with_fallback_mode(&camera->floorTriangle, camera->floorVertices, &camera->unk_35C,
                                        &camera->waterY, &camera->attributes, NULL,
                      camera->positionX, camera->unk_35C, camera->positionZ, camera->previousPositionY,
                      0, NULL, -10000.0f, camera->positionY, 1);
    }
    if (gLevel == LEVEL_W2_TANKTUNNEL) {
        camera->waterY = camera->waterYOverride = -10000.0f;
    }
    if (camera->waterYOverride != -10000.0f) {
        camera->waterY = camera->waterYOverride;
    }
    camera_update_special_flags((u8 *)camera);
    if (!(camera->unk_84 & 0x10)) {
        if (camera->actor->unk_102 == 0 && gCutsceneIsGeneric == 0 && camera->pathActive == 0 &&
            camera->actor->ceilingY < camera->unk_35C) {
            camera_place_on_actor((Camera *)camera, (Actor *)camera->actor);
        }
    }
    if (camera->unk_35C == -10000.0f) {
        if (gMultiplayer != 0) {
            camera->unk_35C = camera->actor->groundY;
        } else {
            camera->unk_35C = 10000.0f;
            camera->unk_84 |= 0x800000;
            collision_query_ground_with_fallback_mode(&camera->floorTriangle, camera->floorVertices, &camera->unk_35C,
                                            &camera->waterY, &camera->attributes, NULL,
                          camera->positionX, camera->positionY, camera->positionZ, camera->previousPositionY,
                          0, NULL, -10000.0f, camera->positionY, 1);
        }
    } else {
        camera->unk_84 &= ~0x800000;
    }
    if (camera->waterYOverride != -10000.0f) {
        camera->waterY = camera->waterYOverride;
    }
    // RULE-EXCEPTION: empty test (ruling of 2026-12-25), its wording is a guess; 2800 without it, volatile 1075
    // rom-leftover: 0x1512A3B8 swc1 $ft0,0x7C($sp) stores the target height, which nothing reads
    if (targetHeight == 0.0f) {
    }
    if (camera->actor->unk_137 != 0) {
        camera->unk_35C = camera->baseY = camera->actor->yPosition;
    }
    if (gCutsceneIsGeneric != 0 || camera->blend != 0) {
        camera->unk_35C = camera->baseY = camera->actor->groundY;
        return;
    }
    if (((camera->movementMode & 0x100) || camera->movementMode != 0x80) &&
        camera->unk_35C < (height = camera->waterY) && height < camera->positionY) {
        camera->baseY = camera->unk_35C = height;
    } else {
        camera->baseY = camera->unk_35C;
    }
    if (camera->pathActive != 0) {
        if ((camera->baseY == -10000.0f &&
             camera->baseY < camera->actor->groundY) ||
            camera->railMagnitudeY < fabsf(camera->baseY - camera->actor->groundY)) {
            camera->baseY = camera->actor->groundY;
        }
    } else if (gCutsceneIsGeneric == 0 && !(camera->unk_84 & 0x20000000)) {
        if ((camera->unk_84 & 0x10000000) &&
            camera->baseY < camera->actor->groundY) {
            camera->unk_35C = camera->baseY = camera->actor->groundY;
        }
        if (camera->movementMode != 0x80 ||
            ((camera->unk_5F0 & 0x80) && camera->actor->unk_81 != 0) ||
            (camera->unk_84 & 0x800)) {
            if (camera->baseY < camera->focusY) {
                camera->baseY = camera->focusY;
            }
        }
    }
    if (!(camera->unk_84 & 0x10000000) && camera->movementMode != 0x80) {
        if ((camera->unk_5F0 & 1) && hasOwner != 0) {
            camera->unk_35C = camera->actor->waterY;
        }
        if (camera->movementMode == 0x80) {
            if (camera->positionY < camera->baseY + 30.0f) {
                camera->positionY = camera->baseY + 30.0f;
            }
            camera_update_pitch(camera);
            return;
        }
        if (camera->zoneCommandApplied != 0 && camera->zoneCameraHeight != 0) {
            camera->targetHeight = camera->zoneCameraHeight;
        } else {
            camera->targetHeight = camera->defaultHeight;
        }
    } else {
        camera->baseY = camera->unk_35C;
    }
    camera->baseY = camera->unk_35C + (camera->baseY - camera->unk_35C);
    if (!(camera->unk_84 & 0x4000) || camera_test_actor_depth(camera) == 0) {
        if (camera->actor->inWater == 1 && camera->movementMode != 0x80 &&
            camera->waterY != -10000.0f) {
            camera->baseY = camera->waterY + 50.0f;
        }
    }
    if ((camera->unk_5F0 & 0x40) && camera->actor->unk_137 == 0) {
        f32 delta;

        delta = camera->focusY - camera->previousActorPositionY;
        if (delta < -5.0f) {
            camera->ropeDirection = 2;
            camera->targetBaseYOffset += 10.0f;
        } else if (delta > 5.0f) {
            camera->ropeDirection = 1;
            camera->targetBaseYOffset -= 10.0f;
        } else {
            camera->ropeDirection = 0;
            camera->targetBaseYOffset = 0.0f;
        }
        camera->targetBaseYOffset = CLAMP(camera->targetBaseYOffset, -300.0f, 300.0f);
        math_spring_to_target(&camera->baseYOffset, camera->targetBaseYOffset, &camera->baseYOffsetVelocity,
                              1.0f, 1.5f, camera->timeStep);
        camera->baseY = (camera->focusY + camera->baseYOffset) + ownerYaw * 0.85f;
        camera->baseY = CAMERA_MAX(camera->baseY, camera->actor->groundY + camera->targetHeight);
        camera->baseY = CAMERA_MAX(camera->baseY, camera->unk_35C + 50.0f);
        camera->baseY = CAMERA_MAX(camera->baseY, camera->waterY + 50.0f);
        camera->targetFocusFollowFraction = 0.0f;
        camera->unk_84 |= 0x10000000;
        camera->unk_848 = 1;
    } else if (camera->unk_848 != 0) {
        camera->targetFocusFollowFraction = 1.0f;
        camera->unk_84 &= ~0x10000000;
        camera->ropeDirection = 0;
        camera->unk_848 = 0;
    }
    if (camera->movementMode != 0x100 && camera->actor->unk_137 == 0) {
        if (camera->positionY < camera->unk_35C + 40.0f) {
            camera->positionY = camera->unk_35C + 40.0f;
        }
    }
}

typedef struct Game157840Record {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
} Game157840Record;

void bzero(void *, s32);
/* This unit's .data section, 0x80089590-0x800895B4 plus end-of-object padding
 * to 0x800895C0 (partial: the block at 0x800895C0 stays outside).
 * camera_camera also reads gCameraKeepOutDistance.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game157840Record gCameraDepthScanDefaults[] = {
    { 35, 45, 400, 300 },
    { 35, 45, 300, 300 },
    { 35, 45, 250, 300 },
    { 35, 45, 530, 300 },
};
f32 gCameraKeepOutDistance = 0.0f;
typedef struct Game1512B730Slot {
    u8 state;
    u8 unk_01;              // 0 when value grows
    u8 unk_02;              // unk_01 of the last call
    u8 pad03;
    s32 value;
    s32 unk_08;
} Game1512B730Slot;

typedef struct Game1512B730Entry {
    Game1512B730Slot slots[4];
    u8 side;
    u8 pad31[0x1B];
} Game1512B730Entry;

extern Game1512B730Entry gCameraDepthHits[4];
extern Game157840Record gCameraDepthScanSettings[4][4];

void camera_init_depth_scan(void) {
    u8 row;
    u8 column;

    for (row = 0; row < 4; row++) {
        column = 0;
        while (column < 4) {
            gCameraDepthScanSettings[row][column] = gCameraDepthScanDefaults[column];
            if ((gViewLastIndex > 0) && (gViewLastIndex < 4)) {
                gCameraDepthScanSettings[row][column].unk_00 = gCameraDepthScanSettings[row][column].unk_00 * 0.5f;
                gCameraDepthScanSettings[row][column].unk_02 = gCameraDepthScanSettings[row][column].unk_02 * 0.5f;
            }
            if ((gLevel == LEVEL_W2_LIFTTUNNEL) || (gLevel == LEVEL_W2_FLAMETUNNEL)) {
                gCameraDepthScanSettings[row][column].unk_00 = gCameraDepthScanSettings[row][column].unk_00 * 0.75f;
                gCameraDepthScanSettings[row][column].unk_02 = gCameraDepthScanSettings[row][column].unk_02 * 0.75f;
            }
            column++;
        }
    }
    bzero(&gCameraDepthHits, 0x130);
}
typedef struct Game157840ModeInfo {
    u8 unk_00[0xAD];
    u8 unk_AD;
    u8 unk_AE[0xCE];
    f32 unk_17C;
    f32 unk_180;
} Game157840ModeInfo;

typedef struct Game157840Controller {
    u8 unk_000[0x120];
    u8 unk_120;
} Game157840Controller;

typedef struct Game157840Owner {
    u8 unk_000[0x2C];
    s32 movementMode;
    u8 unk_030[0x54];
    s32 unk_084;
    u8 unk_088[0x12C];
    s16 distancePreset;
    u8 unk_1B6[0x86];
    u8 snapUpdates;
    u8 viewIndex;
    u8 unk_23E[2];
    s32 specialMoveFlags;
    u8 unk_244[0x28];
    f32 slackenFactor;
    u8 unk_270[0x4C];
    Vec3f lookAt;
    u8 unk_2C8[0x30];
    Vec3f position;
    u8 unk_304[0x44];
    f32 targetHeight;
    u8 unk_34C[0x20];
    u16 *controller;
    u8 unk_370[4];
    f32 targetDistance;
    u8 unk_378[0x58];
    Game157840ModeInfo *actor;
    Game157840Controller *unk_3D4;
    u8 unk_3D8[0x14];
    f32 swingAngle;
    s16 closeUpTicks;
    u8 unk_3F2[2];
    f32 distanceBeforeCloseUp;
    f32 heightBeforeCloseUp;
    Vec3f swingVelocity;
    u8 unk_408[0x1F0];
    s16 sideHitsClear;
    u8 unk_5FA[4];
    s16 blockedTicksLeft;
    u8 distanceBlocked[0xC];
    f32 depthScanRadius;
    f32 unk_610;
    u8 unk_614[0x84];
    s32 unk_698;
    u8 unk_69C[0x118];
    f32 timeStep;
    u8 unk_7B8[0x100];
    u8 depthRowValid;
    u8 unk_8B9;
    s16 depthRow;
    u16 *rowDepths;
} Game157840Owner;

s32 camera_clear_depth(Camera *);
void camera_scan_depth(Game157840Owner *, s32, s32, s32);
s32 camera_get_swing_angle(Game157840Owner *, f32 *, f32 *);
void view_project_to_viewport(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void vector_rotate_about_point(f32 *, f32 *, f32, f32 *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
/* Defined here with camera_swing_past_obstacle's static after them: docs/evidence/data-layout/game_unit_defined_globals.md. */
f32 gCameraTargetScreenX;
f32 gCameraTargetScreenY;
f32 gCameraTargetDepth;

void camera_swing_past_obstacle(Game157840Owner *camera) {
    /* 0x800DC1FC. Only this function references it, and camera_get_swing_angle ignores the pointer, so no known code
     * writes it. As an extern or a file-scope definition the float registers at the end differ. */
    static f32 height_offset;
    s32 x;
    s32 y;
    s32 z;
    f32 height;
    Vec3f target;

    height = camera->lookAt.y;
    if (camera_clear_depth((Camera *)camera) != 0) {
        return;
    }
    if (!(camera->unk_084 & 0x10)) {
        if (camera->actor->unk_180 < camera->actor->unk_17C) {
            if (camera->actor->unk_17C - 40.0f <= height) {
                height = camera->actor->unk_17C - 40.0f;
            }
        }
    }
    view_project_to_viewport(camera->viewIndex, camera->lookAt.x, height, camera->lookAt.z, &gCameraTargetScreenX,
                             &gCameraTargetScreenY, &gCameraTargetDepth);
    z = gCameraTargetDepth;
    x = ((s32)gCameraTargetScreenX < (s32)gViews[camera->viewIndex].left) ? (s32)gViews[camera->viewIndex].left
        : (((s32)gViews[camera->viewIndex].right < (s32)gCameraTargetScreenX) ? (s32)gViews[camera->viewIndex].right
             : (s32)gCameraTargetScreenX);
    y = ((s32)gCameraTargetScreenY < (s32)gViews[camera->viewIndex].top) ? (s32)gViews[camera->viewIndex].top
        : (((s32)gViews[camera->viewIndex].bottom < (s32)gCameraTargetScreenY) ? (s32)gViews[camera->viewIndex].bottom
             : (s32)gCameraTargetScreenY);
    if (((f32)x < gViews[camera->viewIndex].left) || (gViews[camera->viewIndex].right <= (f32)x) ||
         ((f32)y < gViews[camera->viewIndex].top) || (gViews[camera->viewIndex].bottom <= (f32)y)) {
        camera->sideHitsClear = 1;
        camera->depthRowValid = 0;
        return;
    }
    camera->depthRowValid = 1;
    camera->depthRow = y;
    camera_scan_depth(camera, x, y, z);
    target = camera->position;
    camera_get_swing_angle(camera, &camera->swingAngle, &height_offset);
    if (fabsf(camera->swingAngle) > 3.0f) {
        vector_rotate_about_point(&target.x, &camera->lookAt.x, camera->swingAngle, &target.x);
        {
            f32 rate;
            f32 limit;

            rate = 6.0f;
            limit = 8.0f;
            if (*camera->controller & 3) {
                rate *= 1.2f;
                limit *= 1.2f;
            }
            math_spring_to_target(&camera->position.x, target.x, &camera->swingVelocity.x, rate, limit,
                                  camera->timeStep);
            math_spring_to_target(&camera->position.y, target.y, &camera->swingVelocity.y, rate, limit,
                                  camera->timeStep);
            math_spring_to_target(&camera->position.z, target.z, &camera->swingVelocity.z, rate, limit,
                                  camera->timeStep);
            camera->sideHitsClear = 0;
        }
    } else {
        camera->sideHitsClear = 1;
    }
    if (0.0f != height_offset) {
        camera->position.y -= height_offset;
    }
    if (camera->specialMoveFlags == 1) {
        camera->specialMoveFlags = 0;
    }
    camera->unk_698 = 0;
}

void camera_update_obstacle_scan(Camera *camera) {
    Camera *base;
    s32 state;
    s32 flags;

    base = camera;
    state = base->movementMode;
    if ((state & ~0x100) && (gPaused == 0) && (gCutsceneIsGeneric == 0)) {
        if (state != 0x40) {
            flags = base->availableModes;
            if ((flags & 8) && !(flags & 0x200) && (base->snapUpdates == 0)) {
                flags = base->specialFlags;
                if (!(flags & 0x80) && !(flags & 0x40)) {
                    camera_swing_past_obstacle((Game157840Owner *)camera);
                    return;
                }
            }
        }
        base->sideHitsClear = 1;
        base->clearDepthFrames = 2;
        base->blockedTicksLeft = 0x3C;
    }
}
s32 camera_depth_hit_test(void *, u8 *, s32, s32, s32, s32);

void camera_scan_depth(Game157840Owner *camera, s32 x, s32 y, s32 z) {
    s16 radius;
    s32 depths[640];
    s32 index;
    Game157840Record *record;
    s32 targetY;
    u16 packed;
    s32 start;
    s32 hit;

    record = &gCameraDepthScanSettings[camera->viewIndex][camera->distancePreset];
    radius = record->unk_00;
    targetY = record->unk_02;
    camera->depthScanRadius += ((f32)radius - camera->depthScanRadius) * 0.05f;
    radius = (s16)camera->depthScanRadius + 0.5f;
    camera->unk_610 += ((f32)targetY - camera->unk_610) * 0.05f;
    start = radius / 4;
    for (index = start; index < radius; index++) {
        if (gViews[camera->viewIndex].left < (f32)(x - index)) {
            packed = camera->rowDepths[x - index];
            {
                DepthEncoding *entry = &gDepthEncodings[packed >> 13];

                depths[radius - index] = z - ((u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3);
                hit = camera_depth_hit_test(camera, &gCameraDepthHits[camera->viewIndex].slots[0].state,
                                            depths[radius - index], index,
                                    radius * 3 / 4, 0);
            }
            if (hit != 0) {
                index = radius;
            }
        }
    }
    for (index = start; index < radius; index++) {
        if ((f32)(x + index) < gViews[camera->viewIndex].right) {
            packed = camera->rowDepths[x + index];
            {
                DepthEncoding *entry = &gDepthEncodings[packed >> 13];

                depths[index + radius] = z - ((u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3);
                hit = camera_depth_hit_test(camera, &gCameraDepthHits[camera->viewIndex].slots[1].state,
                                            depths[index + radius], index,
                                    radius * 3 / 4, 0);
            }
            if (hit != 0) {
                index = radius;
            }
        }
    }
}

s32 camera_clear_depth(Camera *camera) {
    if (camera->clearDepthFrames != 0) {
        s32 i;

        camera->sideHitsClear = 1;
        for (i = 0; i < gViews[camera->viewIndex].width; i++) {
            camera->rowDepths[i] = 0xFFFC;
        }
        camera->depthScanRadius = 0.0f;
        camera->clearDepthFrames -= 1;
        return 1;
    }
    return 0;
}
void camera_depth_hit_store(void *slot, s32 offset, s32 depthDelta) {
    ((Game1512B730Slot *)slot)->unk_02 = ((Game1512B730Slot *)slot)->unk_01;
    if (((Game1512B730Slot *)slot)->value < offset) {
        ((Game1512B730Slot *)slot)->unk_01 = 0U;
    } else {
        ((Game1512B730Slot *)slot)->unk_01 = 1U;
    }
    ((Game1512B730Slot *)slot)->unk_08 = depthDelta;
    ((Game1512B730Slot *)slot)->value = offset;
}

s32 camera_depth_hit_test(void *camera, u8 *slot, s32 depthDelta, s32 offset, s32 boundary, s32 alternateThreshold) {
    s16 threshold;

    if (alternateThreshold == 0) {
        threshold = gCameraDepthScanSettings[((Game157840Owner *)camera)->viewIndex]
                    [((Game157840Owner *)camera)->distancePreset].unk_04;
    } else {
        threshold = gCameraDepthScanSettings[((Game157840Owner *)camera)->viewIndex]
                    [((Game157840Owner *)camera)->distancePreset].unk_06;
    }
    if (((Game157840Owner *)camera)->unk_084 & 0x8000) {
        threshold *= 2;
    }
    if ((threshold < depthDelta) && (offset < boundary)) {
        slot[0] = 2;
        camera_depth_hit_store(slot, offset, depthDelta);
        return 1;
    }
    if ((threshold < depthDelta) && (boundary < offset)) {
        slot[0] = 1;
        camera_depth_hit_store(slot, offset, depthDelta);
        return 1;
    }
    slot[1] = 0;
    slot[0] = 0;
    ((Game1512B730Slot *)slot)->unk_08 = 0xFFFC;
    return 0;
}

s32 camera_get_swing_angle(Game157840Owner *camera, f32 *angleOut, f32 *heightOffsetOut) {
    s32 result;
    u8 first;
    u8 second;
    u8 third;
    u8 fourth;
    f32 low;
    f32 high;

    result = 0;
    first = gCameraDepthHits[camera->viewIndex].slots[0].state;
    second = gCameraDepthHits[camera->viewIndex].slots[1].state;
    third = gCameraDepthHits[camera->viewIndex].slots[2].state;
    fourth = gCameraDepthHits[camera->viewIndex].slots[3].state;
    low = (f32)gCameraDepthHits[camera->viewIndex].slots[0].value + 1.0f;
    high = (f32)gCameraDepthHits[camera->viewIndex].slots[1].value + 1.0f;
    if ((first == 2) && (second != 2)) {
        gCameraDepthHits[camera->viewIndex].side = 0;
    } else if ((first != 2) && (second == 2)) {
        gCameraDepthHits[camera->viewIndex].side = 1;
    }
    if ((third == 2) && (fourth != 2)) {
        gCameraDepthHits[camera->viewIndex].side = 2;
    } else if ((third != 2) && (fourth == 2)) {
        gCameraDepthHits[camera->viewIndex].side = 3;
    }
    if ((first == 2) || (second == 2)) {
        f32 base = (f32)(gCameraDepthScanSettings[camera->viewIndex][camera->distancePreset].unk_00 + 1);
        if ((first == 2) && (second == 2)) {
            if (camera->actor->unk_AD != 1) {
                if (camera->unk_3D4->unk_120 == 0) {
                    camera->blockedTicksLeft -= gFrameTicks;
                    if (camera->blockedTicksLeft < 0) {
                        camera->blockedTicksLeft = 0;
                    }
                }
            }
            if (camera->movementMode != 0x80) {
                camera->closeUpTicks = 0x1E;
            }
            if (gCameraDepthHits[camera->viewIndex].slots[1].value <
                gCameraDepthHits[camera->viewIndex].slots[0].value) {
                *angleOut = base - low;
            } else if (gCameraDepthHits[camera->viewIndex].slots[0].value <
                gCameraDepthHits[camera->viewIndex].slots[1].value) {
                *angleOut = high - base;
            } else if (gCameraDepthHits[camera->viewIndex].side == 0) {
                *angleOut = base - low;
            } else {
                *angleOut = high - base;
            }
        } else {
            camera->closeUpTicks = 0;
            camera->blockedTicksLeft = 0x3C;
            if (gCameraDepthHits[camera->viewIndex].slots[0].state == 2) {
                // RULE-EXCEPTION: redundant test, the reference tests snapUpdates (0x1512B96C lbu $t9,0x23C($a0); 0x1512B970 beql $t9,$zero) and both arms compute base - (value + 1.0f); one plain assignment scores 6588 with an 8-byte frame
                if (camera->snapUpdates != 0) {
                    *angleOut = base - ((f32)gCameraDepthHits[camera->viewIndex].slots[0].value + 1.0f);
                } else {
                    *angleOut = base - ((f32)gCameraDepthHits[camera->viewIndex].slots[0].value + 1.0f);
                }
            // RULE-EXCEPTION: redundant test, the reference tests snapUpdates again (0x1512B9B8 lbu $t8,0x23C($a0); 0x1512B9BC beql $t8,$zero) and both arms compute (value + 1.0f) - base; a plain else scores 2620
            } else if (camera->snapUpdates != 0) {
                *angleOut = ((f32)gCameraDepthHits[camera->viewIndex].slots[1].value + 1.0f) - base;
            } else {
                *angleOut = ((f32)gCameraDepthHits[camera->viewIndex].slots[1].value + 1.0f) - base;
            }
        }
        result = 1;
        camera->slackenFactor = 0.005f;
    } else {
        gCameraDepthHits[camera->viewIndex].slots[0].state = 4;
        gCameraDepthHits[camera->viewIndex].slots[1].state = 4;
        *angleOut = *angleOut - *angleOut * 0.1f;
        camera->blockedTicksLeft = 0x3C;
    }
    if (camera->closeUpTicks != 0) {
        camera->closeUpTicks -= gFrameTicks;
        if (camera->closeUpTicks < 0) {
            camera->closeUpTicks = 0;
        }
        if (camera->distanceBeforeCloseUp == -1.0f) {
            camera->distanceBeforeCloseUp = camera->targetDistance;
            camera->heightBeforeCloseUp = camera->targetHeight;
            camera->targetDistance = 150.0f;
            camera->targetHeight = 275.0f;
        }
    } else if (camera->distanceBeforeCloseUp != -1.0f) {
        camera->targetDistance = camera->distanceBeforeCloseUp;
        camera->targetHeight = camera->heightBeforeCloseUp;
        camera->distanceBeforeCloseUp = -1.0f;
        camera->heightBeforeCloseUp = -1.0f;
    }
    return result;
}

typedef struct Game1512BB10Probe {
    s32 type;
    u8 pad04[0x10];
    f32 x;
    f32 y;
    f32 z;
    f32 yVelocity;
    u8 pad24[4];
    f32 heightAboveGround;
    u8 pad2C[0x14];
    f32 yaw;
    u8 pad44[0x13C];
    f32 floor180;
    u8 pad184[4];
    s32 groundTriangle;
    u8 pad18C[0x18C];
    Camera *owner;
    u8 pad31C[0x10];
} Game1512BB10Probe;

void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
void camera_update_special_flags(u8 *);
s32 actor_collide_with_triangles(f32, f32, f32, void *, s32, s32);

void camera_resolve_collision(Camera *camera) {
    s32 savedPushTest;
    s32 flag;
    Game1512BB10Probe probe;
    s32 flags;
    s32 savedLayer2;
    s32 savedLayer1;
    s32 savedSkipMoveLimit;

    flags = camera->availableModes;
    flag = 0;
    if (!(flags & 0x40000) && (camera->actorExtension->climbZone == 0) &&
        camera->movementMode != 0x40 && !(flags & 0x80) && !(flags & 0x200)) {
        savedLayer2 = gCollisionLayerEnabled[2];
        savedLayer1 = gCollisionLayerEnabled[1];
        flags = camera->specialFlags;
        if (flags & 0x800) {
            camera->unk_94C = 20.0f;
            camera->unk_950 = 40.0f;
        } else if (flags & 0x10) {
            camera->unk_94C = 20.0f;
            camera->unk_950 = 72.0f;
        } else if (camera->targetDistance > 580.0f) {
            camera->unk_94C = 70.0f;
            camera->unk_950 = 140.0f;
        } else if (gLevel == LEVEL_W1_ROCK_SOLID && camera->actorContext == 3) {
            flag = 1;
            camera->unk_94C = 20.0f;
            camera->unk_950 = 50.0f;
        } else {
            if ((camera->aiming != 0 && camera->aiming != 1 && camera->aiming != 3) ||
                (camera->actor->unk102 != 0 &&
                 (camera->actor->x_position != camera->previousActorPosition.x ||
                  camera->actor->z_position != camera->previousActorPosition.z)) ||
                camera->actorExtension->strafing != 0) {
                camera->unk_94C = 20.0f;
                camera->unk_950 = 20.0f;
            } else if (camera->actor->unk102 != 0) {
                flag = 1;
                camera->unk_94C = 25.0f;
                camera->unk_950 = 30.0f;
            } else {
                camera->unk_94C = 30.0f;
                camera->unk_950 = 60.0f;
            }
        }
        if (camera->snapUpdates != 0) {
            camera->unk_954 = 0.0f;
            camera->unk_95C = camera->unk_94C;
            camera->unk_958 = 0.0f;
            camera->unk_960 = camera->unk_950;
        } else {
            math_spring_to_target(&camera->unk_95C, camera->unk_94C, &camera->unk_954, 4.0f, 6.0f,
                          camera->timeStep);
            math_spring_to_target(&camera->unk_960, camera->unk_950, &camera->unk_958, 4.0f, 6.0f,
                          camera->timeStep);
        }
        probe.type = 0x2D;
        probe.owner = camera;
        probe.x = camera->position.x;
        if (camera->specialFlags & 0x800) {
            probe.y = camera->position.y + camera->verticalOffset;
        } else {
            probe.y = camera->position.y;
        }
        probe.z = camera->position.z;
        probe.groundTriangle = camera->floorTriangle;
        probe.heightAboveGround = probe.y - camera->baseY;
        probe.floor180 = camera->baseY;
        probe.yVelocity = 0.0f;
        probe.yaw = camera->yaw;
        if ((camera->availableModes & 0x80000000) || gLevel == LEVEL_W1_U_BEND) {
            gCollisionLayerEnabled[2] = 0;
        }
        if (camera->availableModes & 0x10000) {
            gCollisionLayerEnabled[1] = 0;
        }
        gCollisionBlockAllSlopes = 1;
        savedPushTest = gCollisionExtraPushTest;
        if (camera->actor->unk102 != 0) {
            gCollisionExtraPushTest = 1;
        } else {
            gCollisionExtraPushTest = 0;
        }
        savedSkipMoveLimit = gCollisionSkipMoveLimit;
        if (camera->snapUpdates != 0 || (camera->movementMode == 0x100 && flag == 0)) {
            gCollisionSkipMoveLimit = 1;
        } else {
            gCollisionSkipMoveLimit = 0;
        }
        flags = actor_collide_with_triangles(camera->previousPosition.x, camera->previousPosition.y, camera->previousPosition.z, &probe, 0, 0);
        gCollisionSkipMoveLimit = savedSkipMoveLimit;
        gCollisionBlockAllSlopes = 0;
        gCollisionExtraPushTest = savedPushTest;
        gCollisionLayerEnabled[2] = savedLayer2;
        gCollisionLayerEnabled[1] = savedLayer1;
        if (flags != 0) {
            camera->collisionFree = 0;
            camera->slackenFactor = 0.005f;
        } else {
            camera->collisionFree = 1;
            camera->slackenFactor += (1.0f - camera->slackenFactor) * 0.1f;
        }
        camera->position.x = probe.x;
        if (camera->movementMode != 0x100) {
            if (camera->specialFlags & 0x800) {
                camera->position.y = probe.y - camera->verticalOffset;
            } else {
                camera->position.y = probe.y;
            }
        }
        camera->position.z = probe.z;
        if (gLevel != LEVEL_W2_LIFTTUNNEL && flags != 0 && camera->movementMode != 0x100) {
            f32 height;
            collision_query_ground_with_fallback_mode(NULL, NULL, &height, NULL, NULL, NULL, camera->position.x,
                                            camera->position.y,
                          camera->position.z, camera->previousPosition.y, 0, NULL, -10000.0f,
                          camera->position.y, 1);
            if (camera->position.y < height + 40.0f) {
                camera->position.y = height + 40.0f;
            }
        }
    } else {
        camera->collisionFree = 1;
    }
    camera_update_special_flags((u8 *)camera);
}
void camera_update_distance(u8 *);
void camera_ease_control_yaw(Camera *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void camera_update_control_yaw(Camera *camera) {
    f32 dz;
    f32 distanceXZ;
    f32 dx;
    f32 turnUnits;
    s32 movementMode;

    if (camera->relativeYaw < 180.0f) {
        turnUnits = 2.0f;
    } else {
        turnUnits = -2.0f;
    }
    movementMode = camera->movementMode;
    if ((movementMode != 0x80) && (movementMode != 0x40)) {
        dx = camera->position.x - camera->lookAt.x;
        dz = camera->position.z - camera->lookAt.z;
        distanceXZ = sqrtf((dx * dx) + (dz * dz));
        camera->distance = distanceXZ;
        if (distanceXZ < 42.0f) {
            camera->controlYaw = camera->yaw - 45.0f * turnUnits;
            camera->controlYawFraction = 0.0f;
            camera_update_distance((u8 *)camera);
            camera->specialMoveFlags |= 2;
        }
    }
    camera_ease_control_yaw(camera);
}
f32 math_angle_difference(f32, f32);                        /* extern */

void camera_ease_control_yaw(Camera *camera) {
    f32 fractionOrDelta;

    camera->controlYawFraction = (camera->controlYawFraction + 0.006f);
    fractionOrDelta = camera->controlYawFraction;
    if (fractionOrDelta > 1.0f) {
        camera->controlYawFraction = 1.0f;
    } else {
        camera->controlYawFraction = fractionOrDelta;
    }
    if (camera->controlYawFraction == 1.0f) {
        camera->controlYaw = (f32) 999.0f;
        camera->specialMoveFlags = (camera->specialMoveFlags & ~2);
        return;
    }
    fractionOrDelta = math_angle_difference(camera->controlYaw,
                            camera->yaw);
    camera->controlYaw =
        camera->controlYaw + (fractionOrDelta * camera->controlYawFraction);
}
void camera_before_swim_mode_noop(s32 camera) {

}
typedef union GameC20CVector {
    f32 value[3];
    u32 bits[3];
} GameC20CVector;

typedef struct GameC20CActor {
    u8 pad0[0x2A4];
    GameC20CVector previous;
    u8 pad2B0[0x48];
    GameC20CVector current;
    u8 pad304[0x78];
    f32 fallback_angle;
    u8 pad380[0x5B0];
    f32 angle;
    u8 pad934[4];
    f32 radius;
    GameC20CVector anchor;
    u8 pending;
} GameC20CActor;

void math_wrap_degrees_in_place(f32 *);
void vector_scale(void *, f32, void *);
void vector_get_direction(void *, void *, void *);
void vector_rotate_about_point(f32 *, f32 *, f32, f32 *);

void camera_apply_keep_out(GameC20CActor *camera) {

    if (camera->pending) {
        f32 distance;
        GameC20CVector point;
        GameC20CVector direction;
        GameC20CVector unused;
        f32 delta;
        GameC20CVector previous;
        f32 opposite;

        distance = sqrtf((camera->current.value[2] - camera->anchor.value[2])
                         * (camera->current.value[2] - camera->anchor.value[2])
                         + (camera->current.value[0] - camera->anchor.value[0])
                         * (camera->current.value[0] - camera->anchor.value[0]));
        point = camera->current;
        if (distance < camera->radius) {
            f32 angle;

            previous = camera->previous;
            previous.value[1] = 0.0f;
            point.value[1] = 0.0f;
            camera->anchor.value[1] = 0.0f;
            vector_get_direction(&camera->anchor, &point, &direction);
            opposite = vector_get_yaw_degrees(direction.value) - 180.0f;
            math_wrap_degrees_in_place(&opposite);
            vector_get_direction(&previous, &point, &unused);
            vector_scale(&direction, camera->radius, &direction);
            point.value[0] = direction.value[0] + camera->anchor.value[0];
            point.value[1] = 0.0f;
            point.value[2] = direction.value[2] + camera->anchor.value[2];
            distance = sqrtf((previous.value[2] - point.value[2]) * (previous.value[2] - point.value[2]) +
                             (previous.value[0] - point.value[0]) * (previous.value[0] - point.value[0]));
            vector_subtract(&point, &previous, &direction);
            angle = vector_get_yaw_degrees(direction.value);
            math_wrap_degrees_in_place(&angle);
            camera->angle = angle;
            delta = math_angle_difference(opposite, angle);
            if (fabsf(delta) < 35.0f) {
                if (delta <= 0.0f) {
                    delta = 5.0f;
                } else {
                    delta = -5.0f;
                }
                vector_rotate_about_point(point.value, camera->anchor.value, delta, point.value);
            }
            gCameraKeepOutDistance = distance;
            point.value[1] = camera->current.value[1];
            camera->current = point;
        } else {
            gCameraKeepOutDistance = 0.0f;
            camera->angle = camera->fallback_angle;
        }
    } else {
        gCameraKeepOutDistance = 0.0f;
        camera->angle = 0.0f;
    }
    camera->pending = 0;
}

s32 camera_distance_timer_stub(s32 cameraAddress) {
    return 1;
}

#include "types.h"
#include "PR/mbi.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/rendering/level_fog.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

typedef struct FogPreset {
    u8 color[4];
    u16 fogStart;
    u16 secondaryStart;
    u16 fogEnd;
    u16 secondaryEnd;
    s16 nearPlane;
    s16 farPlane;
} FogPreset;

void fog_blend_presets(s32, s32, s32, s32, s32);
extern FogPreset gFogPresets[];

void fog_init_level(s32 level) {
    s8 fogPreset;

    if ((gSceneHeader->fogSecondaryStart == gSceneHeader->fogSecondaryEnd) && (gSceneHeader->fogSecondaryStart == 0)) {
        gSceneHeader->fogSecondaryEnd = 0x64;
    }
    gFogPresets[0].color[0] = gSceneHeader->fogColor[0];
    gFogPresets[0].color[1] = gSceneHeader->fogColor[1];
    gFogPresets[0].color[2] = gSceneHeader->fogColor[2];
    gFogPresets[0].color[3] = gSceneHeader->fogColor[3];
    gFogPresets[0].fogStart = gSceneHeader->fogStart;
    gFogPresets[0].secondaryStart = gSceneHeader->fogSecondaryStart;
    gFogPresets[0].fogEnd = gSceneHeader->fogEnd;
    gFogPresets[0].secondaryEnd = gSceneHeader->fogSecondaryEnd;
    gFogPresets[0].nearPlane = gSceneHeader->nearPlane;
    gFogPresets[0].farPlane = gSceneHeader->farPlane;
    if (gSceneHeader->fogPreset != -1) {
        gFogUsesPreset = 1;
        fogPreset = gSceneHeader->fogPreset;
        fog_blend_presets((s32)fogPreset, (s32)fogPreset, level, 0, -1);
        return;
    }
    gFogUsesPreset = 0;
    fog_blend_presets(0, 0, level, 0, -1);
}

// RULE-EXCEPTION: unreachable tail after the return (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test,
// branch or second return here, so the tail and its test are invented. The only trace is 0x151733DC jr $ra with
// `or $v0,$a0,$zero` in its delay slot, which at -g3 was reproduced only by forms whose final return is unreachable.
// Other forms (a return inside the `if`, a dead switch or loop, a constant test) also score 0; plain `return arg0;`
// scores 60.
Gfx *fog_display_list_passthrough(Gfx *arg0, s32 arg1) {
    return arg0;
    if (arg1) {
    }
    return arg0;
}

s8 fog_get_scene_preset(s32);

void fog_blend_presets(s32 firstPreset, s32 secondPreset, s32 level, s32 fraction, s32 outputPreset) {
    s32 i = 0;
    s32 *index;
    FogPreset *out;
    s16 from;
    s32 j;
    s16 to;
    u16 *outFogStart;
    u16 *outSecondaryStart;
    u16 *outFogEnd;
    u16 *outSecondaryEnd;
    s16 *outNearPlane;
    s16 *outFarPlane;
    s32 startColor;
    s32 endColor;

    gFogBlendFraction = fraction;
    if (outputPreset == -1) {
        out = (FogPreset *)gFogColor;
        outFogStart = &gFogStart;
        outSecondaryStart = &gFogSecondaryStart;
        outFogEnd = &gFogEnd;
        outSecondaryEnd = &gFogSecondaryEnd;
        outNearPlane = &gFogNearPlane;
        outFarPlane = &gFogFarPlane;
    } else {
        out = &gFogPresets[outputPreset];
        outFogStart = &out->fogStart;
        outSecondaryStart = &out->secondaryStart;
        outFogEnd = &out->fogEnd;
        outSecondaryEnd = &out->secondaryEnd;
        outNearPlane = &out->nearPlane;
        outFarPlane = &out->farPlane;
    }
    while (i < 2) {
        if (i == 0) {
            index = &firstPreset;
        } else {
            index = &secondPreset;
        }
        switch (*index) {
        case 0x7C:
            *index = 1;
            break;
        case 0x7D:
            *index = 2;
            break;
        case 0x7E:
            *index = fog_get_scene_preset(level);
            break;
        case 0x7F:
            *index = 2;
            break;
        }
        i++;
    }
    for (j = 0; j < 4; j++) {
        startColor = gFogPresets[firstPreset].color[j];
        endColor = gFogPresets[secondPreset].color[j];
        out->color[j] = (endColor - startColor) * fraction / 4096 + startColor;
    }
    *outFogStart = (gFogPresets[secondPreset].fogStart - gFogPresets[firstPreset].fogStart) * fraction / 4096 +
        gFogPresets[firstPreset].fogStart;
    *outSecondaryStart =
        (gFogPresets[secondPreset].secondaryStart - gFogPresets[firstPreset].secondaryStart) * fraction / 4096 +
        gFogPresets[firstPreset].secondaryStart;
    *outFogEnd = (gFogPresets[secondPreset].fogEnd - gFogPresets[firstPreset].fogEnd) * fraction / 4096 +
        gFogPresets[firstPreset].fogEnd;
    *outSecondaryEnd =
        (gFogPresets[secondPreset].secondaryEnd - gFogPresets[firstPreset].secondaryEnd) * fraction / 4096 +
        gFogPresets[firstPreset].secondaryEnd;
    if (gFogPresets[firstPreset].nearPlane == -1) {
        from = gSceneHeader->nearPlane;
    } else {
        from = gFogPresets[firstPreset].nearPlane;
    }
    if (gFogPresets[secondPreset].nearPlane == -1) {
        to = gSceneHeader->nearPlane;
    } else {
        to = gFogPresets[secondPreset].nearPlane;
    }
    *outNearPlane = (to - from) * fraction / 4096 + from;
    if (gFogPresets[firstPreset].farPlane == -1) {
        from = gSceneHeader->farPlane;
    } else {
        from = gFogPresets[firstPreset].farPlane;
    }
    if (gFogPresets[secondPreset].farPlane == -1) {
        to = gSceneHeader->farPlane;
    } else {
        to = gFogPresets[secondPreset].farPlane;
    }
    *outFarPlane = (to - from) * fraction / 4096 + from;
}


void fog_update_sky_color(s32 level) {
    if (gSceneHeader->fogPreset == -1) {
        if (gCameras->specialFlags & 1) {
            fog_blend_presets(6, 6, level, 0, -1);
            gSkyFillColor[0] = gFogColor[0];
            gSkyFillColor[1] = gFogColor[1];
            gSkyFillColor[2] = gFogColor[2];
            return;
        }
        fog_blend_presets(0, 0, level, 0, -1);
        gSkyFillColor[0] = gSceneHeader->color[0];
        gSkyFillColor[1] = gSceneHeader->color[1];
        gSkyFillColor[2] = gSceneHeader->color[2];
    }
}

s8 fog_get_scene_preset(s32 arg0) {
    return gSceneHeader->fogPreset;
}

/*
 * This unit's complete .data section, 0x8008CC70-0x8008CD00: the nine output
 * settings fog_blend_presets interpolates between (entry 0 is the live copy
 * fog_init_level fills from the scene).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
FogPreset gFogPresets[] = {
    { { 0, 0, 0, 0 }, 0, 0, 0, 0, 0, 0 },
    { { 8, 7, 37, 0 }, 821, 943, 1041, 948, 100, 17602 },
    { { 255, 52, 0, 0 }, 935, 943, 1075, 948, 100, 17602 },
    { { 0, 0, 0, 0 }, 1200, 3943, 20300, 30948, 100, 17602 },
    { { 0, 0, 0, 0 }, 0, 943, 0, 948, 0, 0 },
    { { 0, 0, 0, 0 }, 0, 943, 0, 948, 0, 0 },
    { { 13, 40, 3, 0 }, 952, 956, 1000, 993, 100, 6962 },
    { { 119, 158, 255, 0 }, 976, 943, 1024, 948, 100, 10738 },
    { { 225, 231, 255, 0 }, 886, 943, 1070, 948, 100, 9816 },
};

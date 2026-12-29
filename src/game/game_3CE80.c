#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3CE80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

typedef struct {
    u8 pad0[0x28];
    s16 field_28;
    s16 field_2A;
    s16 field_2C;
    s16 field_2E;
    s8 field_30;
} Game3CE80Object;


void cog_land_drip_emitter_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Game3CE80Object *temp_v0;

    temp_v0 = timer_callback_object_create_without_draw_callback((s16)((random_u32() & 0x7F) + 0xA), 1, -1, 1, 0, 0xA, 0xFF, 0);
    if (temp_v0 != 0) {
        temp_v0->field_28 = (s16)arg0;
        temp_v0->field_2A = (s16)arg1;
        temp_v0->field_2C = (s16)arg2;
        temp_v0->field_2E = (s16)arg3;
        temp_v0->field_30 = (s8)arg4;
    }
}
typedef struct {
    f32 topX, topY, topZ, bottomX, bottomY, bottomZ;
} CogLandRopeEnds;

/* The upper and lower end of five hanging lines, which level_w1_cog_land_init copies one by one into the request it
 * passes to climb_rope_create (the fourth is copied and not passed on).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const CogLandRopeEnds gCogLandRope1 = { -2544.0f, 2426.0f, 2213.0f, -2544.0f, 1144.0f, 2213.0f };
const CogLandRopeEnds gCogLandRope2 = { -1987.0f, 1380.0f, 1904.0f, -1987.0f, 249.0f, 1904.0f };
const CogLandRopeEnds gCogLandRope3 = { -2162.0f, 534.0f, 1344.0f, -2162.0f, -645.0f, 1344.0f };
const CogLandRopeEnds gCogLandRope4 = { -2128.0f, -701.0f, 2129.0f, -2128.0f, -1545.0f, 2129.0f };
const CogLandRopeEnds gCogLandRope5 = { -2893.0f, 2648.0f, 2174.0f, -2893.0f, 2111.0f, 2174.0f };

typedef struct {
    u8 id, unk_1[3];
    CogLandRopeEnds bounds;
    f32 height;
    u8 unk_20, unk_21[3];
} CogLandRopeRequest;

void *climb_rope_create(CogLandRopeRequest *, void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void level_w1_cog_land_init(void) {
    CogLandRopeRequest descriptor;

    descriptor.unk_20 = 0;
    descriptor.bounds = gCogLandRope1;
    descriptor.id = 1;
    descriptor.height = fabsf(descriptor.bounds.topY - descriptor.bounds.bottomY);
    climb_rope_create(&descriptor, 0);
    descriptor.bounds = gCogLandRope2;
    descriptor.id = 2;
    descriptor.height = fabsf(descriptor.bounds.topY - descriptor.bounds.bottomY);
    climb_rope_create(&descriptor, 0);
    descriptor.bounds = gCogLandRope3;
    descriptor.id = 3;
    descriptor.height = fabsf(descriptor.bounds.topY - descriptor.bounds.bottomY);
    climb_rope_create(&descriptor, 0);
    descriptor.bounds = gCogLandRope4;
    descriptor.id = 4;
    descriptor.height = fabsf(descriptor.bounds.topY - descriptor.bounds.bottomY);
    descriptor.bounds = gCogLandRope5;
    descriptor.id = 5;
    descriptor.height = fabsf(descriptor.bounds.topY - descriptor.bounds.bottomY);
    climb_rope_create(&descriptor, 0);
    cog_land_drip_emitter_create(-0x6E7, -0x46A, 0x421, -0x648, 1);
    cog_land_drip_emitter_create(-0xA71, 0x71B, 0x82B, -0x602, 2);
    cog_land_drip_emitter_create(-0x870, 0x36E, 0x4E1, -0x602, 2);
    cog_land_drip_emitter_create(-0xBD5, 0x3F1, 0x659, -0x602, 2);
    cog_land_drip_emitter_create(-0xE6B, -0x263, -0x427, -0x647, 1);
    D_800DCDA4 = gAmbientLightColor[0];
    D_800DCDA8 = gAmbientLightColor[1];
    D_800DCDAC = gAmbientLightColor[2];
    D_800DCDB0 = gDirectionalAmbientColor[0];
    D_800DCDB4 = gDirectionalAmbientColor[1];
    D_800DCDB8 = gDirectionalAmbientColor[2];
    D_800DCDBC = gDirectionalLightAmount;
    D_800DCDC0 = gDirectionalAmbientAmount;
}

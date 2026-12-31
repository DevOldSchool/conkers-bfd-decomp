#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_bronto_cavern.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

typedef struct Game3C3D0Spark {
    f32 x;
    f32 y;
    f32 size;
    f32 z;
} Game3C3D0Spark;

void *memcpy(void *, const void *, u32);
void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_bronto_cavern_init(void) {
    TimedEffect *result;
    Game3C3D0Spark spark;

    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[8], 1, -1, 0, 0, 0, -8);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[8], 1, -1, 0, 1, 0, -8);
    spark.x = 9776.0f;
    spark.y = -1770.0f;
    spark.z = -1278.0f;
    spark.size = 400.0f;
    result = timer_callback_object_create_without_draw_callback(random_u32() % 51U + 25, 5, -1, 1, 0, 0x10, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &spark, 0x10);
    }
    spark.x = 7207.0f;
    spark.y = -1412.0f;
    spark.z = -1733.0f;
    result = timer_callback_object_create_without_draw_callback(random_u32() % 51U + 25, 5, -1, 1, 0, 0x10, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &spark, 0x10);
    }
    spark.y = 1412.0f;
    result = timer_callback_object_create_without_draw_callback(random_u32() % 51U + 25, 5, -1, 1, 0, 0x10, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &spark, 0x10);
    }
    spark.x = 9776.0f;
    spark.y = 1770.0f;
    spark.z = -1278.0f;
    result = timer_callback_object_create_without_draw_callback(random_u32() % 51U + 25, 5, -1, 1, 0, 0x10, 0xFF, 0);
    if (result != NULL) {
        memcpy(result + 1, &spark, 0x10);
    }
    gZoneAmbientRed = gAmbientLightColor[0];
    gZoneAmbientGreen = gAmbientLightColor[1];
    gZoneAmbientBlue = gAmbientLightColor[2];
    gZoneAmbientPhase = 0.0f;
}

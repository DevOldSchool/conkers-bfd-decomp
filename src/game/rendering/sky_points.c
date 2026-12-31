#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/sky_points.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct SkyPointCommand {
    u32 high;
    u32 low;
} SkyPointCommand;

void sky_build_view_matrix(s32, void *, f32, f32, f32);
SkyPointCommand *sky_fill_rect(SkyPointCommand *, s32, s32, s32, s32, s32, s32, u8);
void sky_emit_visible_points(void *, f32 *);

typedef struct {
    u8 pad[8];
    f32 matrix[16];
} Game126F60Matrix;

void sky_draw_points(SkyPointCommand *gdl, s32 arg1, s32 arg2, s32 arg3,
                   f32 pitch, f32 yaw, f32 roll) {
    f32 matrix[16];

    sky_build_view_matrix(gViewCurrent, matrix, pitch, yaw, roll);
    gdl = sky_fill_rect(
        gdl,
        (s32)gViews[gViewCurrent].left,
        (s32)gViews[gViewCurrent].top,
        (s32)(gViews[gViewCurrent].right - 1.0f),
        (s32)gViews[gViewCurrent].bottom, 0, 0, 0);
    { SkyPointCommand *command = gdl++; command->high = 0xE7000000; command->low = 0; }
    { SkyPointCommand *command = gdl++; command->high = 0xEF002C0F; command->low = 0x0F0A4004; }
    { SkyPointCommand *command = gdl++; command->high = 0xFC357E6A; command->low = -1; }
    sky_emit_visible_points(gdl, matrix);
}

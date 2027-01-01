#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/screen/white_overlay.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game1A0420Command {
    u32 word0;
    u32 word1;
} Game1A0420Command;


Game1A0420Command *white_overlay_draw(Game1A0420Command *cursor) {
    s32 alpha = gWhiteOverlayAlpha;

    if (alpha != 0) {
        gSPClearGeometryMode(cursor++, G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
        gSPSetGeometryMode(cursor++, G_SHADING_SMOOTH | G_SHADE);
        gDPPipeSync(cursor++);
        gDPSetCycleType(cursor++, G_CYC_1CYCLE);
        gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
        gDPSetRenderMode(cursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetTexturePersp(cursor++, G_TP_NONE);
        gDPSetTextureLOD(cursor++, G_TL_TILE);
        gDPSetCombineMode(cursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        {
            Game1A0420Command *fill = cursor++;

            fill->word0 = _SHIFTL(G_FILLRECT, 24, 8) | _SHIFTL(gViews->bottom, 2, 10) | _SHIFTL(gViews->right, 14, 10);
            fill->word1 = _SHIFTL(gViews->top, 2, 10) | _SHIFTL(gViews->left, 14, 10);
        }
    }
    return cursor;
}

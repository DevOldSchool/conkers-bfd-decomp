#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F4B20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */


s32 func_150C7670(void *arg0) {
    {
        f32 range = (f32)(*(LightEffect **)((ModelEffect *)arg0 + 1))->light->range;
        ((ModelEffect *)arg0)->alpha = (u32)(range * 2.2970002f);
    }
    return 1;
}
void *func_10022EC0(void *, const void *, u32);

s32 func_150C773C(void *arg0, s32 arg1) {
    func_10022EC0(arg0, &D_80089470, sizeof(Mtx));
    return 1;
}

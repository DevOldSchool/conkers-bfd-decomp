#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_32F10.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

typedef void (*Game32F10Callback)(void *);

/*
 * This unit's .data section, 0x80082B40-0x80082BAC plus end-of-object padding to 0x80082BB0:
 * the scene callbacks func_15005A60 calls by D_800B0DF0->cameraInitCallback (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game32F10Callback D_80082B40[] = {
    NULL, (Game32F10Callback)func_15005AB0, (Game32F10Callback)func_15005AF0,
    (Game32F10Callback)func_15005B00, (Game32F10Callback)func_15005B10,
    (Game32F10Callback)func_15005B50, (Game32F10Callback)func_15005B60,
    (Game32F10Callback)func_15005B70, (Game32F10Callback)func_15005BD0, (Game32F10Callback)func_15005C30,
    (Game32F10Callback)func_15005C80, (Game32F10Callback)func_15005CF0, (Game32F10Callback)func_15005D00,
    (Game32F10Callback)func_15005D60, (Game32F10Callback)func_15005DA0,
    (Game32F10Callback)func_15005DB0, (Game32F10Callback)func_15005E30,
    (Game32F10Callback)func_15005E70, (Game32F10Callback)func_15005EA0,
    (Game32F10Callback)func_15005EE0, (Game32F10Callback)func_15005F20,
    (Game32F10Callback)func_15005F60, (Game32F10Callback)func_15005FA0, (Game32F10Callback)func_15005FB0,
    (Game32F10Callback)func_15006010, (Game32F10Callback)func_15006140,
    (Game32F10Callback)func_15006170,
};

void func_15005A60(void *arg0, s16 arg1) {
    u8 temp_v0;

    temp_v0 = D_800B0DF0->cameraInitCallback;
    if (temp_v0 != 0) {
        D_80082B40[temp_v0](arg0);
    }
}

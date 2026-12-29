#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_3930.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

void memory_set_limits(void) {
    if (gMemoryExpanded != 0) {
        gGraphicsOutputBuffer = 0x807F5000;
        gGraphicsOutputBufferEnd = 0x807FE000;
        D_8003809C = 0x807FE000;
        gHeapEnd = 0x807F5000;
        return;
    }
    gGraphicsOutputBuffer = 0x803F5000;
    gGraphicsOutputBufferEnd = 0x803FE000;
    D_8003809C = 0x803FE000;
    gHeapEnd = 0x803F5000;
}

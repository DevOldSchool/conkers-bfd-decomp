#ifndef CONKER_MAIN_VI_H
#define CONKER_MAIN_VI_H

#include "types.h"

/*
 * Globals of the VI manager, src/done/main/init_34E0.c. That unit cannot
 * include globals.h (see its hoist-externs note), so they are declared here
 * and globals.h includes this header.
 */
#include <PR/os_thread.h>
#include <PR/os_pi.h>

/* 0x230 bytes in the ROM: the context saves f0 to f31 as 32 doubles (sdc1 at 0x800073E8). The SDK's
 * OSThread is 0x1B0 bytes and matches only up to context.fp0: do not use its sizeof or fp2 to fp30. */
extern OSThread D_80036BA0;
extern u64 __osCurrentTime;
extern u32 __osBaseCounter;
extern u32 __osViIntrCount;

#endif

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

extern OSDevMgr D_8002AB70;
extern OSThread D_80036BA0;
extern u64 D_800429B0;
extern u32 D_800429B8;
extern u32 D_800429BC;

#endif

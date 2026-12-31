#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_38E0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_boundary_beta_comparison.md
 */

void hardware_init_register(void) {
    gHardwareInitRegister = (volatile u16 *)0xBC000C02;
    gHardwareInitValue = 0x4040;
    *(volatile s16 *)0xBC000C02 = 0x4040;
}
s32 hardware_probe_stub(void) {
    return 0;
}

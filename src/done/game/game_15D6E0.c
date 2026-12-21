#include "types.h"

/*
 * Reviewed source unit: src/game/game_15D6E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct {
    u8 pad_0[0xF];
    u8 field_F;
} Game15D6E0State;

extern Game15D6E0State *D_800B0DF0;

typedef void (*Game15D6E0Update)(void *);

void func_150C7770(void *);
void func_150AE5B0(void *);
void func_150C4BF0(void *);
void func_150EB1C0(void *);
void func_150BB700(void *);
void func_150C7E00(void *);
void func_150B67E0(void *);
void func_15100330(s32);
void func_150DF820(void *);
void func_150C7350(void *);
void func_15104520(void *);
void func_150E0D90(void *);
void func_150CEF10(void *);
void func_150DE310(s32);
void func_15103430(void *);
void func_150CF080(u32 *);
void func_150ECC70(void *);
void func_150BE850(void *);
void func_150FCA00(void *);
void func_150D1530(void *);
void func_150B2340(void *);
void func_150D0650(u8 *);
void func_150F6B00(void *);
void func_150F43F0(u8 *);
void func_15107FE0(void *);
void func_150F26A0(u8 *);
void func_150BEEB0(void *);
void func_150F9A20(void *);
void func_150B1E20(void *);
void func_150D08C0(void *);
void func_150D1BD0(void *);
void func_150EC4B0(void *);
void func_150E1800(void *);
void func_150F52B0(void *);
void func_150E1860(void *);

/*
 * This unit's .data section, a 36-entry update table at 0x80089670-0x80089700
 * indexed by D_800B0DF0->field_F (partial: the start is the nearest boundary).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game15D6E0Update D_80089670[] = {
    NULL,
    func_150C7770,
    func_150AE5B0,
    func_150C4BF0,
    func_150EB1C0,
    func_150BB700,
    func_150C7E00,
    func_150B67E0,
    (Game15D6E0Update)func_15100330,
    func_150DF820,
    func_150C7350,
    func_15104520,
    func_150E0D90,
    func_150CEF10,
    (Game15D6E0Update)func_150DE310,
    func_15103430,
    (Game15D6E0Update)func_150CF080,
    func_150ECC70,
    func_150BE850,
    func_150FCA00,
    func_150D1530,
    func_150B2340,
    (Game15D6E0Update)func_150D0650,
    func_150F6B00,
    (Game15D6E0Update)func_150F43F0,
    func_15107FE0,
    (Game15D6E0Update)func_150F26A0,
    func_150BEEB0,
    func_150F9A20,
    func_150B1E20,
    func_150D08C0,
    func_150D1BD0,
    func_150EC4B0,
    func_150E1800,
    func_150F52B0,
    func_150E1860,
};

void func_15130230(void *arg0, void *arg1) {
    u8 temp_v0;

    temp_v0 = D_800B0DF0->field_F;
    if (temp_v0 != 0) {
        D_80089670[temp_v0](arg0);
    }
}

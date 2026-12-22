#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3B920.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void func_100226F0(void *, s32);
s32 func_15004FE0(s32);
void func_1500AC14(void);
void func_1500BEC0(void);
void func_1500E5C0(void);
void func_15012370(void);
void func_150127B0(void);
void func_151645C4(s32);
void func_151732E0(s32);
void func_151872B0(s32);
void func_1519582C(void);
void func_151EF640(s32);
void func_15008B90(void);
void func_15008BE0(void);
void func_1500ABA0(s32);
void func_15012FE0(void);
void func_15178EB0(void);
extern u8 D_80088B60;
extern u8 D_8008CD00;
extern void (*D_80082D90[])(void);
extern void *D_800B0DF0;
extern s32 D_800BE4E0;
extern u8 *D_800D2E4C;
extern s8 D_800DD190;
extern s32 D_800DD198;
extern u8 D_800DD404;
extern u8 D_800DD405;
extern u8 D_800DD406;
extern s32 (*D_800E0930)(Vec3f *, Vec3f *, void *);
extern void (*D_800E0934)(s32, s32, s32);
extern void (*D_800E0940)(void *, s32);
extern u8 D_800E0A10;

void func_1500E470(s32 arg0) {
    u8 temp_v0;

    D_800DD190 = -1;
    func_100226F0(&D_800DD198, 0x18);
    D_800DD404 = 0xFF;
    D_800DD405 = 0;
    D_800DD406 = 0;
    D_800E0930 = 0;
    D_800E0934 = 0;
    D_800E0940 = 0;
    D_8008CD00 = 0;
    D_80088B60 = 0;
    D_800BE4E0 = 0;
    {
        s8 result = func_15012720();

        D_800E0A10 = result;
    }
    func_15012370();
    func_151EF640(0x40);
    func_151732E0(arg0);
    func_15004FE0(arg0);
    func_150127B0();
    func_1519582C();
    func_15008BE0();
    func_15008B90();
    func_1500E5C0();
    temp_v0 = *((u8 *)D_800B0DF0 + 0xA);
    if (temp_v0 != 0) {
        D_80082D90[temp_v0]();
    }
    func_1500ABA0(arg0);
    func_1500BEC0();
    func_1500AC14();
    func_151872B0(arg0);
    func_15178EB0();
    func_15012FE0();
    temp_v0 = (D_800D2E4C[4] & 0x80) == 0;
    func_151645C4(temp_v0);
}

/*
 * This unit's .data section, 0x80082D90-0x80082E28 plus end-of-object padding to 0x80082E30:
 * the scene initializers func_1500E470 calls by the byte at 0xA of D_800B0DF0 (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_80082D90[])(void) = {
    NULL, func_1500E8C0, func_15010600, func_1500EB20, func_1500EBC4, func_1500EF20, func_15010680,
    func_150106A0, func_1500F40C, func_1500ED80, func_150106B0, func_1500FA64, func_1500FFCC,
    func_150113E0, func_15011C40, func_150104F0, func_15011330, func_15011B94, func_15010780,
    func_15010110, func_15010880, func_1500E890, func_150109D0, func_15010A60, func_15010240,
    func_15011CC0, func_15011D40, func_150102C0, func_15011C70, func_15011CA0, func_150102D0,
    func_15011360, func_150103E0, func_15010FB0, func_1500F210, func_150110F0, func_1500EAA0,
    func_15011170,
};

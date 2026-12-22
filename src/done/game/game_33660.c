#include "types.h"
#include "PR/os_cont.h"
#include "PR/os_pfs.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_33660.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void func_10023790(OSMesgQueue *, void *, s32);
void func_100237C0(s32, OSMesgQueue *, s32);
void func_15007644(void);
extern OSMesgQueue D_800BE900;
extern OSContPad *D_800BE730[4];
extern OSContPad D_800BE748[4];

void func_150061B0(void) {
    func_10023790(&D_800BE900, D_800BE2D0, 8);
    func_100237C0(5, &D_800BE900, D_800BE9E0);
    D_800BE730[0] = D_800BE748;
    D_800BE730[1] = (OSContPad *) D_800BE74E;
    D_800BE730[2] = (OSContPad *) D_800BE754;
    D_800BE730[3] = (OSContPad *) D_800BE75A;
    func_15007644();
}
/* SDK controller status and Pak storage, four independent channel lanes. */
s32 func_10025340(OSMesgQueue *, u8 *, OSContStatus *);
s32 func_10027660(OSMesgQueue *, OSPfs *, s32);
s32 func_100057E0(OSMesgQueue *, OSPfs *, s32);
s32 func_10005570(OSPfs *);
extern OSContStatus D_800BE2C0[4];
extern OSPfs D_800BE760[4];

void func_15006234(void) {
    s32 channel;
    s32 result;
    u8 present;

    while (func_10025340(&D_800BE900, &present, D_800BE2C0) != 0) {
    }
    D_800BE72C = 0;
    for (channel = 0; channel != 4; channel++) {
        D_800BE944[channel] = 0;
        D_800BE93C[channel] = 0;
        D_800BE940[channel] = 0;
        D_800BE948[channel] = 0;
        D_800BE950[channel] = 0.0f;
        D_800BE960[channel] = 1.0f;
        D_800BE970[channel] = 1.0f;
        D_800BE980[channel] = D_800BE960[channel] + D_800BE970[channel];
        D_800BE720[channel] = 0;
        if (present & (1 << channel)) {
            if (!(D_800BE2C0[channel].errno & 8)) {
                D_800BE740 |= 1 << channel;
                D_800BE72C++;
                if ((D_800BE2C0[channel].type & 4) && (D_800BE2C0[channel].status & 1)) {
                    result = func_10027660(&D_800BE900, &D_800BE760[channel], channel);
                    if (result == 10 || result == 11) {
                        if (func_100057E0(&D_800BE900, &D_800BE760[channel], channel) == 0) {
                            D_800BE944[channel] = 1;
                            func_10005570(&D_800BE760[channel]);
                        }
                    }
                }
            }
        }
    }
    D_8002AAE4 = 1;
}

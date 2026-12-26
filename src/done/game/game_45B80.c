#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_message.h>
#include "game_functions.h"
#define F3DEX_GBI_2
#include "game_render_view.h"
#include <PR/gbi.h>
#include "game_view.h"
#include "game_main_loop.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/game/game_45B80.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* hoist-externs: leave, with globals.h in view IDO moves this unit's static locals (D_800BE5E8 and
 * others) to lower .bss offsets and .bss shrinks from 0x40 to 0x30 bytes. Its globals come from
 * game_main_loop.h, which declares D_800BE5E0 before most of them: with fewer than eight declarations
 * between that one and the static locals, the same static locals move. */

void func_10001444(void);
void func_1501A39C(void);
void func_151E6BFC(void);
s32 func_1501878C(void);
s32 func_151DCFD8(s32);
/* Defined here; func_15019F20's statics follow it: docs/evidence/data-layout/game_unit_defined_globals.md. */
u8 D_800BE5E0;

OSContPad **func_1501BBB8(void);

void func_150186D0(void) {
    func_10001444();
    func_1501A39C();
    func_151E6BFC();
    D_800BE5E0 = 1;
    D_800D18A0 = 0;
    D_800D18A2 = 0;
    *(s32 *)D_800D18A4 = 0;
    D_800D23A9 = 0;
    if (func_1501878C() != 0) {
        do {
        } while (func_1501878C() != 0);
    }
    D_8002AC60 = 1;
    D_8002AC64 = 0xDAC;
    D_800BE728 = func_1501BBB8();
    if (func_151DCFD8(1) != 0) {
        do {
        } while (func_151DCFD8(1) != 0);
    }
}
s32 func_10023440(OSMesgQueue *, OSMesg *, s32);
void func_1517E1AC(void);
void func_151412BC(void);
void memory_free(s32);
void func_151E51EC(void);
void func_1510B3B0(void);
void func_1510B51C(void);
void func_1501905C(void);
s32 func_15019130(void);
Gfx *func_1501A680(Gfx *);
void func_1515D69C(void);
void func_15167310(void);
void func_15018F80(s16);
Gfx *func_15019464(Gfx *, s16);
Gfx *func_1515D6D0(Gfx *, s32);
Gfx *func_150195A0(Gfx *, s16);
void func_15019414(void);
Gfx *func_150198FC(Gfx *);
Gfx *func_15019CC8(Gfx *, s32);
Gfx *func_15019BB8(Gfx *, s32);
Gfx *func_15019E60(Gfx *);
void *func_151E84B0(void *);
Gfx *func_15043384(Gfx *);
void func_150347E8(void);
void func_1502E474(void);
void func_15189118(s32);
void func_15084A18(void);
void func_15125628(void);
void func_10004674(void);
void func_1510D404(void);
void func_15114A1C(void);
void func_1517CFC4(void);
void func_1501C880(s32, s32);
void func_1000E2F4(s32);
void func_10011E94(s32);
s32 func_151F2CDC(void);
void func_151F2BE8(void);
void func_151F2C4C(void);

s32 func_1501878C(void) {
    s16 *message;
    s16 i;

    message = NULL;
    func_10023440(&D_800BEA10, (OSMesg *)&message, 1);
    D_8002AC60 = 0;
    D_8002AC64 = 0x320;
    switch (*message) {
    case 2:
        func_1517E1AC();
        if (D_800DC9F0 != 0) {
            func_151412BC();
        }
        D_800BEAA8--;
        if (D_800BE615 != 0 && D_800BEAA8 == 0) {
            memory_free((s32)D_800BE9C8[0]);
            memory_free((s32)D_800BE9CC);
            D_800BE9C8[0] = 0;
            return 0;
        }
        break;
    case 1:
        if (D_800BE615 == 0) {
            func_151E51EC();
            if (D_800BE615 == 0) {
                if (D_800BE614 != 0) {
                    func_1501A39C();
                    D_800BE614 = 0;
                }
                if (D_800D9AF0 != 0) {
                    func_1510B3B0();
                }
                if (D_800D9B18 != 0) {
                    func_1510B51C();
                }
                func_1501905C();
                if (D_800BEAC0 != 0 || func_15019130() != 0) {
                    D_800BE9D0 = func_1501A680(D_800BE9D0);
                    func_1515D69C();
                    func_15167310();
                    for (i = 0; i <= gViewLastIndex; i++) {
                        gViewCurrent = D_800BE630[i];
                        func_15018F80(gViewCurrent);
                        D_800BE9D0 = func_15019464(D_800BE9D0, gViewCurrent);
                    }
                    if (D_800BEBA0 == 0) {
                        { Gfx *command = D_800BE9D0++; command->words.w0 = 0xE1000000; command->words.w1 = (u32)D_800BEB9C;
                            command = D_800BE9D0++; command->words.w0 = 0xDD0007FF; command->words.w1 = (u32)D_800C1060; }
                        { Gfx *command = D_800BE9D0++; command->words.w0 = 0xD9C2F9FA; command->words.w1 = 0; }
                        { Gfx *command = D_800BE9D0++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x220005; }
                        { Gfx *command = D_800BE9D0++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
                        { Gfx *command = D_800BE9D0++; command->words.w0 = 0xDC08000A; command->words.w1 = (u32)&D_800D9B90[gFrameBufferIndex].l[0]; }
                        { Gfx *command = D_800BE9D0++; command->words.w0 = 0xDC08060A; command->words.w1 = (u32)&D_800D9B90[gFrameBufferIndex].l[1]; }
                    }
                    {
                        Gfx *saved;

                        for (i = 0; i <= gViewLastIndex; i++) {
                            saved = D_800BE9D0;
                            gViewCurrent = D_800BE630[i];
                            D_800BE9D0 = func_1515D6D0(D_800BE9D0, gViewCurrent);
                            D_800BE9D0 = func_150195A0(D_800BE9D0, gViewCurrent);
                            if ((D_800BEBA4 < D_800BE9D0 - D_800BE9C8[gFrameBufferIndex]) ? 1 : 0) {
                                D_800BE9D0 = saved;
                            }
                        }
                        gViewCurrent = 0;
                        func_15019414();
                        D_800BE9D0 = func_150198FC(D_800BE9D0);
                        for (i = 0; i <= gViewLastIndex; i++) {
                            gViewCurrent = D_800BE630[i];
                            D_800BE9D0 = func_1515D6D0(D_800BE9D0, gViewCurrent);
                            D_800BE9D0 = func_15019CC8(D_800BE9D0, gViewCurrent);
                            if (D_800BEAC0 == 0 && gViewLastIndex > 0) {
                                D_800BE9D0 = func_15019BB8(D_800BE9D0, gViewCurrent);
                            }
                        }
                        D_800BE9D0 = func_15019E60(D_800BE9D0);
                        if (D_800BEAC0 == 0 && gViewLastIndex == 0) {
                            for (i = 0; i <= gViewLastIndex; i++) {
                                gViewCurrent = D_800BE630[i];
                                D_800BE9D0 = func_15019BB8(D_800BE9D0, gViewCurrent);
                            }
                        }
                        D_800BE9D0 = func_151E84B0(D_800BE9D0);
                        D_800BE9D0 = func_15043384(D_800BE9D0);
                    }
                    func_150347E8();
                    func_1502E474();
                    func_15189118(0);
                    func_15084A18();
                    func_15125628();
                    { Gfx *command = D_800BE9D0++; command->words.w0 = 0xE9000000; command->words.w1 = 0; }
                    { Gfx *command = D_800BE9D0++; command->words.w0 = 0xDF000000; command->words.w1 = 0; }
                    func_10004674();
                    func_1510D404();
                    func_15114A1C();
                    func_1517CFC4();
                    func_1501C880(0, 1);
                    D_800BE9B4 = 0;
                    if (D_800BEAC0 != 0) {
                        D_800BEAC2 = 2;
                    } else if (D_800BEAC2 > 0) {
                        D_800BEAC2--;
                    }
                    if (D_800BEAC0 != D_800BEAC1) {
                        D_800BEAC0 = D_800BEAC1;
                        if (D_800BEAC0 != 0) {
                            func_1000E2F4(1);
                            func_10011E94(1);
                            if (func_151F2CDC() != 0) {
                                func_151F2BE8();
                            }
                        } else {
                            func_1000E2F4(0);
                            func_10011E94(0);
                            if (func_151F2CDC() != 0) {
                                func_151F2C4C();
                            }
                        }
                    }
                }
            }
        }
        break;
    case 4:
        while (func_151DCFD8(1) != 0) {
        }
        for (;;) {
        }
    }
    return 1;
}

void func_150A09D0(s32);
void func_150619A8(void);
void func_1501C870(void);
void func_1502378C(void);
void func_1504A730(void);
void func_15085ABC(s16);
void func_1507C370(void);
void func_1507C8FC(void);

void func_15018DFC(void) {
    func_150A09D0(gFrameTicks);
    func_150619A8();
    func_1501C870();
    if (D_800BEAC0 == 0) {
        if (D_800C35EA[0] == 1) {
            func_1502378C();
        } else {
            func_1504A730();
        }
        func_15085ABC(gPlayerMask);
    }
    func_1507C370();
    func_1507C8FC();
}
s32 func_151674F8(s32, s32, s16, s32);
union Game1A1E50DisplayCommand;
union Game1A1E50DisplayCommand *func_15174B48();
union Game1A1E50DisplayCommand *func_15174AA4();
void func_1517D7B0(s32 *, s32);

s32 func_15018E88(s32 arg0, s16 arg1) {
    if (D_800BE616 == 0) {
        func_1517D7B0(&arg0, 1);
    }
    arg0 = func_151674F8(arg0, 0, arg1, 0);
    arg0 = func_151674F8(arg0, 0, arg1, 1);
    return (s32)func_15174AA4(arg0, gLevel, arg1);
}

s32 func_15018F08(s32 arg0, s16 arg1) {
    s32 value;

    value = (s32) func_15174B48(arg0, gLevel, arg1);
    arg0 = value;
    value = func_151674F8(value, 1, arg1, 0);
    arg0 = value;
    arg0 = func_151674F8(value, 1, arg1, 1);
    func_1517D7B0(&arg0, 2);
    return arg0;
}
s32 func_1517F40C(s32);
void func_1517F448(s32);
/* Both callers load a0 before the jal (func_15018F80: or a0,s0,zero; func_15007B3C:
 * or a0,zero,zero) although the definition in game_487D0.c ignores it. */
void func_1501B640(s32);
void func_15018F80(s16 arg0) {
    struct108 *sp24;

    sp24 = &gCameras[arg0];
    gLastActivity = ACTIVITY_MAIN_UPDATE;
    if ((func_1517F40C(arg0) == 0) && (D_800BEAC0 == 0)) {
        func_1517F448(arg0);
    }
    func_1501B640(arg0);
    D_800D3674 = (sp24->pitch < 0.0f) ? -0x3E8 : 0x1388;
    func_15172D80(arg0);
    gLastActivity = 0;
}
void func_15019F20(void);
void func_1501C1B0(void);
void func_1501BB20(void);
void func_1502C380(void);
void func_10011BB8(void);
void func_10012020(void);
void func_150ADACC(s32);
void func_1000D758(f32, f32, f32);
OSContPad **func_1501BBB8(void);
void func_15169040(s32, u8);

void func_1501905C(void) {
    D_800BE9D0 = D_800BE9D8[gFrameBufferIndex];
    D_800BE728 = func_1501BBB8();
    func_15019F20();
    if ((D_800BEAC1 != 0) && (D_800BEAC0 == 0)) {
        func_15169040(0, 0x47);
    }
    func_1501C1B0();
    func_1501BB20();
    func_1502C380();
    func_1000D758(gCameras->focus.x,
                  gCameras->focus.y,
                  gCameras->focus.z);
    func_10011BB8();
    if (D_800E0B94 == 2) {
        func_150ADACC(0x81280783);
    }
    func_10012020();
}
void placed_object_reset_texture_binding_count(void);
void func_10004250(void);
void func_15034F20(void);
void func_1510B690(void);
void func_15113180(void);
void func_15114188(void);
void func_15044A28(void);
void func_15087CC0(void);
void func_15122AE0(void);
void func_1504ADD0(void);
void func_1501C860(void);
void func_1516706C(void);
void func_151671E8(void);
void func_1502BEE4(void);
void func_150A0D8C(void);
void func_15113218(void);
void func_1502C1A4(void);
void func_15113C88(void);
void func_150636F0(void);
void func_15183D28(void);
void func_151670C0(void);
void func_15177A94(void);
void func_151814FC(void);
void func_1517F75C(void);
void func_1517F7B4(void);
void func_15036148(void);
void func_1515D6C8(void);
void func_1509BA04(s32);
void func_1509BBA0(s32);
void func_1501E400(s32);
void func_1510F800(s32);
void func_15113E54(s32);
void func_1501EC38(s32);
void func_15020EC4(s32);
void func_1501E2F8(s32);
void func_1510FC34(s32);
void func_15094EA0(s32);
void func_15112A80(s32);
void func_1511FC20(s32);
void func_15188B74(s32);
void func_151738C4(s32);
void func_150242F8(s32, s32);
void func_151749F8(s32, s32);

s32 func_15019130(void) {
    s32 index;
    u8 byteIndex;

    placed_object_reset_texture_binding_count();
    func_1509BA04(0);
    func_1509BBA0(2);
    D_800DCD27 = 0;
    func_10004250();
    func_1501E400(0);
    func_15034F20();
    func_1510B690();
    func_1510F800(0);
    func_15113180();
    if (D_800BEAC0 == 0) {
        func_15113E54(1);
    }
    if (D_800BEAC0 == 0) {
        func_15114188();
    }
    func_15044A28();
    func_15018DFC();
    func_150242F8(1, 0);
    func_1501EC38(0);
    func_150242F8(0, 0);
    func_15020EC4(0);
    func_1501E2F8(0);
    if (D_800D23A9 != 0) {
        func_15087CC0();
    }
    func_15122AE0();
    func_1504ADD0();
    func_1510F800(0);
    for (index = 0; gViewLastIndex >= index; index++) {
        func_1510FC34(index);
    }
    func_1510B690();
    for (byteIndex = 0; gViewLastIndex >= byteIndex; byteIndex++) {
        func_15094EA0(byteIndex);
    }
    func_15112A80(0);
    func_151749F8(gLevel, 0);
    func_1501C860();
    func_1511FC20(gFrameBufferIndex);
    func_15188B74(0);
    if (D_800BEAC0 == 0) {
        func_1516706C();
        func_151671E8();
    }
    func_1502BEE4();
    if (D_800BE616 == 0) {
        func_150A0D8C();
    }
    func_15113218();
    func_15188B74(1);
    func_151738C4(gLevel);
    func_1502C1A4();
    func_15113C88();
    if (D_800CC2B0 != 0) {
        func_150636F0();
    }
    if (D_800BEAC0 == 0) {
        func_15183D28();
        func_151670C0();
        func_15177A94();
    }
    if (D_800BEAC0 == 0) {
        func_151814FC();
    }
    func_1517F75C();
    func_1517F7B4();
    func_15036148();
    func_1515D6C8();
    for (index = 0; index < 508; index++) {
        D_80043B40[index][1]++;
    }
    return 1;
}
void func_15167010(void);
void func_1517ABB0(void);
void func_1508F0A4(void);

void func_15019414(void) {
    if (D_800BEAC0 == 0) {
        func_15167010();
    }
    func_1517ABB0();
    if (D_800BE616 == 0) {
        func_1508F0A4();
    }
}
void func_1510B958(s32);
Gfx *func_1510B9D0(Gfx *, s16);
s32 func_1510FEA0(s32, s32);
Gfx *func_1515D6D0(Gfx *, s32);
void *func_1501A490(void *, s16, s32, s32, s32, s32);

Gfx *func_15019464(Gfx *arg0, s16 viewport) {
    func_1510B958(viewport);
    { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628[viewport].viewports[gFrameBufferIndex]; }
    arg0 = func_1501A490(arg0, viewport, 0, 0, 0, 0);
    if (D_800BEAC0 != 0) {
        return arg0;
    }
    if (D_80084480 != 0) {
        return arg0;
    }
    arg0 = (Gfx *)func_1510FEA0((s32)arg0, gLevel);
    if ((func_1517EFAC(viewport) != 0) || (D_800D18A0 & (1 << viewport))) {
        return arg0;
    }
    return func_1510B9D0(func_1515D6D0(arg0, viewport), viewport);
}
Gfx *func_1510B7B4(Gfx *, s32);
Gfx *func_151135C4(Gfx *, s32, s16);
Gfx *func_151D6778(Gfx *);
void *func_15186794(s32, s32);
s32 func_1502BAD0(void *, s32, s16);
Gfx *func_15035FE8(s32, s32);
Gfx *func_15188D00(Gfx *, s32, s16);

Gfx *func_150195A0(Gfx *arg0, s16 view) {
    struct108 *sp2C = &gCameras[view];

    if (D_800BEAC0 != 0) {
        return arg0;
    }
    if (D_80084480 != 0) {
        return arg0;
    }
    if ((func_1517EFAC(view) != 0) || (D_800D18A0 & (1 << view))) {
        return arg0;
    }
    if (gViewLastIndex > 0) {
        arg0 = func_1515D6D0(func_1510B7B4(arg0, view), view);
        func_1510B958(view);
        { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628[view].viewports[gFrameBufferIndex]; }
        arg0 = func_1501A490(arg0, view, 0, 0, 0, 0);
    }
    arg0 = func_151135C4(arg0, 1, view);
    if (D_800BE575 == 2) {
        arg0 = func_151D6778(arg0);
    }
    arg0 = func_15035FE8(func_1502BAD0(func_1501A490(func_15186794(func_151674F8(func_151674F8((s32)arg0, 6, view, 0), 6, view, 1), view), view, 0, 0, 0, 0), 1, view), view);
    { Gfx *command = arg0++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    if (sp2C->specialFlags & 1) {
        arg0 = (Gfx *)func_15018F08((s32)func_151135C4((Gfx *)func_15018E88((s32)arg0, view), 0, view), view);
    } else {
        arg0 = (Gfx *)func_15018E88((s32)func_151135C4((Gfx *)func_15018F08((s32)arg0, view), 0, view), view);
    }
    return (Gfx *)func_151674F8(func_151674F8(func_1502BAD0(func_15188D00(func_15188D00(arg0, 0, view), 1, view), 2, view), 2, view, 0), 2, view, 1);
}

/* u32, not the SDK macro's unsigned int: IDO folds the constant fields below, as the reference does, only with the u32 form. */
#undef _SHIFTL
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

Gfx *func_151D5E90(Gfx *, u16 *, s32, s32);
void func_151D61B0(void *);
Gfx *func_1501A680(Gfx *);
Gfx *func_1517E28C(Gfx *, s32);
Gfx *func_15172F70(Gfx *);
Gfx *func_15181EE0(Gfx *);
Gfx *func_1517F564(Gfx *);
Gfx *func_1508FD38(Gfx *);
void *func_15096934(void *);

Gfx *func_150198FC(Gfx *gdl) {
    /* The unit's .data byte at 0x80082F90 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s8 D_80082F90 = 0;

    if (D_800BE575 == 1) {
        gdl = func_151D6778(gdl);
    }
    if (gViewLastIndex != 0) {
        gViewCurrent = gViewLastIndex + 1;
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628[gViewCurrent].viewports[0]; }
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628->viewports[0]; }
    }
    gdl = func_1501A490(gdl, 0xFF, 0, 0, 0, 0);
    if (D_800BEAC0 != 0) {
        if (D_80082F90 == 0) {
            { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(D_800BE620 - 1, 0, 12); command->words.w1 = (u32)D_800BE9C4; }
            { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)0 * 4.0f), 12, 12) | _SHIFTL((s32)((f32)0 * 4.0f), 0, 12); command->words.w1 = _SHIFTL(0, 24, 2) | _SHIFTL((s32)((f32)D_800BE620 * 4.0f), 12, 12) | _SHIFTL((s32)((f32)D_800BE624 * 4.0f), 0, 12); }
            gdl = func_1501A680(func_151D5E90(gdl, D_8002AAE8[1 - gFrameBufferIndex], 0, 1));
            D_80082F90 = 1;
        } else if (D_80082F90 < 5) {
            D_80082F90++;
            func_151D61B0(D_800BE9C4);
        }
        gdl = func_151D5E90(gdl, D_800BE9C4, 0, 1);
    } else {
        D_80082F90 = 0;
    }
    if (func_1517EFAC(0) == 0) {
        gdl = func_15181EE0(func_15172F70(func_1517E28C(gdl, gLevel)));
    }
    gdl = func_1517F564(gdl);
    if (D_800BEAC0 == 0 && D_800BEAC1 == 0) {
        gdl = func_1508FD38(gdl);
    }
    return func_15096934((void *)func_151674F8(func_151674F8((s32)gdl, 3, 0, 0), 3, 0, 1));
}
s32 func_1517F4D8(s32, s32);
s32 func_1517F3A0(s32, s32);
s32 func_15180580(s32, s32);
s32 func_1507DB6C(s32, s32);

Gfx *func_15019BB8(Gfx *gdl, s32 arg1) {
    { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628[arg1].viewports[gFrameBufferIndex]; }
    gdl = func_1501A490(gdl, arg1, 0, 0, 0, 0);
    gdl = (Gfx *)func_1517F4D8((s32)gdl, arg1);
    gdl = (Gfx *)func_1517F3A0((s32)gdl, arg1);
    gdl = (Gfx *)func_15180580((s32)gdl, arg1);
    if ((D_800D18A0 & (1 << arg1)) || (D_800D18A2 & (1 << arg1))) {
        gdl = (Gfx *)func_1507DB6C((s32)gdl, arg1);
    }
    gdl = (Gfx *)func_151674F8((s32)gdl, 4, arg1, 0);
    return (Gfx *)func_151674F8((s32)gdl, 4, arg1, 1);
}

Gfx *func_15019CC8(Gfx *commands, s32 viewport) {
    { Gfx *command = commands++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628[viewport].viewports[gFrameBufferIndex]; }
    commands = func_1501A490(commands, viewport, 0, 0, 0, 0);
    { Gfx *command = commands++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    { Gfx *command = commands++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)&D_800BE628[viewport].matrices[gFrameBufferIndex]; }
    if (gLevel == LEVEL_FRONTEND) {
        commands = (Gfx *)func_1502BAD0(commands, 6, viewport);
    }
    commands = (Gfx *)func_151674F8((s32)commands, 5, 0, 0);
    commands = (Gfx *)func_151674F8((s32)commands, 5, 0, 1);
    { Gfx *command = commands++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)&D_800BE628[viewport].matrices[gFrameBufferIndex]; }
    { Gfx *command = commands++; command->words.w0 = 0xDA380005; command->words.w1 = (u32)(D_800DC2A0[gFrameBufferIndex] + (viewport << 6)); }
    return commands;
}
Gfx *func_151E8620(Gfx *);
Gfx *func_15043384(Gfx *);

Gfx *func_15019E60(Gfx *arg0) {
    if (gViewLastIndex != 0) {
        gViewCurrent = gViewLastIndex + 1;
        { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628[gViewCurrent].viewports[0]; }
    } else {
        { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&D_800BE628->viewports[0]; }
    }
    return func_15043384(func_151E8620(func_1501A490(arg0, 0xFF, 0, 0, 0, 0)));
}
void func_150A019C(void);

void func_15019F20(void) {
    static f32 history[10]; /* 0x800BE5E8 */
    s32 ticks;
    f32 total;
    s32 i;

    ticks = gFrameTicks;
    D_800BEA08 = ticks;
    if (gFrameTimeDivisor) {
        static u32 accumulated; /* 0x800BE610 */

        if (gFrameTimeDivisor == 1) {
            gFrameTicks = 0;
            D_800BE5E0 = 0;
            ticks = 0;
            gFrameTimeStep = 0.0f;
        } else {
            accumulated += ticks;
            gFrameTimeStep = ticks / (f32)gFrameTimeDivisor;
            gFrameTicks = gFrameTimeStep;
            gFrameTimeStep *= 0.5f;
            if (accumulated >= gFrameTimeDivisor) {
                gFrameTicks = accumulated / gFrameTimeDivisor;
                /* The ROM multiplies by the accumulator, not by gFrameTimeDivisor (multu at 0x1501A000). */
                accumulated -= gFrameTicks * accumulated;
                ticks = gFrameTicks;
            } else {
                gFrameTicks = ticks = 0;
            }
        }
    } else {
        gFrameTimeStep = ticks * 0.5f;
    }
    D_800BE5E0 &= 1;
    D_800BE5E0 += ticks;
    D_800BE9A0 = D_800BE5E0 >> 1;
    if (gFrameTimeStep) {
        gFrameTimeStepInverse = 1.0f / gFrameTimeStep;
    } else {
        gFrameTimeStepInverse = 0.0f;
        gFrameTimeStep = 0.0f;
    }
    D_800BE9AC += ticks;
    D_800BE9B0 = D_800BE9AC % 30;
    history[D_800BE619] = gFrameTimeStep;
    D_800BE619++;
    if (D_800BE619 == 10) {
        D_800BE619 = 0;
    }
    if (D_800BE61A < 10) {
        D_800BE61A++;
        D_800BE9B8 = gFrameTimeStep;
        D_800BE9BC = gFrameTimeStepInverse;
    } else {
        total = 0.0f;
        for (i = 0; i < 10; i++) {
            total += history[i];
        }
        D_800BE9B8 = total * 0.1f;
        if (D_800BE9B8) {
            D_800BE9BC = 1.0f / D_800BE9B8;
        } else {
            D_800BE9BC = 0.0f;
        }
    }
    func_150A019C();
}

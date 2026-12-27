#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6D800.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * Implements every member of this source unit.
 */

/* Command handlers named in gDisplayListCheckCallbacks, defined below. */
void func_150407A0(void);
void func_15040748(s32), func_150407A8(s32), func_150407B4(s32), func_150407C0(s32), func_150407CC(s32),
    func_150407D8(s32), func_150407E4(s32), func_150407F0(s32), func_150407FC(s32), func_15040808(s32),
    func_15040814(s32), func_15040820(s32), func_1504086C(s32), func_15040878(s32), func_15040884(s32),
    func_15040890(s32), func_1504089C(s32), func_150408A8(s32), func_150408B4(s32), func_150408C0(s32),
    func_150408F0(s32), func_150408FC(s32), func_15040908(s32), func_15040914(s32), func_15040920(s32),
    func_1504092C(s32), func_15040938(s32), func_15040944(s32), func_15040950(s32), func_1504095C(s32),
    func_15040968(s32), func_15040974(s32), func_15040980(s32), func_1504098C(s32), func_15040998(s32),
    func_150409A4(s32), func_150409B0(s32), func_150409BC(s32), func_150409C8(s32), func_150409D4(s32),
    func_150409E0(s32), func_150409EC(s32), func_150409F8(s32), func_15040A04(s32), func_15040A10(s32),
    func_15040A1C(s32), func_15040A28(s32), func_15040A34(s32), func_15040A40(s32), func_15040A54(s32),
    func_15040A60(s32), func_15040A6C(s32), func_15040D60(s32), func_15040D6C(s32), func_15040D78(s32);

typedef void (*Game6D800Handler)(void *);

/*
 * This unit's .data from 0x800844B0: the 256-entry handler table indexed by a display-list
 * command's opcode byte, then the word display_list_call_handlers_around passes to flat_asset_find_cached_index, with
 * end-of-object padding to 0x800848C0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game6D800Handler gDisplayListCheckCallbacks[256] = {
    (Game6D800Handler)func_1504092C, (Game6D800Handler)func_150407A0, (Game6D800Handler)func_150407A8,
    (Game6D800Handler)func_150407B4, (Game6D800Handler)func_150407C0, (Game6D800Handler)func_1504086C,
    (Game6D800Handler)func_15040814, (Game6D800Handler)func_15040808, (Game6D800Handler)func_150407CC,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820,
    (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820,
    (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820,
    (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820,
    (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820,
    (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040820, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040748,
    (Game6D800Handler)func_15040748, (Game6D800Handler)func_15040998, (Game6D800Handler)func_150409A4,
    (Game6D800Handler)func_150409B0, (Game6D800Handler)func_150409BC, (Game6D800Handler)func_15040D6C,
    (Game6D800Handler)func_15040A28, (Game6D800Handler)func_15040A40, (Game6D800Handler)func_15040A34,
    (Game6D800Handler)func_15040A6C, (Game6D800Handler)func_15040A60, (Game6D800Handler)func_15040A54,
    (Game6D800Handler)func_150408F0, (Game6D800Handler)func_15040A1C, (Game6D800Handler)func_15040938,
    (Game6D800Handler)func_150407D8, (Game6D800Handler)func_15040908, (Game6D800Handler)func_150408FC,
    (Game6D800Handler)func_150409E0, (Game6D800Handler)func_150409EC, (Game6D800Handler)func_150408B4,
    (Game6D800Handler)func_150408A8, (Game6D800Handler)func_15040890, (Game6D800Handler)func_1504089C,
    (Game6D800Handler)func_150407F0, (Game6D800Handler)func_150407FC, (Game6D800Handler)func_15040914,
    (Game6D800Handler)func_15040920, (Game6D800Handler)func_15040D60, (Game6D800Handler)func_15040D78,
    (Game6D800Handler)func_15040878, (Game6D800Handler)func_150407E4, (Game6D800Handler)func_15040A10,
    (Game6D800Handler)func_150409F8, (Game6D800Handler)func_15040884, (Game6D800Handler)func_15040A04,
    (Game6D800Handler)func_150409D4, (Game6D800Handler)func_150409C8, (Game6D800Handler)func_1504098C,
    (Game6D800Handler)func_15040980, (Game6D800Handler)func_15040974, (Game6D800Handler)func_15040968,
    (Game6D800Handler)func_150408C0, (Game6D800Handler)func_1504095C, (Game6D800Handler)func_15040950,
    (Game6D800Handler)func_15040944,
};
s32 D_800848B0[] = { 0 };
void display_list_check_commands(Gfx *, Gfx *, Gfx *);

void display_list_check(Gfx *arg0, Gfx *arg1) {
    s32 i;

    D_800C68A0 = D_800848B0[0] = 0;
    D_800C68A1 = 0;
    for (i = 0; i < 16; i++) {
        gDisplayListCheckSegments[i] = -1;
    }
    gDisplayListCheckSegments[0] = 0;
    display_list_check_commands(arg0, arg1, 0);
}
void func_150AD770(void);
void func_10007DA0(void);
s32 display_list_test_vertex_command(u32 *);
s32 display_list_test_triangle_command(u32 *);
s32 display_list_test_list_command(s32 *);
void display_list_call_handlers_around(Gfx *);

void display_list_check_commands(Gfx *arg0, Gfx *arg1, Gfx *arg2) {
    Gfx *cmd;
    s32 sync;
    u32 address;
    s32 pending;
    u32 segment;

    pending = 0;
    cmd = arg0;
    while ((arg1 == 0 && cmd->dma.cmd != (s8) G_ENDDL) || (arg1 != 0 && cmd < arg1)) {
        sync = 0;
        switch (cmd->dma.cmd) {
            case (s8) G_DL:
                address = cmd->words.w1;
                pending = display_list_test_list_command((s32 *) cmd);
                segment = (address >> 24) & 0xF;
                address &= 0xFFFFFF;
                address += gDisplayListCheckSegments[segment];
                address |= 0x80000000;
                if (++D_800C68A1 == 20) {
                    display_list_call_handlers_around(cmd);
                    gLastActivity = 0xC00005B;
                    func_150AD770();
                }
                if (address > 0x80000000 && address < 0xA0000000 && !(address & 7)) {
                    display_list_check_commands((Gfx *) address, 0, cmd);
                } else {
                    display_list_call_handlers_around(cmd);
                    gLastActivity = 0xC00005B;
                    func_150AD770();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                    func_10007DA0();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                }
                if (D_800C68A1 > 0) {
                    D_800C68A1--;
                } else {
                    gLastActivity = 0xC00005B;
                    func_150AD770();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                    func_10007DA0();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                }
                break;
            case (s8) G_RDPPIPESYNC:
                D_800C68A0 = 0;
                break;
            case -0x1C:
            case -0x1B:
            case -0x0A:
            case 6:
            case 7:
            case 16:
            case 17:
            case 18:
            case 19:
            case 20:
            case 21:
            case 22:
            case 23:
            case 24:
            case 25:
            case 26:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
                D_800C68A0 = 1;
                break;
            case 5:
                pending = display_list_test_triangle_command(&cmd->words.w0);
                D_800C68A0 = 1;
                break;
            case 1:
                pending = display_list_test_vertex_command(&cmd->words.w0);
                break;
            case (s8) G_SETTIMG:
                D_800848B0[0] = cmd->words.w1;
                break;
            case -0x01:
                sync = 1;
                break;
            case -0x1E:
            case -0x1D:
            case -0x14:
            case -0x13:
            case -0x12:
            case -0x09:
            case -0x08:
            case -0x07:
            case -0x05:
            case -0x04:
            case -0x02:
                sync = 1;
                break;
            case -0x16:
            case -0x15:
                sync = 1;
                break;
            case (s8) G_MOVEWORD: {
                u32 index = (cmd->words.w0 >> 16) & 0xFF;
                s32 offset = cmd->words.w0 & 0xFFFF;
                u32 w1 = cmd->words.w1;

                if (index == G_MW_SEGMENT) {
                    gDisplayListCheckSegments[offset / 4] = w1;
                }
            } break;
            case -0x2D:
            case -0x2C:
            case -0x2B:
            case -0x2A:
            case -0x29:
            case -0x28:
            case -0x27:
            case -0x26:
            case -0x24:
            case -0x23:
            case -0x21:
            case -0x20:
            case -0x1F:
            case -0x1A:
            case -0x18:
            case -0x17:
            case -0x11:
            case -0x10:
            case -0x0F:
            case -0x0E:
            case -0x0D:
            case -0x0C:
            case -0x0B:
            case -0x06:
            case 0:
            case 2:
            case 3:
            case 4:
            case 8:
                break;
            default:
                gLastActivity = 0xC00005B;
                func_150AD770();
                break;
        }
        if (sync && D_800C68A0) {
            display_list_call_handlers_around(cmd);
            D_800C68A0 = 0;
            gLastActivity = 0xC00005B;
            func_150AD770();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
            func_10007DA0();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
        }
        if (pending) {
            pending = 0;
            display_list_call_handlers_around(cmd);
            gLastActivity = 0xC00005B;
            func_150AD770();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
            func_10007DA0();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
        }
        cmd++;
    }
}
s32 display_list_test_address(s32 arg0) {
    if (arg0 & 7) {
        return 1;
    }
    return 0;
}
void func_15040748(s32 arg0) {

}
s32 display_list_test_vertex_command(u32 *arg0) {
    s32 a = (arg0[0] >> 1) & 0x7F;
    s32 b = (arg0[0] >> 12) & 0xFF;
    a -= b;
    if (a < 0) {
        return 1;
    }
    return display_list_test_address(arg0[1]);
}
void func_150407A0(void) {

}
void func_150407A8(s32 arg0) {
}
void func_150407B4(s32 arg0) {
}
void func_150407C0(s32 arg0) {
}
void func_150407CC(s32 arg0) {
}
void func_150407D8(s32 arg0) {
}
void func_150407E4(s32 arg0) {
}
void func_150407F0(s32 arg0) {
}
void func_150407FC(s32 arg0) {
}
void func_15040808(s32 arg0) {
}
void func_15040814(s32 arg0) {
}
void func_15040820(s32 arg0) {
}
s32 display_list_test_triangle_command(u32 *arg0) {
    u32 hi = (*arg0 >> 16) & 0xFF;
    u32 mid = (*arg0 >> 8) & 0xFF;
    u32 lo = *arg0 & 0xFF;

    if ((hi & 1) || (mid & 1) || (lo & 1)) {
        return 1;
    }
    return 0;
}
void func_1504086C(s32 arg0) {
}
void func_15040878(s32 arg0) {
}
void func_15040884(s32 arg0) {
}
void func_15040890(s32 arg0) {
}
void func_1504089C(s32 arg0) {
}
void func_150408A8(s32 arg0) {
}
void func_150408B4(s32 arg0) {
}
void func_150408C0(s32 arg0) {
}
s32 display_list_test_list_command(s32 *arg0) {
    return display_list_test_address(arg0[1]);
}
void func_150408F0(s32 arg0) {
}
void func_150408FC(s32 arg0) {

}
void func_15040908(s32 arg0) {

}
void func_15040914(s32 arg0) {

}
void func_15040920(s32 arg0) {

}
void func_1504092C(s32 arg0) {

}
void func_15040938(s32 arg0) {

}
void func_15040944(s32 arg0) {

}
void func_15040950(s32 arg0) {

}
void func_1504095C(s32 arg0) {

}
void func_15040968(s32 arg0) {

}
void func_15040974(s32 arg0) {

}
void func_15040980(s32 arg0) {

}
void func_1504098C(s32 arg0) {

}
void func_15040998(s32 arg0) {

}
void func_150409A4(s32 arg0) {

}
void func_150409B0(s32 arg0) {

}
void func_150409BC(s32 arg0) {

}
void func_150409C8(s32 arg0) {

}
void func_150409D4(s32 arg0) {

}
void func_150409E0(s32 arg0) {

}
void func_150409EC(s32 arg0) {

}
void func_150409F8(s32 arg0) {

}
void func_15040A04(s32 arg0) {

}
void func_15040A10(s32 arg0) {

}
void func_15040A1C(s32 arg0) {

}
void func_15040A28(s32 arg0) {

}
void func_15040A34(s32 arg0) {

}
void func_15040A40(s32 arg0) {

}
void func_15040A4C(void) {

}
void func_15040A54(s32 arg0) {

}
void func_15040A60(s32 arg0) {

}
void func_15040A6C(s32 arg0) {

}

void func_15040A78(Gfx *arg0, Gfx *arg1, Gfx *arg2) {
    Gfx *cmd;
    Gfx *stack[20];
    u8 opcode;
    u8 active;
    u32 address;
    u32 segment;
    s32 offset;
    s32 count;
    s32 i;
    s32 depth;
    u32 type;
    u32 w1;
    u32 vtxSegment;
    Vtx *vtx;

    depth = 0;
    // One line on purpose: the store order at 0x15040AB0-0x15040AC0 depends on it.
    for (i = 0; i < 16; i++) { gDisplayListCheckSegments[i] = -1; }
    gDisplayListCheckSegments[0] = 0;
    active = 0;
    cmd = arg0;
    // G_DL can move cmd to another display list. Compare the addresses across lists.
    while ((u32)arg2 >= (u32)cmd || depth > 0) {
        if (cmd == arg1) {
            active = 1;
        }
        opcode = cmd->dma.cmd;
        if (active) {
            gDisplayListCheckCallbacks[opcode](cmd);
        }
        if (cmd == arg2) {
            active = 0;
        }
        switch (opcode) {
            case (u8) G_ENDDL:
                depth--;
                cmd = stack[depth];
                break;
            case (u8) G_DL:
                stack[depth] = cmd + 1;
                address = cmd->words.w1;
                depth++;
                segment = (address >> 24) & 0xF;
                if (gDisplayListCheckSegments[segment] != -1) {
                    address &= 0xFFFFFF;
                    address += gDisplayListCheckSegments[segment];
                    address |= 0x80000000;
                    cmd = (Gfx *) address;
                } else {
                    depth--;
                    cmd++;
                }
                break;
            case (u8) G_MOVEWORD:
                type = (cmd->words.w0 >> 16) & 0xFF;
                offset = cmd->words.w0 & 0xFFFF;
                w1 = cmd->words.w1;
                if (type == G_MW_SEGMENT) {
                    gDisplayListCheckSegments[offset >> 2] = w1;
                }
                cmd++;
                break;
            case G_VTX:
                if (active) {
                    count = (cmd->words.w0 >> 12) & 0xFF;
                    address = cmd->words.w1;
                    vtxSegment = (address >> 24) & 0xF;
                    address &= 0xFFFFFF;
                    address += gDisplayListCheckSegments[vtxSegment];
                    address |= 0x80000000;
                    // RULE-EXCEPTION: compiler-deleted dead store: the ROM keeps 0xFFFFFF and 0x80000000 in $t3/$t4 across
                    // the command loop (0x15040AE4-0x15040AF4), which needs this second address conversion. Without the
                    // store the conversion goes too (score 665).
                    vtx = (Vtx *) address;
                    // The ROM has this empty loop too, unrolled by four (0x15040C58-0x15040C7C).
                    for (i = 0; i < count; i++) {
                    }
                }
                cmd++;
                break;
            case (u8) G_MTX:
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): ECTS tests active
                // for G_MTX at 0x1503CAB0. Both paths reach 0x1503CAB8. US advances directly at 0x15040C88, so the
                // original US condition is still uncertain. Removing this test swaps active and -1 between $a2 and
                // $t0 from 0x15040AA8 onward (score 725).
                if (active) {
                }
                cmd++;
                break;
            case (u8) G_MOVEMEM:
                cmd++;
                break;
            default:
                cmd++;
                break;
        }
    }
}

void display_list_call_handlers_around(Gfx *arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
    }
    for (i = -20; i < 10; i++) {
        gDisplayListCheckCallbacks[*(u8 *)&arg0[i]](&arg0[i]);
    }
    if (D_800848B0[0] != 0) {
        // RULE-EXCEPTION: interchangeable dead re-assignment (v0 is discarded), a later write of i keeps the loop exit slti $at,$s0,0xA at 0x15040D24; a bare call or a separate local scores 837 (li $s2,10; bnel); i = 0 with a mixed [i]/[0] index also scores 0
        i = flat_asset_find_cached_index(D_800848B0[0]);
    }
}
void func_15040D60(s32 arg0) {

}
void func_15040D6C(s32 arg0) {

}
void func_15040D78(s32 arg0) {

}

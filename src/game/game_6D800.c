#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_6D800.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150403C8
 * - func_15040A78
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/* Command handlers named in D_800844B0, defined below. */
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
 * command's opcode byte, then the word func_15040CC8 passes to func_1500390C, with
 * end-of-object padding to 0x800848C0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game6D800Handler D_800844B0[256] = {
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
extern s32 D_800C6860[];
extern u8 D_800C68A0;
extern u8 D_800C68A1;
void func_150403C8(s32, s32, s32);

void func_15040350(s32 arg0, s32 arg1) {
    s32 i;

    D_800C68A0 = D_800848B0[0] = 0;
    D_800C68A1 = 0;
    for (i = 0; i < 16; i++) {
        D_800C6860[i] = -1;
    }
    D_800C6860[0] = 0;
    func_150403C8(arg0, arg1, 0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_6D800/func_150403C8.s")
s32 func_1504072C(s32 arg0) {
    if (arg0 & 7) {
        return 1;
    }
    return 0;
}
void func_15040748(s32 arg0) {

}
s32 func_15040754(u32 *arg0) {
    s32 a = (arg0[0] >> 1) & 0x7F;
    s32 b = (arg0[0] >> 12) & 0xFF;
    a -= b;
    if (a < 0) {
        return 1;
    }
    return func_1504072C(arg0[1]);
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
s32 func_1504082C(u32 *arg0) {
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
void func_150408CC(s32 *arg0) {
    func_1504072C(arg0[1]);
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
typedef struct {
    u32 word0;
    u32 word1;
} Game6D800Command;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15040A78 CURRENT (5288) */
void func_15040A78(u32 arg0, u32 arg1, u32 arg2) {
    u32 stack[20];
    u8 active;
    s32 depth;
    s32 *segment;
    u32 current;
    u8 opcode;
    u32 address;
    u32 word;
    s32 offset;
    s32 count;
    s32 index;

    depth = 0;
    for (segment = D_800C6860; segment != D_800C6860 + 16; segment++) {
        *segment = -1;
    }
    D_800C6860[0] = 0;
    active = 0;
    current = arg0;
    if (arg2 >= current) {
        do {
            if (current == arg1) {
                active = 1;
            }
            opcode = *(u8 *)current;
            if (active) {
                D_800844B0[opcode]((void *)current);
            }
            if (current == arg2) {
                active = 0;
            }
            switch (opcode) {
            case 0xDF:
                depth--;
                current = stack[depth];
                break;
            case 0xDE:
                stack[depth] = current + 8;
                address = ((Game6D800Command *)current)->word1;
                depth++;
                current += 8;
                if (D_800C6860[(address >> 24) & 0xF] != -1) {
                    current = ((address & 0xFFFFFF) + D_800C6860[(address >> 24) & 0xF]) | 0x80000000;
                } else {
                    depth--;
                }
                break;
            case 0xDB:
                word = ((Game6D800Command *)current)->word0;
                address = ((Game6D800Command *)current)->word1;
                offset = word & 0xFFFF;
                if (((word >> 16) & 0xFF) == 6) {
                    D_800C6860[offset >> 2] = address;
                }
                current += 8;
                break;
            case 1:
                if (active) {
                    word = ((Game6D800Command *)current)->word0;
                    count = (word >> 12) & 0xFF;
                    index = 0;
                    if (count > 0) {
                        do {
                            index++;
                        } while (index != count);
                    }
                }
                current += 8;
                break;
            case 0xDA:
                current += 8;
                break;
            case 0xDC:
                current += 8;
                break;
            default:
                current += 8;
                break;
            }
        } while (arg2 >= current || depth > 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15040A78 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_6D800/func_15040A78.s")

void func_15040CC8(Game6D800Command *arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
    }
    for (i = -20; i < 10; i++) {
        D_800844B0[*(u8 *)&arg0[i]](&arg0[i]);
    }
    if (D_800848B0[0] != 0) {
        // RULE-EXCEPTION: interchangeable dead re-assignment (v0 is discarded), a later write of i keeps the loop exit slti $at,$s0,0xA at 0x15040D24; a bare call or a separate local scores 837 (li $s2,10; bnel); i = 0 with a mixed [i]/[0] index also scores 0
        i = func_1500390C(D_800848B0[0]);
    }
}
void func_15040D60(s32 arg0) {

}
void func_15040D6C(s32 arg0) {

}
void func_15040D78(s32 arg0) {

}

#include "types.h"
#define F3DEX_GBI_2
#include "PR/gbi.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A1E50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

extern s32 D_800BE9E4;
extern u8 D_800DD405;
extern u8 D_800DD406;

void func_151749A0(s32 arg0, s32 arg1) {
    D_800DD406 += D_800BE9E4;
    if (D_800DD406 > arg0) {
        D_800DD405++;
        if (D_800DD405 >= arg1) {
            D_800DD405 = 0;
        }
        D_800DD406 = 0;
    }
}
typedef struct {
    u8 pad_0[0xB];
    u8 update_callback;
    u8 first_draw_callback;
    u8 second_draw_callback;
} Game1A1E50State;

extern void *D_800B0DF0;
extern Gfx *D_800B0E00[4];
extern u8 D_800BE616;
extern u16 D_800CBD4E;
extern void (*D_8008CD04[])(s32);
void func_15165F70(void);
void func_15195FF0(s32, s32);
void func_1510C8A8(void);
void func_1517DE5C(void);
void func_151880C0(void);

void func_151749F8(s32 arg0, s32 arg1) {
    u8 callback;

    func_15165F70();
    func_15195FF0((s32)D_800B0E00[0], (s32)D_800B0E00[1]);
    func_1510C8A8();
    callback = ((Game1A1E50State *)D_800B0DF0)->update_callback;
    if (callback != 0) {
        D_8008CD04[callback](arg1);
    }
    if (D_800BE616 == 0) {
        func_1517DE5C();
        func_151880C0();
    }
    D_800CBD4E += D_800BE9E4 << 6;
}
typedef union Game1A1E50DisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} Game1A1E50DisplayCommand;

typedef Game1A1E50DisplayCommand *(*Game1A1E50Callback)(Game1A1E50DisplayCommand *, s32);

extern Mtx D_80089470;
extern Game1A1E50Callback D_8008CD74[];
extern Game1A1E50Callback D_8008CD7C[];

/* Packet macros preserve the IDO instruction ordering of the display-list writes. */
#define GAME1A1E50_PIPE_SYNC(pkt)                               \
{                                                              \
    Game1A1E50DisplayCommand *command = (pkt);                   \
    command->words.word0 = 0xE7000000;                          \
    command->words.word1 = 0;                                   \
}
#define GAME1A1E50_MATRIX(pkt)                                  \
{                                                              \
    Game1A1E50DisplayCommand *command = (pkt);                   \
    command->words.word0 = 0xDA380003;                          \
    command->words.word1 = (u32)&D_80089470;                     \
}

Game1A1E50DisplayCommand *func_15174AA4(Game1A1E50DisplayCommand *arg0, s32 arg1, s32 arg2) {
    GAME1A1E50_PIPE_SYNC(arg0++);
    GAME1A1E50_MATRIX(arg0++);
    if (((Game1A1E50State *)D_800B0DF0)->first_draw_callback != 0) {
        arg0 = D_8008CD74[((Game1A1E50State *)D_800B0DF0)->first_draw_callback](arg0, arg2);
    }
    GAME1A1E50_MATRIX(arg0++);
    return arg0;
}

Game1A1E50DisplayCommand *func_15174B48(Game1A1E50DisplayCommand *arg0, s32 arg1, s32 arg2) {
    GAME1A1E50_PIPE_SYNC(arg0++);
    GAME1A1E50_MATRIX(arg0++);
    if (((Game1A1E50State *)D_800B0DF0)->second_draw_callback != 0) {
        arg0 = D_8008CD7C[((Game1A1E50State *)D_800B0DF0)->second_draw_callback](arg0, arg2);
    }
    GAME1A1E50_MATRIX(arg0++);
    return arg0;
}

/*
 * This unit's complete .data section, 0x8008CD00-0x8008CD84 plus end-of-object padding to 0x8008CD90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * game_3B920, game_BC510 and effects/sight read D_8008CD00 and keep their extern.
 */
u8 D_8008CD00 = 0;
void (*D_8008CD04[])(s32) = {
    NULL,
    func_150D82B0,
    func_150BEF70,
    func_150EA8E0,
    func_150DEC90,
    func_150B6BC0,
    func_150CEF60,
    func_150DF920,
    func_150C79BC,
    func_150C84F4,
    func_15100340,
    func_150DE320,
    NULL,
    func_1510AA20,
    func_150D0730,
    func_15103690,
    func_150FCFB0,
    func_150FDD10,
    func_150F568C,
    func_150D0E90,
    func_150CF578,
    func_150F5310,
    func_150F2A60,
    func_150B003C,
    func_150D7630,
    func_150F20F0,
    func_150F51E8,
};
/* Unreferenced by native code: one zero word. */
s32 D_8008CD70[] = { 0 };
/* Index 0 means no callback, so each table has at least two entries. */
Game1A1E50Callback D_8008CD74[] = { NULL, NULL };
Game1A1E50Callback D_8008CD7C[] = { NULL, NULL };

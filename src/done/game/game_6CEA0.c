#include "types.h"
#include <PR/os_cont.h>
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_6CEA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

/* Three strings of the task list, in ROM order, which is not the order of their use: the line func_1503FB40
 * shows while all tasks are reset, the dot it draws beside a task (used at three places, stored once), and the
 * prompt of the selected task.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const char D_80098930[] = "RESETTING ALL TASKS";
const char D_80098944[] = ".";
const char D_80098948[] = "RESET TO PLAY !";

s16 D_80084480 = 0;

void func_1503F9F0(s16 arg0, s16 *arg1, s16 *arg2) {
    /* The unit's .data half-word at 0x80084484 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s16 D_80084484 = 5;
    s8 first;
    s8 second;
    OSContPad *entry;

    entry = D_800BE728[arg0];
    D_80084484--;
    if (D_80084484 != 0) {
        *arg1 = 0;
        *arg2 = 0;
        return;
    }
    first = entry->stick_x;
    D_80084484 = 5;
    if ((first < -0x14) || (first > 0x14)) {
        *arg1 = first;
    } else {
        *arg1 = 0;
    }
    second = entry->stick_y;
    if ((second < -0x14) || (second > 0x14)) {
        *arg2 = second;
    } else {
        *arg2 = 0;
    }
    entry->stick_x = 0;
    entry->stick_y = 0;
    *arg1 = (*arg1 < -1) ? -1 : (*arg1 > 1) ? 1 : *arg1;
    *arg2 = (*arg2 < -1) ? -1 : (*arg2 > 1) ? 1 : *arg2;
}
s32 D_80084488 = 0;
s32 D_8008448C = 0;
s8 D_80084490 = 0;
u8 D_80084494 = 0;
u8 D_80084498 = 0;
char D_8008449C[] = "ERROR";

void func_1503FB08(void) {
    D_80084488 = 0;
    D_800C6850 = 0.0f;
    D_8008448C = 0;
    D_80084490 = 0x1E;
    D_80084494 = 0;
}

f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 func_10022EEC(void *);
void func_15017790(void);
void func_150177F8(void);
void *func_150417AC(void *, f32, f32, void *, s32, s32, s32, s32, f32, f32, s32);
void func_150428D4(void *, s32 *, s32 *, s32 *);
const char *func_1509CA10(s32);
s32 func_1509CA78(s32);
s32 func_1509CA98(s32);
s32 func_1509CB68(void);

/* Scroll the task menu and return the selected task, -1 on cancel or -2 while open. */
s32 func_1503FB40(Gfx **gdl, u16 cancel, u16 select) {
    u16 buttons;
    u8 visible;
    u8 step;
    s16 stickX;
    s16 stickY;
    u8 index;
    u8 row;
    s32 y;
    s32 line;
    s32 width;
    s32 height;
    s32 spacing;
    s32 count;
    s32 selected;
    s32 alpha;

    alpha = 0;
    buttons = D_800BE710[0];
    row = 0;
    line = 0;
    width = 0;
    height = 0;
    count = func_1509CB68();
    gSPDisplayList((*gdl)++, D_800859A0);
    visible = count < 19 ? count : 19;
    y = 1;
    if (D_8008448C == 0 && (buttons & 0x20) && (buttons & 0x10)) {
        D_8008448C = 60;
        func_15017790();
        func_150177F8();
    }
    if (D_8008448C != 0) {
        buttons = 0;
        D_8008448C -= D_800BE9E4;
        if (D_8008448C <= 0) {
            D_8008448C = 0;
        }
    }
    /* The selection test looks up the byte and bit separately in the US code. */
    if (buttons & select) {
        selected = func_1509CA98(D_80084498 + 1);
        if (!(D_800D2E4C[selected >> 3] & (1 << (func_1509CA98(D_80084498 + 1) & 7)))) {
            return func_1509CA98(D_80084498 + 1);
        }
    }
    if ((buttons & cancel) || (buttons & 0x4000)) {
        return -1;
    }
    func_1503F9F0(0, &stickX, &stickY);
    if (D_80084488 != 0) {
        D_800C6850 += 1.25f * (D_80084488 * D_800BE9E4);
        D_800C6850 = (D_800C6850 < -11.0f) ? -11.0f : (D_800C6850 > 11.0f) ? 11.0f : D_800C6850;
        if (fabsf(D_800C6850) >= 11.0f) {
            if (D_800BE728[0]->button & 0x2000) {
                step = 3;
            } else {
                step = 1;
            }
            if (D_80084488 == 1) {
                D_80084498 -= step;
                if (D_80084498 > count) {
                    D_80084498 += count;
                }
            } else if (D_80084488 == -1) {
                D_80084498 = (D_80084498 + step) % count;
            }
            D_80084488 = 0;
            D_800C6850 = 0.0f;
        }
    } else if ((buttons & 4) || stickY == -1) {
        D_80084488 = -1;
        D_800C6850 = 0.0f;
    } else if ((buttons & 8) || stickY == 1) {
        D_80084488 = 1;
        D_800C6850 = 0.0f;
    }
    /* Keep the byte wrap when the first row precedes the start of the list. */
    index = D_80084498 - (u8)((visible - 1) >> 1);
    if (index > count) {
        index += count;
    }
    D_80084490 -= D_800BE9E4;
    if (D_80084490 <= 0) {
        D_80084490 = 30;
        D_80084494 ^= 1;
    }
    do {
        /* Once the task flags are read, this slot holds the string length.
         * A separate local moves the visible count from sp+0x88. */
        s32 taskOrLength;
        const char *name;
        f32 textX;
        s32 selectedHeight;
        f32 textY;

        taskOrLength = func_1509CA98(index + 1);
        if (D_8008448C != 0) {
            name = D_80098930;
            func_150428D4((void *)name, &width, &height, &spacing);
        } else {
            name = func_1509CA10(taskOrLength);
            func_150428D4((void *)name, &width, &height, &spacing);
            if (D_800D2E4C[taskOrLength >> 3] & (1 << (taskOrLength & 7))) {
                if (index == D_80084498) {
                    name = D_80084494 ? D_80098948 : func_1509CA10(taskOrLength);
                    func_150428D4((void *)name, &width, &selectedHeight, &spacing);
                } else {
                    name = func_1509CA10(taskOrLength);
                }
            } else {
                name = func_1509CA10(taskOrLength);
            }
        }
        textX = D_800BE620 * 0.5f - (width >> 1);
        textY = (f32)y + 1.0f + D_800C6850;
        if (func_1509CA78(taskOrLength) & 0x80000000) {
            s32 dotWidth;
            s32 dotHeight;
            f32 dotX;
            f32 dotY;

            func_150428D4((void *)D_80098944, &dotWidth, &dotHeight, &spacing);
            dotX = D_800BE620 * 0.5f - (dotWidth >> 1);
            dotY = (f32)y + 1.0f + D_800C6850;
            /* The dot uses the previous row's alpha. */
            taskOrLength = func_10022EEC((void *)D_80098944);
            *gdl = func_150417AC(*gdl, dotX, dotY, (void *)D_80098944, 255, 255, 255, alpha,
                                 4096.0f, 4096.0f, taskOrLength);
            y += dotHeight;
            textY += dotHeight;
        }
        if (line < 3) {
            alpha = (u8)((line << 6) + 64);
        } else if (line > visible - 3) {
            alpha = (u8)((visible - line) << 6);
        } else {
            alpha = 255;
        }
        if (name == NULL) {
            name = D_8008449C;
        }
        if (D_8008448C == 0 && (index != D_80084498 || D_80084488 != 0)) {
            taskOrLength = func_10022EEC((void *)name);
            *gdl = func_150417AC(*gdl, textX, textY, (void *)name, 255, 255, 255, alpha,
                                 4096.0f, 4096.0f, taskOrLength);
        } else {
            taskOrLength = func_10022EEC((void *)name);
            *gdl = func_150417AC(*gdl, textX, textY, (void *)name, 255, 0, 0, alpha,
                                 4096.0f, 4096.0f, taskOrLength);
        }
        y += height;
        line++;
        index++;
        index %= count;
    } while (++row < visible);
    return -2;
}

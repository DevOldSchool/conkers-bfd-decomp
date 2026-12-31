#include "types.h"
#include <PR/os_cont.h>
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/task_list.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

/* Three strings of the task list, in ROM order, which is not the order of their use: the line task_list_update_and_draw
 * shows while all tasks are reset, the dot it draws beside a task (used at three places, stored once), and the
 * prompt of the selected task.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const char gTaskListResettingText[] = "RESETTING ALL TASKS";
const char gTaskListDot[] = ".";
const char gTaskListResetPrompt[] = "RESET TO PLAY !";

s16 gViewDrawDisabled = 0;

void task_list_read_stick(s16 controller, s16 *stickX, s16 *stickY) {
    /* The unit's .data half-word at 0x80084484 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s16 sTaskListStickCountdown = 5;
    s8 first;
    s8 second;
    OSContPad *entry;

    entry = gPlayerControllers[controller];
    sTaskListStickCountdown--;
    if (sTaskListStickCountdown != 0) {
        *stickX = 0;
        *stickY = 0;
        return;
    }
    first = entry->stick_x;
    sTaskListStickCountdown = 5;
    if ((first < -0x14) || (first > 0x14)) {
        *stickX = first;
    } else {
        *stickX = 0;
    }
    second = entry->stick_y;
    if ((second < -0x14) || (second > 0x14)) {
        *stickY = second;
    } else {
        *stickY = 0;
    }
    entry->stick_x = 0;
    entry->stick_y = 0;
    *stickX = (*stickX < -1) ? -1 : (*stickX > 1) ? 1 : *stickX;
    *stickY = (*stickY < -1) ? -1 : (*stickY > 1) ? 1 : *stickY;
}
s32 gTaskListScrollDirection = 0;
s32 gTaskListResetTicks = 0;
s8 gTaskListBlinkTicks = 0;
u8 gTaskListShowResetPrompt = 0;
u8 gTaskListSelectedRow = 0;
char gTaskListErrorText[] = "ERROR";

void task_list_reset_motion(void) {
    gTaskListScrollDirection = 0;
    gTaskListScrollOffsetY = 0.0f;
    gTaskListResetTicks = 0;
    gTaskListBlinkTicks = 0x1E;
    gTaskListShowResetPrompt = 0;
}

f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 strlen(const void *);
void task_reset_all(void);
void tasks_init(void);
void *text_draw(void *, f32, f32, const void *, s32, s32, s32, s32, f32, f32, s32);
void text_measure(const void *, s32 *, s32 *, s32 *);
const char *task_get_name(s32);
s32 task_get_packed_id(s32);
s32 task_find_by_list_number(s32);
s32 task_count_named(void);

/* Scroll the task menu and return the selected task, -1 on cancel or -2 while open. */
s32 task_list_update_and_draw(Gfx **gdl, u16 cancel, u16 select) {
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
    buttons = gControllerPressed[0];
    row = 0;
    line = 0;
    width = 0;
    height = 0;
    count = task_count_named();
    gSPDisplayList((*gdl)++, gTextDrawSetupDL);
    visible = count < 19 ? count : 19;
    y = 1;
    if (gTaskListResetTicks == 0 && (buttons & 0x20) && (buttons & 0x10)) {
        gTaskListResetTicks = 60;
        task_reset_all();
        tasks_init();
    }
    if (gTaskListResetTicks != 0) {
        buttons = 0;
        gTaskListResetTicks -= gFrameTicks;
        if (gTaskListResetTicks <= 0) {
            gTaskListResetTicks = 0;
        }
    }
    /* The selection test looks up the byte and bit separately in the US code. */
    if (buttons & select) {
        selected = task_find_by_list_number(gTaskListSelectedRow + 1);
        if (!(gTaskDoneBits[selected >> 3] & (1 << (task_find_by_list_number(gTaskListSelectedRow + 1) & 7)))) {
            return task_find_by_list_number(gTaskListSelectedRow + 1);
        }
    }
    if ((buttons & cancel) || (buttons & 0x4000)) {
        return -1;
    }
    task_list_read_stick(0, &stickX, &stickY);
    if (gTaskListScrollDirection != 0) {
        gTaskListScrollOffsetY += 1.25f * (gTaskListScrollDirection * gFrameTicks);
        gTaskListScrollOffsetY = (gTaskListScrollOffsetY < -11.0f) ? -11.0f : (gTaskListScrollOffsetY > 11.0f) ? 11.0f : gTaskListScrollOffsetY;
        if (fabsf(gTaskListScrollOffsetY) >= 11.0f) {
            if (gPlayerControllers[0]->button & 0x2000) {
                step = 3;
            } else {
                step = 1;
            }
            if (gTaskListScrollDirection == 1) {
                gTaskListSelectedRow -= step;
                if (gTaskListSelectedRow > count) {
                    gTaskListSelectedRow += count;
                }
            } else if (gTaskListScrollDirection == -1) {
                gTaskListSelectedRow = (gTaskListSelectedRow + step) % count;
            }
            gTaskListScrollDirection = 0;
            gTaskListScrollOffsetY = 0.0f;
        }
    } else if ((buttons & 4) || stickY == -1) {
        gTaskListScrollDirection = -1;
        gTaskListScrollOffsetY = 0.0f;
    } else if ((buttons & 8) || stickY == 1) {
        gTaskListScrollDirection = 1;
        gTaskListScrollOffsetY = 0.0f;
    }
    /* Keep the byte wrap when the first row precedes the start of the list. */
    index = gTaskListSelectedRow - (u8)((visible - 1) >> 1);
    if (index > count) {
        index += count;
    }
    gTaskListBlinkTicks -= gFrameTicks;
    if (gTaskListBlinkTicks <= 0) {
        gTaskListBlinkTicks = 30;
        gTaskListShowResetPrompt ^= 1;
    }
    do {
        /* Once the task flags are read, this slot holds the string length.
         * A separate local moves the visible count from sp+0x88. */
        s32 taskOrLength;
        const char *name;
        f32 textX;
        s32 selectedHeight;
        f32 textY;

        taskOrLength = task_find_by_list_number(index + 1);
        if (gTaskListResetTicks != 0) {
            name = gTaskListResettingText;
            text_measure(name, &width, &height, &spacing);
        } else {
            name = task_get_name(taskOrLength);
            text_measure(name, &width, &height, &spacing);
            if (gTaskDoneBits[taskOrLength >> 3] & (1 << (taskOrLength & 7))) {
                if (index == gTaskListSelectedRow) {
                    name = gTaskListShowResetPrompt ? gTaskListResetPrompt : task_get_name(taskOrLength);
                    text_measure(name, &width, &selectedHeight, &spacing);
                } else {
                    name = task_get_name(taskOrLength);
                }
            } else {
                name = task_get_name(taskOrLength);
            }
        }
        textX = gScreenWidth * 0.5f - (width >> 1);
        textY = (f32)y + 1.0f + gTaskListScrollOffsetY;
        if (task_get_packed_id(taskOrLength) & 0x80000000) {
            s32 dotWidth;
            s32 dotHeight;
            f32 dotX;
            f32 dotY;

            text_measure(gTaskListDot, &dotWidth, &dotHeight, &spacing);
            dotX = gScreenWidth * 0.5f - (dotWidth >> 1);
            dotY = (f32)y + 1.0f + gTaskListScrollOffsetY;
            /* The dot uses the previous row's alpha. */
            taskOrLength = strlen(gTaskListDot);
            *gdl = text_draw(*gdl, dotX, dotY, gTaskListDot, 255, 255, 255, alpha,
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
            name = gTaskListErrorText;
        }
        if (gTaskListResetTicks == 0 && (index != gTaskListSelectedRow || gTaskListScrollDirection != 0)) {
            taskOrLength = strlen(name);
            *gdl = text_draw(*gdl, textX, textY, name, 255, 255, 255, alpha,
                                 4096.0f, 4096.0f, taskOrLength);
        } else {
            taskOrLength = strlen(name);
            *gdl = text_draw(*gdl, textX, textY, name, 255, 0, 0, alpha,
                                 4096.0f, 4096.0f, taskOrLength);
        }
        y += height;
        line++;
        index++;
        index %= count;
    } while (++row < visible);
    return -2;
}

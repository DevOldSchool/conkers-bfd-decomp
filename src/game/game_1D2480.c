#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1D2480.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 */

typedef struct Game1D2480Effect {
    u8 pad_0[0x10];
    s32 field_10;
    u8 field_14;            // row of D_8008F900
    u8 field_15;
    u8 field_16;
    u8 field_17;
    u8 field_18;
    u8 field_19;
    u8 field_1A;
} Game1D2480Effect;

Game1D2480Effect *framebuffer_pulse_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                                s32 arg4, s32 arg5, u8 arg6, s32 arg7) {
    Game1D2480Effect *effect;

    effect = effect_create(0x5A, 0, arg7 + 0x20, 0, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->field_14 = arg0;
    effect->field_10 = arg1;
    effect->field_15 = (s8)arg2;
    effect->field_16 = (s8)arg3;
    effect->field_17 = arg4;
    effect->field_19 = arg6;
    effect->field_18 = 0;
    effect->field_1A = (s8)arg5;
    return effect;
}
void sound_set_filter(s32, void *);

void framebuffer_pulse_update(Game1D2480Effect *arg0) {
    s32 temp_v0;
    s32 temp_t8;
    s32 var_v0;

    temp_v0 = arg0->field_10;
    if (temp_v0 != 0) {
        temp_v0 -= gFrameTicks;
        if (temp_v0 <= 0) {
            effect_destroy(arg0);
            return;
        }
        arg0->field_10 = temp_v0;
    }
    if (arg0->field_19 == 0) {
        sound_set_filter(2, arg0);
    }
    var_v0 = arg0->field_15;
    temp_t8 = gFrameTicks << 1;
    if (arg0->field_18 == 0) {
        var_v0 -= temp_t8;
        if (var_v0 < 0x90) {
            var_v0 = 0x90;
            arg0->field_18 = 1;
        }
    } else {
        var_v0 += temp_t8;
        if (var_v0 >= 0x100) {
            var_v0 = 0xFF;
            arg0->field_18 = 0;
        }
    }
    arg0->field_15 = (u8)var_v0;
}
typedef void (*Func151A5130Callback)(s32 arg0, void *arg1, s16 arg2, s32 arg3);

void framebuffer_pulse_draw(s32 arg0, Game1D2480Effect *arg1, s16 arg2, s32 arg3) {
    D_8008F900[arg1->field_14](arg0, arg1, arg2, arg3);
}

typedef struct Game1D2480Command {
    u32 w0;
    u32 w1;
} Game1D2480Command;

Game1D2480Command *view_set_scissor(Game1D2480Command *, s16, s32, s32, s32, s32);
Game1D2480Command *render_set_other_mode(Game1D2480Command *, s32, s32, u8 *);

void func_151A5170(Game1D2480Command *gdl, Game1D2480Effect *arg1, s32 arg2) {
    s32 y;
    s32 pass;
    s32 left;
    s32 columns;
    s32 rows;
    s32 width;
    s32 height;
    u8 sync;

    { Game1D2480Command *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1D2480Command *command = gdl++; command->w0 = 0xFC119623; command->w1 = 0xFF2FFFFF; }
    { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(1, 8, 8) | _SHIFTL(0, 0, 8); command->w1 = _SHIFTL((u8)arg1->field_15, 24, 8) | _SHIFTL((u8)arg1->field_16, 16, 8) | _SHIFTL((u8)arg1->field_17, 8, 8) | _SHIFTL(0xFF, 0, 8); }
    view_set_scissor(gdl, arg2, 0, 0, 0, 3);
    sync = 0;
    gdl = render_set_other_mode(gdl, 0xC00, 0x0F0A4004, &sync);
    width = gViews[(u8)arg1->field_1A].width;
    height = gViews[(u8)arg1->field_1A].height;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 0) {
            left = gViews[(u8)arg1->field_1A].left;
            rows = 8;
            columns = (width > 256) ? 256 : width;
        } else {
            if (width <= 256) {
                break;
            }
            columns = width - 256;
            rows = 0x36;
            left = gViews[(u8)arg1->field_1A].left + 256.0f;
        }
        y = gViews[(u8)arg1->field_1A].top;
        while (y < gViews[(u8)arg1->field_1A].top + height) {
            if (gViews[(u8)arg1->field_1A].top + height < y + rows) {
                rows = gViews[(u8)arg1->field_1A].top + height - y;
            }
            { Game1D2480Command *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(gScreenWidth - 1, 0, 12); command->w1 = (u32)gFrameBuffers[gFrameBufferIndex]; }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((columns * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(2, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(2, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xF4, 24, 8) | _SHIFTL(left << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL((left + columns - 1) << 2, 12, 12) | _SHIFTL(((y + rows) - 1) << 2, 0, 12); }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(((columns * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(2, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(2, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(columns << 2, 12, 12) | _SHIFTL(rows << 2, 0, 12); }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL((left + columns) << 2, 12, 12) | _SHIFTL((y + rows) << 2, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(left << 2, 12, 12) | _SHIFTL(y << 2, 0, 12); }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = _SHIFTL(0, 16, 16) | _SHIFTL(0, 0, 16); }
            { Game1D2480Command *command = gdl++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
            y += rows;
        }
    }
    { Game1D2480Command *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    render_set_other_mode(gdl, 0x2C00, 0x0F0A4004, &sync);
}

void framebuffer_pulse_event(Game1D2480Effect *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = D_8008F904[arg0->field_19];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}
extern void effect_send_event(s32 *arg0, s32 arg1, s32 arg2, u8 arg3);
typedef struct {
    s32 value;
} Game1D2480DispatchDescriptor;

/* One effect kind: framebuffer_pulse_send_event copies it to a local and passes that as a list of length 1 to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1D2480DispatchDescriptor D_800A8D70 = { 90 };

void framebuffer_pulse_send_event(s32 arg0, u8 arg1) {
    Game1D2480DispatchDescriptor sp1C;

    sp1C = D_800A8D70;
    effect_send_event(&sp1C.value, 1, arg0, arg1);
}

/*
 * This unit's complete .data section, 0x8008F900-0x8008F90C plus end-of-object
 * padding to 0x8008F910: the command callback table indexed by the byte at 0x14
 * and the message callback table indexed by the byte at 0x19.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008F900[])(s32 arg0, void *arg1, s16 arg2, s32 arg3) = { (Func151A5130Callback)func_151A5170 };
void (*D_8008F904[])(void *, s32, u8) = {
    NULL,
    (void (*)(void *, s32, u8))func_151CBB6C,
};

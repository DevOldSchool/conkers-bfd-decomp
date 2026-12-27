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
void display_list_write_header(void);
void menu_text_reset(void);
s32 game_update_message(void);
s32 eeprom_write_poll(s32);
/* Defined here; frame_update_time_step's statics follow it: docs/evidence/data-layout/game_unit_defined_globals.md. */
u8 D_800BE5E0;

OSContPad **controller_read(void);

void func_150186D0(void) {
    func_10001444();
    display_list_write_header();
    menu_text_reset();
    D_800BE5E0 = 1;
    gPlayersOutMask = 0;
    D_800D18A2 = 0;
    *(s32 *)D_800D18A4 = 0;
    D_800D23A9 = 0;
    if (game_update_message() != 0) {
        do {
        } while (game_update_message() != 0);
    }
    D_8002AC60 = 1;
    D_8002AC64 = 0xDAC;
    gPlayerControllers = controller_read();
    if (eeprom_write_poll(1) != 0) {
        do {
        } while (eeprom_write_poll(1) != 0);
    }
}
s32 func_10023440(OSMesgQueue *, OSMesg *, s32);
void flare_sample_depth(void);
void func_151412BC(void);
void memory_free(s32);
void menu_update(void);
void func_1510B3B0(void);
void func_1510B51C(void);
void func_1501905C(void);
s32 level_update(void);
Gfx *render_set_color_image(Gfx *);
void func_1515D69C(void);
void effect_update_all(void);
void func_15018F80(s16);
Gfx *func_15019464(Gfx *, s16);
Gfx *func_1515D6D0(Gfx *, s32);
Gfx *func_150195A0(Gfx *, s16);
void func_15019414(void);
Gfx *func_150198FC(Gfx *);
Gfx *func_15019CC8(Gfx *, s32);
Gfx *func_15019BB8(Gfx *, s32);
Gfx *func_15019E60(Gfx *);
void *menu_draw(void *);
Gfx *hud_draw_queued_layouts(Gfx *);
void func_150347E8(void);
void func_1502E474(void);
void func_15189118(s32);
void func_15084A18(void);
void func_15125628(void);
void func_10004674(void);
void flat_asset_release_unused(void);
void placed_object_free_vertices(void);
void func_1517CFC4(void);
void display_list_submit(s32, s32);
void music_set_paused(s32);
void sound_set_paused(s32);
s32 func_151F2CDC(void);
void func_151F2BE8(void);
void func_151F2C4C(void);

s32 game_update_message(void) {
    s16 *message;
    s16 i;

    message = NULL;
    func_10023440(&gGameQueue, (OSMesg *)&message, 1);
    D_8002AC60 = 0;
    D_8002AC64 = 0x320;
    switch (*message) {
    case 2:
        flare_sample_depth();
        if (D_800DC9F0 != 0) {
            func_151412BC();
        }
        gPendingFrames--;
        if (gLevelChange != 0 && gPendingFrames == 0) {
            memory_free((s32)gDisplayLists[0]);
            memory_free((s32)D_800BE9CC);
            gDisplayLists[0] = 0;
            return 0;
        }
        break;
    case 1:
        if (gLevelChange == 0) {
            menu_update();
            if (gLevelChange == 0) {
                if (D_800BE614 != 0) {
                    display_list_write_header();
                    D_800BE614 = 0;
                }
                if (D_800D9AF0 != 0) {
                    func_1510B3B0();
                }
                if (D_800D9B18 != 0) {
                    func_1510B51C();
                }
                func_1501905C();
                if (gPaused != 0 || level_update() != 0) {
                    gDisplayListHead = render_set_color_image(gDisplayListHead);
                    func_1515D69C();
                    effect_update_all();
                    for (i = 0; i <= gViewLastIndex; i++) {
                        gViewCurrent = gViewOrder[i];
                        func_15018F80(gViewCurrent);
                        gDisplayListHead = func_15019464(gDisplayListHead, gViewCurrent);
                    }
                    if (D_800BEBA0 == 0) {
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xE1000000; command->words.w1 = (u32)D_800BEB9C;
                            command = gDisplayListHead++; command->words.w0 = 0xDD0007FF; command->words.w1 = (u32)D_800C1060; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xD9C2F9FA; command->words.w1 = 0; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x220005; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDC08000A; command->words.w1 = (u32)&D_800D9B90[gFrameBufferIndex].l[0]; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDC08060A; command->words.w1 = (u32)&D_800D9B90[gFrameBufferIndex].l[1]; }
                    }
                    {
                        Gfx *saved;

                        for (i = 0; i <= gViewLastIndex; i++) {
                            saved = gDisplayListHead;
                            gViewCurrent = gViewOrder[i];
                            gDisplayListHead = func_1515D6D0(gDisplayListHead, gViewCurrent);
                            gDisplayListHead = func_150195A0(gDisplayListHead, gViewCurrent);
                            if ((gDisplayListLimit < gDisplayListHead - gDisplayLists[gFrameBufferIndex]) ? 1 : 0) {
                                gDisplayListHead = saved;
                            }
                        }
                        gViewCurrent = 0;
                        func_15019414();
                        gDisplayListHead = func_150198FC(gDisplayListHead);
                        for (i = 0; i <= gViewLastIndex; i++) {
                            gViewCurrent = gViewOrder[i];
                            gDisplayListHead = func_1515D6D0(gDisplayListHead, gViewCurrent);
                            gDisplayListHead = func_15019CC8(gDisplayListHead, gViewCurrent);
                            if (gPaused == 0 && gViewLastIndex > 0) {
                                gDisplayListHead = func_15019BB8(gDisplayListHead, gViewCurrent);
                            }
                        }
                        gDisplayListHead = func_15019E60(gDisplayListHead);
                        if (gPaused == 0 && gViewLastIndex == 0) {
                            for (i = 0; i <= gViewLastIndex; i++) {
                                gViewCurrent = gViewOrder[i];
                                gDisplayListHead = func_15019BB8(gDisplayListHead, gViewCurrent);
                            }
                        }
                        gDisplayListHead = menu_draw(gDisplayListHead);
                        gDisplayListHead = hud_draw_queued_layouts(gDisplayListHead);
                    }
                    func_150347E8();
                    func_1502E474();
                    func_15189118(0);
                    func_15084A18();
                    func_15125628();
                    { Gfx *command = gDisplayListHead++; command->words.w0 = 0xE9000000; command->words.w1 = 0; }
                    { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDF000000; command->words.w1 = 0; }
                    func_10004674();
                    flat_asset_release_unused();
                    placed_object_free_vertices();
                    func_1517CFC4();
                    display_list_submit(0, 1);
                    gLevelStartKind = 0;
                    if (gPaused != 0) {
                        gPauseEndFrames = 2;
                    } else if (gPauseEndFrames > 0) {
                        gPauseEndFrames--;
                    }
                    if (gPaused != gPauseRequested) {
                        gPaused = gPauseRequested;
                        if (gPaused != 0) {
                            music_set_paused(1);
                            sound_set_paused(1);
                            if (func_151F2CDC() != 0) {
                                func_151F2BE8();
                            }
                        } else {
                            music_set_paused(0);
                            sound_set_paused(0);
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
        while (eeprom_write_poll(1) != 0) {
        }
        for (;;) {
        }
    }
    return 1;
}

void zone_update_all(s32);
void func_150619A8(void);
void func_1501C870(void);
void func_1502378C(void);
void func_1504A730(void);
void func_15085ABC(s16);
void func_1507C370(void);
void player_update_deaths(void);

void func_15018DFC(void) {
    zone_update_all(gFrameTicks);
    func_150619A8();
    func_1501C870();
    if (gPaused == 0) {
        if (gCutsceneState[0] == 1) {
            func_1502378C();
        } else {
            func_1504A730();
        }
        func_15085ABC(gPlayerMask);
    }
    func_1507C370();
    player_update_deaths();
}
s32 effect_draw_layer(s32, s32, s16, s32);
union Game1A1E50DisplayCommand;
union Game1A1E50DisplayCommand *func_15174B48();
union Game1A1E50DisplayCommand *func_15174AA4();
void func_1517D7B0(s32 *, s32);

s32 func_15018E88(s32 arg0, s16 arg1) {
    if (gMultiplayer == 0) {
        func_1517D7B0(&arg0, 1);
    }
    arg0 = effect_draw_layer(arg0, 0, arg1, 0);
    arg0 = effect_draw_layer(arg0, 0, arg1, 1);
    return (s32)func_15174AA4(arg0, gLevel, arg1);
}

s32 func_15018F08(s32 arg0, s16 arg1) {
    s32 value;

    value = (s32) func_15174B48(arg0, gLevel, arg1);
    arg0 = value;
    value = effect_draw_layer(value, 1, arg1, 0);
    arg0 = value;
    arg0 = effect_draw_layer(value, 1, arg1, 1);
    func_1517D7B0(&arg0, 2);
    return arg0;
}
s32 fade_is_finished(s32);
void fade_update(s32);
/* Both callers load a0 before the jal (func_15018F80: or a0,s0,zero; level_load:
 * or a0,zero,zero) although the definition in game_487D0.c ignores it. */
void func_1501B640(s32);
void func_15018F80(s16 arg0) {
    Camera *sp24;

    sp24 = &gCameras[arg0];
    gLastActivity = ACTIVITY_MAIN_UPDATE;
    if ((fade_is_finished(arg0) == 0) && (gPaused == 0)) {
        fade_update(arg0);
    }
    func_1501B640(arg0);
    D_800D3674 = (sp24->pitch < 0.0f) ? -0x3E8 : 0x1388;
    func_15172D80(arg0);
    gLastActivity = 0;
}
void frame_update_time_step(void);
void rumble_update(void);
void controllers_schedule_read(void);
void func_1502C380(void);
void func_10011BB8(void);
void func_10012020(void);
void random_set_seed(s32);
void func_1000D758(f32, f32, f32);
OSContPad **controller_read(void);
void func_15169040(s32, u8);

void func_1501905C(void) {
    gDisplayListHead = D_800BE9D8[gFrameBufferIndex];
    gPlayerControllers = controller_read();
    frame_update_time_step();
    if ((gPauseRequested != 0) && (gPaused == 0)) {
        func_15169040(0, 0x47);
    }
    rumble_update();
    controllers_schedule_read();
    func_1502C380();
    func_1000D758(gCameras->focus.x,
                  gCameras->focus.y,
                  gCameras->focus.z);
    func_10011BB8();
    if (gMenuScreen == 2) {
        random_set_seed(0x81280783);
    }
    func_10012020();
}
void placed_object_reset_texture_binding_count(void);
void memory_age_blocks(void);
void func_15034F20(void);
void view_update_projections(void);
void func_15113180(void);
void placed_object_dispatch_contacts(void);
void func_15044A28(void);
void func_15087CC0(void);
void camera_update_all(void);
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
void effect_call_first_callbacks(void);
void func_15177A94(void);
void func_151814FC(void);
void func_1517F75C(void);
void func_1517F7B4(void);
void func_15036148(void);
void func_1515D6C8(void);
void func_1509BA04(s32);
void task_run_scripts(s32);
void cutscene_update(s32);
void collision_select_layer(s32);
void func_15113E54(s32);
void func_1501EC38(s32);
void func_15020EC4(s32);
void func_1501E2F8(s32);
void func_1510FC34(s32);
void func_15094EA0(s32);
void placed_object_update_visibility(s32);
void func_1511FC20(s32);
void func_15188B74(s32);
void func_151738C4(s32);
void func_150242F8(s32, s32);
void func_151749F8(s32, s32);

s32 level_update(void) {
    s32 index;
    u8 byteIndex;

    placed_object_reset_texture_binding_count();
    func_1509BA04(0);
    task_run_scripts(2);
    gAmbientLightPriority = 0;
    memory_age_blocks();
    cutscene_update(0);
    func_15034F20();
    view_update_projections();
    collision_select_layer(0);
    func_15113180();
    if (gPaused == 0) {
        func_15113E54(1);
    }
    if (gPaused == 0) {
        placed_object_dispatch_contacts();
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
    camera_update_all();
    func_1504ADD0();
    collision_select_layer(0);
    for (index = 0; gViewLastIndex >= index; index++) {
        func_1510FC34(index);
    }
    view_update_projections();
    for (byteIndex = 0; gViewLastIndex >= byteIndex; byteIndex++) {
        func_15094EA0(byteIndex);
    }
    placed_object_update_visibility(0);
    func_151749F8(gLevel, 0);
    func_1501C860();
    func_1511FC20(gFrameBufferIndex);
    func_15188B74(0);
    if (gPaused == 0) {
        func_1516706C();
        func_151671E8();
    }
    func_1502BEE4();
    if (gMultiplayer == 0) {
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
    if (gPaused == 0) {
        func_15183D28();
        effect_call_first_callbacks();
        func_15177A94();
    }
    if (gPaused == 0) {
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
void effect_call_init_callbacks(void);
void func_1517ABB0(void);
void hud_update(void);

void func_15019414(void) {
    if (gPaused == 0) {
        effect_call_init_callbacks();
    }
    func_1517ABB0();
    if (gMultiplayer == 0) {
        hud_update();
    }
}
void func_1510B958(s32);
Gfx *level_draw(Gfx *, s16);
s32 func_1510FEA0(s32, s32);
Gfx *func_1515D6D0(Gfx *, s32);
void *view_set_scissor(void *, s16, s32, s32, s32, s32);

Gfx *func_15019464(Gfx *arg0, s16 viewport) {
    func_1510B958(viewport);
    { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[viewport].viewports[gFrameBufferIndex]; }
    arg0 = view_set_scissor(arg0, viewport, 0, 0, 0, 0);
    if (gPaused != 0) {
        return arg0;
    }
    if (D_80084480 != 0) {
        return arg0;
    }
    arg0 = (Gfx *)func_1510FEA0((s32)arg0, gLevel);
    if ((fade_is_opaque(viewport) != 0) || (gPlayersOutMask & (1 << viewport))) {
        return arg0;
    }
    return level_draw(func_1515D6D0(arg0, viewport), viewport);
}
Gfx *func_1510B7B4(Gfx *, s32);
Gfx *placed_object_draw_all(Gfx *, s32, s16);
Gfx *motion_trail_draw(Gfx *);
void *shadow_draw_all(s32, s32);
s32 actor_draw_all(void *, s32, s16);
Gfx *func_15035FE8(s32, s32);
Gfx *func_15188D00(Gfx *, s32, s16);

Gfx *func_150195A0(Gfx *arg0, s16 view) {
    Camera *sp2C = &gCameras[view];

    if (gPaused != 0) {
        return arg0;
    }
    if (D_80084480 != 0) {
        return arg0;
    }
    if ((fade_is_opaque(view) != 0) || (gPlayersOutMask & (1 << view))) {
        return arg0;
    }
    if (gViewLastIndex > 0) {
        arg0 = func_1515D6D0(func_1510B7B4(arg0, view), view);
        func_1510B958(view);
        { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[view].viewports[gFrameBufferIndex]; }
        arg0 = view_set_scissor(arg0, view, 0, 0, 0, 0);
    }
    arg0 = placed_object_draw_all(arg0, 1, view);
    if (gMotionTrailMode == 2) {
        arg0 = motion_trail_draw(arg0);
    }
    arg0 = func_15035FE8(actor_draw_all(view_set_scissor(shadow_draw_all(effect_draw_layer(effect_draw_layer((s32)arg0, 6, view, 0), 6, view, 1), view), view, 0, 0, 0, 0), 1, view), view);
    { Gfx *command = arg0++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    if (sp2C->specialFlags & 1) {
        arg0 = (Gfx *)func_15018F08((s32)placed_object_draw_all((Gfx *)func_15018E88((s32)arg0, view), 0, view), view);
    } else {
        arg0 = (Gfx *)func_15018E88((s32)placed_object_draw_all((Gfx *)func_15018F08((s32)arg0, view), 0, view), view);
    }
    return (Gfx *)effect_draw_layer(effect_draw_layer(actor_draw_all(func_15188D00(func_15188D00(arg0, 0, view), 1, view), 2, view), 2, view, 0), 2, view, 1);
}

/* u32, not the SDK macro's unsigned int: IDO folds the constant fields below, as the reference does, only with the u32 form. */
#undef _SHIFTL
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

Gfx *framebuffer_draw_copy(Gfx *, u16 *, s32, s32);
void framebuffer_blur(void *);
Gfx *render_set_color_image(Gfx *);
Gfx *func_1517E28C(Gfx *, s32);
Gfx *func_15172F70(Gfx *);
Gfx *func_15181EE0(Gfx *);
Gfx *func_1517F564(Gfx *);
Gfx *hud_draw_in_play(Gfx *);
void *sprite_draw_end(void *);

Gfx *func_150198FC(Gfx *gdl) {
    /* The unit's .data byte at 0x80082F90 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s8 D_80082F90 = 0;

    if (gMotionTrailMode == 1) {
        gdl = motion_trail_draw(gdl);
    }
    if (gViewLastIndex != 0) {
        gViewCurrent = gViewLastIndex + 1;
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[gViewCurrent].viewports[0]; }
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews->viewports[0]; }
    }
    gdl = view_set_scissor(gdl, 0xFF, 0, 0, 0, 0);
    if (gPaused != 0) {
        if (D_80082F90 == 0) {
            { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(gScreenWidth - 1, 0, 12); command->words.w1 = (u32)gDepthBuffer; }
            { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)0 * 4.0f), 12, 12) | _SHIFTL((s32)((f32)0 * 4.0f), 0, 12); command->words.w1 = _SHIFTL(0, 24, 2) | _SHIFTL((s32)((f32)gScreenWidth * 4.0f), 12, 12) | _SHIFTL((s32)((f32)gScreenHeight * 4.0f), 0, 12); }
            gdl = render_set_color_image(framebuffer_draw_copy(gdl, gFrameBuffers[1 - gFrameBufferIndex], 0, 1));
            D_80082F90 = 1;
        } else if (D_80082F90 < 5) {
            D_80082F90++;
            framebuffer_blur(gDepthBuffer);
        }
        gdl = framebuffer_draw_copy(gdl, gDepthBuffer, 0, 1);
    } else {
        D_80082F90 = 0;
    }
    if (fade_is_opaque(0) == 0) {
        gdl = func_15181EE0(func_15172F70(func_1517E28C(gdl, gLevel)));
    }
    gdl = func_1517F564(gdl);
    if (gPaused == 0 && gPauseRequested == 0) {
        gdl = hud_draw_in_play(gdl);
    }
    return sprite_draw_end((void *)effect_draw_layer(effect_draw_layer((s32)gdl, 3, 0, 0), 3, 0, 1));
}
s32 func_1517F4D8(s32, s32);
s32 fade_draw(s32, s32);
s32 wipe_draw(s32, s32);
s32 func_1507DB6C(s32, s32);

Gfx *func_15019BB8(Gfx *gdl, s32 arg1) {
    { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[arg1].viewports[gFrameBufferIndex]; }
    gdl = view_set_scissor(gdl, arg1, 0, 0, 0, 0);
    gdl = (Gfx *)func_1517F4D8((s32)gdl, arg1);
    gdl = (Gfx *)fade_draw((s32)gdl, arg1);
    gdl = (Gfx *)wipe_draw((s32)gdl, arg1);
    if ((gPlayersOutMask & (1 << arg1)) || (D_800D18A2 & (1 << arg1))) {
        gdl = (Gfx *)func_1507DB6C((s32)gdl, arg1);
    }
    gdl = (Gfx *)effect_draw_layer((s32)gdl, 4, arg1, 0);
    return (Gfx *)effect_draw_layer((s32)gdl, 4, arg1, 1);
}

Gfx *func_15019CC8(Gfx *commands, s32 viewport) {
    { Gfx *command = commands++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[viewport].viewports[gFrameBufferIndex]; }
    commands = view_set_scissor(commands, viewport, 0, 0, 0, 0);
    { Gfx *command = commands++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    { Gfx *command = commands++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)&gViews[viewport].matrices[gFrameBufferIndex]; }
    if (gLevel == LEVEL_FRONTEND) {
        commands = (Gfx *)actor_draw_all(commands, 6, viewport);
    }
    commands = (Gfx *)effect_draw_layer((s32)commands, 5, 0, 0);
    commands = (Gfx *)effect_draw_layer((s32)commands, 5, 0, 1);
    { Gfx *command = commands++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)&gViews[viewport].matrices[gFrameBufferIndex]; }
    { Gfx *command = commands++; command->words.w0 = 0xDA380005; command->words.w1 = (u32)(gViewMatrices[gFrameBufferIndex] + (viewport << 6)); }
    return commands;
}
Gfx *hud_draw_screen(Gfx *);
Gfx *hud_draw_queued_layouts(Gfx *);

Gfx *func_15019E60(Gfx *arg0) {
    if (gViewLastIndex != 0) {
        gViewCurrent = gViewLastIndex + 1;
        { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[gViewCurrent].viewports[0]; }
    } else {
        { Gfx *command = arg0++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews->viewports[0]; }
    }
    return hud_draw_queued_layouts(hud_draw_screen(view_set_scissor(arg0, 0xFF, 0, 0, 0, 0)));
}
void func_150A019C(void);

void frame_update_time_step(void) {
    static f32 history[10]; /* 0x800BE5E8 */
    s32 ticks;
    f32 total;
    s32 i;

    ticks = gFrameTicks;
    gFrameTicksUnscaled = ticks;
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
    gFrameSteps = D_800BE5E0 >> 1;
    if (gFrameTimeStep) {
        gFrameTimeStepInverse = 1.0f / gFrameTimeStep;
    } else {
        gFrameTimeStepInverse = 0.0f;
        gFrameTimeStep = 0.0f;
    }
    gDisplayTicks += ticks;
    D_800BE9B0 = gDisplayTicks % 30;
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

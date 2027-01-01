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

/* The US handlers are stubs. Their names identify slots in gDisplayListCheckCallbacks.
 * See docs/evidence/names/display_list_shadow_names.md for the opcode map. */
void display_list_handle_vtx(void);
void display_list_handle_default(s32);
void display_list_handle_modify_vtx(s32);
void display_list_handle_cull_dl(s32);
void display_list_handle_branch_z(s32);
void display_list_handle_line3d(s32);
void display_list_handle_rdp_half_1(s32);
void display_list_handle_rdp_half_2(s32);
void display_list_handle_set_key_gb(s32);
void display_list_handle_set_key_r(s32);
void display_list_handle_quad(s32);
void display_list_handle_tri2(s32);
void display_list_handle_tri4(s32);
void display_list_handle_tri1(s32);
void display_list_handle_load_tlut(s32);
void display_list_handle_load_tile(s32);
void display_list_handle_rdp_tile_sync(s32);
void display_list_handle_rdp_full_sync(s32);
void display_list_handle_rdp_pipe_sync(s32);
void display_list_handle_rdp_load_sync(s32);
void display_list_handle_set_combine(s32);
void display_list_handle_dl(s32);
void display_list_handle_set_other_mode_h(s32);
void display_list_handle_set_other_mode_l(s32);
void display_list_handle_set_convert(s32);
void display_list_handle_set_scissor(s32);
void display_list_handle_noop(s32);
void display_list_handle_sp_noop(s32);
void display_list_handle_set_cimg(s32);
void display_list_handle_set_zimg(s32);
void display_list_handle_set_timg(s32);
void display_list_handle_set_env_color(s32);
void display_list_handle_set_prim_color(s32);
void display_list_handle_set_blend_color(s32);
void display_list_handle_set_fog_color(s32);
void display_list_handle_special_3(s32);
void display_list_handle_special_2(s32);
void display_list_handle_special_1(s32);
void display_list_handle_dma_io(s32);
void display_list_handle_set_fill_color(s32);
void display_list_handle_fill_rect(s32);
void display_list_handle_tex_rect(s32);
void display_list_handle_tex_rect_flip(s32);
void display_list_handle_load_block(s32);
void display_list_handle_set_tile(s32);
void display_list_handle_set_tile_size(s32);
void display_list_handle_end_dl(s32);
void display_list_handle_pop_mtx(s32);
void display_list_handle_mtx(s32);
void display_list_handle_geometry_mode(s32);
void display_list_handle_load_ucode(s32);
void display_list_handle_move_mem(s32);
void display_list_handle_move_word(s32);
void display_list_handle_set_prim_depth(s32);
void display_list_handle_texture(s32);
void display_list_handle_rdp_set_other_mode(s32);

typedef void (*DisplayListCheckHandler)(void *);

/*
 * This unit's .data from 0x800844B0: the 256-entry handler table indexed by a display-list
 * command's opcode byte, then the word display_list_call_handlers_around passes to flat_asset_find_cached_index, with
 * end-of-object padding to 0x800848C0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
DisplayListCheckHandler gDisplayListCheckCallbacks[256] = {
    /* 0x00 */ (DisplayListCheckHandler)display_list_handle_noop,
    /* 0x01 */ (DisplayListCheckHandler)display_list_handle_vtx,
    /* 0x02 */ (DisplayListCheckHandler)display_list_handle_modify_vtx,
    /* 0x03 */ (DisplayListCheckHandler)display_list_handle_cull_dl,
    /* 0x04 */ (DisplayListCheckHandler)display_list_handle_branch_z,
    /* 0x05 */ (DisplayListCheckHandler)display_list_handle_tri1,
    /* 0x06 */ (DisplayListCheckHandler)display_list_handle_tri2,
    /* 0x07 */ (DisplayListCheckHandler)display_list_handle_quad,
    /* 0x08 */ (DisplayListCheckHandler)display_list_handle_line3d,
    /* 0x09 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x0A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x0B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x0C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x0D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x0E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x0F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x10 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x11 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x12 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x13 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x14 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x15 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x16 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x17 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x18 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x19 */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x1A */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x1B */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x1C */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x1D */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x1E */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x1F */ (DisplayListCheckHandler)display_list_handle_tri4,
    /* 0x20 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x21 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x22 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x23 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x24 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x25 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x26 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x27 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x28 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x29 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x2A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x2B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x2C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x2D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x2E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x2F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x30 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x31 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x32 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x33 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x34 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x35 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x36 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x37 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x38 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x39 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x3A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x3B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x3C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x3D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x3E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x3F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x40 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x41 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x42 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x43 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x44 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x45 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x46 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x47 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x48 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x49 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x4A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x4B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x4C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x4D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x4E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x4F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x50 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x51 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x52 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x53 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x54 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x55 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x56 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x57 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x58 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x59 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x5A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x5B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x5C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x5D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x5E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x5F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x60 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x61 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x62 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x63 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x64 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x65 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x66 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x67 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x68 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x69 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x6A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x6B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x6C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x6D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x6E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x6F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x70 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x71 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x72 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x73 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x74 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x75 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x76 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x77 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x78 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x79 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x7A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x7B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x7C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x7D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x7E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x7F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x80 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x81 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x82 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x83 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x84 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x85 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x86 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x87 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x88 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x89 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x8A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x8B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x8C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x8D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x8E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x8F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x90 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x91 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x92 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x93 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x94 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x95 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x96 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x97 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x98 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x99 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x9A */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x9B */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x9C */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x9D */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x9E */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0x9F */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA0 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA1 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA2 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA3 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA4 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA5 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA6 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA7 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA8 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xA9 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xAA */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xAB */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xAC */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xAD */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xAE */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xAF */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB0 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB1 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB2 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB3 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB4 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB5 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB6 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB7 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB8 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xB9 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xBA */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xBB */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xBC */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xBD */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xBE */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xBF */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC0 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC1 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC2 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC3 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC4 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC5 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC6 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC7 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC8 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xC9 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xCA */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xCB */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xCC */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xCD */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xCE */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xCF */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xD0 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xD1 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xD2 */ (DisplayListCheckHandler)display_list_handle_default,
    /* 0xD3 */ (DisplayListCheckHandler)display_list_handle_special_3,
    /* 0xD4 */ (DisplayListCheckHandler)display_list_handle_special_2,
    /* 0xD5 */ (DisplayListCheckHandler)display_list_handle_special_1,
    /* 0xD6 */ (DisplayListCheckHandler)display_list_handle_dma_io,
    /* 0xD7 */ (DisplayListCheckHandler)display_list_handle_texture,
    /* 0xD8 */ (DisplayListCheckHandler)display_list_handle_pop_mtx,
    /* 0xD9 */ (DisplayListCheckHandler)display_list_handle_geometry_mode,
    /* 0xDA */ (DisplayListCheckHandler)display_list_handle_mtx,
    /* 0xDB */ (DisplayListCheckHandler)display_list_handle_move_word,
    /* 0xDC */ (DisplayListCheckHandler)display_list_handle_move_mem,
    /* 0xDD */ (DisplayListCheckHandler)display_list_handle_load_ucode,
    /* 0xDE */ (DisplayListCheckHandler)display_list_handle_dl,
    /* 0xDF */ (DisplayListCheckHandler)display_list_handle_end_dl,
    /* 0xE0 */ (DisplayListCheckHandler)display_list_handle_sp_noop,
    /* 0xE1 */ (DisplayListCheckHandler)display_list_handle_rdp_half_1,
    /* 0xE2 */ (DisplayListCheckHandler)display_list_handle_set_other_mode_l,
    /* 0xE3 */ (DisplayListCheckHandler)display_list_handle_set_other_mode_h,
    /* 0xE4 */ (DisplayListCheckHandler)display_list_handle_tex_rect,
    /* 0xE5 */ (DisplayListCheckHandler)display_list_handle_tex_rect_flip,
    /* 0xE6 */ (DisplayListCheckHandler)display_list_handle_rdp_load_sync,
    /* 0xE7 */ (DisplayListCheckHandler)display_list_handle_rdp_pipe_sync,
    /* 0xE8 */ (DisplayListCheckHandler)display_list_handle_rdp_tile_sync,
    /* 0xE9 */ (DisplayListCheckHandler)display_list_handle_rdp_full_sync,
    /* 0xEA */ (DisplayListCheckHandler)display_list_handle_set_key_gb,
    /* 0xEB */ (DisplayListCheckHandler)display_list_handle_set_key_r,
    /* 0xEC */ (DisplayListCheckHandler)display_list_handle_set_convert,
    /* 0xED */ (DisplayListCheckHandler)display_list_handle_set_scissor,
    /* 0xEE */ (DisplayListCheckHandler)display_list_handle_set_prim_depth,
    /* 0xEF */ (DisplayListCheckHandler)display_list_handle_rdp_set_other_mode,
    /* 0xF0 */ (DisplayListCheckHandler)display_list_handle_load_tlut,
    /* 0xF1 */ (DisplayListCheckHandler)display_list_handle_rdp_half_2,
    /* 0xF2 */ (DisplayListCheckHandler)display_list_handle_set_tile_size,
    /* 0xF3 */ (DisplayListCheckHandler)display_list_handle_load_block,
    /* 0xF4 */ (DisplayListCheckHandler)display_list_handle_load_tile,
    /* 0xF5 */ (DisplayListCheckHandler)display_list_handle_set_tile,
    /* 0xF6 */ (DisplayListCheckHandler)display_list_handle_fill_rect,
    /* 0xF7 */ (DisplayListCheckHandler)display_list_handle_set_fill_color,
    /* 0xF8 */ (DisplayListCheckHandler)display_list_handle_set_fog_color,
    /* 0xF9 */ (DisplayListCheckHandler)display_list_handle_set_blend_color,
    /* 0xFA */ (DisplayListCheckHandler)display_list_handle_set_prim_color,
    /* 0xFB */ (DisplayListCheckHandler)display_list_handle_set_env_color,
    /* 0xFC */ (DisplayListCheckHandler)display_list_handle_set_combine,
    /* 0xFD */ (DisplayListCheckHandler)display_list_handle_set_timg,
    /* 0xFE */ (DisplayListCheckHandler)display_list_handle_set_zimg,
    /* 0xFF */ (DisplayListCheckHandler)display_list_handle_set_cimg,
};
s32 gDisplayListCheckTextureImage[] = { 0 };
void display_list_check_commands(Gfx *, Gfx *, Gfx *);

void display_list_check(Gfx *start, Gfx *end) {
    s32 i;

    gDisplayListCheckPipeSyncPending = gDisplayListCheckTextureImage[0] = 0;
    gDisplayListCheckDepth = 0;
    for (i = 0; i < 16; i++) {
        gDisplayListCheckSegments[i] = -1;
    }
    gDisplayListCheckSegments[0] = 0;
    display_list_check_commands(start, end, 0);
}
void game_raise_syscall(void);
void exception_raise_syscall_runtime(void);
s32 display_list_test_vertex_command(u32 *);
s32 display_list_test_triangle_command(u32 *);
s32 display_list_test_list_command(s32 *);
void display_list_call_handlers_around(Gfx *);

void display_list_check_commands(Gfx *start, Gfx *end, Gfx *caller) {
    Gfx *cmd;
    s32 requiresSync;
    u32 address;
    s32 invalidCommand;
    u32 segment;

    invalidCommand = 0;
    cmd = start;
    while ((end == 0 && cmd->dma.cmd != (s8) G_ENDDL) || (end != 0 && cmd < end)) {
        requiresSync = 0;
        switch (cmd->dma.cmd) {
            case (s8) G_DL:
                address = cmd->words.w1;
                invalidCommand = display_list_test_list_command((s32 *) cmd);
                segment = (address >> 24) & 0xF;
                address &= 0xFFFFFF;
                address += gDisplayListCheckSegments[segment];
                address |= 0x80000000;
                if (++gDisplayListCheckDepth == 20) {
                    display_list_call_handlers_around(cmd);
                    gLastActivity = 0xC00005B;
                    game_raise_syscall();
                }
                if (address > 0x80000000 && address < 0xA0000000 && !(address & 7)) {
                    display_list_check_commands((Gfx *) address, 0, cmd);
                } else {
                    display_list_call_handlers_around(cmd);
                    gLastActivity = 0xC00005B;
                    game_raise_syscall();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                    exception_raise_syscall_runtime();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                }
                if (gDisplayListCheckDepth > 0) {
                    gDisplayListCheckDepth--;
                } else {
                    gLastActivity = 0xC00005B;
                    game_raise_syscall();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                    exception_raise_syscall_runtime();
                    gFrameBufferIndex = 1 - gFrameBufferIndex;
                }
                break;
            case (s8) G_RDPPIPESYNC:
                gDisplayListCheckPipeSyncPending = 0;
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
                gDisplayListCheckPipeSyncPending = 1;
                break;
            case 5:
                invalidCommand = display_list_test_triangle_command(&cmd->words.w0);
                gDisplayListCheckPipeSyncPending = 1;
                break;
            case 1:
                invalidCommand = display_list_test_vertex_command(&cmd->words.w0);
                break;
            case (s8) G_SETTIMG:
                gDisplayListCheckTextureImage[0] = cmd->words.w1;
                break;
            case -0x01:
                requiresSync = 1;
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
                requiresSync = 1;
                break;
            case -0x16:
            case -0x15:
                requiresSync = 1;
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
                game_raise_syscall();
                break;
        }
        if (requiresSync && gDisplayListCheckPipeSyncPending) {
            display_list_call_handlers_around(cmd);
            gDisplayListCheckPipeSyncPending = 0;
            gLastActivity = 0xC00005B;
            game_raise_syscall();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
            exception_raise_syscall_runtime();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
        }
        if (invalidCommand) {
            invalidCommand = 0;
            display_list_call_handlers_around(cmd);
            gLastActivity = 0xC00005B;
            game_raise_syscall();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
            exception_raise_syscall_runtime();
            gFrameBufferIndex = 1 - gFrameBufferIndex;
        }
        cmd++;
    }
}
s32 display_list_test_address(s32 address) {
    if (address & 7) {
        return 1;
    }
    return 0;
}
void display_list_handle_default(s32 commandAddress) {

}
s32 display_list_test_vertex_command(u32 *words) {
    s32 firstVertex = (words[0] >> 1) & 0x7F;
    s32 vertexCount = (words[0] >> 12) & 0xFF;
    firstVertex -= vertexCount;
    if (firstVertex < 0) {
        return 1;
    }
    return display_list_test_address(words[1]);
}
void display_list_handle_vtx(void) {

}
void display_list_handle_modify_vtx(s32 commandAddress) {
}
void display_list_handle_cull_dl(s32 commandAddress) {
}
void display_list_handle_branch_z(s32 commandAddress) {
}
void display_list_handle_line3d(s32 commandAddress) {
}
void display_list_handle_rdp_half_1(s32 commandAddress) {
}
void display_list_handle_rdp_half_2(s32 commandAddress) {
}
void display_list_handle_set_key_gb(s32 commandAddress) {
}
void display_list_handle_set_key_r(s32 commandAddress) {
}
void display_list_handle_quad(s32 commandAddress) {
}
void display_list_handle_tri2(s32 commandAddress) {
}
void display_list_handle_tri4(s32 commandAddress) {
}
s32 display_list_test_triangle_command(u32 *words) {
    u32 hi = (*words >> 16) & 0xFF;
    u32 mid = (*words >> 8) & 0xFF;
    u32 lo = *words & 0xFF;

    if ((hi & 1) || (mid & 1) || (lo & 1)) {
        return 1;
    }
    return 0;
}
void display_list_handle_tri1(s32 commandAddress) {
}
void display_list_handle_load_tlut(s32 commandAddress) {
}
void display_list_handle_load_tile(s32 commandAddress) {
}
void display_list_handle_rdp_tile_sync(s32 commandAddress) {
}
void display_list_handle_rdp_full_sync(s32 commandAddress) {
}
void display_list_handle_rdp_pipe_sync(s32 commandAddress) {
}
void display_list_handle_rdp_load_sync(s32 commandAddress) {
}
void display_list_handle_set_combine(s32 commandAddress) {
}
s32 display_list_test_list_command(s32 *words) {
    return display_list_test_address(words[1]);
}
void display_list_handle_dl(s32 commandAddress) {
}
void display_list_handle_set_other_mode_h(s32 commandAddress) {

}
void display_list_handle_set_other_mode_l(s32 commandAddress) {

}
void display_list_handle_set_convert(s32 commandAddress) {

}
void display_list_handle_set_scissor(s32 commandAddress) {

}
void display_list_handle_noop(s32 commandAddress) {

}
void display_list_handle_sp_noop(s32 commandAddress) {

}
void display_list_handle_set_cimg(s32 commandAddress) {

}
void display_list_handle_set_zimg(s32 commandAddress) {

}
void display_list_handle_set_timg(s32 commandAddress) {

}
void display_list_handle_set_env_color(s32 commandAddress) {

}
void display_list_handle_set_prim_color(s32 commandAddress) {

}
void display_list_handle_set_blend_color(s32 commandAddress) {

}
void display_list_handle_set_fog_color(s32 commandAddress) {

}
void display_list_handle_special_3(s32 commandAddress) {

}
void display_list_handle_special_2(s32 commandAddress) {

}
void display_list_handle_special_1(s32 commandAddress) {

}
void display_list_handle_dma_io(s32 commandAddress) {

}
void display_list_handle_set_fill_color(s32 commandAddress) {

}
void display_list_handle_fill_rect(s32 commandAddress) {

}
void display_list_handle_tex_rect(s32 commandAddress) {

}
void display_list_handle_tex_rect_flip(s32 commandAddress) {

}
void display_list_handle_load_block(s32 commandAddress) {

}
void display_list_handle_set_tile(s32 commandAddress) {

}
void display_list_handle_set_tile_size(s32 commandAddress) {

}
void display_list_handle_end_dl(s32 commandAddress) {

}
void display_list_handle_pop_mtx(s32 commandAddress) {

}
void display_list_handle_mtx(s32 commandAddress) {

}
void display_list_handle_geometry_mode(s32 commandAddress) {

}
void display_list_unassigned_noop(void) {

}
void display_list_handle_load_ucode(s32 commandAddress) {

}
void display_list_handle_move_mem(s32 commandAddress) {

}
void display_list_handle_move_word(s32 commandAddress) {

}

void display_list_call_handlers_in_range(Gfx *listStart, Gfx *firstCommand, Gfx *lastCommand) {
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
    cmd = listStart;
    // G_DL can move cmd to another display list. Compare the addresses across lists.
    while ((u32)lastCommand >= (u32)cmd || depth > 0) {
        if (cmd == firstCommand) {
            active = 1;
        }
        opcode = cmd->dma.cmd;
        if (active) {
            gDisplayListCheckCallbacks[opcode](cmd);
        }
        if (cmd == lastCommand) {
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
                // RULE-EXCEPTION: compiler-deleted matrix test (maintainer ruling 2027-01-01).
                // US advances directly at 0x15040C88. Removing the test exchanges active and the -1 sentinel
                // between $a2 and $t0. The ECTS matrix address calculation is inferred and is omitted here.
                // rom-evidence: ECTS 0x1503CAB0 tests active ($t0) for G_MTX. Both paths reach 0x1503CAB8.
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

void display_list_call_handlers_around(Gfx *command) {
    s32 i;

    for (i = 0; i < 16; i++) {
    }
    for (i = -20; i < 10; i++) {
        gDisplayListCheckCallbacks[*(u8 *)&command[i]](&command[i]);
    }
    if (gDisplayListCheckTextureImage[0] != 0) {
        // RULE-EXCEPTION: interchangeable dead re-assignment (v0 is discarded), a later write of i keeps the loop exit slti $at,$s0,0xA at 0x15040D24; a bare call or a separate local scores 837 (li $s2,10; bnel); i = 0 with a mixed [i]/[0] index also scores 0
        i = flat_asset_find_cached_index(gDisplayListCheckTextureImage[0]);
    }
}
void display_list_handle_set_prim_depth(s32 commandAddress) {

}
void display_list_handle_texture(s32 commandAddress) {

}
void display_list_handle_rdp_set_other_mode(s32 commandAddress) {

}

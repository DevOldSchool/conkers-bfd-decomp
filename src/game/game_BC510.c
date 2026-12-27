#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include <PR/gbi.h>
#include "game_render_view.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_BC510.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * This source unit is fully implemented.
 */

/* Positions of the six pieces of the health display (hud_draw_health), then the display's hidden and shown positions, x, y, z each.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s16 gHealthPieceOffsets[6][3] = {
    { -83, 0, -166 },
    { 83, 0, -166 },
    { -83, 0, 0 },
    { 83, 0, 0 },
    { -83, 0, 166 },
    { 83, 0, 166 },
};
const s16 gHealthDisplayPositions[6] = { -1500, 580, -1668, -600, 580, -1668 };

void air_bubbles_reset(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        gAirBubbles[i].state = 0;
    }
    gAirBubbleTicks = 0;
}
void hud_update_health(void);
void air_bubbles_update(void);
void air_gauge_update(void);

void hud_update(void) {
    hud_update_health();
    air_bubbles_update();
    air_gauge_update();
}
void hud_drop_health_piece(void);
void hud_add_health_piece(void);
void memory_set_tag(void *, s32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
void hud_update_health(void) {
    s32 timer;
    s32 i;
    s32 j;
    f32 step;
    s32 n;
    FallingHealthPiece *node;
    FallingHealthPiece **prev;
    f32 inc;

    node = gFallingHealthPieces;
    prev = &gFallingHealthPieces;
    while (node != NULL) {
        node->velocity[1] -= 5.0f;
        node->position[0] += node->velocity[0];
        node->position[1] += node->velocity[1];
        node->position[2] += node->velocity[2];
        node->rotation[0] += node->spin[0];
        node->rotation[1] += node->spin[1];
        node->rotation[2] += node->spin[2];
        timer = node->timer;
        timer -= gFrameTicks;
        if (timer <= 0) {
            *prev = node->next;
            memory_set_tag(node, 3);
        } else {
            node->timer = timer;
            prev = &node->next;
        }
        node = node->next;
    }
    if (D_800CC49A < gHealthPiecesTarget) {
        gHealthDisplayTicks = 0xF0;
        while (D_800CC49A != gHealthPiecesTarget) {
            gHealthPiecesTarget--;
            if (gHealthDisplayPosition.x == (f32)gHealthDisplayPositions[3]) {
                hud_drop_health_piece();
            }
        }
        sound_play_with_pan(0x1A6, 0x7FFF, 0x40, 0, 0);
    } else if (gHealthPiecesTarget < D_800CC49A) {
        gHealthDisplayTicks = 0xF0;
        while (D_800CC49A != gHealthPiecesTarget) {
            gHealthPiecesTarget++;
            if (gHealthDisplayPosition.x == (f32)gHealthDisplayPositions[3]) {
                hud_add_health_piece();
            }
        }
    }
    if (gHealthDisplayTicks != 0) {
        if (gHealthDisplayPosition.x == (f32)gHealthDisplayPositions[3]) {
            gHealthDisplayTicks -= gFrameTicks;
            if (gHealthDisplayTicks <= 0) {
                gHealthDisplayTicks = 0;
            }
            for (j = 0; j != 4; j += 2) {
                for (i = 0; i < gFrameTicks; i++) {
                    gHealthDisplaySpin[j] += gHealthDisplayAngle[j] * -0.1f;
                    gHealthDisplaySpin[j] *= 0.85f;
                    gHealthDisplayAngle[j] += gHealthDisplaySpin[j] * (f32)gFrameTicks;
                }
            }
        } else if (gHealthPiecesTarget < gHealthPiecesShown) {
            gHealthDisplayPosition.x += 50.0f * gFrameTicks;
            if ((f32)gHealthDisplayPositions[3] <= gHealthDisplayPosition.x) {
                gHealthDisplayPosition.x = gHealthDisplayPositions[3];
                n = gHealthPiecesShown - gHealthPiecesTarget;
                for (i = 0; i < n; i++) {
                    hud_drop_health_piece();
                }
                sound_play_with_pan(0x1A6, 0x7FFF, 0x40, 0, 0);
            }
        } else {
            gHealthDisplayPosition.x += 50.0f * gFrameTicks;
            if ((f32)gHealthDisplayPositions[3] <= gHealthDisplayPosition.x) {
                gHealthDisplayPosition.x = gHealthDisplayPositions[3];
                n = gHealthPiecesTarget - gHealthPiecesShown;
                for (i = 0; i < n; i++) {
                    hud_add_health_piece();
                }
            }
        }
    } else if (gHealthDisplayPosition.x != (f32)gHealthDisplayPositions[0]) {
        step = (gHealthDisplayPositions[3] - gHealthDisplayPosition.x) * 0.1f;
        step = MAX(0.01f, step);
        gHealthDisplayPosition.x -= step * gFrameTicks;
        if (gHealthDisplayPosition.x < (f32)gHealthDisplayPositions[0]) {
            gHealthDisplayPosition.x = gHealthDisplayPositions[0];
        }
    }
    for (i = 0; i < 6; i++) {
        if (gHealthPieceScales[i] != 1.0f) {
            inc = gFrameTicks * 0.03f;
            gHealthPieceScales[i] += inc;
            if (gHealthPieceScales[i] > 1.0f) {
                gHealthPieceScales[i] = 1.0f;
            }
        }
    }
}

void *memory_alloc(s32, s32, s32, s32);
void guMtxL2F(void *, s32);
void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void hud_drop_health_piece(void) {
    f32 matrix[4][4];
    f32 unused;
    FallingHealthPiece *node;
    f32 value;

    gHealthPiecesShown--;
    gHealthDisplaySpin[0] = (f32)(random_u32() % 5U);
    value = gHealthDisplaySpin[0];
    gHealthDisplaySpin[2] = sqrtf(25.0f - value * value);
    node = memory_alloc(sizeof(*node), 1, 1, 0);
    node->next = gFallingHealthPieces;
    gFallingHealthPieces = node;
    guMtxL2F(matrix, (s32)&gHealthPieceMatrices[gHealthPiecesShown][gFrameBufferIndex ^ 1]);
    matrix_decompose((u8 *)matrix, (s32)&node->position[0],
                  (s32)&node->position[1], (s32)&node->position[2],
                  (s32)&node->rotation[0], (s32)&node->rotation[1],
                  (s32)&node->rotation[2], (s32)&unused, (s32)&unused,
                  (s32)&unused);
    node->velocity[0] = (f32)((random_u32() & 0xFU) + 10);
    node->velocity[1] = (f32)((random_u32() & 0x1FU) + 20);
    node->velocity[2] = 0.0f;
    node->spin[0] = (f32)(random_u32() & 0xFU);
    node->spin[1] = (f32)(random_u32() & 0xFU);
    node->spin[2] = (f32)(random_u32() & 0xFU);
    node->timer = 0x78;
}

void hud_add_health_piece(void) {
    gHealthPieceScales[gHealthPiecesShown] = 0.0f;
    gHealthPiecesShown += 1;
}

typedef struct GameBC510Model {
    u8 pad0[0x75];
    u8 flags;
    u8 pad076[0xB2];
    u8 unk_128;
    u8 pad129[3];
    u16 unk_12C;
    u8 pad12E[0x6C];
    u8 unk_19A;
    u8 pad19B[0x13];
    s8 unk_1AE;
} GameBC510Model;

/* 0x32C-byte player records. */

void air_bubbles_update(void) {
    AirBubble *entry;
    s32 timer;
    // RULE-EXCEPTION: uninitialised read, enabled stays unset when duration != 0 (lw t2,0x44(sp) at 0x1508FB30 reads a slot stored only on the other paths); enabled = 1 there scores 1600
    s32 enabled;
    // RULE-EXCEPTION: reuse, value holds the gAirBubbleTicks countdown and then the player level (lui v1,%hi(gActors) at 0x1508FA28 moves); a separate counter local scores 729
    s32 value;
    // RULE-EXCEPTION: uninitialised read, duration stays unset when value < 0x5B (lw s7,0x3C(sp) at 0x1508FABC reloads its never-stored slot); duration = 0 there scores 347
    s32 duration;
    s32 step;
    s32 k;

    value = gAirBubbleTicks;
    if (value != 0) {
        // RULE-EXCEPTION: in-place update, value is decremented after the copy (lui v1,%hi(gActors) at 0x1508FA28 moves); value = gAirBubbleTicks - gFrameTicks inside the test scores 750
        value -= gFrameTicks;
        if (value < 0) {
            value = 0;
        }
        gAirBubbleTicks = value;
    }
    if (gActors[0].in_water != 0) {
        value = gActors[0].unkB2;
    } else {
        value = 0;
    }
    if (value >= 0x5B) {
        duration = value / 240;
        if (duration >= 7) {
            duration = 6;
        }
        // RULE-EXCEPTION: in-place update, duration steps through 6 - duration and * 9 in s7 (bnez at; li t8,6 at 0x1508FA90); (6 - duration) * 9 scores 1475
        duration = 6 - duration;
        duration *= 9;
        if (duration == 0) {
            enabled = 0;
        }
    } else {
        enabled = 0;
    }
    for (k = 0; k < 6; k++) {
        entry = &gAirBubbles[k];
        if (entry->state == 2) {
            s32 left = entry->timer;

            // RULE-EXCEPTION: in-place update, left is decremented after the copy (lh v0,0xA(s0) at 0x1508FAE0 moves); a combined initializer scores 465
            left -= gFrameTicks;
            if (left <= 0) {
                left = 6;
                entry->state = 3;
            }
            entry->timer = left;
        }
        switch (entry->state) {
        case 0:
            if (enabled != 0 && gAirBubbleTicks == 0) {
                gAirBubbleTicks = 10;
                entry->state = 1;
                entry->x = 0xFC;
                entry->y = 0x60;
                entry->size = 0;
                entry->speed = 0;
                entry->angle = random_u32();
                entry->radius = 0x500;
                entry->originX = 0xFC - ((s32)(math_sin_byte(entry->angle) * (f32)entry->radius) >> 8);
                entry->phase = 0;
                entry->timer = duration;
            }
            break;
        case 1: {
            s32 size = entry->size;

            // RULE-EXCEPTION: in-place update, size grows after the copy (lw t2,0(s2) at 0x1508FB14 moves); a combined initializer scores 315
            size += gFrameTicks * 200;
            if (size >= 0x666) {
                entry->state = 2;
                size = 0x666;
            }
            entry->size = size;
            break;
        }
        case 2: {
            s32 i;
            s32 speed;

            step = gFrameTicks;
            speed = entry->speed;
            i = 0;
            if (speed < 0x20) {
                speed += step;
                if (speed >= 0x21) {
                    speed = 0x20;
                }
                entry->speed = speed;
            }
            {
                s32 y = entry->y;

                // RULE-EXCEPTION: in-place update, y drops after the copy (lh t4,0xA(s0) at 0x1508FB24 moves); a combined initializer scores 250
                y -= (step * entry->speed) >> 4;
                entry->y = y;
            }
            timer = entry->size;
            while (i < step) {
                i++;
                timer = (timer * 0x104) >> 8;
            }
            entry->size = timer;
            entry->angle += step * 5;
            entry->radius += step * 30;
            entry->x = ((s32)(math_sin_byte(entry->angle) * entry->radius) >> 8) + entry->originX;
            entry->phase += gFrameTicks * 10;
        }
            break;
        case 3:
            if (entry->timer == 0) {
                entry->state = 0;
            }
            break;
        }
    }
}
Gfx *hud_draw_health(Gfx *, s32);
Gfx *hud_draw_match_players(Gfx *);
Gfx *timer_draw(Gfx *);
Gfx *radar_draw(Gfx *, s32, s16 *, s32, u8);
Gfx *air_bubbles_draw(Gfx *);
Gfx *air_gauge_draw(Gfx *);
void *sprite_draw_begin(void *);
void *sprite_draw_end(void *);
void shared_model_release(s32);

Gfx *hud_draw_in_play(register Gfx *gdl) {
    Gfx *original;
    s32 index;
    s32 step;
    s32 overflow;
    s16 rows[33];

    original = gdl;
    if (gLevel == LEVEL_FRONTEND) return gdl;
    { Gfx *packet0 = gdl++; packet0->words.w0 = 0xDB0E0000; packet0->words.w1 = gHudPerspectiveNorm; }
    { Gfx *packet1 = gdl++; packet1->words.w0 = 0xDA380007; packet1->words.w1 = (u32)gHudPerspective; }
    if (gMultiplayer != 0) {
        gdl = hud_draw_match_players(gdl);
        overflow = gDisplayListLimit < gdl - *(gDisplayLists + gFrameBufferIndex) ? 1 : 0;
        if (overflow != 0) return original;
        return gdl;
    }
    if (gTimerDisplayEnabled != 0) gdl = timer_draw(gdl);
    if (gCutsceneState[0] == 1) return gdl;
    if (gStoryRadarEnabled != 0) {
        step = 0x400;
        if (gHudScaleX != 1.0f) {
            step = (s32)((f32)step / gHudScaleX);
            for (index = 0; index < 33; index++) *(rows + index) = (s32)((f32)index * gHudScaleX);
        } else {
            for (index = 0; index < 33; index++) *(rows + index) = index;
        }
        gdl = radar_draw(gdl, step, rows, 0x2C30, 1);
    }
    if (gHealthDisplayPosition.x != (f32)gHealthDisplayPositions[0]) gdl = hud_draw_health(gdl, 0);
    else if (gHealthPieceModel != 0) {
        shared_model_release(0xB8);
        gHealthPieceModel = 0;
    }
    gdl = air_gauge_draw(gdl);
    gdl = sprite_draw_begin(gdl);
    gdl = air_bubbles_draw(gdl);
    gdl = sprite_draw_end(gdl);
    overflow = gDisplayListLimit < gdl - *(gDisplayLists + gFrameBufferIndex) ? 1 : 0;
    if (overflow != 0) return original;
    return gdl;
}
s32 shared_model_load(s32);
void matrix_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32);
void matrix_scale_translate(void *, f32, f32, f32, f32, f32, f32);
void matrix_to_fixed(void *, s32);
void matrix_multiply(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
void matrix_rotate(void *, f32, f32, f32);

Gfx *hud_draw_health(Gfx *dl, s32 mode) {
    s32 i;
    s32 count;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 mtx[4][4];
    f32 base[4][4];
    FallingHealthPiece *node;
    s32 list;

    if (gHealthPieceModel == 0) {
        gHealthPieceModel = shared_model_load(0xB8);
    }
    { Gfx *packet = dl++; packet->words.w0 = 0xD9F1FDFE; packet->words.w1 = 0; }
    { Gfx *packet = dl++; packet->words.w0 = 0xD7000002; packet->words.w1 = 0xFFFFFFFF; }
    { Gfx *packet = dl++; packet->words.w0 = 0xD9FFFFFF; packet->words.w1 = 0x400; }
    { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
    { Gfx *packet = dl++; packet->words.w0 = 0xFA000000; packet->words.w1 = 0xFF; }
    if (mode == 0) {
        { Gfx *packet = dl++; packet->words.w0 = 0xEF08AC0F; packet->words.w1 = 0x55204C; }
        { Gfx *packet = dl++; packet->words.w0 = 0xFC127E24; packet->words.w1 = 0xFFFFF9FC; }
        { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = 0; }
    } else {
        { Gfx *packet = dl++; packet->words.w0 = 0xDB0E0000; packet->words.w1 = gHudPerspectiveNorm; }
        { Gfx *packet = dl++; packet->words.w0 = 0xDA380007; packet->words.w1 = (u32)gHudPerspective; }
        { Gfx *packet = dl++; packet->words.w0 = 0xEF08AC0F; packet->words.w1 = 0x5041CC; }
        { Gfx *packet = dl++; packet->words.w0 = 0xFC12D225; packet->words.w1 = 0xFFA7FFFF; }
        { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = (gHudFade & 0xFF) | 0xFFFFFF00; }
    }
    count = gHealthPiecesShown;
    list = gHealthPieceModel;
    if (mode != 0) {
        x = gHealthDisplayPositions[3] - 54.0f;
        y = gHealthDisplayPositions[4] - 52.0f;
        z = gHealthDisplayPositions[5] - 344.7f;
        count = D_800CC49A;
        matrix_rotate(base, 50.0f, -20.0f, -20.0f);
        scale = 1.0f;
        {
            Gfx *cmd;
            u32 op;

            cmd = (Gfx *)list;
            do {
                op = (cmd->words.w0 >> 24) & 0xFF;
                if (op != 0xEF) {
                    if (op == 0xFC) {
                        cmd->words.w0 = 0;
                    }
                } else {
                    cmd->words.w1 = 0x5041C8;
                }
                cmd++;
            } while (op != 0xDF);
        }
    } else {
        x = gHealthDisplayPosition.x;
        y = gHealthDisplayPosition.y;
        z = gHealthDisplayPosition.z;
        matrix_rotate(base, gHealthDisplayAngle[0] + 50.0f, -20.0f, gHealthDisplayAngle[2] + -20.0f);
    }
    matrix_scale_translate(base, 1.0f, 1.0f, 1.0f, x, y, z);
    for (i = 0; i < count; i++) {
        if (mode == 0) {
            scale = gHealthPieceScales[i];
        }
        func_150A7CB0(mtx, scale, scale, scale);
        mtx[3][0] = gHealthPieceOffsets[i][0];
        mtx[3][1] = gHealthPieceOffsets[i][1];
        mtx[3][2] = gHealthPieceOffsets[i][2];
        matrix_multiply(mtx, base, mtx);
        matrix_to_fixed(mtx, (s32)&gHealthPieceMatrices[i][gFrameBufferIndex]);
        { Gfx *packet = dl++; packet->words.w0 = 0xDA380003; packet->words.w1 = (u32)&gHealthPieceMatrices[i][gFrameBufferIndex]; }
        { Gfx *packet = dl++; packet->words.w0 = 0xDE000000; packet->words.w1 = list; }
    }
    if (mode == 0) {
        for (node = gFallingHealthPieces; node != NULL; node = node->next) {
            matrix_rotate_translate_fixed((s32)&node->matrices[gFrameBufferIndex], node->rotation[0], node->rotation[1], node->rotation[2],
                          node->position[0], node->position[1], node->position[2]);
            { Gfx *packet = dl++; packet->words.w0 = 0xDA380003; packet->words.w1 = (u32)&node->matrices[gFrameBufferIndex]; }
            { Gfx *packet = dl++; packet->words.w0 = 0xDE000000; packet->words.w1 = list; }
        }
    }
    return dl;
}

typedef struct GameBC510Sprite {
    u8 pad0[6];
    s16 width;
    s16 height;
    u8 alpha;
    u8 padB[2];
    u8 flags;
    u8 padE[2];
    void *texture;
} GameBC510Sprite;

s32 sprite_draw(s32, void *, f32, f32);
s32 flat_asset_load(s32, s32 *, s32, s32);
s32 texture_source_load();

Gfx *air_bubbles_draw(Gfx *dl) {
    GameBC510Sprite sprite;
    s32 i;
    s32 first;
    f32 wave;
    s16 x;
    s16 y;
    s32 flags;
    s32 remaining;
    s16 dim;
    s32 loaded;

    sprite.alpha = 0xFF;
    sprite.flags = 0;
    { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
    { Gfx *packet = dl++; packet->words.w0 = 0xFCFFB5FF; packet->words.w1 = 0xFFFCFE38; }
    { Gfx *packet = dl++; packet->words.w0 = 0xEF102C0F; packet->words.w1 = 0x0C184244; }
    first = 1;
    for (i = 0; i < 6; i++) {
        if (gAirBubbles[i].state == 1 || gAirBubbles[i].state == 2) {
            if (first != 0) {
                flat_asset_load(D_80091840.image.id, &loaded, 3, 0);
                first = 0;
                dl = (Gfx *)texture_source_load((s32)dl, &D_800903D4,
                                          0, &sprite, 0, 0, 0, 2, 3);
            }
            wave = math_sin_byte(gAirBubbles[i].phase);
            x = gAirBubbles[i].x;
            y = gAirBubbles[i].y;
            sprite.width = gAirBubbles[i].size * ((0.2f * wave) + 1.0f);
            sprite.height = gAirBubbles[i].size * ((-0.2f * wave) + 1.0f);
            dl = (Gfx *)sprite_draw((s32)dl, &sprite, (f32)x, (f32)y);
        }
    }
    first = 1;
    for (i = 0; i < 6; i++) {
        flags = 0;
        if (gAirBubbles[i].state == 3) {
            dim = gAirBubbles[i].size;
            x = gAirBubbles[i].x;
            y = gAirBubbles[i].y;
            sprite.width = dim;
            sprite.height = dim;
            if ((random_u32() & 0xFFU) < 0x80U) {
                flags = 1;
            }
            if ((random_u32() & 0xFFU) < 0x80U) {
                flags |= 2;
            }
            sprite.flags = flags;
            if (first != 0) {
                first = 0;
                dl = (Gfx *)texture_source_load((s32)dl, &D_80091840,
                                          0, &sprite, 0, 0, 0, 2, 3);
            }
            dl = (Gfx *)sprite_draw((s32)dl, &sprite, (f32)x, (f32)y);
            remaining = gAirBubbles[i].timer;
            remaining -= gFrameTicks;
            if (remaining < 0) {
                remaining = 0;
            }
            gAirBubbles[i].timer = remaining;
        }
    }
    return dl;
}

void bcopy(void *, void *, s32);
s32 func_1502FE10(s32, void *, void *, void **, void *, s32, s32);
s32 asset_load_path(void **, s32, ...);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* One colour channel faded from white towards `to`; amount is 0..255. */
#define FADE_FROM_WHITE(to, amount) (255 + ((((to) - 255) * (amount)) >> 8))

void air_gauge_update(void) {
    f32 low;
    f32 high;
    // RULE-EXCEPTION: frame, the ROM reserves a home at sp+0x94 that no instruction touches; without this local the
    // homes declared after it move up 4 bytes (score 166).
    f32 speed;
    s32 i;
    // RULE-EXCEPTION: frame, the ROM reserves a home at sp+0x8C that no instruction touches; without this local the
    // homes declared after it move up 4 bytes (score 158).
    s32 count;
    s32 amount;
    s32 level;
    s32 red;
    s32 green;
    s32 blue;
    u32 *header;
    u8 sp73;
    Vtx *vertices;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    MorphVertex *base;
    Vtx *out;
    MorphVertex *target;
    f32 blend;
    s32 midRed;
    s32 midGreen;
    s32 midBlue;
    u16 id;

    if (gActors[0].in_water != 0) {
        level = gActors[0].unkB2;
    } else {
        level = 0;
    }
    if (level > 90) {
        if (gAirGauge.alpha == 0) {
            gAirGauge.alpha = 0xFF;
            // RULE-EXCEPTION: mixed zero spelling, blend takes its own zero (mtc1 zero,$ft0 at 0x15090994) apart from the
            // 0.0f of angleX, angleY and angleYSpeed (mtc1 zero,$fv0 at 0x150909A8); 0.0f here scores 945.
            gAirGauge.blend = 0;
            gAirGauge.blendSpeed = 0.02f;
            gAirGauge.angleX = 0.0f;
            gAirGauge.angleXSpeed = 3.2f;
            gAirGauge.angleY = 0.0f;
            gAirGauge.angleYSpeed = 0.0f;
            gAirGauge.timer = (random_u32() & 0x3F) + 60;
        }
    } else {
        gAirGauge.alpha = 0;
        return;
    }
    gAirGauge.progress = gActors[0].unkB2 / 720.0f;
    if (gAirGauge.progress > 1.0f) {
        gAirGauge.progress = 1.0f;
    }
    if (level <= 1440) {
        gAirGauge.blend += gAirGauge.blendSpeed * gFrameTicks;
        low = gAirGauge.progress - 0.2f;
        if (low < 0.0f) {
            low = 0.0f;
        }
        if (gAirGauge.blend <= low) {
            gAirGauge.blend = (low + low) - gAirGauge.blend;
            gAirGauge.blendSpeed = -gAirGauge.blendSpeed;
        } else {
            high = gAirGauge.progress + 0.2f;
            if (high > 1.0f) {
                high = 1.0f;
            }
            if (high <= gAirGauge.blend) {
                gAirGauge.blend = (high + high) - gAirGauge.blend;
                gAirGauge.blendSpeed = -gAirGauge.blendSpeed;
            }
        }
    }
    if (gAirGauge.displayList == 0) {
        func_1502FE10(0xB9, &header, &sp73, (void **)&vertices, &sp68, (s32)&sp64, (s32)&sp60);
        gAirGauge.displayList = *header;
        count = ((u32)header - (u32)vertices) / sizeof(Vtx);
        gAirGauge.count = count;
        gAirGauge.buffers[0] = (u32)vertices;
        gAirGauge.buffers[1] = (u32)memory_alloc(gAirGauge.count * sizeof(Vtx), 1, 2, 0);
        bcopy(vertices, (void *)gAirGauge.buffers[1], gAirGauge.count * sizeof(Vtx));
        gAirGauge.shapes[0] = memory_alloc(gAirGauge.count * sizeof(MorphVertex), 1, 0, 0);
        // RULE-EXCEPTION: same-role reuse, target walks shape 0 here and shape 1 in the blend loop: $v0 holds both
        // pointers (sh at 0x15090C10, lh at 0x15090D04); using base here scores 315.
        target = gAirGauge.shapes[0];
        for (i = 0; i < gAirGauge.count; i++) {
            target[i].pos[0] = vertices[i].v.ob[0];
            target[i].pos[1] = vertices[i].v.ob[1];
            target[i].pos[2] = vertices[i].v.ob[2];
            target[i].color[0] = vertices[i].v.cn[0];
            target[i].color[1] = vertices[i].v.cn[1];
            target[i].color[2] = vertices[i].v.cn[2];
            target[i].color[3] = vertices[i].v.cn[3];
        }
        for (i = 1; i < 2; i++) {
            asset_load_path((void **)&gAirGauge.shapes[i], 2, 0x18, i - 1);
        }
    }
    base = gAirGauge.shapes[0];
    out = (Vtx *)gAirGauge.buffers[gFrameBufferIndex];
    target = gAirGauge.shapes[1];
    blend = gAirGauge.blend;
    for (i = 0; i < gAirGauge.count; i++) {
        out[i].v.ob[0] = base[i].pos[0] + ((f32)target[i].pos[0] - base[i].pos[0]) * blend;
        out[i].v.ob[1] = base[i].pos[1] + ((f32)target[i].pos[1] - base[i].pos[1]) * blend;
        out[i].v.ob[2] = base[i].pos[2] + ((f32)target[i].pos[2] - base[i].pos[2]) * blend;
    }
    if (level < 480) {
        id = D_8009026C;
        gAirGauge.resources[3] = id;
        gAirGauge.resources[2] = id;
        id = D_80090258;
        gAirGauge.resources[1] = id;
        gAirGauge.resources[0] = id;
    } else if (level < 960) {
        id = D_80090270;
        gAirGauge.resources[3] = id;
        gAirGauge.resources[2] = id;
        id = D_80090258;
        gAirGauge.resources[1] = id;
        gAirGauge.resources[0] = id;
    } else if (level < 1200) {
        id = D_80090270;
        gAirGauge.resources[3] = id;
        gAirGauge.resources[2] = id;
        id = D_80090264;
        gAirGauge.resources[1] = id;
        gAirGauge.resources[0] = id;
    } else {
        id = D_80090270;
        gAirGauge.resources[3] = id;
        gAirGauge.resources[2] = id;
        id = D_80090260;
        gAirGauge.resources[1] = id;
        gAirGauge.resources[0] = id;
    }
    amount = (level - 720) * 255 / 480;
    if (amount < 0) {
        amount = 0;
    } else if (amount > 255) {
        amount = 255;
    }
    red = FADE_FROM_WHITE(104, amount);
    green = FADE_FROM_WHITE(91, amount);
    blue = FADE_FROM_WHITE(255, amount);
    midRed = FADE_FROM_WHITE(158, amount);
    midGreen = FADE_FROM_WHITE(161, amount);
    midBlue = FADE_FROM_WHITE(164, amount);
    // RULE-EXCEPTION: compiler-deleted dead store (ruling of 2026-12-25): the ROM shows no store
    // here, so its value and position are a guess. It ends the clamped value before the colour loop, so the six channel
    // values stay in registers (computed at 0x15090EBC-0x15090F50, before the loop); without it 8620. Assigning level or
    // (level - 720) * 255 instead matches as well.
    amount = 0;
    for (i = 0; i < gAirGauge.count; i++) {
        if (i < 208) {
            out[i].v.cn[0] = (base[i].color[0] * red) >> 8;
            out[i].v.cn[1] = (base[i].color[1] * green) >> 8;
            out[i].v.cn[2] = (base[i].color[2] * blue) >> 8;
        } else if (i >= 220) {
            out[i].v.cn[0] = red;
            out[i].v.cn[1] = green;
            out[i].v.cn[2] = blue;
        } else {
            out[i].v.cn[0] = midRed;
            out[i].v.cn[1] = midGreen;
            out[i].v.cn[2] = midBlue;
        }
    }
    if (level > 1440) {
        gAirGauge.angleYSpeed = 0.0f;
    } else if (level > 1200) {
        speed = fabsf(gAirGauge.angleYSpeed);
        if (speed < 0.6f) {
            gAirGauge.angleYSpeed = 0.6f;
        }
    } else if (gAirGauge.timer != 0) {
        s32 timer = gAirGauge.timer - gFrameTicks;

        if (timer <= 0) {
            timer = 0;
            gAirGauge.angleYSpeed = 0.2f;
            gAirGauge.angleY = gFrameTicks * gAirGauge.angleYSpeed;
        }
        gAirGauge.timer = timer;
    }
    gAirGauge.angleY += gAirGauge.angleYSpeed * gFrameTicks;
    if (gAirGauge.angleY > 2.0f) {
        gAirGauge.angleY = 4.0f - gAirGauge.angleY;
        gAirGauge.angleYSpeed = -gAirGauge.angleYSpeed;
    } else if (gAirGauge.angleY < -2.0f) {
        gAirGauge.angleY = -4.0f - gAirGauge.angleY;
        gAirGauge.angleYSpeed = -gAirGauge.angleYSpeed;
    } else if (gAirGauge.timer == 0 && level < 1200 && gAirGauge.angleY >= 0.0f &&
               gAirGauge.angleY < gAirGauge.angleYSpeed * gFrameTicks) {
        gAirGauge.timer = (random_u32() & 0x3F) + 60;
        gAirGauge.angleY = 0.0f;
        gAirGauge.angleYSpeed = 0.0f;
    }
    if (level >= 1440 && gAirGauge.angleX > -22.0f) {
        gAirGauge.angleXSpeed -= 0.25f * gFrameTicks;
        gAirGauge.angleX += gAirGauge.angleXSpeed;
    }
}
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

Gfx *air_gauge_draw(Gfx *dl) {
    s32 address0, address1, address2, address3;
    f32 x;
    s32 loaded;
    f32 y;
    // RULE-EXCEPTION: frame, the reference reserves one more named home below &loaded (sp+0x90) that no instruction touches; without this local the frame is 0xa0 not 0xa8 (score 30); z = 0.0f or an unused word also score 0; address0..3 are real call results that likewise fill homes (one shared address scores 30, frame 0x98)
    f32 scale = 4.05f;

    if (gAirGauge.alpha == 0) {
        return dl;
    }
    gSPDisplayList(dl++, D_80084160);
    gSPSetGeometryMode(dl++, 0x400);
    gSPClearGeometryMode(dl++, 0x0E0201);
    gSPClearGeometryMode(dl++, 0x420000);
    if (gAirGauge.alpha < 0xFF) {
        gSPSegment(dl++, 8, D_80083440);
    } else {
        gSPSegment(dl++, 8, D_800835C0);
    }
    y = -11.0f + gAirGauge.angleY;
    x = -1.0f - gAirGauge.angleX;
    func_15043D90((s32)&gAirGauge.matrices[gFrameBufferIndex], x, y, 0.0f,
                  scale, scale, scale, 667.0f, 152.0f, -1668.0f);
    gSPMatrix(dl++, &gAirGauge.matrices[gFrameBufferIndex], G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetFogColor(dl++, 0, 0, 0, 0xFF);
    gDPSetPrimColor(dl++, 0xF2, 0, 0, 0, 0, 0);
    gDPSetEnvColor(dl++, 0, 0, 0, gAirGauge.alpha);
    gSPSegment(dl++, 3, &gAirGauge.matrices[gFrameBufferIndex]);
    gSPSegment(dl++, 1, gAirGauge.buffers[gFrameBufferIndex]);
    if (gAirGauge.resources[0]) {
        address0 = flat_asset_load(gAirGauge.resources[0], &loaded, 3, 0);
        gSPSegment(dl++, 6, address0);
    }
    if (gAirGauge.resources[1]) {
        address1 = flat_asset_load(gAirGauge.resources[1], &loaded, 3, 0);
        gSPSegment(dl++, 7, address1);
    }
    if (gAirGauge.resources[2]) {
        address2 = flat_asset_load(gAirGauge.resources[2], &loaded, 3, 0);
        gSPSegment(dl++, 10, address2);
    }
    if (gAirGauge.resources[3]) {
        address3 = flat_asset_load(gAirGauge.resources[3], &loaded, 3, 0);
        gSPSegment(dl++, 11, address3);
    }
    gSPDisplayList(dl++, gAirGauge.displayList);
    gSPDisplayList(dl++, D_80084190);
    return dl;
}
s32 flat_asset_load(s32, s32 *, s32, s32);

Gfx *hud_load_icons(Gfx *arg0, s32 arg1, u8 *arg2) {
    s32 address;

    *arg2 = 0;
    address = flat_asset_load((s32)&D_D16 + arg1, 0, 3, 0);
    if (address != 0x80000000) {
        { Gfx *command = arg0++; command->words.w0 = 0xFD500000; command->words.w1 = address; }
        { Gfx *command = arg0++; command->words.w0 = 0xF5500000; command->words.w1 = 0x07098260; }
        { Gfx *command = arg0++; command->words.w0 = 0xE6000000; command->words.w1 = 0; }
        { Gfx *command = arg0++; command->words.w0 = 0xF3000000; command->words.w1 = 0x073FF000; }
        { Gfx *command = arg0++; command->words.w0 = 0xE7000000; command->words.w1 = 0; }
        { Gfx *command = arg0++; command->words.w0 = 0xF5400800; command->words.w1 = 0x00098260; }
        { Gfx *command = arg0++; command->words.w0 = 0xF2000000; command->words.w1 = 0x000FC0FC; }
        { Gfx *command = arg0++; command->words.w0 = 0xFD100000; command->words.w1 = address + 0x800; }
        { Gfx *command = arg0++; command->words.w0 = 0xE6000000; command->words.w1 = 0; }
        { Gfx *command = arg0++; command->words.w0 = 0xF0000000; command->words.w1 = 0x0603C000; }
        { Gfx *command = arg0++; command->words.w0 = 0xEF00AC3F; command->words.w1 = 0x00504244; }
        *arg2 = 1;
    }
    return arg0;
}

void hud_queue_time(s32 arg0, s32 arg1, s32 arg2, s32 flagsRaw) {
    s32 seconds;
    s32 minutes;
    s32 shift;
    s32 hundredths;
    s32 rem;

    if (arg2 >= 0x57030) {
        arg2 = 0x57030;
    }
    hundredths = ((arg2 % 60) * 100) / 60;
    if (hundredths >= 100) {
        hundredths = 99;
    }
    arg0 -= 8;
    if (arg2 >= 0) {
        seconds = arg2 / 60;
        minutes = seconds / 60;
        if (minutes >= 10) {
            shift = 5;
        } else {
            shift = 0;
        }
        hud_queue_layout_at(arg0 - shift - 8, arg1, flagsRaw, "%d", minutes);
        rem = seconds % 60;
        hud_queue_layout_at(arg0, arg1, flagsRaw, ":%02d", rem);
        hud_queue_layout_at(arg0 + 0x10, arg1, flagsRaw, ":%02d", hundredths);
    } else {
        hud_queue_layout_at(arg0 - 8, arg1, flagsRaw, "--");
        hud_queue_layout_at(arg0, arg1, flagsRaw, ": --");
        hud_queue_layout_at(arg0 + 0x10, arg1, flagsRaw, ": --");
    }
}


s32 player_get_stat(s16, s16);
/*
 * gMatchHudDrawSetup opens this unit's .data; the four zero bytes at 0x800873B0 are the initializer of the local bars, which
 * hud_draw_match_players copies whole into its frame (0x15091920). The tables at the end of this file complete the section.
 */
Gfx gMatchHudDrawSetup[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};

/* The flag bytes at sp+0x215..sp+0x217; hud_load_icons writes loaded through its address. */
typedef struct GameBC510HudFlags {
    u8 unk_0;
    u8 barMode;
    u8 started;
    u8 loaded;
} GameBC510HudFlags;

Gfx *hud_draw_match_players(Gfx *dl) {
    s32 i;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): besides the loop index, j holds the
    // unk128 bits, a model kind and the map texture. The ROM keeps each in $s1 (lbu at 0x150926F0 and 0x15092C18, the
    // D_CF2/D_CF1 address at 0x1509313C-0x15093154) but does not show which local held it: the bits in offset match as
    // well. Locals of their own score 8979 (bits), 544 (kind) and 4041 (texture).
    s32 j;
    s32 left;
    s32 top;
    s32 x;
    s32 y;
    s32 value;
    s32 icon;
    s32 count;
    s32 kind;
    s32 tileS;
    s32 tileT;
    s32 width;
    s32 offset;
    s32 right;
    s32 tex;
    s32 size;
    s32 total;
    s32 adjust;
    s16 *row;
    s32 rowA;
    s32 rowB;
    s32 shift;
    s32 step;
    GameBC510HudFlags flags;
    u8 bars[4] = { 0, 0, 0, 0 };
    s8 showCross;
    s8 lap;
    s16 rows[33];
    Actor *racer;

    flags.barMode = 0;
    showCross = 0;
    width = gViews->right - gViews->left;
    gSPDisplayList(dl++, gMatchHudDrawSetup);
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
    step = 0x400;
    if (gHudScaleX != 1.0f) {
        step /= gHudScaleX;
        for (j = 0; j < 33; j++) { rows[j] = j * gHudScaleX; }
    } else {
        for (j = 0, row = rows; j < 33; j++, row++) { *row = j; }
    }
    if (gMatchHudFlags & 0xC02) {
        flags.started = 0;
        flags.loaded = 0;
        for (i = 0; i <= gViewLastIndex; i++) {
            if (gPlayerAppearances[i] != 10) {
                left = gViews[i].left;
                top = gViews[i].top + rows[6];
                if (gMatchHudFlags & 2) {
                    if (!flags.started) {
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                        // shows no test here, so its wording and position are a guess; without it the $a0 copy at
                        // 0x15091BE4 moves after the store of started at 0x15091BEC (score 60).
                        if (D_D14) {}
                        flags.started = 1;
                        tex = flat_asset_load((s32)D_D14, NULL, 3, 0);
                        if (tex != 0x80000000) {
                            { Gfx *packet = dl++; packet->words.w0 = 0xFD180000; packet->words.w1 = tex; }
                            { Gfx *packet = dl++; packet->words.w0 = 0xF5180000; packet->words.w1 = 0x07094250; }
                            { Gfx *packet = dl++; packet->words.w0 = 0xE6000000; packet->words.w1 = 0; }
                            { Gfx *packet = dl++; packet->words.w0 = 0xF3000000; packet->words.w1 = 0x073FF000; }
                            { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
                            { Gfx *packet = dl++; packet->words.w0 = 0xF5181000; packet->words.w1 = 0x00094250; }
                            { Gfx *packet = dl++; packet->words.w0 = 0xF2000000; packet->words.w1 = 0x0007C07C; }
                            flags.loaded = 1;
                        }
                        { Gfx *packet = dl++; packet->words.w0 = 0xEF002C3F; packet->words.w1 = 0x00504244; }
                        { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
                        { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = 0xFFFFFF80; }
                    }
                    x = rows[5] + left;
                    value = player_get_stat(i, 3);
                    tileS = gLivesDigitColumns[value & 3] << 5; tileT = gLivesDigitRows[value >> 2] << 5;
                    if (flags.loaded) {
                        gSPScisTextureRectangle(dl++, x << 2, top << 2, (rows[5] + x) << 2, (rows[7] + top) << 2,
                                                G_TX_RENDERTILE, tileS, tileT, step, step);
                    }
                }
                if (gMatchHudFlags & 0x400) {
                    x = (width >> 1) + left - 8;
                    if (gHudScaleX != 1.0f) {
                        x -= 8;
                    }
                    hud_queue_layout_at(x, top, 0x41, "%d", gMenuState->scores[i]);
                }
                if (gMatchHudFlags & 0x800) {
                    x = (width >> 1) + left + 0x10;
                    if (gHudScaleX != 1.0f) {
                        x += 0x10;
                    }
                    hud_queue_layout_at(x, top, 0x41, "(%s)", gMenuTexts[gMatchPlaces[i] + 8]);
                }
            }
        }
    }
    if (gMatchHudFlags & 0x14) {
        flags.started = 0;
        flags.loaded = 0;
        for (i = 0; i <= gViewLastIndex; i++) {
            if (gPlayerAppearances[i] != 10) {
                left = gViews[i].left + rows[5];
                right = gViews[i].right - rows[5];
                top = gViews[i].top + rows[5];
                if (gMatchHudFlags & 4) {
                    racer = &gActors[i];
                    count = 1;
                    kind = racer->extension->availableAction & 0x7F;
                    if (racer->interaction_state == 0x1F) {
                        kind = 0;
                    }
                    switch (kind) {
                    case 0x9:
                        icon = 0;
                        break;
                    case 0x16:
                        icon = 1;
                        break;
                    case 0x14:
                    case 0x3F:
                        icon = 3;
                        break;
                    case 0x20:
                        icon = 5;
                        break;
                    case 0x18:
                    case 0x41:
                        icon = 6;
                        break;
                    case 0x15:
                        icon = 7;
                        break;
                    case 0x22:
                        icon = 9;
                        break;
                    case 0x23:
                        icon = 10;
                        break;
                    case 0x21:
                        icon = 12;
                        break;
                    case 0x24:
                        icon = 13;
                        break;
                    case 0x25:
                        icon = 14;
                        break;
                    case 0x26:
                    case 0x3A:
                        icon = -1;
                        if (racer->health != 0) {
                            showCross = 1;
                        }
                        break;
                    case 0x38:
                        icon = -1;
                        break;
                    case 0x32:
                    case 0x33:
                        count = ((GameBC510Model *)racer->extension)->unk_1AE;
                        icon = 11;
                        break;
                    case 0x40:
                        icon = 4;
                        adjust = -3;
                        break;
                    default:
                        if (gLevel == LEVEL_WMP_HEIST) {
                            icon = 4;
                            adjust = 4;
                        } else {
                            icon = -1;
                        }
                        break;
                    }
                    if (racer->carriedActor != 0) {
                        icon = -1;
                    }
                    if (icon >= 0) {
                        offset = 0;
                        if (!flags.started) {
                            flags.started = 1;
                            dl = hud_load_icons(dl, 0, &flags.loaded);
                        }
                        x = (right - rows[25]) << 2;
                        tileT = gWeaponIconRows[icon / 3] << 5;
                        size = rows[gWeaponIconHeights[icon / 3]] << 2;
                        if (icon == 4) {
                            offset = 4;
                            size -= 8;
                            tileT += adjust << 5;
                        }
                        if (icon == 1) {
                            size -= 4;
                        }
                        do {
                            if (flags.loaded) {
                                gSPTextureRectangle(dl++, x, (top << 2) + offset, (rows[22] << 2) + x,
                                                    (top << 2) + size + offset, G_TX_RENDERTILE,
                                                    ((icon % 3) * 25) << 5, tileT, step, step);
                            }
                            x -= 0x48;
                        } while (--count > 0);
                    }
                }
                if (gMatchHudFlags & 0x10) {
                    if (!flags.started) {
                        dl = hud_load_icons(dl, 0, &flags.loaded);
                    }
                    value = player_get_stat(i, 4);
                    x = rows[22] + left;
                    count = ((value + 1) >> 1) * 5;
                    if (count != 0 && flags.loaded) {
                        gSPTextureRectangle(dl++, (x - rows[count]) << 2, top << 2, x << 2,
                                            (rows[4] << 2) + (top << 2), G_TX_RENDERTILE, 0x620, 0xA0, step, step);
                    }
                    count = (value >> 1) * 5;
                    if (count != 0 && flags.loaded) {
                        gSPTextureRectangle(dl++, (x - rows[count]) << 2, (rows[5] << 2) + (top << 2), x << 2,
                                            (rows[9] << 2) + (top << 2), G_TX_RENDERTILE, 0x620, 0xA0, step, step);
                    }
                }
            }
        }
    }
    if (gMatchHudFlags & 4) {
        s32 toff;

        flags.started = 0;
        flags.loaded = 0;
        for (i = 0; i <= gViewLastIndex; i++) {
            if (gPlayerAppearances[i] != 10) {
                right = gViews[i].right - 5.0f;
                top = gViews[i].top + 5.0f;
                racer = &gActors[i];
                count = 1;
                icon = -1;
                toff = 0;
                if (racer->interaction_state == 0x1E) {
                    j = racer->extension->unk128;
                    if (j & 1) {
                        icon = 6;
                        shift = 4;
                    } else if (j & 2) {
                        icon = 3;
                    } else if (j & 0x80) {
                        icon = 0;
                        shift = 6;
                    } else if (j & 0x10) {
                        icon = 9;
                        shift = -3;
                    }
                    if (icon >= 0 && icon != 3) {
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                        // shows no test here, so its wording and position are a guess; without it the constant 1 is
                        // loaded before the bars address at 0x15092754 (score 215).
                        if (bars[i]) {}
                        flags.barMode = 1;
                        if (shift > 0) {
                            bars[i] = ((GameBC510Model *)racer->extension)->unk_12C >> shift;
                        } else {
                            bars[i] = ((GameBC510Model *)racer->extension)->unk_12C << -shift;
                        }
                    }
                } else {
                    toff = 3;
                    switch (racer->extension->availableAction & 0x7F) {
                    case 0x37:
                        icon = 7;
                        break;
                    case 0x38:
                        icon = 4;
                        break;
                    case 0x39:
                        icon = 10;
                        break;
                    case 0x30:
                    case 0x31:
                        count = ((GameBC510Model *)racer->extension)->unk_1AE;
                        icon = 6;
                        break;
                    case 0x3E:
                        bars[i] = ((GameBC510Model *)racer->extension)->unk_12C >> 4;
                        flags.barMode = 2;
                        break;
                    }
                }
                if (icon >= 0) {
                    if (!flags.started) {
                        flags.started = 1;
                        dl = hud_load_icons(dl, 1, &flags.loaded);
                    }
                    x = right - rows[25];
                    tileS = (icon % 3) * 25;
                    icon /= 3;
                    tileT = gWeaponIconRows[icon] + toff;
                    tileS <<= 5;
                    tileT <<= 5;
                    do {
                        if (flags.loaded) {
                            gSPTextureRectangle(dl++, x << 2, top << 2, (x + rows[22]) << 2,
                                                (rows[gWeaponIconHeights[icon]] + top) << 2, G_TX_RENDERTILE,
                                                tileS, tileT, step, step);
                        }
                        x -= 0x12;
                    } while (--count > 0);
                }
            }
        }
    }
    if (flags.barMode != 0) {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): offset held the vertical icon
        // offset above and holds the horizontal bar inset here. The ROM keeps both in $s1 (0x1509225C, 0x15092A2C) but
        // does not show which local was shared: the inset in j matches as well; a separate local scores 1039. The rule
        // checker flags it only through this note.
        gDPPipeSync(dl++);
        { Gfx *packet = dl++; packet->words.w0 = 0xEF002C3F; packet->words.w1 = 0x0F0A4004; }
        { Gfx *packet = dl++; packet->words.w0 = 0xFCFFFFFF; packet->words.w1 = 0xFFFDF6FB; }
        { Gfx *packet = dl++; packet->words.w0 = 0xFA000000; packet->words.w1 = 0xFF0000FF; }
        if (flags.barMode == 2) {
            offset = 15;
        } else {
            offset = 30;
        }
        for (i = 0; i <= gViewLastIndex; i++) {
            if (bars[i] != 0) {
                x = (s32)gViews[i].right - offset;
                y = (s32)gViews[i].top + 10;
                gDPFillRectangle(dl++, x - bars[i], y, x, y + 4);
            }
        }
    }
    if (showCross) {
        tex = flat_asset_load((s32)D_D13, NULL, 3, 0);
        { Gfx *packet = dl++; packet->words.w0 = 0xFD100000; packet->words.w1 = tex; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF5100000; packet->words.w1 = 0x07094250; }
        { Gfx *packet = dl++; packet->words.w0 = 0xE6000000; packet->words.w1 = 0; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF3000000; packet->words.w1 = 0x073FF000; }
        { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF5101000; packet->words.w1 = 0x00094250; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF2000000; packet->words.w1 = 0x0007C07C; }
        { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
        { Gfx *packet = dl++; packet->words.w0 = 0xEF002C3F; packet->words.w1 = 0x00504244; }
        for (i = 0; i <= gViewLastIndex; i++) {
            j = gActors[i].extension->availableAction & 0x7F;
            if (j == 0x26 || j == 0x3A) {
                x = ((s32)gViews[i].right - 15) << 2;
                y = ((s32)gViews[i].top + 5) << 2;
                switch (gLevel) {
                case LEVEL_WMP_HEIST:
                case LEVEL_WMP_RAPTOR:
                    rowA = 11;
                    rowB = 14;
                    tileS = 0x200;
                    tileT = 0x1E0;
                    break;
                default:
                    if (gActors[i].id == 0x75 || gActors[i].id == 0xB1) {
                        rowA = 5;
                        rowB = 20;
                        tileS = 0xC0;
                        tileT = 0x100;
                    } else if (gActors[i].id == 0x3B) {
                        rowA = 11;
                        rowB = 14;
                        tileS = 0x200;
                        tileT = 0x1E0;
                    } else {
                        rowA = 8;
                        rowB = 9;
                        tileS = 0x240;
                        tileT = 0x60;
                    }
                    break;
                }
                for (j = 0; j < gActors[i].extension->grenade_count; j++) {
                    gSPScisTextureRectangle(dl++, x, y, (rows[rowA] << 2) + x, (rows[rowB] << 2) + y,
                                            G_TX_RENDERTILE, tileS, tileT, 0x400, step);
                    x -= 0x2C;
                }
            }
        }
    }
    if ((gMatchHudFlags & 0x80) && gRaceEntries != NULL) {
        total = D_800E0BE7;
        for (i = 0; i <= gViewLastIndex; i++) {
            y = (s32)gViews[i].top + 5;
            hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
            if (gRaceEntries[i].lastTime > 0) {
                x = gViews[i].left;
                hud_queue_time(x + 0x17, y + 0x19, gRaceEntries[i].lastTime, 0xC0);
            }
            x = (s32)gViews[i].left + (width >> 1);
            lap = gRaceEntries[i].lap + 1;
            if (lap <= total) {
                hud_queue_layout_at(x, y, 0xC1, "%s", gMenuTexts[gMatchPlaces[i] + 8]);
                hud_queue_layout_at((s32)gViews[i].left + 0x1D, y + 0xE, 0xC1, "lap %d/%d", lap, total);
                hud_queue_time(x, (s32)gViews[i].bottom - 0xC, gRaceEntries[i].elapsed, 0xC0);
            }
        }
    }
    if (gPauseRequested == 0 && (gMatchHudFlags & 0x1000)) {
        f32 scale;
        s32 radius;
        s32 rectX;
        s32 rectY;
        f32 dx;
        f32 dy;
        f32 px;
        s32 size;
        f32 pz;
        f32 centerX;
        f32 centerY;

        scale = 0.013f;
        x = ((s32)gViews->right - rows[32]) << 2;
        if (gHudScaleX != 1.0f) {
            radius = 6;
            scale *= 1.56f;
            size = 0x63;
        } else {
            radius = 4;
            size = 0x40;
        }
        if (gMatchFlags & 0x40) {
            j = (s32)D_CF2;
        } else {
            j = (s32)D_CF1;
        }
        tex = flat_asset_load(j, NULL, 3, 0);
        { Gfx *packet = dl++; packet->words.w0 = 0xFD700000; packet->words.w1 = tex; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF5700000; packet->words.w1 = 0x07098260; }
        { Gfx *packet = dl++; packet->words.w0 = 0xE6000000; packet->words.w1 = 0; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF3000000; packet->words.w1 = 0x077FF000; }
        { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF5681000; packet->words.w1 = 0x00098260; }
        { Gfx *packet = dl++; packet->words.w0 = 0xF2000000; packet->words.w1 = 0x000FC0FC; }
        { Gfx *packet = dl++; packet->words.w0 = 0xEF002C3F; packet->words.w1 = 0x00504244; }
        for (i = 0; i < gPlayerCount; i++) {
            if (player_get_stat(i, 3) > 0) {
                y = ((s32)gViews[i].top + rows[21] + rows[24]) << 2;
                { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
                { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = 0xFFFFFF80; }
                { Gfx *packet = dl++; packet->words.w0 = 0xFC129A25; packet->words.w1 = 0xFF37FFFF; }
                rectX = x - (rows[32] << 2);
                rectY = y - (rows[32] << 2);
                gSPScisTextureRectangle(dl++, rectX, rectY, (size << 2) + rectX, (size << 2) + rectY,
                                        G_TX_RENDERTILE, 0, 0, step, step);
                { Gfx *packet = dl++; packet->words.w0 = 0xE7000000; packet->words.w1 = 0; }
                { Gfx *packet = dl++; packet->words.w0 = 0xFC62FEC5; packet->words.w1 = 0xFFFFFBFD; }
                for (j = 0; j != 25; j++) {
                    if (j == i || (j < gPlayerCountWithBots && player_get_stat(j, 3) > 0) || gActors[j].unk_328 != 0) {
                        gDPPipeSync(dl++);
                        centerY = y + 3.4f;
                        centerX = x + 3.6f;
                        if (j == i) {
                            { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = 0x00FF00FF; }
                        } else if (j < gPlayerCountWithBots) {
                            { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = 0xFF0000FF; }
                        } else {
                            { Gfx *packet = dl++; packet->words.w0 = 0xFB000000; packet->words.w1 = 0xFFFFFFFF; }
                        }
                        dx = gActors[j].x_position * scale;
                        dy = gActors[j].z_position * scale;
                        px = (s32)dx;
                        pz = (s32)dy;
                        gSPScisTextureRectangle(dl++, (s32)(centerX + px) - radius, (s32)(centerY + pz) - radius, (s32)(centerX + px) + radius, (s32)(centerY + pz) + radius,
                                                G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                    }
                }
            }
        }
    }
    if (gPauseRequested == 0 && (gMatchHudFlags & 0x20)) {
        dl = radar_draw(dl, step, rows, 0x2C30, 0);
    }
    return dl;
}
/* Call context: timer_display_init: unique active project prototype */
void timer_display_init(void);

/* Descriptive role: timer_display_set_enabled.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void timer_display_set_enabled(s32 enabled) {
    if ((enabled != 0) && (gTimerDisplayEnabled == 0)) {
        gTimerDisplayEnabled = 1;
        timer_display_init();
        return;
    }
    if ((enabled == 0) && (gTimerDisplayEnabled != 0)) {
        gTimerDisplayEnabled = 0;
    }
}
extern void *memory_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 shared_model_load(s32 arg0);

/* Descriptive role: timer_display_init.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void timer_display_init(void) {
    gTimerDisplayModel = shared_model_load(0xBA);
    gTimerDisplayMatrices = memory_alloc(0x80, 1, 1, 0);
}
void matrix_translate_fixed(volatile s64 *, f32, f32, f32);

Gfx *timer_draw(Gfx *dl) {
    // RULE-EXCEPTION: constant-only locals, the reference converts them at run time (0x15093A88 li $t7,0x78 ... cvt.s.w); literal arguments score 1810
    s32 x = 0x78;
    s32 y = 0x81;
    s32 z = -0x12F;
    s32 digit;
    s32 value;
    s32 address;

    digit = 4;
    value = (gTimerDisplayTicks / 30) % 60;
    do {
        address = flat_asset_load((s32)&D_11AD + value % 10, 0, 3, 0);
        if (address == 0x80000000) {
            return dl;
        }
        { Gfx *packet = dl++; packet->words.w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(digit * 4, 0, 16); packet->words.w1 = address; }
        if (digit == 3) {
            value = (gTimerDisplayTicks / 30) / 60;
        } else {
            value /= 10;
        }
        digit--;
    } while (digit != 0);
    matrix_translate_fixed((s64 *)&gTimerDisplayMatrices[gFrameBufferIndex], x, y, z);
    { Gfx *packet = dl++; packet->words.w0 = 0xDA380003; packet->words.w1 = (u32)&gTimerDisplayMatrices[gFrameBufferIndex]; }
    { Gfx *packet = dl++; packet->words.w0 = 0xDE000000; packet->words.w1 = gTimerDisplayModel; }
    return dl;
}
f32 cosf(f32);
f32 sinf(f32);
s32 player_get_stat(s16, s16);
u8 func_15085DA8(f32);

Gfx *radar_draw(Gfx *dl, s32 step, s16 *rows, s32 mode, u8 zoomed) {
    s32 texture;
    f32 range;
    f32 zoom;
    f32 sinA;
    f32 cosA;
    s32 j;
    f32 angle;
    s32 team;
    f32 rangeSq;
    f32 dx;
    f32 dz;
    s32 i;
    Actor *actor;
    s32 dsdx;
    s32 radius;
    s32 size;
    s8 otherLevel;
    s8 level;
    s32 other;

    range = 0.013499999f;
    rangeSq = 3136.0f;
    dsdx = step;
    radius = rows[16];
    if (zoomed) {
        zoom = 1.3290001f;
    } else {
        zoom = 1.0f;
    }
    if (gPlayerCount == 1) {
        range = 0.02025f;
        rangeSq = 7744.0f;
        dsdx = step * 2 / 3;
        radius = rows[24];
    }
    range *= gHudScaleX;
    rangeSq *= gHudScaleX;
    size = (gHudScaleX == 1.0f) ? 4 : 6;
    texture = flat_asset_load((s32)&D_CF2[1], NULL, 3, 0);
    if (texture == (s32)0x80000000) {
        return dl;
    }
    gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetOtherMode(dl++, mode | 0xF, 0x504244);
    for (i = 0; i < gPlayerCount; i++) {
        if (player_get_stat(i, 3) > 0) {
            s32 rectSize;
            s32 scale;
            s32 x;
            s32 y;
            f32 px;
            f32 pz;
            s32 sx;
            s32 sy;
            Actor *target;
            Camera *camera;
            Camera *view;

            x = ((s32)(gViews + i)->right - rows[7] - radius) * 4;
            y = (rows[21] + (s32)(gViews + i)->top + radius) * 4;
            if (zoomed) {
                x -= 0x1C6;
                y -= 0x46;
            }
            gDPPipeSync(dl++);
            gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0x80);
            gDPSetCombineLERP(dl++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0);
            if (zoomed) {
                rectSize = radius * 4 * 0.85800004f;
                // RULE-EXCEPTION: cast, the reference converts the step to float and back (cvt.s.w at 0x15093ED0; trunc.w.s at 0x15093ED8) before scaling it; without the casts it scores 5209
                scale = (s32)(f32)dsdx * 1.1655011f;
            } else {
                rectSize = radius * 4;
                scale = dsdx;
            }
            gSPScisTextureRectangle(dl++, x - rectSize, y - rectSize, x + rectSize, y + rectSize, G_TX_RENDERTILE, 0, 0, scale, scale);
            gDPPipeSync(dl++);
            gDPSetCombineLERP(dl++, 1, 0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT, 1, 0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
            gDPSetEnvColor(dl++, 0xFF, 0x00, 0x00, 0xFF);
            camera = &gCameras[i];
            angle = camera->yaw * 0.01745328f;
            sinA = sinf(angle);
            cosA = cosf(angle);
            if (gActors[i].interaction_state != 0x25) {
                px = gActors[i].x_position;
                pz = gActors[i].z_position;
                other = -1;
                level = func_15085DA8(gActors[i].y_position);
            } else {
                other = 0;
                if (gActors[i].camera != NULL) {
                    view = gActors[i].camera;
                    if (view->viewIndex == 3) {
                        other = 1;
                    }
                }
                target = &gActors[other];
                px = target->x_position;
                pz = target->z_position;
                level = func_15085DA8(target->y_position);
            }
            for (j = 0; j < 25; j++) {
                if (j == i || j == other) {
                    continue;
                }
                actor = &gActors[j];
                if (actor->interaction_state != 0 && actor->unk_328 != 0) {
                    team = actor->unk_328 - 1;
                    if (j < gPlayerCountWithBots) {
                        if (player_get_stat(j, 3) <= 0) {
                            team = -1;
                        } else if (player_get_stat(j, 4) <= 0) {
                            team = -1;
                        } else if (gCarrierMask & (1 << j)) {
                            team = -1;
                        } else if (actor->health == 0) {
                            team = -1;
                        } else if ((actor->extension->availableAction & 0x7F) == 0x21) {
                            team = -1;
                        }
                    }
                    if (team != -1) {
                        // RULE-EXCEPTION: in-place update, team becomes the offset of its three-byte colour in its own register (addu $t8,$s0,$s0 at 0x15094378; addu $s0,$t8,$s0 at 0x15094384); a separate local scores 2550, team *= 3 930, gTeamColors[team][k] 485
                        team += team + team;
                        dx = (actor->x_position - px) * range;
                        dz = (actor->z_position - pz) * range;
                        if (dx * dx + dz * dz < rangeSq) {
                            gDPPipeSync(dl++);
                            gDPSetEnvColor(dl++, gTeamColors[team], gTeamColors[team + 1], gTeamColors[team + 2], 0xFF);
                            sx = (s32)((dx * cosA - dz * sinA) * zoom) + x;
                            sy = (s32)((dx * sinA + dz * cosA) * zoom) + y;
                            gSPScisTextureRectangle(dl++, sx - size, sy - size, sx + size, sy + size, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                            otherLevel = func_15085DA8(actor->y_position);
                            if (level != otherLevel) {
                                gDPPipeSync(dl++);
                                gDPSetEnvColor(dl++, 0x00, 0x00, 0x00, 0xFF);
                                if (level < otherLevel) {
                                    gSPScisTextureRectangle(dl++, sx - size, sy - size - size, sx + size, sy - size, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                                } else if (otherLevel < level) {
                                    gSPScisTextureRectangle(dl++, sx - size, sy + size, sx + size, sy + size + size, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return dl;
}

/*
 * The last tables of this unit's .data section, 0x80087390-0x800873CC plus end-of-object padding to 0x800873D0. The
 * section opens with gMatchHudDrawSetup and the initializer of a hud_draw_match_players local, both above.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gWeaponIconRows[] = { 4, 16, 25, 39, 53 };
u8 gWeaponIconHeights[] = { 12, 9, 14, 12, 10 };
/* Indexed by the low and high bits of one player_get_stat result. */
u8 gLivesDigitColumns[] = { 1, 8, 15, 21 };
u8 gLivesDigitRows[] = { 0, 8, 16, 0 };

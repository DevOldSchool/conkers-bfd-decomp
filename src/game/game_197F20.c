#include "types.h"
#define F3DEX_GBI_2
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_197F20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

void text_measure(const u8 *, s32 *, s32 *, s32 *);
s32 func_151F2CDC(void);
u8 *text_box_get_message(TextDescriptor *arg0, s32 arg1, s16 arg2);
void text_box_update_position(TextBoxEffect *arg0);

#define CAMERA_MODE(config) ((config)->flags & 0xF00)

void text_box_update(TextBoxEffect *box) {
    TextCallback callback;
    Camera *player;
    s32 width;
    s32 height;
    s32 depth;
    s32 instant;

    player = gCameras;
    instant = box->config->flags & 0x400;

    if (box->config->unk_2B != 0 && gCutsceneState[0] != 1) {
        box->config->count = 0;
        effect_destroy(box);
        return;
    }
    box->outX = box->x;
    box->outY = box->y;
    switch (box->state) {
    case 1:
        box->countdownStart = 0;
        box->fadeTicks = 0;
        if (instant) {
            box->scaleRate = 1.0f;
        } else {
            box->scaleRate = 0.33333334f;
        }
        if (box->config->flags & 2) {
            box->unk_1B[0] = box->unk_1B[1] = box->unk_1B[2] = 0;
            box->unk_1E = 2;
            box->countdownStart = 4;
            box->fadeTicks = 10;
            box->state = 8;
            box->scale = 1.0f;
            text_box_update_position(box);
            box->unk_E = 1;
            box->unk_70 = box->x;
        } else {
            box->state = 2;
        }
        box->textHalfWidth = 1.0f;
        box->textHalfHeight = 1.0f;
        box->alpha = 0;
        break;
    case 2:
        text_measure(box->text, &width, &height, &depth);
        box->textHalfWidth = width >> 1;
        box->textHalfHeight = height >> 1;
        box->scale += box->scaleRate * gFrameTimeStep;
        if (instant) {
            box->fadeTicks = 0;
        }
        if (box->scale > 0.75f && box->fadeTicks == 0) {
            box->fadeTicks = 10;
        }
        if (box->fadeTicks != 0) {
            box->fadeTicks -= gFrameSteps;
            box->fadeTicks = (box->fadeTicks < 0) ? 0 : box->fadeTicks;
            box->alpha = (10.0f - box->fadeTicks) / 10.0f * 255.0f;
        }
        if (box->scale > 1.0f) {
            box->scale = 1.0f;
            box->state = 4;
            box->countdownStart = 180;
        }
        box->unk_E = 1;
        break;
    case 4:
        if (instant) {
            box->countdownStart = 0;
        }
        box->countdownStart -= gFrameSteps * 45;
        box->countdownStart = (box->countdownStart < 0) ? 0 : box->countdownStart;
        box->fadeTicks -= gFrameSteps;
        box->fadeTicks = (box->fadeTicks < 0) ? 0 : box->fadeTicks;
        box->alpha = (10.0f - box->fadeTicks) / 10.0f * 255.0f;
        if (box->countdownStart == 0) {
            box->state = 0x10;
        }
        break;
    case 8:
        box->countdownStart -= gFrameSteps;
        box->countdownStart = (box->countdownStart < 0) ? 0 : box->countdownStart;
        box->unk_1B[box->unk_1E] = (4 - (f32)box->countdownStart) / 4 * 170;
        if (box->countdownStart == 0) {
            if (--box->unk_1E > 100) {
                box->state = 0x10;
                box->fadeTicks = 10;
            } else {
                box->countdownStart = 4;
            }
        }
        break;
    case 0x40:
        box->countdownStart -= gFrameSteps;
        box->countdownStart = (box->countdownStart < 0) ? 0 : box->countdownStart;
        if (instant) {
            box->countdownStart = 0;
        }
        box->alpha = box->countdownStart / 10.0f * 255.0f;
        if (box->countdownStart == 0) {
            box->messageIndex++;
            if (box->messageIndex < box->config->count) {
                box->text = text_box_get_message(box->config, box->messageIndex, box->textSource);
                box->fadeTicks = 10;
                box->state = 0x10;
                box->config->flags |= 0x2000;
                callback = box->config->callback;
                if (callback != NULL) {
                    callback(box->config, box->messageIndex - 1, box->state);
                }
                box->config->flags &= ~0x2000;
            } else {
                box->fadeTicks = 5;
                box->state = 0x80;
                box->scale = 1.0f;
                box->scaleRate = 0.25f;
            }
        }
        if (!instant) {
            break;
        }
    case 0x10:
        text_measure(box->text, &width, &height, &depth);
        box->textHalfWidth = width >> 1;
        box->textHalfHeight = height >> 1;
        box->fadeTicks -= gFrameSteps;
        box->fadeTicks = (box->fadeTicks < 0) ? 0 : box->fadeTicks;
        if (instant) {
            box->fadeTicks = 0;
        }
        box->alpha = (10.0f - box->fadeTicks) / 10.0f * 255.0f;
        if (box->fadeTicks == 0) {
            box->countdownStart = box->config->countdownStart;
            box->state = 0x20;
            box->config->flags |= 0x4000;
        }
        if (!instant) {
            break;
        }
    case 0x20: {
        s32 advance;

        advance = 0;
        // RULE-EXCEPTION: compiler-deleted, the (u16) cast costs one ugen temp that as1 deletes; the reference's
        // andi t3 at 0x1516B320 is one temp later than without it (score 675); `& 0xFFFF` also scores 0
        if ((u16)box->config->flags & 0x4000) {
            callback = box->config->callback;
            if (callback != NULL) {
                callback(box->config, box->messageIndex, box->state);
            }
            box->config->flags &= ~0x4000;
        }
        box->countdownStart -= gFrameSteps;
        box->countdownStart = (box->countdownStart < 0) ? 0 : box->countdownStart;
        // RULE-EXCEPTION: compiler-deleted, the (u16) cast costs one ugen temp that as1 deletes; the reference's
        // andi t8 at 0x1516B398 is one temp later than without it (score 615); `& 0xFFFF` also scores 0
        if (((u16)box->config->flags & 0x10) && box->unk_14 == 0) {
            if (!(box->config->flags & 0x20) || func_151F2CDC() == 0) {
                if ((box->config->flags & 0x80) && box->messageIndex + 1 == box->config->count) {
                    if (gControllerPressed[0] & 0x4000) {
                        box->messageIndex = -1;
                        advance = 1;
                        gActionDialogueVoiceIndex = 0;
                    } else if (gControllerPressed[0] & 0x8000) {
                        advance = 1;
                    }
                } else if (gControllerPressed[0] & 0x8000) {
                    advance = 1;
                } else if (!(box->config->flags & 0x40) && (gControllerPressed[0] & 0x4000)) {
                    advance = 1;
                    box->messageIndex = box->config->count;
                }
            }
        }
        if (CAMERA_MODE(box->config) & 0x100) {
            box->config->flags &= ~0x100;
            advance = 1;
        }
        if (!(CAMERA_MODE(box->config) & 0x200) && advance) {
            box->countdownStart = 10;
            box->state = 0x40;
        }
    }
        break;
    case 0x80:
        if (box->config->flags & 2) {
            box->fadeTicks -= gFrameSteps;
            box->fadeTicks = (box->fadeTicks < 0) ? 0 : box->fadeTicks;
            box->unk_1B[0] = box->fadeTicks / 5.0f * 85.0f;
            box->unk_1B[2] = box->unk_1B[1] = box->unk_1B[0];
        } else {
            box->scale -= box->scaleRate * gFrameTimeStep;
        }
        if (box->scale < 0.0f || box->fadeTicks == 0) {
            box->scale = 0.0f;
            box->state = 0;
            box->messageIndex = 0;
            box->config->flags |= 0x1000;
            callback = box->config->callback;
            if (callback != NULL) {
                callback(box->config, box->messageIndex, box->state);
            }
            box->config->flags &= ~0x1000;
            D_800CC4B3[box->config->actorIndex * 0x32C] = 0;
            player->zoneCommandReceived = 0;
            box->config->count = 0;
            effect_destroy(box);
        }
        break;
    }
    text_box_update_position(box);
}
typedef struct Game197F20Sprite {
    u8 pad0[6];
    s16 scaleX;
    s16 scaleY;
    u8 alpha;
    u8 padB[2];
    u8 flip;
    u8 padE[2];
    void *data;
} Game197F20Sprite;

s32 texture_source_load(s32, void *, s32, void *, s32, s32, s32, s32, s32);
s32 sprite_draw(s32, void *, f32, f32);
Gfx *text_box_draw_lines(Gfx *, TextBoxEffect *, u8, u8, u8, u8);
f32 cosf(f32);
f32 sinf(f32);

Gfx *text_box_draw(Gfx *gdl, TextBoxEffect *arg1, s16 arg2) {
    Game197F20Sprite sprite;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x80($sp) that no instruction touches; without this local score
    // 204. Reading arg1->width directly in both scaleX expressions with the local unused gives the same bytes, so where it is
    // assigned is a guess
    f32 width;
    f32 offsetX;
    f32 offsetY;
    s32 dim;
    s32 scale;
    s32 full;
    Gfx *original = gdl;
    // RULE-EXCEPTION: compiler-deleted reads (ruling of 2026-12-25): texWidth and texHeight are read here
    // and never used. The ROM has no instruction for these reads; it only reserves two homes that no instruction touches
    // (frame 0x98) and keeps the converted D_8009055C[0].width and .height in $f0 and $f2 and the camera width in $f14. The same reads
    // next to the gSpritePrimRed store give the same bytes, so the names and the position are a guess. Without them the frame is
    // 0x90 (score 1067); declared but unread scores 135.
    f32 texWidth = D_8009055C[0].width;
    f32 texHeight = D_8009055C[0].height;

    if (arg1->config->flags & 4) {
        dim = 1;
    } else {
        dim = 0;
    }
    if (arg1->unk_E == 0) {
        return gdl;
    }
    if (D_800E0BDC == 0) {
        return gdl;
    }
    gSpritePrimRed = gSpritePrimGreen = gSpritePrimBlue = 0;
    scale = D_800E0BDC + 1;
    sprite.flip = 0;
    sprite.alpha = (scale * 64) >> 8;
    width = arg1->width;
    sprite.scaleX = ((2.0f * width + 1.0f) / D_8009055C[0].width) * 2355.2f * arg1->scale;
    sprite.scaleY = ((arg1->height + 1.0f) / D_8009055C[0].height) * 4259.84f * arg1->scale;
    offsetX = D_8009057C.width * (arg1->width / D_8009055C[0].width) * 0.25f * arg1->scale;
    offsetY = D_8009057C.height * (arg1->height / D_8009055C[0].height) * 0.5f * arg1->scale;
    arg1->drawX = cosf(arg1->angle + 3.1415927f) * (arg1->width * 0.5f) * 1.15f * arg1->scale + arg1->outX - offsetX;
    arg1->drawY = sinf(arg1->angle + 3.1415927f) * (arg1->height * 0.5f) * 1.04f * arg1->scale + arg1->outY - offsetY;
    gDPPipeSync(gdl++);
    gDPSetCombine(gdl++, 0x30B261, 0xFF67FFFF);
    gDPSetOtherMode(gdl++, 0x2C0F, gRenderModes[25][0] | gRenderModes[25][1] | 4);
    if (arg1->config->flags & 2) {
        sprite.alpha = arg1->unk_1B[0] * 64.0f / 255.0f;
        sprite.alpha = (sprite.alpha * scale) >> 8;
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009056C, 0, &sprite, 0, 0, 0, 2, 3);
    } else {
        gdl = (Gfx *)texture_source_load((s32)gdl, D_8009055C, 0, &sprite, 0, 0, 0, 2, 3);
    }
    if (dim == 0) {
        gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->drawX + 5.0f, arg1->drawY + -5.0f);
    }
    if (arg1->angle > 0.0f && arg1->angle < 3.1415927f) {
        sprite.flip &= ~2;
    } else {
        sprite.flip |= 2;
    }
    if (arg1->angle > 1.5707964f && arg1->angle < 4.712389f) {
        sprite.flip |= 1;
    } else {
        sprite.flip &= ~1;
    }
    full = (gDisplayListLimit < gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (full != 0) {
        return original;
    }
    if (arg1->config->flags & 2) {
        if (arg1->state == 1) {
            arg1->unk_70 = arg1->x;
        }
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        sprite.alpha = arg1->unk_1B[1] * 64.0f / 255.0f;
        sprite.alpha = (sprite.alpha * scale) >> 8;
        if (arg1->angle > 1.5707964f) {
            arg1->unk_70 += ((arg1->outX + offsetX) - arg1->unk_70) * 0.3f;
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->unk_70, arg1->outY - offsetY);
        } else {
            arg1->unk_70 += ((arg1->outX - offsetX) - arg1->unk_70) * 0.3f;
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->unk_70, arg1->outY - offsetY);
        }
        sprite.scaleX /= 2;
        sprite.scaleY /= 2;
        sprite.alpha = arg1->unk_1B[2] * 64.0f / 255.0f;
        sprite.alpha = (sprite.alpha * scale) >> 8;
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        if (arg1->angle > 1.5707964f) {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX - 2.5f, arg1->outY + -2.5f);
        } else {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX + 2.5f, arg1->outY + -2.5f);
        }
    } else {
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009057C, 0, &sprite, 0, 0, 0, 2, 3);
        if (dim == 0) {
            if (arg1->angle > 1.5707964f) {
                gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, (arg1->outX + offsetX) - 2.5f, (arg1->outY - offsetY) + -2.5f);
            } else {
                gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, (arg1->outX - offsetX) + 2.5f, (arg1->outY - offsetY) + -2.5f);
            }
        }
    }
    full = (gDisplayListLimit < gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (full != 0) {
        return original;
    }
    if (dim != 0) {
        gSpritePrimRed = gSpritePrimGreen = gSpritePrimBlue = 0;
    } else {
        gSpritePrimRed = arg1->config->rgb[0];
        gSpritePrimGreen = arg1->config->rgb[1];
        gSpritePrimBlue = arg1->config->rgb[2];
    }
    sprite.flip = 0;
    if (dim != 0) {
        sprite.alpha = 0x55;
    } else {
        sprite.alpha = 0xFF;
    }
    sprite.alpha = (sprite.alpha * scale) >> 8;
    gDPPipeSync(gdl++);
    gDPSetCombine(gdl++, 0x30B261, 0xFF67FFFF);
    gDPSetOtherMode(gdl++, 0x2C0F, gRenderModes[25][0] | gRenderModes[25][1] | 4);
    if (arg1->angle > 0.0f && arg1->angle < 3.1415927f) {
        sprite.flip &= ~2;
    } else {
        sprite.flip |= 2;
    }
    if (arg1->angle > 1.5707964f && arg1->angle < 4.712389f) {
        sprite.flip |= 1;
    } else {
        sprite.flip &= ~1;
    }
    sprite.scaleX = (arg1->width / D_8009055C[0].width) * 2355.2f * arg1->scale;
    sprite.scaleY = (arg1->height / D_8009055C[0].height) * 4259.84f * arg1->scale;
    if (arg1->config->flags & 2) {
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        sprite.alpha = arg1->unk_1B[1];
        sprite.alpha = (sprite.alpha * scale) >> 8;
        gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->unk_70, arg1->outY - offsetY);
        sprite.scaleX /= 2;
        sprite.scaleY /= 2;
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009058C, 0, &sprite, 0, 0, 0, 2, 3);
        sprite.alpha = arg1->unk_1B[2];
        sprite.alpha = (sprite.alpha * scale) >> 8;
        if (arg1->angle > 1.5707964f) {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX, arg1->outY);
        } else {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX, arg1->outY);
        }
    } else if (arg1->config->flags & 8) {
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009059C, 0, &sprite, 0, 0, 0, 2, 3);
        if (arg1->angle > 1.5707964f) {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX + offsetX, arg1->outY - offsetY);
        } else {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX - offsetX, arg1->outY - offsetY);
        }
    } else {
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009057C, 0, &sprite, 0, 0, 0, 2, 3);
        if (arg1->angle > 1.5707964f) {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX + offsetX, arg1->outY - offsetY);
        } else {
            gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, arg1->outX - offsetX, arg1->outY - offsetY);
        }
    }
    width = arg1->width;
    sprite.scaleX = ((2.0f * width) / D_8009055C[0].width) * 2355.2f * arg1->scale;
    sprite.scaleY = (arg1->height / D_8009055C[0].height) * 4259.84f * arg1->scale;
    if (arg1->config->flags & 2) {
        sprite.alpha = arg1->unk_1B[0];
        sprite.alpha = (sprite.alpha * scale) >> 8;
        gdl = (Gfx *)texture_source_load((s32)gdl, &D_8009056C, 0, &sprite, 0, 0, 0, 2, 3);
    } else {
        gdl = (Gfx *)texture_source_load((s32)gdl, D_8009055C, 0, &sprite, 0, 0, 0, 2, 3);
    }
    gdl = (Gfx *)sprite_draw((s32)gdl, &sprite, (s32)arg1->drawX, (s32)arg1->drawY);
    full = (gDisplayListLimit < gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (full != 0) {
        return original;
    }
    return text_box_draw_lines(gdl, arg1, 0, 0, 0, (arg1->alpha * scale) >> 8);
}

u8 *text_box_get_message(TextDescriptor *descriptor, s32 messageIndex, s16 source) {
    s32 count;
    u8 *cursor;
    s32 value;

    switch (source) {
    case 0:
        cursor = gTextBoxPrimaryBank[descriptor->text.index].data.string;
        break;
    case 1:
        cursor = gTextBoxSecondaryBank[descriptor->text.index].data.string;
        break;
    case 2:
        cursor = descriptor->text.string;
        break;
    }
    count = 0;
    if (messageIndex > 0) {
        value = *cursor;
        do {
            count += 1;
            if (value != 0) {
                do {
                    value = cursor[1];
                    cursor += 1;
                } while (value != 0);
            }
            if (value == 0) {
                do {
                    value = cursor[1];
                    cursor += 1;
                } while (value == 0);
            }
        } while (count != messageIndex);
    }
    return cursor;
}
Gfx *text_draw(Gfx *, f32, f32, const u8 *, u8, u8, u8, u8, f32, f32, s32);

Gfx *text_box_draw_lines(Gfx *gdl, TextBoxEffect *box, u8 red, u8 green, u8 blue, u8 alpha) {
    Gfx *original;
    s32 index;
    u8 line[80];
    s32 first;
    s32 count;
    f32 x;
    f32 y;
    f32 offset;
    TextBoxEffect *text;

    index = 0;
    count = 0;
    // RULE-EXCEPTION: interchangeable, the reference keeps this copy in $t0 (0x1516C98C move $t0,$s2) and the newline loop
    // reads through it (0x1516C9EC lw $t9,0x24($t0)); without the copy the frame is 0x118 instead of 0x120
    text = box;
    original = gdl;
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
    // so its wording and position are a guess; `box != NULL` or a flags test gives the same bytes. Without it
    // 0x1516C994 li $s7,10 moves up to 0x1516C94C and 0x1516C9F0 addu $v0,$t9,$s3 disappears (score 802)
    if (box == NULL) {
    }
    {
        const u8 *src;

        x = box->screenX - box->textHalfWidth;
        y = box->screenY - box->textHalfHeight;
        gSPDisplayList(gdl++, gTextDrawSetupDL);
        first = 1;
        while (text->text[index] == '\n') {
            index++;
        }
        do {
            if ((gDisplayListLimit < gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0) {
                return original;
            } else {
                // RULE-EXCEPTION: interchangeable, 0x1516CA4C adds the index first (addu $a0,$s3,$v1).
                src = (u32)index + text->text;
            }
            line[count] = *src;
            if (line[count] == '\n') {
                line[count] = '\0';
            }
            if (line[count] == '\0') {
                s32 width;
                s32 height;
                s32 spacing;
                f32 lineX;

                text_measure(line, &width, &height, &spacing);
                if (!first) {
                    y += height;
                } else {
                    first = 0;
                }
                if (text->config->flags & 0x20000) {
                    offset = text->textHalfWidth - (width >> 1) - 1.0f;
                } else {
                    offset = 0.0f;
                }
                lineX = x + offset;
                if (text->config->flags & 0x40000) {
                    gdl = text_draw(gdl, lineX + 1.0f, y, line, 255, 255, 255, alpha, 4096.0f, 4096.0f, count);
                } else if (!(text->config->flags & 4)) {
                    gdl = text_draw(gdl, lineX + 1.0f, y, line, 0, 0, 0, alpha, 4096.0f, 4096.0f, count);
                } else {
                    gdl = text_draw(gdl, lineX, y, line, red, green, blue, alpha, 4096.0f, 4096.0f, count);
                }
                count = 0;
                y += spacing;
            } else {
                count++;
            }
        } while (text->text[index++] != '\0');
        return gdl;
    }
}
void view_project_to_viewport(s16, f32, f32, f32, f32 *, f32 *, f32 *);
void text_box_clamp_to_view(TextBoxEffect *, f32 *, f32 *, f32 *);
f32 cosf(f32);
f32 sinf(f32);

void text_box_update_position(TextBoxEffect *box) {
    f32 x;
    f32 y;
    f32 z;
    f32 value;
    s32 offsetX;
    s32 offsetY;
    TextDescriptor *config = box->config;
    f32 scale;

    if (config->flags & 0x8000) {
        scale = *config->x * 0.01f;
        box->x = gViews->width * scale;
        scale = *config->y * 0.01f;
        scale = 1.0f - scale;
        box->y = gViews->height * scale;
        value = *config->anglePercent * 0.01f;
        value = (value < 0.0f) ? 0.0f : ((value > 1.0f) ? 1.0f : value);
        value = 70.0f * value + 55.0f;
        value *= 0.017453292f;
        box->angle = value;
        if (config->flags & 0x10000) {
            text_box_clamp_to_view(box, &box->x, &box->y, &box->angle);
        }
    } else {
        view_project_to_viewport(0, config->position.x, config->position.y, config->position.z, &x, &y, &z);
        if (box->initialised == 0) {
            box->baseX = x;
            box->baseY = y;
            box->yaw = ((f32 (*)[0x32C / 4])&D_800CC310)[box->config->actorIndex][0] - gCameras->yaw - 180.0f;
            box->initialised = 1;
        }
        value = box->yaw;
        box->x = box->baseX;
        box->y = box->baseY;
        if (value < 0.0f) {
            value += 360.0f;
        }
        if (value > 180.0f) {
            value -= 360.0f;
        }
        if (value > 90.0f) {
            value = 180.0f - value;
        } else if (value < -90.0) {
            value = -180.0f - value;
        }
        value = value / -180.0f + 0.5f;
        value = 70.0f * value + 55.0f;
        value *= 0.017453292f;
        box->angle = value;
        text_box_clamp_to_view(box, &box->x, &box->y, &box->angle);
    }
    box->outX = box->x;
    box->outY = box->y;
    offsetX = D_8009057C.width * (box->width / D_8009055C[0].width) * 0.25f;
    offsetY = D_8009057C.height * (box->height / D_8009055C[0].height) * 0.5f;
    box->screenX = (s32)(cosf(box->angle + 3.1415927f) * (box->width * 0.5f) * 1.15f + box->x - offsetX);
    box->screenY = sinf(box->angle + 3.1415927f) * (box->height * 0.5f) * 1.04f + box->y - offsetY;
}

void text_box_clamp_to_view(TextBoxEffect *box, f32 *anchorX, f32 *anchorY, f32 *arg3) {
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 offset;
    f32 x;

    offset = box->width / D_8009055C[0].width * D_8009057C.width * 0.25f * box->scale;
    x = *anchorX + cosf(box->angle + 3.1415927f) * (box->width * 0.5f) * 1.15f * box->scale - offset;
    top = *anchorY - box->height;
    bottom = *anchorY;
    left = x - box->width * 0.5f;
    right = box->width * 0.5f + x;
    if (box != NULL) {
        if (top < gViews->top) {
            *anchorY = gViews->top + box->height;
        } else if (gViews->bottom < bottom) {
            *anchorY = gViews->bottom;
        }
        if (left < gViews->left) {
            *anchorX -= left - gViews->left;
        } else if (gViews->right < right) {
            *anchorX += gViews->right - right;
        }
        *anchorX = (s32)*anchorX;
        *anchorY = (s32)*anchorY;
    }
}
void func_1516D2D8(void) {

}

void text_box_destroy(void *effect) {
    TextBoxEffect *box = effect;

    if ((box != 0) && (box->link.type == 0x51)) {
        box->config->count = 0;
        effect_destroy(box);
        box->state = 0;
    }
}
void text_box_request_close(TextBoxEffect *box) {
    if ((box != 0) && (box->link.type == 0x51)) {
        box->config->flags |= 0x100;
        box->config->flags &= ~0x400;
        box->messageIndex = box->config->count;
    }
}
void *text_box_request_advance(void *effect) {
    s32 *flags;

    if ((effect != 0) && (((TextBoxEffect *)effect)->link.type == 0x51)) {
        flags = (s32 *)&((TextBoxEffect *)effect)->config->flags;
        *flags |= 0x100;
        flags = (s32 *)&((TextBoxEffect *)effect)->config->flags;
        *flags &= ~0x400;
        return effect;
    }
    return 0;
}
void *text_box_request_instant_advance(void *effect) {
    s32 *flags;

    if ((effect != 0) && (((TextBoxEffect *)effect)->link.type == 0x51)) {
        flags = (s32 *)&((TextBoxEffect *)effect)->config->flags;
        *flags |= 0x500;
        return effect;
    }
    return 0;
}

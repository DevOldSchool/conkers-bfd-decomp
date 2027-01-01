#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/boiler_room_and_attachment_tiles.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

void level_w2_boilerroom_update(s32 arg0) {

}

s32 attachment_update_texture_and_tile(ActorAttachment *attachment, Actor *actor) {
    s32 index;
    s8 *display;
    f32 scaled;
    s32 value;
    s32 *cmd;
    s32 temp;

    temp = (s32)actor->animation;
    if (temp == 0) {
        return 0;
    }
    attachment->textures[0] = gSharedTextureIds[6];
    if (actor->animationId.uh == 0xD && *(f32 *)(temp + 8) >= 23.0f &&
        *(f32 *)(temp + 8) <= 40.0f) {
        attachment->textures[0] = gSharedTextureIds[7];
        display = (s8 *)*attachment->displayLists;
        scaled = *(f32 *)(temp + 8) - 23.0f;
        scaled *= 0.05882353f;
        index = 0;
        while (*(s8 *)((index << 3) + (s32)display) != -0xE) {
            index++;
        }
        cmd = (s32 *)((s32)display + (index << 3));
        temp = *cmd;
        value = (s32)(70.0f * scaled + 2.0f);
        if (value < 0) {
            value += (temp >> 12) & 0xFFF;
        }
        *cmd = ((value & 0xFFF) << 12) | 0xF2000000 | 2;
    }
    return 0;
}
s32 attachment_ramp_tile_offset(ActorAttachment *attachment, Actor *actor) {
    s32 index;
    s8 *display;
    f32 scaled;

    switch (attachment->unk_38) {
    case 0:
        attachment->unk_3C = 0x32;
        attachment->textures[0] = gSharedTextureIds[0x6C / 4];
        if (actor->animationId.uh == 0x18D && actor->animation->animationTime >= 46.0f) {
            attachment->unk_38 = 1;
            attachment->textures[0] = gSharedTextureIds[0x70 / 4];
        }
        break;
    case 1:
        attachment->unk_3C += gFrameTicks;
        if (attachment->unk_3C >= 0x64) {
            attachment->unk_3C = 0x64;
            attachment->unk_38 = 2;
        }
        break;
    case 2:
        if (actor->animationId.uh == 0x18E && actor->animation->animationTime >= 34.0f) {
            attachment->unk_38 = 3;
        }
        break;
    case 3:
        attachment->unk_3C -= gFrameTicks * 4;
        if (attachment->unk_3C <= 0) {
            attachment->unk_3C = 0;
            attachment->unk_38 = 4;
        }
        break;
    }
    scaled = (f32)attachment->unk_3C * 0.01f;
    display = (s8 *)*attachment->displayLists;
    index = 0;
    while (*(s8 *)((index << 3) + (s32)display) != -0xE) {
        index++;
    }
    *(s32 *)((s32)display + (index << 3)) =
        ((s32)(120.0f * scaled + 2.0f) & 0xFFF) |
        0xF2002000;
    return 0;
}

#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_texture_animation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */

s32 placed_object_find_texture_commands(s8 *commands, s32 *secondIndex) {
    s32 i;
    s32 found[2];
    s32 count;

    found[0] = 0;
    found[1] = 0;
    count = 0;
    i = 0;
    while (commands[i << 3] != -0x21 && count < 2) {
        switch (commands[i << 3]) {
        case -3:
            found[count] = i;
            count++;
            break;
        }
        i++;
    }
    *secondIndex = found[1];
    return found[0];
}
s32 placed_object_find_texture_commands(s8 *, s32 *);
s32 flat_asset_load(s32, s32 *, s32, s32);
void placed_object_add_texture_binding(s32, s32, s32, s32, s32);

void placed_object_animate_texture(PlacedObject *object, void *commandIndices, void *frameState) {
    s32 i;
    s32 loadedOffset;
    s32 kind;
    PlacedObjectTextureSequence *selected;
    s32 flags;
    s32 position;
    s32 direction;
    s32 upper;
    s32 packed;
    s32 result;
    s32 secondary;
    s32 address;
    s32 source;

    selected = NULL;
    for (i = 0; i < 24; i++) {
        kind = gPlacedObjectTextureSequences[i].kind;
        if (gPlacedObjectTextureSequences[i].world != -1) {
            if (gLevel != gPlacedObjectTextureSequences[i].world) {
                continue;
            }
            if (kind != 0xFF) {
                kind |= 0x8000;
            }
        }
        if (kind == 0xFF || kind == object->modelIndex) {
            selected = &gPlacedObjectTextureSequences[i];
            break;
        }
    }
    if (selected == NULL) {
        return;
    }
    packed = *(s32 *)commandIndices;
    if (packed == 0) {
        result = placed_object_find_texture_commands((s8 *)object->commands, &upper);
        *(s32 *)commandIndices = (upper << 16) | result;
    } else {
        upper = (packed >> 16) & 0xFFFF;
    }
    direction = (s16)((*(s32 *)frameState >> 16) & 0xFFFF);
    position = *(s32 *)frameState & 0xFFFF;
    if (direction == 0) {
        direction = 1;
    }
    position += direction;
    if (selected->bounce != 0) {
        if (position < 0) {
            direction = 1;
            position = selected->stride;
        } else if (position >= selected->count * selected->stride) {
            direction = -1;
            position = (selected->count - 1) * selected->stride;
        }
    } else if (position >= selected->count * selected->stride) {
        position -= selected->count * selected->stride;
        direction = 1;
    }
    source = selected->entries[position / selected->stride];
    secondary = 0;
    if (gLevel == LEVEL_THE_WINDMILL || gLevel == LEVEL_W1_WINDMILL_EXPLODED) {
        flags = 3;
    } else {
        flags = 0x3E;
    }
    address = flat_asset_load(source, &loadedOffset, flags, 0);
    if (upper != 0) {
        secondary = loadedOffset + address - 0x20;
    }
    placed_object_add_texture_binding((s32)object, address, secondary, 4, 5);
    *(s32 *)frameState = (direction << 16) | position;
}
void placed_object_start_texture_scroll(PlacedObject *);
void placed_object_animate_texture(PlacedObject *, void *, void *);

void placed_object_animate_scrolling_texture(PlacedObject *object) {
    if (object->settings.w != 0) {
        placed_object_start_texture_scroll(object);
    }
    placed_object_animate_texture(object, &object->unk_80, &object->unk_84);
}
s32 cutscene_has_object_track(s32, s32);
void placed_object_bob_y(PlacedObject *);

void placed_object_animate_bobbing_texture(PlacedObject *object) {
    if ((gCutsceneState[0] == 1) &&
        (cutscene_has_object_track(object - gPlacedObjects, 0) != 0)) {
        object->unk_7C.w = 0;
        object->yOffset = 0.0f;
    }
    placed_object_bob_y(object);
    placed_object_animate_texture(object, &object->unk_80, &object->unk_84);
}

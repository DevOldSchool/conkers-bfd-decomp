#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/action_markers.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_indexed_controller_view_worklist.md
 */

typedef struct ActionMarker {
    EffectLink link;
    u8 unk_C[2];
    s16 timer;
    u8 actorIndex;
    u8 state;
    u8 bobPhase;
    u8 unk_13;
    PointLight *light;
    Mtx matrices[2];
    f32 heightOffset;
} ActionMarker;

s32 shared_model_load(s32); /* extern */

ActionMarker *action_marker_create(s32 actorIndex, s32 eventKey) {
    ActionMarker *effect;

    effect = effect_create(0x50, 0, 0xA0, 1, eventKey, 1);
    if (effect == 0) {
        return effect;
    }
    effect->actorIndex = actorIndex;
    effect->state = 0;
    effect->light = 0;
    effect->heightOffset = 0.0f;
    shared_model_load(0xA6);
    return effect;
}
void *action_marker_find(s32);

void action_marker_show(s32 actorIndex, s32 duration, f32 heightOffset) {
    ActionMarker *effect;

    effect = action_marker_find(actorIndex);
    if (effect == 0) {
        effect = action_marker_create(actorIndex, 0xFF);
    }
    if (effect != 0) {
        effect->heightOffset = heightOffset;
        if ((&gFirstActorInWater)[actorIndex * 0x32C] != 0) {
            effect->timer = 0;
            effect->state = 0;
            return;
        }
        effect->state = 3;
        effect->timer = (s16)duration;
    }
}
void sound_play_with_pan(s32, s32, s32, s32, s32);
PointLight *point_light_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void action_marker_update(ActionMarker *marker) {
    u32 index;
    Actor *actor;
    ActorExtension *owner;
    s32 kind;
    s32 timer;

    actor = (Actor *)((u8 *)gActors + (u8)marker->actorIndex * (s32)sizeof(Actor));
    index = (u8)marker->actorIndex;
    switch (marker->state) {
    case 0:
        owner = gActors[index].extension;
        if (owner != NULL) {
            kind = owner->availableAction;
        } else {
            kind = 0;
        }
        /* The first-person check precedes the zero-action test in the US code. */
        if (!(kind & 0x80) && kind != 0x2A && kind != 0x2B && (kind != 0x42 || !(gKnownActionsLastByte & 4)) &&
            kind != 0x2C && owner->firstPersonView == 0 && kind != 0 && kind != 0x1F && actor->in_water == 0) {
            marker->state = 1;
            marker->timer = 0x78;
            sound_play_with_pan(0x1EB, 0x7FFF, 0x40, 0, 0);
        } else if (marker->light != NULL) {
            point_light_free(marker->light);
            marker->light = NULL;
        }
        break;
    case 1:
        timer = marker->timer;
        timer -= gFrameTicks;
        if (timer <= 0 || gActors[index].extension->availableAction == 0) {
            marker->state = 2;
            timer = 0;
        }
        marker->timer = timer;
        marker->bobPhase += gFrameTicks * 2;
        if (marker->light != NULL) {
            f32 height;

            if (gActors[index].extension->availableAction == 5) {
                height = 85.0f;
            } else {
                height = 0.0f;
            }
            marker->light->position[0] = actor->x_position;
            marker->light->position[1] =
                (actor->y_position + 160.0f + marker->heightOffset + height) + math_sin_byte(marker->bobPhase) * 15.0f;
            marker->light->position[2] = actor->z_position;
        } else {
            marker->light = point_light_create(0, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
        }
        break;
    case 2:
        if (gActors[index].extension->availableAction == 0) {
            marker->state = 0;
        }
        if (marker->light != NULL) {
            point_light_free(marker->light);
            marker->light = NULL;
        }
        break;
    case 3:
        timer = marker->timer;
        timer -= gFrameTicks;
        if (timer <= 0) {
            marker->state = 2;
            marker->timer = 0;
            break;
        }
        marker->timer = timer;
        marker->bobPhase += gFrameTicks * 2;
        if (marker->light != NULL) {
            marker->light->position[0] = actor->x_position;
            marker->light->position[1] =
                (actor->y_position + 160.0f) + math_sin_byte(marker->bobPhase) * 15.0f;
            marker->light->position[2] = actor->z_position;
        } else {
            marker->light = point_light_create(0, 0, 0, 2, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0);
        }
        break;
    }
}
void *sprite_draw_end(void *);
void matrix_scale_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);

Gfx *action_marker_draw(Gfx *gdl, ActionMarker *marker, s16 view) {
    u8 state;
    Actor *actor;
    f32 angle;
    u8 index;
    f32 height;

    state = marker->state;
    index = marker->actorIndex;
    if (state == 1 || state == 3) {
        actor = &gActors[index];
        if (actor->extension->availableAction == 5) {
            height = 85.0f;
        } else {
            height = 0.0f;
        }
        angle = gCameras[view].viewYaw;
        gdl = sprite_draw_end(gdl);
        matrix_scale_rotate_translate_fixed((s32)&marker->matrices[gFrameBufferIndex],
            0.0f, angle, 0.0f, 2.25f, 2.25f, 2.25f,
            actor->x_position,
            (actor->y_position + 160.0f + height + marker->heightOffset) + math_sin_byte(marker->bobPhase) * 15.0f,
            actor->z_position);
        gSPMatrix(gdl++, &marker->matrices[gFrameBufferIndex], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPClearGeometryMode(gdl++, G_ZBUFFER);
        gSPDisplayList(gdl++, *gActionMarkerModel);
        gSPSetGeometryMode(gdl++, G_ZBUFFER);
    }
    return gdl;
}

extern void shared_model_release(s32 arg0);

void action_marker_free(ActionMarker *marker) {
    ActionMarker *effect;

    effect = marker;
    if (effect->light != 0) {
        point_light_free(effect->light);
    }
    effect_free_later(effect);
    shared_model_release(0xA6);
}
/* Call context: action_marker_find: unique active project prototype */
void * action_marker_find(s32);

void action_marker_actor_event(void) {
    ActionMarker *effect;

    effect = action_marker_find(gDebugActorIndex);
    if (effect != 0) {
        if (effect->state == 2) {
            effect->state = 0;
            return;
        }
        if (effect->state == 3) {
            effect->state = 2;
        }
    }
}
void *action_marker_find(s32);                           /* extern */

void action_marker_on_cutscene_skip(void) {
    ActionMarker *marker;

    marker = action_marker_find(gDebugActorIndex);
    if ((marker != 0) && (marker->state == 3)) {
        marker->state = 1U;
    }
}

void *action_marker_find(s32 actorIndex) {
    EffectLink *node;
    s32 i;

    for (i = 0; i < 2; i++) {
        for (node = gEffectLists[i][80]; node != 0; node = node->next) {
            if (actorIndex == ((ActionMarker *)node)->actorIndex) {
                return node;
            }
        }
    }
    return 0;
}

void action_marker_event(u8 *marker, u8 **actors, u8 eventId) {
    if (eventId == 0) {
        s32 index = (Actor *)actors[0] - gActors;

        if (index >= 0 && index < 25 && index == marker[0x10]) {
            effect_destroy(marker);
        }
    } else if (eventId == 0x2D) {
        s32 first = (Actor *)actors[0] - gActors;
        s32 second = (Actor *)actors[1] - gActors;

        if (first >= 0 && first < 25 && second >= 0 && second < 25) {
            if (first == marker[0x10]) {
                marker[0x10] = second;
            } else if (second == marker[0x10]) {
                marker[0x10] = first;
            }
        }
    }
}

/*
 * This unit's complete .data section, one display list at
 * 0x8008AD30-0x8008AD40. Native code does not reference it; the word at
 * 0x8008C50C points at it, in a record that carries this unit's callbacks
 * action_marker_update and action_marker_draw.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gActionMarkerEndDL[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};

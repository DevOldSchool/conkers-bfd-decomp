#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_health_pickup.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

f32 cosf(f32);
f32 sinf(f32);
s32 player_add_health(void *, s32);
s32 sound_play_at_actor(s32, void *, u32, s16, s32);
void actor_get_size(void *, s16 *, s16 *, s16 *);
void scene_group_remove_by_member(u16, s32);
void placed_object_emit_health_pickup_effects(void *, void *);

/* unk_7C is the bobbing phase, unk_80 the base height, unk_84 the respawn timer. */
void placed_object_update_health_pickup(PlacedObject *object) {
    s32 i;
    f32 actorY;
    s16 height;
    s16 width;
    s16 depth;
    f32 distance;

    if (object->unk_84.w < 0x20) {
        if (object->unk_80.w == 0) {
            object->unk_80.w = object->y;
        }
        object->angleX = sinf(object->unk_7C.f) * 15.0f;
        object->angleY = object->unk_7C.f * 19.098593f;
        object->angleZ = cosf(object->unk_7C.f) * 15.0f;
        object->unk_7C.f += 0.08726647f * gFrameTimeStep;
        if (18.849556f <= object->unk_7C.f) {
            object->unk_7C.f -= 18.849556f;
        }
        object->y = (s32)(cosf(object->unk_7C.f + object->unk_7C.f) * 10.0f) + object->unk_80.w + 10;
        if (object->unk_84.w == 0) {
            for (i = 0; i < gPlayerCountWithBots; i++) {
                if (gActors[i].interaction_state == 0 || gActors[i].playerIndex == 0xFF || object->settings.w < 0) {
                    continue;
                }
                distance = ((f32)object->x - gActors[i].x_position) * ((f32)object->x - gActors[i].x_position) +
                           ((f32)object->z - gActors[i].z_position) * ((f32)object->z - gActors[i].z_position);
                if (distance < 6400.0f) {
                    actor_get_size(&gActors[i], &height, &width, &depth);
                    object->flags = 0x31;
                    actorY = gActors[i].y_position;
                    if (actorY < (f32)object->y + 80.0f && (f32)object->y - 80.0f < actorY + (f32)height &&
                        gActors[i].health > 0) {
                        if (player_add_health(&gActors[i], 1) != 0) {
                            if (object->settings.w != 0) {
                                object->unk_84.w = ((object->settings.w >> 16) & 0xFFFF) * 60;
                                object->flags70 |= 4;
                            } else {
                                object->disabled = 1;
                                scene_group_remove_by_member(2, (object - gPlacedObjects) & 0xFFFF);
                            }
                            object->flags = 0x20;
                            sound_play_at_actor(0x1CF, &gActors[i], 0x7D00, 0xC8, 0x9C4);
                            placed_object_emit_health_pickup_effects(object, &gActors[i]);
                        } else {
                            distance *= 0.0001171875f;
                            object->flags = 0x31;
                            object->alpha = (0.25f + distance) * 255.0f;
                        }
                        break;
                    }
                } else {
                    object->alpha = 0xFF;
                    object->flags = 0x21;
                }
            }
        } else {
            object->flags = 0x31;
            object->alpha = (0x20 - object->unk_84.w) << 3;
        }
    }
    if (object->unk_84.w > 0) {
        object->unk_84.w -= gFrameTicks;
        if (object->unk_84.w <= 0) {
            object->unk_84.w = 0;
            object->alpha = 0xFF;
            object->flags = 0x21;
        }
    }
}

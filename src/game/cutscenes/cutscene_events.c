#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_events.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 *
 * Original object compiled with a raised -Olimit. The limit that matters here is
 * as1's, not uopt's: uopt optimises both large functions at the default limit and
 * prints no warning, but as1 stops filling delay slots across blocks in a function
 * over its own, lower default. The ROM has those fills in both functions. as1 emits
 * them from -Olimit 521 for cutscene_handle_control_event and from 613 for cutscene_handle_playback_event.
 * Approved 2026-12-22; evidence in the boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

void cutscene_after_path_measure_noop(void) {

}
typedef struct CutsceneSoundFade {
    u8 owner, index, enabled, unk_3;
    u16 remaining, total, fadeIn, fadeOut, level;
    u8 event;
} CutsceneSoundFade;
typedef struct CutsceneSoundSource {
    u16 unk_0;
    s16 x, y, z;
    u8 unk_8[8];
    u32 flags;
    u8 unk_14[4];
    CutsceneSoundFade *fade;
} CutsceneSoundSource;
void memory_free(s32);

s32 cutscene_update_sound_fade(CutsceneSoundSource *sound, s32 arg1, u32 *volume,
    s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    CutsceneSoundFade *fade;
    s32 ramp;
    s32 in;
    s32 total;

    fade = sound->fade;
    if ((fade->enabled != 0 && gCutsceneTime[fade->owner] >= gCutsceneLength[fade->owner]) ||
        (sound->flags & 0x80)) {
        *volume = 0;
        *arg6 = 0;
        memory_free((s32)fade);
        return 1;
    }
    if (fade->event == gCutsceneIndex[fade->owner]) {
        if (gCutsceneTrackStates[fade->owner] != 0) {
            sound->x = gCutsceneTrackStates[fade->owner][fade->index].x;
            sound->y = gCutsceneTrackStates[fade->owner][fade->index].y +
                      gCutsceneTrackStates[fade->owner][fade->index].height;
            sound->z = gCutsceneTrackStates[fade->owner][fade->index].z;
        }
    }
    if (fade->remaining != 0xFFFF) {
        if (gFrameTicks < fade->remaining) {
            fade->remaining -= gFrameTicks;
        } else {
            *volume = 0;
            *arg6 = 0;
            memory_free((s32)fade);
            return 1;
        }
    }
    *volume = fade->level;
    ramp = fade->fadeOut;
    if (fade->remaining < ramp) {
        if (fade->remaining != 0) {
            *volume = *volume * (u32)fade->remaining / ramp;
        }
    } else if (fade->fadeIn != 0) {
        total = fade->total;
        in = fade->fadeIn;
        if (total - in < fade->remaining) {
            *volume = *volume * (total - fade->remaining) / in;
        }
    }
    if (fade->remaining != 0xFFFF && gCutsceneSkipState != 0) {
        *volume = *volume * gCutsceneSkipTicks / 30U;
        if (gFrameTicks >= gCutsceneSkipTicks) {
            *volume = 0;
            *arg6 = 0;
            memory_free((s32)fade);
            return 1;
        }
    }
    return 0;
}

typedef struct CutsceneEventRecord {
    s8 kind;
    u8 step;
    s16 value;
    s8 unk_4;
    s8 unk_5;
    s16 unk_6;
} CutsceneEventRecord;

s32 cutscene_find_event(u32 afterAddress, s32 kind, s32 track, void **result, s32 matchValue, s32 value,
                  s32 matchField4, s32 field4Value, s32 matchField5, s32 field5Value, s32 owner) {
    CutsceneEventRecord **slot;
    CutsceneEventRecord *record;
    s32 offset;
    s32 time;
    u32 count;

    slot = (CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track * 4);
    if (*slot != NULL) {
        time = (*slot)->value;
        record = *slot + 4;
        offset = (u8 *)record - (u8 *)*slot;
        count = gCutsceneEventCounts[owner][track];
        while ((u32)(offset >> 3) < count) {
            if (record->step == 0 && record->kind == 0) {
                time = record->value;
            } else {
                if ((afterAddress < (u32)record) && (kind == record->kind) &&
                    ((matchValue == 0) || ((matchValue == 1) && (value == record->value))) &&
                    ((matchField4 == 0) || ((matchField4 == 1) && (field4Value == record->unk_4))) &&
                    ((matchField5 == 0) || ((matchField5 == 1) && (field5Value == record->unk_5)))) {
                    *result = record;
                    return time;
                }
                while (record->step == 0) {
                    if (record->kind == 0) {
                        time = record->value;
                        break;
                    }
                    offset += 8;
                    record++;
                    if ((u32)(offset >> 3) >= count) {
                        break;
                    }
                    if ((afterAddress < (u32)record) && (kind == record->kind) &&
                        ((matchValue == 0) || ((matchValue == 1) && (value == record->value))) &&
                        ((matchField4 == 0) || ((matchField4 == 1) && (field4Value == record->unk_4))) &&
                        ((matchField5 == 0) || ((matchField5 == 1) && (field5Value == record->unk_5)))) {
                        *result = record;
                        return time;
                    }
                }
                time += record->step;
            }
            offset += 8;
            record++;
        }
    }
    *result = NULL;
    return gCutsceneLength[owner];
}

void cutscene_find_surrounding_events(void **previousEvent, void **nextEvent, s32 *previousTime, s32 *nextTime,
                   s32 track, s32 kind, s32 matchValue, s32 value,
                   s32 matchField4, s32 field4Value, s32 queryTime, s32 owner) {
    CutsceneEventRecord **slot;
    CutsceneEventRecord *record;
    s32 offset;
    s32 time;
    u32 count;

    if (previousEvent != NULL) {
        *previousEvent = NULL;
    }
    *nextEvent = NULL;
    if (previousTime != NULL) {
        *previousTime = 0;
    }
    *nextTime = gCutsceneLength[owner];
    slot = (CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track * 4);
    if (*slot == NULL) {
        return;
    }
    record = *slot + 4;
    offset = (u8 *)record - (u8 *)*slot;
    count = gCutsceneEventCounts[owner][track];
    time = (*slot)->value;
    while ((u32)(offset >> 3) < count) {
        if (record->step == 0 && record->kind == 0) {
            time = record->value;
        } else {
            if ((queryTime >= time) && (kind == record->kind) &&
                ((matchValue == 0) || ((matchValue == 1) && (value == record->value))) &&
                ((matchField4 == 0) || ((matchField4 == 1) && (field4Value == record->unk_4)))) {
                if (previousEvent != NULL) {
                    *previousEvent = record;
                }
                if (previousTime != NULL) {
                    *previousTime = time;
                }
            }
            if ((queryTime < time) && (kind == record->kind) &&
                ((matchValue == 0) || ((matchValue == 1) && (value == record->value))) &&
                ((matchField4 == 0) || ((matchField4 == 1) && (field4Value == record->unk_4)))) {
                *nextEvent = record;
                *nextTime = time;
                return;
            }
            offset = (u8 *)record - (u8 *)*slot;
            count = gCutsceneEventCounts[owner][track];
            while (record->step == 0) {
                if (record->kind == 0) {
                    time = record->value;
                    break;
                }
                offset += 8;
                record++;
                if ((u32)(offset >> 3) >= count) {
                    break;
                }
                if ((gCutsceneTime[owner] >= time) && (kind == record->kind) &&
                    ((matchValue == 0) || ((matchValue == 1) && (value == record->value))) &&
                    ((matchField4 == 0) || ((matchField4 == 1) && (field4Value == record->unk_4)))) {
                    if (previousEvent != NULL) {
                        *previousEvent = record;
                    }
                    if (previousTime != NULL) {
                        *previousTime = time;
                    }
                    offset = (u8 *)record - (u8 *)*slot;
                    count = gCutsceneEventCounts[owner][track];
                } else if ((gCutsceneTime[owner] < time) && (kind == record->kind) &&
                    ((matchValue == 0) || ((matchValue == 1) && (value == record->value))) &&
                    ((matchField4 == 0) || ((matchField4 == 1) && (field4Value == record->unk_4)))) {
                    *nextEvent = record;
                    *nextTime = time;
                    return;
                }
            }
            time += record->step;
        }
        offset += 8;
        record++;
    }
}

void cutscene_dispatch_event(void *, s32, s32, s32, s32);

typedef struct CutsceneQueueEntry {
    s32 record;
    s32 time;
    u8 track;
    u8 unk_9;
    s16 offset;
} CutsceneQueueEntry;

void cutscene_dispatch_queued_events(s32 count, s32 owner) {
    s32 i;
    CutsceneQueueEntry *entry;

    for (i = 0; i < count; i++) {
        entry = (CutsceneQueueEntry *)gCutsceneEventQueue + i;
        cutscene_dispatch_event((void *)entry->record, entry->track, (u16)entry->offset, entry->time, owner);
    }
}

void cutscene_queue_event(CutsceneQueueEntry *queue, s32 *count, s32 record, s32 track, s32 offset, s32 time,
                          s32 owner) {
    s32 i;
    s32 pos;

    if (*count >= gCutsceneEventQueueCapacity) {
        cutscene_dispatch_queued_events(*count, owner);
        *count = 0;
        return;
    }
    pos = *count;
    for (i = 0; i < *count; i++) {
        if (queue[i].time >= time) {
            pos = i;
            break;
        }
    }
    for (i = *count - 1; i >= pos; i--) {
        queue[i + 1] = queue[i];
    }
    queue[pos].record = record;
    queue[pos].track = track;
    queue[pos].offset = offset;
    queue[pos].time = time;
    *count += 1;
}
void cutscene_dispatch_queued_events(s32, s32);
void cutscene_queue_event(CutsceneQueueEntry *, s32 *, s32, s32, s32, s32, s32);

void cutscene_run_events(s32 mode, s32 owner) {
    CutsceneEventRecord *record;
    s32 time;
    s32 track;
    s32 queued;

    if (gCutsceneEndHoldState == 2 || gCutsceneState[owner] != 1 || gCutsceneEventQueueCapacity == 0) {
        return;
    }
    gCutsceneActorsOnly = 0;
    queued = 0;
    for (track = 0; track < gCutsceneTrackCount[owner]; track++) {
        if (*(CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track * 4) == NULL) {
            continue;
        }
        if (gCutscenePreviousTime[owner] != gCutsceneTime[owner]) {
            record = *(CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track * 4) + 4;
            time = (*(CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track * 4))->value;
            while ((u32)(record - *(CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track * 4)) <
                   gCutsceneEventCounts[owner][track]) {
                if (record->step == 0 && record->kind == 0) {
                    time = record->value;
                } else {
                    if (gCutsceneTime[owner] >= time && gCutscenePreviousTime[owner] < time) {
                        while (1) {
                            if ((u32)(record - *(CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track *
                                4)) >= gCutsceneEventCounts[owner][track]) {
                                break;
                            }
                            if ((mode == 0 && record->kind != 0x11) || (mode == 1 && record->kind == 0x11)) {
                                // RULE-EXCEPTION: cast, the argument is the unsigned index the compare at 0x1502445C keeps in $v0 (sw $v0,0x10($sp) at 0x150244B0); without the cast it scores 1880
                                cutscene_queue_event((CutsceneQueueEntry *)gCutsceneEventQueue, &queued,
                                                     (s32)record, track,
                                              (u32)(record - *(CutsceneEventRecord **)(gCutsceneEvents + owner *
                                                  0x78 + track * 4)), time, owner);
                            }
                            if (record->step != 0 || (record->step == 0 && record->kind == 0)) {
                                break;
                            } else {
                                record++;
                            }
                        }
                    }
                    if (gCutsceneTime[owner] < time) {
                        break;
                    }
                    while (record->step == 0) {
                        if (record->kind == 0) {
                            time = record->value;
                            break;
                        }
                        record++;
                        if ((u32)(record - *(CutsceneEventRecord **)(gCutsceneEvents + owner * 0x78 + track *
                            4)) >= gCutsceneEventCounts[owner][track]) {
                            break;
                        }
                    }
                    time += record->step;
                }
                record++;
            }
        }
    }
    cutscene_dispatch_queued_events(queued, owner);
    gCutsceneActorsOnly = 1;
    if (mode == 0) {
        gCutsceneEventsProcessed[owner] = 1;
    }
}
typedef struct CutsceneCommandFields {
    s8 type;
    u8 unk_1;
    s16 id;
    s8 mode;
    s8 variant;
    s16 value;
} CutsceneCommandFields;

typedef struct Game50D80ActorLink {
    u8 pad0[0x17];
    u8 unk_17;
    s16 unk_18;
    u8 pad1A[0xD];
    s8 unk_27;
    u8 pad28[0x26];
    s8 unk_4E;
} Game50D80ActorLink;

typedef struct Game50D80Object {
    u8 pad0[0x6E];
    u8 unk_6E;
    u8 pad6F[4];
    u8 unk_73;
    u8 pad74[8];
    s32 unk_7C;
    s32 unk_80;
    s32 unk_84;
} Game50D80Object;

typedef struct Game50D80ActorRef {
    Actor *actor;
    u8 type;
} Game50D80ActorRef;

void sound_set_cutscene_filter(s32);
void cutscene_release_text_slot(TextSlot *, s32);
TextSlot *cutscene_acquire_text_slot(s32, s32);
void level_request_change(s32, s32, s32, s32, s32);
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
s32 actor_die(u8 *);
void actor_attach_to_carrier(void *, s32, void *);
void actor_remove(u8 *, s32);
void actor_event_set_attachment_3c_time(void);
s32 actor_add_attachment_set(s32, s32, f32, s32);
void actor_remove_attachment_set(void *, s32);
void timer_display_set_enabled(s32);
void cutscene_create_pipe_stream(u8);
void actor_enable_tether_lines(void *);
void actor_disable_tether_lines(void *);
void texture_swings_set_target(s32);
void patch_mesh_enable_once(void);
void cutscene_clear_tripwire_zone_flags(void);
void cutscene_create_throne_image(s32, s32, s32, s32);
void zone_drifting_model_emitter_create(u8, s32);
void level_enable_zone_25_lights(void);
void cutscene_create_frontend_image(s32, s32, s32);
void view_set_clip_planes(s32, f32, f32);
void trail_effect_send_event(s32, u8);
s32 actor_control_attached_effects(void *, s16, s32, s32);
void level_set_flare_lighting(u8);
void effect_send_event_to_all(s32, u8);
void *text_box_request_advance(void *);
void *text_box_request_instant_advance(void *);
void view_flash_start(s32, s32, s32, s32, s32, s32);
void screen_flash_start(s32, s32, s32, s32, s32);
s32 character_fire_create(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
const u8 *character_fire_get_variants(u8 *, s32 *);
void actor_stop_particle_lists(void *);
void body_drip_send_event(void *, u8);
s32 joint_trail_create(void *, s32, s16, u8, u8, s32);
void rising_beam_scatter_create(u8, u8, void *, f32 *, f32, f32, s16, u8, s32);
s32 life_pickup_create(Vec3f *, f32, u8, u8, u8, s32, s32);
void tripwire_beam_send_command(s32, void *);
void sight_create_full(Camera *, u8, s8, u8, s32);
void sight_remove(void *);
void liquid_column_send_start(s32);
void liquid_column_send_stop(s32);
void menu_start_title(void);
void game_end(s32);
void actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);
void actor_set_default_expression(Actor *, s32);
void cutscene_create_sliding_markers(s32, s32, s32, s32);
void *text_box_create(u32, s32, s32, void (*)(TextDescriptor *, s32, s32), TextDescriptor *, s32);
void *joint_emitter_create_preset(void *, s16, s16, u8, u8, s32, const void *);

/*
 * This unit's .data section runs from 0x80084110 to 0x8008415A plus end-of-object padding to
 * 0x80084160 (one end fixed): this table, cutscene_handle_control_event's four local initialisers (0x80084118,
 * 0x80084124, 0x8008412C, 0x8008413C) and cutscene_handle_playback_event's colours (0x80084148).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gCutsceneFadeColors[6] = { 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF };

s32 cutscene_handle_control_event(CutsceneEventRecord *record, s32 track, s32 eventIndex, s32 eventTime, s32 sceneSlot,
                  Actor *actor, Game50D80Object *object, void *trackPosition, s32 sceneIndex) {
    if (gCutsceneTextEnabled != 0 && (record->kind == 7 || record->kind == 0xE || record->kind == 0xF ||
                            record->kind == 0x10 || record->kind == 0x12)) {
        s32 index;
        TextSlot *message;
        u8 *text;
        u8 colors[3][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xFF, 0xA0 }, { 0x3C, 0x3C, 0x3C } };
        s32 create;

        if ((record->kind == 7 && gLanguage != 0) || (record->kind == 0xE && gLanguage != 4) ||
            (record->kind == 0xF && gLanguage != 2) || (record->kind == 0x10 && gLanguage != 3) ||
            (record->kind == 0x12 && gLanguage != 1)) {
            return 1;
        }
        if (record->unk_4 == 0) {
            create = 1;
        } else {
            create = 0;
        }
        message = cutscene_acquire_text_slot(track, create);
        if (message != NULL) {
            if (record->unk_4 == 0) {
                if (message->descriptor.count) {
                    text_box_destroy(message->box);
                }
                text = gCutsceneStrings[sceneSlot][record->value];
                if (*text == 0xBE) {
                    message->descriptor.flags = 0x8013;
                    text++;
                } else if (*text == 0xBF) {
                    message->descriptor.flags = 0x8019;
                    text++;
                } else {
                    message->descriptor.flags = 0x8011;
                }
                message->descriptor.text.string = text;
                message->descriptor.countdownStart = 100;
                message->descriptor.count = 1;
                message->descriptor.unk_24 = 0;
                message->descriptor.x = &gCutsceneTrackStates[sceneSlot][track].unk_C;
                message->descriptor.y = &gCutsceneTrackStates[sceneSlot][track].yaw;
                message->descriptor.unk_2B = 1;
                message->descriptor.anglePercent = &gCutsceneTrackStates[sceneSlot][track].unk_14;
                message->descriptor.rgb[0] = colors[record->unk_5][0];
                message->descriptor.rgb[1] = colors[record->unk_5][1];
                message->descriptor.rgb[2] = colors[record->unk_5][2];
                if (record->unk_5 == 2) {
                    message->descriptor.flags |= 0x40000;
                }
                message->box = text_box_create(0, 0, 0, NULL, &message->descriptor, sceneIndex);
            } else if (record->unk_4 == 1) {
                cutscene_release_text_slot(message, record->unk_5);
            } else {
                if (record->unk_5 == 0) {
                    message->box = text_box_request_advance(message->box);
                } else {
                    message->box = text_box_request_instant_advance(message->box);
                }
                if (record->unk_6 != 0) {
                    index = record->unk_6 - 1;
                    message->descriptor.rgb[0] = colors[index][0];
                    message->descriptor.rgb[1] = colors[index][1];
                    message->descriptor.rgb[2] = colors[index][2];
                    if (index == 2) {
                        message->descriptor.flags |= 0x40000;
                    } else {
                        message->descriptor.flags &= ~0x40000;
                    }
                }
            }
        }
    } else if (record->kind == 0xC) {
        void *event;
        s32 time;

        if (record->value != 0) {
            if (record->unk_6 != 0) {
                actor_set_default_expression(actor, record->value);
            } else {
                if (record->unk_5 != 0) {
                    time = 0xFFFF;
                } else {
                    time = cutscene_find_event((u32)record, record->kind, track, &event, 0, 0, 0, 0, 0, 0,
                                               sceneSlot) - eventTime;
                }
                actor_set_timed_expression(actor, record->value, 3, time, record->unk_4);
            }
        }
    } else if (record->kind == 0xD) {
        ActorAttachment *bone;

        if (actor == NULL) {
            return 1;
        }
        if (record->unk_4 == 0) {
            actor_add_attachment_set((s32)actor, record->value + 1, 1.0f, 0);
        } else if (record->unk_4 == 1) {
            actor_remove_attachment_set(actor, record->value + 1);
        } else {
            bone = actor_find_attachment(actor, record->value + 1, 0);
            if (bone != NULL) {
                if (record->unk_4 == 2) {
                    bone->textures[0] = gCutsceneBoneTextureIds[record->unk_5];
                } else if (record->unk_4 == 3) {
                    bone->textures[1] = gCutsceneBoneTextureIds[record->unk_5];
                }
            }
        }
    } else if (record->kind == 4) {
        void *event;
        s32 rate;

        if (actor == NULL) {
            return 1;
        }
        rate = (cutscene_find_event((u32)record, record->kind, track, &event, 0, 0, 0, 0, 0, 0,
            sceneSlot) - eventTime) / 2;
        if (rate >= 0x100) {
            rate = 0xFF;
        } else if (rate == 0) {
            rate = 1;
        }
        if (record->unk_4 == 0) {
            actor->morph = record->value;
            actor->morphDuration = rate;
        }
    } else if (record->kind == 3) {
        if (record->value >= gCutsceneTrackCount[sceneSlot]) {
            return 1;
        }
        if (gCutsceneTrackChannels[sceneSlot][record->value].kind == 1 && gCutsceneCameraTrack != record->value) {
            gCutsceneCameraTrack = record->value;
            gCameraSnapFrames[0] = 4;
            gCameras->specialFlags |= 4;
        }
    } else if (record->kind == 9) {
        if (actor == NULL) {
            return 1;
        }
        actor->blinkCode[record->unk_4] = record->value + 0xA;
    } else if (record->kind == 1) {
        s32 value;

        if (actor == NULL) {
            return 1;
        }
        value = record->value;
        if (value == 0) {
            value = 0xFF;
        }
        actor->representationOverride = value;
    } else if (record->kind == 5) {
        if (record->value == 0x3B) {
            if (record->unk_4 == 0) {
                gCutsceneBandPercent = &gCutsceneTrackStates[sceneSlot][track].unk_28;
            } else {
                gCutsceneBandPercent = NULL;
            }
        } else if (record->value == 8) {
            gCutsceneDrawAllActors[sceneSlot] = !record->unk_4;
        } else if (record->value == 9) {
            gCutsceneDrawAllObjects[sceneSlot] = !record->unk_4;
        } else if (record->value == 0xD) {
            gCutsceneUpdateAllActors[sceneSlot] = !record->unk_4;
        } else if (record->value == 0x12) {
            gCutsceneKeepSpawnedActors[sceneSlot] = !record->unk_4;
        } else if (record->value == 0x13) {
            gCutsceneEvent13Values[sceneSlot] = record->unk_4;
        } else if (record->value == 0x15) {
            gCutsceneAllowAnimationEvents[sceneSlot] = !record->unk_4;
        } else if (record->value == 0x14) {
            if (actor == NULL) {
                return 1;
            }
            if (record->unk_4 == 0) {
                actor_die((u8 *)actor);
            } else {
                actor_remove((u8 *)actor, 0);
            }
        } else if (record->value == 0x41) {
            u8 tint[2][3] = { { 0xFF, 0x00, 0x00 }, { 0x00, 0x00, 0x00 } };

            if (actor == NULL) {
                return 1;
            }
            if (record->unk_4 == 0) {
                actor->tintParam0 = tint[record->unk_5][0];
                actor->tintParam1 = tint[record->unk_5][1];
                actor->tintParam2 = tint[record->unk_5][2];
                actor->tintMode = 1;
                actor->tintData.p = &gCutsceneTrackStates[sceneSlot][track].unk_30;
            } else {
                actor->tintMode = 0;
                actor->tintData.p = NULL;
            }
        } else if (record->value == 0x44) {
            s32 mode;
            s32 value;

            if (record->unk_5 != 0) {
                value = record->unk_6;
                mode = 2;
            } else {
                value = 0;
                mode = 1;
            }
            level_request_change(mode, record->unk_4, value, 0, 0);
        } else if (record->value == 0x17) {
            if (actor == NULL) {
                return 1;
            }
            actor->firstJointMode = !record->unk_4;
            if (actor->firstJointMode) {
                actor->firstJointMode += record->unk_5;
            }
            if (record->unk_4 == 0) {
                actor->firstJointRange = record->unk_6;
            }
        } else if (record->value == 0x16) {
            if (actor == NULL) {
                return 1;
            }
            actor->secondJointMode = !record->unk_4;
            if (actor->secondJointMode) {
                actor->secondJointMode += record->unk_5;
            }
            if (record->unk_4 == 0) {
                actor->secondJointRange = record->unk_6;
            }
        // RULE-EXCEPTION: empty test, the reference compares the value with 0x18 and returns handled; without it scores 8898
        } else if (record->value == 0x18) { // rom-evidence: 0x15025004 li at,24; 0x15025008 beq s0,at to the common return
        } else if (record->value == 0x1D) {
            if (gCutsceneTrackChannels[sceneSlot][track].kind == 3 && object != NULL) {
                if (record->unk_4 == 0) {
                    object->unk_6E = 1;
                } else {
                    object->unk_6E = 0;
                }
            }
        } else if (record->value == 0x1E) {
            gCutsceneNextIndexPlusOne = record->unk_4 + 1;
            gCutsceneNextLevel = gLevel;
        } else if (record->value == 3) {
            Game50D80Object *target;

            target = placed_object_find_by_id(record->unk_6);
            if (target == NULL) {
                return 1;
            }
            target->unk_73 &= ~3;
            if (record->unk_5 == 0) {
                target->unk_73 |= 2;
            } else {
                target->unk_73 |= 1;
            }
        } else if (record->value == 0x6C) {
            switch (record->unk_4) {
            case 0: {
                Vec3f position;

                position.x = gCutsceneTrackStates[sceneSlot][track].x;
                position.y = gCutsceneTrackStates[sceneSlot][track].y;
                position.z = gCutsceneTrackStates[sceneSlot][track].z;
                life_pickup_create(&position, gCutsceneTrackStates[sceneSlot][track].yaw, 1, 0, 2, 0xFF, 1);
            } break;
            case 1: {
                f32 position[3];

                position[0] = gCutsceneTrackStates[sceneSlot][track].x;
                position[1] = gCutsceneTrackStates[sceneSlot][track].y;
                position[2] = gCutsceneTrackStates[sceneSlot][track].z;
                rising_beam_scatter_create(5, 1, NULL, position, -10000.0f, 100.0f, -1, sceneIndex, 1);
            } break;
            case 2:
                timed_effect_send_event(NULL, record->unk_5 ? 0x2B : 0x2C);
                break;
            case 3:
                if (record->unk_5) {
                    point_light_set_group_disabled(1, 0);
                    point_light_set_group_disabled(2, 1);
                } else {
                    point_light_set_group_disabled(1, 1);
                    point_light_set_group_disabled(2, 0);
                } break;
            case 4:
                level_set_flare_lighting(record->unk_5);
                break;
            case 5:
                light_effect_send_event(0x28, 0x17, 0);
                break;
            case 6:
                liquid_column_send_start(record->unk_5);
                break;
            case 7:
                point_light_set_group_disabled(3, record->unk_5 ? 0 : 1);
                break;
            case 8:
                cutscene_create_pipe_stream(record->unk_5);
                break;
            case 9: {
                u8 i;
                const s32 ids[4] = { 0x12, 0x13, 0x14, 0x15 };

                for (i = 0; i < 4; i++) {
                    tripwire_beam_send_command(2, &gZones[ids[i]]);
                }
            } break;
            case 10:
                sight_create_full(gCameras, 0, track, sceneIndex, 1);
                break;
            case 11:
                sight_remove(gCameras);
                break;
            case 12:
                patch_mesh_enable_once();
                break;
            case 13:
                level_enable_zone_25_lights();
                break;
            case 14:
                cutscene_clear_tripwire_zone_flags();
                break;
            case 15:
                zone_drifting_model_emitter_create(0xFF, 1);
                break;
            case 16:
                effect_send_event_to_all(0, 0x4E);
                break;
            case 17:
                effect_send_event_to_all(0, 0x4F);
                break;
            case 18:
                liquid_column_send_stop(record->unk_5);
                break;
            case 19:
                point_light_set_group_disabled(0xB, 0);
                break;
            case 20:
                if (actor != NULL) {
                    actor_stop_particle_lists(actor);
                    joint_emitter_send_event(0, 0x49);
                } break;
            case 21:
                timed_effect_send_event(NULL, record->unk_5 ? 0x55 : 0x56);
                break;
            case 22:
                if (actor != NULL) {
                    actor_create_joint_0_blood_spray(actor, 0xFF, 1);
                } break;
            case 23:
                if (actor != NULL) {
                    Game50D80ActorRef ref;

                    ref.actor = actor;
                    ref.type = actor->unique_id;
                    body_drip_send_event(&ref, 0x50);
                } break;
            }
        } else if (record->value == 0x6E) {
            const u8 *list;
            s32 count;

            list = character_fire_get_variants((u8 *)actor, &count);
            if (list != NULL && record->unk_6 < count) {
                character_fire_create(actor, list[record->unk_6], -1, -1, -1, -1, 0, 0, 0xFF, 1);
            }
        } else if (record->value == 5) {
            s32 slot;
            void *event;
            s32 time;
            s32 sounds[4] = { 13, 14, 15, 16 };
            u8 volume;

            if (record->unk_4 == 0) {
                slot = record->unk_5;
                if (slot >= 4) {
                    slot = 3;
                }
                time = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 0, 0, 1,
                                     record->unk_5, sceneSlot) - eventTime;
                if (record->unk_6 != 0) {
                    time = 0x3E7;
                    volume = 0xFF;
                } else {
                    volume = sceneIndex;
                }
                joint_emitter_create_preset(actor, sounds[slot], time, 0, volume, 0, "Cutscene 1");
            }
        } else if (record->value == 0x36) {
            if (record->unk_4 == 0) {
                joint_trail_create(actor, 0, 0x12C, 0, sceneIndex, 0);
            } else if (record->unk_4 == 1) {
                Game50D80ActorRef ref;

                ref.actor = actor;
                ref.type = actor->unique_id;
                trail_effect_send_event((s32)&ref, 7);
            }
        } else if (record->value == 0x30) {
            u8 anim;

            if (actor == NULL) {
                return 1;
            }
            switch (record->unk_4) {
            case 0:
                anim = 0xC;
                break;
            case 1:
                anim = 4;
                break;
            case 2:
                anim = 7;
                break;
            case 3:
                anim = 0xA;
                break;
            default:
                anim = 0xC;
                break;
            }
            actor_control_attached_effects(actor, 0xD, anim, 0);
        } else if (record->value == 0x46) {
            if (record->unk_4 != 0) {
                actor_enable_tether_lines(actor);
            } else {
                actor_disable_tether_lines(actor);
            }
        } else if (record->value == 0x25) {
            if (record->unk_4 != 0) {
                gCutsceneNearPlane = record->unk_4;
            } else {
                gCutsceneNearPlane = gNearPlane;
            }
            view_set_clip_planes(0, gCutsceneNearPlane, gCutsceneFarPlane);
        } else if (record->value == 0x58) {
            if (record->unk_6 != 0) {
                gCutsceneFarPlane = record->unk_6 * 10;
            } else {
                gCutsceneFarPlane = gFarPlane;
            }
            view_set_clip_planes(0, gCutsceneNearPlane, gCutsceneFarPlane);
        } else if (record->value == 0x3C) {
            s32 mask;

            if (actor != NULL) {
                mask = record->unk_4;
                mask <<= 16;
                mask |= record->unk_6;
                if (record->unk_5 == 0) {
                    actor->hiddenParts = mask;
                } else if (record->unk_5 == 1) {
                    actor->hiddenParts |= mask;
                } else {
                    actor->hiddenParts &= ~(mask | 1);
                }
            }
        } else if (record->value == 0x3D) {
            s32 slot;

            if (actor != NULL) {
                if (record->unk_4 == 0) {
                    slot = actor_find_index_by_id(record->unk_6);
                    if (slot != -1) {
                        actor->unk101 |= 4;
                        actor->parentIndexPlusOne = slot + 1;
                        actor->parentJoint = record->unk_5;
                    }
                } else {
                    actor->parentIndexPlusOne = 0;
                }
            }
        } else if (record->value == 0x42) {
            if (record->unk_4 == 0) {
                gBarnOverlayCommand = 1;
            } else if (record->unk_4 == 1) {
                gBarnOverlayCommand = 4;
            } else if (record->unk_4 == 3) {
                gBarnOverlayCommand = 2;
            } else if (record->unk_4 == 4) {
                gBarnOverlayCommand = 5;
            } else if (record->unk_4 == 5) {
                gBarnOverlayCommand = 6;
            } else if (record->unk_4 == 6) {
                gBarnOverlayCommand = 7;
            } else if (record->unk_4 == 7) {
                gBarnOverlayCommand = 8;
            } else if (record->unk_4 == 8) {
                gBarnOverlayCommand = 9;
            } else if (record->unk_4 == 9) {
                gBarnOverlayCommand = 10;
            }
        } else if (record->value == 0x43) {
            if (record->unk_4 == 0) {
                s32 time;
                void *event;

                time = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 0, 0, 0, 0,
                                           sceneSlot) - eventTime;
                cutscene_create_sliding_markers(gCutsceneTrackStates[sceneSlot][track].unk_24,
                              gCutsceneTrackStates[sceneSlot][track].unk_28, time, sceneIndex);
            }
        } else if (record->value == 0x45) {
            s32 time;
            void *event;

            if (record->unk_4 == 0) {
                time = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 0, 0, 0, 0,
                                           sceneSlot) - eventTime;
                framebuffer_pulse_create(0, time, 0xFF, 0, 0, gPlayerViewLastIndex, 0, 0);
            }
        } else if (record->value == 0x49) {
            if (actor != NULL) {
                if (record->unk_4 < 3) {
                    /* word 0 to 2: unk2E4, unk2E8, unk2EC */
                    (&actor->unk2E4.w)[record->unk_4] = record->unk_6;
                }
            }
        } else if (record->value == 0x4B) {
            if (actor != NULL) {
                actor->hiddenJoints = (record->unk_6 & 0xFFFF) | ((record->unk_5 & 0xFF) << 16) |
                    ((record->unk_4 & 0xFF) << 24);
            }
        } else if (record->value == 0x4A) {
            if (record->unk_4 == 0) {
                sound_set_cutscene_filter(record->unk_5);
            } else {
                sound_set_cutscene_filter(0);
            }
        } else if (record->value == 0x54) {
            gCutsceneUseActorDrawDistance[sceneSlot] = ~record->unk_4;
        } else if (record->value == 0x55) {
            texture_swings_set_target(record->unk_4);
        } else if (record->value == 0x59) {
            gCutsceneFadeAtEnd = 1;
        } else if (record->value == 0x5A) {
            gDebugActorIndex = actor - gActors;
            if (actor->id == 0x53) {
                actor->owner = 0;
                actor_catch_owner(actor, 156.0f, 1, 4, 0, 0xA, 0xFF, 0, 1, 0);
            } else if (actor->id == 0x28) {
                actor->owner = 0;
                actor_catch_owner(actor, 180.0f, 5, 0x44, 1, 1, 0xFF, 0, 1, 0);
            } else if (actor->id == 0x21) {
                actor->owner = 0;
                actor_catch_owner(actor, 156.0f, 0x19, 4, 0, 0xF, 0xFF, 0, 1, 0);
            }
        } else if (record->value == 0x71) {
            gActors[0].rootOffsetY = 0;
            ((Game50D80ActorLink *)gActors[0].extension)->unk_4E = 0;
            gActors[0].parentIndexPlusOne = 0;
            ((Game50D80ActorLink *)gActors[0].extension)->unk_27 = 0;
            gActors[0].noShoveFlags &= ~0x01000000;
            if (actor != NULL) {
                actor->carriedActor = 0;
            }
        } else if (record->value == 0x37) {
            s32 time;
            void *event;
            s32 alpha;
            u8 glow[3][3] = { { 0xFF, 0x00, 0x00 }, { 0x00, 0x35, 0x46 }, { 0xFF, 0xFF, 0xFF } };

            time = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 0, 0, 0, 0,
                                       sceneSlot) - eventTime;
            if (record->unk_4 == 0) {
                if (record->unk_6 != 0) {
                    alpha = record->unk_6;
                } else {
                    alpha = 0x7F;
                }
                view_flash_start(glow[record->unk_5][0], glow[record->unk_5][1], glow[record->unk_5][2],
                              alpha, time, 0);
            } else {
                gViewFlashTimers[0] = 0;
            }
        } else if (record->value == 0x38) {
            s32 time;
            void *event;
            s32 speed;

            time = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 0, 0, 0, 0,
                                       sceneSlot) - eventTime;
            if (record->unk_4 == 0) {
                if (record->unk_6 != 0) {
                    speed = record->unk_6;
                } else {
                    speed = 4;
                }
                screen_flash_start(record->unk_5, time, speed, 0x7F, 1);
            } else {
                gScreenFlashTimer = 0;
            }
        } else if (record->value == 0x5C) {
            if (record->unk_4 == 0) {
                void *event;
                s32 end;
                s32 start;
                s32 fade;

                end = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 1, 1, 1,
                                          record->unk_5, sceneSlot);
                start = cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 1, 2, 1,
                                            record->unk_5, sceneSlot) - eventTime;
                if (event == NULL) {
                    start = 0;
                }
                fade = end - cutscene_find_event((u32)record, record->kind, track, &event, 1, record->value, 1, 3,
                    1, record->unk_5, sceneSlot);
                if (event == NULL) {
                    fade = 0;
                }
                if (gLevel == LEVEL_W5_THRONE_ROOM) {
                    cutscene_create_throne_image(start, end - eventTime - fade - start, fade, record->unk_5);
                } else if (gLevel == LEVEL_WFRONTEND_TABLE) {
                    cutscene_create_frontend_image(start, end - eventTime - fade - start, fade);
                }
            }
        } else if (record->value == 0x62) {
            gSceneHeader->mode = 0;
        } else if (record->value == 0x7C) {
            gCutsceneSkipSky = !record->unk_4;
        } else if (record->value == 0x84) {
            gSkyUseDarkFill = !record->unk_4;
        } else if (record->value == 0x85) {
            gCutsceneBlockPause = !record->unk_4;
        } else if (record->value == 0x63) {
            gSoundVolumeTarget = record->unk_6;
        } else if (record->value == 0x64) {
            if (record->unk_4 == 0) {
                gCutsceneWipeActive = 1;
                gCutsceneWipePercent = &gCutsceneTrackStates[sceneSlot][track].unk_28;
                gCutsceneWipeXPercent = &gCutsceneTrackStates[sceneSlot][track].unk_24;
                gCutsceneWipeYPercent = &gCutsceneTrackStates[sceneSlot][track].unk_2C;
            } else {
                gCutsceneWipeActive = 0;
            }
        } else if (record->value == 0x66) {
            // RULE-EXCEPTION: empty test, the reference loads and tests the field with nothing guarded; without it scores 1780
            // rom-evidence: 0x15026170 lb t7,4(s2); 0x15026174 bnel t7,zero to the common return
            if (record->unk_4 == 0) {
            }
        } else if (record->value == 0x67) {
            menu_start_title();
        } else if (record->value == 0x73) {
            game_end(0);
        } else if (record->value == 0x69) {
            if (actor != NULL) {
                if (record->unk_4 == 0) {
                    actor->gravity = 4.0f;
                    actor->y_velocity = 20.0f;
                } else if (record->unk_4 == 1) {
                    actor->gravity = 0.0f;
                    actor->y_velocity = 0.0f;
                } else if (record->unk_4 == 2) {
                    actor_remove_attachment_set(actor, 0x11);
                    actor->unkA9 = 0;
                } else if (record->unk_4 == 3) {
                    gDebugActorIndex = actor - gActors;
                    gActors[0].carriedActor = gDebugActorIndex + 100;
                    gActors[0].xz_velocity = 0.0f;
                    ((Game50D80ActorLink *)gActors[0].extension)->unk_18 = 0;
                    actor_attach_to_carrier(actor, 0, &gDebugActorIndex);
                    actor->parentJoint = 9;
                    actor->parentIndexPlusOne = 1;
                    actor->unk101 |= 4;
                } else if (record->unk_4 == 4) {
                    ((Game50D80ActorLink *)gActors[0].extension)->unk_17 = 1;
                } else if (record->unk_4 == 5) {
                    gActorCurrent = actor;
                    actor_event_set_attachment_3c_time();
                } else if (record->unk_4 == 6) {
                    ((Game50D80ActorLink *)actor->extension)->unk_4E = 0;
                }
            }
        } else if (record->value == 0x6A) {
            gCutsceneReturnYaw = record->unk_6;
        } else if (record->value == 0x7A) {
            gCutsceneBlendDuration = record->unk_5 * 60;
            gCutsceneBlendYaw = record->unk_6;
        // RULE-EXCEPTION: empty test, the reference compares the value with 0x6B and returns handled; without it scores 415
        } else if (record->value == 0x6B) { // rom-evidence: 0x1502634C li at,107; 0x15026350 beq s0,at to the common return
        } else if (record->value == 0x6D) {
            gCutsceneHideLevel = !record->unk_4;
        } else if (record->value == 0x74) {
            gFrameTimeDivisor = record->unk_5;
        } else if (record->value == 0x6F) {
            if (actor != NULL) {
                actor->textureIndex[record->unk_4] = record->unk_5;
            }
        } else if (record->value == 0x70) {
            gCutsceneEndHoldState = 1;
        } else if (record->value == 0x72) {
            if (actor != NULL) {
                actor->modelOffsetY = gModelDescriptors[actor->id]->modelOffsetY;
            }
        } else if (record->value == 0x78) {
            gCutsceneSkipFadeDisabled = 1;
        } else if (record->value == 0x79) {
            if (object != NULL) {
                object->unk_84 = 0;
                object->unk_80 = 0;
                object->unk_7C = 0;
            }
        } else if (record->value == 0x7B) {
            if (gLevel == LEVEL_FRONTEND) {
                gCutsceneSkipCameraRestore = 1;
            }
        } else if (record->value == 0x7D) {
            if (actor != NULL) {
                if (record->unk_4 == 0) {
                    actor->drawType = 1;
                }
            }
        } else if (record->value == 0x7E) {
            if (actor != NULL) {
                gCutsceneLipSyncActorIndex = actor - gActors;
            }
        } else if (record->value == 0x7F) {
            gSkyUseHarbourReturnTiles = 1;
        } else if (record->value == 0x80) {
            gLoadScreenWhite = record->unk_4;
        } else if (record->value == 0x81) {
            timer_display_set_enabled(record->unk_4 ^ 1);
            gTimerDisplayTicks = record->unk_6 * 30;
        } else if (record->value == 0x82) {
            gCutsceneChainLiftPercent = record->unk_4;
            if (gCutsceneChainLiftPercent > 100) {
                gCutsceneChainLiftPercent = 100;
            }
        } else if (record->value == 0x83) {
            gCutscenePauseScoreAdjustment = record->unk_6;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
typedef struct Game50D80Effect {
    u8 unk_0[0x28];
    s16 counters[2];
} Game50D80Effect;

typedef struct Game50D80Smoke {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 unk_10;
    u8 unk_12[2];
    f32 unk_14;
    s16 unk_18, unk_1A, unk_1C, unk_1E;
    f32 unk_20, unk_24, unk_28, unk_2C;
    f32 unk_30, unk_34, unk_38, unk_3C;
    f32 unk_40, unk_44, unk_48, unk_4C, unk_50;
    s8 unk_54, unk_55;
    s16 unk_56, unk_58;
    u8 unk_5A[2];
} Game50D80Smoke;

typedef struct CutsceneAttachmentTarget {
    u8 unk_0[0x30];
    void *effect;
} CutsceneAttachmentTarget;

typedef struct CutsceneAttachmentLink {
    u8 unk_0[0x10];
    CutsceneAttachmentTarget *target;
    struct CutsceneAttachmentLink *next;
    u8 unk_18[4];
    s16 kind;
} CutsceneAttachmentLink;

/* Actor view: attachedEffects as the list of effect links */
typedef struct CutsceneAttachmentActor {
    u8 unk_0[0x2F4];
    CutsceneAttachmentLink *links;
} CutsceneAttachmentActor;

void voice_play(s32, s32, s32);
void * memcpy(void *, const void *, u32);
s32 cutscene_find_event(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);
void actor_hide_head(void *);
void cutscene_create_grayscale_filter(s16, u8, void *);
void haybot_ground_effect(void *, s32, s32);
void hay_covered_haybot_ground_effect(Actor *, u8, s32);
void particle_emitter_create_mirrored_z_pair(s32);
void cutscene_emit_negative_z_sprays(u8);
void cutscene_emit_positive_z_spray(u8);
void cutscene_emit_spray_lines(u8);
void cutscene_create_blood_trail(s32, s32, s32, s16, u8, s32);
void actor_fuse_effect_create(u8 *, s16, u8, s32);
void actor_create_paired_mist_sprays(u8 *, s16, s32, s32);
void stomp_emit_dust_ring(Vec3f *);
void cutscene_create_hopping_marker(s16, u8, s32);
void cutscene_hop_marker_to_x(f32);
void caption_create_subtitle(u8, u8 *, s16, u8, s32);
void caption_create_typed(u8, u8 *, s16, u8, s32);
void caption_create_white(u8, u8 *, s16, u8, s32);
void cutscene_create_track_ring(s32, s32, s32, s32, s32, s16, u8, s32);
void cutscene_create_flame_jet(void *, s32, u8);
void cutscene_flash_joint_2(void *, u8, u8, s32);
void shot_tracer_create(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s16, u16, s8, s16, s16, s32, u8, u8,
                        s32, u8, u8, f32, f32, f32, f32, f32, f32);
void shot_tracer_attach(s32, u8, s16, s32, f32, f32, f32, f32, f32, f32, s16, s16, u16, u8);
void ground_fire_sweep_follow_position(void *, void *, s32, s16);
s32 cutscene_create_bubble_spray(void *, s16, s32, s32);
void cutscene_create_bubble_drip(void *, s16, s32, s32);
void actor_joint_5_smoke_create(void *, s16, u8, s32);
void cutscene_create_actor_blood_spray(void *, s16, s32, s32);
void cutscene_create_slow_bullet(f32 *, s16, u8, s32);
void cutscene_create_joint_23_flash(void *, u8, s32);
void cutscene_fire_carried_gun(u8 *, u8, s32);
void cutscene_create_million_display(s16, u8, s32);
void actor_spark_burst_create(void *, s16, s16, u8, s32);
void swinging_lamp_send_track(s32, s32, u8);
void swinging_lamp_send_toggle(void);
void * actor_joint_9_line_emitter_create(void *, s16, s8, s8, f32, s32, u8, s32);
s32 placed_object_line_emitter_create(s32, s16, s8, s8, f32, s32, u8, s32);
void * actor_twin_smoke_create(void *, s16, u8, s32);
void * sprite_effect_create_cutscene_flash(void *, f32, u8, s32);
void * ground_stain_create_growing(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
void blood_trail_create_with_drops(s32, s32, s32, s16, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void cutscene_create_angled_trail(u8, f32, f32, f32, s32, s32, s32, f32, s16, f32, f32, u8);
s32 attached_effect_kind_includes(s16, s16);
void animated_effect_create(void *, u8, s32);
void particle_emitter_create(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);
void particle_emitter_create_at_track_position(u32, s32, s32, u8, s32);
void particle_emitter_create_for_model_58(s32, s32, u8, s32);
void particle_emitter_create_ground_single(s32, s32, u8, s32);
void particle_emitter_create_ground_pair(s32, s32, s32, s32, u8, s32);
void particle_emitter_create_with_sound(s32, s32, s32, s32, u8, s32, u8, s32, s32, u8, s32, s32, s32, s32, s32, u8,
                                        s32);
void placed_object_emit_fragments(s32, s32, s32, s32, u8, s32);
void placed_object_break_for_level(s32, u8, s32);
void cutscene_remove_track_actor(u8 *);
void placed_object_emit_edge_particles(void *, u8, s32);
void cutscene_emit_actor_burst(u8 *, u8);
void swarm_create(u8, s32, u8, s32, s32, s32, s32, s32, s32, s32, s32);
void falling_fragments_create_model_4(void *, f32, f32, s32, u8);
void falling_fragments_create(f32 *, f32, f32, s32, u16, s32, u8);
void fragment_burst_create(f32, f32, f32, u8, s32);
s32 actor_start_liquid_stream(Actor *, s16, u8, s32);
s32 actor_side_dust_create(void *, s16, u8, s32);
void * cutscene_attachment_timer_create(s16, s32, u8, s32, s32, u8, s32);
void cutscene_track_model_create(f32 *, u16, s16, u8, s32);
void cutscene_track_beam_create(f32 *, s32, s16, u8, s32);
void ground_bits_ring_create(Actor *, s16, u8, s32);
void missile_effects_create(Actor *, u8);
void actor_create_blood_from_row(void *, u8, u8, s32);
s32 actor_pair_strand_create(s16, u8, s32);
void radial_sprite_emitter_create(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s32, u8, s32);
void attached_gun_muzzle_flash_create(s32, s32, s16, u8, s32);
void muzzle_flash_small_light_create(Vec3f *, u8, s32);
void sight_flash_zoom_bar(s32);
void cutscene_create_explosion_flash(f32 *, u8, s32);
void * rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
void smoke_vent_create(void *, s16, u8, u8, u8, s32);
void func_151F2BA8(void);
void func_151F2BE8(void);
void func_151F2C4C(void);
void func_151F2D6C(s32, s32);

s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);      /* extern */
void collision_get_actor_ground(CollisionSurfaceHit *, void *);
f32 random_fraction();                                /* extern */
void cutscene_launch_model_with_trail(Vec3f *, Vec3f *, u8, s32);
void *actor_create_mosaic_filter(void *, s16, u8, s32);
void cutscene_create_joint_ring(void *, s32, u8, s32);
void actor_death_model_34_explosion(void *, u8, s32);
void actor_create_side_muzzle_flash(void *, u8, u8, u8, s32);
void cutscene_fire_joint_14(void *, s32, s32);
void *actor_electric_arc_create(void *, s16, s16, s16, s32, f32, f32, s16, s16, s8 *, u8, s32);
void *blood_screen_splat_create(f32 *, f32, f32, f32, u8, u8, s16, s16, s16, s16, u8, s32);
void blood_splat_around_actor(void *, f32, u8, s32);
void actor_burst_into_parts(void *, u8, u8, u8, u8, u8, u8, s32);
void actor_create_head_burst(void *, u8, s32);
s32 attachment_transform_points(void *, void *, s32, const f32 **, f32 **, s32); /* extern */
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, s32, u8, s32);
void actor_create_joint_10_pieces(void *, u8, s32);
void cutscene_emit_model_burst(f32 *, u16, f32, u8, s32);
void explosion_emit_debris(Game50D80Smoke *, u8, u8, s32);
void *bite_blood_create(void *, u8 *, s16, u8, s32);
void spark_burst_create(f32 *, u8, s32);
void *twin_gun_fire(void *, u8, u8, void *, s16, u8, s32);
void actor_death_model_25_burst(void *, u8, s32);
void liquid_trail_emit_upward(f32 *, s32, u8, u8, s32);

typedef struct CutsceneAnimatedTextureParams {
    s32 source;
    s16 frame;
    s16 step;
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s8 fade;
    u8 unk_13[0x1];
    s8 callback;
    u8 unk_15[0x3];
} CutsceneAnimatedTextureParams;

typedef struct Game50D80Packet584 {
    void * unk00;
    void * unk04;
    void * unk08;
    f32 unk0C;
    f32 unk10;
    s16 unk14;
    s8 unk16;
    s8 unk17;
    u8 unk_18;
    s8 unk_19;
} Game50D80Packet584;

/* object read by placed_object_emit_fragments: s16 origin at 0x10, flag written at 0x6E */
typedef struct Game50D80ShardOrigin {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 pad16[0x86];
} Game50D80ShardOrigin;

typedef struct Game50D80Packet644 {
    void *unk00;
    u8 unk04;
    u8 pad05[0x1];
    s16 unk06;
    s8 unk08;
    s8 unk09;
    s8 unk0A;
    u8 pad0B[0x1];
} Game50D80Packet644;

s32 cutscene_handle_playback_event(CutsceneCommandFields *command, s32 track, s32 eventIndex, s32 eventTime,
                                   s32 sceneSlot, Actor *trackActor, void *trackObject, Vec3f *trackPosition,
                                   s32 sceneIndex) {
    if (command->type == 0xB) {
        s32 volume;
        s32 level;
        s32 delta;
        void *handle;

        if (command->mode == 0) {
            if (command->value == 0) {
                volume = 0x10000;
            } else {
                volume = (command->value << 16) / 255;
            }
            voice_play(command->id, volume, 0x40);
        } else if (command->mode == 1) {
            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 1, 2, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->value == 0) {
                level = 0x10000;
            } else {
                level = (command->value << 16) / 255;
            }
            delta = (delta * 0x5604) / 60;
            func_151F2D6C(level, delta);
        } else if (command->mode == 3) {
            func_151F2BA8();
        } else if (command->mode == 4) {
            func_151F2BE8();
        } else if (command->mode == 5) {
            func_151F2C4C();
        }
    } else if (command->type == 0x11) {
        if (command->mode != 0) {
            gCutsceneEventSelections[sceneSlot][track][command->id] = eventIndex;
        } else {
            gCutsceneEventSelections[sceneSlot][track][command->id] = 0xFF;
        }
    } else if (command->type == 5) {
        if (command->id == 0x11) {
            s32 delta;
            void *handle;
            s32 volume;
            s32 index;
            s32 r1;
            s32 g1;
            s32 b1;
            s32 r2;
            s32 g2;
            s32 b2;
            s32 scale;
            s32 fade;
            u8 colours[3][6] = {
                { 255, 255, 255, 0, 255, 255 },
                { 255, 255, 255, 0, 171, 255 },
                { 255, 255, 255, 255, 255, 255 },
            };

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                if (command->value == 0) {
                    volume = 0x1000;
                } else if (command->value > 200) {
                    volume = command->value;
                } else {
                    volume = 200;
                }
                if (command->variant >= 3) {
                    index = 0;
                } else {
                    index = command->variant;
                }
                r1 = colours[index][0];
                g1 = colours[index][1];
                b1 = colours[index][2];
                r2 = colours[index][3];
                g2 = colours[index][4];
                b2 = colours[index][5];
                scale = volume >> 3;
                fade = ((volume * 40) / 4096) & 0xFF;
                particle_emitter_create((s16) ((s32) trackPosition >> 16), (s16) ((s32) trackPosition & 0xFFFF), 0,
                                        0x1B, 0,
                              r1, g1, b1, r2, g2, b2, 0, 1, 6, 0, 0, 0, 0, 0, scale >> 8, scale & 0xFF, 0, 0, 0xA,
                              0, 0, 0, 0, 0, 0, 0, delta, fade, fade, 0xFF, 0xE, 8, 8, 0x25, 0, 0xFF, 8, 0, 0,
                              sceneSlot, 0, 0, sceneIndex, 0);
            }
        } else if (command->id == 0xA) {
            s32 delta;
            void *handle;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                radial_sprite_emitter_create(3, 3, 0, 0, 0, 0x320, 0x4B0, 0x190, 0xC8, 0x66, 0x1C7, 2, delta,
                                             (s32) trackPosition,
                              sceneIndex, 0);
            }
        } else if (command->id == 0xB) {
            s32 delta;
            void *handle;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                radial_sprite_emitter_create(0x2F, 1, 0, 0, 0, 0x7D0, 0x3E8, 0x190, 0xC8, 0x400, 0x400, 6, delta,
                              (s32) trackPosition, sceneIndex, 0);
            }
        } else if (command->id == 0xC) {
            CutsceneAnimatedTextureParams packet;

            packet.source = gEffectTextureSource1;
            packet.frame = 0;
            packet.step = 0x100;
            packet.x = trackPosition->x;
            packet.y = trackPosition->y + command->mode;
            packet.z = trackPosition->z;
            packet.scaleX = 0x5DC;
            packet.scaleY = 0x5DC;
            packet.fade = -0xA;
            packet.callback = 0;
            animated_effect_create(&packet, sceneIndex, 1);
        } else if (command->id == 0x19) {
            s32 delta;
            void *handle;
            s32 count;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                count = command->variant;
                if (count == 0) {
                    count = 0xC;
                }
                swarm_create(count, (s32) trackPosition, 0xFF, trackPosition->x, trackPosition->y,
                             trackPosition->z, 0, delta, sceneIndex, 0, command->value);
            }
        } else if (command->id == 0x1A) {
            switch (command->mode) {
            case 1:
            {
                Vec3f from;
                Vec3f to;

                from.x = gCutscenePaths[sceneSlot][track]->x;
                from.y = gCutscenePaths[sceneSlot][track]->y;
                from.z = gCutscenePaths[sceneSlot][track]->z;
                to.x = gCutsceneTrackStates[sceneSlot][track].x;
                to.y = gCutsceneTrackStates[sceneSlot][track].y + gCutsceneTrackStates[sceneSlot][track].height;
                to.z = gCutsceneTrackStates[sceneSlot][track].z;
                cutscene_launch_model_with_trail(&from, &to, sceneIndex, 1);
            }
                break;
            case 0:
            default:
                shot_tracer_create(0, gCutscenePaths[sceneSlot][track]->x, gCutscenePaths[sceneSlot][track]->y,
                              gCutscenePaths[sceneSlot][track]->z, gCutsceneTrackStates[sceneSlot][track].x,
                              gCutsceneTrackStates[sceneSlot][track].y +
                              gCutsceneTrackStates[sceneSlot][track].height,
                              gCutsceneTrackStates[sceneSlot][track].z, 40.0f, 0.0f, 8.0f, 60.0f, 0x258, 0x23, 0,
                              0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                break;
            }
        } else if (command->id == 0x1C) {
            s32 kind;

            if (trackActor == NULL) {
                return 1;
            }
            switch (command->mode) {
            case 0:
                kind = 3;
                break;
            case 1:
                kind = 2;
                break;
            default:
                return 1;
            }
            shot_tracer_attach((s32) trackActor, trackActor->unique_id, kind, -1, 0.0f, 0.0f, 156.0f, 0.0f, 0.0f,
                          636.0f, 3, 0xA, 0xF0, 0);
        } else if (command->id == 0x1B) {
            s32 delta;
            void *handle;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                switch (command->value) {
                case 0:
                    particle_emitter_create_at_track_position((u32) trackPosition, delta, command->variant,
                        sceneIndex, 0);
                    break;
                case 1:
                    particle_emitter_create_mirrored_z_pair(delta);
                    break;
                case 2:
                {
                    // The ROM keeps unused frame words for heading (sp+0x688) and the velocities (sp+0x68C..0x694);
                    // passing the values directly scores 7115 for heading and 1430 for velocityY.
                    f32 x;
                    f32 y;
                    f32 z;
                    s32 velocityX;
                    s32 velocityY;
                    s32 velocityZ;
                    s32 heading;
                    f32 sine;
                    f32 cosine;
                    u8 angle;

                    x = trackActor->x_position;
                    y = trackActor->y_position;
                    z = trackActor->z_position;
                    heading = trackActor->facingAngle >> 8;
                    angle = heading;
                    sine = math_sin_byte(angle);
                    cosine = math_cos_byte(angle);
                    velocityX = 14.0f * sine;
                    velocityY = 0xB00;
                    velocityZ = 14.0f * cosine;
                    particle_emitter_create_with_sound(x + 20.0f, y + 475.0f, z, delta, velocityX, velocityY,
                        velocityZ, 0xC8, 0x32,
                                  0xA, 6, 7, 0xBE, 0xBE, 0xBE, sceneIndex, 0);
                    velocityX = -23.0f * sine;
                    velocityY = 0x800;
                    velocityZ = -23.0f * cosine;
                    particle_emitter_create_with_sound(x - 24.0f, y + 476.0f, z, delta, velocityX, velocityY,
                        velocityZ, 0xC8, 0x32,
                                  0xA, 6, 7, 0xBE, 0xBE, 0xBE, sceneIndex, 0);
                    break;
                }
                case 3:
                    smoke_vent_create(trackPosition, delta, 1, 1, sceneIndex, 0);
                    break;
                case 4:
                    smoke_vent_create(trackPosition, delta, 0, 0, sceneIndex, 0);
                    break;
                }
            }
        } else if (command->id == 0x1F) {
            if (trackActor == NULL) {
                return 1;
            }
            actor_debris_burst_create(trackActor, sceneIndex, 1);
        } else if (command->id == 0) {
            if (trackActor == NULL) {
                return 1;
            }
            missile_effects_create(trackActor, sceneIndex);
        } else if (command->id == 0x20) {
            expanding_quad_create(-1, trackPosition->x, trackPosition->y, trackPosition->z, 0x14, 0x14, 1,
                                  sceneIndex, 1);
        // RULE-EXCEPTION: empty test, the reference compares id with 6 and returns handled; without it scores 405
        } else if (command->id == 6) { // rom-evidence: 0x15027350 li at,6; 0x15027354 beq v0,at to the common return
        } else if (command->id == 7) {
            haybot_ground_effect(trackActor, 9, -1);
        } else if (command->id == 0x21) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                blood_trail_create_with_drops((s32) &trackPosition->x, (s32) &trackPosition->y,
                                              (s32) &trackPosition->z, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x60) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                actor_create_mosaic_filter(trackActor, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x65) {
            s8 value[4];  // only element 0 is used; the length is a guess
            f32 offset;   // the ROM keeps an unused frame word for it (sp+0x664); without the local it scores 1391
            s32 delta;
            void *handle;

            if (command->mode == 2) {
                switch (command->variant) {
                case 0x11:
                case 0x12:
                case 0x15:
                    value[0] = command->value;
                    timed_effect_send_event(value, 0x51);
                    break;
                case 0x13:
                    offset = ((f32) command->value * 0.01f * 300.0f) - 150.0f;
                    cutscene_hop_marker_to_x(offset);
                    break;
                }
            }
            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 1, 1, 1,
                                            command->variant, sceneSlot) - eventTime;
                switch (command->variant) {
                case 1:
                    actor_joint_9_line_emitter_create(trackActor, delta, -1, 0, 0.00071f, 0, sceneIndex, 1);
                    break;
                case 2:
                    actor_joint_9_line_emitter_create(trackActor, delta, -1, 1, 0.006125f, 0, sceneIndex, 1);
                    break;
                case 3:
                    placed_object_line_emitter_create((s32) trackObject, delta, -1, 0, 0.006125f, 0, sceneIndex, 1);
                    break;
                case 4:
                    placed_object_line_emitter_create((s32) trackObject, delta, -1, 1, 0.006125f, 0, sceneIndex, 1);
                    break;
                case 5:
                    actor_twin_smoke_create(trackActor, delta, sceneIndex, 1);
                    break;
                case 6:
                    light_effect_create_on_cutscene_track(track, delta, sceneIndex, 1);
                    break;
                case 7:
                    swinging_lamp_send_track(track, delta, sceneIndex);
                    break;
                case 8:
                {
                    Vec3f pos;

                    pos.x = gCutsceneTrackStates[sceneSlot][track].x;
                    pos.y = gCutsceneTrackStates[sceneSlot][track].y;
                    pos.z = gCutsceneTrackStates[sceneSlot][track].z;
                    rising_beam_scatter_create(5, 1, NULL, &pos.x, -10000.0f, 100.0f, delta, sceneIndex, 1);
                    break;
                }
                case 9:
                {
                    Game50D80Packet644 packet;

                    packet.unk00 = trackActor;
                    packet.unk04 = trackActor->unique_id;
                    packet.unk06 = delta;
                    packet.unk08 = 1;
                    packet.unk09 = 0;
                    switch (trackActor->id) {
                    default:
                        packet.unk0A = 0;
                        break;
                    case 0x57:
                    case 0x71:
                        packet.unk0A = 1;
                        break;
                    case 0x96:
                        packet.unk0A = 3;
                        break;
                    }
                    body_drip_create(&packet, 0, sceneIndex, 1);
                    break;
                }
                case 10:
                    cutscene_create_slow_bullet(&gCutsceneTrackStates[sceneSlot][track].x, delta, sceneIndex, 1);
                    break;
                case 11:
                {
                    s16 counters[2];
                    Game50D80Effect *object;

                    cutscene_create_grayscale_filter(delta, sceneIndex, (void *) 1);
                    counters[0] = 0;
                    counters[1] = 0;
                    object = timer_callback_object_create(delta, -1, 0x4B, -1, 1, 0, 4, sceneIndex, 1);
                    if (object != NULL) {
                        memcpy(object->counters, counters, 4);
                    }
                    break;
                }
                case 12:
                    actor_joint_5_smoke_create(trackActor, delta, sceneIndex, 1);
                    break;
                case 13:
                {
                    u16 sound;

                    sound = command->value;
                    if (sound >= 0xE9) {
                        sound = 0;
                    }
                    cutscene_track_model_create(&gCutsceneTrackStates[sceneSlot][track].x, sound, delta, sceneIndex,
                        1);
                    break;
                }
                case 15:
                    if (trackActor != NULL && delta > 0) {
                        f32 scale;

                        trackActor->unk2EC = 1;
                        scale = delta * 0.5f;
                        trackActor->unk_2D8[0] = scale;
                        trackActor->unk_2D8[1] = 1.0f / scale;
                        actor_fuse_effect_create((u8 *) trackActor, delta, sceneIndex, 1);
                    }
                    break;
                case 16:
                    if (trackActor != NULL && delta > 0) {
                        cutscene_create_actor_blood_spray(trackActor, delta, (u8) sceneIndex, 1);
                    }
                    break;
                case 17:
                    caption_create_subtitle(command->value, gCutsceneStrings[sceneSlot][command->value], delta,
                                            sceneIndex, 1);
                    break;
                case 18:
                    caption_create_typed(command->value, gCutsceneStrings[sceneSlot][command->value], delta,
                                         sceneIndex, 1);
                    break;
                case 19:
                    cutscene_create_hopping_marker(delta, sceneIndex, 1);
                    break;
                case 20:
                    actor_start_liquid_stream(trackActor, delta, sceneIndex, 1);
                    break;
                case 21:
                    caption_create_white(command->value, gCutsceneStrings[sceneSlot][command->value], delta,
                                         sceneIndex, 1);
                    break;
                case 22:
                {
                    u16 sound;

                    sound = command->value;
                    if (sound >= 0xCF) {
                        sound = 0;
                    }
                    cutscene_track_beam_create(&gCutsceneTrackStates[sceneSlot][track].x, sound, delta, sceneIndex, 1);
                    break;
                }
                case 23:
                    cutscene_create_million_display(delta, sceneIndex, 1);
                    break;
                case 24:
                {
                    Vec3f target;
                    Vec3f probe;
                    CollisionSurfaceHit hit;
                    s32 found;

                    target.x = gCutsceneTrackStates[sceneSlot][track].x;
                    target.y = gCutsceneTrackStates[sceneSlot][track].y + 100.0f;
                    target.z = gCutsceneTrackStates[sceneSlot][track].z;
                    probe.x = target.x;
                    probe.y = target.y + 100.0f;
                    probe.z = target.z;
                    if (collision_find_ground(&probe, 0, target.y - 1000.0f, &hit) != 0) {
                        if (hit.active != 3) {
                            found = 1;
                            target.y = hit.height;
                        } else {
                            found = 0;
                        }
                    } else {
                        found = 0;
                    }
                    if (found) {
                        ground_stain_create_growing((random_fraction() * 0.020000001f) + 0.09f,
                                                    (random_fraction() * 0.00043999997f) + 0.00087999995f,
                                                    (random_u32() % 101) + 0x9B, 0xFF, delta, (s32) hit.points,
                                                    &target, !command->value, 1, sceneIndex, 1);
                    }
                    break;
                }
                case 25:
                {
                    Vec3f from;
                    Vec3i to;

                    from.x = gCutscenePaths[sceneSlot][track]->x;
                    from.y = gCutscenePaths[sceneSlot][track]->y;
                    from.z = gCutscenePaths[sceneSlot][track]->z;
                    to.x = gCutsceneTrackStates[sceneSlot][track].x;
                    to.y = gCutsceneTrackStates[sceneSlot][track].y;
                    to.z = gCutsceneTrackStates[sceneSlot][track].z;
                    ground_fire_sweep_follow_position(&from, &to, (s32) &gCutsceneTrackStates[sceneSlot][track],
                        delta);
                    break;
                }
                case 26:
                {
                    RumbleEffectParams packet;

                    packet.flags = 1;
                    packet.timer = delta;
                    packet.strength = 8;
                    packet.viewMask = 1;
                    packet.updateCallback = -1;
                    rumble_effect_create(&packet, 0, sceneIndex, 1);
                    break;
                }
                }
            }
        } else if (command->id == 0x5B) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                actor_pair_strand_create((command->mode != 0) ? 0x1388 : delta, sceneIndex, 0);
            }
        } else if (command->id == 0x5D) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                actor_side_dust_create(trackActor, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x5E) {
            s32 delta;
            void *handle;

            if (command->variant == 1) {
                bite_blood_create(trackActor, 0, 0x3E8, sceneIndex, 0);
            } else if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                bite_blood_create(trackActor, 0, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x4C) {
            s32 delta;
            void *handle;
            const u8 *list;
            s32 count;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                if (trackActor->id == 0x49 || trackActor->id == 0x58) {
                    list = character_fire_get_variants((u8 *) trackActor, &count);
                    if (list != NULL && command->value < count) {
                        character_fire_create(trackActor, list[command->value], delta, -1, -1, -1, 0, 0, sceneIndex,
                            1);
                    }
                } else {
                    joint_emitter_create_preset(trackActor, command->variant, delta, 0, sceneIndex, 1, "Cutscene 2");
                }
            }
        } else if (command->id == 0x53) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                {
                    // The packet lies below delta and handle, so it is declared in its own block (scores 120 beside them).
                    Game50D80Packet584 packet;

                    packet.unk00 = &trackPosition->x;
                    packet.unk04 = &trackPosition->y;
                    packet.unk08 = &trackPosition->z;
                    packet.unk0C = 2.0f;
                    packet.unk10 = 1.0f;
                    packet.unk14 = delta;
                    packet.unk16 = 1;
                    packet.unk17 = 2;
                    blood_trail_create(&packet, 0, sceneIndex, 0);
                }
            }
        } else if (command->id == 0x50) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                cutscene_create_bubble_spray(trackActor, delta, (u8) sceneIndex, 0);
            }
        } else if (command->id == 0x51) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                cutscene_create_bubble_drip(trackActor, delta, (u8) sceneIndex, 0);
            }
        } else if (command->id == 0x48) {
            f32 offset[2];
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 1,
                                            command->variant, sceneSlot) - eventTime;
                offset[0] = (random_fraction() * 200.0f) + -100.0f;
                offset[1] = (random_fraction() * 300.0f) + -150.0f;
                blood_screen_splat_create(offset, (random_fraction() * 20.0f) + 10.0f,
                                          ((random_fraction() * 65.0f) + 35.0f) * 0.001f,
                                          ((random_fraction() * 160.0f) + 200.0f) * 0.001f,
                                          (random_u32() % 101) + 0x64, 0xFF, (random_u32() % 3) + 4, delta, 4,
                                          0x40, sceneIndex, 1);
            }
        } else if (command->id == 0xF) {
            s32 delta;
            void *handle;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                actor_create_paired_mist_sprays((u8 *) trackActor, delta, (u8) sceneIndex, 1);
            }
        // RULE-EXCEPTION: empty test, the reference compares id with 0x3E and returns handled; without it scores 410
        } else if (command->id == 0x3E) { // rom-evidence: 0x150283DC li at,62; 0x150283E0 beq v0,at to the common return
        // RULE-EXCEPTION: empty test, the reference compares id with 0x3F and returns handled; without it scores 405
        } else if (command->id == 0x3F) { // rom-evidence: 0x150283E4 li at,63; 0x150283E8 beq v0,at to the common return
        } else if (command->id == 0x32) {
            s32 delta;
            void *handle;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                cutscene_create_track_ring((s32) trackPosition, (s32) &gCutsceneTrackStates[sceneSlot][track].yaw,
                              (s32) &gCutsceneTrackStates[sceneSlot][track].unk_18,
                              (s32) &gCutsceneTrackStates[sceneSlot][track].unk_1C,
                              (s32) &gCutsceneTrackStates[sceneSlot][track].unk_20, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x34) {
            s32 delta;
            void *handle;
            u8 mode;
            u8 kind;
            CutsceneAttachmentLink *link;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                if (command->variant <= 0) {
                    mode = command->variant;
                } else {
                    mode = 0;
                }
                // The ROM stores kind only when mode is 0 (0x15028518) and always reads it (0x15028520), so a negative
                // variant reads it uninitialised.
                if (mode == 0) {
                    kind = 0xD;
                }
                for (link = ((CutsceneAttachmentActor *) trackActor)->links; link != NULL; link = link->next) {
                    if (link->kind == kind || attached_effect_kind_includes((*gAttachedEffectKinds[kind])[2], link->kind) != 0) {
                        link->target->effect = cutscene_attachment_timer_create(delta, (s32) link->target, 0,
                                                        (s32) &gCutsceneTrackStates[sceneSlot][track].unk_30,
                                                        (s32) &gCutsceneTrackStates[sceneSlot][track].unk_20,
                                                        sceneIndex, 0);
                    }
                }
            }
        } else if (command->id == 0x23) {
            s32 delta;
            void *handle;

            if (trackActor == NULL) {
                return 1;
            }
            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                particle_emitter_create_ground_pair(trackActor - gActors, delta, delta, 0, sceneIndex, 0);
            }
        } else if (command->id == 0x22) {
            s32 delta;
            void *handle;

            if (trackActor == NULL) {
                return 1;
            }
            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                particle_emitter_create_ground_single(trackActor - gActors, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x52) {
            if (trackActor == NULL) {
                return 1;
            }
            blood_splat_around_actor(trackActor, 90.0f, sceneIndex, 1);
        } else if (command->id == 0x5F) {
            switch (command->mode) {
            case 0:
                if (trackActor != NULL) {
                    Vec3f probe;
                    CollisionSurfaceHit hit;

                    collision_get_actor_ground(&hit, trackActor);
                    probe.x = trackActor->x_position;
                    probe.y = trackActor->y_position + 100.0f;
                    probe.z = trackActor->z_position;
                    if (collision_find_ground(&probe, 0, trackActor->y_position - 300.0f, &hit) != 0) {
                        Vec3f point;

                        point.x = probe.x;
                        point.y = hit.height;
                        point.z = probe.z;
                        stomp_emit_dust_ring(&point);
                    }
                }
                break;
            case 1:
                swinging_lamp_send_toggle();
                break;
            case 2:
                if (trackActor != NULL) {
                    switch (trackActor->id) {
                    case 0x5A:
                    case 0x74:
                    case 0x75:
                    case 0x7A:
                    {
                        ActorAttachment *node;
                        Vec3f pos;

                        node = actor_find_attachment(trackActor, 0x46, 0);
                        if (node != NULL) {
                            const f32 *source;
                            f32 *dest;

                            source = &gAttachedGunMuzzle.x;
                            dest = &pos.x;
                            if (attachment_transform_points(trackActor, node, 0, &source, &dest, 1) != 0) {
                                attached_gun_muzzle_flash_create((s32) trackActor, (s32) &pos, 0x46, sceneIndex, 1);
                                muzzle_flash_small_light_create(&pos, sceneIndex, 1);
                            }
                        }
                        break;
                    }
                    case 0x86:
                        cutscene_fire_joint_14(trackActor, (u8) sceneIndex, 1);
                        break;
                    case 0x4A:
                        cutscene_flash_joint_2(trackActor, command->variant, sceneIndex, 1);
                        break;
                    case 0x97:
                        cutscene_create_joint_23_flash(trackActor, sceneIndex, 1);
                        break;
                    case 0x98:
                        cutscene_fire_carried_gun((u8 *) trackActor, sceneIndex, 1);
                        break;
                    }
                }
                break;
            case 3:
            {
                Vec3f pos;

                pos.x = gCutsceneTrackStates[sceneSlot][track].x;
                pos.y = gCutsceneTrackStates[sceneSlot][track].y;
                pos.z = gCutsceneTrackStates[sceneSlot][track].z;
                life_pickup_create(&pos, gCutsceneTrackStates[sceneSlot][track].yaw, 1, 0, 2, sceneIndex, 1);
                break;
            }
            case 4:
                actor_death_model_25_burst(trackActor, sceneIndex, 1);
                break;
            case 5:
                if (trackActor != NULL) {
                    ActorAttachment *node;

                    node = NULL;
                    if (command->value != 0) {
                        node = actor_find_attachment(trackActor, (command->variant != 0) ? 0xA4 : 0xA5, 0);
                    }
                    twin_gun_fire(trackActor, command->variant, 1, node, (command->variant != 0) ? 0xA4 : 0xA5,
                                  sceneIndex, 1);
                }
                break;
            case 6:
                hay_covered_haybot_ground_effect(trackActor, 9, -1);
                break;
            case 7:
                actor_death_model_34_explosion(trackActor, sceneIndex, 1);
                break;
            case 8:
            {
                Vec3f pos;

                pos.x = trackPosition->x;
                pos.y = trackPosition->y;
                pos.z = trackPosition->z;
                cutscene_create_explosion_flash(&pos.x, sceneIndex, 1);
                break;
            }
            case 9:
                actor_burst_into_parts(trackActor, 1, 1, 1, 1, 0, sceneIndex, 1);
                break;
            case 10:
                if (trackActor->jointMatrices) {
                    const Vec3f *offset;
                    const Vec3f small[3] = { { 73.0f, 14.0f, 0.0f }, { 68.0f, -10.0f, 8.0f }, { 62.0f, 1.0f, -5.0f } };
                    const Vec3f medium[4] = { { -55.0f, -6.0f, -1.0f }, { -47.0f, -1.0f, -10.0f },
                                        { -53.0f, -14.0f, 6.0f }, { -57.0f, 10.0f, 6.0f } };
                    const Vec3f large[6] = { { -1.0f, 123.0f, 10.0f }, { -10.0f, 116.0f, -1.0f }, { -36.0f, 88.0f, 6.0f },
                                       { 4.0f, 112.0f, 6.0f }, { -6.0f, 112.0f, -18.0f }, { -14.0f, 101.0f, 34.0f } };
                    const s32 joints[3] = { 21, 32, 3 };
                    Vec3f pos;

                    switch (command->variant) {
                    case 0:
                        offset = &small[random_u32() % 3];
                        break;
                    case 1:
                        offset = &medium[random_u32() % 4];
                        break;
                    case 2:
                        offset = &large[random_u32() % 6];
                        break;
                    }
                    matrix_transform_offset((f32 *) offset, &pos.x,
                                            (s32)&trackActor->jointMatrices[joints[command->variant]]);
                    spark_burst_create(&pos.x, sceneIndex, 1);
                }
                break;
            case 11:
            {
                u8 i;
                const s32 zones[4] = { 6, 7, 8, 9 };

                for (i = 0; i < 4; i++) {
                    tripwire_beam_send_command(1, &gZones[zones[i]]);
                }
                break;
            }
            case 12:
                actor_spark_burst_create(trackActor, random_u32() & 0xFF, (random_u32() & 0x7F) - 0x40, sceneIndex, 1);
                break;
            case 13:
                sight_flash_zoom_bar((s32) gCameras);
                break;
            case 14:
            {
                Vec3f pos;
                u16 sound;
                f32 scale;

                pos.x = trackPosition->x;
                pos.y = trackPosition->y;
                pos.z = trackPosition->z;
                sound = command->variant;
                if (sound >= 0xE9) {
                    sound = 0;
                }
                if (command->value != 0) {
                    scale = command->value * 0.01f;
                } else {
                    scale = 1.0f;
                }
                cutscene_emit_model_burst(&pos.x, sound, scale, sceneIndex, 1);
                break;
            }
            case 15:
            {
                u8 colour[4];
                f32 size;
                f32 base;

                colour[0] = 0xAE;
                colour[1] = 0xD2;
                colour[2] = 0xFF;
                colour[3] = (random_u32() % 61) + 0x96;
                base = (random_fraction() * 20.0f) + 25.0f;
                size = base;
                if (command->variant != 0) {
                    size = base * 0.35f;
                }
                actor_electric_arc_create(trackActor, random_u32() & 0xFF, (random_u32() % 129) - 0x3F,
                                          (random_u32() % 21) + 0xA, 4, 40.0f, size, 0, 2, (s8 *) colour,
                                          sceneIndex, 1);
                break;
            }
            case 16:
                actor_create_side_muzzle_flash(trackActor, command->variant, command->value, sceneIndex, 1);
                break;
            case 17:
            {
                RumbleEffectParams packet;

                packet.flags = 1;
                packet.timer = 0x32;
                packet.strength = 8;
                packet.viewMask = 1;
                packet.updateCallback = -1;
                rumble_effect_create(&packet, 0, sceneIndex, 1);
                break;
            }
            case 18:
                if (trackActor->jointMatrices) {
                    Vec3f pos;
                    const Vec3f offsets[2] = { { -65.0f, 172.0f, 9.0f }, { 15.0f, 63.0f, 9.0f } };

                    matrix_transform_offset((f32 *) &offsets[command->variant], &pos.x,
                                            (s32) trackActor->jointMatrices);
                    sprite_effect_create_cutscene_flash(&pos, 0.646f, sceneIndex, 0);
                }
                break;
            case 19:
                if (trackActor->jointMatrices) {
                    Vec3f pos;
                    const Vec3f points[8] = { { 0.0f, -14.0f, 18.0f }, { 0.0f, -14.0f, 18.0f }, { 0.0f, -14.0f, 18.0f },
                                        { 0.0f, -14.0f, 18.0f }, { -5.0f, 25.0f, -7.0f }, { -11.0f, 28.0f, -5.0f },
                                        { -4.0f, 30.0f, -4.0f }, { 3.0f, 30.0f, -8.0f } };
                    const u8 bones[8] = { 7, 8, 9, 10, 13, 14, 15, 16 };
                    const Vec3f *point;  // the ROM keeps an unused frame word for it (sp+0x334); without it scores 619

                    point = &points[command->variant];
                    matrix_transform_offset((f32 *) point, &pos.x,
                                            (s32)&trackActor->jointMatrices[bones[command->variant]]);
                    sprite_effect_create_cutscene_flash(&pos, 6.9900002f, sceneIndex, 0);
                }
                break;
            case 20:
            {
                Game50D80ShardOrigin origin;

                origin.x = gCutsceneTrackStates[sceneSlot][track].x;
                origin.y = gCutsceneTrackStates[sceneSlot][track].y + 50.0f;
                origin.z = gCutsceneTrackStates[sceneSlot][track].z;
                placed_object_emit_fragments((s32) &origin, 1, 1, 2, sceneIndex, 0);
                break;
            }
            case 21:
                if (trackActor != NULL) {
                    actor_hide_head(trackActor);
                    actor_create_head_burst(trackActor, sceneIndex, 0);
                }
                break;
            case 22:
                if (trackActor != NULL) {
                    actor_create_joint_10_pieces(trackActor, sceneIndex, 0);
                }
                break;
            }
        } else if (command->id == 0x40) {
            ground_bits_ring_create(trackActor, 0x28, sceneIndex, 1);
        } else if (command->id == 0x4D) {
            Game50D80Smoke smoke;

            smoke.count = (random_u32() % 5) + 5;
            smoke.position.x = trackPosition->x;
            smoke.position.y = trackPosition->y;
            smoke.position.z = trackPosition->z;
            smoke.unk_10 = 0x5A;
            smoke.unk_14 = 4.7000003f;
            smoke.unk_18 = -7;
            smoke.unk_1A = 0x2D;
            smoke.unk_1C = -0x34;
            smoke.unk_1E = 0x20;
            smoke.unk_20 = 24.800001f;
            smoke.unk_24 = 15.5f;
            smoke.unk_54 = 0;
            smoke.unk_55 = 0;
            smoke.unk_56 = 0x32;
            smoke.unk_58 = 0x19;
            smoke.unk_3C = 0.26700002f;
            smoke.unk_40 = 0.24300002f;
            smoke.unk_44 = -2.0410001f;
            smoke.unk_30 = 0.0f;
            smoke.unk_34 = 0.0f;
            smoke.unk_38 = 0.0f;
            smoke.unk_48 = 0;
            smoke.unk_4C = -3.0f;
            smoke.unk_50 = 6.0f;
            explosion_emit_debris(&smoke, 1, sceneIndex, 1);
        } else if (command->id == 0x4E) {
            Game50D80Smoke smoke;

            smoke.count = (random_u32() % 6) + 6;
            smoke.position.x = trackPosition->x;
            smoke.position.y = trackPosition->y;
            smoke.position.z = trackPosition->z;
            smoke.unk_10 = 0x5A;
            smoke.unk_14 = 151.5f;
            smoke.unk_18 = 0;
            smoke.unk_1A = 0xFF;
            smoke.unk_1C = -0x40;
            smoke.unk_1E = 0x28;
            smoke.unk_20 = 15.1f;
            smoke.unk_24 = 25.2f;
            smoke.unk_54 = 0;
            smoke.unk_55 = 0;
            smoke.unk_56 = 0x32;
            smoke.unk_58 = 0x19;
            smoke.unk_3C = 0.388f;
            smoke.unk_40 = 0.24300002f;
            smoke.unk_44 = -1.0200001f;
            smoke.unk_30 = 0.0f;
            smoke.unk_34 = 0.0f;
            smoke.unk_38 = 0.0f;
            smoke.unk_48 = 0;
            smoke.unk_4C = -4.0f;
            smoke.unk_50 = 8.0f;
            explosion_emit_debris(&smoke, 1, sceneIndex, 1);
        } else if (command->id == 0x4F) {
            LiquidTrailEmission config;
            LiquidTrailAngles angles;

            config.position.x = trackPosition->x;
            config.position.y = trackPosition->y;
            config.position.z = trackPosition->z;
            config.widthBase = 2.9f;
            config.widthRange = 17.0f;
            config.gravityBase = 2.5f;
            config.gravityRange = 0.577f;
            config.speedBase = 25.0f;
            config.speedRange = 20.2f;
            config.countBase = 0xF;
            config.countRange = 0xA;
            angles.yawBase = -0x14;
            angles.yawRange = 0x31;
            angles.pitchBase = -0x34;
            angles.pitchRange = 0x2B;
            config.capacityBase = 3;
            config.capacityRange = 4;
            config.lifeBase = 0x28;
            config.lifeRange = 0x1E;
            config.alphaBase = 0x64;
            config.alphaRange = 0x64;
            config.kind = 0;
            config.chance = 0.5f;
            config.fadeOutStart = 0x10;
            config.fadeOutRate = 0xF;
            config.groundMaterial = 0;
            liquid_trail_emit(&angles, &config, 0, sceneIndex, 1);
        } else if (command->id == 0x24) {
            Vec3f pos;
            s32 count;
            u8 kind;

            pos.x = trackPosition->x;
            pos.y = trackPosition->y;
            pos.z = trackPosition->z;
            if (command->mode != 0) {
                count = command->mode;
            } else {
                count = 0xA;
            }
            kind = command->variant;
            if (kind >= 0xD) {
                kind = 0;
            }
            liquid_trail_emit_upward(&pos.x, count, kind, sceneIndex, 0);
        } else if (command->id == 0x10) {
            u8 kind;

            kind = command->mode;
            if (kind >= 0x1B) {
                kind = 0;
            }
            actor_create_blood_from_row(trackActor, kind, sceneIndex, 0);
        } else if (command->id == 0x47) {
            actor_start_liquid_stream(trackActor, 0x32, sceneIndex, 0);
        } else if (command->id == 0x2E) {
            cutscene_emit_negative_z_sprays(sceneIndex);
            cutscene_emit_positive_z_spray(sceneIndex);
            cutscene_emit_spray_lines(sceneIndex);
        } else if (command->id == 0x31) {
            cutscene_create_joint_ring(trackActor, 0, sceneIndex, 0);
        } else if (command->id == 0x33) {
            s32 speed;
            s32 yaw;
            s32 pitch;
            f32 height;
            f32 width;
            f32 depth;
            u8 count;
            s16 range;

            if (command->mode >= 0x10) {
                count = 0xF;
            } else {
                count = command->mode;
            }
            speed = gCutsceneTrackStates[sceneSlot][track].unk_20 * 0.05f;
            yaw = (gCutsceneTrackStates[sceneSlot][track].yaw + 180.0f) * 0.7111111f;
            pitch = gCutsceneTrackStates[sceneSlot][track].unk_C * 0.7111111f;
            height = (gCutsceneTrackStates[sceneSlot][track].height * 0.1f) + 0.5f;
            width = (gCutsceneTrackStates[sceneSlot][track].unk_18 * 0.1f) + 1.0f;
            depth = gCutsceneTrackStates[sceneSlot][track].unk_1C * 0.1f;
            if (command->variant != 0) {
                range = command->variant;
            } else {
                range = 0x64;
            }
            cutscene_create_angled_trail(count, trackPosition->x, trackPosition->y, trackPosition->z, speed, yaw,
                                         pitch, height,
                          range, width, depth, sceneIndex);
        } else if (command->id == 0x35) {
            s32 kind;

            if (command->mode >= 2) {
                kind = 1;
            } else {
                kind = command->mode;
            }
            cutscene_create_flame_jet(trackActor, kind, sceneIndex);
        } else if (command->id == 0x26) {
            s32 delta;
            void *handle;

            if (trackActor == NULL) {
                return 1;
            }
            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            if (command->mode == 0) {
                trackActor->tileMotion = 1;
                trackActor->unk282 = delta;
            }
        } else if (command->id == 0x27) {
            f32 scale;
            f32 spreadRadius;
            s32 count;

            count = 1;
            scale = 1.0f;
            spreadRadius = 30.0f;
            if (command->mode != 0) {
                count = command->mode;
            }
            if (command->variant != 0) {
                scale = command->variant * 0.1f;
            }
            if (command->value >= 0) {
                spreadRadius = command->value;
            }
            falling_fragments_create_model_4(trackPosition, spreadRadius, scale, count, sceneIndex);
        } else if (command->id == 2) {
            f32 scale;
            f32 spreadRadius;
            s32 count;

            count = 1;
            scale = 1.0f;
            spreadRadius = 30.0f;
            if (command->mode != 0) {
                count = command->mode;
            }
            if (command->variant != 0) {
                scale = command->variant * 0.1f;
            }
            if (command->value >= 0) {
                spreadRadius = command->value;
            }
            falling_fragments_create(&trackPosition->x, spreadRadius, scale, count, 0x1E, 0x64, sceneIndex);
        } else if (command->id == 0x28) {
            if (trackObject != NULL) {
                placed_object_emit_edge_particles(trackObject, sceneIndex, 0);
            } else if (trackActor != NULL) {
                cutscene_emit_actor_burst((u8 *) trackActor, sceneIndex);
            }
        } else if (command->id == 0x29) {
            if (trackObject != NULL) {
                placed_object_break_for_level((s32) trackObject, sceneIndex, 0);
            } else if (trackActor != NULL) {
                cutscene_remove_track_actor((u8 *) trackActor);
            }
        // RULE-EXCEPTION: empty test, the reference compares id with 0x2A and returns handled; without it scores 405
        } else if (command->id == 0x2A) { // rom-evidence: 0x15029994 li at,42; 0x15029998 beq v0,at to the common return
        } else if (command->id == 0x2B) {
            fragment_burst_create(trackPosition->x, trackPosition->y, trackPosition->z, sceneIndex, 0);
        } else if (command->id == 0x2C) {
            s32 delta;
            void *handle;

            delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0, 0,
                                        sceneSlot) - eventTime;
            // RULE-EXCEPTION: empty test, the reference tests mode after the call and guards nothing; without it and the packet
            // scores 14620. rom-evidence: 0x15029A08 lb t9,4(s0); 0x15029A0C bnel t9,zero to the common return
            // RULE-EXCEPTION: unused local (ruling of 2026-12-25): the ROM
            // leaves 0x1C bytes at sp+0x11C untouched, the size of the packet blood_trail_create copies and id 0x53 fills, but
            // does not show their type: an f32[7] also scores 0; without it the frame is 0x738 and scores 13875.
            if (command->mode == 0) {
                Game50D80Packet584 packet;
            }
        } else if (command->id == 0x2F) {
            s32 delta;
            void *handle;

            if (trackActor == NULL) {
                return 1;
            }
            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                particle_emitter_create_for_model_58(trackActor - gActors, delta, sceneIndex, 0);
            }
        } else if (command->id == 0x39) {
            s32 delta;
            void *handle;

            if (command->mode == 0) {
                delta = cutscene_find_event((u32) command, command->type, track, &handle, 1, command->id, 0, 0, 0,
                                            0, sceneSlot) - eventTime;
                cutscene_create_blood_trail((s32) &trackPosition->x, (s32) &trackPosition->y,
                                            (s32) &trackPosition->z, delta,
                              sceneIndex, 0);
            }
        } else if (command->id == 0x3A) {
            Vec3f pos;
            s32 count;

            pos.x = trackPosition->x;
            pos.y = trackPosition->y;
            pos.z = trackPosition->z;
            count = (command->mode != 0) ? command->mode : 0xA;
            liquid_trail_emit_upward(&pos.x, count, 6, sceneIndex, 0);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
void *memory_alloc(s32, s32, s32, s32);
s32 music_omit_on_skip(s32);
void music_change(s32, s32, s32);
s32 music_set_channels_percent(s32, s32, s32);
void music_set_volume(s32, s32, s32);
s32 music_set_channel_volume(s32, s32, s32, s32);
s32 music_jump_to_marker(s32, s32, s32, s32);
void music_stop(s32, s32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);
void actor_remove(u8 *, s32);
void cutscene_create_throne_image(s32, s32, s32, s32);
void rain_set_mode(s32);
void motion_trail_set(s32, s32);
void motion_trail_start_for_object(s32, s32, s32);
void motion_trail_start(u8 *, s32, s32);
void motion_trail_remove_actor(s32);
void action_marker_show(s32, s32, f32);
void action_marker_on_cutscene_skip(void);
s32 cutscene_update_sound_fade(CutsceneSoundSource *, s32, u32 *, s32, s32, s32, s16 *);
s32 cutscene_handle_skip_aware_event(CutsceneEventRecord *event, s32 track, s32 eventIndex, s32 eventTime,
                                     s32 owner, Actor *actor, void *trackObject, f32 *trackPosition,
                                     s32 sceneIndex, s32 skipping) {
    s32 vol;
    s32 len;
    CutsceneSoundFade *snd;
    s32 t;
    CutsceneEventRecord *ptr;
    s32 cents;
    s32 fadeOut;
    s32 fadeIn;
    s32 flags;
    s32 frame;
    s32 delay;
    CutsceneEventRecord *rec8;
    f32 rate;
    f32 speed;
    f32 time;
    CutsceneEventRecord *rec2;
    s32 flag;
    s32 id;
    CutsceneEventRecord *rec5;
    s32 time5;

    if (event->kind == 6 || event->kind == 10) {
        ptr = NULL;
        flags = 0;
        if (event->unk_4 == 0 || event->kind == 6) {
            if (event->unk_6 == 0) {
                vol = 0xFF;
            } else {
                vol = event->unk_6 & 0xFF;
                vol = (vol < 0) ? 0 : ((vol > 0xFF) ? 0xFF : vol);
            }
            len = cutscene_find_event((u32)event, event->kind, track, (void **)&ptr, 1, event->value, 1, 1, 0, 0,
                                      owner) - eventTime;
            if (event->kind == 6) {
                len = 0xFFFF;
            } else if (ptr == NULL) {
                len = 0xFFFF;
            }
            if (skipping != 0 && (event->kind != 10 || ptr != NULL)) {
                return 1;
            }
            cents = event->unk_5 * 50;
            fadeOut = 0;
            fadeIn = 0;
            if (event->kind == 10) {
                t = cutscene_find_event((u32)event, event->kind, track, (void **)&ptr, 1, event->value, 1, 2, 0, 0,
                                        owner);
                if (ptr != NULL) {
                    t -= eventTime;
                    if (t < len) {
                        fadeIn = t;
                    }
                }
                t = cutscene_find_event((u32)event, event->kind, track, (void **)&ptr, 1, event->value, 1, 3, 0, 0,
                                        owner);
                if (ptr != NULL) {
                    t -= eventTime;
                    if (t < len) {
                        fadeOut = len - t;
                    }
                }
            } else if (event->unk_4 == 2) {
                flags = 0x800;
            } else {
                flags = 0x400;
            }
            snd = memory_alloc(0x10, 1, 0, 0);
            if (snd != NULL) {
                snd->event = gCutsceneIndex[owner];
                snd->owner = owner;
                snd->index = track;
                snd->remaining = len;
                snd->total = len;
                snd->fadeIn = fadeIn;
                snd->fadeOut = fadeOut;
                snd->level = (vol * 0x7FFF) >> 8;
                snd->enabled = event->kind == 10;
                sound_start_dynamic(event->value, trackPosition[0], trackPosition[1], trackPosition[2], snd->level,
                                    0x7D00, 0x7918, cutscene_update_sound_fade, (s32)snd, 0, flags, cents);
            }
        }
    } else if (event->kind == 8) {
        if (event->unk_4 == 0) {
            if (skipping != 0 && music_omit_on_skip(event->value) != 0) {
                return 1;
            }
            music_change(event->value, 0, 0);
            // RULE-EXCEPTION: empty test, the reference loads and tests the field with nothing guarded; without it scores 1985
            // rom-evidence: 0x15029F80 lh t8,6(s0); 0x15029F84 beqzl t8 to the common return
            if (event->unk_6 != 0) {
            }
        } else if (event->unk_4 == 1) {
            music_set_channels_percent(event->value, event->unk_6 * 100, 1 << (event->unk_5 + 31));
        } else if (event->unk_4 == 2) {
            music_set_volume(event->value, event->unk_6 * 328, 1);
        // RULE-EXCEPTION: empty test, the reference compares the field with 3 and guards nothing; without it scores 415
        } else if (event->unk_4 == 3) { // rom-evidence: 0x1502A008 li at,3; 0x1502A00C beq v0,at to the common return
        } else if (event->unk_4 == 4) {
            delay = cutscene_find_event((u32)event, event->kind, track, (void **)&rec8, 1, event->value, 1, 5, 1,
                                        event->unk_5, owner) - eventTime;
            if (skipping != 0) {
                music_set_channels_percent(event->value, event->unk_6, 1 << (event->unk_5 + 31));
            } else {
                music_set_channel_volume(event->value, event->unk_6, 1 << (event->unk_5 + 31), delay);
            }
        } else if (event->unk_4 == 6) {
            delay = cutscene_find_event((u32)event, event->kind, track, (void **)&rec8, 1, event->value, 1, 7, 0,
                                        0, owner) - eventTime;
            if (delay < 2) {
                delay = 1;
            }
            music_set_volume(event->value, event->unk_6 * 328, delay);
        } else if (event->unk_4 == 8) {
            music_jump_to_marker(event->value, event->unk_6 + 1, 0, -1);
        } else if (event->unk_4 == 9) {
            music_stop(event->value, 0);
        }
    } else if (event->kind == 2) {
        if (actor == NULL) {
            return 1;
        }
        {
            time = cutscene_find_event((u32)event, event->kind, track, (void **)&rec2, 0, 0, 0, 0, 0, 0,
                                       owner) - eventTime;
            if (event->unk_4 == 0) {
                if (actor->animation == NULL) {
                    return 1;
                }
                speed = 5.0f;
                id = event->value;
                if (event->unk_6 > 0) {
                    speed = event->unk_6 - 1;
                }
                if (eventTime == gCutsceneStartTime) {
                    speed = 0.0f;
                }
                if (skipping != 0) {
                    speed = 0.0f;
                }
                if (rec2 != NULL) {
                    flag = !rec2->unk_4;
                    if (rec2->unk_4 == 1 && rec2->unk_5 == 1) {
                        flag = 1;
                    }
                } else {
                    flag = 1;
                }
                if (id != actor->animationId.uh) {
                    actor_play_animation(actor, id, 1.0f, speed, 0.0f, 0.0f, flag);
                }
                if (time > 0.0f) {
                    rate = 2.0f * (actor->animation->duration / time);
                } else {
                    rate = 0.0f;
                }
                if (event->unk_5 != 0) {
                    rate = 0.0f;
                }
                actor_play_animation(actor, id, rate, speed, 0.0f, 0.0f, flag);
            }
        }
    } else if (event->kind == 5) {
        if (event->value == 1) {
            if (event->unk_4 == 0) {
                time5 = cutscene_find_event((u32)event, event->kind, track, (void **)&rec5, 1, event->value, 0, 0,
                                            0, 0, owner) - eventTime;
                if (skipping != 0) {
                    time5 = 0;
                }
                fade_start(gCutsceneFadeColors[event->unk_5 * 3 + 0], gCutsceneFadeColors[event->unk_5 * 3 + 1],
                           gCutsceneFadeColors[event->unk_5 * 3 + 2], time5, !event->unk_6, 0);
                gCutsceneLastFadeMode = !event->unk_6;
            } else if (skipping != 0) {
                CutsceneEventRecord *last;
                s32 lastTime;

                cutscene_find_surrounding_events((void **)&last, (void **)&rec5, NULL, &lastTime, track,
                                                event->kind, 1, event->value, 1, 0, gCutsceneTime[owner], owner);
                if (last != NULL) {
                    fade_start(gCutsceneFadeColors[last->unk_5 * 3 + 0], gCutsceneFadeColors[last->unk_5 * 3 + 1],
                               gCutsceneFadeColors[last->unk_5 * 3 + 2], 0, !last->unk_6, 0);
                    gCutsceneLastFadeMode = !last->unk_6;
                }
            }
        } else if (event->value == 4) {
            if (actor != NULL) {
                if (skipping == 0) {
                    s32 anim;

                    anim = (actor->id == 0x4B) ? 2 : -1;
                    if (anim != -1) {
                        if (event->unk_4 == 0) {
                            frame = -1;
                        } else {
                            frame = event->unk_4 - 1;
                        }
                        actor_detach_parts(actor, anim, frame);
                    }
                } else {
                    actor_remove((u8 *)actor, 1);
                }
            }
        } else if (event->value == 0x5C) {
            if (event->unk_4 == 0 && skipping == 0) {
                CutsceneEventRecord *rec5C;
                s32 start;
                s32 end;
                s32 total;

                total = cutscene_find_event((u32)event, event->kind, track, (void **)&rec5C, 1, event->value, 1, 1,
                                            1, event->unk_5, owner);
                start = cutscene_find_event((u32)event, event->kind, track, (void **)&rec5C, 1, event->value, 1, 2,
                                            1, event->unk_5, owner) - eventTime;
                if (rec5C == NULL) {
                    start = 0;
                }
                end = total - cutscene_find_event((u32)event, event->kind, track, (void **)&rec5C, 1, event->value,
                    1, 3, 1, event->unk_5, owner);
                if (rec5C == NULL) {
                    end = 0;
                }
                cutscene_create_throne_image(start, total - eventTime - end - start, end, event->unk_5);
            }
        } else if (event->value == 0x56) {
            if (event->unk_4 == 0) {
                if (skipping == 0) {
                    rain_set_mode(3);
                }
            } else if (skipping != 0) {
                rain_set_mode(2);
            } else if (event->unk_5 == 0) {
                rain_set_mode(0);
            } else {
                rain_set_mode(1);
            }
        } else if (event->value == 0x76) {
            s32 mode;

            if (event->unk_4 == 1) {
                mode = 0;
            } else if (event->unk_5 == 1) {
                mode = 2;
            } else {
                mode = 1;
            }
            motion_trail_set(event->unk_6, mode);
        } else if (event->value == 0x2D) {
            s32 time2D;
            CutsceneEventRecord *rec2D;

            time2D = cutscene_find_event((u32)event, event->kind, track, (void **)&rec2D, 1, event->value, 0, 0, 0,
                                         0, owner) - eventTime;
            if (trackObject != NULL) {
                if (event->unk_4 == 0) {
                    motion_trail_start_for_object((s32)trackObject, time2D, event->unk_5);
                // RULE-EXCEPTION: empty test, the reference tests skipping and guards nothing; without it scores 1330
                } else if (skipping != 0) { // rom-evidence: 0x1502A788 lw t6,0xF4(sp); 0x1502A7A4 beql t6,zero to the common return
                }
            } else if (actor != NULL) {
                if (event->unk_4 == 0) {
                    motion_trail_start((u8 *)actor, time2D, event->unk_5);
                } else if (skipping != 0) {
                    motion_trail_remove_actor((s32)actor);
                }
            }
        } else if (event->value == 0x57) {
            if (event->unk_4 == 0) {
                s32 time57;
                CutsceneEventRecord *rec57;

                time57 = cutscene_find_event((u32)event, event->kind, track, (void **)&rec57, 1, event->value, 0,
                                             0, 0, 0, owner) - eventTime;
                action_marker_show(0, time57, 0.0f);
            } else if (skipping != 0) {
                gDebugActorIndex = 0;
                action_marker_on_cutscene_skip();
            }
        }
    } else {
        return 0;
    }
    return 1;
}



void *actor_find_by_id(u8);
s32 cutscene_handle_playback_event(CutsceneCommandFields *, s32, s32, s32, s32, Actor *, void *, Vec3f *, s32);
s32 cutscene_handle_skip_aware_event(CutsceneEventRecord *, s32, s32, s32, s32, Actor *, void *, f32 *, s32, s32);

void cutscene_dispatch_event(void *event, s32 track, s32 eventIndex, s32 eventTime, s32 owner) {
    Actor *actor;
    void *object;
    void *trackPosition;
    GameTrackChannel *entry;
    s32 sceneIndex;

    actor = 0;
    object = 0;
    sceneIndex = gCutsceneIndex[owner];
    entry = &gCutsceneTrackChannels[owner][track];
    trackPosition = 0;
    if (entry->kind == 2) {
        actor = actor_find_by_id(entry->index);
        if (actor == 0) {
            return;
        }
        trackPosition = &actor->x_position;
    } else if (entry->kind == 3) {
        object = placed_object_find_by_id(entry->index);
        if (object == 0) {
            return;
        }
    }
    if (trackPosition == 0) {
        trackPosition = &gCutsceneTrackStates[owner][track];
    }
    if (gCutsceneSkipState != 2) {
        if (cutscene_handle_control_event(event, track, eventIndex, eventTime, owner, actor, object, trackPosition,
            sceneIndex) != 0) {
            return;
        }
        if (cutscene_handle_playback_event(event, track, eventIndex, eventTime, owner, actor, object,
            trackPosition, sceneIndex) != 0) {
            return;
        }
        if (cutscene_handle_skip_aware_event(event, track, eventIndex, eventTime, owner, actor, object,
            trackPosition, sceneIndex, 0) != 0) {
            return;
        }
    } else {
        if (cutscene_handle_control_event(event, track, eventIndex, eventTime, owner, actor, object, trackPosition,
            sceneIndex) != 0) {
            return;
        }
        cutscene_handle_skip_aware_event(event, track, eventIndex, eventTime, owner, actor, object, trackPosition,
                                        sceneIndex, 1);
    }
}

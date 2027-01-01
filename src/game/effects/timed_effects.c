#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/timed_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct TimedEffectInit {
    u8 unk_0[0xD];
    u8 flags;
    s16 timer;
    s8 expiredCallback;
    s8 tickCallback;
    s8 drawCallback;
    u8 callbackSet;
    u8 buffers[0x10];
} TimedEffectInit;

void bzero(void *, s32);

/*
 * Descriptive role: timer_callback_object_create.
 * Allocates 0x28 base bytes plus extraBytes, selects kind 0x23/0x5F from
 * flag bit 1, initializes the signed timer and callback selectors, and
 * clears only bytes +0x14..+0x23. Both kinds share the timer/draw dispatch.
 * effect_create stores eventKey at +0x0C and group in the effect link.
 */
void *timer_callback_object_create(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, s8 drawCallbackIndex,
                     u8 flags, u8 callbackSetIndex, s32 extraBytes, u8 eventKey, s32 group) {
    TimedEffectInit *object;
    u8 objectKind;
    s32 size;

    size = extraBytes + 0x28;
    objectKind = (flags & 2) ? 0x5F : 0x23;
    object = effect_create(objectKind, group, size, 1, eventKey, 1);
    if (object == 0) {
        return 0;
    }
    object->timer = initialTimer;
    object->expiredCallback = expiryCallbackIndex;
    object->tickCallback = tickCallbackIndex;
    object->drawCallback = drawCallbackIndex;
    object->flags = flags;
    object->callbackSet = callbackSetIndex;
    bzero(object->buffers, 0x10);
    return object;
}

/*
 * Descriptive role: timer_callback_object_create_without_draw_callback.
 * Uses draw-callback selector -1 and returns the constructed object, which
 * callers keep. The event key and group follow the extra size.
 */
void *timer_callback_object_create_without_draw_callback(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex,
                    u8 flags, u8 callbackSetIndex, s32 extraBytes, u8 eventKey, s32 group) {
    return timer_callback_object_create(initialTimer, expiryCallbackIndex, tickCallbackIndex, -1,
                                        flags, callbackSetIndex, extraBytes, eventKey, group);
}
typedef struct TimedEffectClock {
    u8 unk_0[0xD];
    u8 flags;
    s16 timer;
    s8 expiredCallback;
    s8 tickCallback;
} TimedEffectClock;


/*
 * Descriptive role: timer_callback_object_update.
 * Optionally decrements the signed timer by gFrameTicks, then invokes the
 * selected tick callback. If negative, the timer permits the expiry callback.
 * Removal requires a negative timer even after any expiry callback and reload.
 */
void timer_callback_object_update(TimedEffectClock *object) {
    s16 timerValue;
    s8 tickCallbackIndex;
    s8 expiryCallbackIndex;

    if (object->flags & 1) {
        object->timer = object->timer - gFrameTicks;
    }
    tickCallbackIndex = object->tickCallback;
    if (tickCallbackIndex != -1) {
        gTimedEffectTickCallbacks[tickCallbackIndex](object);
    }
    timerValue = object->timer;
    if (timerValue < 0) {
        expiryCallbackIndex = object->expiredCallback;
        if (expiryCallbackIndex != -1) {
            gTimedEffectExpiredCallbacks[expiryCallbackIndex](object);
            timerValue = object->timer;
        }
    }
    if (timerValue < 0) {
        effect_destroy(object);
    }
}
void timed_effect_release_slots(u8 *effect) {
    effect_release_slots(effect + 0x14, effect);
}

void timed_effect_free_later(void *effect) {
    timed_effect_release_slots(effect);
    effect_free_later(effect);
}
void timed_effect_free(void *effect) {
    timed_effect_release_slots(effect);
    effect_free(effect);
}
typedef struct TimedEffectFreeState {
    u8 unk_0[0x13];
    u8 callbackSet;
} TimedEffectFreeState;

void timed_effect_call_free_later(TimedEffectFreeState *effect) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSet;
    if (callbackIndex < 0) {
        callbackIndex = 0;
    } else if (callbackIndex >= 0x4A) {
        callbackIndex = 0;
    }
    gTimedEffectFreeLaterCallbacks[callbackIndex]();
}

void timed_effect_call_free(TimedEffectFreeState *effect) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSet;
    if (callbackIndex < 0) {
        callbackIndex = 0;
    } else if (callbackIndex >= 0x4A) {
        callbackIndex = 0;
    }
    gTimedEffectFreeCallbacks[callbackIndex]();
}

void timed_effect_call_event(TimedEffect *effect, void *payload, u8 eventId) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSet;
    if ((callbackIndex < 0) || (callbackIndex >= 0x4A)) {
        callbackIndex = 0;
    }
    if (gTimedEffectEventCallbacks[callbackIndex] != 0) {
        gTimedEffectEventCallbacks[callbackIndex](effect, payload, eventId);
    }
}
typedef struct TimedEffectDrawState {
    u8 unk_0[0x12];
    s8 drawCallback;
} TimedEffectDrawState;


s32 timed_effect_call_draw(s32 displayList, TimedEffectDrawState *effect, s16 view) {
    s8 drawCallbackIndex;

    drawCallbackIndex = effect->drawCallback;
    if (drawCallbackIndex != -1) {
        displayList = gTimedEffectDrawCallbacks[drawCallbackIndex](displayList, effect, view);
    }
    return displayList;
}
void effect_send_event(void *, s32, void *, u8);

void timed_effect_send_event(void *payload, u8 eventId) {
    effect_send_event(&gTimedEffectTypes, 2, payload, eventId);
}
void effect_follow_owner_event(s32, u8, s32, s32, s32);

void effect_forward_owner_event(s32 event, u8 eventId, s32 ownerPtr, s32 keyPtr, s32 effect) {
    effect_follow_owner_event(event, eventId, ownerPtr, keyPtr, effect);
}

typedef void (*TimedEffectTimerCallback)(TimedEffectClock *);
typedef s32 (*TimedEffectDrawCallback)(s32, TimedEffectDrawState *, s16);
typedef void (*TimedEffectFreeCallback)(void);
typedef void (*TimedEffectEventCallback)(void *, void *, u8);

void death_drip_expire(void *);
void drip_emitter_expire(TimedEffect *);
void boiler_lift_stream_start(void *);
void spark_start_scatter_emitter(TimedEffect *);
void spark_start_falling_emitter(TimedEffect *);
void disc_flame_emitter_expire(void *);
void joint_trail_pair_expire(s32);
void flamethrower_timer_create_trail(void *);
void explosion_aftermath_expire(TimedEffect *);
void canyon_lock_clear_lights(s32);
void cutscene_flame_jet_emit_trails(TimedEffect *);
void ground_bits_ring_update(void *);
void spark_emit_outward(void *);
void spark_emit_scattered(void *);
void spark_emit_falling(void *);
void missile_exhaust_update(u8 *);
void flame_emitter_update(TimedEffect *);
void sparking_walls_update(u8 *);
void joint_trail_restart_update(TimedEffect *);
void joint_trail_pair_watch_update(TimedEffect *);
void missile_trail_restart_update(void *);
void wake_restart_update(TimedEffect *);
void underwater_bubble_emitter_update(TimedEffect *);
void body_drip_restart_update(TimedEffect *);
void actor_liquid_spray_update(TimedEffect *);
void tracer_stream_update(void *);
void screen_impact_marks_update(void *);
void colored_trail_emitter_update(void *);
void distant_flame_emitter_update(void *);
void bite_blood_update(u8 *);
void actor_feet_dust_update(TimedEffect *);
void actor_joint_dust_pair_update(void *);
void reins_update(void *);
void dino_arena_emit_particles(u8 *);
void actor_side_dust_update(TimedEffect *);
void bubble_column_update(TimedEffect *);
void actor_joint_9_line_emitter_update(void *);
void placed_object_line_emitter_update(void *);
void actor_twin_smoke_update(TimedEffect *);
void actor_liquid_stream_update(u8 *);
void ambient_light_update_pulse(TimedEffect *);
void placed_object_smoke_emitter_update(TimedEffect *);
void ground_vapor_update(TimedEffect *);
void ground_beam_emitter_update(void *);
void lightning_beam_sparks_update(TimedEffect *);
void flamethrower_timer_update(void *);
void actor_electric_shock_update(TimedEffect *);
void scatter_effect_update(void *);
void red_arc_emitter_tick(void *);
void actor_gunfire_update(u8 *);
void smoke_column_update(TimedEffect *);
void explosion_emitter_update(TimedEffect *);
void bullet_sweep_emitter_update(void *);
void bullet_sweep_update(void *);
void moving_light_emitter_update(void *);
void ambient_color_cycle_update(void *);
void rotating_lights_update(u8 *);
void strobe_light_update(TimedEffect *);
void strobe_light_emitter_update(void *);
void beam_fan_emitter_update(u8 *);
void beam_fan_update(u8 *);
void distant_blast_dust_update(TimedEffect *);
void distant_blast_dust_source_update(TimedEffect *);
void distant_blast_timer_update(void *);
void distant_blast_debris_update(TimedEffect *);
void distant_blast_debris_source_update(void *);
void actor_ground_spray_update(void *);
void view_color_flash_update(void *);
void actor_body_drops_update(u8 *);
void player_ground_vapor_update(s32);
void electric_arc_emitter_update(void *);
void electric_rectangle_update(TimedEffect *);
void electric_arc_chain_update(u8 *);
void bubble_emitter_update(TimedEffect *);
void twin_jets_update(void *);
void gun_smoke_update(struct TimedEffect *);
void follow_trail_update(void *);
void aim_marker_update(TimedEffectClock *);
void electric_danger_update(void *);
void actor_spark_bursts_update(void *);
void electric_ring_update(void *);
void ambient_bright_red_flicker_update(void *);
void ambient_dim_red_flicker_update(void *);
void scatter_smoke_vent_update(void *);
void liquid_splat_update_drip(u8 *);
void cutscene_update_puffs_and_sparks(void *);
void actor_mist_trail_update(u8 *);
void twin_jets_update_timed(void *);
void actor_view_timer_update(TimedEffect *);
void view_drops_update(u8 *);
void electrified_actor_effect_update(void *);
void actor_joint_5_smoke_update(TimedEffect *);
void actor_debris_burst_update(TimedEffect *);
void actor_fuse_effect_update(TimedEffect *);
void underside_beam_update(TimedEffect *);
void joint_arcs_update(void *);
void camera_drifting_model_emitter_update(TimedEffect *);
void zone_drifting_model_emitter_update(void *);
void transport_spray_update(u8 *);
void green_vapor_emitter_update(u8 *);
void green_vapor_vent_update(TimedEffect *);
void smoke_vent_update(TimedEffect *);
void target_rings_update(void *);
void actor_tint_effect_update(void *);
void canyon_emit_zone_beam(void *);
void actor_ground_track_update(void *);
void lives_display_update(TimedEffect *);
void joint_strand_update(u8 *);
Gfx * rein_line_draw(Gfx *, void *, s16);
Gfx * actor_pair_strand_draw(Gfx *, u8 *, s16);
s32 strobe_light_draw(s32, void *, s16);
s32 view_color_flash_draw(s32, u8 *, s16);
s32 caption_draw(s32, void *, s32);
void joint_trail_restart_free_later(void *);
void joint_trail_pair_watch_free_later(void *);
void flame_emitter_free_later(void *);
void bite_blood_free_later(void *);
void reins_free_later(void *);
void rein_line_free_later(void *);
void lightning_beam_sparks_free_later(void *);
void actor_electric_shock_free_later(void *);
void actor_gunfire_free_later(void *);
void strobe_light_free_later(void *);
void actor_ground_spray_free_later(void *);
void rotating_lights_free_later(void *);
void electric_arc_chain_free_later(void *);
void ground_effect_timer_free_later(void **);
void twin_jets_free_later(void *);
void underside_beam_free_later(void *);
void follow_trail_free_later(void *);
void aim_marker_free_later(void *);
void damage_stages_free_later(void *);
void actor_fuse_effect_free_later(void *);
void actor_ground_track_free_later(void *);
void lives_display_free_later(void *);
void joint_trail_restart_free(void *);
void joint_trail_pair_watch_free(void *);
void flame_emitter_free(void *);
void bite_blood_free(void *);
void reins_free(void *);
void rein_line_free(void *);
void lightning_beam_sparks_free(void *);
void actor_electric_shock_free(void *);
void actor_gunfire_free(void *);
void strobe_light_free(void *);
void actor_ground_spray_free(void *);
void rotating_lights_free(void *);
void electric_arc_chain_free(void *);
void ground_effect_timer_free(void **);
void twin_jets_free(void *);
void underside_beam_free(void *);
void follow_trail_free(void *);
void aim_marker_free(void *);
void damage_stages_free(void *);
void actor_fuse_effect_free(void *);
void actor_ground_track_free(void *);
void lives_display_free(void *);
void missile_exhaust_event(TimedEffect *, EffectEvent *, u8);
void joint_trail_restart_event(TimedEffect *, EffectEvent *, u8);
void joint_trail_pair_event(void *, s32, u8);
void joint_trail_pair_watch_event(void *, void *, u8);
void missile_trail_restart_event(void *, void *, u8);
void wake_restart_event(void *, void *, u8);
void body_drip_restart_event(void *, void *, u8);
void actor_liquid_spray_event(void *, u8 *, u8);
void bite_blood_event(void *, void *, u8);
void actor_feet_dust_event(void *, void *, u8);
void actor_joint_dust_pair_event(void *, void *, u8);
void reins_event(TimedEffect *, EffectEvent *, u8);
void rein_line_event(s32, s32, u8);
void actor_pair_strand_event(u8 *, void *, u8);
void actor_side_dust_event(void *, void *, u8);
void actor_joint_9_line_emitter_event(TimedEffect *, EffectEvent *, u8);
void actor_twin_smoke_event(TimedEffect *, EffectEvent *, u8);
void actor_liquid_stream_event(s32, s32, u8);
void zone_liquid_column_event(void *, s32 *, u8);
void scatter_effect_event(void *, s32, u8);
void actor_electric_shock_event(u8 *, u8 *, u8);
void red_arc_emitter_event(u8 *, u8, u8);
void actor_gunfire_event(TimedEffect *, EffectEvent *, u8);
void death_drip_event(void *, void *, u8);
void actor_ground_spray_event(void *, void *, u8);
void rotating_lights_event(u8 *, u8 *, u8);
void beam_fan_emitter_event(TimedEffect *, EffectEvent *, u8);
void actor_body_drops_event(void *, u8 *, u8);
void flame_column_event(u8 *, void *, u8);
void electric_arc_emitter_event(void *, s32, u8);
void electric_rectangle_event(void *, s32 *, u8);
void electric_danger_event(TimedEffect *, s32, u8);
void electric_arc_chain_event(void *, s32, u8);
void joint_strand_event(void *, u8 *, u8);
void timed_effect_actor_event(void *, u8 *, u8);
void twin_jets_event(void *, void *, u8);
void underside_beam_event(s32, s32, u8);
void gun_smoke_event(u8 *, void *, u8);
void follow_trail_event(void *, s32, u8);
void aim_marker_event(void *, void *, u8);
void damage_stages_event(void *, void *, u8);
void actor_mist_trail_event(void *, void *, u8);
void actor_view_timer_event(void *, void *, u8);
void view_drops_event(void *, void *, u8);
void electrified_actor_effect_event(s32, s32, u8);
void actor_joint_5_smoke_event(s32, s32, u8);
void actor_debris_burst_event(s32, s32, u8);
void actor_fuse_effect_event(u8 *, s32, u8);
void ambient_switched_light_event(TimedEffect *, s32, u8);
void joint_arcs_event(s32, s32, u8);
void transport_spray_event(s32, s32, u8);
void target_rings_event(s32, s32, u8);
void actor_tint_effect_event(s32, s32, u8);
void zone_drifting_model_emitter_event(void *, s32, u8);
void caption_event(void *, u8 *, u8);
void actor_ground_track_event(s32, s32, u8);
void lives_display_event(void *, s32, u8);
s32 joint_strand_draw(s32, TimedEffectDrawState *, s16);

/*
 * This unit's complete .data section, 0x8008A470-0x8008AA00: two display lists
 * that native code does not reference (the records at 0x8008BBC0 and
 * 0x8008C7F0, which carry this unit's callbacks, point at them) and the effect
 * callback tables. The event table has 74 entries, like the two hook tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gTimedEffectSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx gTimedEffectEndDL[] = {
    gsDPPipeSync(),
    gsSPTexture(0, 0, 0, 0, 0),
    gsDPPipeSync(),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};

TimedEffectTimerCallback gTimedEffectExpiredCallbacks[] = {
    (TimedEffectTimerCallback)death_drip_expire,
    (TimedEffectTimerCallback)drip_emitter_expire,
    (TimedEffectTimerCallback)boiler_lift_stream_start,
    (TimedEffectTimerCallback)spark_start_scatter_emitter,
    (TimedEffectTimerCallback)spark_start_falling_emitter,
    (TimedEffectTimerCallback)disc_flame_emitter_expire,
    (TimedEffectTimerCallback)joint_trail_pair_expire,
    (TimedEffectTimerCallback)flamethrower_timer_create_trail,
    (TimedEffectTimerCallback)explosion_aftermath_expire,
    (TimedEffectTimerCallback)canyon_lock_clear_lights,
};
TimedEffectTimerCallback gTimedEffectTickCallbacks[] = {
    (TimedEffectTimerCallback)cutscene_flame_jet_emit_trails,
    (TimedEffectTimerCallback)ground_bits_ring_update,
    (TimedEffectTimerCallback)spark_emit_outward,
    (TimedEffectTimerCallback)spark_emit_scattered,
    (TimedEffectTimerCallback)spark_emit_falling,
    (TimedEffectTimerCallback)missile_exhaust_update,
    (TimedEffectTimerCallback)flame_emitter_update,
    (TimedEffectTimerCallback)sparking_walls_update,
    (TimedEffectTimerCallback)joint_trail_restart_update,
    (TimedEffectTimerCallback)joint_trail_pair_watch_update,
    (TimedEffectTimerCallback)missile_trail_restart_update,
    (TimedEffectTimerCallback)wake_restart_update,
    (TimedEffectTimerCallback)underwater_bubble_emitter_update,
    (TimedEffectTimerCallback)body_drip_restart_update,
    (TimedEffectTimerCallback)actor_liquid_spray_update,
    (TimedEffectTimerCallback)tracer_stream_update,
    (TimedEffectTimerCallback)screen_impact_marks_update,
    (TimedEffectTimerCallback)colored_trail_emitter_update,
    (TimedEffectTimerCallback)distant_flame_emitter_update,
    (TimedEffectTimerCallback)bite_blood_update,
    (TimedEffectTimerCallback)actor_feet_dust_update,
    (TimedEffectTimerCallback)actor_joint_dust_pair_update,
    (TimedEffectTimerCallback)reins_update,
    (TimedEffectTimerCallback)dino_arena_emit_particles,
    (TimedEffectTimerCallback)actor_side_dust_update,
    (TimedEffectTimerCallback)bubble_column_update,
    (TimedEffectTimerCallback)actor_joint_9_line_emitter_update,
    (TimedEffectTimerCallback)placed_object_line_emitter_update,
    (TimedEffectTimerCallback)actor_twin_smoke_update,
    (TimedEffectTimerCallback)actor_liquid_stream_update,
    (TimedEffectTimerCallback)ambient_light_update_pulse,
    (TimedEffectTimerCallback)placed_object_smoke_emitter_update,
    (TimedEffectTimerCallback)ground_vapor_update,
    (TimedEffectTimerCallback)ground_beam_emitter_update,
    (TimedEffectTimerCallback)lightning_beam_sparks_update,
    (TimedEffectTimerCallback)flamethrower_timer_update,
    (TimedEffectTimerCallback)actor_electric_shock_update,
    (TimedEffectTimerCallback)scatter_effect_update,
    (TimedEffectTimerCallback)red_arc_emitter_tick,
    (TimedEffectTimerCallback)actor_gunfire_update,
    (TimedEffectTimerCallback)smoke_column_update,
    (TimedEffectTimerCallback)explosion_emitter_update,
    (TimedEffectTimerCallback)bullet_sweep_emitter_update,
    (TimedEffectTimerCallback)bullet_sweep_update,
    (TimedEffectTimerCallback)moving_light_emitter_update,
    (TimedEffectTimerCallback)ambient_color_cycle_update,
    (TimedEffectTimerCallback)rotating_lights_update,
    (TimedEffectTimerCallback)strobe_light_update,
    (TimedEffectTimerCallback)strobe_light_emitter_update,
    (TimedEffectTimerCallback)beam_fan_emitter_update,
    (TimedEffectTimerCallback)beam_fan_update,
    (TimedEffectTimerCallback)distant_blast_dust_update,
    (TimedEffectTimerCallback)distant_blast_dust_source_update,
    (TimedEffectTimerCallback)distant_blast_timer_update,
    (TimedEffectTimerCallback)distant_blast_debris_update,
    (TimedEffectTimerCallback)distant_blast_debris_source_update,
    (TimedEffectTimerCallback)actor_ground_spray_update,
    (TimedEffectTimerCallback)view_color_flash_update,
    (TimedEffectTimerCallback)actor_body_drops_update,
    (TimedEffectTimerCallback)player_ground_vapor_update,
    (TimedEffectTimerCallback)electric_arc_emitter_update,
    (TimedEffectTimerCallback)electric_rectangle_update,
    (TimedEffectTimerCallback)electric_arc_chain_update,
    (TimedEffectTimerCallback)bubble_emitter_update,
    (TimedEffectTimerCallback)twin_jets_update,
    (TimedEffectTimerCallback)gun_smoke_update,
    (TimedEffectTimerCallback)follow_trail_update,
    aim_marker_update,
    (TimedEffectTimerCallback)electric_danger_update,
    (TimedEffectTimerCallback)actor_spark_bursts_update,
    (TimedEffectTimerCallback)electric_ring_update,
    (TimedEffectTimerCallback)ambient_bright_red_flicker_update,
    (TimedEffectTimerCallback)ambient_dim_red_flicker_update,
    (TimedEffectTimerCallback)scatter_smoke_vent_update,
    (TimedEffectTimerCallback)liquid_splat_update_drip,
    (TimedEffectTimerCallback)cutscene_update_puffs_and_sparks,
    (TimedEffectTimerCallback)actor_mist_trail_update,
    (TimedEffectTimerCallback)twin_jets_update_timed,
    (TimedEffectTimerCallback)actor_view_timer_update,
    (TimedEffectTimerCallback)view_drops_update,
    (TimedEffectTimerCallback)electrified_actor_effect_update,
    (TimedEffectTimerCallback)actor_joint_5_smoke_update,
    (TimedEffectTimerCallback)actor_debris_burst_update,
    (TimedEffectTimerCallback)actor_fuse_effect_update,
    (TimedEffectTimerCallback)underside_beam_update,
    (TimedEffectTimerCallback)joint_arcs_update,
    (TimedEffectTimerCallback)camera_drifting_model_emitter_update,
    (TimedEffectTimerCallback)zone_drifting_model_emitter_update,
    (TimedEffectTimerCallback)transport_spray_update,
    (TimedEffectTimerCallback)green_vapor_emitter_update,
    (TimedEffectTimerCallback)green_vapor_vent_update,
    (TimedEffectTimerCallback)smoke_vent_update,
    (TimedEffectTimerCallback)target_rings_update,
    (TimedEffectTimerCallback)actor_tint_effect_update,
    (TimedEffectTimerCallback)canyon_emit_zone_beam,
    (TimedEffectTimerCallback)actor_ground_track_update,
    (TimedEffectTimerCallback)lives_display_update,
    (TimedEffectTimerCallback)joint_strand_update,
};
TimedEffectDrawCallback gTimedEffectDrawCallbacks[] = {
    (TimedEffectDrawCallback)rein_line_draw,
    (TimedEffectDrawCallback)actor_pair_strand_draw,
    (TimedEffectDrawCallback)strobe_light_draw,
    (TimedEffectDrawCallback)view_color_flash_draw,
    (TimedEffectDrawCallback)joint_strand_draw,
    (TimedEffectDrawCallback)caption_draw,
};
void (*gTimedEffectFreeLaterCallbacks[])(void) = {
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)joint_trail_restart_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)joint_trail_pair_watch_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)flame_emitter_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)bite_blood_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)reins_free_later,
    (TimedEffectFreeCallback)rein_line_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)lightning_beam_sparks_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)actor_electric_shock_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)actor_gunfire_free_later,
    (TimedEffectFreeCallback)strobe_light_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)actor_ground_spray_free_later,
    (TimedEffectFreeCallback)rotating_lights_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)electric_arc_chain_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)ground_effect_timer_free_later,
    (TimedEffectFreeCallback)twin_jets_free_later,
    (TimedEffectFreeCallback)underside_beam_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)follow_trail_free_later,
    (TimedEffectFreeCallback)aim_marker_free_later,
    (TimedEffectFreeCallback)damage_stages_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)actor_fuse_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)timed_effect_free_later,
    (TimedEffectFreeCallback)actor_ground_track_free_later,
    (TimedEffectFreeCallback)lives_display_free_later,
};
void (*gTimedEffectFreeCallbacks[])(void) = {
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)joint_trail_restart_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)joint_trail_pair_watch_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)flame_emitter_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)bite_blood_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)reins_free,
    (TimedEffectFreeCallback)rein_line_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)lightning_beam_sparks_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)actor_electric_shock_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)actor_gunfire_free,
    (TimedEffectFreeCallback)strobe_light_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)actor_ground_spray_free,
    (TimedEffectFreeCallback)rotating_lights_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)electric_arc_chain_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)ground_effect_timer_free,
    (TimedEffectFreeCallback)twin_jets_free,
    (TimedEffectFreeCallback)underside_beam_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)follow_trail_free,
    (TimedEffectFreeCallback)aim_marker_free,
    (TimedEffectFreeCallback)damage_stages_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)actor_fuse_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)timed_effect_free,
    (TimedEffectFreeCallback)actor_ground_track_free,
    (TimedEffectFreeCallback)lives_display_free,
};
void (*gTimedEffectEventCallbacks[])(void *, void *, u8) = {
    NULL,
    (TimedEffectEventCallback)missile_exhaust_event,
    (TimedEffectEventCallback)joint_trail_restart_event,
    (TimedEffectEventCallback)joint_trail_pair_event,
    joint_trail_pair_watch_event,
    missile_trail_restart_event,
    wake_restart_event,
    NULL,
    body_drip_restart_event,
    (TimedEffectEventCallback)actor_liquid_spray_event,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    bite_blood_event,
    actor_feet_dust_event,
    actor_joint_dust_pair_event,
    (TimedEffectEventCallback)reins_event,
    (TimedEffectEventCallback)rein_line_event,
    NULL,
    (TimedEffectEventCallback)actor_pair_strand_event,
    actor_side_dust_event,
    NULL,
    NULL,
    NULL,
    (TimedEffectEventCallback)actor_joint_9_line_emitter_event,
    NULL,
    (TimedEffectEventCallback)actor_twin_smoke_event,
    (TimedEffectEventCallback)actor_liquid_stream_event,
    (TimedEffectEventCallback)zone_liquid_column_event,
    NULL,
    NULL,
    NULL,
    (TimedEffectEventCallback)scatter_effect_event,
    (TimedEffectEventCallback)actor_electric_shock_event,
    (TimedEffectEventCallback)red_arc_emitter_event,
    (TimedEffectEventCallback)actor_gunfire_event,
    NULL,
    death_drip_event,
    actor_ground_spray_event,
    (TimedEffectEventCallback)rotating_lights_event,
    (TimedEffectEventCallback)beam_fan_emitter_event,
    (TimedEffectEventCallback)actor_body_drops_event,
    (TimedEffectEventCallback)flame_column_event,
    (TimedEffectEventCallback)electric_arc_emitter_event,
    (TimedEffectEventCallback)electric_rectangle_event,
    (TimedEffectEventCallback)electric_danger_event,
    (TimedEffectEventCallback)electric_arc_chain_event,
    (TimedEffectEventCallback)joint_strand_event,
    (TimedEffectEventCallback)timed_effect_actor_event,
    twin_jets_event,
    (TimedEffectEventCallback)underside_beam_event,
    (TimedEffectEventCallback)gun_smoke_event,
    (TimedEffectEventCallback)follow_trail_event,
    aim_marker_event,
    damage_stages_event,
    NULL,
    actor_mist_trail_event,
    actor_view_timer_event,
    view_drops_event,
    (TimedEffectEventCallback)electrified_actor_effect_event,
    (TimedEffectEventCallback)actor_joint_5_smoke_event,
    (TimedEffectEventCallback)actor_debris_burst_event,
    (TimedEffectEventCallback)actor_fuse_effect_event,
    (TimedEffectEventCallback)ambient_switched_light_event,
    (TimedEffectEventCallback)joint_arcs_event,
    (TimedEffectEventCallback)transport_spray_event,
    (TimedEffectEventCallback)target_rings_event,
    (TimedEffectEventCallback)actor_tint_effect_event,
    (TimedEffectEventCallback)zone_drifting_model_emitter_event,
    (TimedEffectEventCallback)caption_event,
    (TimedEffectEventCallback)actor_ground_track_event,
    (TimedEffectEventCallback)lives_display_event,
};

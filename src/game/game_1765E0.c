#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1765E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct Game1765E0EffectHeader {
    u8 pad_0[0xD];
    u8 flags;
    s16 timer;
    s8 callback_expired;
    s8 callback_tick;
    s8 drawCallbackIndex;
    u8 callbackSetIndex;
    u8 data[0x10];
} Game1765E0EffectHeader;

void bzero(void *, s32);

/*
 * Descriptive role: timer_callback_object_create.
 * Allocates 0x28 base bytes plus extraBytes, selects kind 0x23/0x5F from
 * flag bit 1, initializes the signed timer and callback selectors, and
 * clears only bytes +0x14..+0x23. Both kinds share the timer/draw dispatch.
 * arg7 and arg8 retain their unresolved forwarding roles.
 */
void *timer_callback_object_create(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, s8 drawCallbackIndex,
                     u8 flags, u8 callbackSetIndex, s32 extraBytes, u8 arg7, s32 group) {
    Game1765E0EffectHeader *object;
    u8 objectKind;
    s32 size;

    size = extraBytes + 0x28;
    objectKind = (flags & 2) ? 0x5F : 0x23;
    object = effect_create(objectKind, group, size, 1, arg7, 1);
    if (object == 0) {
        return 0;
    }
    object->timer = initialTimer;
    object->callback_expired = expiryCallbackIndex;
    object->callback_tick = tickCallbackIndex;
    object->drawCallbackIndex = drawCallbackIndex;
    object->flags = flags;
    object->callbackSetIndex = callbackSetIndex;
    bzero(object->data, 0x10);
    return object;
}

/*
 * Descriptive role: timer_callback_object_create_without_draw_callback.
 * Uses draw-callback selector -1 and returns the constructed object, which
 * callers keep. arg6 and arg7 remain unresolved forwarding arguments.
 */
void *timer_callback_object_create_without_draw_callback(s16 initialTimer, s8 expiryCallbackIndex, s8 tickCallbackIndex, u8 flags, u8 callbackSetIndex,
                    s32 extraBytes, u8 arg6, s32 group) {
    return timer_callback_object_create(initialTimer, expiryCallbackIndex, tickCallbackIndex, -1, flags, callbackSetIndex, extraBytes, arg6, group);
}
typedef struct Game1765E0Effect {
    u8 pad_0[0xD];
    u8 flags;
    s16 timer;
    s8 callback_expired;
    s8 callback_tick;
} Game1765E0Effect;


/*
 * Descriptive role: timer_callback_object_update.
 * Optionally decrements the signed timer by gFrameTicks, then invokes the
 * selected tick callback. If negative, the timer permits the expiry callback.
 * Removal requires a negative timer even after any expiry callback and reload.
 */
void timer_callback_object_update(Game1765E0Effect *object) {
    s16 timerValue;
    s8 tickCallbackIndex;
    s8 expiryCallbackIndex;

    if (object->flags & 1) {
        object->timer = object->timer - gFrameTicks;
    }
    tickCallbackIndex = object->callback_tick;
    if (tickCallbackIndex != -1) {
        gTimedEffectTickCallbacks[tickCallbackIndex](object);
    }
    timerValue = object->timer;
    if (timerValue < 0) {
        expiryCallbackIndex = object->callback_expired;
        if (expiryCallbackIndex != -1) {
            gTimedEffectExpiredCallbacks[expiryCallbackIndex](object);
            timerValue = object->timer;
        }
    }
    if (timerValue < 0) {
        effect_destroy(object);
    }
}
void timed_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x14, arg0);
}

void timed_effect_free_later(void *effect) {
    timed_effect_release_slots(effect);
    effect_free_later(effect);
}
void timed_effect_free(void *effect) {
    timed_effect_release_slots(effect);
    effect_free(effect);
}
typedef struct Game1765E0State {
    u8 pad_0[0x13];
    u8 callbackSetIndex;
} Game1765E0State;

void timed_effect_call_free_later(Game1765E0State *effect) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSetIndex;
    if (callbackIndex < 0) {
        callbackIndex = 0;
    } else if (callbackIndex >= 0x4A) {
        callbackIndex = 0;
    }
    gTimedEffectFreeLaterCallbacks[callbackIndex]();
}

void timed_effect_call_free(Game1765E0State *effect) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSetIndex;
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
typedef struct Game1765E0DispatchState {
    u8 pad_0[0x12];
    s8 drawCallbackIndex;
} Game1765E0DispatchState;


s32 timed_effect_call_draw(s32 displayList, Game1765E0DispatchState *effect, s16 view) {
    s8 drawCallbackIndex;

    drawCallbackIndex = effect->drawCallbackIndex;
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

typedef void (*Game1765E0Hook2)(Game1765E0Effect *);
typedef s32 (*Game1765E0Dispatch)(s32, Game1765E0DispatchState *, s16);
typedef void (*Game1765E0Hook)(void);
typedef void (*Game1765E0Event)(void *, void *, u8);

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
void gun_smoke_update(void *);
void follow_trail_update(void *);
void aim_marker_update(Game1765E0Effect *);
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
s32 joint_strand_draw(s32, Game1765E0DispatchState *, s16);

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

Game1765E0Hook2 gTimedEffectExpiredCallbacks[] = {
    (Game1765E0Hook2)death_drip_expire,
    (Game1765E0Hook2)drip_emitter_expire,
    (Game1765E0Hook2)boiler_lift_stream_start,
    (Game1765E0Hook2)spark_start_scatter_emitter,
    (Game1765E0Hook2)spark_start_falling_emitter,
    (Game1765E0Hook2)disc_flame_emitter_expire,
    (Game1765E0Hook2)joint_trail_pair_expire,
    (Game1765E0Hook2)flamethrower_timer_create_trail,
    (Game1765E0Hook2)explosion_aftermath_expire,
    (Game1765E0Hook2)canyon_lock_clear_lights,
};
Game1765E0Hook2 gTimedEffectTickCallbacks[] = {
    (Game1765E0Hook2)cutscene_flame_jet_emit_trails,
    (Game1765E0Hook2)ground_bits_ring_update,
    (Game1765E0Hook2)spark_emit_outward,
    (Game1765E0Hook2)spark_emit_scattered,
    (Game1765E0Hook2)spark_emit_falling,
    (Game1765E0Hook2)missile_exhaust_update,
    (Game1765E0Hook2)flame_emitter_update,
    (Game1765E0Hook2)sparking_walls_update,
    (Game1765E0Hook2)joint_trail_restart_update,
    (Game1765E0Hook2)joint_trail_pair_watch_update,
    (Game1765E0Hook2)missile_trail_restart_update,
    (Game1765E0Hook2)wake_restart_update,
    (Game1765E0Hook2)underwater_bubble_emitter_update,
    (Game1765E0Hook2)body_drip_restart_update,
    (Game1765E0Hook2)actor_liquid_spray_update,
    (Game1765E0Hook2)tracer_stream_update,
    (Game1765E0Hook2)screen_impact_marks_update,
    (Game1765E0Hook2)colored_trail_emitter_update,
    (Game1765E0Hook2)distant_flame_emitter_update,
    (Game1765E0Hook2)bite_blood_update,
    (Game1765E0Hook2)actor_feet_dust_update,
    (Game1765E0Hook2)actor_joint_dust_pair_update,
    (Game1765E0Hook2)reins_update,
    (Game1765E0Hook2)dino_arena_emit_particles,
    (Game1765E0Hook2)actor_side_dust_update,
    (Game1765E0Hook2)bubble_column_update,
    (Game1765E0Hook2)actor_joint_9_line_emitter_update,
    (Game1765E0Hook2)placed_object_line_emitter_update,
    (Game1765E0Hook2)actor_twin_smoke_update,
    (Game1765E0Hook2)actor_liquid_stream_update,
    (Game1765E0Hook2)ambient_light_update_pulse,
    (Game1765E0Hook2)placed_object_smoke_emitter_update,
    (Game1765E0Hook2)ground_vapor_update,
    (Game1765E0Hook2)ground_beam_emitter_update,
    (Game1765E0Hook2)lightning_beam_sparks_update,
    (Game1765E0Hook2)flamethrower_timer_update,
    (Game1765E0Hook2)actor_electric_shock_update,
    (Game1765E0Hook2)scatter_effect_update,
    (Game1765E0Hook2)red_arc_emitter_tick,
    (Game1765E0Hook2)actor_gunfire_update,
    (Game1765E0Hook2)smoke_column_update,
    (Game1765E0Hook2)explosion_emitter_update,
    (Game1765E0Hook2)bullet_sweep_emitter_update,
    (Game1765E0Hook2)bullet_sweep_update,
    (Game1765E0Hook2)moving_light_emitter_update,
    (Game1765E0Hook2)ambient_color_cycle_update,
    (Game1765E0Hook2)rotating_lights_update,
    (Game1765E0Hook2)strobe_light_update,
    (Game1765E0Hook2)strobe_light_emitter_update,
    (Game1765E0Hook2)beam_fan_emitter_update,
    (Game1765E0Hook2)beam_fan_update,
    (Game1765E0Hook2)distant_blast_dust_update,
    (Game1765E0Hook2)distant_blast_dust_source_update,
    (Game1765E0Hook2)distant_blast_timer_update,
    (Game1765E0Hook2)distant_blast_debris_update,
    (Game1765E0Hook2)distant_blast_debris_source_update,
    (Game1765E0Hook2)actor_ground_spray_update,
    (Game1765E0Hook2)view_color_flash_update,
    (Game1765E0Hook2)actor_body_drops_update,
    (Game1765E0Hook2)player_ground_vapor_update,
    (Game1765E0Hook2)electric_arc_emitter_update,
    (Game1765E0Hook2)electric_rectangle_update,
    (Game1765E0Hook2)electric_arc_chain_update,
    (Game1765E0Hook2)bubble_emitter_update,
    (Game1765E0Hook2)twin_jets_update,
    (Game1765E0Hook2)gun_smoke_update,
    (Game1765E0Hook2)follow_trail_update,
    aim_marker_update,
    (Game1765E0Hook2)electric_danger_update,
    (Game1765E0Hook2)actor_spark_bursts_update,
    (Game1765E0Hook2)electric_ring_update,
    (Game1765E0Hook2)ambient_bright_red_flicker_update,
    (Game1765E0Hook2)ambient_dim_red_flicker_update,
    (Game1765E0Hook2)scatter_smoke_vent_update,
    (Game1765E0Hook2)liquid_splat_update_drip,
    (Game1765E0Hook2)cutscene_update_puffs_and_sparks,
    (Game1765E0Hook2)actor_mist_trail_update,
    (Game1765E0Hook2)twin_jets_update_timed,
    (Game1765E0Hook2)actor_view_timer_update,
    (Game1765E0Hook2)view_drops_update,
    (Game1765E0Hook2)electrified_actor_effect_update,
    (Game1765E0Hook2)actor_joint_5_smoke_update,
    (Game1765E0Hook2)actor_debris_burst_update,
    (Game1765E0Hook2)actor_fuse_effect_update,
    (Game1765E0Hook2)underside_beam_update,
    (Game1765E0Hook2)joint_arcs_update,
    (Game1765E0Hook2)camera_drifting_model_emitter_update,
    (Game1765E0Hook2)zone_drifting_model_emitter_update,
    (Game1765E0Hook2)transport_spray_update,
    (Game1765E0Hook2)green_vapor_emitter_update,
    (Game1765E0Hook2)green_vapor_vent_update,
    (Game1765E0Hook2)smoke_vent_update,
    (Game1765E0Hook2)target_rings_update,
    (Game1765E0Hook2)actor_tint_effect_update,
    (Game1765E0Hook2)canyon_emit_zone_beam,
    (Game1765E0Hook2)actor_ground_track_update,
    (Game1765E0Hook2)lives_display_update,
    (Game1765E0Hook2)joint_strand_update,
};
Game1765E0Dispatch gTimedEffectDrawCallbacks[] = {
    (Game1765E0Dispatch)rein_line_draw,
    (Game1765E0Dispatch)actor_pair_strand_draw,
    (Game1765E0Dispatch)strobe_light_draw,
    (Game1765E0Dispatch)view_color_flash_draw,
    (Game1765E0Dispatch)joint_strand_draw,
    (Game1765E0Dispatch)caption_draw,
};
void (*gTimedEffectFreeLaterCallbacks[])(void) = {
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)joint_trail_restart_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)joint_trail_pair_watch_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)flame_emitter_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)bite_blood_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)reins_free_later,
    (Game1765E0Hook)rein_line_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)lightning_beam_sparks_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)actor_electric_shock_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)actor_gunfire_free_later,
    (Game1765E0Hook)strobe_light_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)actor_ground_spray_free_later,
    (Game1765E0Hook)rotating_lights_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)electric_arc_chain_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)ground_effect_timer_free_later,
    (Game1765E0Hook)twin_jets_free_later,
    (Game1765E0Hook)underside_beam_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)follow_trail_free_later,
    (Game1765E0Hook)aim_marker_free_later,
    (Game1765E0Hook)damage_stages_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)actor_fuse_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)timed_effect_free_later,
    (Game1765E0Hook)actor_ground_track_free_later,
    (Game1765E0Hook)lives_display_free_later,
};
void (*gTimedEffectFreeCallbacks[])(void) = {
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)joint_trail_restart_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)joint_trail_pair_watch_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)flame_emitter_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)bite_blood_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)reins_free,
    (Game1765E0Hook)rein_line_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)lightning_beam_sparks_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)actor_electric_shock_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)actor_gunfire_free,
    (Game1765E0Hook)strobe_light_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)actor_ground_spray_free,
    (Game1765E0Hook)rotating_lights_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)electric_arc_chain_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)ground_effect_timer_free,
    (Game1765E0Hook)twin_jets_free,
    (Game1765E0Hook)underside_beam_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)follow_trail_free,
    (Game1765E0Hook)aim_marker_free,
    (Game1765E0Hook)damage_stages_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)actor_fuse_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)timed_effect_free,
    (Game1765E0Hook)actor_ground_track_free,
    (Game1765E0Hook)lives_display_free,
};
void (*gTimedEffectEventCallbacks[])(void *, void *, u8) = {
    NULL,
    (Game1765E0Event)missile_exhaust_event,
    (Game1765E0Event)joint_trail_restart_event,
    (Game1765E0Event)joint_trail_pair_event,
    joint_trail_pair_watch_event,
    missile_trail_restart_event,
    wake_restart_event,
    NULL,
    body_drip_restart_event,
    (Game1765E0Event)actor_liquid_spray_event,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    bite_blood_event,
    actor_feet_dust_event,
    actor_joint_dust_pair_event,
    (Game1765E0Event)reins_event,
    (Game1765E0Event)rein_line_event,
    NULL,
    (Game1765E0Event)actor_pair_strand_event,
    actor_side_dust_event,
    NULL,
    NULL,
    NULL,
    (Game1765E0Event)actor_joint_9_line_emitter_event,
    NULL,
    (Game1765E0Event)actor_twin_smoke_event,
    (Game1765E0Event)actor_liquid_stream_event,
    (Game1765E0Event)zone_liquid_column_event,
    NULL,
    NULL,
    NULL,
    (Game1765E0Event)scatter_effect_event,
    (Game1765E0Event)actor_electric_shock_event,
    (Game1765E0Event)red_arc_emitter_event,
    (Game1765E0Event)actor_gunfire_event,
    NULL,
    death_drip_event,
    actor_ground_spray_event,
    (Game1765E0Event)rotating_lights_event,
    (Game1765E0Event)beam_fan_emitter_event,
    (Game1765E0Event)actor_body_drops_event,
    (Game1765E0Event)flame_column_event,
    (Game1765E0Event)electric_arc_emitter_event,
    (Game1765E0Event)electric_rectangle_event,
    (Game1765E0Event)electric_danger_event,
    (Game1765E0Event)electric_arc_chain_event,
    (Game1765E0Event)joint_strand_event,
    (Game1765E0Event)timed_effect_actor_event,
    twin_jets_event,
    (Game1765E0Event)underside_beam_event,
    (Game1765E0Event)gun_smoke_event,
    (Game1765E0Event)follow_trail_event,
    aim_marker_event,
    damage_stages_event,
    NULL,
    actor_mist_trail_event,
    actor_view_timer_event,
    view_drops_event,
    (Game1765E0Event)electrified_actor_effect_event,
    (Game1765E0Event)actor_joint_5_smoke_event,
    (Game1765E0Event)actor_debris_burst_event,
    (Game1765E0Event)actor_fuse_effect_event,
    (Game1765E0Event)ambient_switched_light_event,
    (Game1765E0Event)joint_arcs_event,
    (Game1765E0Event)transport_spray_event,
    (Game1765E0Event)target_rings_event,
    (Game1765E0Event)actor_tint_effect_event,
    (Game1765E0Event)zone_drifting_model_emitter_event,
    (Game1765E0Event)caption_event,
    (Game1765E0Event)actor_ground_track_event,
    (Game1765E0Event)lives_display_event,
};

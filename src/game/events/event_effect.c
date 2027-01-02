#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct AnimatedModelQueryNode {
    EffectLink link;
    u8 unk_C[0x3C];
    u8 kind;
} AnimatedModelQueryNode;

void ground_fire_sweep_get_position(s32, s32 *, s32 *, s32 *);

typedef struct EffectCreateArgs {
    s32 descriptor;
    s32 args[8];
} EffectCreateArgs;

void *actor_find_by_spawn_index(s32);
void event_explode_zones_76_77(u8, s32);
void level_enable_zone_25_lights(void);
void zone_drifting_model_emitter_create(u8, s32);
void actor_burst_with_smoke_column(Actor *, u8, s32);
void actor_splash_and_tint_green(void *, u8, s32);
void level_disable_zone_25_lights(void);
void actor_strike_beam_create(Actor *, u8, s32);
void patch_mesh_enable_once(void);
void action_marker_show(s32, s32, f32);
void *aim_marker_create(Actor *);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
void explosion_create_on_ground(void *, void *, void *, s32, u8, s32);
void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void explosion_create_on_actor(Vec3f *, void *, s32, u8, s32);
void event_27_create_effects(void);
void *actor_find_by_id(u8);
s32 character_fire_create(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
s32 placed_object_smoke_emitter_create(u8, u8, s32);
void liquid_column_send_start(s32);
void music_post_cue(u32, s32);
void *actor_electric_shock_create(void *, s16, u8, s32);
void particle_emitter_create_mirrored_z_pair(s32);
void rain_set_mode(s32);
s32 ground_fire_sweep_between_points(s32, s32, s32, s32, s32, s32, s32, s32);
s32 ground_fire_sweep_toward_actor(s32, s32, s32, s32, s32, f32);
s32 ground_fire_sweep_toward_actor_with_sound(s32, s32, s32, s32, s32, s32, s32, s32, f32);
void explosion_with_aftermath_create(f32 *, u8, s32);
void event_create_indexed_explosion(u8, u8, s32);
void distant_blast_create(void);
void scrolling_overlay_create(s16);
void actor_explode_into_fragments(void *, u8, s32);

s32 event_create_effect(s32 effectId, EffectCreateArgs *command) {
    s32 result = 0;

    switch (effectId) {
    case 51:
        event_explode_zones_76_77(0xFF, 1);
        break;
    case 49:
        level_enable_zone_25_lights();
        break;
    case 48:
        zone_drifting_model_emitter_create(0xFF, 1);
        break;
    case 47: {
        void *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        if (object != NULL) {
            actor_burst_with_smoke_column(object, 0xFF, 1);
        }
    }
        break;
    case 46: {
        void *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        if (object != NULL) {
            actor_splash_and_tint_green(object, 0xFF, 1);
        }
    }
        break;
    case 44:
        level_disable_zone_25_lights();
        break;
    case 42: {
        void *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        if (object != NULL) {
            actor_strike_beam_create(object, 0xFF, 1);
        }
    }
        break;
    case 43:
        patch_mesh_enable_once();
        break;
    case 37:
        action_marker_show(command->args[0] & 0xFFF, 0x78, command->args[1]);
        break;
    case 36: {
        Actor *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        if (object != NULL) {
            actor_attach_effect((s32)aim_marker_create(object), (s32)object, 0x1B);
        }
    }
        break;
    case 34: {
        CollisionSurfaceHit ground;
        Vec3f position;

        ground.height = -10000.0f;
        ground.surfaceFlags = 0;
        ground.flags = 0;
        ground.active = 0;
        ground.placedObject = NULL;
        position.x = command->args[0];
        position.y = 20000.0f;
        position.z = command->args[1];
        if (collision_find_ground(&position, 0, -10000.0f, &ground) != 0) {
            Vec3f direction;

            position.y = ground.height;
            direction.x = 0.0f;
            direction.y = -1.0f;
            direction.z = 0.0f;
            explosion_create_on_ground(ground.points, &position, &direction, 1, 0xFF, 1);
        }
    }
        break;
    case 35: {
        void *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        actor_burst_into_parts(object, 1, 1, 1, 1, 0, 0xFF, 1);
    }
        break;
    case 33: {
        Actor *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);
        Vec3f position;

        if (object != NULL) {
            position.x = object->x_position;
            position.y = object->y_position + 50.0f;
            position.z = object->z_position;
            explosion_create_on_actor(&position, object, 1, 0xFF, 1);
        }
    }
        break;
    case 27:
        event_27_create_effects();
        break;
    case 24: {
        void *model;
        const u8 fireVariants[1] = { 0 };

        model = actor_find_by_id(command->args[0]);
        // RULE-EXCEPTION: empty test, no branch here in US. The move from $v0 to $a0 at 0x1509D490
        // follows li $t8,1 and precedes six stack argument stores. Without the test
        // the move follows those stores (score 316). The callee itself handles a null owner.
        if (model != NULL) {
        }
        character_fire_create(model, fireVariants[command->args[1]], command->args[2], -1, -1, -1, 0, 0, 0xFF, 1);
    }
        break;
    case 20:
        placed_object_smoke_emitter_create(command->args[0], 0xFF, 1);
        break;
    case 18:
        liquid_column_send_start(command->args[0]);
        break;
    case 16:
        music_post_cue(0x10, 0);
        light_effect_send_event(0x16, 0x1F, 0);
        break;
    case 0: {
        void *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        actor_electric_shock_create(object, command->args[1], 0xFF, 1);
    }
        break;
    case 1:
        particle_emitter_create_mirrored_z_pair(command->args[0]);
        return 1;
    case 2:
        gEventEffect2Flag = 1;
        break;
    case 3:
        rain_set_mode(command->args[0]);
        break;
    case 4:
        result = ground_fire_sweep_between_points(command->args[0], command->args[1], command->args[2], command->args[3],
                               command->args[4], command->args[5], command->args[6],
                               command->args[7]);
        if (result != 0) {
            result = (result << 6) | 0xE000 | 4;
        }
        break;
    case 5: {
        void *object = actor_find_by_spawn_index(command->args[3] & 0xFFF);

        if (object != NULL) {
            result = ground_fire_sweep_toward_actor(command->args[0], command->args[1], command->args[2], (s32)object,
                                   command->args[4], command->args[6]);
            if (result != 0) {
                result = (result << 6) | 0xE000 | 4;
            }
        }
    }
        break;
    case 6:
        result = ground_fire_sweep_toward_actor_with_sound(command->args[0], command->args[1], command->args[2], command->args[3],
                               command->args[4], command->args[5], (s32)gActors,
                               command->args[6], command->args[7]);
        if (result != 0) {
            result = (result << 6) | 0xE000 | 4;
        }
        break;
    case 7: {
        s32 id = command->args[0];

        if (id == 999) {
            Vec3f position;

            position.x = command->args[1];
            position.y = command->args[2];
            position.z = command->args[3];
            explosion_with_aftermath_create(&position.x, 0xFF, 1);
        } else {
            event_create_indexed_explosion(id, 0xFF, 1);
        }
    }
        break;
    case 15:
        distant_blast_create();
        break;
    case 19:
        scrolling_overlay_create(command->args[0]);
        break;
    case 22:
        light_effect_send_event(0x23, 0x27, 0);
        light_effect_send_event(0x24, 0x27, 0);
        break;
    case 23:
        light_effect_create_green_swing_for_object(command->args[0], 0xFF, 1);
        break;
    case 32: {
        void *object = actor_find_by_spawn_index(command->args[0] & 0xFFF);

        actor_explode_into_fragments(object, 0xFF, 1);
    }
        break;
    }
    return result;
}
void pipe_stream_stop_all(void);
void actor_disable_tether_lines(void *);
void aim_marker_request_removal(Actor *);
void liquid_column_send_stop(s32);
void scrolling_overlay_fade_out(s16);
void dog_fish_destroy_animated_quads(void);
void ground_fire_sweep_stop(s32);
void event_create_explosion_with_fragments(void);
void damage_stages_finish_pair(u8);

s32 event_dispatch_effect_native_4(s32 effectId, s32 *args) {
    Actor *actor;

    switch (effectId) {
    case 41:
        event_create_explosion_with_fragments();
        return;
    case 39:
        damage_stages_finish_pair(args[1]);
        return;
    case 38:
        light_effect_send_event(0x29, 0x18, 0);
        return;
    case 36:
        actor = actor_find_by_spawn_index(args[1] & 0xFFF);
        if (actor != 0) {
            aim_marker_request_removal(actor);
        }
        return;
    case 26:
        light_effect_send_event(0x26, 0x18, 0);
        return;
    case 18:
        liquid_column_send_stop(args[1]);
        return;
    case 2:
        gEventEffect2Flag = 0;
        return;
    case 4:
    case 5:
    case 6:
        ground_fire_sweep_stop(effectId >> 6);
        return;
    case 8:
        pipe_stream_stop_all();
        return;
    case 9:
        actor = actor_find_by_spawn_index(args[1] & 0xFFF);
        if (actor == 0) {
            return 0;
        }
        actor_disable_tether_lines(actor);
        return;
    case 10:
        dog_fish_destroy_animated_quads();
        return;
    case 19:
        scrolling_overlay_fade_out(args[1]);
        return;
    case 21:
        light_effect_send_event(0x20, 0x18, 0);
        return;
    case 22:
        light_effect_send_event(0x23, 0x28, 0);
        light_effect_send_event(0x24, 0x28, 0);
        break;
    }
}
typedef struct EffectCommandArgs {
    s32 descriptor, command, value, amount, red, green, blue;
} EffectCommandArgs;
typedef struct EffectColorRequest {
    f32 amount;
    s8 index, red, green, blue;
} EffectColorRequest;

struct CharacterFlamethrowerActor;
void flame_jet_stop(struct CharacterFlamethrowerActor *);
void beam_effect_send_event(void *, u8);
void level_set_flare_lighting(s32);
void effect_send_event_to_type(s32, s8 *, u8);
void canyon_clear_light_pair(u8, s32);

s32 event_command_effect(s32 effectId, s32 command, EffectCommandArgs *args) {
    s32 index;
    s8 first[4];
    s8 second[4];
    EffectColorRequest request;
    s32 kind;
    u8 selected;
    u8 action;

    switch (effectId) {
    case 0x34:
        if (command == 3) {
            flame_jet_stop(actor_find_by_spawn_index(args->command & 0xFFF));
            return;
        }
    default:
        return;
    case 0x32:
        if (command == 2) {
            beam_effect_send_event(0, 0x53);
            return;
        }
        if (command == 3) {
            beam_effect_send_event(0, 0x54);
            return;
        }
        return;
    case 0x2D:
        level_set_flare_lighting((command == 6) & 0xFF);
        return;
    case 0x28:
        if (command == 2) {
            point_light_set_group_disabled(4, 1);
            point_light_set_group_disabled(5, 0);
            return;
        }
        if (command == 3) {
            point_light_set_group_disabled(4, 0);
            point_light_set_group_disabled(5, 1);
            return;
        }
        return;
    case 0x1F:
        if (command == 5) {
            first[0] = args->value;
            beam_effect_send_event(first, 0x36);
        }
        /* fallthrough */
    case 0x1E:
        if (command == 2) {
            second[0] = args->value;
            timed_effect_send_event(second, 0x34);
            return;
        }
        return;
    case 0x1D:
        if (command == 5) {
            request.amount = (f32)args->amount;
            request.index = args->value;
            request.red = args->red;
            request.green = args->green;
            request.blue = args->blue;
            effect_send_event_to_type(0x35, (s8 *)&request, 0x33);
            return;
        }
        return;
    case 0x1C:
        if (command == 5) {
            index = args->value;
            if (index < 0 || index >= 3) return 1;
            /* The row is sent as an event message. timed_effect_send_event hands a message on to the event callbacks, which
             * take it without const, so its parameter cannot be const and the constant row is cast. */
            timed_effect_send_event((void *)&gRotatingLightPresets[index], 0x32);
            return;
        }
        return;
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
        kind = effectId & 0x3F;
        if (kind == 0xB) {
            selected = 1;
        } else if (kind == 0xC) {
            selected = 2;
        } else if (kind == 0xD) {
            selected = 3;
        } else if (kind == 0xE) {
            selected = 4;
        } else {
            selected = 0;
        }
        if (command == 2) {
            action = 0x17;
        } else if (command == 3) {
            action = 0x18;
        } else {
            action = 0x17;
        }
        light_effect_send_event(selected, action, 0);
        return;
    case 0x11:
        canyon_clear_light_pair(args->value, (command == 3) & 0xFF);
        return;
    }
}

s32 event_query_effect(s32 effectId, s32 query, s32 *args) {
    s32 x = 0;
    s32 yOrPackedXZ = 0;
    s32 z = 0;

    switch (effectId) {
    case 0x19:
        if (query == 4) {
            u8 outer;
            AnimatedModelQueryNode *node;
            s8 inner;

            for (outer = 0; outer < 2; outer++) {
                for (inner = 0; inner < 3; inner++) {
                    node = (AnimatedModelQueryNode *)gEffectLists[outer][gAnimatedModelEffectTypes[inner]];
                    while (node != 0) {
                        // RULE-EXCEPTION: once-used copy, the reference loads node->link.next before the kind test (0x1509DC70 lw v1,8(v0)); node = node->link.next after the test scores 1014 (frame 0x40 -> 0x38)
                        AnimatedModelQueryNode *next = (AnimatedModelQueryNode *)node->link.next;
                        if (node->kind == 2) {
                            return 0;
                        }
                        node = next;
                    }
                }
            }
            return 1;
        }
        break;
    case 4:
    case 5:
    case 6:
        if ((query == 0) || (query == 1)) {
            if ((effectId >> 6) != 0) {
                ground_fire_sweep_get_position(effectId >> 6, &x, &yOrPackedXZ, &z);
                if (query == 0) {
                    yOrPackedXZ = (x << 16) | (z & 0xFFFF);
                }
                return yOrPackedXZ;
            }
        }
        break;
    }
    // RULE-EXCEPTION: falls off the end, the reference reaches its epilogue at 0x1509DCFC with $v0 still holding the 4 from 0x1509DBD4 (bne at 0x1509DBFC); return 4 adds li v0,4 (425), a result local also scores 425
}

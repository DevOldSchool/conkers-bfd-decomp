#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1C1150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

typedef struct Game1C1150Event {
    u8 pad0[4];
    u8 type;
} Game1C1150Event;

void collision_get_actor_ground(void *, void *);
void spark_burst_create(f32 *, u8, s32);
void liquid_wound_spray_create(f32 *, void *, u8, u8, s32);
void liquid_wound_spray_create_small(f32 *, void *, u8, u8, s32);
u32 osGetCount(void);
void zone_check_actor(void *);
s32 zone_test_actor(Actor *, Zone *, s32);

void actor_create_wound_spray(Game1C1150Event *arg0, u8 arg1, u8 arg2, s32 group) {
    f32 pos[3];
    u8 hit[0x24];
    u8 kind;

    collision_get_actor_ground(hit, arg0);
    pos[0] = gActorHitPositionX;
    pos[1] = gActorHitPositionY;
    pos[2] = gActorHitPositionZ;
    {
        u32 p;
        s32 sum;
        u32 end;

        sum = 0;
        p = (u32)zone_check_actor;
        end = (u32)zone_test_actor;
        while (p < end) {
            sum ^= *(s32 *)p;
            p += 4;
        }
        if (sum != 0xA3C35D52) {
            // RULE-EXCEPTION: reuse, p holds the checksum cursor then the tamper target; the reference keeps both in $v1 and spills the target to p's home (0x15193D48 sw $v1,0x38($sp)); a separate dst local scores 144, reusing end or sum instead scores 86 / 58
            p = (u32)gGamePageTable[(osGetCount() & 0xFF) * 4];
            *(s32 *)p = osGetCount() & 0x3FFFF7;
        }
    }
    // RULE-EXCEPTION: redundant tests, the reference compares 0x6, 0x5 and 0x25 twice (0x15193D74/0x15193D7C, 0x15193FB4/0x15193FBC, 0x1519421C/0x15194224 beq $v1,$v0); dropping the repeats scores 710 / 685 / 615
    if (arg0->type == 0x6 || arg0->type == 0x6 || arg0->type == 0x9 || arg0->type == 0xC || arg0->type == 0xF || arg0->type == 0x10 || arg0->type == 0x12 || arg0->type == 0x17 || arg0->type == 0x1B || arg0->type == 0x1E || arg0->type == 0x28 || arg0->type == 0x29 || arg0->type == 0x2A || arg0->type == 0x2B || arg0->type == 0x2C || arg0->type == 0x2D || arg0->type == 0x2E || arg0->type == 0x30 || arg0->type == 0x34 || arg0->type == 0x38 || arg0->type == 0x3A || arg0->type == 0x41 || arg0->type == 0x42 || arg0->type == 0x4B || arg0->type == 0x46 || arg0->type == 0x47 || arg0->type == 0x49 || arg0->type == 0x4A || arg0->type == 0x4C || arg0->type == 0x4D || arg0->type == 0x4E || arg0->type == 0x4F || arg0->type == 0x51 || arg0->type == 0x52 || arg0->type == 0x55 || arg0->type == 0x56 || arg0->type == 0x5D || arg0->type == 0x60 || arg0->type == 0x61 || arg0->type == 0x62 || arg0->type == 0x63 || arg0->type == 0x66 || arg0->type == 0x67 || arg0->type == 0x6F || arg0->type == 0x70 || arg0->type == 0x73 || arg0->type == 0x77 || arg0->type == 0x7B || arg0->type == 0x7D || arg0->type == 0x7E || arg0->type == 0x7F || arg0->type == 0x82 || arg0->type == 0x83 || arg0->type == 0x84 || arg0->type == 0x89 || arg0->type == 0x8C || arg0->type == 0x8E || arg0->type == 0x8F || arg0->type == 0x91 || arg0->type == 0x94 || arg0->type == 0x9E || arg0->type == 0xA1 || arg0->type == 0xA6 || arg0->type == 0xAB || arg0->type == 0xAC || arg0->type == 0xB2 || arg0->type == 0xB4 || arg0->type == 0xB7 || arg0->type == 0xB8 || arg0->type == 0xB9) {
        spark_burst_create(pos, arg2, group);
        return;
    }
    if (arg0->type == 0x5 || arg0->type == 0x5 || arg0->type == 0x7 || arg0->type == 0x13 || arg0->type == 0x20 || arg0->type == 0x23 || arg0->type == 0x44 || arg0->type == 0x5A || arg0->type == 0x5C || arg0->type == 0x5E || arg0->type == 0x5F || arg0->type == 0x6D || arg0->type == 0x74 || arg0->type == 0x75 || arg0->type == 0x78 || arg0->type == 0x7A || arg0->type == 0x8A || arg0->type == 0x8D || arg0->type == 0xAD || arg0->type == 0xAE || arg0->type == 0xAF || arg0->type == 0xB1) {
        kind = 1;
    } else if (arg0->type == 0x0 || arg0->type == 0x1 || arg0->type == 0x2 || arg0->type == 0x3 || arg0->type == 0x4 || arg0->type == 0x96 || arg0->type == 0x8 || arg0->type == 0xA || arg0->type == 0x11 || arg0->type == 0x14 || arg0->type == 0x16 || arg0->type == 0x1A || arg0->type == 0x21 || arg0->type == 0x22 || arg0->type == 0x26 || arg0->type == 0x27 || arg0->type == 0x31 || arg0->type == 0x36 || arg0->type == 0x3B || arg0->type == 0x3E || arg0->type == 0x50 || arg0->type == 0x53 || arg0->type == 0x54 || arg0->type == 0x58 || arg0->type == 0x5B || arg0->type == 0x64 || arg0->type == 0x69 || arg0->type == 0x71 || arg0->type == 0x6B || arg0->type == 0x72 || arg0->type == 0x76 || arg0->type == 0x79 || arg0->type == 0x80 || arg0->type == 0x86 || arg0->type == 0x87 || arg0->type == 0x88 || arg0->type == 0x90 || arg0->type == 0x97 || arg0->type == 0x98 || arg0->type == 0x9A || arg0->type == 0x9B || arg0->type == 0x9C || arg0->type == 0x9D || arg0->type == 0x9F || arg0->type == 0xA0 || arg0->type == 0xA2 || arg0->type == 0xA4 || arg0->type == 0xA5 || arg0->type == 0xA7 || arg0->type == 0xB0 || arg0->type == 0xB3 || arg0->type == 0xB5 || arg0->type == 0xB6) {
        kind = 0;
    } else if (arg0->type == 0x25 || arg0->type == 0x25 || arg0->type == 0x92 || arg0->type == 0x95) {
        kind = 2;
    } else if (arg0->type == 0x3F) {
        kind = 6;
    } else if (arg0->type == 0x93) {
        kind = 5;
    } else {
        return;
    }
    if (arg1 != 0) {
        liquid_wound_spray_create_small(pos, hit, kind, arg2, group);
    } else {
        liquid_wound_spray_create(pos, hit, kind, arg2, group);
    }
}



void actor_impact_wound_spray(s32 arg0, s32 arg1, s32 arg2) {
    actor_create_wound_spray((Game1C1150Event *)arg1, 0, 0xFF, 1);
}
void actor_impact_wound_spray_small(s32 arg0, s32 arg1, s32 arg2) {
    actor_create_wound_spray((Game1C1150Event *)arg1, 1, 0xFF, 1);
}

void *joint_emitter_create_preset(Game1C1150Event *, s16, s16, u8, u8, s32, const void *);

void effect_impact_lava_boulder(void *arg0, Game1C1150Event *owner, s32 arg2) {
    switch (owner->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            joint_emitter_create_preset(owner, 0xA, 0, 1, 0xFF, 1, "effects_impact_lavaboulder");
            break;
    }
}

void effect_impact_fire_imp(void *arg0, Game1C1150Event *owner, s32 arg2) {
    switch (owner->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            joint_emitter_create_preset(owner, 0xC, 0, 1, 0xFF, 1, "effects_impact_fireimp");
            break;
    }
}
void collision_get_actor_ground(void *, void *);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, s32, u8, s32);
void *actor_create_impact_drip(void *, f32, s16, u8, s32);

void actor_impact_create_drip_and_trails(s32 attacker, Actor *target) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;
    u8 scratch[0x24];

    switch (target->id) {
    case 0:
        goto spawn;
    case 1:
        goto spawn;
    case 2:
        goto spawn;
    case 3:
        goto spawn;
    case 4:
        goto spawn;
    }
    return;

spawn:
    actor_create_impact_drip(target, 0.6f, 0x5A, 0xFF, 1);
    collision_get_actor_ground(scratch, target);
    config.position.x = target->x_position;
    config.position.y = target->y_position + 50.0f;
    config.position.z = target->z_position;
    config.widthBase = 6.0f;
    config.countBase = 0xC;
    config.countRange = 5;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x3F;
    angles.yawBase = 0;
    angles.pitchRange = 0x23;
    config.capacityBase = 3;
    config.capacityRange = 2;
    config.lifeBase = 0x1E;
    config.lifeRange = 0x1E;
    config.alphaBase = 0x64;
    config.alphaRange = 0x64;
    config.fadeOutStart = 0x10;
    config.fadeOutRate = 0xF;
    config.groundMaterial = 0;
    config.kind = 0;
    config.widthRange = 3.0f;
    config.gravityBase = 0.21f;
    config.gravityRange = 0.406f;
    config.speedBase = 13.0f;
    config.speedRange = 8.0f;
    config.chance = 0.3f;
    liquid_trail_emit(&angles, &config,
                   (s32)scratch, 0xFF, 1);
}
extern void actor_create_paired_mist_sprays(s32 arg0, s16 arg1, s32 arg2, s32 arg3);

void actor_impact_attacker_blood_sprays(s32 arg0, s32 arg1, s32 arg2) {
    actor_create_paired_mist_sprays(arg0, 0x1F4, 0xFF, 1);
    actor_impact_create_drip_and_trails(arg0, (Actor *)arg1);
}

s32 actor_get_fragment_effect_profile_index(void *);

void actor_impact_blood_ahead(void *arg0, u8 *arg1, s32 arg2) {
    Vec3f position;
    s16 angle;
    LiquidTrailEmission config;
    LiquidTrailAngles angles;

    angle = (((Actor *)arg0)->facingAngle >> 8) - 0x40;
    position.x = ((Actor *)arg1)->x_position;
    position.y = (f32)((f64)((Actor *)arg1)->y_position + 270.0);
    position.z = ((Actor *)arg1)->z_position;
    {
        u8 scratch[0x24];
        s32 slot;
        s32 kind;

        collision_get_actor_ground(scratch, arg1);
        slot = actor_get_fragment_effect_profile_index(arg1);
        if (slot != 0x63) {
            kind = gFragmentProfiles[slot].variant;
            if (kind != 2) {
                config.position = position;
                config.widthBase = 6.7f;
                config.countBase = 0xF;
                config.countRange = 0xC;
                config.widthRange = 2.33f;
                config.gravityBase = 0.68f;
                config.gravityRange = 0.0f;
                config.speedBase = 4.4f;
                angles.yawBase = angle - 0x40;
                angles.yawRange = 0x80;
                angles.pitchBase = -0xA0;
                angles.pitchRange = 0x20;
                config.capacityBase = 3;
                config.capacityRange = 1;
                config.lifeBase = 0x1F;
                config.lifeRange = 0x13;
                config.alphaBase = 0x9B;
                config.alphaRange = 0x64;
                config.fadeOutStart = 0x10;
                config.fadeOutRate = 0xF;
                config.groundMaterial = 0;
                config.speedRange = 5.3f;
                config.chance = 0.5f;
                if (kind == 1) {
                    config.kind = 1;
                } else {
                    config.kind = 0;
                }
                liquid_trail_emit(&angles, &config, (s32)scratch, 0xFF, 1);
                actor_create_profile_drip(arg1, 0xFF, 1);
            }
        }
    }
}
void bite_blood_burst_create(void *, void *);
void *bite_blood_create(void *, u8 *, s16, u8, s32); /* extern */
void *actor_create_bite_drip();

void actor_impact_start_bite_blood(u8 *arg0, Game1C1150Event *arg1, s8 *arg2) {
    bite_blood_burst_create(arg0, arg1);
    bite_blood_create(arg0, (u8 *)arg1, 0x3E8, 0xFF, 0);
    switch (arg1->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            actor_create_bite_drip(arg1, 0xFF, 1);
            break;
    }
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void actor_impact_blood_burst(s32 arg0, Game1C1150Event *arg1, s32 arg2) {
    Vec3f position;

    switch (arg1->type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x53:
        break;
    default:
        return;
    }
    position.x = ((Actor *)arg1)->x_position;
    position.y = ((Actor *)arg1)->y_position + 95.0f;
    position.z = ((Actor *)arg1)->z_position;
    {
        LiquidTrailEmission config;
        LiquidTrailAngles angles;
        u8 scratch[0x24];
        RumbleEffectParams event;

        collision_get_actor_ground(scratch, arg1);
        config.position = position;
        config.countBase = 0xF;
        config.countRange = 0xA;
        angles.yawRange = 0xFF;
        angles.pitchBase = -0x3F;
        angles.yawBase = 0;
        angles.pitchRange = 0x39;
        config.capacityBase = 3;
        config.capacityRange = 2;
        config.lifeBase = 0x46;
        config.lifeRange = 0x16;
        config.alphaBase = 0x9B;
        config.alphaRange = 0x64;
        config.fadeOutStart = 0x10;
        config.fadeOutRate = 0xF;
        config.groundMaterial = 0;
        config.kind = 0;
        config.widthRange = 5.0f;
        config.speedBase = 5.0f;
        config.widthBase = 10.0f;
        config.gravityBase = 0.675f;
        config.gravityRange = 0.231f;
        config.speedRange = 25.1f;
        config.chance = 0.5f;
        liquid_trail_emit(&angles, &config, (s32)scratch, 0xFF, 1);
        event.flags = 1;
        event.timer = random_u32() % 11U + 0x14;
        event.strength = 8;
        event.updateCallback = -1;
        event.viewMask = 1;
        rumble_effect_create(&event, 0, 0xFF, 0);
    }
}
void actor_impact_noop_16(s32 attacker, s32 target, s32 action) {
}
typedef struct Game1C1150TimerState {
    u8 pad0[0x1A0];
    u16 timer;
} Game1C1150TimerState;

typedef struct Game1C1150ActorState {
    u8 pad0[0x127];
    u8 field_127;
    u8 pad128[0x1F4];
    Game1C1150TimerState *timer_state;
} Game1C1150ActorState;

void impact_camera_effect_create(s32, s32, s32);

void impact_create_cheat_effects(s32 arg0, Game1C1150ActorState *arg1, s32 arg2) {
    if ((gPlayerCount == 1) && (arg1->field_127 == 0) &&
        (gCheatFlags & 8) && (arg1->timer_state->timer == 0)) {
        impact_camera_effect_create(arg0, (s32)arg1, arg2);
        arg1->timer_state->timer = 0x4B0;
    }
}
void actor_hide_head(void *);
void impact_create_cheat_effects(s32 arg0, Game1C1150ActorState *arg1, s32 arg2);

void actor_impact_lose_head(s32 arg0, s32 arg1, s32 arg2) {
    actor_hide_head((void *) arg1);
    actor_create_head_loss(arg1, 0xFF, 1);
    impact_create_cheat_effects(0, (Game1C1150ActorState *)arg0, arg1);
}
/* Call context: actor_add_attachment_set: unique active project prototype */
s32 actor_add_attachment_set(void *, s32, s32, s32);

void actor_hide_upper_body(Actor *actor) {
    s32 attachmentSet;
    u8 modelId;

    modelId = actor->id;
    actor->hiddenJoints = (actor->hiddenJoints | 0xFFFE);
    attachmentSet = -1;
    switch (modelId) {                              /* irregular */
    case 0x75:
        attachmentSet = 0x73;
        break;
    case 0x80:
        attachmentSet = 0x72;
        break;
    }
    if (attachmentSet != -1) {
        actor_add_attachment_set(actor, attachmentSet, 0x3F800000, 0);
    }
}
void actor_create_neck_spray(void *, s32, u8);
void actor_burst_into_parts();

/*
 * The shared effect-profile index is used by the guarded actor_create_neck_spray call.
 * The following calls also run when the selector returns unsupported (99).
 */
void actor_burst_upper_body(void *actor) {
    s32 effectProfileIndex;

    effectProfileIndex = actor_get_fragment_effect_profile_index(actor);
    if (effectProfileIndex != 0x63) {
        actor_create_neck_spray(actor, effectProfileIndex, 0);
    }
    actor_burst_into_parts(actor, 1, 1, 1, 1, 1, 0xFF, 1);
    actor_hide_upper_body(actor);
}
void actor_burst_upper_body(void *);

void actor_impact_burst_upper_body(s32 arg0, Actor *arg1, s32 arg2) {
    if (arg1->id == 0x53) {
        actor_impact_wound_spray(arg0, (s32)arg1, arg2);
        return;
    }
    actor_burst_upper_body(arg1);
    impact_create_cheat_effects(1, (Game1C1150ActorState *)arg0, (s32)arg1);
}
void actor_hide_body(u8 *);
void player_die(void *, s32);
void player_explode_held_grenade(void *);

void actor_impact_gib(s32 arg0, void *arg1, s8 *arg2) {
    switch (((Actor *)arg1)->id) {
    case 0x16:
        actor_burst_into_parts(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        actor_hide_body(arg1);
        /* fallthrough */
    case 0x7C:
        if (((Actor *)arg1)->parentIndexPlusOne != 0) {
            s32 index = ((Actor *)arg1)->parentIndexPlusOne - 1;
            Actor *actor = &gActors[index];
            actor->scriptKey = 0xA;
            actor->scriptCommand = 0;
            ((Actor *)arg1)->parentIndexPlusOne = 0;
        }
        return;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x11:
    case 0x14:
    case 0x3B:
    case 0x58:
    case 0x5A:
    case 0x5B:
    case 0x5F:
    case 0x74:
    case 0x75:
    case 0x7A:
    case 0x80:
    case 0x87:
    case 0x88:
    case 0x90:
    case 0x96:
    case 0x98:
    case 0x9C:
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB4:
        actor_burst_into_parts(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        actor_hide_body(arg1);
        player_die(arg1, 6);
        if (((Actor *)arg1)->extension != NULL && ((Actor *)arg1)->extension->grenadeThrowStage != 0) {
            player_explode_held_grenade(arg1);
        }
        break;
    }
}
/* The o32 argument homes at 0x15194FF4 and pointer uses in the entry block
 * establish the arguments. The caller discards the result. */
void actor_start_impact_fire(Actor *, s32, u8); /* CONKER_ABI_DISCARDED_RETURN */

void actor_impact_fire(s32 attacker, s32 owner, s32 arg2) {
    actor_start_impact_fire((Actor *)attacker, owner, 0);
}
/* The o32 argument homes at 0x15194FF4 and pointer uses in the entry block
 * establish the arguments. The caller discards the result. */

void actor_impact_fire_with_damage(s32 attacker, s32 owner, s32 arg2) {
    actor_start_impact_fire((Actor *)attacker, owner, 1);
}
void lava_impact_create_effects(f32 *, void *, u8, s32);

void effect_impact_lava(s32 attacker, Actor *owner, s32 action) {
    u8 ground[0x24];

    if (gMultiplayer != 0) {
        actor_impact_fire_with_damage(attacker, (s32)owner, action);
    } else {
        joint_emitter_create_preset((Game1C1150Event *)owner, 0xB, 0, 1, 0xFF, 1, "effects_impact_lava");
    }
    collision_get_actor_ground(ground, (void *)owner);
    lava_impact_create_effects(&owner->x_position, ground, 0xFF, 1);
}
typedef struct ThrowImpactTarget {
    u8 unk_0[4];
    u8 modelIndex;
} ThrowImpactTarget;

void actor_emit_thrown_pieces(void *, s32, u8, s32);

void actor_impact_throw_pieces(s32 attacker, ThrowImpactTarget *target, s32 action) {
    u8 modelIndex;

    modelIndex = target->modelIndex;
    if ((modelIndex == 0x3E) || (modelIndex == 0xA6)) {
        actor_emit_thrown_pieces(target, attacker, 0xFF, 1);
    }
}
void view_color_flash_create(u8, u8, u8, u8, s16, u8, u8, s32);

void actor_impact_flash_and_gib(s32 arg0, Actor *actor, s32 arg2) {
    struct {
        u32 sp2C;
        u8 pad30[7];
        s8 sp37;
    } locals;

    locals.sp37 = 0;
    if (actor->camera != 0) {
        locals.sp2C = random_u32();
        view_color_flash_create(0xFF, 0xFF, 0xFF, 0xFF,
                      (random_u32() % 11U) + 0x23,
                      actor->camera->viewIndex,
                      0xFF, 1);
    }
    actor_impact_gib(arg0, actor, &locals.sp37);
}
typedef struct Game1C1150Position {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
} Game1C1150Position;

void explosion_create_on_actor();

void actor_impact_explode(s32 arg0, Game1C1150Position *arg1, s32 arg2) {
    f32 position[3];

    position[0] = arg1->x;
    position[1] = arg1->y + 50.0f;
    position[2] = arg1->z;
    explosion_create_on_actor(&position[0], arg1, 1, 0xFF, 1);
    actor_burst_into_parts(arg1, 0, 0, 1, 0, 0, 0xFF, 1);
    actor_hide_body((u8 *)arg1);
    player_die((u8 *)arg1, 6);
}
void *memcpy(void *, const void *, u32);
s32 character_fire_create(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
void actor_stop_particle_lists(void *);

void actor_start_impact_fire(Actor *attacker, s32 owner, u8 dealDamage) {
    s32 result;
    CharacterFireDamage info;
    s32 eventCallback;
    s32 expiredCallback;
    s32 updateCallback;

    actor_stop_particle_lists((void *)owner);
    switch (((Game1C1150Event *)owner)->type) {
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x11:
    case 0x14:
    case 0x16:
    case 0x3B:
    case 0x50:
    case 0x53:
    case 0x58:
    case 0x5A:
    case 0x5F:
    case 0x70:
    case 0x74:
    case 0x75:
    case 0x7A:
    case 0x80:
    case 0x87:
    case 0x88:
    case 0x90:
    case 0x96:
    case 0x98:
    case 0x99:
    case 0x9C:
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB4:
        if (gMultiplayer != 0) {
            info.period = 125;
            info.elapsed = 5;
            if (attacker->id == 0xFF &&
                attacker->owner != 0) {
                info.source = &gActors[attacker->owner - 1];
            } else {
                info.source = attacker;
            }
            if (dealDamage) updateCallback = 0; else updateCallback = -1;
            if (dealDamage) expiredCallback = 0; else expiredCallback = -1;
            if (dealDamage) eventCallback = 1; else eventCallback = 0;
            result = character_fire_create((void *)owner, 0, 250, (s8)updateCallback, (s8)expiredCallback,
                                  8, (u8)eventCallback, (dealDamage ? 12 : 0), 255, 1);
            if (result != 0 && dealDamage) {
                ActorExtension *state;

                memcpy((CharacterFireEffect *)result + 1, &info, sizeof(info));
                state = *(ActorExtension **)(owner + 0x31C);
                if (state != 0) {
                    state->onFire = 1;
                }
            }
        } else {
            character_fire_create((void *)owner, 0, 300, -1, -1, 8, 0, 0, 255, 1);
        }
        break;
    }
}

typedef struct SplitBodyActor {
    s32 state;
    u8 id;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 yVelocity;
    f32 gravity;
    u8 unk_28[0x14];
    f32 xzVelocity;
    f32 yaw;
    u8 unk_44[8];
    f32 animationSpeed;
    u8 unk_50[0x18];
    u8 textureAndBlink[6];
    u8 unk_6E[8];
    u16 moveAngle;
    u8 unk_78[2];
    u16 facingAngle;
    u8 unk_7C[8];
    u16 animationId;
    u8 unk_86[0x16];
    s32 hiddenJoints;
    u8 unk_A0[0x18];
    f32 pitch;
    f32 pitchStep;
    u8 unk_C0[0x38];
    s32 noShoveFlags;
    u8 unk_FC[8];
    u8 stunned;
    u8 unk_105[0x20];
    u8 immune;
    u8 unk_126[0x22];
    f32 rollStep;
    f32 xzScale;
    f32 yScale;
    u8 unk_154[0x76];
    u8 health;
} SplitBodyActor;

u8 *actor_find_free(void);
s32 actor_allocate_animation(u8 *, s32, s32, f32);
void blood_spray_create_for_split_half(u8 *, u8);

void player_split_in_two(SplitBodyActor *player) {
    SplitBodyActor *upperHalf;

    player->health = 0;
    player_die(player, 5);
    actor_hide_upper_body((Actor *)player);
    player->state = 0x28;
    player->xzVelocity = -3.0f;
    player->pitchStep = -10.0f - (f32)(random_u32() % 5U);
    player->rollStep = (f32)(random_u32() % 10U) - 5.0f;
    player->yVelocity = 0.0f;
    player->gravity = 0.0f;
    upperHalf = (SplitBodyActor *)actor_find_free();
    upperHalf->state = 0x28;
    upperHalf->id = player->id;
    upperHalf->immune = 0xFF;
    upperHalf->stunned = 0xFF;
    upperHalf->x = player->x;
    upperHalf->y = player->y;
    upperHalf->z = player->z;
    upperHalf->yaw = player->yaw;
    upperHalf->moveAngle = player->moveAngle;
    upperHalf->facingAngle = player->facingAngle;
    upperHalf->pitch = player->pitch;
    upperHalf->xzScale = player->xzScale;
    upperHalf->yScale = player->yScale;
    upperHalf->xzVelocity = 10.0f;
    upperHalf->pitchStep = (f32)(random_u32() % 5U) + 10.0f;
    upperHalf->rollStep = (f32)(random_u32() % 10U) - 5.0f;
    upperHalf->textureAndBlink[0] = player->textureAndBlink[0];
    upperHalf->textureAndBlink[1] = player->textureAndBlink[1];
    upperHalf->textureAndBlink[2] = player->textureAndBlink[2];
    upperHalf->textureAndBlink[3] = player->textureAndBlink[3];
    upperHalf->textureAndBlink[4] = player->textureAndBlink[4];
    upperHalf->textureAndBlink[5] = player->textureAndBlink[5];
    upperHalf->moveAngle += (f32)(random_u32() % 10922U) - 5461.3335f;
    upperHalf->yaw = (player->moveAngle + 0x4000) * 0.005493164f;
    upperHalf->noShoveFlags = player->noShoveFlags;
    upperHalf->hiddenJoints |= 0x0FFF0000;
    actor_allocate_animation((u8 *)upperHalf, player->animationId, 0, player->animationSpeed);
    blood_spray_create_for_split_half((u8 *)player, 0);
    blood_spray_create_for_split_half((u8 *)upperHalf, 1);
}
void actor_create_hit_effects(void *, void *, void *, s32, u8, s32);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
f32 random_fraction(void);

typedef struct Game1C1150BoundsLocals {
    Vec3f direction;
    Vec3f minimum;
    Vec3f maximum;
} Game1C1150BoundsLocals;

void actor_impact_hit_from_side(Actor *arg0, Actor *arg1, s32 arg2) {
    f32 angle;
    Game1C1150BoundsLocals locals;

    if (arg0 != 0) {
        angle = arg0->yaw - 90.0f;
    } else if (arg1 != 0) {
        angle = arg1->yaw - 90.0f;
    } else {
        angle = random_fraction() * 360.0f;
    }
    math_polar_to_xz(angle * 0.017453292f, 1.0f, &locals.direction.x, &locals.direction.z);
    locals.direction.y = 0.0f;
    locals.maximum.x = arg1->x_position + (locals.direction.x * 20.0f);
    locals.maximum.y = arg1->y_position + 50.0f;
    locals.maximum.z = arg1->z_position + (locals.direction.z * 20.0f);
    locals.minimum.x = arg1->x_position - (locals.direction.x * 20.0f);
    locals.minimum.y = arg1->y_position + 50.0f;
    locals.minimum.z = arg1->z_position - (locals.direction.z * 20.0f);
    actor_create_hit_effects(arg1, &locals.maximum, &locals.minimum, (s32)&locals.direction, 0xFF, 1);
}
/* Call context: bite_blood_burst_create: unique active project prototype */
/* Call context: bite_blood_create: unique active project prototype */
void bite_blood_burst_create(void *, void *);
void *bite_blood_create(void *, u8 *, s16, u8, s32);

void actor_impact_bite_blood(u8 *arg0, s32 arg1, s32 arg2) {
    bite_blood_burst_create(arg0, (void *) arg1);
    bite_blood_create(arg0, (u8 *)arg1, 0x3E8, 0xFF, 0);
}
void actor_impact_burst_dead_player(Actor *attacker, Actor *target, s32 action) {
    if ((target->health == 0) && (target->playerIndex != 0xFF)) {
        actor_burst_into_parts(target, 1, 1, 1, 1, 0, 0xFF, 1);
        actor_hide_body((u8 *)target);
        player_die(target, 6);
    }
    if (attacker->id == 0x47) {
        attacker->health = 0;
    }
}

void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void actor_impact_rumble_view_0(s32 attacker, s32 target, s32 action) {
    RumbleEffectParams packet;

    packet.flags = 1;
    packet.timer = (random_u32() % 11U) + 0x14;
    packet.strength = 8;
    packet.updateCallback = -1;
    packet.viewMask = 1;
    rumble_effect_create(&packet, 0, 0xFF, 0);
}

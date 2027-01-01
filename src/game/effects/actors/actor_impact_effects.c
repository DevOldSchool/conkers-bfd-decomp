#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_impact_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

typedef struct ImpactActorId {
    u8 unk_0[4];
    u8 id;
} ImpactActorId;

void collision_get_actor_ground(void *, void *);
void spark_burst_create(f32 *, u8, s32);
void liquid_wound_spray_create(f32 *, void *, u8, u8, s32);
void liquid_wound_spray_create_small(f32 *, void *, u8, u8, s32);
u32 osGetCount(void);
void zone_check_actor(void *);
s32 zone_test_actor(Actor *, Zone *, s32);

void actor_create_wound_spray(ImpactActorId *actor, u8 small, u8 eventKey, s32 group) {
    f32 pos[3];
    CollisionSurfaceHit hit;
    u8 kind;

    collision_get_actor_ground(&hit, actor);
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
    if (actor->id == 0x6 || actor->id == 0x6 || actor->id == 0x9 || actor->id == 0xC || actor->id == 0xF ||
        actor->id == 0x10 || actor->id == 0x12 || actor->id == 0x17 || actor->id == 0x1B || actor->id == 0x1E ||
        actor->id == 0x28 || actor->id == 0x29 || actor->id == 0x2A || actor->id == 0x2B || actor->id == 0x2C ||
        actor->id == 0x2D || actor->id == 0x2E || actor->id == 0x30 || actor->id == 0x34 || actor->id == 0x38 ||
        actor->id == 0x3A || actor->id == 0x41 || actor->id == 0x42 || actor->id == 0x4B || actor->id == 0x46 ||
        actor->id == 0x47 || actor->id == 0x49 || actor->id == 0x4A || actor->id == 0x4C || actor->id == 0x4D ||
        actor->id == 0x4E || actor->id == 0x4F || actor->id == 0x51 || actor->id == 0x52 || actor->id == 0x55 ||
        actor->id == 0x56 || actor->id == 0x5D || actor->id == 0x60 || actor->id == 0x61 || actor->id == 0x62 ||
        actor->id == 0x63 || actor->id == 0x66 || actor->id == 0x67 || actor->id == 0x6F || actor->id == 0x70 ||
        actor->id == 0x73 || actor->id == 0x77 || actor->id == 0x7B || actor->id == 0x7D || actor->id == 0x7E ||
        actor->id == 0x7F || actor->id == 0x82 || actor->id == 0x83 || actor->id == 0x84 || actor->id == 0x89 ||
        actor->id == 0x8C || actor->id == 0x8E || actor->id == 0x8F || actor->id == 0x91 || actor->id == 0x94 ||
        actor->id == 0x9E || actor->id == 0xA1 || actor->id == 0xA6 || actor->id == 0xAB || actor->id == 0xAC ||
        actor->id == 0xB2 || actor->id == 0xB4 || actor->id == 0xB7 || actor->id == 0xB8 || actor->id == 0xB9) {
        spark_burst_create(pos, eventKey, group);
        return;
    }
    if (actor->id == 0x5 || actor->id == 0x5 || actor->id == 0x7 || actor->id == 0x13 || actor->id == 0x20 ||
        actor->id == 0x23 || actor->id == 0x44 || actor->id == 0x5A || actor->id == 0x5C || actor->id == 0x5E ||
        actor->id == 0x5F || actor->id == 0x6D || actor->id == 0x74 || actor->id == 0x75 || actor->id == 0x78 ||
        actor->id == 0x7A || actor->id == 0x8A || actor->id == 0x8D || actor->id == 0xAD || actor->id == 0xAE ||
        actor->id == 0xAF || actor->id == 0xB1) {
        kind = 1;
    } else if (actor->id == 0x0 || actor->id == 0x1 || actor->id == 0x2 || actor->id == 0x3 || actor->id == 0x4 ||
        actor->id == 0x96 || actor->id == 0x8 || actor->id == 0xA || actor->id == 0x11 || actor->id == 0x14 ||
        actor->id == 0x16 || actor->id == 0x1A || actor->id == 0x21 || actor->id == 0x22 || actor->id == 0x26 ||
        actor->id == 0x27 || actor->id == 0x31 || actor->id == 0x36 || actor->id == 0x3B || actor->id == 0x3E ||
        actor->id == 0x50 || actor->id == 0x53 || actor->id == 0x54 || actor->id == 0x58 || actor->id == 0x5B ||
        actor->id == 0x64 || actor->id == 0x69 || actor->id == 0x71 || actor->id == 0x6B || actor->id == 0x72 ||
        actor->id == 0x76 || actor->id == 0x79 || actor->id == 0x80 || actor->id == 0x86 || actor->id == 0x87 ||
        actor->id == 0x88 || actor->id == 0x90 || actor->id == 0x97 || actor->id == 0x98 || actor->id == 0x9A ||
        actor->id == 0x9B || actor->id == 0x9C || actor->id == 0x9D || actor->id == 0x9F || actor->id == 0xA0 ||
        actor->id == 0xA2 || actor->id == 0xA4 || actor->id == 0xA5 || actor->id == 0xA7 || actor->id == 0xB0 ||
        actor->id == 0xB3 || actor->id == 0xB5 || actor->id == 0xB6) {
        kind = 0;
    } else if (actor->id == 0x25 || actor->id == 0x25 || actor->id == 0x92 || actor->id == 0x95) {
        kind = 2;
    } else if (actor->id == 0x3F) {
        kind = 6;
    } else if (actor->id == 0x93) {
        kind = 5;
    } else {
        return;
    }
    if (small != 0) {
        liquid_wound_spray_create_small(pos, &hit, kind, eventKey, group);
    } else {
        liquid_wound_spray_create(pos, &hit, kind, eventKey, group);
    }
}



void actor_impact_wound_spray(s32 attacker, s32 victim, s32 outAction) {
    actor_create_wound_spray((ImpactActorId *)victim, 0, 0xFF, 1);
}
void actor_impact_wound_spray_small(s32 attacker, s32 victim, s32 outAction) {
    actor_create_wound_spray((ImpactActorId *)victim, 1, 0xFF, 1);
}

void *joint_emitter_create_preset(ImpactActorId *, s16, s16, u8, u8, s32, const void *);

void effect_impact_lava_boulder(void *attacker, ImpactActorId *owner, s32 outAction) {
    switch (owner->id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            joint_emitter_create_preset(owner, 0xA, 0, 1, 0xFF, 1, "effects_impact_lavaboulder");
            break;
    }
}

void effect_impact_fire_imp(void *attacker, ImpactActorId *owner, s32 outAction) {
    switch (owner->id) {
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
    CollisionSurfaceHit scratch;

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
    collision_get_actor_ground(&scratch, target);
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
                   (s32)&scratch, 0xFF, 1);
}
extern void actor_create_paired_mist_sprays(s32 arg0, s16 arg1, s32 arg2, s32 arg3);

void actor_impact_attacker_blood_sprays(s32 attacker, s32 victim, s32 outAction) {
    actor_create_paired_mist_sprays(attacker, 0x1F4, 0xFF, 1);
    actor_impact_create_drip_and_trails(attacker, (Actor *)victim);
}

s32 actor_get_fragment_effect_profile_index(void *);

void actor_impact_blood_ahead(void *attacker, u8 *victim, s32 outAction) {
    Vec3f position;
    s16 angle;
    LiquidTrailEmission config;
    LiquidTrailAngles angles;

    angle = (((Actor *)attacker)->facingAngle >> 8) - 0x40;
    position.x = ((Actor *)victim)->x_position;
    position.y = (f32)((f64)((Actor *)victim)->y_position + 270.0);
    position.z = ((Actor *)victim)->z_position;
    {
        CollisionSurfaceHit scratch;
        s32 slot;
        s32 kind;

        collision_get_actor_ground(&scratch, victim);
        slot = actor_get_fragment_effect_profile_index(victim);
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
                liquid_trail_emit(&angles, &config, (s32)&scratch, 0xFF, 1);
                actor_create_profile_drip(victim, 0xFF, 1);
            }
        }
    }
}
void bite_blood_burst_create(void *, void *);
void *bite_blood_create(void *, u8 *, s16, u8, s32); /* extern */
void *actor_create_bite_drip();

void actor_impact_start_bite_blood(u8 *attacker, ImpactActorId *victim, s8 *outAction) {
    bite_blood_burst_create(attacker, victim);
    bite_blood_create(attacker, (u8 *)victim, 0x3E8, 0xFF, 0);
    switch (victim->id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            actor_create_bite_drip(victim, 0xFF, 1);
            break;
    }
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void actor_impact_blood_burst(s32 attacker, ImpactActorId *victim, s32 outAction) {
    Vec3f position;

    switch (victim->id) {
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
    position.x = ((Actor *)victim)->x_position;
    position.y = ((Actor *)victim)->y_position + 95.0f;
    position.z = ((Actor *)victim)->z_position;
    {
        LiquidTrailEmission config;
        LiquidTrailAngles angles;
        CollisionSurfaceHit scratch;
        RumbleEffectParams event;

        collision_get_actor_ground(&scratch, victim);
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
        liquid_trail_emit(&angles, &config, (s32)&scratch, 0xFF, 1);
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

void actor_impact_lose_head(s32 attacker, s32 victim, s32 outAction) {
    actor_hide_head((void *) victim);
    actor_create_head_loss(victim, 0xFF, 1);
    impact_create_cheat_effects(0, (Game1C1150ActorState *)attacker, victim);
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

void actor_impact_burst_upper_body(s32 attacker, Actor *victim, s32 outAction) {
    if (victim->id == 0x53) {
        actor_impact_wound_spray(attacker, (s32)victim, outAction);
        return;
    }
    actor_burst_upper_body(victim);
    impact_create_cheat_effects(1, (Game1C1150ActorState *)attacker, (s32)victim);
}
void actor_hide_body(u8 *);
void player_die(void *, s32);
void player_explode_held_grenade(void *);

void actor_impact_gib(s32 attacker, void *victim, s8 *outAction) {
    switch (((Actor *)victim)->id) {
    case 0x16:
        actor_burst_into_parts(victim, 1, 1, 1, 1, 0, 0xFF, 1);
        actor_hide_body(victim);
        /* fallthrough */
    case 0x7C:
        if (((Actor *)victim)->parentIndexPlusOne != 0) {
            s32 index = ((Actor *)victim)->parentIndexPlusOne - 1;
            Actor *actor = &gActors[index];
            actor->scriptKey = 0xA;
            actor->scriptCommand = 0;
            ((Actor *)victim)->parentIndexPlusOne = 0;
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
        actor_burst_into_parts(victim, 1, 1, 1, 1, 0, 0xFF, 1);
        actor_hide_body(victim);
        player_die(victim, 6);
        if (((Actor *)victim)->extension != NULL && ((Actor *)victim)->extension->grenadeThrowStage != 0) {
            player_explode_held_grenade(victim);
        }
        break;
    }
}
/* The o32 argument homes at 0x15194FF4 and pointer uses in the entry block
 * establish the arguments. The caller discards the result. */
void actor_start_impact_fire(Actor *, s32, u8); /* CONKER_ABI_DISCARDED_RETURN */

void actor_impact_fire(s32 attacker, s32 owner, s32 outAction) {
    actor_start_impact_fire((Actor *)attacker, owner, 0);
}
/* The o32 argument homes at 0x15194FF4 and pointer uses in the entry block
 * establish the arguments. The caller discards the result. */

void actor_impact_fire_with_damage(s32 attacker, s32 owner, s32 outAction) {
    actor_start_impact_fire((Actor *)attacker, owner, 1);
}
void lava_impact_create_effects(f32 *, void *, u8, s32);

void effect_impact_lava(s32 attacker, Actor *owner, s32 action) {
    CollisionSurfaceHit ground;

    if (gMultiplayer != 0) {
        actor_impact_fire_with_damage(attacker, (s32)owner, action);
    } else {
        joint_emitter_create_preset((ImpactActorId *)owner, 0xB, 0, 1, 0xFF, 1, "effects_impact_lava");
    }
    collision_get_actor_ground(&ground, owner);
    lava_impact_create_effects(&owner->x_position, &ground, 0xFF, 1);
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

void actor_impact_flash_and_gib(s32 attacker, Actor *actor, s32 outAction) {
    struct {
        u32 unusedRoll;
        u8 unk_4[7];
        s8 gibAction;
    } locals;

    locals.gibAction = 0;
    if (actor->camera != 0) {
        locals.unusedRoll = random_u32();
        view_color_flash_create(0xFF, 0xFF, 0xFF, 0xFF,
                      (random_u32() % 11U) + 0x23,
                      actor->camera->viewIndex,
                      0xFF, 1);
    }
    actor_impact_gib(attacker, actor, &locals.gibAction);
}
typedef struct ImpactExplosionActor {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
} ImpactExplosionActor;

void explosion_create_on_actor();

void actor_impact_explode(s32 attacker, ImpactExplosionActor *victim, s32 outAction) {
    f32 position[3];

    position[0] = victim->x;
    position[1] = victim->y + 50.0f;
    position[2] = victim->z;
    explosion_create_on_actor(&position[0], victim, 1, 0xFF, 1);
    actor_burst_into_parts(victim, 0, 0, 1, 0, 0, 0xFF, 1);
    actor_hide_body((u8 *)victim);
    player_die((u8 *)victim, 6);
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
    switch (((ImpactActorId *)owner)->id) {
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

void actor_impact_hit_from_side(Actor *attacker, Actor *victim, s32 outAction) {
    f32 angle;
    Game1C1150BoundsLocals locals;

    if (attacker != 0) {
        angle = attacker->yaw - 90.0f;
    } else if (victim != 0) {
        angle = victim->yaw - 90.0f;
    } else {
        angle = random_fraction() * 360.0f;
    }
    math_polar_to_xz(angle * 0.017453292f, 1.0f, &locals.direction.x, &locals.direction.z);
    locals.direction.y = 0.0f;
    locals.maximum.x = victim->x_position + (locals.direction.x * 20.0f);
    locals.maximum.y = victim->y_position + 50.0f;
    locals.maximum.z = victim->z_position + (locals.direction.z * 20.0f);
    locals.minimum.x = victim->x_position - (locals.direction.x * 20.0f);
    locals.minimum.y = victim->y_position + 50.0f;
    locals.minimum.z = victim->z_position - (locals.direction.z * 20.0f);
    actor_create_hit_effects(victim, &locals.maximum, &locals.minimum, (s32)&locals.direction, 0xFF, 1);
}
/* Call context: bite_blood_burst_create: unique active project prototype */
/* Call context: bite_blood_create: unique active project prototype */
void bite_blood_burst_create(void *, void *);
void *bite_blood_create(void *, u8 *, s16, u8, s32);

void actor_impact_bite_blood(u8 *attacker, s32 victim, s32 outAction) {
    bite_blood_burst_create(attacker, (void *) victim);
    bite_blood_create(attacker, (u8 *)victim, 0x3E8, 0xFF, 0);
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

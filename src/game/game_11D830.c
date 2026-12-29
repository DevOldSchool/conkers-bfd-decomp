#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_11D830.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

typedef struct LightningFlareParent {
    u8 unk_0[0x138];
    s32 flare;
} LightningFlareParent;

typedef struct LightningFlareObject {
    u8 unk_0[0x178];
    LightningFlareParent *parent;
} LightningFlareObject;

typedef struct LightningLightParent {
    u8 unk_0[0x13C];
    s32 light;
} LightningLightParent;

typedef struct LightningLightObject {
    LightEffect light;
    LightningLightParent *parent;
} LightningLightObject;

LightningFlareParent *lightning_beam_flare_unlink(LightningFlareObject *flare) {
    LightningFlareParent *parent = flare->parent;

    parent->flare = 0;
    return parent;
}
LightningLightParent *lightning_beam_light_unlink(LightningLightObject *arg0);

void lightning_beam_light_free_later(LightEffect *light) {
    lightning_beam_light_unlink((LightningLightObject *)light);
    light_effect_free_later(light);
}
void lightning_beam_light_free(LightEffect *light) {
    lightning_beam_light_unlink((LightningLightObject *)light);
    light_effect_free(light);
}
LightningLightParent *lightning_beam_light_unlink(LightningLightObject *light) {
    LightningLightParent *parent = light->parent;

    parent->light = 0;
    return parent;
}
typedef struct Game11D830Motion {
    u32 seed;
    f32 values[2];
} Game11D830Motion;

f32 random_fraction(void);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void *muzzle_flash_create(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 actor_fire_side_bullet(Actor *arg0, u8 arg1, u8 arg2, s32 group) {
    s32 result;
    Vec3f position;
    Vec3f direction;

    if (arg0 == NULL) {
        return 0;
    }
    if (arg1 >= 2) {
        return 0;
    }
    if (arg0->jointMatrices == NULL) {
        return 0;
    }
    if (arg0->unk2EC < 90) {
        return 0;
    }
    {
        f32 *inputs[2];
        f32 *outputs[2];

        inputs[0] = &D_800A1640[arg1].x;
        inputs[1] = &D_800A1658[arg1].x;
        outputs[0] = &position.x;
        outputs[1] = &direction.x;
        matrix_transform_offsets(inputs, outputs, (s32)&arg0->jointMatrices[D_800A1670[arg1]], 2);
    }
    direction.x -= position.x;
    direction.y -= position.y;
    direction.z -= position.z;
    {
        LightSettings light;

        result = (s32)bullet_create(&position, &direction, 0, NULL, 0, 0,
                                    150.0f, 0.006666667f, random_fraction() * 19.0f + 38.0f,
                                    random_fraction() * 363.0f + 149.0f, 50.0f,
                                    random_u32() % 1U + 0xFF,
                                    (u8 *)arg0, 1, 1, 0, 8, 0, 1, 0, 0xA0038, 0.0f,
                                    255, -1, 0, arg2, group);
        {
            s32 lightPosition[3];
            f32 values[2];

            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 5U + 4;
            light.callbackSet = 0;
            lightPosition[0] = position.x;
            lightPosition[1] = position.y;
            lightPosition[2] = position.z;
            light_effect_create(&light, lightPosition, random_u32() % 51U + 80,
                          255, 255, 255, 255, 0, 0, arg2, group);
            values[1] = (random_fraction() * 1906.0f + 969.0f) * 0.001f;
            values[0] = (random_fraction() * 911.0f + 628.0f) * 0.1f;
            muzzle_flash_create((s32)arg0, D_800A1670[arg1], &D_800A1640[arg1], &D_800A1658[arg1], values,
                          random_u32() % 3U + 8, random_u32() % 1U + 0xFF,
                          random_fraction() * 2000.0f + 2000.0f,
                          (s32)&position, 255, 0, -1, arg2, group);
        }
    }
    return result;
}

/* Call context: effect_destroy: unique active declaration in the allowed source */

void lightning_beam_bolt_event(LightningBoltHandle *bolt, EffectEvent *event, u8 kind) {
    s32 first;
    s32 subject;
    EffectOwner *owner;

    owner = bolt->attachment;
    if (kind == 0) {
        subject = event->subject.address;
        if ((subject == (s32)owner->actor) || (event->unk_04.key == owner->actorKey)) {
            effect_destroy(bolt);
        }
    } else if (kind == 0x2D) {
        first = event->subject.address;
        if (first == (s32)owner->actor) {
            owner->actor = event->unk_04.actor;
            owner->actorKey = event->unk_09;
            return;
        }
        if ((s32)owner->actor == event->unk_04.address) {
            owner->actor = (Actor *)first;
            owner->actorKey = event->unk_08;
        }
    }
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void lightning_beam_flare_event(FlareBeamEffect *flare, EffectEvent *event, u8 kind) {
    EffectOwner *owner;
    s32 first;

    owner = (EffectOwner *)(flare + 1);
    if (kind == 0) {
        first = event->subject.address;
        if ((first == (s32)owner->actor) || (event->unk_04.key == owner->actorKey)) {
            effect_destroy(flare);
        }
    } else if (kind == 0x2D) {
        if ((s32)owner->actor == event->subject.address) {
            owner->actor = (Actor *)event->unk_04.address;
            owner->actorKey = event->unk_09;
        } else if ((s32)owner->actor == event->unk_04.address) {
            owner->actor = (Actor *)event->subject.address;
            owner->actorKey = event->unk_08;
        }
    }
}
void actor_start_effect_dual_lights(Actor *actor) {
    light_effect_create_at_joint(actor, 0x25, &gStartLightJoint37Offset, 2, 0x12C, 4, 0, 0xFF,
                  0, 0xFF, 0, -1, 0, 0, 0xFF, 1);
    light_effect_create_at_joint(actor, 2, &gStartLightJoint2Offset, 2, 0x12C, 0xD, 0xFF, 0xFF,
                  0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

void colored_trail_emit(Game152B38Config *, u8, s32, void *);

void lightning_beam_emit_trails(void *position) {
    Game152B38Config packet;

    packet.countBase = 9;
    packet.countRange = 6;
    packet.position = *(Vec3f *)position;
    packet.sizeBase = 14.88f;
    packet.sizeRange = 14.88f;
    packet.spreadBase = -1.353f;
    packet.spreadRange = 0.71800005f;
    packet.speedBase = 39.0f;
    packet.speedRange = 35.0f;
    packet.yawBase = 0;
    packet.yawRange = 0xFF;
    packet.pitchBase = -0x1F;
    packet.pitchRange = 0x50;
    packet.burstBase = 3;
    packet.burstRange = 4;
    packet.lifeBase = 0x14;
    packet.lifeRange = 0x1E;
    packet.kind = 1;
    packet.unk_42 = 4;
    packet.unk_43 = 2;
    packet.unk_44 = 3;
    packet.colorBase[0] = 0xFF;
    packet.colorBase[1] = 0xFF;
    packet.colorBase[2] = 0xFF;
    packet.colorBase[3] = 0xFF;
    packet.colorRange[0] = 0;
    packet.colorRange[1] = 0;
    packet.colorRange[2] = 0;
    packet.colorRange[3] = 0;
    packet.fadeBase[0] = 0xFF;
    packet.fadeBase[1] = 0xFF;
    packet.fadeBase[2] = 0xFF;
    packet.fadeBase[3] = 0xFF;
    packet.fadeRange[0] = 0;
    packet.fadeRange[1] = 0;
    packet.fadeRange[2] = 0;
    packet.fadeRange[3] = 0;
    packet.unk_55 = 0xFF;
    packet.unk_56 = 0;
    packet.unk_57 = 3;
    packet.unk_58 = 0x24;
    packet.flags = 0x200005;
    packet.mode = 0x60600;
    packet.duration = 8;
    packet.period = 0x1F;
    packet.repeat = 1;
    packet.unk_6A = 0;
    packet.scale = 1.0f;
    packet.unk_70 = -1;
    packet.unk_71 = 0;
    packet.unk_72 = -1;
    packet.unk_73 = -1;
    colored_trail_emit(&packet, 0xFF, 1, position);
}
/* Payload of the sprites that actor_create_glow makes; it begins like an EffectOwner. */
typedef struct Game11D830SpawnTail {
    Actor *actor;
    u8 actorKey;
    u8 pad5[3];
    f32 x;
    f32 y;
    f32 z;
} Game11D830SpawnTail;

f32 random_fraction(void);
void *memcpy(void *, const void *, u32);

void actor_create_glow(Actor *actor) {
    SpriteEffectParams packet;
    Game11D830SpawnTail tail;
    SpriteEffect *result;
    s32 flags2;
    s32 flags1;

    packet.texture = 0x2B;
    packet.modes = 0x4403;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0x70600;
    packet.timer = 0x12C;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0xFF;
    packet.green2 = 0xD9;
    packet.blue2 = 0xA0;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.halfHeight = 250.0f;
    packet.halfWidth = 250.0f;
    packet.position.x = actor->x_position;
    packet.position.y = actor->y_position;
    packet.position.z = actor->z_position;
    packet.offset = gVectorZero;
    packet.velocity = gVectorZero;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.unk_22 = 1;
    packet.gravity = 0.0f;
    packet.unk_24 = 1.0f;
    if (random_u32() & 1) {
        flags1 = 0x40;
    } else {
        flags1 = 0;
    }
    if (random_u32() & 1) {
        flags2 = 0x80;
    } else {
        flags2 = 0;
    }
    packet.flags = flags2 | flags1 | 0x8000 | 0x4000 | 0x40000;
    packet.unk_60 = 6;
    packet.unk_61 = 6;
    packet.updateCallback = 0x25;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0xA;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0;
    tail.actor = actor;
    packet.maxSize = 10000.0f;
    tail.actorKey = actor->unique_id;
    tail.x = 2.0f * random_fraction() * 3.1415927f;
    tail.y = 2.0f * random_fraction() * 3.1415927f;
    tail.z = 2.0f * random_fraction() * 3.1415927f;
    result = sprite_effect_create_with_ground(&packet, 1, 0, 0x14, 0xFF, 1);
    if (result != 0) {
        memcpy(result + 1, &tail, 0x14);
    }
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_150F0E48(SpriteEffect *arg0, s32 arg1) {
    Game11D830SpawnTail *tail = (Game11D830SpawnTail *)(arg0 + 1);
    Actor *actor = tail->actor;

    if (actor->unique_id != tail->actorKey) {
        return 0;
    }
    arg0->position.x = actor->x_position;
    arg0->position.y = actor->y_position;
    arg0->position.z = actor->z_position;
    tail->x += 0.263f * gFrameTimeStep;
    tail->y += 0.303f * gFrameTimeStep;
    tail->z += 0.25f * gFrameTimeStep;
    tail->x = math_wrap_two_pi(tail->x);
    tail->y = math_wrap_two_pi(tail->y);
    tail->z = math_wrap_two_pi(tail->z);
    arg0->halfWidth = sinf(tail->x) * 243.0f + 780.0f;
    arg0->halfHeight = sinf(tail->y) * 243.0f + 780.0f;
    arg0->alpha = sinf(tail->z) * 50.0f + 200.0f;
    return 1;
}

void func_150F1020(SpriteEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    Game11D830SpawnTail *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (Game11D830SpawnTail *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            Game11D830SpawnTail *dst = temp_v0;

            dst->actor = (Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if ((temp_t6 == 0) || (temp_t6 == 0x43)) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    }
}
void *memcpy(void *, const void *, u32);

/* Payload of the timed effect that actor_mist_trail_create makes. */
typedef struct Game11D830SpawnPacket {
    Actor *actor;
    u8 actorKey;
    u8 pad5[3];
    f32 field_8;            // sprites due but not made yet
    Vec3f position;         // the actor's, as of the last update
} Game11D830SpawnPacket;

void actor_mist_trail_create(Actor *actor) {
    Game11D830SpawnPacket packet;
    TimedEffect *temp_v0;

    packet.actor = actor;
    packet.actorKey = actor->unique_id;
    packet.field_8 = 0.0f;
    packet.position.x = actor->x_position;
    packet.position.y = actor->y_position;
    packet.position.z = actor->z_position;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x4C, -1, 0, 0x3A, 0x18, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0x18);
    }
}

typedef struct Game11D830SparkTail {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
    f32 field_4;
    f32 field_8;
    f32 field_C;
} Game11D830SparkTail;

void actor_mist_trail_update(TimedEffect *arg0) {
    Game11D830SpawnPacket *state;
    Actor *target;
    Vec3f old;
    f32 dx;
    f32 dy;
    f32 dz;
    SpriteEffectParams packet;

    target = ((Game11D830SpawnPacket *)(arg0 + 1))->actor;
    old = ((Game11D830SpawnPacket *)(arg0 + 1))->position;
    state = (Game11D830SpawnPacket *)(arg0 + 1);
    if (target->interaction_state == 0 || target->unique_id != state->actorKey) {
        arg0->timer = -1;
        return;
    }
    state->position.x = target->x_position;
    state->position.y = target->y_position;
    state->position.z = target->z_position;
    dx = state->position.x - old.x;
    dy = state->position.y - old.y;
    dz = state->position.z - old.z;
    state->field_8 += (0.109000005f + random_fraction() * 0.284f) * gFrameTimeStep;
    if (state->field_8 > 1.0f) {
        Game11D830SparkTail tail;
        s32 flags2;
        s32 flags1;

        tail.field_C = 0.986372f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x23;
        packet.fadeRate = 7;
        packet.flags = 0x90DE07;
        packet.unk_60 = 8;
        packet.unk_61 = 6;
        packet.updateCallback = 0x20;
        packet.expiredCallback = -1;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.unk_22 = 0x23;
        packet.red = 0xDD;
        packet.green = 0xD3;
        packet.blue = 0xCD;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x57;
        packet.green2 = 0x55;
        packet.blue2 = 0x5A;
        packet.intensity = 0xFF;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.unk_24 = 1.029834f;
        do {
            f32 t;
            SpriteEffect *result;

            t = random_fraction();
            {
                Vec3f *pos = &packet.position;
                pos->x = dx * t + old.x;
                pos->y = dy * t + old.y;
                pos->z = dz * t + old.z;
            }
            packet.velocity.x = dx * gFrameTimeStepInverse * 0.333f;
            packet.velocity.y = dy * gFrameTimeStepInverse * 0.333f;
            packet.velocity.z = dz * gFrameTimeStepInverse * 0.333f;
            tail.field_0 = random_u32() & 0xFF;
            tail.field_1 = (u8)(random_u32() & 0xFF);
            tail.field_2 = random_u32() % 5 + 4;
            tail.field_3 = random_u32() % 5 + 4;
            tail.field_4 = random_fraction() * 39.0f;
            tail.field_8 = random_fraction() * 39.0f;
            packet.gravity = random_fraction() * 0.514f + 0.656f;
            packet.flags &= ~0xC0;
            if (random_u32() & 1) {
                flags2 = 0x80;
            } else {
                flags2 = 0;
            }
            if (random_u32() & 1) {
                flags1 = 0x40;
            } else {
                flags1 = 0;
            }
            packet.flags |= flags1 | flags2;
            packet.alpha = random_u32() % 71 + 0x50;
            packet.timer = random_u32() % 31 + 0x3C;
            packet.halfWidth = packet.halfHeight = random_fraction() * 514.0f + 404.0f;
            result = sprite_effect_create_with_ground(&packet, 1, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &tail, 0x10);
            }
            state->field_8 -= 1.0f;
        } while (state->field_8 > 1.0f);
    }
}
void effect_forward_owner_event(s32, u8, s32, s32, s32);

void actor_mist_trail_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *temp_a2;
    s32 word;

    temp_a2 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x43) {
        if ((word = arg1->subject.address) == (s32)temp_a2->actor) {
            goto hit;
        }
        if (arg1->unk_04.key == temp_a2->actorKey) {
        hit:
            effect_destroy(arg0);
        }
    } else {
        effect_forward_owner_event((s32) arg1, arg2, (s32) temp_a2, (s32) &temp_a2->actorKey, (s32) arg0);
    }
}
/* The start of the payload with callbackSet 0x15, compared as a number. */
typedef struct Game11D830LightOwner {
    s32 subject;
    u8 key;
} Game11D830LightOwner;

void func_150F1684(LightEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 word;
    Game11D830LightOwner *temp_v1;

    temp_v1 = (Game11D830LightOwner *)(arg0 + 1);
    if ((arg2 == 0x43) && (((word = arg1->subject.address) == temp_v1->subject) || (arg1->unk_04.key == temp_v1->key))) {
        effect_destroy(arg0);
    }
}
void *muzzle_flash_create(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150F16DC(Actor *actor, u8 arg1, u8 arg2, u8 arg3, s32 group) {
    f32 position[3];
    u8 variant;

    if (actor == NULL) {
        return;
    }
    if (arg2 >= 4) {
        return;
    }
    if (arg1 >= 2) {
        return;
    }
    if (actor->id == 0x23) {
        variant = 1;
    } else {
        Game11D830Flags flags = D_800A1810;

        if (actor->hiddenParts & flags.bytes[arg1]) {
            return;
        }
        variant = 0;
    }
    if (actor->jointMatrices == NULL) {
        return;
    }
    {
        f32 *inputs[1];
        f32 *outputs[1];

        inputs[0] = &D_800A168C[variant][arg2][arg1].x;
        outputs[0] = position;
        matrix_transform_offsets(inputs, outputs, (s32)&actor->jointMatrices[D_800A180C[variant][arg1]], 1);
    }
    {
        LightSettings light;
        s32 lightPosition[3];
        Game11D830Motion motion;
        f32 angle;
        u32 random;

        light.flags = 3;
        light.updateCallback = -1;
        light.timer = random_u32() % 5U + 4;
        light.callbackSet = 0;
        lightPosition[0] = position[0];
        lightPosition[1] = position[1];
        lightPosition[2] = position[2];
        // RULE-EXCEPTION: reuse, random holds the light radius before the lifetime roll; an inline radius call or a separate radius local moves the spills at 0x150F17E8 (sw v1,0x48(sp) / sw v0,0x4C(sp)) one word down (16-41)
        random = random_u32() % 51U + 0x50;
        light_effect_create(&light, lightPosition, random,
                      255, 255, 255, 255, 0, 0, arg3, group);

        motion.values[1] = (random_fraction() * 701.0f + 1925.0f) * 0.001f;
        motion.values[0] = (random_fraction() * 1155.0f + 1526.0f) * 0.1f;
        random = random_u32();
        motion.seed = random_u32();
        angle = random_fraction();
        muzzle_flash_create((s32)actor, D_800A180C[variant][arg1], &D_800A168C[variant][arg2][arg1],
                      &D_800A174C[variant][arg2][arg1],
                      motion.values, random % 6U + 8, 255,
                      angle * 1877.0f + 2414.0f,
                      (s32)position, 255, 0, -1, arg3, group);
    }
}
typedef struct ModelScaleSteps {
    u16 value[3];
} ModelScaleSteps;

f32 cosf(f32);
/* This unit's .data section, 0x80088B00-0x80088B06 plus end-of-object padding
 * to 0x80088B10 (partial: the byte at 0x80088B10 stays outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
ModelScaleSteps gModel7BScaleSteps = { { 720, 2000, 3000 } };

/* The three kinds and their scales that func_150F1D10 gives to model_effect_emit_each, then the two kinds and
 * their scales it gives to model_effect_emit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800A18C0[3] = { 189, 190, 191 };
const f32 D_800A18CC[3] = { 1.0f, 1.0f, 1.0f };
const s32 D_800A18D8[2] = { 45, 46 };
const f32 D_800A18E0[2] = { 1.0f, 1.0f };

void model_7b_scale_joint_62(Actor *actor) {
    s32 i;
    ModelScaleSteps steps;
    s32 j;
    s32 index;
    s32 flags;
    f32 *row;
    f32 (*base)[4][4];
    f32 scale;
    s16 *angle;
    s32 step;

    steps = gModel7BScaleSteps;
    index = 0;
    flags = actor->unk2E4.w;
    if ((flags & 3) == 3) {
        index = 1;
    }
    if ((flags & 0xC) == 0xC) {
        index = 2;
    }
    angle = &gModelAnimationState.scaleAngle;
    step = steps.value[index];
    *angle += step * gFrameTicks;
    scale = ((cosf((f32)*angle * 0.0000958738f) + 1.0f)
             * 0.5f * 0.35000002f) + 0.9f;
    base = actor->jointMatrices;
    for (i = 0, row = base[0x3E][0]; i != 3; i++, row += 4) {
        for (j = 0; j != 3; j++) {
            row[j] *= scale;
        }
    }
}

GameCommand *model_7b_append_joint_angles(GameCommand *commands, s32 actorIndex) {
    s32 decreasing;
    s32 increment;
    s32 value;
    s32 i;

    if (*(u16 *)((u8 *)&gFirstActorAnimationId + actorIndex * 0x32C) == 0x21) {
        decreasing = 1;
    } else {
        decreasing = 0;
    }
    increment = gFrameTicks * 0x222;
    if (decreasing != 0) {
        value = gModelAnimationState.jointAngle - increment;
        if ((f32)value > -6553.6f) {
            gModelAnimationState.jointAngle = value;
        } else {
            gModelAnimationState.jointAngle = -0x1999;
        }
    } else {
        value = gModelAnimationState.jointAngle + increment;
        if ((f32)value < 5461.3335f) {
            gModelAnimationState.jointAngle = value;
        } else {
            gModelAnimationState.jointAngle = 0x1555;
        }
    }
    for (i = 0; i < 6; i++) {
        commands->opcode = i * 6 + 0xB2;
        commands->value = gModelAnimationState.jointAngle;
        commands++;
    }
    return commands;
}
void model_7b_update_textures(Actor *actor) {
    if (actor->animationId.uh == 0x14) {
        actor->textureIndex[0] = 0x1B;
    } else {
        actor->textureIndex[0] = 0xC;
    }
    actor->textureIndex[1] = 0x13;
    if ((actor->unk2E4.w & 3) == 3) {
        actor->textureIndex[1] = 0x14;
    }
    if ((actor->unk2E4.w & 0xC) == 0xC) {
        actor->textureIndex[1] = 0x17;
    }
}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void model_effect_emit(Game152190Config *, const void *, const void *, u32, f32, u8, u8, s32);
void model_effect_emit_each(Game15080CConfig *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);
void explosion_sparks_create(void *, u8, s32);

typedef struct GameF1D10Actor {
    u8 unk_0[0x14];
    Vec3f position;
    u8 unk_20[0x12C];
    f32 unk_14C;
    f32 unk_150;
} GameF1D10Actor;

void func_150F1D10(GameF1D10Actor *arg0, u8 arg1, s32 group) {
    Vec3f position;
    f32 scale;

    if (arg0 != NULL) {
        position.x = arg0->position.x;
        position.y = arg0->position.y + 20.0f;
        position.z = arg0->position.z;
        scale = (arg0->unk_14C + arg0->unk_150) * 0.5f;
        explosion_rumble_create(&position, 506.0f, 1013.0f, 0.0009871669f, 15, 20, arg1, group);
        explosion_shake_views(&position, 506.0f, 1013.0f, 0.0009871669f, 5, arg1, group);
        explosion_sparks_create(&position, arg1, group);
        sound_play((random_u32() & 8) + 0x2B6, 0x7FFF, 0, 0, 0,
                     (s32)position.x, (s32)position.y, (s32)position.z, 4000, 6000);
        explosion_light_create(&position.x, arg1, group);
        model_effect_create_expanding(&position, random_fraction() * 4.0f + 12.0f, 1.6409999f,
                     (f32)(random_u32() % 56U + 200), 0.0f, arg1, group);
        {
            Game15080CConfig first;

            first.countBase = 3;
            first.countRange = 0;
            first.position = position;
            first.speedBase = 30.0f;
            first.speedRange = 20.0f;
            first.gravityBase = -1.8550001f;
            first.gravityRange = 0.698f;
            first.yawBase = 0;
            first.yawRange = 255;
            first.pitchBase = -0x40;
            first.pitchRange = 0x2C;
            first.lifeBase = 60;
            first.lifeRange = 20;
            // RULE-EXCEPTION: * 1, the reference multiplies by 1.0 (0x150F1F4C lui $at,0x3F80; 0x150F1F5C mul.s $ft5,$ft4,$fv1); 1.0f * scale folds away and scores 1863
            first.sizeBase = 1 * scale;
            // RULE-EXCEPTION: * 0, the reference multiplies by zero (0x150F1F58 mtc1 $zero,$ft0; 0x150F1F68 mul.s $ft1,$ft0,$fv1); 0.0f * scale folds away and scores 1492
            first.sizeRange = 0 * scale;
            first.chance = 0.0f;
            first.unk_40 = 12;
            first.spinRange = 8.990001f;
            model_effect_emit_each(&first, D_800A18C0, D_800A18CC, 3, NULL, 0, 0, 1, -1, NULL, 0.0f, 0, 0, arg1, group);
        }
        {
            Game152190Config second;

            second.countBase = 5;
            second.countRange = 3;
            second.position = position;
            second.speedBase = 25.0f;
            second.speedRange = 15.0f;
            second.yawBase = 0;
            second.yawRange = 255;
            second.pitchBase = -0x40;
            second.pitchRange = 30;
            second.lifeBase = 70;
            second.lifeRange = 20;
            second.gravityBase = -1.2390001f;
            second.gravityRange = 0.37600002f;
            second.sizeBase = 0.503f;
            second.sizeRange = 0.256f;
            second.spinRange = 13.933001f;
            model_effect_emit(&second, D_800A18D8, D_800A18E0, 2, 0.0f, 0, arg1, group);
        }
    }
}

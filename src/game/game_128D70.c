#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_128D70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct Game128D70Target {
    u8 side;
    Camera *player;
} Game128D70Target;

s32 *actor_find_rider(s32);
f32 random_fraction(void);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void vec3f_cross(void *, void *, void *);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8,
                    u8, s8, s32, f32, u8, s8, s32, u8, s32);
void *muzzle_flash_create(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void screen_effect_send_event(s32, u8);

void actor_gunfire_shoot(Actor *arg0, u8 side, f32 arg2, u8 arg3, u8 arg4, s32 group) {
    static const u8 D_800A1DD0[2] = { 5, 7 };
    static const Vec3f D_800A1DD4[2] = { { 13.0f, 0.0f, 200.0f }, { -13.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1DEC[2] = { { 13.0f, 0.0f, 300.0f }, { -13.0f, 0.0f, 300.0f } };
    static const Vec3f D_800A1E04[2] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1E1C[2] = { { 13.0f, 50.0f, 220.0f }, { -13.0f, 50.0f, 220.0f } };
    static const u8 D_800A1E34[2] = { 3, 2 };
    static const Vec3f D_800A1E38[2] = { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1E50[2] = { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 300.0f } };
    static const Vec3f D_800A1E68[2] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1E80[2] = { { 0.0f, 50.0f, 220.0f }, { 0.0f, 50.0f, 220.0f } };
    Actor *actor;
    u8 aiming;
    Vec3f position;
    Vec3f target;
    Vec3f hit;
    Vec3f direction;
    Vec3f start;
    Vec3f end;
    f32 *inputs[3];
    f32 *outputs[3];
    s32 transform;
    Vec3f offset;

    // RULE-EXCEPTION: always-false test, the reference compares the u8 side with zero (bltz $v0 at 0x150FB8F0);
    // without it the score is 2365
    if (arg0 == NULL || side < 0 || side >= 2) {
        return;
    }
    if (arg3) {
        actor = NULL;
        aiming = 0;
    } else {
        actor = (Actor *)actor_find_rider((s32)arg0);
        if (actor == NULL || actor->extension == NULL) {
            return;
        }
        if (actor->extension->firstPersonView) {
            aiming = 1;
        } else {
            aiming = 0;
        }
    }
    if (arg0->jointMatrices == NULL) {
        return;
    }
    if (arg0->id == 0x23) {
        inputs[0] = (f32 *)&D_800A1E38[side];
        if (aiming) {
            inputs[1] = (f32 *)&D_800A1E68[side];
        } else {
            inputs[1] = (f32 *)&D_800A1E50[side];
        }
        inputs[2] = (f32 *)&D_800A1E80[side];
        transform = (s32)&arg0->jointMatrices[D_800A1E34[side]];
    } else {
        offset.x = (13.0f - (1.0f + random_fraction() * 6.0f)) * (side ? -1 : 1);
        offset.y = D_800A1DEC[side].y;
        offset.z = D_800A1DEC[side].z;
        inputs[0] = (f32 *)&D_800A1DD4[side];
        if (aiming) {
            inputs[1] = (f32 *)&D_800A1E04[side];
        } else {
            inputs[1] = &offset.x;
        }
        inputs[2] = (f32 *)&D_800A1E1C[side];
        transform = (s32)&arg0->jointMatrices[D_800A1DD0[side]];
    }
    outputs[0] = &position.x;
    if (aiming) {
        outputs[1] = &start.x;
    } else {
        outputs[1] = &target.x;
    }
    outputs[2] = &end.x;
    matrix_transform_offsets(inputs, outputs, transform, aiming ? 3 : 2);
    if (aiming) {
        Vec3f normal;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 t;
        Vec3f *point;

        point = &actor->extension->viewOrigin;
        start.x -= position.x;
        start.y -= position.y;
        start.z -= position.z;
        end.x -= position.x;
        end.y -= position.y;
        end.z -= position.z;
        vec3f_cross(&start, &end, &normal);
        dx = position.x - point->x;
        dy = position.y - point->y;
        dz = position.z - point->z;
        t = (normal.x * dx + normal.y * dy + normal.z * dz) /
            (normal.x * actor->extension->viewDirection.x + normal.y * actor->extension->viewDirection.y +
             normal.z * actor->extension->viewDirection.z);
        hit.x = point->x + t * actor->extension->viewDirection.x;
        hit.y = point->y + t * actor->extension->viewDirection.y;
        hit.z = point->z + t * actor->extension->viewDirection.z;
        direction.x = actor->extension->viewDirection.x;
        direction.y = actor->extension->viewDirection.y;
        direction.z = actor->extension->viewDirection.z;
    } else {
        target.x -= position.x;
        target.y -= position.y;
        target.z -= position.z;
    }
    // RULE-EXCEPTION: block scope, mask and kind have homes (0x12F, 0x12E) just below the locals of the aiming arm
    // above, so they are declared after them; declared at the top of the function the frame is 0x1D0 instead of 0x1C8
    {
        u8 mask;
        s8 kind;

        if (!aiming || actor->camera == NULL) {
            mask = 0xFF;
        } else {
            // RULE-EXCEPTION: compiler-deleted & 0xFF (as in bullet_end_impact_except_owner_view), without it here and for flashMask below
            // the temporaries are renumbered and the score is 1695
            mask = ~(1U << actor->camera->viewIndex) & 0xFF;
        }
        if (gLevel == LEVEL_WMP_TUNNELS || gLevel == LEVEL_W2_MACHINEGUNNEST) {
            kind = 5;
        } else {
            kind = 4;
        }
        bullet_create(&position, aiming ? NULL : &target, aiming ? (s32)&hit : 0,
                      aiming ? &direction : NULL, aiming ? 1 : 0, 0, 252.0f, 0.003968254f,
                      random_fraction() * 20.0f + 75.0f, random_fraction() * 250.0f + 502.0f, 50.0f,
                      random_u32() % 31U + 0xE1, actor != NULL ? (u8 *)actor : (u8 *)arg0, 1, 1,
                      gMultiplayer ? 0 : 1, 0x32, 0, 1, kind, 0x2C, arg2, mask, 0, 0, arg4, group);
    }
    if ((arg0->hiddenViews & 0xF) != 0xF) {
        if (!(random_u32() & 7)) {
            LightSettings light;
            s32 lightPosition[3];

            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 5U + 4;
            light.callbackSet = 0;
            lightPosition[0] = position.x;
            lightPosition[1] = position.y;
            lightPosition[2] = position.z;
            light_effect_create(&light, lightPosition, random_u32() % 31U + 0x46, 0xFF, 0xFF, 0xFF,
                          0xFF, 0, 0, arg4, group);
        }
        if (!(random_u32() & 1)) {
            f32 values[2];
            u8 flashMask;

            values[1] = random_fraction() * 2.4350002f + 3.5340002f;
            values[0] = random_fraction() * 43.4f + 48.4f;
            if (!aiming || actor->camera == NULL) {
                flashMask = 0xFF;
            } else {
                flashMask = ~(1U << actor->camera->viewIndex) & 0xFF;
            }
            muzzle_flash_create((s32)arg0,
                          arg0->id == 0x23 ? D_800A1E34[side] : D_800A1DD0[side],
                          (Vec3f *)(arg0->id == 0x23 ? &D_800A1E38[side] : &D_800A1DD4[side]),
                          (Vec3f *)(arg0->id == 0x23 ? &D_800A1E50[side] : &D_800A1DEC[side]),
                          values, random_u32() % 3U + 4, random_u32() % 101U + 0x9B,
                          random_fraction() * 1012.0f + 1497.0f, (s32)&position, flashMask, 0, -1,
                          arg4, group);
        }
    }
    if (aiming && actor->camera != NULL) {
        ScreenEffectParams sprite;
        Game128D70Target pair;

        if (side) {
            sprite.x = -59.0f;
        } else {
            sprite.x = 59.0f;
        }
        sprite.y = 68.0f;
        sprite.halfWidth = random_fraction() * 20.0f + 40.0f;
        sprite.halfHeight = random_fraction() * 20.0f + 80.0f;
        sprite.texture = 0x80;
        sprite.timer = (random_u32() & 3) + 5;
        // RULE-EXCEPTION: flag spelling, | 0x39 renumbers the temporaries (ori $t4,$v1,0x39 at 0x150FC248) and scores
        // 2020; | 1 | 0x38 and | 1 | 8 | 0x30 also 2020; the reverse order of the four bits also scores 0
        sprite.flags = (side ? 2 : 0) | 1 | 8 | 0x10 | 0x20;
        sprite.fadeTime = 3;
        sprite.fadeRate = 0x55;
        sprite.eventCallback = 0;
        sprite.env[0] = 0xFF;
        sprite.env[1] = 0xFF;
        sprite.env[2] = 0xFF;
        sprite.env[3] = random_u32() % 56U + 0xC8;
        sprite.prim[0] = 0xFF;
        sprite.prim[1] = 0xFF;
        sprite.prim[2] = 0xFF;
        sprite.prim[3] = 0xFF;
        sprite.intensity = 0xFF;
        sprite.renderFlags = 0;
        sprite.geometrySet = 0x200004;
        sprite.geometryClear = 0x1F0601;
        sprite.renderMode = 3;
        sprite.combineMode = 0x22;
        sprite.renderFlags2 = 0x80;
        sprite.renderFlags3 = 0x20;
        sprite.primMode = 0;
        sprite.envMode = 7;
        sprite.view = actor->camera->viewIndex;
        screen_effect_create(&sprite, 0, 0, 0, 0, 0, group);
        pair.side = side;
        pair.player = actor->camera;
        screen_effect_send_event((s32)&pair, 0x37);
    }
}

/* Call context: bullet_create_surface_effects: unique active project prototype */
void bullet_create_surface_effects(void *, f32, f32, f32, f32, u8, u8, u8);

/* What bullet_create (game_1EF500) puts behind its beam, 0xB0 bytes, as far as it is used here. */
typedef struct BulletOwnerState {
    u8 unk_00[0x90];
    Actor *owner;       // who fired it
    u8 ownerId;             // the unique_id of owner
} BulletOwnerState;

void bullet_end_impact_except_owner_view(BeamEffect *bullet) {
    u8 beamMask;
    Actor *owner;
    ActorExtension *extension;
    Camera *camera;

    owner = ((BulletOwnerState *)(bullet + 1))->owner;
    if ((owner == 0) || (owner->interaction_state == 0) || (owner->id == 0xFF) ||
         (owner->unique_id != ((BulletOwnerState *)(bullet + 1))->ownerId) ||
         (extension = owner->extension, (extension == 0)) || (extension->computerControlled != 0) ||
         (owner->playerIndex == 0xFF) || (camera = owner->camera, (camera == 0))) {
        beamMask = 0xFF;
    } else {
        beamMask = ~(1U << camera->viewIndex) & 0xFF;
    }
    bullet_create_surface_effects(bullet, 1.0f, 1.0f, 0.6f, 0.0f, 0xFF, 0xFF, beamMask);
}

typedef struct Game128D70Owner {
    Actor *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
    u8 side;
    u8 mode;
    u8 padE[2];
    void *effect;
    s16 field14;
    s8 player;
    u8 pad17;
    Actor *other;
    u8 otherType;
    u8 field1D;
    u8 pad1E[2];
} Game128D70Owner;

typedef struct GunfireShakeParams {
    u8 flags;
    s8 updateCallback;
    s8 scaleCallback;
    u8 unk_3;
    s16 lifetime;
    u8 view;
    u8 unk_7;
    f32 offsetX, offsetY, offsetZ, pitch, yaw, roll;
    f32 offsetRateX, offsetRateY, offsetRateZ, pitchRate, yawRate, rollRate;
} GunfireShakeParams;

void *memcpy(void *, const void *, u32);
void *camera_shake_effect_allocate(u8 *, s32, u8, s32);

void actor_gunfire_create(Actor *arg0, Actor *arg1, u8 arg2, u8 arg3) {
    Game128D70Owner owner;
    u8 *object;
    Camera *player;
    GunfireShakeParams effect;
    Game128D70Owner *result;

    owner.owner = arg0;
    owner.type = arg0->unique_id;
    owner.value = 0.0f;
    owner.side = 0;
    owner.mode = arg2;
    owner.effect = 0;
    owner.field14 = 0;
    owner.field1D = arg3;
    if (arg1 != 0 && (player = arg1->camera) != 0) {
        owner.player = player->viewIndex;
    } else {
        owner.player = -1;
    }
    owner.other = arg1;
    if (arg1 != 0) {
        owner.otherType = arg1->unique_id;
    } else {
        owner.otherType = 0xFF;
    }
    object = timer_callback_object_create(0x12C, -1, 0x27, -1, 0, 0x25, 0x20, 0xFF, 1);
    result = (Game128D70Owner *)((u32)object + 0x28U);
    if (object != 0) {
        memcpy(result, &owner, 0x20);
        if (arg1 != 0 && arg1->camera != 0) {
            effect.flags = 4;
            effect.updateCallback = -1;
            effect.scaleCallback = -1;
            effect.lifetime = 0x12C;
            effect.view = arg1->camera->viewIndex;
            effect.offsetX = 12.0f;
            effect.offsetY = 20.0f;
            effect.offsetZ = 19.0f;
            effect.pitch = 0.1977f;
            effect.yaw = 0.2346f;
            effect.roll = 0.1586f;
            effect.offsetRateX = 0.569f;
            effect.offsetRateY = 0.72f;
            effect.offsetRateZ = 1.149f;
            effect.pitchRate = 1.8865999f;
            effect.yawRate = 1.9912f;
            effect.rollRate = 1.2549f;
            result->effect = camera_shake_effect_allocate((u8 *)&effect, 0, 0xFF, 1);
        }
    }
}
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

void actor_gunfire_update(TimedEffect *arg0) {
    Actor *actor;
    Game128D70Owner *owner;
    Game205C90EffectParams event;
    ActorExtension *state;

    actor = *(Actor **)(arg0 + 1);
    if (actor->interaction_state == 0 ||
        (owner = (Game128D70Owner *)(arg0 + 1), actor->id == 0xFF) ||
        actor->unique_id != owner->type || gCutsceneState[0] == 1) {
        arg0->timer = -1;
        return;
    }
    if (actor->animationId.uh != owner->field1D) {
        arg0->timer = -1;
        return;
    }
    owner->value -= gFrameTimeStep;
    if (owner->value < 0.0f) {
        do {
            actor_gunfire_shoot(actor, owner->side, -owner->value, owner->mode,
                           arg0->unk_0C, arg0->link.group);
            owner->side ^= 1;
            if (owner->other != 0) {
                state = owner->other->extension;
                if (state != 0) {
                    state->attackCount += 1;
                }
            }
            owner->value += 4.0f + random_fraction() * 4.0f;
        } while (owner->value < 0.0f);
    }
    if (owner->player != -1) {
        owner->field14 -= gFrameTicks;
        if (owner->field14 < 0) {
            event.flags = 1;
            random_u32();
            event.timer = 0x1E;
            event.viewMask = 1 << owner->player;
            event.strength = (random_u32() % 6U) + 3;
            event.updateCallback = -1;
            rumble_effect_create(&event, 0, arg0->unk_0C, arg0->link.group);
            random_u32();
            owner->field14 = 0xFA;
        }
    }
}

void actor_gunfire_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game128D70Owner *state = (Game128D70Owner *)(arg0 + 1);
    s32 current;

    if (arg2 == 0) {
        s32 first;
        s32 subtype;

        first = arg1->subject.address;
        current = (s32)state->owner;
        if ((current == first) ||
            ((subtype = arg1->unk_04.key) == state->type)) {
            effect_destroy(arg0);
            return;
        }
        current = (s32)state->other;
        if ((current != 0) &&
            ((first == current) || (subtype == state->otherType))) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        s32 first;
        s32 second;

        first = arg1->subject.address;
        current = (s32)state->owner;
        if (first == current) {
            state->owner = (Actor *)arg1->unk_04.address;
            state->type = arg1->unk_09;
            return;
        }
        second = arg1->unk_04.address;
        if (second == current) {
            state->owner = (Actor *)first;
            state->type = arg1->unk_08;
            return;
        }
        current = (s32)state->other;
        if (current != 0) {
            if (first == current) {
                state->other = (Actor *)second;
                state->otherType = arg1->unk_09;
                return;
            }
            if (second == current) {
                state->other = (Actor *)first;
                state->otherType = arg1->unk_08;
            }
        }
    }
}

#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E9A30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

s32 blood_trail_check_owner(BloodTrailEffect *trail) {
    Actor *actor = ((EffectOwner *)(trail + 1))->actor;
    s32 result = 1;

    if (actor->interaction_state == 0) {
        return 0;
    }
    return result;
}

void blood_trail_owner_event(BloodTrailEffect *trail, EffectEvent *event, u8 kind) {
    s32 actor;
    EffectOwner *owner;

    actor = (s32)((EffectOwner *)(trail + 1))->actor;
    if (kind == 0) {
        if ((actor == event->subject.address) || (((EffectOwner *)(trail + 1))->actorKey == event->unk_04.key)) {
            effect_destroy(trail);
        }
    } else {
        owner = (EffectOwner *)(trail + 1);
        if (kind == 0x2D) {
            if ((s32)owner->actor == event->subject.address) {
                owner->actor = (Actor *)event->unk_04.address;
                owner->actorKey = event->unk_09;
            } else if ((s32)owner->actor == event->unk_04.address) {
                owner->actor = (Actor *)event->subject.address;
                owner->actorKey = event->unk_08;
            }
        }
    }
}
typedef struct LitProjectileTrailPoint {
    Vec3f position;
    s16 lifetime;
    u8 alpha;
    u8 unk_F;
    f32 texture;
} LitProjectileTrailPoint;

s32 lit_projectile_trail_age(TrailEffect *trail) {
    LitProjectileTrailPoint *entries;
    LitProjectileTrailPoint *entry;
    s32 cursor;
    s16 lifetime;
    s32 opacity;

    entries = trail->points;
    if ((trail->count < 2) && (trail->flags & 8)) {
        return 0;
    }
    cursor = trail->head;
    if (cursor != trail->tail) {
        do {
            cursor--;
            if (cursor < 0) {
                cursor = trail->capacity - 1;
            }
            entry = &entries[cursor];
            entry->lifetime -= gFrameTicks;
            lifetime = entry->lifetime;
            if (lifetime < 0) {
                if (cursor != trail->tail) {
                    do {
                        trail->tail += 1;
                        if (trail->tail == trail->capacity) {
                            trail->tail = 0;
                        }
                        trail->count -= 1;
                    } while (cursor != trail->tail);
                }
            } else if (lifetime < 0xA) {
                opacity = lifetime * 0x19;
                if (opacity < entry->alpha) {
                    entry->alpha = opacity;
                }
            }
        } while (cursor != trail->tail);
    }
    if (trail->count > 0) {
        trail->lightPosition = entries[trail->tail].position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return 1;
}

typedef struct LitProjectileTrailState {
    Actor *owner;
    u8 actorKey;
    u8 unk_5[3];
    Vec3f position;
    f32 samples;
    f32 age;
    f32 textureTarget;
    f32 texture;
} LitProjectileTrailState;
s32 lit_projectile_trail_sample(TrailEffect *trail) {
    LitProjectileTrailState *state;
    LitProjectileTrailPoint *entries;
    Actor *actor;
    Vec3f delta;
    f32 distance;

    state = trail->data;
    entries = trail->points;
    actor = state->owner;
    if ((actor->interaction_state == 0) || (actor->unique_id != state->actorKey)) {
        trail->flags |= 8;
        return 1;
    }
    trail->position.x = actor->x_position;
    trail->position.y = actor->y_position;
    trail->position.z = actor->z_position;
    delta.x = trail->position.x - state->position.x;
    delta.y = trail->position.y - state->position.y;
    delta.z = trail->position.z - state->position.z;
    distance = vector_length(&delta);
    state->samples += distance * 0.048708f * gFrameTimeStep;
    state->textureTarget += distance * 9.708836f;
    if (state->samples > 1.0f) {
        f32 scale;
        f32 age;
        f32 ageStep;
        Vec3f position;
        f32 stepX;
        f32 stepY;
        f32 stepZ;
        f32 texture;
        f32 textureStep;
        LitProjectileTrailPoint *entry;
        f32 textureDelta;

        scale = 1.0f / state->samples;
        age = state->age + gFrameTimeStep;
        position = state->position;
        texture = state->texture;
        ageStep = -(age * scale);
        stepX = delta.x * scale;
        stepY = delta.y * scale;
        stepZ = delta.z * scale;
        textureDelta = state->textureTarget - state->texture;
        textureStep = textureDelta * scale;
        do {
            entry = &entries[trail->head];
            entry->position = position;
            entry->lifetime = 0xC;
            entry->alpha = 0x64;
            entry->texture = texture;
            if (texture > 16384.0f) {
                do {
                    entry->texture -= 32768.0f;
                } while (entry->texture > 16384.0f);
            }
            trail->head += 1;
            if (trail->head == trail->capacity) {
                trail->head = 0;
            }
            trail->count += 1;
            if (trail->head == trail->tail) {
                trail->tail += 1;
                if (trail->tail == trail->capacity) {
                    trail->tail = 0;
                }
                trail->count -= 1;
            }
            texture += textureStep;
            position.x += stepX;
            position.y += stepY;
            age += ageStep;
            position.z += stepZ;
            state->samples -= 1.0f;
        } while (state->samples > 1.0f);
        state->position = position;
        state->texture = texture;
        state->age = age;
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void double_buffer_get(void *, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *lit_projectile_trail_draw(TrailEffect *trail, Gfx *gdl, s16 viewport) {
    Vtx_t *vtx;
    LitProjectileTrailPoint *records;
    Vec3f *camera;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    f32 scale;
    f32 nextTexture;
    f32 curTexture;
    s32 curAlpha;
    s32 nextAlpha;

    if (trail->count >= 2) {
        double_buffer_get(trail->buffers, viewport, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            records = trail->points;
            camera = camera_get_position(viewport);
            flag = 1;
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[31], 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            gdl = render_set_combine_mode(gdl, 0x4E, &flag);
            gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &flag);
            if (trail->flags & 2) {
                index = trail->head - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = trail->position;
                curAlpha = 0x80;
                curTexture = 0.0f;
            } else {
                previous = trail->head - 1;
                if (previous < 0) {
                    previous = trail->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = records[previous].position;
                curAlpha = records[previous].alpha;
                curTexture = records[previous].texture;
            }
            next = records[index].position;
            nextAlpha = records[index].alpha;
            nextTexture = records[index].texture;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = 35.0f / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0x7FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    scale = 35.0f / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0x7FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                if (previous != trail->tail) {
                    cur = next;
                    next = records[index].position;
                    nextAlpha = records[index].alpha;
                    nextTexture = records[index].texture;
                }
            } while (previous != trail->tail);
        }
    }
    return gdl;
}
void lit_projectile_trail_event(TrailEffect *trail, EffectEvent *event, u8 kind) {
    LitProjectileTrailState *target;
    s32 current;
    s32 value;

    target = trail->data;
    current = (s32)target->owner;
    if (kind == 0) {
        if (current == event->subject.address || event->unk_04.key == target->actorKey) {
            u16 *flags = &trail->flags;

            trail->updateCallback2 = 0;
            *flags |= 8;
        }
    } else if (kind == 0x2D) {
        value = event->subject.address;
        if (value == (s32)target->owner) {
            target->owner = (Actor *)event->unk_04.address;
            target->actorKey = event->unk_09;
            return;
        }
        if ((s32)target->owner == event->unk_04.address) {
            target->owner = (Actor *)value;
            target->actorKey = event->unk_08;
        }
    }
}
/* The light projectile_create_lit_trail makes: update row 14, then its owner. */
typedef struct Game1E9A30Light {
    LightEffect light;
    u8 target[0x10];
    Actor *actor;
    u8 uniqueId;
} Game1E9A30Light;

s32 func_151BD2BC(LightEffect *arg0) {
    Actor *actor;

    actor = ((Game1E9A30Light *)arg0)->actor;
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (actor->unique_id != ((Game1E9A30Light *)arg0)->uniqueId) {
        return 0;
    }
    return 1;
}
typedef struct {
    s16 copyValue;
    u8 pad02[2];
    u8 id;
    u8 pad05[3];
    void *object;
    s8 active;
    u8 pad0D[3];
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
    f32 z2;
    s8 field28;
    u8 pad29;
    s16 field2A;
    s16 field2C;
    s16 field2E;
    u8 pad30[2];
    s8 field32;
    s8 field33;
    s8 field34;
    u8 pad35[3];
    f32 scale;
    s8 field3C;
    s8 field3D;
    u8 pad3E[2];
} Game1E9A30Spawn;

void *memcpy(void *, const void *, u32);
void *blood_spray_create(void *, s32);

void actor_create_smoke_spray_pair(Actor *arg0, s32 arg1, s32 arg2) {
    Game1E9A30Spawn spawn;
    BloodSprayEffect *result;

    if (arg0 != 0) {
        spawn.id = arg0->unique_id;
        spawn.object = arg0;
        spawn.active = 1;
        spawn.x1 = 31.0f;
        spawn.y1 = -34.0f;
        spawn.z1 = -117.0f;
        spawn.x2 = 35.0f;
        spawn.y2 = -24.0f;
        spawn.z2 = -182.0f;
        spawn.scale = 0.30061f;
        spawn.field28 = 0;
        spawn.field2A = 0x32;
        spawn.field2C = 0x64;
        spawn.field2E = 0x12C;
        spawn.field32 = 4;
        spawn.field33 = 4;
        spawn.field34 = 3;
        spawn.field3C = 5;
        spawn.field3D = -1;
        spawn.copyValue = 0;
        result = blood_spray_create(&spawn.id, 2);
        if (result != 0) {
            memcpy(result + 1, &spawn.copyValue, 2);
        }
        spawn.x1 = -spawn.x1;
        spawn.x2 = -spawn.x2;
        result = blood_spray_create(&spawn.id, 2);
        if (result != 0) {
            memcpy(result + 1, &spawn.copyValue, 2);
        }
    }
}
s32 blood_spray_update_smoke(BloodSprayEffect *arg0) {
    *(s16 *)(arg0 + 1) = 0;
    return 1;
}
typedef struct Game1E9A30Owner {
    void *object;
    u8 id;
} Game1E9A30Owner;

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
f32 random_fraction(void);

/* What follows the SpriteEffect that blood_spray_emit_smoke makes. */
typedef struct Game1E9A30Payload {
    f32 drag;
    u8 unk_04[4];
    Game1E9A30Owner owner;
} Game1E9A30Payload;

void blood_spray_emit_smoke(Vec3f *arg0, Vec3f *arg1, s32 arg2, s32 arg3, f32 arg4, BloodSprayEffect *arg5) {
    SpriteEffectParams particle;
    f32 scale;
    SpriteEffect *spawned;
    Game1E9A30Owner owner;
    // RULE-EXCEPTION: once-used copy, obj holds arg5->actor in $v0 at 0x151BD460 (lw $v0,0x1C($s0)) and its home sizes the 0xB8 frame; reading arg5->actor directly scores 895 with frame 0xB0
    Actor *obj = arg5->actor;

    if ((obj->hiddenViews & 0xF) != 0xF) {
        particle.texture = 0x29;
        particle.modes = 0xE03;
        particle.geometrySet = 0x200005;
        particle.geometryClear = 0;
        particle.frame = 0;
        particle.frameSpeed = 0;
        particle.gravity = (random_fraction() * 251.0f + 44.0f) * 0.001f;
        particle.fadeTime = 0x14;
        particle.fadeRate = 0xC;
        particle.flags = ((random_u32() & 1) ? 0x40 : 0) | (((random_u32() & 1) ? 0x80 : 0) | 7) | 0x8000 | 0x4000 | 0x1000 | 0x800 | 0x400 | 0x200;
        particle.primMode = 3;
        particle.envMode = 3;
        particle.expiredCallback = -1;
        particle.drawCallback = -1;
        particle.callbackSet = 7;
        particle.resizeTime = 0x22;
        particle.red = 0xDD;
        particle.green = 0xD3;
        particle.blue = 0xCD;
        particle.colorAlpha = 0xFF;
        particle.red2 = 0x57;
        particle.green2 = 0x55;
        particle.blue2 = 0x5A;
        scale = 0.934719f;
        particle.resizeRate = 1.034358f;
        particle.alpha = random_u32() % 156U + 0x64;
        particle.intensity = 0xFF;
        particle.timer = random_u32() % 18U + 0x19;
        particle.halfWidth = particle.halfHeight = random_fraction() * 53.0f + 49.0f;
        particle.velocity.x = (arg1->x - arg0->x) * arg5->power;
        particle.velocity.y = (arg1->y - arg0->y) * arg5->power;
        particle.velocity.z = (arg1->z - arg0->z) * arg5->power;
        particle.position.x = arg0->x - arg5->actor->x_position;
        particle.position.y = arg0->y - arg5->actor->y_position;
        particle.position.z = arg0->z - arg5->actor->z_position;
        particle.position.x += particle.velocity.x * arg4;
        particle.position.y += particle.velocity.y * arg4;
        particle.position.z += particle.velocity.z * arg4;
        owner.object = arg5->actor;
        owner.id = arg5->actor->unique_id;
        particle.updateCallback = 0x13;
        particle.offset.x = arg5->actor->x_position;
        particle.offset.y = arg5->actor->y_position;
        particle.offset.z = arg5->actor->z_position;
        spawned = sprite_effect_create(&particle, 1, 0x10, arg5->eventKey, arg5->link.group);
        if (spawned != NULL) {
            memcpy(&((Game1E9A30Payload *)(spawned + 1))->drag, &scale, 4);
            memcpy(&((Game1E9A30Payload *)(spawned + 1))->owner, &owner, 8);
        }
    }
}

f32 blood_spray_power_growing(BloodSprayEffect *arg0) {
    f32 result;

    result = (((f32) *(s16 *)(arg0 + 1) * 2) * 0.001f) + 0.040000003f;
    *(s16 *)(arg0 + 1) += gFrameTicks;
    return result;
}
/* Call context: sprite_effect_damp: unique active project prototype */
s32 sprite_effect_damp(SpriteEffect *, s32);

void func_151BD79C(SpriteEffect *arg0, s32 arg1) {
    Actor *temp_v0;

    temp_v0 = ((Game1E9A30Payload *)(arg0 + 1))->owner.object;
    if ((temp_v0->interaction_state != 0) && (temp_v0->id != 0xFF)) {
        arg0->offset.x = temp_v0->x_position;
        arg0->offset.y = temp_v0->y_position;
        arg0->offset.z = temp_v0->z_position;
    }
    sprite_effect_damp(arg0, arg1);
}

void func_151BD7F4(Actor *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = arg0->unique_id;
    timed_effect_send_event(&sp, 0x3B);
}
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);

typedef struct Game1E9A30BurstGlowShape {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    s32 field40;
    s32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    u8 field54;
    u8 field55;
    u8 field56;
    u8 field57;
    u8 field58;
    s8 field59;
    u8 pad5A[2];
} Game1E9A30BurstGlowShape;

void twin_jets_create(Actor *owner, u8 arg1, s32 group) {
    TimedEffect *object;
    Game127060BurstData burst;
    Game127060BurstData *data;

    burst.owner = owner;
    burst.id = owner->unique_id;
    burst.sparks[0] = 0;
    burst.sparks[1] = 0;
    burst.glows[0] = 0;
    burst.glows[1] = 0;
    object = timer_callback_object_create(0x12C, -1, 0x40, -1, 0, 0x33, 0x18, arg1, group);
    if (object != NULL) {
        data = (Game127060BurstData *)(object + 1);
        memcpy(data, &burst, sizeof(burst));
        {
            Game127060BurstSpark spark;
            BeamEffectParams sparkEffect;

            spark.field58 = 0;
            spark.field54 = (owner->xz_scale + owner->y_scale) * 0.5f;
            spark.owner = owner;
            spark.id = owner->unique_id;
            spark.field08 = 15.045272f;
            spark.field10 = 5.8676558f;
            spark.field18 = 12.111444f;
            spark.field0C = 0.396174f;
            spark.field24 = 0.0f;
            spark.field28 = 0.0f;
            spark.field38 = 0.0f;
            sparkEffect.width = 0.0f;
            sparkEffect.height = 0.0f;
            spark.alpha = 0.0f;
            spark.field48 = 1.0f;
            spark.field40 = 1.0f;
            spark.field4C = 1.0f;
            spark.field44 = 1.0f;
            spark.object = object;
            sparkEffect.texture = 0x5F;
            sparkEffect.callbackSet = 8;
            sparkEffect.modes = 0x2203;
            sparkEffect.timer = 0x12C;
            sparkEffect.frame = 0;
            sparkEffect.frameSpeed = 0;
            sparkEffect.red = 0xFF;
            sparkEffect.green = 0xFF;
            sparkEffect.blue = 0xFF;
            sparkEffect.colorAlpha = 0xFF;
            spark.field14 = 0.1042563f;
            spark.field20 = 0.5197371f;
            spark.field1C = 0.34404588f;
            spark.field2C = 160.0f;
            spark.field30 = 95.0f;
            spark.field34 = 207.5f;
            sparkEffect.position = gVectorZero;
            sparkEffect.unk_28 = gVectorZero;
            sparkEffect.unk_34.x = 1.0f;
            sparkEffect.unk_34.y = 1.0f;
            sparkEffect.unk_34.z = 1.0f;
            sparkEffect.flags = 0x40EC0000;
            sparkEffect.alpha = 0;
            sparkEffect.intensity = 0xFF;
            sparkEffect.unk_46 = 0;
            sparkEffect.unk_47 = 7;
            sparkEffect.visibility = 0;
            for (spark.index = 0; spark.index < 2; spark.index++) {
                data->sparks[spark.index] = beam_effect_create_with_colors(&sparkEffect, gBeamDefaultColors, 0, 0x25, 0, 0x1D,
                    ((random_u32() & 1) ? 2 : 0) + 1, 0, 0, 0x5C, arg1, group);
                if (data->sparks[spark.index] != 0) {
                    memcpy(data->sparks[spark.index] + 1, &spark, sizeof(spark));
                }
            }
        }
        {
            Game1E9A30BurstGlowShape shape;
            BeamEffectParams glowEffect;
            Game127060BurstGlow glow;

            glow.field00 = 0;
            glow.field04 = 1.0f;
            glow.owner = owner;
            glow.object = object;
            glow.id = owner->unique_id;
            shape.field00 = 50.3f;
            shape.field04 = 50.3f;
            shape.field08 = 30.9f;
            shape.field0C = 30.9f;
            shape.field10 = 0.1f;
            shape.field14 = 0.1f;
            shape.field1C = 0.7f;
            shape.field20 = 0.000001f;
            shape.field24 = -1;
            shape.field34 = -1;
            shape.field28 = -1;
            shape.field38 = -1;
            shape.field2C = -1;
            shape.field3C = -1;
            shape.field30 = -1;
            shape.field40 = -1;
            shape.field18 = 1.0f;
            shape.field44 = 0;
            shape.field48 = 1.0f;
            shape.field4C = 0;
            shape.field4E = 0;
            shape.field50 = 0;
            shape.field52 = 0;
            shape.field54 = 0;
            shape.field55 = 0;
            shape.field56 = 0;
            shape.field57 = 0;
            shape.field58 = 0xF;
            shape.field59 = -1;
            glowEffect.texture = 0x60;
            glowEffect.callbackSet = 3;
            glowEffect.modes = 0x2203;
            glowEffect.timer = 0x12C;
            glowEffect.frame = 0;
            glowEffect.frameSpeed = 0;
            glowEffect.red = 0xFF;
            glowEffect.green = 0xFF;
            glowEffect.blue = 0xFF;
            glowEffect.colorAlpha = 0xFF;
            glowEffect.width = 100.0f;
            glowEffect.height = 100.0f;
            glowEffect.position = gVectorZero;
            glowEffect.unk_28 = gVectorZero;
            glowEffect.unk_34.x = 1.0f;
            glowEffect.unk_34.y = 1.0f;
            glowEffect.unk_34.z = 1.0f;
            glowEffect.flags = 0xCD2002;
            glowEffect.alpha = 0xFF;
            glowEffect.intensity = 0xFF;
            glowEffect.unk_46 = 0;
            glowEffect.unk_47 = 7;
            glowEffect.visibility = 0;
            glowEffect.viewMask = 0xFF;
            for (glow.index = 0; glow.index < 2; glow.index++) {
                data->glows[glow.index] = (void *)flare_beam_effect_create(&shape, 0x78, &glowEffect, 0, 0x2A, 0, 0, -1, arg1, group);
                if (data->glows[glow.index] != 0) {
                    memcpy(data->glows[glow.index] + 1, &glow, sizeof(glow));
                }
            }
        }
    }
}

void matrix_transform_offsets(f32 **, f32 **, s32, s32);

void twin_jets_update(TimedEffect *arg0) {
    Game127060BurstData *data = (Game127060BurstData *)(arg0 + 1);
    Actor *owner = data->owner;

    if ((owner->interaction_state == 0) || (owner->unique_id != data->id)) {
        arg0->timer = -1;
        return;
    }
    if ((owner->jointMatrices != 0) && ((owner->hiddenViews & 0xF) != 0xF)) {
        Vec3f starts[2];
        Vec3f ends[2];
        u8 i;
        Vec3f *inputs[4];
        Vec3f *outputs[4];

        inputs[0] = (Vec3f *)&D_800AA778;
        inputs[1] = (Vec3f *)&D_800AA784;
        inputs[2] = (Vec3f *)&D_800AA790;
        inputs[3] = (Vec3f *)&D_800AA79C;
        outputs[0] = &starts[0];
        outputs[1] = &starts[1];
        outputs[2] = &ends[0];
        outputs[3] = &ends[1];
        matrix_transform_offsets((f32 **)inputs, (f32 **)outputs, (s32)&owner->jointMatrices[1], 4);
        for (i = 0; i < 2; i++) {
            if (data->sparks[i] != NULL) {
                BeamEffect *sparkObject = data->sparks[i];

                ((Game127060BurstSpark *)(sparkObject + 1))->field58 |= 1;
                sparkObject->position = starts[i];
                sparkObject->unk_40 = ends[i];
            }
            if (data->glows[i] != NULL) {
                FlareBeamEffect *glowObject = data->glows[i];

                glowObject->beam.flags |= 2;
                glowObject->beam.flags &= ~4;
                glowObject->beam.position = starts[i];
                glowObject->beam.unk_40 = ends[i];
            }
        }
    } else {
        u8 i;

        for (i = 0; i < 2; i++) {
            if (data->sparks[i] != NULL) {
                Game127060BurstSpark *spark = (Game127060BurstSpark *)(data->sparks[i] + 1);

                spark->field58 &= ~1;
            }
            if (data->glows[i] != NULL) {
                data->glows[i]->beam.flags &= ~2;
            }
        }
    }
    {
        s32 player = owner - gActors;

        if (player < 4) {
            u8 i;

            for (i = 0; i < 2; i++) {
                if (data->sparks[i] != NULL) {
                    Game127060BurstSpark *spark = (Game127060BurstSpark *)(data->sparks[i] + 1);

                    if (gPlayerControllers[(u8)player]->button & 0x8000) {
                        spark->field48 = 6.0f;
                        spark->field4C = 21.0f;
                    } else {
                        spark->field48 = 3.0f;
                        spark->field4C = 8.0f;
                    }
                }
                if (data->glows[i] != NULL) {
                    Game127060BurstGlow *glow = (Game127060BurstGlow *)(data->glows[i] + 1);

                    if (gPlayerControllers[(u8)player]->button & 0x8000) {
                        glow->field04 = 1.5f;
                    } else {
                        glow->field04 = 1.0f;
                    }
                }
            }
        }
    }
}
void effect_follow_owner_event(s32, u8, s32, s32, s32);

void twin_jets_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game127060BurstData *temp_a2;

    temp_a2 = (Game127060BurstData *)(arg0 + 1);
    if (arg2 == 0x3B) {
        if (arg1->subject.address == (s32)temp_a2->owner) {
            goto hit;
        }
        if (arg1->unk_04.key == temp_a2->id) {
        hit:
            effect_destroy(arg0);
        }
    } else {
        effect_follow_owner_event((s32) arg1, arg2, (s32) temp_a2, (s32) &temp_a2->id, (s32) arg0);
    }
}

void twin_jets_destroy_children(TimedEffect *arg0) {
    void **sub;

    sub = (void **)(arg0 + 1);
    if (sub[2] != NULL) {
        effect_destroy(sub[2]);
    }
    if (sub[3] != NULL) {
        effect_destroy(sub[3]);
    }
    if (sub[4] != NULL) {
        effect_destroy(sub[4]);
    }
    if (sub[5] != NULL) {
        effect_destroy(sub[5]);
    }
}
void twin_jets_destroy_children(TimedEffect *arg0);

void twin_jets_free_later(void *arg0) {
    twin_jets_destroy_children(arg0);
    timed_effect_free_later(arg0);
}
void twin_jets_free(void *arg0) {
    twin_jets_destroy_children(arg0);
    timed_effect_free(arg0);
}

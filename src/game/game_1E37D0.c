#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E37D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct LinkedTrailSpriteTextures {
    s32 values[4];
} LinkedTrailSpriteTextures;

/* trail_create_with_linked_sprite picks one of the four source indices at random.
 * The values match gAttachmentTrailSparkTextures in game_100810.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const LinkedTrailSpriteTextures gLinkedTrailSpriteTextures = { { 96, 97, 98, 99 } };

typedef struct ProjectileTrailState {
    Actor *target;
    u8 actorKey;
    u8 unk_5[3];
    Vec3f position;
    f32 samples;
    f32 age;
    f32 textureTarget;
    f32 texture;
    f32 pathDistance;
    u8 unk_28[4];
} ProjectileTrailState;

/* The effect gets a 0x30-byte payload, of which the first 0x2C bytes are copied.
 * The state and params start at sp+0x44 and sp+0x74 in projectile_create_actor_trail. */
typedef struct ProjectileTrailSpawn {
    ProjectileTrailState state;
    u8 unk_2C[4];
    TrailEffectParams params;
} ProjectileTrailSpawn;

struct TrailGroundPacket;
void *memcpy(void *, const void *, u32);
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);

void projectile_create_actor_trail(Actor *actor, u8 eventKey, s32 group) {
    ProjectileTrailSpawn local;
    TrailEffect *result;

    local.params.capacity = 0xA;
    local.params.position.x = actor->x_position;
    local.params.position.y = actor->y_position;
    local.params.position.z = actor->z_position;
    local.params.timer = 0x12C;
    local.params.flags = 6;
    local.state.target = actor;
    local.state.actorKey = actor->unique_id;
    local.state.position = local.params.position;
    local.state.samples = 0.0f;
    local.state.age = 0.0f;
    local.state.texture = -16384.0f;
    local.state.textureTarget = -16384.0f;
    local.state.pathDistance = 0.0f;
    local.params.callbackSet = 0xD;
    result = trail_effect_create(&local.params, 0x30, 0x1C, 0xB,
                                 0xB, 0xB, 0, 0, NULL, eventKey, group);
    if (result != NULL) {
        memcpy(result->data, &local.state, sizeof(local.state));
    }
}

/* Trail row 0xB writes these points in projectile_trail_sample, ages them in
 * projectile_trail_age and uses texture for the first coordinate in projectile_trail_draw. */
typedef struct ProjectileTrailPoint {
    Vec3f position;
    f32 countdown;
    u8 intensity;
    u8 unk_11[3];
    f32 texture;
    f32 pathDistance;
} ProjectileTrailPoint;

s32 projectile_trail_age(TrailEffect *trail) {
    ProjectileTrailPoint *records;
    ProjectileTrailPoint *record;
    s32 index;
    s32 intensity;
    f32 tailDistance;
    f32 distance;

    records = trail->points;
    if (trail->count < 2 && (trail->flags & 8)) {
        return 0;
    }
    index = trail->head;
    if (index != trail->tail) {
        do {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            record = &records[index];
            record->countdown -= gFrameTimeStep;
            if (record->countdown < 0.0f && index != trail->tail) {
                do {
                    trail->tail++;
                    if (trail->tail == trail->capacity) {
                        trail->tail = 0;
                    }
                    trail->count--;
                } while (index != trail->tail);
            }
        } while (index != trail->tail);
    }
    if (trail->count > 0) {
        index = trail->tail;
        tailDistance = records[index].pathDistance;
        do {
            record = &records[index];
            distance = record->pathDistance - tailDistance;
            intensity = distance * 0.49400002f;
            if (intensity >= 0x9C) {
                record->intensity = 0x9B;
            } else {
                record->intensity = intensity;
            }
            index++;
            if (index >= trail->capacity) {
                index = 0;
            }
        } while (index != trail->head);
    }
    if (trail->count > 0) {
        trail->lightPosition = records[trail->tail].position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return 1;
}

s32 projectile_trail_sample(TrailEffect *trail) {
    ProjectileTrailState *state;
    ProjectileTrailPoint *entries;
    Actor *target;
    Vec3f delta;
    ProjectileTrailPoint *entry;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    Vec3f position;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x80 that no instruction touches; without this local the spill slots shift up a word (0x151B6718 swc1 $f2,88(sp) becomes 92(sp)), frame 0xb8 either way (score 24)
    f32 lifetime;
    f32 dist;
    f32 inv;
    f32 age;
    f32 ageStep;
    f32 texture;
    f32 pathDistance;
    f32 startTexture;

    state = trail->data;
    entries = trail->points;
    target = state->target;
    if (target->interaction_state == 0 || target->unique_id != state->actorKey || target->xz_velocity < 15.0f) {
        trail->updateCallback2 = 0;
        trail->flags |= 8;
        return 1;
    }
    trail->position.x = target->x_position;
    trail->position.y = target->y_position;
    trail->position.z = target->z_position;
    delta.x = trail->position.x - state->position.x;
    delta.y = trail->position.y - state->position.y;
    delta.z = trail->position.z - state->position.z;
    dist = vector_length(&delta);
    state->samples += dist * 0.003722f * gFrameTimeStep;
    state->textureTarget += dist * 4.409548f;
    if (state->samples > 1.0f) {
        f32 textureDelta;
        f32 textureStep;

        inv = 1.0f / state->samples;
        age = state->age + gFrameTimeStep;
        position = state->position;
        startTexture = state->texture;
        texture = startTexture;
        pathDistance = state->pathDistance;
        ageStep = -(age * inv);
        stepX = delta.x * inv;
        stepY = delta.y * inv;
        stepZ = delta.z * inv;
        textureDelta = state->textureTarget - startTexture;
        textureStep = textureDelta * inv;
        do {
            entry = &entries[trail->head];
            entry->position = position;
            entry->intensity = 0x9B;
            entry->texture = texture;
            lifetime = 13.0f - age;
            entry->countdown = lifetime;
            age += ageStep;
            while (entry->texture > 16384.0f) {
                entry->texture -= 32768.0f;
            }
            entry->pathDistance = pathDistance;
            trail->head++;
            if (trail->head == trail->capacity) {
                trail->head = 0;
            }
            trail->count++;
            if (trail->head == trail->tail) {
                trail->tail++;
                if (trail->tail == trail->capacity) {
                    trail->tail = 0;
                }
                trail->count--;
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            texture += textureStep;
            pathDistance += dist * inv;
            state->samples -= 1.0f;
        } while (state->samples > 1.0f);
        state->position = position;
        state->texture = texture;
        state->pathDistance = pathDistance;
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

Gfx *projectile_trail_draw(TrailEffect *trail, Gfx *gdl, s16 viewport) {
    Vtx_t *vtx;
    ProjectileTrailPoint *records;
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
                curAlpha = records[previous].intensity;
                curTexture = records[previous].texture;
            }
            next = records[index].position;
            nextAlpha = records[index].intensity;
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
                scale = 10.0f / sqrtf(lengthSquared);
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
                    scale = 10.0f / sqrtf(lengthSquared);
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
                    nextAlpha = records[index].intensity;
                    nextTexture = records[index].texture;
                }
            } while (previous != trail->tail);
        }
    }
    return gdl;
}
void projectile_trail_event(TrailEffect *trail, EffectEvent *event, u8 kind) {
    EffectOwner *target;
    s32 current;
    s32 value;

    target = trail->data;
    current = (s32)target->actor;
    if (kind == 0) {
        if (current == event->subject.address) {
            u16 *flags = &trail->flags;

            trail->updateCallback2 = 0;
            *flags |= 8;
        }
    } else if (kind == 0x2D) {
        value = event->subject.address;
        if ((s32)target->actor == value) {
            target->actor = event->unk_04.actor;
            target->actorKey = event->unk_09;
            return;
        }
        if ((s32)target->actor == event->unk_04.address) {
            target->actor = (Actor *)value;
            target->actorKey = event->unk_08;
        }
    }
}

f32 random_fraction(void);

void projectile_create_sprite(Actor *actor, u8 eventKey, s32 group) {
    SpriteEffectParams spawn;
    s32 secondFlag;
    s32 firstFlag;

    spawn.texture = 0x29;
    spawn.modes = 0xE03;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.fadeTime = 0x12;
    spawn.fadeRate = 0xE;
    if (random_u32() & 1) {
        firstFlag = 0x40;
    } else {
        firstFlag = 0;
    }
    if (random_u32() & 1) {
        secondFlag = 0x80;
    } else {
        secondFlag = 0;
    }
    spawn.flags = secondFlag | 1 | firstFlag | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x10000;
    spawn.primMode = 3;
    spawn.envMode = 3;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 0;
    spawn.resizeTime = 0x28;
    spawn.red = 0xDD;
    spawn.green = 0xD3;
    spawn.blue = 0xCD;
    spawn.colorAlpha = 0xFF;
    spawn.red2 = 0x57;
    spawn.green2 = 0x55;
    spawn.blue2 = 0x5A;
    spawn.intensity = 0xFF;
    spawn.gravity = 0.0f;
    spawn.resizeRate = 1.056747f;
    spawn.position.x = actor->x_position;
    spawn.position.y = actor->y_position;
    spawn.position.z = actor->z_position;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.alpha = (random_u32() % 56U) + 0xC8;
    spawn.timer = (random_u32() % 10U) + 0x1E;
    spawn.halfWidth = spawn.halfHeight = (random_fraction() * 50.0f) + 89.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    sprite_effect_create_with_ground(&spawn, 1, 0, 0, eventKey, group);
}

typedef struct LinkedTrailPoint {
    Vec3f position;
    f32 distance;
    u8 alpha;
    u8 unk_11[3];
} LinkedTrailPoint;

/* The selector chooses both the position callback and the copied target.
 * projectile_start_linked_sprite_trail passes an EffectOwner.
 * cutscene_launch_model_with_trail passes a CutsceneModelTrailTarget with a model pointer
 * in the first word and zero in the second. */
typedef union LinkedTrailTarget {
    EffectOwner owner;
    ModelEffect *model;
} LinkedTrailTarget;

typedef struct LinkedTrailState {
    SpriteEffect *sprite;
    LinkedTrailTarget *data;
    u8 selector;
} LinkedTrailState;

typedef struct LinkedTrailPayload {
    LinkedTrailState state;
    u8 unk_C[4];
    LinkedTrailTarget target;
} LinkedTrailPayload;

typedef s32 (*LinkedTrailPositionCallback)(TrailEffect *, Vec3f *);

s32 linked_trail_get_actor_position(TrailEffect *, Vec3f *);
s32 linked_trail_get_model_position(TrailEffect *, Vec3f *);
void linked_trail_actor_event(void *, s32, u8);

/*
 * This unit's complete .data section, 0x8008FB90-0x8008FBA0. Both tables use the
 * same selector. The link from cutscene_launch_model_with_trail uses row 1 and has no event handler.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
LinkedTrailPositionCallback gLinkedTrailPositionCallbacks[] = {
    linked_trail_get_actor_position,
    linked_trail_get_model_position,
};
void (*gLinkedTrailEventCallbacks[])(void *, s32, u8) = {
    linked_trail_actor_event,
    NULL,
};

void *trail_create_with_linked_sprite(void *source, u8 selector, u32 sourceSize, u8 eventKey, s32 group) {
    TrailEffectParams config; // trail_effect_create copies 0x1C bytes, including the unwritten last word.
    f32 size;
    LinkedTrailState initial;
    LinkedTrailState *state;
    SpriteEffectParams packet;
    LinkedTrailSpriteTextures choices;
    TrailEffect *result;
    s32 firstFlag;

    initial.sprite = 0;
    initial.data = 0;
    initial.selector = selector;
    config.capacity = 0x14;
    config.position = gVectorZero;
    config.timer = 0x12C;
    config.flags = 0x14;
    config.callbackSet = 0x10;
    config.updateCallback3 = 2;
    result = trail_effect_create(&config, sourceSize + 0x10, 0x14, 0, 0xE, 0xE,
                                 0, 0, NULL, eventKey, group);
    if (result != 0) {
        state = result->data;
        memcpy(state, &initial, sizeof(initial));
        state->data = &((LinkedTrailPayload *)state)->target;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess (other deleted tests also match) and firstFlag is not set yet.
        // It keeps firstFlag's $v1 busy in this block, so state is reloaded into $a3 at 0x151B73FC-0x151B7404; without
        // it state takes $v1 (score 15).
        if (firstFlag == 0) {
        }
        memcpy(&((LinkedTrailPayload *)state)->target, source, sourceSize);
        if (gLinkedTrailPositionCallbacks[selector](result, &result->position) == 0) {
            effect_destroy(result);
            return 0;
        }
        choices = gLinkedTrailSpriteTextures;
        packet.texture = choices.values[random_u32() & 3];
        packet.modes = 0x1303;
        packet.geometrySet = 0x200005;
        packet.geometryClear = 0;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red = 0xFF;
        packet.green = 0xFF;
        packet.blue = 0xFF;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0xFF;
        packet.green2 = 0xFF;
        packet.blue2 = 0xFF;
        packet.alpha = 0xFF;
        packet.intensity = 0xFF;
        size = random_fraction();
        packet.halfWidth = packet.halfHeight = size * 800.0f + 1700.0f;
        packet.position = config.position;
        packet.offset = gVectorZero;
        packet.velocity = gVectorZero;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.resizeTime = 1;
        packet.gravity = 0.0f;
        packet.resizeRate = 1.0f;
        firstFlag = (random_u32() & 1) ? 0x40 : 0;
        packet.flags = ((random_u32() & 1) ? 0x80 : 0) | firstFlag | 0x8000 | 0x4000 | 0x40000;
        packet.primMode = 6;
        packet.envMode = 5;
        packet.updateCallback = -1;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.viewMask = 0xFF;
        state->sprite = sprite_effect_create_with_ground(&packet, 1, 0, 0, eventKey, group);
    }
    return result;
}

s32 linked_trail_get_actor_position(TrailEffect *trail, Vec3f *position) {
    LinkedTrailState *container;
    EffectOwner *owner;
    Actor *actor;

    container = trail->data;
    owner = &container->data->owner;
    actor = owner->actor;
    if ((actor->interaction_state == 0) || (actor->unique_id != owner->actorKey)) {
        return 0;
    }
    position->x = actor->x_position;
    position->y = actor->y_position;
    position->z = actor->z_position;
    return 1;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(f32 *, f32, f32, f32);

typedef struct LinkedTrailTransform {
    u8 unk_0[4];
    f32 matrix[12];
    f32 translation[3];
    u8 unk_40[4];
} LinkedTrailTransform;

s32 linked_trail_get_model_position(TrailEffect *trail, Vec3f *position) {
    LinkedTrailTarget *target;
    LinkedTrailState *root;
    ModelEffect *model;
    LinkedTrailTransform local;

    root = trail->data;
    target = root->data;
    model = target->model;
    matrix_rotate(local.matrix, model->rotation.x,
                    model->rotation.y, model->rotation.z);
    local.translation[0] = model->position.x;
    local.translation[1] = model->position.y;
    local.translation[2] = model->position.z;
    local.matrix[0] *= model->xzScale;
    local.matrix[1] *= model->xzScale;
    local.matrix[2] *= model->xzScale;
    local.matrix[4] *= model->yScale;
    local.matrix[5] *= model->yScale;
    local.matrix[6] *= model->yScale;
    local.matrix[8] *= model->xzScale;
    local.matrix[9] *= model->xzScale;
    local.matrix[10] *= model->xzScale;
    matrix_transform_point(local.matrix, 0.0f, 0.0f, -250.0f, &position->x,
                  &position->y, &position->z);
    return 1;
}

s32 linked_trail_sample(TrailEffect *trail) {
    LinkedTrailState *state;
    LinkedTrailPoint *entries;
    Vec3f previous;
    Vec3f delta;
    f32 distance;

    state = trail->data;
    entries = trail->points;
    if (gFrameTicks > 0) {
        previous = trail->position;
        if (gLinkedTrailPositionCallbacks[state->selector](trail, &trail->position) == 0) {
            return 0;
        }
        if (state->sprite != 0) {
            state->sprite->position = trail->position;
        }
        delta.x = trail->position.x - previous.x;
        delta.y = trail->position.y - previous.y;
        delta.z = trail->position.z - previous.z;
        distance = vector_length(&delta);
        {
            LinkedTrailPoint *entry = &entries[trail->head];

            entry->position = trail->position;
            entry->distance = distance;
            entry->alpha = 0xFF;
        }
        trail->head++;
        if (trail->head == trail->capacity) {
            trail->head = 0;
        }
        trail->count++;
        if (trail->head == trail->tail) {
            trail->tail++;
            if (trail->tail == trail->capacity) {
                trail->tail = 0;
            }
            trail->count--;
        }
    }
    return 1;
}

s32 linked_trail_trim(TrailEffect *trail) {
    LinkedTrailPoint *entries;
    f32 total;
    f32 inverse;
    s32 count;

    entries = trail->points;
    count = trail->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        LinkedTrailPoint *entry;

        total = 0.0f;
        index = trail->head - 1;
        if (index < 0) index = trail->capacity - 1;
        if (index != trail->tail) {
            limit = 1198.0f;
            do {
                current = index;
                index--;
                if (index < 0) index = trail->capacity - 1;
                entry = &entries[current];
                total += entry->distance;
                if (limit < total) {
                    if (entry->distance != 0) {
                        LinkedTrailPoint *previous;
                        f32 ratio;
                        f32 px, py, pz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / entry->distance;
                        previous = &entries[index];
                        px = previous->position.x; py = previous->position.y; pz = previous->position.z;
                        dx = px - entry->position.x; dy = py - entry->position.y; dz = pz - entry->position.z;
                        previous->position.x = px - dx * ratio;
                        previous->position.y = py - dy * ratio;
                        previous->position.z = pz - dz * ratio;
                        entry->distance *= 1.0f - ratio;
                    }
                    if (index != trail->tail) {
                        do {
                            trail->tail++;
                            if (trail->tail == trail->capacity) {
                                trail->tail = 0;
                            }
                            trail->count--;
                        } while (index != trail->tail);
                    }
                    total = limit;
                }
            } while (index != trail->tail);
            count = trail->count;
        }
        if (total != 0) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (count >= 2) {
        f32 scale;
        f32 remaining;
        s32 index;

        index = trail->head;
        remaining = total;
        scale = 255.0f * inverse;
        do {
            LinkedTrailPoint *entry;

            index--;
            if (index < 0) index = trail->capacity - 1;
            entry = &entries[index];
            entry->alpha = remaining * scale;
            remaining -= entry->distance;
        } while (index != trail->tail);
    }
    return 1;
}

Gfx *linked_trail_draw(TrailEffect *trail, Gfx *gdl, s16 viewport) {
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    LinkedTrailPoint *entries;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    u8 curAlpha;
    u8 nextAlpha;
    Vtx_t *vtx;

    if (trail->count < 2) {
        return gdl;
    }
    entries = trail->points;
    double_buffer_get(trail->buffers, viewport, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = camera_get_position(viewport);
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[120], 0, 0, 0, 0, 0x78, 0, 0, &flag, 3);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
    gdl = render_set_combine_mode(gdl, 0x56, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &flag);
    previous = trail->head - 1;
    if (previous < 0) {
        previous = trail->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = trail->capacity - 1;
    }
    cur = entries[previous].position;
    curAlpha = entries[previous].alpha;
    next = entries[index].position;
    nextAlpha = entries[index].alpha;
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
    if (lengthSquared != 0.0f) {
        f32 scale = 29.0f / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = cur.x + normal.x;
    vtx->ob[1] = cur.y + normal.y;
    vtx->ob[2] = cur.z + normal.z;
    vtx->tc[0] = 5;
    vtx->tc[1] = 0;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = 0x1FA4;
    vtx->tc[1] = 0;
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
        if (lengthSquared != 0.0f) {
            f32 scale = 29.0f / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = 5;
        vtx->tc[1] = 0;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = 0x1FA4;
        vtx->tc[1] = 0;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 1, 3, 2, 0);
        previous = index;
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        if (previous != trail->tail) {
            cur = entries[previous].position;
            next = entries[index].position;
            nextAlpha = entries[index].alpha;
        }
    } while (previous != trail->tail);
    return gdl;
}

void linked_trail_event(TrailEffect *trail, s32 event, u8 kind) {
    LinkedTrailState *state;
    void (*callback)(void *, s32, u8);

    state = trail->data;
    callback = gLinkedTrailEventCallbacks[state->selector];
    if (callback != 0) {
        callback(trail, event, kind);
    }
}

void linked_trail_actor_event(void *trail, s32 event, u8 kind) {
    LinkedTrailState *state;
    EffectOwner *owner;
    s32 value;

    state = ((TrailEffect *)trail)->data;
    owner = &state->data->owner;
    if (kind == 0) {
        value = ((EffectEvent *)event)->subject.address;
        if ((value == (s32)owner->actor) ||
            (((EffectEvent *)event)->unk_04.key == owner->actorKey)) {
            effect_destroy(trail);
        }
    }
}

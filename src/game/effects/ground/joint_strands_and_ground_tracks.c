#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/joint_strands_and_ground_tracks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

typedef struct RibbonDrawOffset {
    f32 x;
    f32 z;
} RibbonDrawOffset;

typedef struct RibbonDrawPoint {
    Vec3f position;
    u8 unk_C[8];
    f32 wave;
    RibbonDrawOffset offset;
    f32 directionX;
    f32 directionZ;
} RibbonDrawPoint;

void double_buffer_get(void *, s16, s32, void **, u8 *);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

typedef struct RibbonDrawRing {
    u8 unk_00[0x25];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x55];
    u8 buffers[0x10];
    RibbonDrawPoint *points;
    Actor **target;
} RibbonDrawRing;

Gfx *ribbon_trail_draw(RibbonDrawRing *trail, Gfx *gdl, s16 viewport) {
    Actor **state;
    Vec3f next;
    Vec3f first;
    s32 index;
    s32 previous;
    RibbonDrawPoint *points;
    u8 flag;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstWave;
    f32 nextWave;
    RibbonDrawOffset nextOffset;
    RibbonDrawOffset firstOffset;
    Vtx_t *vtx;

    if (trail->count < 2) {
        return gdl;
    }
    state = trail->target;
    points = trail->points;
    if (*state != NULL && (*state)->jointMatrices == NULL) {
        return gdl;
    }
    double_buffer_get(trail->buffers, viewport, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    flag = 1;
    gdl = render_set_env_color(gdl, 0xED, 0xD2, 0x85, 0xC8, &flag);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
    gdl = render_set_combine_mode(gdl, 0x54, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
    previous = trail->head - 1;
    if (previous < 0) {
        previous = trail->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = trail->capacity - 1;
    }
    first = points[previous].position;
    firstWave = points[previous].wave;
    firstX = firstWave * points[previous].directionX;
    firstZ = firstWave * points[previous].directionZ;
    firstOffset = points[previous].offset;
    next = points[index].position;
    nextWave = points[index].wave;
    nextX = nextWave * points[index].directionX;
    nextZ = nextWave * points[index].directionZ;
    nextOffset = points[index].offset;
    vtx->ob[0] = first.x + firstOffset.x + firstX;
    vtx->ob[1] = first.y;
    vtx->ob[2] = first.z + firstOffset.z + firstZ;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = first.x - firstOffset.x + firstX;
    vtx->ob[1] = first.y;
    vtx->ob[2] = first.z - firstOffset.z + firstZ;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->ob[0] = next.x + nextOffset.x + nextX;
        vtx->ob[1] = next.y;
        vtx->ob[2] = next.z + nextOffset.z + nextZ;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - nextOffset.x + nextX;
        vtx->ob[1] = next.y;
        vtx->ob[2] = next.z - nextOffset.z + nextZ;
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
            // RULE-EXCEPTION: compiler-deleted, nothing after the pre-loop vertices reads first or firstOffset, so this in-loop refresh of both is dead; without first the score is 6026, without firstOffset 4856, without both 7422 (frame 0x90 not 0xa0)
            first = points[previous].position;
            // RULE-EXCEPTION: compiler-deleted, dead recompute whose loads end the uopt block after nextZ, giving the reference frame 0xa0 (two temp words) and its address registers; without it the frame is 0x98 (score 1059); a firstWave/firstX/firstZ triple also scores 0
            firstX = points[previous].wave * points[previous].directionX;
            // RULE-EXCEPTION: compiler-deleted, second half of the dead recompute above; without it the frame is 0x98 (score 1059)
            firstZ = points[previous].wave * points[previous].directionZ;
            next = points[index].position;
            nextWave = points[index].wave;
            nextX = nextWave * points[index].directionX;
            nextZ = nextWave * points[index].directionZ;
            nextOffset = points[index].offset;
            firstOffset = points[previous].offset;
        }
    } while (previous != trail->tail);
    return gdl;
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void ribbon_trail_event(TrailEffect *trail, s32 event, u8 kind) {
    void *state;

    state = trail->data;
    if (*(s32 *)state != 0) {
        effect_follow_owner_event(event, (s32) kind, (s32) state, (s32) state + 4, (s32) trail);
    }
}

f32 random_fraction(void);
f32 sinf(f32);
f32 cosf(f32);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
f32 camera_get_view_yaw(s32);
Vec3f *camera_get_position(s32);
void *memcpy(void *, const void *, u32);

void ground_vapor_create_near_camera(Actor *actor, f32 top, f32 bottom) {
    Camera *viewCamera;
    Vec3f position;
    f32 *camera;
    f32 yaw;
    f32 angle;
    f32 distance;
    GroundVaporState effect;
    TimedEffect *result;

    viewCamera = actor->camera;
    if (viewCamera != 0 && random_fraction() < 0.22200002f) {
        camera = (f32 *)camera_get_position(viewCamera->viewIndex);
        yaw = camera_get_view_yaw(viewCamera->viewIndex);
        angle = ((random_fraction() * 80.0f) + (yaw - 40.0f)) * 0.017453292f;
        distance = random_fraction() * 2000.0f;
        position.x = camera[0] - (sinf(angle) * distance);
        position.y = top;
        position.z = camera[2] - (cosf(angle) * distance);
        if (collision_find_ground(&position, 0, bottom, &gGroundVaporHit) != 0) {
            position.y = gGroundVaporHit.height;
            effect.position = position;
            effect.counter = 0.0f;
            result = timer_callback_object_create((s16)((random_u32() % 131U) + 0x33), -1, 0x20, -1, 1, 0, 0x10, 0xFF, 1);
            if (result != 0) {
                memcpy(result + 1, &effect, 0x10);
            }
        }
    }
}
typedef struct Model25TrailBurst {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, trailFlags, motionFlags, unk_3B;
    s32 callbacks[6];
    u8 intensity, alphaBase, alphaRange, unk_57;
    s32 lightAndRenderSettings[9];
    u8 colorModes[4];
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} Model25TrailBurst;

typedef struct Game1FC830ImpactBurst {
    s32 countBase, countRange;
    Vec3f origin;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 maxDistance;
    f32 sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    u8 kind;
} Game1FC830ImpactBurst;

void actor_matrix_decompose(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void trail_motion_emit(Model25TrailBurst *, u8, s32);
void liquid_splat_emit_by_rays(Game1FC830ImpactBurst *, u8, s32);
void collision_get_actor_ground(CollisionSurfaceHit *, void *);
void ground_points_run_callback(f32 *, f32, f32, f32 *, s32, u8, s32, u8, s32);

void actor_death_model_25_burst(Actor *owner, u8 eventKey, s32 group) {
    Vec3f angles;
    Vec3f position;
    Vec3f first;
    Vec3f second;

    position.x = owner->x_position;
    position.y = owner->y_position + 200.0f;
    position.z = owner->z_position;
    if (owner->jointMatrices) {
        actor_matrix_decompose((s32)owner->jointMatrices, (s32)&first.x, (s32)&first.y, (s32)&first.z,
                      (s32)&angles.x, (s32)&angles.y, (s32)&angles.z, (s32)&second.x,
                      (s32)&second.y, (s32)&second.z);
        {
            ModelEffectParams particle;
            Model25DeathPieces resources;
            u8 i;

            resources = gModel25DeathPieceModels;
            particle.groundOffset = 1.0f;
            particle.bounce = 0.64900005f;
            particle.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
            particle.xzScale = particle.yScale;
            particle.rotation = angles;
            particle.scale.x = 1.0f;
            particle.scale.y = 0.0f;
            particle.scale.z = 1.0f;
            particle.rotationSpeed.y = 0.0f;
            particle.callbackSet = 0;
            particle.visibility = 0;
            particle.alpha = 0xFF;
            particle.updateCallback2 = 0;
            particle.secondListCallback = 0;
            particle.wallCallback = 0;
            particle.expiredCallback = 0;
            particle.impactCallback = 0;
            particle.lightMode = 1;
            particle.actor = owner;
            particle.actorKey = owner->unique_id;
            particle.fadeTime = 0xC;
            particle.fadeRate = 0x15;
            particle.flags = 0x39E9;
            particle.updateCallback = 0xD;
            particle.matrixCallback = 2;
            particle.groundCallback = 7;
            for (i = 0; i < 7; i++) {
                particle.modelIndex = resources.ids[i];
                matrix_transform_offset(gModel25DeathPieceOffsets[i], &particle.position.x, (s32)owner->jointMatrices);
                math_spherical_to_vector(random_u32() & 0xFF, random_u32() % 25 - 0x40,
                              random_fraction() * 11.45f + 16.93f, &particle.velocity.x);
                particle.rotationSpeed.x = random_fraction() * 19.752f + -9.876f;
                particle.rotationSpeed.z = random_fraction() * 19.752f + -9.876f;
                particle.gravity = random_fraction() * 0.518f + -1.539f;
                particle.timer = random_u32() % 101 + 100;
                model_effect_create(&particle, 3, 0xFF, 0, eventKey, group);
            }
        }
        {
            Model25TrailBurst spray;

            spray.position = position;
            spray.widthBase = 8.0f;
            spray.widthRange = 13.0f;
            spray.gravityBase = 0.8f;
            spray.gravityRange = 0.4f;
            spray.speedBase = 23.0f;
            spray.speedRange = 7.0f;
            spray.countBase = 0xD;
            spray.countRange = 6;
            spray.yawBase = 0;
            spray.yawRange = 0xFF;
            spray.pitchBase = -0x40;
            spray.pitchRange = 0x32;
            spray.capacityBase = 3;
            spray.capacityRange = 2;
            spray.lifeBase = 0x28;
            spray.lifeRange = 0x19;
            spray.texture = 9;
            spray.trailFlags = 1;
            spray.motionFlags = 0x48;
            spray.callbacks[0] = 1;
            spray.callbacks[1] = 0;
            spray.callbacks[2] = 0;
            spray.callbacks[3] = 0;
            spray.callbacks[4] = 0;
            spray.callbacks[5] = 0;
            spray.intensity = 0;
            spray.alphaBase = 0x96;
            spray.alphaRange = 0x69;
            spray.lightAndRenderSettings[0] = 3;
            spray.lightAndRenderSettings[1] = 0xFF;
            spray.lightAndRenderSettings[2] = 0;
            spray.lightAndRenderSettings[3] = 0x220005;
            spray.lightAndRenderSettings[4] = 0x1D0600;
            spray.lightAndRenderSettings[5] = 3;
            spray.lightAndRenderSettings[6] = 0x3B;
            spray.lightAndRenderSettings[7] = 0x80;
            spray.lightAndRenderSettings[8] = 0x20;
            spray.colorModes[0] = 0;
            spray.colorModes[1] = 7;
            spray.fadeOutStart = 0xA;
            spray.fadeOutRate = 0x19;
            trail_motion_emit(&spray, eventKey, group);
        }
        {
            Game1FC830ImpactBurst burst;

            burst.countBase = 0xF;
            burst.countRange = 6;
            burst.origin = position;
            burst.angleBase = 0;
            burst.angleRange = 0xFF;
            burst.pitchBase = -0x1D;
            burst.pitchRange = 0x28;
            burst.lifeBase = 0x78;
            burst.lifeRange = 0x78;
            burst.kind = 2;
            burst.maxDistance = 375.0f;
            burst.sizeBase = 20.0f;
            burst.sizeRange = 40.0f;
            liquid_splat_emit_by_rays(&burst, eventKey, group);
        }
        {
            CollisionSurfaceHit hit;
            u8 mode;

            collision_get_actor_ground(&hit, owner);
            mode = 2;
            ground_points_run_callback(&position.x, position.y - 2000.0f, 200.0f, &hit.height, (random_u32() & 3) + 7, 0,
                          (s32)&mode, eventKey, group);
        }
    }
}

void joint_strands_stop(Actor *actor) {
    struct {
        void *actor;
        u8 actorKey;
    } event;

    event.actor = actor;
    event.actorKey = actor->unique_id;
    timed_effect_send_event(&event, 0x18);
}
void *memcpy(void *, const void *, u32);

/* The payload of the beam that lasts as long as the actor's animation. */
typedef struct JointStrandState {
    Actor *owner;
    u8 ownerKey;
    u8 unk_05;
    u16 animation;
    f32 widthScale;
    u8 alpha;
    u8 index;
} JointStrandState;           // size 0x10

void joint_strand_create(Actor *owner, u8 index, u8 eventKey, s32 group) {
    struct {
        JointStrandState beam;
        u32 unused;
    } packet;
    TimedEffect *result;

    packet.beam.owner = owner;
    packet.beam.ownerKey = owner->unique_id;
    packet.beam.widthScale = (owner->xz_scale +
                    owner->y_scale) * 0.5f;
    packet.beam.index = (u8)index;
    packet.beam.alpha = (random_u32() % 56U) + 0xC8;
    packet.beam.animation = owner->animationId.uh;
    result = timer_callback_object_create(0x12C, -1, 0x61, 4, 0, 0x31, 0x10, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0x10);
    }
}
void joint_strand_update(TimedEffect *effect) {
    Actor *owner;

    owner = ((JointStrandState *)(effect + 1))->owner;
    if (((JointStrandState *)(effect + 1))->animation != owner->animationId.uh) {
        effect->timer = -1;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct JointStrandEffect {
    u8 unk_00[0xE];
    s16 timer;
    u8 unk_10[4];
    u8 buffers[0x14];
    JointStrandState beam;
} JointStrandEffect;

s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);

// Draws a wavy six-segment beam between two points on the owner.
Gfx *joint_strand_draw(Gfx *gdl, JointStrandEffect *effect, s16 view) {
    JointStrandState *state;
    Vtx_t *vtx;
    s32 i;
    u8 changed;
    Vec3f *cameraPosition;
    f32 normalLengthSq;
    f32 scale;
    Actor *owner;
    Vec3f normal;
    f32 widthFactor;
    Vec3f start;
    Vec3f end;
    Vec3f direction;
    f32 dx, dy, dz;
    Vec3f current;
    f32 t;
    f32 count;
    f32 length;
    f32 fade;
    f32 stepX, stepY, stepZ;
    f32 angle;
    f32 baseWidth;
    f32 wave;

    state = &effect->beam;
    owner = state->owner;
    if (owner->interaction_state == 0 || owner->unique_id != state->ownerKey) {
        effect->timer = -1;
        return gdl;
    }
    if (owner->jointMatrices == NULL) {
        return gdl;
    }
    double_buffer_get(effect->buffers, view, 0x1C0, (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    changed = 1;
    matrix_transform_offset(&gJointStrandStarts[state->index].x, &start.x, (s32)&owner->jointMatrices[2]);
    matrix_transform_offset(&gJointStrandEnd.x, &end.x,
                            (s32)&owner->jointMatrices[gJointStrandEndJoints[state->index]]);
    cameraPosition = camera_get_position(view);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x60600);
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[127], 0, 0, 0, 0, 0x7F, 0, 0, &changed, 3);
    gdl = render_set_combine_mode(gdl, 0x3B, &changed);
    gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, state->alpha, &changed);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &changed);
    direction.x = end.x - start.x;
    direction.y = end.y - start.y;
    direction.z = end.z - start.z;
    length = vector_length(&direction);
    dx = direction.x * 0.5f + start.x - cameraPosition->x;
    dy = direction.y * 0.5f + start.y - cameraPosition->y;
    dz = direction.z * 0.5f + start.z - cameraPosition->z;
    normal.x = direction.y * dz - dy * direction.z;
    normal.y = direction.z * dx - dz * direction.x;
    normal.z = direction.x * dy - dx * direction.y;
    normalLengthSq = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (normalLengthSq == 0.0f) {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    } else {
        baseWidth = 35.0f;
        scale = baseWidth * state->widthScale / sqrtf(normalLengthSq);
        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    }
    stepX = direction.x * 0.16666667f;
    stepY = direction.y * 0.16666667f;
    stepZ = direction.z * 0.16666667f;
    if (length < 20.0f) {
        fade = 0.0f;
    } else if (length < 70.0f) {
        fade = (length - 20.0f) * 0.02f * 0.6f;
    } else {
        fade = 0.6f;
    }
    // RULE-EXCEPTION: layout, the four initialisers share the for line; on separate lines the &current address is set up before the hoisted 0x05000406 (0x151D03A4 ori $s6 precedes addiu $t2,$sp,0xDC) and the function scores 60
    current = start; angle = 0.0f; t = 0.0f; count = 0.0f; for (i = 0; i != 6;) {
        wave = sinf(angle);
        widthFactor = 1.0f - wave * fade;
        vtx[0].ob[0] = normal.x * widthFactor + current.x;
        vtx[0].ob[1] = normal.y * widthFactor + current.y;
        vtx[0].ob[2] = normal.z * widthFactor + current.z;
        vtx[0].cn[0] = 0xFF;
        vtx[0].cn[1] = 0xFF;
        vtx[0].cn[2] = 0xFF;
        vtx[0].cn[3] = 0xFF;
        vtx[0].tc[0] = 0;
        vtx[0].tc[1] = t;
        vtx++;
        vtx[0].ob[0] = current.x - normal.x * widthFactor;
        vtx[0].ob[1] = current.y - normal.y * widthFactor;
        vtx[0].ob[2] = current.z - normal.z * widthFactor;
        vtx[0].cn[0] = 0xFF;
        vtx[0].cn[1] = 0xFF;
        vtx[0].cn[2] = 0xFF;
        vtx[0].cn[3] = 0xFF;
        vtx[0].tc[0] = 0x7C0;
        vtx[0].tc[1] = t;
        vtx++;
        wave = sinf(angle + 0.5235988f);
        widthFactor = 1.0f - wave * fade;
        vtx[0].ob[0] = current.x + stepX - normal.x * widthFactor;
        vtx[0].ob[1] = current.y + stepY - normal.y * widthFactor;
        vtx[0].ob[2] = current.z + stepZ - normal.z * widthFactor;
        vtx[0].cn[0] = 0xFF;
        vtx[0].cn[1] = 0xFF;
        vtx[0].cn[2] = 0xFF;
        vtx[0].cn[3] = 0xFF;
        vtx[0].tc[0] = 0x7C0;
        vtx[0].tc[1] = t + 341.33334f;
        vtx++;
        vtx[0].ob[0] = current.x + stepX + normal.x * widthFactor;
        vtx[0].ob[1] = current.y + stepY + normal.y * widthFactor;
        vtx[0].ob[2] = current.z + stepZ + normal.z * widthFactor;
        vtx[0].cn[0] = 0xFF;
        vtx[0].cn[1] = 0xFF;
        vtx[0].cn[2] = 0xFF;
        vtx[0].cn[3] = 0xFF;
        vtx[0].tc[0] = 0;
        vtx[0].tc[1] = t + 341.33334f;
        vtx++;
        i++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
        current.x += stepX;
        current.y += stepY;
        current.z += stepZ;
        angle += 0.5235988f;
        t += 341.33334f;
        count += 0.16666667f;
    }
    return gdl;
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void joint_strand_event(void *effect, u8 *event, u8 code) {
    EffectOwner *owner;
    Actor *actor;

    owner = (EffectOwner *)((TimedEffect *)effect + 1);
    if ((code == 0) || (code == 0x18)) {
        actor = ((EffectEvent *)event)->subject.actor;
        if ((actor == owner->actor) ||
            (((EffectEvent *)event)->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    } else if (code == 0x2D) {
        if (owner->actor == ((EffectEvent *)event)->subject.actor) {
            owner->actor = ((EffectEvent *)event)->unk_04.actor;
            owner->actorKey = ((EffectEvent *)event)->unk_09;
            return;
        }
        if (owner->actor == ((EffectEvent *)event)->unk_04.actor) {
            owner->actor = ((EffectEvent *)event)->subject.actor;
            owner->actorKey = ((EffectEvent *)event)->unk_08;
        }
    }
}
typedef struct JointSprayCone {
    u8 flags;
    u8 unk_01[3];
    Vec3f normal;
    Vec3f tangent0;
    Vec3f tangent1;
    f32 spread;
} JointSprayCone;

typedef struct JointSprayDrops {
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 gravityBase;
    f32 gravityRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_26[2];
    f32 sizeBase;
    f32 sizeRange;
    u8 unk_30;
    u8 kind;
    u8 unk_32[2];
    f32 landingChance;
    u8 wobble;
    u8 unk_39[3];
    f32 bounceChance;
} JointSprayDrops;

typedef struct JointSprayTrails {
    Vec3f position;
    f32 widthBase, widthRange;
    f32 gravityBase, gravityRange;
    f32 speedBase, speedRange;
    s16 countBase, countRange;
    s16 capacityBase, capacityRange;
    s16 lifeBase, lifeRange;
    s16 alphaBase, alphaRange;
    u8 kind;
    u8 unk_35[3];
    f32 chance;
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} JointSprayTrails;

typedef struct JointSpraySprite {
    u8 unk_00[0xA8];
    void *trail;
} JointSpraySprite;

void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
void collision_get_actor_ground(CollisionSurfaceHit *, void *);
void liquid_drop_emit_in_cone(void *, JointSprayDrops *, s32, u8, s32);
void liquid_trail_emit_in_cone(void *, JointSprayTrails *, void *, u8, s32);
s32 particle_cone_normalize(void *);
void particle_cone_random_direction(u8 *, f32, f32 *);
void *trail_create_from_actor_or_sprite(void *, s32, u8, u8, s32);

void actor_create_joint_2_spray(Actor *actor, u8 eventKey, s32 group) {
    Vec3f position;
    Vec3f direction;
    CollisionSurfaceHit ground;
    JointSprayCone emitter;

    if (actor->jointMatrices != NULL) {
        {
            const f32 *sources[2];
            f32 *outputs[2];

            sources[0] = &gJointSprayOrigin.x;
            sources[1] = &gJointSprayTarget.x;
            outputs[0] = &position.x;
            outputs[1] = &direction.x;
            matrix_transform_offsets(sources, outputs, (s32)&actor->jointMatrices[2], 2);
            direction.x -= position.x;
            direction.y -= position.y;
            direction.z -= position.z;
        }
        collision_get_actor_ground(&ground, actor);
        emitter.flags = 0;
        emitter.normal = direction;
        emitter.tangent0 = emitter.tangent1 = gVectorZero;
        {
            JointSprayDrops burst;

            burst.position = position;
            burst.countBase = 6;
            burst.countRange = 8;
            burst.directionBase = 0.04f;
            burst.directionRange = 0.03f;
            burst.lifeBase = 0x1E;
            burst.lifeRange = 0x1E;
            burst.gravityBase = -1.4670001f;
            burst.gravityRange = 0.75600004f;
            burst.alphaBase = 0x9B;
            burst.alphaRange = 0x64;
            burst.sizeBase = 403.0f;
            burst.sizeRange = 455.0f;
            burst.unk_30 = 1;
            burst.kind = 2;
            burst.landingChance = 0.0f;
            burst.wobble = 1;
            burst.bounceChance = 0.0f;
            emitter.spread = 750.0f;
            liquid_drop_emit_in_cone(&emitter, &burst, (s32)&ground, eventKey, group);
        }
        {
            JointSprayTrails spray;

            spray.position = position;
            spray.countBase = 0xF;
            spray.countRange = 8;
            spray.capacityBase = 3;
            spray.capacityRange = 2;
            spray.lifeBase = 0x1E;
            spray.lifeRange = 0x19;
            spray.alphaBase = 0x9B;
            spray.alphaRange = 0x64;
            spray.chance = 0.0f;
            spray.fadeOutStart = 0x10;
            spray.fadeOutRate = 0xF;
            spray.groundMaterial = 0;
            spray.kind = 2;
            /* RULE-EXCEPTION: same-value store, the reference stores 750.0f to emitter.spread again at 0x151D0C78 (swc1 $fs1,0x1A8($sp)); dropping it scores 1021 */
            emitter.spread = 750.0f;
            spray.widthBase = 10.0f;
            spray.widthRange = 25.0f;
            spray.gravityBase = 1.253f;
            spray.gravityRange = 0.823f;
            spray.speedBase = 0.035f;
            spray.speedRange = 0.031999998f;
            liquid_trail_emit_in_cone(&emitter, &spray, &ground, eventKey, group);
        }
        if (particle_cone_normalize(&emitter) != 0) {
            s32 count;
            SpriteEffectParams packet;
            f32 speedFactor;
            JointSpraySprite *result;

            emitter.spread = 1000.0f;
            count = random_u32() % 6U + 5;
            packet.texture = 0x3E;
            packet.modes = 0x2203;
            packet.geometrySet = 0x200005;
            packet.geometryClear = 0;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.red = 0;
            packet.green = 0;
            packet.blue = 0;
            packet.colorAlpha = 0xFF;
            packet.red2 = 0;
            packet.green2 = 0;
            packet.blue2 = 0;
            packet.alpha = 0;
            packet.intensity = 0xFF;
            packet.position = position;
            packet.offset = gVectorZero;
            packet.resizeTime = 1;
            packet.flags = 0xC007;
            packet.resizeRate = 1.0f;
            packet.timer = random_u32() % 11U + 0x28;
            packet.fadeTime = 1;
            packet.fadeRate = 0xFF;
            packet.primMode = 6;
            packet.envMode = 8;
            packet.drawCallback = -1;
            packet.updateCallback = -1;
            packet.expiredCallback = -1;
            packet.callbackSet = 0xB;
            packet.visibility = 0;
            packet.viewMask = 0xFF;
            packet.minSize = 0;
            packet.halfHeight = 0.0f;
            packet.halfWidth = 0.0f;
            packet.maxSize = 10000.0f;
            while (count != 0) {
                speedFactor = random_fraction() * 0.04f + 0.049999997f;
                particle_cone_random_direction((u8 *)&emitter, speedFactor, &packet.velocity.x);
                packet.gravity = random_fraction() * 1.34f + -2.329f;
                result = sprite_effect_create_with_ground(&packet, 1, NULL, 4, eventKey, group);
                if (result != NULL) {
                    result->trail = trail_create_from_actor_or_sprite(NULL, (s32)result, 0, eventKey, group);
                }
                count--;
            }
        }
    }
}
void joint_spray_destroy_trail(SpriteEffect *sprite) {
    void **trail = (void **)(sprite + 1);

    if (*trail != 0) {
        effect_destroy((void *)*trail);
    }
}

void joint_spray_sprite_free_later(void *sprite) {
    joint_spray_destroy_trail(*(void **)&sprite);
    sprite_effect_free_later(sprite);
}
void joint_spray_sprite_free(void *sprite) {
    joint_spray_destroy_trail(sprite);
    sprite_effect_free(sprite);
}

typedef s32 (*GroundTrackPointCallback)(void *, Vec3f *);

typedef struct GroundTrackState {
    Actor *actor;
    u8 actorKey;
    u8 unk_5[3];
    TrailEffect *trail;
    Vec3f previous;
    Vec3f position;
    Vec3f delta;
    f32 distance;
    u8 pointCallback;
    u8 unk_35[3];
    u8 unk_38[4];
} GroundTrackState;

void actor_ground_track_create(Actor *actor, u8 pointCallback, u8 eventKey, s32 group) {
    GroundTrackState packet;
    register void *result;

    packet.actor = actor;
    packet.actorKey = actor->unique_id;
    packet.trail = NULL;
    if (gGroundTrackPointCallbacks[pointCallback](actor, &packet.position) == 0) {
        packet.position = gVectorZero;
    }
    packet.previous = packet.position;
    packet.delta = gVectorZero;
    packet.distance = 0.0f;
    packet.pointCallback = pointCallback;
    result = timer_callback_object_create(0x12C, -1, 0x5F, -1, 0, 0x48, 0x38, eventKey, group);
    if (result != 0) {
        memcpy((TimedEffect *)result + 1, &packet, 0x38);
    }
}
s32 ground_track_get_actor_point(Actor *actor, Vec3f *position) {
    position->x = actor->x_position;
    position->y = (actor->groundY + 8.0f);
    position->z = actor->z_position;
    return 1;
}
s32 ground_track_transform_point(Actor *arg0, s32 arg1, u8 arg2);

void ground_track_get_positive_x_point(Actor *actor, s32 position) {
    ground_track_transform_point(actor, position, 0);
}
void ground_track_get_negative_x_point(Actor *actor, s32 position) {
    ground_track_transform_point(actor, position, 1);
}
void matrix_transform_offset(const f32 *, f32 *, s32);

s32 ground_track_transform_point(Actor *actor, s32 position, u8 index) {
    if (actor->jointMatrices == NULL) {
        return 0;
    }
    matrix_transform_offset(&gGroundTrackRootOffsets[index].x, (f32 *)position, (s32)actor->jointMatrices);
    return 1;
}
s32 material_get_kind(s32);
void ground_track_end_strip();
void ground_track_start_strip(struct TimedEffect *);

typedef struct GroundTrackOwnerLink {
    TimedEffect *effect;    // that made the trail
} GroundTrackOwnerLink;

void actor_ground_track_update(TimedEffect *effect) {
    GroundTrackState *packet;
    Actor *actor;
    u8 failed;
    s32 materialKind;

    packet = (GroundTrackState *)(effect + 1);
    actor = packet->actor;
    failed = 0;
    if (actor->interaction_state == 0 || actor->unique_id != packet->actorKey) {
        effect->timer = -1;
        return;
    }
    packet->previous = packet->position;
    if (gGroundTrackPointCallbacks[packet->pointCallback](actor, &packet->position) == 0) {
        failed = 1;
        packet->position = packet->previous;
    }
    packet->delta.x = packet->position.x - packet->previous.x;
    packet->delta.y = packet->position.y - packet->previous.y;
    packet->delta.z = packet->position.z - packet->previous.z;
    packet->distance = vector_length(&packet->delta);
    materialKind = material_get_kind(actor->groundMaterial);
    if (packet->distance > 300.0f || packet->distance <= 0.0f ||
        actor->heightAboveGround != 0.0f || actor->in_water != 0 ||
        materialKind == 5 || materialKind == 6 || materialKind == 9 || materialKind == 13 || materialKind == 14) {
        failed = 1;
    }
    if (failed != 0) {
        ground_track_end_strip(effect);
        return;
    }
    if (packet->trail == NULL) {
        ground_track_start_strip(effect);
    }
}

void actor_ground_track_event(s32 effect, s32 event, u8 code) {
    effect_follow_owner_event(event, (s32) code, effect + 0x28, effect + 0x2C, effect);
}
void ground_track_end_strip();

void ground_track_release_strip() {
    ground_track_end_strip();
}

void actor_ground_track_free_later(void *effect) {
    ground_track_release_strip(effect);
    timed_effect_free_later(effect);
}

void actor_ground_track_free(void *effect) {
    ground_track_release_strip(effect);
    timed_effect_free(effect);
}
void ground_track_end_strip(TimedEffect *effect) {
    GroundTrackOwnerLink *ownerLink;
    GroundTrackState *packet;

    packet = (GroundTrackState *)(effect + 1);
    if (packet->trail != 0) {
        ownerLink = packet->trail->data;
        packet->trail->updateCallback2 = 0;
        packet->trail->flags &= 0xFFFD;
        packet->trail->flags |= 8;
        packet->trail->flags |= 1;
        packet->trail->timer = 0x28;
        ownerLink->effect = 0;
        packet->trail = 0;
    }
}
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);

void ground_track_start_strip(TimedEffect *effect) {
    GroundTrackState *link;
    struct {
        TimedEffect *owner;
        f32 textureT;
        u8 alpha;
        u8 unk_09[3];
        f32 limit;
        f32 widthBase;
        f32 widthRange;
        f32 maxAlpha;
        f32 actorScale;
    } trail;
    TrailEffectParams params;
    Actor *actor;
    TrailEffect *result;

    link = (GroundTrackState *)(effect + 1);
    actor = link->actor;
    trail.owner = effect;
    trail.alpha = 0xFF;
    trail.textureT = 0.0f;
    if (actor->id == 0x25) {
        trail.limit = 800.0f;
        trail.widthBase = 36.0f;
        trail.widthRange = 50.0f;
        trail.maxAlpha = 200.0f;
    } else {
        if (gViewLastIndex > 0) {
            trail.limit = 260.0f;
        } else {
            trail.limit = 500.0f;
        }
        trail.widthBase = 40.0f;
        trail.widthRange = 40.0f;
        trail.maxAlpha = 180.0f;
    }
    trail.actorScale = link->actor->xz_scale;
    params.capacity = 0x19;
    params.position = link->position;
    params.timer = 0x12C;
    params.flags = 0x36;
    params.callbackSet = 0x13;
    params.updateCallback3 = 6;
    params.groundMaterial = 0;
    result = trail_effect_create(&params, sizeof(trail), 0x28, 0, 0x11, 0x12, 0, 0, NULL, effect->eventKey,
                                 effect->link.group);
    if (result != NULL) {
        memcpy(result->data, &trail, sizeof(trail));
        link->trail = result;
    }
}

/*
 * This unit's complete .data section, 0x8008FC30-0x8008FC3C plus end-of-object padding to 0x8008FC40.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gGroundTrackPointCallbacks[])(void *, Vec3f *) = {
    (GroundTrackPointCallback)ground_track_get_actor_point,
    (GroundTrackPointCallback)ground_track_get_positive_x_point,
    (GroundTrackPointCallback)ground_track_get_negative_x_point,
};

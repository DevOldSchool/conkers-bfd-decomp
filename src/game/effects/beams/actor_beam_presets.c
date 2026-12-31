#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/actor_beam_presets.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

void *memcpy(void *, const void *, u32);
s32 triangle_get_normal(void *, void *, void *, void *);
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void *actor_beam_surface_build_vertices(BeamEffect *surface, s16 view) {
    ActorBeamSurfaceState *state;
    Vtx_t *vertices;
    void *result;
    Vec3f first;
    Vec3f second;
    u8 fresh;

    double_buffer_get(surface->vertexBuffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(surface->vertexBuffers[view], surface->templateVertices, 0x40U);
            memcpy((Vtx_t *)surface->vertexBuffers[view] + 4, surface->templateVertices, 0x40U);
        }
    } else {
        return NULL;
    }
    {
        state = (ActorBeamSurfaceState *)(surface + 1);
        if (!(state->flags & 1)) {
            return NULL;
        }
        if (triangle_get_normal(state->hit.data, &first, &second, NULL) == 0) {
            return NULL;
        }
        vector_normalize(&first.x, &first.x, NULL, NULL);
        vector_normalize(&second.x, &second.x, NULL, NULL);
        first.x *= surface->width;
        first.y *= surface->width;
        first.z *= surface->width;
        second.x *= surface->height;
        second.y *= surface->height;
        second.z *= surface->height;
        vertices[0].ob[0] = (s32)(second.x + (surface->position.x - first.x));
        vertices[0].ob[1] = (s32)(second.y + (surface->position.y - first.y));
        vertices[0].ob[2] = (s32)(second.z + (surface->position.z - first.z));
        vertices[0].flag = 0;
        vertices[1].ob[0] = (s32)(second.x + (first.x + surface->position.x));
        vertices[1].ob[1] = (s32)(second.y + (first.y + surface->position.y));
        vertices[1].ob[2] = (s32)(second.z + (first.z + surface->position.z));
        vertices[1].flag = 0;
        vertices[2].ob[0] = (s32)((surface->position.x + first.x) - second.x);
        vertices[2].ob[1] = (s32)((surface->position.y + first.y) - second.y);
        vertices[2].ob[2] = (s32)((surface->position.z + first.z) - second.z);
        vertices[2].flag = 0;
        vertices[3].ob[0] = (s32)((surface->position.x - first.x) - second.x);
        vertices[3].ob[1] = (s32)((surface->position.y - first.y) - second.y);
        vertices[3].ob[2] = (s32)((surface->position.z - first.z) - second.z);
        vertices[3].flag = 0;
        return result;
    }
}
typedef struct ActorBeamAnimation {
    u8 unk_0[0x24];
    SpriteEffect *startSprite;
    BeamEffect *surfaceGlow;
    u8 *light;
    u8 unk_30[4];
    SpriteEffect *endSprite;
    f32 width, targetWidth, widthBlend;
    u8 unk_44[0xC];
    f32 phase, phaseStep, textureS, scrollSpeed, targetSpeed, speedRange;
    f32 speedTimer, speedTimerRange, speedBlend;
    f32 alpha, targetAlpha, alphaBase, alphaRange, alphaTimer, alphaTimerRange, alphaBlend;
} ActorBeamAnimation;

f32 math_wrap_two_pi(f32);
f32 random_fraction(void);

s32 actor_beam_animate(u8 *beam) {
    ActorBeamAnimation *state;
    BeamEffect *surfaceGlow;
    LightEffect *light;
    SpriteEffect *endSprite;

    state = (ActorBeamAnimation *)((BeamEffect *)beam + 1);
    state->phase += state->phaseStep * gFrameTimeStep;
    state->phase = math_wrap_two_pi(state->phase);
    state->textureS += state->scrollSpeed * gFrameTimeStep;
    while (state->textureS > 32767.0f) {
        state->textureS -= 65536.0f;
    }
    while (state->textureS < -32768.0f) {
        state->textureS += 65536.0f;
    }
    state->speedTimer -= gFrameTimeStep;
    if (state->speedTimer < 0.0f) {
        state->speedTimer = random_fraction() * state->speedTimerRange;
        state->targetSpeed = random_fraction() * (2.0f * state->speedRange) - state->speedRange;
    }
    state->scrollSpeed += (state->targetSpeed - state->scrollSpeed) * state->speedBlend;
    state->width += (state->targetWidth - state->width) * state->widthBlend;
    if (state->surfaceGlow != NULL) {
        surfaceGlow = state->surfaceGlow;
        surfaceGlow->width = surfaceGlow->height =
            (random_fraction() * 0.2f + 0.4f) * state->width;
    }
    state->alphaTimer -= gFrameTimeStep;
    if (state->alphaTimer < 0.0f) {
        state->alphaTimer = random_fraction() * state->alphaTimerRange;
        state->targetAlpha = random_fraction() * state->alphaRange + state->alphaBase;
    }
    state->alpha += (state->targetAlpha - state->alpha) * state->alphaBlend;
    beam[0x5C] = state->alpha;
    if (state->surfaceGlow != NULL) {
        state->surfaceGlow->alpha = beam[0x5C];
    }
    if (state->startSprite != NULL) {
        state->startSprite->alpha = beam[0x5C];
    }
    if (state->light != NULL) {
        light = (LightEffect *)state->light;
        light->light->range = (random_u32() & 3) + 2;
    }
    if (state->endSprite != NULL) {
        endSprite = state->endSprite;
        endSprite->halfWidth = endSprite->halfHeight = random_fraction() * 10.0f + 120.0f;
    }
    return 1;
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 actor_beam_start_sprite_pulse(SpriteEffect *startSprite, s32 previousPosition) {
    f32 heightWave;
    f32 *state;
    f32 widthWave;

    state = (f32 *)(startSprite + 1);
    widthWave = sinf(state[6]);
    heightWave = sinf(state[7]);
    state[0] = state[4] * widthWave + state[2];
    state[1] = state[5] * heightWave + state[3];
    state[6] += state[8] * gFrameTimeStep;
    state[7] += state[9] * gFrameTimeStep;
    state[6] = math_wrap_two_pi(state[6]);
    state[7] = math_wrap_two_pi(state[7]);
    return 1;
}
typedef struct {
    u8 unk_0[0x78];
    u8 currentAction;
} ActorBeamPresetAction;

typedef struct ActorBeamPresetOwner {
    u8 unk_0[4];
    u8 modelIndex;
    u8 unk_5[0x317];
    ActorBeamPresetAction *extension;
} ActorBeamPresetOwner;

s32 beam_effect_create_for_actor(void *, void *, void *, u8, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);

s32 beam_effect_create_preset(ActorBeamPresetOwner *owner, s16 lifetime, u8 preset, u8 aimed, u8 eventKey, s32 group) {
    s32 offset;
    s32 green;
    s32 red;

    if (owner == 0) {
        return 0;
    }
    switch (owner->modelIndex) {
    case 0x58:
    case 0x5B:
    case 0x80:
        red = 0x32;
        green = 0xFF;
        break;
    case 0x5A:
    case 0x5F:
    case 0x74:
    case 0x75:
    case 0x7A:
        red = 0xFF;
        green = 0;
        break;
    default:
        if (owner->extension->currentAction == 0x3B) {
            red = 0xFF;
            green = 0;
        } else {
            red = 0x32;
            green = 0xFF;
        }
        break;
    }
    offset = preset * 0xC;
    return beam_effect_create_for_actor(owner, (u8 *)gBeamPresetStarts + offset, (u8 *)gBeamPresetEnds + offset,
                                        gBeamPresetJoints[preset], lifetime, red, green, 0, 20.0f, (f32) 20,
                                        4.0f, 0.08f, aimed, eventKey, group);
}
void beam_effect_send_event();

void beam_effect_send_owner_event(Actor *owner) {
    struct {
        void *actor;
        u8 actorKey;
    } event;

    event.actor = owner;
    event.actorKey = owner->unique_id;
    beam_effect_send_event(&event.actor, 0x1A, owner);
}
typedef struct ActorBeamViewExtension {
    u8 unk_0[0x197];
    u8 firstPersonView;
} ActorBeamViewExtension;

typedef struct ActorBeamViewOwner {
    u8 unk_0[0x31C];
    ActorBeamViewExtension *extension;
} ActorBeamViewOwner;

typedef struct ActorBeamViewParams {
    ActorBeamViewOwner *owner;
    u8 unk_04[0x1E];
    u8 viewIndex;
} ActorBeamViewParams;

/* The beam that a flare or a sprite belongs to. */
typedef struct ActorBeamViewParent {
    BeamEffect beam;
    ActorBeamViewParams payload;
} ActorBeamViewParent;

typedef struct ActorBeamStartView {
    u8 unk_0[0xD0];
    ActorBeamViewParent *parent;
    u8 flags;
} ActorBeamStartView;

s32 actor_beam_start_sprite_visible(ActorBeamStartView *startSprite, s16 view) {
    ActorBeamViewParams *state;
    ActorBeamViewOwner *owner;

    state = &startSprite->parent->payload;
    if (view == state->viewIndex) {
        owner = state->owner;
        if ((owner == 0) || (owner->extension->firstPersonView != 0)) {
            return 0;
        }
    }
    if (!(startSprite->flags & 1)) {
        return 0;
    }
    return 1;
}
/* The payload of the puffs that actor_beam_create.c makes. */
typedef struct ActorBeamEndLink {
    BeamEffect *parent;
    u8 flags;               // bit 0: draw
} ActorBeamEndLink;

s32 actor_beam_end_sprite_visible(SpriteEffect *endSprite, s32 view) {
    if (!(((ActorBeamEndLink *)(endSprite + 1))->flags & 1)) {
        return 0;
    }
    return 1;
}

typedef struct ActorBeamFlareView {
    u8 unk_0[0x170];
    ActorBeamViewParent *parent;
    u8 flags;
} ActorBeamFlareView;

s32 actor_beam_flare_visible(ActorBeamFlareView *flare, s16 view) {
    ActorBeamViewParams *state;
    ActorBeamViewOwner *owner;

    state = &flare->parent->payload;
    if (view == state->viewIndex) {
        owner = state->owner;
        if ((owner == 0) || (owner->extension->firstPersonView != 0)) {
            return 0;
        }
    }
    if (!(flare->flags & 1)) {
        return 0;
    }
    return 1;
}

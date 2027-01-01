#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_collision.h"

/*
 * Reviewed source unit: src/game/effects/beams/actor_beam_vertices_and_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void sound_stop(u16);

/* The payload of the beam that holds the others; each of them clears its pointer here when it ends. */
typedef struct ActorBeamChildren {
    u8 unk_00[0x24];
    SpriteEffect *startSprite;
    BeamEffect *surfaceGlow;
    LightEffect *light;
    FlareBeamEffect *flare;
    SpriteEffect *endSprite;
    u8 unk_38[0x58];
    u16 sound;
} ActorBeamChildren;

void actor_beam_free_later(BeamEffect *beam) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(beam + 1);
    if (children->sound != 0) {
        sound_stop(children->sound);
    }
    if (children->surfaceGlow != NULL) {
        effect_destroy(children->surfaceGlow);
    }
    if (children->light != NULL) {
        effect_destroy(children->light);
    }
    if (children->startSprite != NULL) {
        effect_destroy(children->startSprite);
    }
    if (children->flare != NULL) {
        effect_destroy(children->flare);
    }
    if (children->endSprite != NULL) {
        effect_destroy(children->endSprite);
    }
    beam_effect_free_later(beam);
}

void actor_beam_free(BeamEffect *beam) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(beam + 1);
    if (children->surfaceGlow != NULL) {
        effect_free_now(children->surfaceGlow);
    }
    if (children->light != NULL) {
        effect_free_now(children->light);
    }
    if (children->startSprite != NULL) {
        effect_free_now(children->startSprite);
    }
    if (children->flare != NULL) {
        effect_free_now(children->flare);
    }
    if (children->endSprite != NULL) {
        effect_free_now(children->endSprite);
    }
    beam_effect_free(beam);
}

typedef struct ActorBeamStartLink {
    u8 unk_00[0x28];
    BeamEffect *parent;
} ActorBeamStartLink;

void actor_beam_surface_free_later(BeamEffect *surface) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(((ActorBeamSurfaceState *)(surface + 1))->parent + 1);
    children->surfaceGlow = NULL;
    beam_effect_free_later(surface);
}

void actor_beam_surface_free(BeamEffect *surface) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(((ActorBeamSurfaceState *)(surface + 1))->parent + 1);
    children->surfaceGlow = NULL;
    beam_effect_free(surface);
}

void actor_beam_light_free_later(LightEffect *light) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(*(BeamEffect **)(light + 1) + 1);
    children->light = NULL;
    light_effect_free_later(light);
}

void actor_beam_light_free(LightEffect *light) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(*(BeamEffect **)(light + 1) + 1);
    children->light = NULL;
    light_effect_free(light);
}

void actor_beam_start_sprite_free_later(SpriteEffect *startSprite) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(((ActorBeamStartLink *)(startSprite + 1))->parent + 1);
    children->startSprite = NULL;
    sprite_effect_free_later(startSprite);
}

void actor_beam_start_sprite_free(SpriteEffect *startSprite) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(((ActorBeamStartLink *)(startSprite + 1))->parent + 1);
    children->startSprite = NULL;
    sprite_effect_free(startSprite);
}

void actor_beam_flare_free_later(FlareBeamEffect *flare) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(*(BeamEffect **)(flare + 1) + 1);
    children->flare = NULL;
    flare_beam_free_later(flare);
}

void actor_beam_flare_free(FlareBeamEffect *flare) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(*(BeamEffect **)(flare + 1) + 1);
    children->flare = NULL;
    flare_beam_free(flare);
}
void actor_beam_end_sprite_free_later(SpriteEffect *endSprite) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(*(BeamEffect **)(endSprite + 1) + 1);
    children->endSprite = NULL;
    sprite_effect_free_later(endSprite);
}
void actor_beam_end_sprite_free(SpriteEffect *endSprite) {
    ActorBeamChildren *children;

    children = (ActorBeamChildren *)(*(BeamEffect **)(endSprite + 1) + 1);
    children->endSprite = NULL;
    sprite_effect_free(endSprite);
}
void *memcpy(void *, const void *, u32);
f32 sinf(f32);
Vec3f *camera_get_position(s32);
void segment_closest_point(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void matrix_transform_offset(const f32 *, f32 *, s32);

typedef struct ActorBeamSurface {
    u8 unk_0[0x34];
    Vec3f position;
    u8 unk_40[0x110 - 0x40];
    ActorBeamSurfaceState state;
} ActorBeamSurface;

typedef struct ActorBeamEndFlags {
    u8 unk_0[4];
    u8 flags;
} ActorBeamEndFlags;

typedef struct ActorBeamEndSprite {
    u8 unk_0[0x40];
    Vec3f position;
    u8 unk_4C[0xA8 - 0x4C];
    ActorBeamEndFlags state;
} ActorBeamEndSprite;

typedef struct ActorBeamStartSprite {
    u8 unk_0[0x38];
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    u8 unk_4C[0xA8 - 0x4C];
    f32 widthFactor;
    f32 heightFactor;
    u8 unk_B0[0xD4 - 0xB0];
    u8 flags;
} ActorBeamStartSprite;

typedef struct ActorBeamFlare {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x58 - 0x4C];
    s32 flags;
    u8 unk_5C[0x174 - 0x5C];
    u8 drawFlags;
} ActorBeamFlare;

typedef struct ActorBeamState {
    Actor *owner;
    u8 ownerKey;
    u8 unk_5[3];
    Vec3f start;
    Vec3f end;
    u8 joint;
    u8 actorIndex;
    u8 viewIndex;
    u8 flags;
    ActorBeamStartSprite *startSprite;
    ActorBeamSurface *surfaceGlow;
    LightEffect *light;
    ActorBeamFlare *flare;
    ActorBeamEndSprite *endSprite;
    f32 width;
    u8 unk_3C[8];
    f32 length;
    f32 textureRate;
    f32 textureAmplitude;
    f32 phase;
    u8 unk_54[4];
    f32 textureS;
} ActorBeamState;

typedef struct ActorBeamEffect {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x74];
    Vtx_t vertexTemplate[4];
    Vtx_t *buffers[4];
    ActorBeamState state;
} ActorBeamEffect;

s8 actor_beam_update_endpoints(ActorBeamEffect *beam) {
    s8 result;
    ActorBeamState *state;
    Actor *owner;
    u8 hitType;
    ActorBeamTriangle hitData;
    Vec3f delta;
    u8 hasHit;

    result = 1;
    owner = beam->state.owner;
    state = &beam->state;
    if (owner->interaction_state == 0 || owner->unique_id != state->ownerKey) {
        result = 0;
    } else {
        hasHit = 1;
        if (owner->jointMatrices != NULL && (gCutsceneState[0] != 1 || (owner->hiddenViews & 0xF) != 0xF)) {
            f32 (*matrix)[4][4] = &owner->jointMatrices[state->joint];

            matrix_transform_offset(&state->start.x, &beam->start.x, (s32)matrix);
            if (state->flags & 2) {
                hitType = ((ShotPath *)owner->extension->unk_B0)->type;
                if (hitType != 0) {
                    beam->end = ((ShotPath *)owner->extension->unk_B0)->hit;
                    state->length = ((ShotPath *)owner->extension->unk_B0)->dist;
                    hitData = *(ActorBeamTriangle *)((ShotPath *)owner->extension->unk_B0)->surface;
                    delta.x = beam->end.x - beam->start.x;
                    delta.y = beam->end.y - beam->start.y;
                    delta.z = beam->end.z - beam->start.z;
                } else {
                    hasHit = 0;
                    hitType = 2;
                    state->length = 2000.0f;
                    delta.x = ((ShotPath *)owner->extension->unk_B0)->end.x * 2000.0f;
                    delta.y = ((ShotPath *)owner->extension->unk_B0)->end.y * 2000.0f;
                    delta.z = ((ShotPath *)owner->extension->unk_B0)->end.z * 2000.0f;
                    beam->end.x = beam->start.x + delta.x;
                    beam->end.y = beam->start.y + delta.y;
                    beam->end.z = beam->start.z + delta.z;
                }
            } else {
                Vec3f end;
                s32 surface;

                matrix_transform_offset(&state->end.x, &end.x, (s32)matrix);
                end.x -= beam->start.x;
                end.y -= beam->start.y;
                end.z -= beam->start.z;
                if (collision_cast_ray(beam->start.x, beam->start.y, beam->start.z, end.x, end.y, end.z, &surface,
                                  hitData.data, &beam->end.x, &beam->end.y, &beam->end.z, NULL, NULL, NULL,
                                      0.0f) != 0) {
                    hitType = 1;
                    delta.x = beam->end.x - beam->start.x;
                    delta.y = beam->end.y - beam->start.y;
                    delta.z = beam->end.z - beam->start.z;
                    state->length = vector_length(&delta);
                } else {
                    hitType = 0;
                }
            }
        } else {
            hitType = 0;
        }
        if (hitType != 0) {
            state->flags |= 1;
            if (state->surfaceGlow != NULL) {
                ActorBeamSurface *surfaceGlow = state->surfaceGlow;
                ActorBeamSurfaceState *surfaceState = &surfaceGlow->state;
                f32 length;

                if (hitType == 1 && hasHit) {
                    length = state->length;
                    if (length > 40.0f) {
                        f32 inv = 1.0f / length;
                        // RULE-EXCEPTION: frame, the reference spills state at sp+0x5C below 19 untouched homes
                        // (0x60-0xA8); offset fills three of them, without it the frame is 0xE0, not 0xF0 (score 688)
                        Vec3f offset;

                        offset.x = delta.x * inv * 20.0f;
                        surfaceGlow->position.x = beam->end.x - offset.x;
                        offset.y = delta.y * inv * 20.0f;
                        surfaceGlow->position.y = beam->end.y - offset.y;
                        offset.z = delta.z * inv * 20.0f;
                        surfaceGlow->position.z = beam->end.z - offset.z;
                    } else {
                        surfaceGlow->position = beam->end;
                    }
                    surfaceState->hit = hitData;
                    surfaceState->flags |= 1;
                } else {
                    surfaceState->flags &= ~1;
                }
            }
            if (state->endSprite != NULL) {
                ActorBeamEndSprite *endSprite = state->endSprite;
                ActorBeamEndFlags *endState = &endSprite->state;

                if ((hitType == 2 || hitType == 3) && hasHit) {
                    endSprite->position = beam->end;
                    endState->flags |= 1;
                } else {
                    endState->flags &= ~1;
                }
            }
            if (state->light != NULL) {
                LightEffect *light = state->light;

                light->light->position[0] = beam->end.x;
                light->light->position[1] = beam->end.y;
                light->light->position[2] = beam->end.z;
                if (hasHit) {
                    light->light->disabled = 0;
                } else {
                    light->light->disabled = 1;
                }
            }
            if (state->startSprite != NULL) {
                ActorBeamStartSprite *startSprite = state->startSprite;

                startSprite->position = beam->start;
                startSprite->halfWidth = startSprite->widthFactor * state->width;
                startSprite->halfHeight = startSprite->heightFactor * state->width;
                startSprite->flags |= 1;
            }
            if (state->flare != NULL) {
                ActorBeamFlare *flare = state->flare;

                flare->start = beam->start;
                flare->end = beam->end;
                flare->flags &= ~4;
                flare->drawFlags |= 1;
            }
        } else {
            state->flags &= ~1;
            // RULE-EXCEPTION: frame, surfaceState and endState below fill two of the untouched homes at sp+0x60-0xA8;
            // without both the frame is 0xE8, not 0xF0 (score 352)
            if (state->surfaceGlow != NULL) {
                ActorBeamSurface *surfaceGlow = state->surfaceGlow;
                ActorBeamSurfaceState *surfaceState = &surfaceGlow->state;

                surfaceState->flags &= ~1;
            }
            if (state->light != NULL) {
                LightEffect *light = state->light;

                light->light->disabled = 1;
            }
            if (state->startSprite != NULL) {
                ActorBeamStartSprite *startSprite = state->startSprite;

                startSprite->flags &= ~1;
            }
            if (state->flare != NULL) {
                ActorBeamFlare *flare = state->flare;

                flare->drawFlags &= ~1;
            }
            if (state->endSprite != NULL) {
                ActorBeamEndSprite *endSprite = state->endSprite;
                ActorBeamEndFlags *endState = &endSprite->state;

                endState->flags &= ~1;
            }
        }
    }
    return result;
}

Vtx_t *actor_beam_build_vertices(ActorBeamEffect *beam, s16 view) {
    s32 wrappedS;
    Vtx_t *vtx;
    Vtx_t *start;
    Vec3f *camera;
    Vec3f dir;
    Vec3f out;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 nz;
    f32 ny;
    f32 nx;
    f32 lenSq;
    s32 endS;
    s32 startS;
    Vec3f p0;
    Vec3f p1;
    f32 len;
    u8 fresh;
    ActorBeamState *state;
    s32 spanS;

    state = &beam->state;
    if (view == state->viewIndex && (state->owner == NULL || state->owner->extension->firstPersonView != 0)) {
        return NULL;
    }
    if (state->flags & 1) {
        f32 k;

        double_buffer_get(beam->buffers, view, sizeof(beam->vertexTemplate), (void **)&vtx, &fresh);
        start = vtx;
        if (vtx != NULL) {
            if (fresh) {
                memcpy(beam->buffers[view], beam->vertexTemplate, sizeof(beam->vertexTemplate));
                memcpy(beam->buffers[view] + 4, beam->vertexTemplate, sizeof(beam->vertexTemplate));
            }
        } else {
            return NULL;
        }
        camera = camera_get_position(view);
        p0 = beam->start;
        if (3508.0f < state->length) {
            f32 scale = 3508.0f / state->length;
            dir.x = (beam->end.x - p0.x) * scale;
            dir.y = (beam->end.y - p0.y) * scale;
            dir.z = (beam->end.z - p0.z) * scale;
            p1.x = p0.x + dir.x;
            p1.y = p0.y + dir.y;
            p1.z = p0.z + dir.z;
            len = 3508.0f;
        } else {
            p1 = beam->end;
            dir.x = p1.x - p0.x;
            dir.y = p1.y - p0.y;
            dir.z = p1.z - p0.z;
            len = state->length;
        }
        segment_closest_point(&p0, &dir, camera, &out, NULL);
        dx = out.x - camera->x;
        dy = out.y - camera->y;
        dz = out.z - camera->z;
        nx = dir.y * dz - dy * dir.z;
        ny = dir.z * dx - dz * dir.x;
        nz = dir.x * dy - dx * dir.y;
        lenSq = nx * nx + ny * ny + nz * nz;
        if (lenSq == 0.0f) {
            nx = 0.0f;
            ny = 0.0f;
            nz = 0.0f;
        } else {
            k = state->width / sqrtf(lenSq);
            nx *= k;
            ny *= k;
            nz *= k;
        }
        {
            f32 wave = sinf(state->phase);
            f32 textureRate = state->textureRate + state->textureAmplitude * wave;

            startS = state->textureS;
            endS = state->textureS + len * textureRate;
            spanS = endS - startS;
        }
        if (endS >= 0x8000 || startS < -0x8000) {
            wrappedS = startS;
            while (wrappedS > 0x2000) {
                wrappedS -= 0x2000;
            }
            while (wrappedS < 0) {
                wrappedS += 0x2000;
            }
            startS = wrappedS - 0x8000;
            endS = wrappedS + spanS - 0x8000;
        }
        vtx->ob[0] = p1.x + nx;
        vtx->ob[1] = p1.y + ny;
        vtx->ob[2] = p1.z + nz;
        vtx->tc[1] = 0;
        vtx->tc[0] = endS;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p1.x - nx;
        vtx->ob[1] = p1.y - ny;
        vtx->ob[2] = p1.z - nz;
        vtx->tc[1] = 0x7C0;
        vtx->tc[0] = endS;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p0.x - nx;
        vtx->ob[1] = p0.y - ny;
        vtx->ob[2] = p0.z - nz;
        vtx->tc[1] = 0x7C0;
        vtx->tc[0] = startS;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p0.x + nx;
        vtx->ob[1] = p0.y + ny;
        vtx->ob[2] = p0.z + nz;
        vtx->tc[1] = 0;
        vtx->tc[0] = startS;
        vtx->flag = 0;
        return start;
    }
    return NULL;
}

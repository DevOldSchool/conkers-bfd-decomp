#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/attachment_trail.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_audio_effect.md
 */

void attachment_trail_stop(TrailEffect *arg0);

struct ActorAttachment *actor_find_attachment(Actor *, s32, s32);
s32 attachment_trail_get_endpoints(f32 *, f32 *, Actor *, struct ActorAttachment *);
s32 attachment_trail_update_sound(SoundSource *, s32, u32 *, s32, s32 *, s32, u16 *);

typedef struct AttachmentTrailState {
    Actor *actor;
    u8 actorKey;            // the unique_id of the actor
    u8 mode;
    u8 unk_6[2];
    struct ActorAttachment *attachment;
    struct AttachmentTrailFlare *flares[2];
    f32 width;
    f32 targetWidth;
} AttachmentTrailState;

typedef struct AttachmentTrailFlarePrefix {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 callbackSet;
    s8 visibleCallback;
} AttachmentTrailFlarePrefix;

typedef struct AttachmentTrailSpark {
    s16 textureTimer;
    f32 targetSize;
} AttachmentTrailSpark;

typedef struct AttachmentTrailFlare {
    u8 unk_00[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0xC];
    s32 flags;
    u8 unk_5C[0x114];
    AttachmentTrailSpark spark;
} AttachmentTrailFlare;

void *memcpy(void *, const void *, u32);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);

void attachment_trail_create(Actor *actor, u8 eventKey, s32 group) {
    TrailEffectParams spawn;
    AttachmentTrailState owner;
    TrailEffect *trail;
    Vec3f end;
    AttachmentTrailState *link;

    spawn.capacity = 0x19;
    spawn.timer = 0x12C;
    spawn.flags = 0x12;
    spawn.callbackSet = 0xF;
    spawn.updateCallback3 = 1;
    owner.targetWidth = 20.0f;
    owner.width = 20.0f;
    owner.mode = 1;
    owner.flares[0] = 0;
    owner.flares[1] = 0;
    owner.actor = actor;
    owner.actorKey = actor->unique_id;
    owner.attachment = actor_find_attachment(actor, (actor->id == 0x48) ? 0x7A : 0x79, 0);
    if (owner.attachment == NULL) {
        return;
    }
    if (attachment_trail_get_endpoints(&spawn.position.x, &end.x, actor, owner.attachment) != 0) {
        spawn.flags |= 4;
    } else {
        spawn.position.x = 0.0f;
        spawn.position.y = 0.0f;
        spawn.position.z = 0.0f;
        end.x = 0.0f;
        end.z = 0.0f;
        end.y = 500.0f;
    }
    trail = trail_effect_create(&spawn, 0x20, 0x14, 0, 0xD, 0xD, 0, 0, NULL, eventKey, group);
    if (trail == NULL) {
        return;
    }
    link = trail->data;
    memcpy(link, &owner, sizeof(owner));
    if (gPlayerCountWithBots < 5) {
        sound_start_dynamic(0x5B3, link->actor->x_position, link->actor->y_position,
                      link->actor->z_position, 1000, 1000, 200, attachment_trail_update_sound, (s32)link, 0x5B3,
                          0xC, 0);
    }
    sound_start_dynamic(0x5B4, link->actor->x_position, link->actor->y_position,
                  link->actor->z_position, 1000, 1000, 200, attachment_trail_update_sound, (s32)link, 0x5B4, 0xC, 0);
    if (gPlayerCountWithBots < 7 || actor->camera != 0) {
        sound_start_dynamic(0x5BC, link->actor->x_position, link->actor->y_position,
                      link->actor->z_position, 1000, 1000, 200, attachment_trail_update_sound, (s32)link, 0x5BC,
                          0xC, 0);
    }
    {
        AttachmentTrailFlarePrefix glowParameters;
        BeamEffectParams glow;

        glowParameters.values[0] = 200.0f;
        glowParameters.values[1] = 40.0f;
        glowParameters.values[2] = 40.0f;
        glowParameters.values[3] = 40.0f;
        glowParameters.values[4] = 0.05f;
        glowParameters.values[5] = 0.05f;
        glowParameters.values[6] = 0.45f;
        glowParameters.values[7] = 0.3f;
        glowParameters.values[8] = 0.000001f;
        glowParameters.handles[0] = -1;
        glowParameters.links[0] = -1;
        glowParameters.handles[1] = -1;
        glowParameters.links[1] = -1;
        glowParameters.handles[2] = -1;
        glowParameters.links[2] = -1;
        glowParameters.handles[3] = -1;
        glowParameters.links[3] = -1;
        glowParameters.count = 0;
        glowParameters.multiplier = 1.0f;
        glowParameters.angles[0] = 0;
        glowParameters.angles[1] = 0;
        glowParameters.angles[2] = 0;
        glowParameters.angles[3] = 0;
        glowParameters.colors[0] = 0;
        glowParameters.colors[1] = 0;
        glowParameters.colors[2] = 0;
        glowParameters.colors[3] = 0;
        glowParameters.callbackSet = 0;
        glowParameters.visibleCallback = -1;
        glow.texture = 0x15;
        glow.callbackSet = 3;
        glow.modes = 0x5503;
        glow.timer = 0x12C;
        glow.frame = 0;
        glow.frameSpeed = 0;
        glow.red = 0xFF;
        glow.green = 0xFF;
        glow.blue = 0xFF;
        glow.colorAlpha = 0xFF;
        glow.width = 100.0f;
        glow.height = 100.0f;
        glow.position = spawn.position;
        glow.unk_28 = end;
        glow.unk_34.x = 1.0f;
        glow.unk_34.y = 1.0f;
        glow.unk_34.z = 1.0f;
        glow.flags = 0xCD2006;
        glow.alpha = 0xFF;
        glow.intensity = 0xFF;
        glow.unk_46 = 0;
        glow.unk_47 = 6;
        glow.visibility = 0;
        glow.viewMask = 0xFF;
        link->flares[0] = (struct AttachmentTrailFlare *)flare_beam_effect_create(&glowParameters, 0x60, &glow, 0,
                           0, 0, 0, -1, eventKey, group);
    }
    {
        AttachmentTrailFlarePrefix sparkParameters;
        BeamEffectParams spark;
        AttachmentTrailSpark sparkLink;

        sparkLink.textureTimer = 0;
        sparkLink.targetSize = 1.0f;
        sparkParameters.values[1] = 45.0f;
        sparkParameters.values[0] = 45.0f;
        sparkParameters.values[3] = 25.5f;
        sparkParameters.values[2] = 25.5f;
        sparkParameters.values[4] = 0.1f;
        sparkParameters.values[5] = 0.1f;
        sparkParameters.values[6] = 1.0f;
        sparkParameters.handles[0] = -1;
        sparkParameters.links[0] = -1;
        sparkParameters.handles[1] = -1;
        sparkParameters.links[1] = -1;
        sparkParameters.handles[2] = -1;
        sparkParameters.links[2] = -1;
        sparkParameters.handles[3] = -1;
        sparkParameters.links[3] = -1;
        sparkParameters.count = 0;
        sparkParameters.multiplier = 1.0f;
        sparkParameters.angles[0] = 0;
        sparkParameters.angles[1] = 0;
        sparkParameters.angles[2] = 0;
        sparkParameters.angles[3] = 0;
        sparkParameters.colors[0] = 0;
        sparkParameters.colors[1] = 0;
        sparkParameters.colors[2] = 0;
        sparkParameters.colors[3] = 0;
        sparkParameters.callbackSet = 0;
        sparkParameters.visibleCallback = -1;
        sparkParameters.values[7] = 0.8f;
        sparkParameters.values[8] = 0.000001f;
        spark.texture = gAttachmentTrailSparkTextures[random_u32() & 3];
        spark.callbackSet = 3;
        spark.modes = 0x2203;
        spark.timer = 0x12C;
        spark.frame = 0;
        spark.frameSpeed = 0;
        spark.red = 0xFF;
        spark.green = 0xFF;
        spark.blue = 0xFF;
        spark.colorAlpha = 0xFF;
        spark.width = 100.0f;
        spark.height = 100.0f;
        spark.position = spawn.position;
        spark.unk_28 = end;
        spark.flags = 0xCD2006;
        spark.alpha = 0xFF;
        spark.intensity = 0xFF;
        spark.unk_46 = 0;
        spark.unk_47 = 7;
        spark.visibility = 0;
        spark.viewMask = 0xFF;
        spark.unk_34.x = 1.0f;
        spark.unk_34.y = 1.0f;
        spark.unk_34.z = 1.0f;
        link->flares[1] = (struct AttachmentTrailFlare *)flare_beam_effect_create(&sparkParameters, 0x68, &spark, 0,
                           0x27, 0, 0, -1, eventKey, group);
        if (link->flares[1] != 0) {
            memcpy(&link->flares[1]->spark, &sparkLink, sizeof(sparkLink));
        }
    }
}
typedef struct AttachmentTrailControl {
    u8 unk_00[0x84];
    u8 computerControlled;
} AttachmentTrailControl;

typedef struct AttachmentTrailPoint {
    Vec3f position;
    f32 distance;
    f32 width;
} AttachmentTrailPoint;

typedef struct AttachmentTrailVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} AttachmentTrailVertex;

typedef struct AttachmentTrail {
    u8 unk_00;
    u8 group;
    u8 unk_02[0xA];
    u8 eventKey;
    u8 unk_0D[3];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x55];
    void *vertexBuffers[4];
    AttachmentTrailPoint *points;
    AttachmentTrailState *link;
} AttachmentTrail;

void attachment_trail_emit_sparks(Vec3f *arg0, Vec3f *arg1, f32 arg2, u8 arg3, s32 arg4);

s32 attachment_trail_sample(AttachmentTrail *trail) {
    AttachmentTrailState *link;
    AttachmentTrailPoint *points;
    Actor *actor;
    struct ActorAttachment *attachment;
    Vec3f previous;
    Vec3f delta;
    f32 length;
    Vec3f end;
    AttachmentTrailSpark *spark;
    AttachmentTrailControl *control;
    u8 oldMode;

    link = trail->link;
    points = trail->points;
    actor = link->actor;
    attachment = link->attachment;
    if (actor->interaction_state == 0 || actor->unique_id != link->actorKey) {
        return 0;
    }
    if (gFrameTicks > 0) {
        previous = trail->position;
        switch (attachment_trail_get_endpoints(&trail->position.x, &end.x, actor, attachment)) {
        case 0:
            if (link->flares[0] != NULL) {
                link->flares[0]->flags &= ~2;
            }
            if (link->flares[1] != NULL) {
                link->flares[1]->flags &= ~2;
            }
            trail->flags &= ~4;
            return 1;
        case 1:
            if (!(trail->flags & 4)) {
                previous = trail->position;
            }
            trail->flags |= 4;
            if (link->flares[0] != NULL) {
                link->flares[0]->start = trail->position;
                link->flares[0]->end = end;
                link->flares[0]->flags &= ~4;
                link->flares[0]->flags |= 2;
            }
            if (link->flares[1] != NULL) {
                link->flares[1]->start = trail->position;
                link->flares[1]->end = end;
                link->flares[1]->flags &= ~4;
                link->flares[1]->flags |= 2;
            }
            break;
        case 2:
            if (!(trail->flags & 4)) {
                previous = trail->position;
            }
            trail->flags |= 4;
            if (link->flares[0] != NULL) {
                link->flares[0]->flags &= ~2;
            }
            if (link->flares[1] != NULL) {
                link->flares[1]->flags &= ~2;
            }
            break;
        }
        delta.x = trail->position.x - previous.x;
        delta.y = trail->position.y - previous.y;
        delta.z = trail->position.z - previous.z;
        length = vector_length(&delta);
        {
            AttachmentTrailPoint *entry = &points[trail->head];

            entry->position = trail->position;
            entry->distance = length;
            entry->width = 100.0f;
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
        control = (AttachmentTrailControl *)actor->extension;
        if (control != NULL) {
            spark = (link->flares[1] != NULL) ? &link->flares[1]->spark : NULL;
            oldMode = link->mode;
            if (control->computerControlled != 0) {
                if (actor->stickSpeed > 6.0f) {
                    link->mode = 0;
                } else if (actor->stickSpeed > 3.0f) {
                    link->mode = 1;
                } else {
                    link->mode = 2;
                }
            } else if ((u8)(actor - gActors) >= 4) {
                link->mode = 1;
            } else if (gPlayerControllers[(u8)(actor - gActors)]->stick_y > 20) {
                link->mode = 0;
            } else if (gPlayerControllers[(u8)(actor - gActors)]->stick_y < -20) {
                link->mode = 2;
            } else {
                link->mode = 1;
            }
            if (link->mode == 0) {
                if (spark != NULL) {
                    spark->targetSize = 2.1f;
                }
                link->targetWidth = 50.0f;
                if (oldMode != link->mode) {
                    u8 *out;

                    if (actor_get_reverse_velocity((struct ActorVelocityOwner *)actor, &out) == 0) {
                        out = (u8 *)&gVectorZero;
                    }
                    attachment_trail_emit_sparks(&trail->position, (Vec3f *)out, actor->yaw, trail->eventKey,
                        trail->group);
                }
            } else if (link->mode == 2) {
                if (spark != NULL) {
                    spark->targetSize = 0.2f;
                }
                link->targetWidth = 10.0f;
                // rom-evidence: lbu $v0,0x5($t0) at 0x150D3F60 reloads mode and beq $v0,$a1 at 0x150D3F6C tests it against oldMode; the other arm holds only the join code. Without it 800
                if (oldMode != link->mode) {
                }
            } else {
                link->targetWidth = 20.0f;
                if (spark != NULL) {
                    spark->targetSize = 1.0f;
                }
            }
        }
    }
    link->width += (link->targetWidth - link->width) * 0.35000002f;
    return 1;
}

s32 attachment_trail_trim(AttachmentTrail *trail) {
    AttachmentTrailState *link;
    AttachmentTrailPoint *points;
    f32 total;
    f32 inverse;
    u8 *velocity;
    f32 speed;
    f32 maxLength;
    f32 fraction;
    f32 x, y, z;
    AttachmentTrailPoint *point;
    AttachmentTrailPoint *next;
    s32 index;

    link = trail->link;
    points = trail->points;
    if (gCutsceneState[0] != 1) {
        if (actor_get_reverse_velocity((struct ActorVelocityOwner *)link->actor, &velocity) != 0) {
            speed = vector_length(velocity);
        } else {
            speed = 0.0f;
        }
    } else if (gCameras->specialFlags & 4) {
        speed = 0.0f;
    } else {
        speed = 128.0f;
    }
    if (speed < 10.0f) {
        maxLength = 0.0f;
    } else if (speed > 70.0f) {
        maxLength = 600.0f;
    } else {
        maxLength = (speed - 10.0f) * 0.016666668f * 600.0f;
    }
    if (trail->count >= 2) {
        s32 current;

        total = 0.0f;
        index = trail->head - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        while (index != trail->tail) {
            current = index;
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            point = &points[current];
            next = &points[index];
            total += point->distance;
            if (!(maxLength < total)) {
                continue;
            }
            // RULE-EXCEPTION: mixed zero spelling, the reference materialises a separate zero here (0x150D416C mtc1 $zero,$ft1); 0.0f keeps it in $fs4 and scores 3013 (frame 0x98)
            if (point->distance != 0) {
                fraction = (total - maxLength) / point->distance;
                x = next->position.x - point->position.x;
                y = next->position.y - point->position.y;
                z = next->position.z - point->position.z;
                next->position.x = next->position.x - x * fraction;
                next->position.y = next->position.y - y * fraction;
                next->position.z = next->position.z - z * fraction;
                point->distance *= 1.0f - fraction;
            }
            total = maxLength;
            while (index != trail->tail) {
                trail->tail++;
                if (trail->tail == trail->capacity) {
                    trail->tail = 0;
                }
                trail->count--;
            }
        }
        if (total != 0.0f) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (trail->count >= 2) {
        f32 scale;
        f32 remaining;
        s32 slot;

        slot = trail->head;
        remaining = total;
        scale = link->width * inverse;
        do {
            AttachmentTrailPoint *entry;

            slot--;
            if (slot < 0) {
                slot = trail->capacity - 1;
            }
            entry = &points[slot];
            entry->width = remaining * scale;
            remaining -= entry->distance;
        } while (slot != trail->tail);
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void double_buffer_get(void **, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *attachment_trail_draw(AttachmentTrail *trail, Gfx *gdl, s16 view) {
    AttachmentTrailState *link;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    AttachmentTrailPoint *points;
    f32 lengthSquared;
    u8 flag;
    f32 nextWidth;
    f32 curWidth;
    Actor *owner;
    AttachmentTrailVertex *vtx;
    u8 created;
    s32 x, y, z;
    s32 ix, iy, iz;

    if (trail->count < 2) {
        return gdl;
    }
    link = trail->link;
    points = trail->points;
    owner = link->actor;
    if (owner->jointMatrices == NULL || (owner->hiddenViews & 0xF) == 0xF) {
        return gdl;
    }
    double_buffer_get(trail->vertexBuffers, view, (trail->capacity * 3 + 15) * sizeof(AttachmentTrailVertex),
                      (void **)&vtx, &created);
    if (created != 0) {
        AttachmentTrailVertex *v = trail->vertexBuffers[view];
        s32 i;

        for (i = 0; i < trail->capacity * 2 + 10; i++) {
            v[0].s = 5;
            v[0].t = 0;
            v[0].flag = 0;
            v[1].s = 0xFFA;
            v[1].t = 0;
            v[1].flag = 0;
            v[2].s = 0x1FA4;
            v[2].t = 0;
            v[2].flag = 0;
            v += 3;
        }
    }
    camera = camera_get_position(view);
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[120], 0, 0, 0, 0, 0x78, 0, 0, &flag, 0x3E);
    gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
    gdl = render_set_combine_mode(gdl, 0x55, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &flag);
    previous = trail->head - 1;
    if (previous < 0) {
        previous = trail->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = trail->capacity - 1;
    }
    cur = points[previous].position;
    curWidth = points[previous].width;
    next = points[index].position;
    nextWidth = points[index].width;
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
        f32 scale = curWidth / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    x = cur.x;
    y = cur.y;
    z = cur.z;
    ix = normal.x;
    iy = normal.y;
    iz = normal.z;
    vtx->x = x + ix;
    vtx->y = y + iy;
    vtx->z = z + iz;
    vtx++;
    vtx->x = x;
    vtx->y = y;
    vtx->z = z;
    vtx++;
    vtx->x = x - ix;
    vtx->y = y - iy;
    vtx->z = z - iz;
    vtx++;
    {
        s32 px;
        // RULE-EXCEPTION: mixed widths, py/pz are s16 so they share one home word; s32 moves the lengthSquared spill swc1 $f6,0x88($sp) at 0x150D4638 to 0x84 (8); s16 on any other pair of px/py/pz/ox/oy/oz 10-498
        s16 py, pz;
        s32 ox, oy, oz;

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
                f32 scale = nextWidth / sqrtf(lengthSquared);

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            } else {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            }
            px = next.x;
            py = next.y;
            pz = next.z;
            ox = normal.x;
            oy = normal.y;
            oz = normal.z;
            vtx->x = px + ox;
            vtx->y = py + oy;
            vtx->z = pz + oz;
            vtx++;
            vtx->x = px;
            vtx->y = py;
            vtx->z = pz;
            vtx++;
            vtx->x = px - ox;
            vtx->y = py - oy;
            vtx->z = pz - oz;
            vtx++;
            gSPVertex(gdl++, vtx - 6, 6, 0);
            gSP2Triangles(gdl++, 0, 1, 3, 0, 1, 4, 3, 0);
            gSP2Triangles(gdl++, 2, 1, 5, 0, 1, 4, 5, 0);
            previous = index;
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            if (previous != trail->tail) {
                cur = points[previous].position;
                next = points[index].position;
                nextWidth = points[index].width;
            }
        } while (previous != trail->tail);
    }
    return gdl;
}

void attachment_trail_event(TrailEffect *trail, EffectEvent *event, u8 code) {
    AttachmentTrailState *link;
    Actor *other;

    link = trail->data;
    if ((code == 0) || (code == 0x2E) || (code == 3)) {
        other = event->subject.actor;
        if ((other == link->actor) || (event->unk_04.key == link->actorKey)) {
            effect_destroy(trail);
        }
    } else if (code == 0x2D) {
        if (link->actor == event->subject.actor) {
            link->actor = event->unk_04.actor;
            link->actorKey = event->unk_09;
            link->attachment = actor_find_attachment(link->actor, (link->actor->id == 0x48) ? 0x7A : 0x79, 0);
        } else if (link->actor == event->unk_04.actor) {
            link->actor = event->subject.actor;
            link->actorKey = event->unk_08;
            link->attachment = actor_find_attachment(link->actor, (link->actor->id == 0x48) ? 0x7A : 0x79, 0);
        }
    }
}

/* Four texture ids picked at random, and two points on a model that attachment_trail_get_endpoints transforms.
 * Defined at the top of the file, gAttachmentTrailSparkTextures changes the code of attachment_trail_draw.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gAttachmentTrailSparkTextures[4] = { 96, 97, 98, 99 };
const Vec3f gAttachmentTrailStart = { -151.7874f, -23.267801f, -20.8778f };
const Vec3f gAttachmentTrailEnd = { -283.44f, -23.267801f, -20.8778f };

s32 attachment_transform_points(Actor *, struct ActorAttachment *, s32, const f32 **, f32 **, s32);

s32 attachment_trail_get_endpoints(f32 *start, f32 *end, Actor *actor, struct ActorAttachment *attachment) {
    const f32 *offsets[2];
    f32 *outputs[2];

    if (actor->jointMatrices != NULL) {
        offsets[0] = &gAttachmentTrailStart.x;
        offsets[1] = &gAttachmentTrailEnd.x;
        outputs[0] = start;
        outputs[1] = end;
        if (attachment_transform_points(actor, attachment, 0, offsets, outputs, 2) != 0) {
            return 1;
        }
        return 0;
    }
    start[0] = actor->x_position;
    start[1] = actor->y_position + 100.0f;
    start[2] = actor->z_position;
    end[0] = actor->x_position;
    end[1] = actor->y_position + 100.0f + 500.0f;
    end[2] = actor->z_position;
    return 2;
}
void attachment_trail_free_later(void *trail) {
    attachment_trail_stop(trail);
    trail_effect_free_later(trail);
}
void attachment_trail_free(void *trail) {
    attachment_trail_stop(trail);
    trail_effect_free(trail);
}
void sound_stop_dynamic(void *, void *, s32);

void attachment_trail_stop(TrailEffect *trail) {
    AttachmentTrailState *state;

    state = trail->data;
    if (gPlayerCountWithBots < 5) {
        sound_stop_dynamic((void *)&attachment_trail_update_sound, state, 0x5B3);
    }
    sound_stop_dynamic((void *)&attachment_trail_update_sound, state, 0x5B4);
    sound_stop_dynamic((void *)&attachment_trail_update_sound, state, 0x5BC);
    if (state->flares[0] != 0) {
        effect_destroy(state->flares[0]);
    }
    if (state->flares[1] != 0) {
        effect_destroy(state->flares[1]);
    }
}

s32 attachment_trail_update_spark(FlareBeamEffect *spark) {
    AttachmentTrailSpark *link = (AttachmentTrailSpark *)(spark + 1);
    f32 size;
    FlareBeamState *flare;

    flare = &spark->flare;
    link->textureTimer =
        (s16)(link->textureTimer - gFrameTicks);
    if (link->textureTimer < 0) {
        spark->beam.texture =
            (s8)gAttachmentTrailSparkTextures[random_u32() & 3];
        link->textureTimer =
            (s16)((random_u32() & 7) + 3);
    }
    size = flare->size;
    flare->size +=
        (link->targetSize - size) * 0.65000004f;
    return 1;
}

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);

void attachment_trail_emit_sparks(Vec3f *position, Vec3f *reverseVelocity, f32 actorYaw, u8 eventKey, s32 group) {
    SpriteEffectParams packet;
    u32 random1;
    u32 random0;
    s32 count;
    s16 yaw;
    f32 velocityFactor;

    count = (random_u32() % 11U) + 10;
    packet.modes = 0x2203;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0xFF;
    packet.green2 = 0xFF;
    packet.blue2 = 0xFF;
    packet.intensity = 0xFF;
    packet.position = *position;
    packet.offset = gVectorZero;
    packet.fadeTime = 10;
    packet.fadeRate = 25;
    packet.resizeTime = 1;
    packet.flags = 0x4C207;
    packet.primMode = 0;
    packet.envMode = 7;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.resizeRate = 1.0f;
    yaw = actorYaw * 182.04445f;
    yaw >>= 8;
    yaw += 0x40;
    do {
        velocityFactor = random_fraction() * 0.223f + 0.80500007f;
        packet.texture = gAttachmentTrailSparkTextures[random_u32() & 3];
        packet.timer = (random_u32() % 18U) + 27;
        packet.alpha = (random_u32() % 156U) + 100;
        packet.halfWidth = packet.halfHeight = (random_fraction() * 233.0f) + 199.0f;
        random1 = random_u32();
        random0 = random_u32();
        math_spherical_to_vector((random1 % 130U) + yaw, (random0 % 81U) - 64,
                      (random_fraction() * 10.0f) + 5.0f, &packet.velocity);
        packet.velocity.x -= reverseVelocity->x * velocityFactor;
        packet.velocity.z -= reverseVelocity->z * velocityFactor;
        packet.gravity = random_fraction() * 0.646f + -0.794f;
        packet.flags &= ~0xC0;
        random1 = (random_u32() & 1) ? 0x80 : 0;
        random0 = (random_u32() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        sprite_effect_create_with_ground(&packet, 1, NULL, 0, eventKey, group);
        count--;
    } while (count > 0);
}

void sound_stop(u16);

s32 attachment_trail_update_sound(SoundSource *source, s32 active, u32 *volume, s32 pan, s32 *cents, s32 mix,
                                  u16 *sound) {
    s32 targetLevel = 0;
    s32 targetPitch = 0;
    AttachmentTrailState *state;
    s32 level;
    s32 currentPitch;
    Actor *owner;

    state = source->owner;
    level = source->value;
    currentPitch = *cents;
    if (source->key == 0x5B3) {
        owner = state->actor;
        if (owner != 0) {
            targetLevel = owner->heightAboveGround * 25.0f;
            if (targetLevel > 5000) {
                targetLevel = 5000;
            } else if (targetLevel < 500) {
                targetLevel = 0;
            }
            targetPitch += owner->heightAboveGround * 5.0f;
            if (targetPitch > 1000) {
                targetPitch = 1000;
            }
        }
        if (state->mode == 2) {
            targetLevel += 7000;
        } else if (state->mode == 1) {
            targetLevel += 7000;
            targetPitch = 400;
        } else {
            targetPitch = 400;
            if (targetLevel != 0) {
                level = targetLevel;
            }
        }
    } else if (source->key == 0x5BC) {
        targetLevel = 24000;
        if (state->mode == 0) {
            level = 24000;
        } else {
            targetLevel = 400;
        }
    } else if (source->key == 0x5B4) {
        if (state->mode == 0) {
            targetLevel = 16000;
            targetPitch = 400;
            level = 16000;
        } else if (state->mode == 1 || gPlayerCountWithBots >= 5) {
            targetLevel = 12000;
        } else {
            targetPitch = 400;
        }
    }
    if (level != targetLevel) {
        if (level < targetLevel) {
            level += gFrameTicks << 8;
            if (level > targetLevel) {
                level = targetLevel;
            }
        } else {
            level -= gFrameTicks << 8;
            if (level < targetLevel) {
                level = targetLevel;
            }
        }
    }
    if (currentPitch != targetPitch) {
        if (currentPitch < targetPitch) {
            currentPitch += gFrameTicks << 8;
            if (currentPitch > targetPitch) {
                currentPitch = targetPitch;
            }
        } else {
            currentPitch -= gFrameTicks * 8;
            if (currentPitch < targetPitch) {
                currentPitch = targetPitch;
            }
        }
    }
    if (level < 500) {
        level = 0;
    } else if (*sound == 0) {
        source->unk_00 = source->key;
        *sound = source->key;
    }
    source->x = (s32)state->actor->x_position;
    source->y = (s32)state->actor->y_position;
    source->z = (s32)state->actor->z_position;
    if (gCutsceneState[0] == 1) {
        source->value = level >> 1;
        *volume >>= 1;
    } else {
        source->value = level;
    }
    source->cents = currentPitch;
    *cents = (s16)currentPitch;
    if (*volume == 0) {
        if (source->handle != 0) {
            sound_stop(source->handle);
            source->handle = 0;
        }
        *sound = 0;
    }
    return 0;
}

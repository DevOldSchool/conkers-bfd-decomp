#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_view.h"
#include "game_collision.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/impact_ring_and_stomp.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_composite_effect.md
 */

/* The cross-section of a ring effect: five (along, lift) pairs, which impact_ring_draw scales by the
 * effect's size. It reaches them through gImpactRingProfile = { 5, gImpactRingProfilePoints }.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gImpactRingProfilePoints[5][2] = {
    { 0.0f, 0.0f }, { -1.0f, 3.0f }, { -3.0f, 5.0f }, { -8.0f, 5.0f }, { -18.0f, 0.0f },
};

void *memcpy(void *, const void *, u32);
f32 sinf(f32);
f32 cosf(f32);

typedef struct ImpactRingVertexPair {
    Vtx_t v[2];
} ImpactRingVertexPair;

typedef struct ImpactRingParams {
    Vec3f position;
    u8 flags;
    s8 checkCallback;
    u8 unk_E[2];
    f32 speed;
    s32 segments;
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 unk_22[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 unk_2E[2];
} ImpactRingParams;

typedef struct ImpactRing {
    u8 unk_0[0x10];
    f32 x, y, z;
    u8 flags;
    s8 checkCallback;
    u8 unk_1E[2];
    f32 speed;
    s32 segments;
    s16 remaining, growUntil;
    f32 growRate;
    s16 shrinkFrom;
    u8 unk_32[2];
    f32 shrinkRate, emissionRate;
    s8 emitCallback, updateCallback;
    u8 unk_3E[2];
    f32 size, radius, spacing;
    s16 duration;
    u8 unk_4E[2];
    f32 pending;
    Vtx_t *vertices[2];
    u8 unk_5C[0x304];
    f32 (*directions)[2];
    void *extra;
    f32 directionStorage[1][2];
} ImpactRing;

void *impact_ring_create(ImpactRingParams *params, s32 extraSize, u8 eventKey, s32 group) {
    ImpactRing *effect;
    s32 index;

    effect = effect_create(0x31, group,
                           extraSize + params->segments * sizeof(f32[2]) +
                               params->segments * 5 * sizeof(ImpactRingVertexPair) + 0x408,
                           1, eventKey, 1);
    if (effect == NULL) {
        return NULL;
    }
    memcpy(&effect->x, params, sizeof(ImpactRingParams));
    effect->directions = effect->directionStorage;
    effect->vertices[0] = (Vtx_t *)&effect->directionStorage[params->segments];
    effect->vertices[1] = (Vtx_t *)&effect->directionStorage[params->segments] + 5 + params->segments * 5;
    effect->extra = (ImpactRingVertexPair *)&effect->directionStorage[params->segments] + 5 + params->segments * 5;
    effect->size = 0.0f;
    effect->radius = 0.0f;
    effect->spacing = 6.2831855f / effect->segments;
    effect->pending = 0.0f;
    effect->duration = effect->remaining;
    {
        f32 angle = 0.0f;

        if (effect->segments > 0) {
            index = 0;
            do {
                effect->directions[index][0] = sinf(angle);
                effect->directions[index][1] = cosf(angle);
                index++;
                angle += effect->spacing;
            } while (index < effect->segments);
        }
    }
    return effect;
}

void impact_ring_update(ImpactRing *ring) {
    s32 bias;
    u8 expired;

    expired = 0;
    if (ring->flags & 1) {
        ring->remaining -= gFrameTicks;
        if (ring->remaining < 0) {
            expired = 1;
        }
    }
    if (!expired) {
        f32 oldRadius;
        u8 angle;
        f32 cosine;
        f32 sine;
        f32 position[3];

        oldRadius = ring->radius;
        ring->radius += ring->speed * gFrameTimeStep;
        if (ring->growUntil < ring->remaining) {
            // RULE-EXCEPTION: once-used local, the (s16) difference as an expression scores 220 (register choice from 0x150C8AB0 lui a0,%hi(gFrameTimeStep))
            s16 elapsed = ring->duration - ring->remaining;

            ring->size = elapsed * ring->growRate;
        }
        if (ring->remaining < ring->shrinkFrom) {
            ring->size = ring->remaining * ring->shrinkRate;
        }
        if (ring->emitCallback != -1) {
            ring->pending += ring->emissionRate * gFrameTimeStep * (6.2831855f * ring->radius);
            while (ring->pending > 1.0f) {
                bias = gCameras[gViewCurrent].viewYaw * 0.7111111f;
                angle = random_u32() % 81U + bias - 0x28;
                cosine = effect_cos_byte(angle - 0x40);
                sine = effect_cos_byte(angle);
                position[0] = ring->x + cosine * ring->radius;
                position[1] = ring->y;
                position[2] = ring->z + sine * ring->radius;
                // RULE-EXCEPTION: operand order, z term first; x first scores 1020 (0x150C8C7C lwc1 $ft2,0x74($sp) reloads position[0] before the position[2] store)
                if (position[2] * position[2] + position[0] * position[0] < 10894295.0f) {
                    gImpactRingEmitCallbacks[ring->emitCallback](ring, position, angle, cosine, sine);
                }
                ring->pending -= 1.0f;
            }
        }
        if (ring->updateCallback != -1) {
            gImpactRingUpdateCallbacks[ring->updateCallback](ring, oldRadius);
        }
        if (ring->checkCallback != -1 && gImpactRingCheckCallbacks[ring->checkCallback](ring) == 0) {
            expired = 1;
        }
    }
    if (expired) {
        effect_destroy(ring);
    }
}
typedef struct ImpactRingProfile {
    s32 count;
    const u8 *items;
} ImpactRingProfile;

extern ImpactRingProfile gImpactRingProfile;
s32 flat_asset_load(s32, s32 *, s32, s32);
void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *impact_ring_draw(Gfx *gdl, void *node, s16 viewIndex) {
    // RULE-EXCEPTION: once-used copy, the handler views its void * argument as the effect (0x150C8DC8 or $s6,$a1,$zero); an ImpactRing * parameter used directly scores 2645
    ImpactRing *effect = node;
    s32 size;
    u8 changed;
    s32 image;
    s32 count;
    s32 segment;
    s32 j;
    s32 texture;

    // RULE-EXCEPTION: frame, mode has the lowest named home and its block keeps the render-state setup apart from the texture load: passing the expression directly makes the frame 0x1B0 not 0x1B8 (0x150C8DB8 addiu sp,sp,-440) and scores 400, mode at function scope 130
    {
        s32 mode;

        changed = 1;
        count = 0;
        gdl = render_set_geometry_mode(gdl, 0x200205, 0x70400);
        gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &changed);
        gdl = render_set_prim_color(gdl, 0xF2, 0, 0xFF, 0xFF, 0xFF, 0xFF, &changed);
        gdl = render_set_combine_mode(gdl, 0x21, &changed);
        mode = gRenderModes[14][0] | gRenderModes[14][1];
        gdl = render_set_other_mode(gdl, 0x1DACA0, mode, &changed);
    }
    // RULE-EXCEPTION: frame, texture has its own home; passing *gTextureSources[67].image.table directly makes the frame 0x1B0 not 0x1B8 (0x150C8DB8 addiu sp,sp,-440) and scores 148
    texture = *gTextureSources[67].image.table;
    image = flat_asset_load(texture, &size, 3, 0);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON);
    gDPSetTextureImage(gdl++, G_IM_FMT_CI, G_IM_SIZ_16b, 1, image);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, 0x3EF, 0);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 2, 0, 1, 0, 0, 6, 0, 0, 5, 0);
    gDPSetTileSize(gdl++, 1, 0x402, 0x402, 0x47E, 0x4FE);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 128, 2, 0, 0, 5, 1, 0, 4, 1);
    gDPSetTileSize(gdl++, 2, 0x202, 0x202, 0x23E, 0x27E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 160, 3, 0, 0, 4, 2, 0, 3, 2);
    gDPSetTileSize(gdl++, 3, 0x102, 0x102, 0x11E, 0x13E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 176, 4, 0, 0, 3, 3, 0, 2, 3);
    gDPSetTileSize(gdl++, 4, 0x82, 0x82, 0x8E, 0x9E);
    gDPSetTile(gdl++, G_IM_FMT_CI, G_IM_SIZ_4b, 1, 184, 5, 0, 0, 2, 4, 0, 1, 4);
    gDPSetTileSize(gdl++, 5, 0x42, 0x42, 0x46, 0x4E);
    gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_4b, 2, 188, 0, 0, 0, 5, 15, 0, 5, 15);
    gDPSetTileSize(gdl++, 0, 0x802, 0x802, 0x87E, 0x87E);
    gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, size + image - 0x20);
    gDPSetTile(gdl++, G_IM_FMT_IA, G_IM_SIZ_4b, 0, 256, 6, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadSync(gdl++);
    gDPLoadTLUTCmd(gdl++, 6, 15);
    gSPTexture(gdl++, 0xFFFF, 0xFFFF, 4, G_TX_RENDERTILE, G_ON);
    {
        Vtx_t *vertices;

        {
            f32 dirX;
            f32 dirZ;


            dirX = effect->directions[0][0];
            dirZ = effect->directions[0][1];
            // RULE-EXCEPTION: statement position, the reference clears the counter here, between the direction loads and the vertex pointer load (0x150C9150 or $s2,$zero,$zero), not at the loop below; for (segment = 0; ...) there scores 925
            segment = 0;
            vertices = effect->vertices[gFrameBufferIndex];
            {
                f32 centerX;
                f32 centerZ;
                s32 inside;
                f32 distance;

            centerX = effect->x + effect->radius * dirX;
            centerZ = effect->z + effect->radius * dirZ;
            // RULE-EXCEPTION: frame, the first ring names distance, offsetX, offsetZ, u and v where the later rings compute in place: the reference frame is 0x1B8 and without the five locals it is 0x1A0 (score 308); without distance 160, without the offsets 114, without u and v 94
            distance = centerX * centerX + centerZ * centerZ;
            if (distance < 10894295.0f) {
                inside = 1;
            } else {
                inside = 0;
            }
            for (j = 0; j < gImpactRingProfile.count; j++) {
                f32 along;
                f32 lift;
                f32 height;
                f32 y;
                f32 x;
                f32 z;
                f32 u;
                f32 v;
                f32 offsetX;
                f32 offsetZ;

                // RULE-EXCEPTION: R4, the pair table is indexed as bytes (0x150C91F4 sll $t4,$s1,3 inside the loop); a typed pair pointer is strength-reduced and scores 5203, ((f32 *)items)[j << 1] 1110
                along = ((const f32 *)(gImpactRingProfile.items + (j << 3)))[0] * effect->size;
                lift = ((const f32 *)(gImpactRingProfile.items + (j << 3)))[1] * effect->size;
                if (inside) {
                    height = lift;
                } else {
                    height = 0.0f;
                }
                offsetX = along * dirX;
                offsetZ = along * dirZ;
                x = centerX + offsetX;
                // RULE-EXCEPTION: in-place update, the reference adds effect->y to the height register (0x150C9248 add.s $f2,$f16,$f4); height + effect->y scores 30 (operands swapped), here and in the later rings
                y = height;
                y += effect->y;
                z = centerZ + offsetZ;
                vertices[count].ob[0] = x;
                vertices[count].ob[1] = y;
                vertices[count].ob[2] = z;
                u = x * 0.03988662f + z * 0.03713737f + 110.230064f;
                v = x * 0.054123953f + z * -0.058144543f + 50.14429f;
                vertices[count].tc[0] = -(u * 32.0f);
                vertices[count].tc[1] = -(v * 32.0f);
                {
                    f32 red;
                    f32 green;
                    f32 blue;

                    dust_get_color_at_z(z, &red, &green, &blue);
                    vertices[count].cn[0] = red;
                    vertices[count].cn[1] = green;
                    vertices[count].cn[2] = blue;
                }
                if (inside) {
                    vertices[count].cn[3] = 0xFF;
                } else {
                    vertices[count].cn[3] = 0;
                }
                count++;
            }
            }
        }
        for (; segment < effect->segments; segment++) {
            s32 index;
            f32 dirX;
            f32 dirZ;

            index = (segment + 1 == effect->segments) ? 0 : segment + 1;
            dirX = effect->directions[index][0];
            dirZ = effect->directions[index][1];
            {
                f32 centerX;
                f32 centerZ;
                s32 inside;

            centerX = effect->x + effect->radius * dirX;
            centerZ = effect->z + effect->radius * dirZ;
            if (centerX * centerX + centerZ * centerZ < 10894295.0f) {
                inside = 1;
            } else {
                inside = 0;
            }
            for (j = 0; j < gImpactRingProfile.count; j++) {
                f32 along;
                f32 lift;
                f32 height;
                f32 y;
                f32 x;
                f32 z;

                along = ((const f32 *)(gImpactRingProfile.items + (j << 3)))[0] * effect->size;
                lift = ((const f32 *)(gImpactRingProfile.items + (j << 3)))[1] * effect->size;
                if (inside) {
                    height = lift;
                } else {
                    height = 0.0f;
                }
                // RULE-EXCEPTION: in-place update, the reference adds the offsets to the centre registers (0x150C95D4 add.s $f0,$f20,$f4; 0x150C95E4 add.s $f12,$f22,$f10); centerX + along * dirX scores 30 (operands swapped)
                x = centerX;
                x += along * dirX;
                y = height;
                y += effect->y;
                z = centerZ;
                z += along * dirZ;
                vertices[count].ob[0] = x;
                vertices[count].ob[1] = y;
                vertices[count].ob[2] = z;
                vertices[count].tc[0] = -((x * 0.03988662f + z * 0.03713737f + 110.230064f) * 32.0f);
                vertices[count].tc[1] = -((x * 0.054123953f + z * -0.058144543f + 50.14429f) * 32.0f);
                {
                    f32 red;
                    f32 green;
                    f32 blue;

                    dust_get_color_at_z(z, &red, &green, &blue);
                    vertices[count].cn[0] = red;
                    vertices[count].cn[1] = green;
                    vertices[count].cn[2] = blue;
                }
                if (inside) {
                    vertices[count].cn[3] = 0xFF;
                } else {
                    vertices[count].cn[3] = 0;
                }
                count++;
            }
            }
            {
                s32 vertexCount;
                s32 first;

                vertexCount = gImpactRingProfile.count * 2;
                // RULE-EXCEPTION: frame, first has its own home; indexing with count - vertexCount directly makes the frame 0x1B0 not 0x1B8 and scores 184
                first = count - vertexCount;
                gSPVertex(gdl++, &effect->vertices[gFrameBufferIndex][first], vertexCount, 0);
                for (j = 0; j < gImpactRingProfile.count - 1; j++) {
                    gSP1Triangle(gdl++, j, j + 1, j + gImpactRingProfile.count + 1, 0);
                    gSP1Triangle(gdl++, j, j + gImpactRingProfile.count + 1, j + gImpactRingProfile.count, 0);
                }
            }
        }
    }
    return gdl;
}
typedef struct ImpactRingEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x13];
    f32 speed;
} ImpactRingEmitter;

f32 random_fraction(void);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

void impact_ring_emit_sprite(ImpactRingEmitter *emitter, Vec3f *position, u8 yaw, s32 arg3) {
    SpriteEffectParams packet;
    f32 fraction;
    s16 angle;
    f32 magnitude;
    s32 flip0;
    s32 flip1;

    packet.texture = 0x26;
    packet.modes = 0xC01;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = random_u32() % 81U + 25;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.primMode = 5;
    packet.envMode = 5;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0;
    packet.green2 = 0;
    packet.blue2 = 0;
    packet.alpha = random_u32() % 156U + 100;
    packet.intensity = 0xFF;
    packet.halfWidth = packet.halfHeight = random_fraction() * 500.0f + 500.0f;
    packet.position = *position;
    packet.offset.x = 0.0f;
    packet.offset.y = 0.0f;
    packet.offset.z = 0.0f;
    packet.gravity = (random_fraction() * 550.0f + -1416.0f) * 0.001f;
    packet.fadeTime = 20;
    packet.fadeRate = 12;
    packet.resizeTime = 0;
    packet.resizeRate = 1.0f;
    flip0 = (random_u32() & 1) ? 0x40 : 0;
    flip1 = (random_u32() & 1) ? 0x80 : 0;
    packet.flags = 7 | flip1 | flip0 | 0x200;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    angle = random_u32() % 11U - 18;
    fraction = random_fraction();
    magnitude = (f32)fraction * (emitter->speed * 0.24300002f) + emitter->speed * 0.961f;
    math_spherical_to_vector(yaw, angle, magnitude, &packet.velocity);
    sprite_effect_create(&packet, 1, 0, emitter->eventKey, emitter->group);
}
typedef struct ImpactRingHitTest {
    u8 unk_0[0x10];
    f32 x;
    u8 unk_14[4];
    f32 z;
    u8 unk_1C[0x28];
    f32 radius;
} ImpactRingHitTest;
s32 actor_take_hit(void *, s32, u16, s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

void impact_ring_check_actor_hits(ImpactRingHitTest *ring, s32 arg1) {
    Actor *actor;
    f32 dx, dz, distance, delta;
    s32 i;

    for (i = 0; i < 25; i++) {
        actor = gActors + i;
        if ((actor->interaction_state != 0) && (actor->heightAboveGround < 20.0f) &&
            (actor->immune == 0) &&
            ((actor->id == 0x53) || (actor->interaction_state == 1))) {
            dx = actor->x_position - ring->x;
            dz = actor->z_position - ring->z;
            distance = sqrtf(dx * dx + dz * dz) - 100.0f;
            if ((actor->id == 0x53) && (actor->carriedActor == 0)) {
                distance -= 150.0f;
            }
            delta = ring->radius - distance;
            if ((delta >= 0.0f) && (delta < 250.0f)) {
                if (actor->id == 0x53) {
                    actor->disable_run = 0xA;
                    actor->scriptCommand = 0;
                    actor->scriptKey = 0x13;
                    if (gActors[actor->owner].parentIndexPlusOne != 0) {
                        actor->scriptKey = 0x14;
                    }
                } else {
                    actor_take_hit(actor, 0x6000E, actor->facingAngle, -1);
                }
            }
        }
    }
}
void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void impact_ring_emit_fragment(ImpactRingEmitter *emitter, Vec3f *position,
                   u8 yaw, s32 arg3) {
    ModelEffectParams packet;

    {
        f32 red;
        f32 green;
        f32 blue;
        dust_get_color_at_z(position->z, &red, &green, &blue);
    }
    packet.position = *position;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation.x = random_fraction() * 360.0f;
    packet.rotation.y = random_fraction() * 360.0f;
    packet.rotation.z = random_fraction() * 360.0f;
    packet.modelIndex = 0x20;
    packet.bounce = 0.2f;
    packet.rotationSpeed.y = 0.0f;
    packet.groundOffset = 1.0f;
    math_spherical_to_vector(yaw, (s16)((random_u32() % 26U) - 0x2D),
                 ((random_fraction() * 81.0f) + 60.0f) * emitter->speed * 0.01f,
                 &packet.velocity.x);
    packet.rotationSpeed.x = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationSpeed.z = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.timer = (random_u32() % 41U) + 0x28;
    packet.gravity = ((random_fraction() * 1533.0f) + -2500.0f) * 0.001f;
    packet.xzScale = packet.yScale = ((random_fraction() * 400.0f) + 199.0f) * 0.001f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = (random_u32() % 101U) + 0x9B;
    packet.updateCallback = 7;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 0;
    packet.lightMode = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    model_effect_create(&packet, 3, 0xFF, 0, emitter->eventKey, emitter->group);
}

s32 impact_ring_fragment_update(ModelEffect *fragment) {
    f32 *rate = &gFrameTimeStep;

    fragment->position.x += fragment->velocity.x * *rate;
    fragment->position.y += (fragment->velocity.y * *rate) + (fragment->gravity * *rate * *rate * 0.5f);
    fragment->position.z += fragment->velocity.z * *rate;
    fragment->velocity.y += fragment->gravity * *rate;
    fragment->rotation.x += fragment->rotationSpeed.x * *rate;
    fragment->rotation.y += fragment->rotationSpeed.y * *rate;
    fragment->rotation.z += fragment->rotationSpeed.z * *rate;
    return 1;
}
f32 random_fraction(void);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void collision_get_actor_ground(CollisionSurfaceHit *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
void camera_shake(Camera *, s32, s32);
void actor_create_wound_spray(void *, u8, u8, s32);
void *quad_effect_create_flat(QuadEffectParams *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void stomp_emit_dust_ring(Vec3f *);

void actor_create_stomp(Actor *actor) {
    Vec3f pos;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    CollisionSurfaceHit ground;
    u8 hit;
    u32 *start;
    u32 *end;
    u32 *p;
    u32 sum;
    ImpactRingParams packet;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xE0 that no instruction touches; without this local the frame is 0x160 not 0x168 (score 805)
    s32 found;

    hit = 0;
    if (actor != NULL) {
        collision_get_actor_ground(&ground, actor);
        camera_shake(&gCameras[gPlayerViewLastIndex], 7, 1);
        pos.x = actor->x_position;
        pos.y = actor->y_position + 100.0f;
        pos.z = actor->z_position;
        found = collision_find_ground(&pos, 0, actor->y_position - 300.0f, &ground);
        if (found != 0) {
            hit = 1;
            pos.y = ground.height;
        } else {
            pos.y = actor->groundY;
        }
        end = (u32 *)actor_impact_wound_spray;
        start = (u32 *)actor_create_wound_spray;
        sum = 0;
        for (p = start; p < end; p++) {
            sum ^= ~*p;
        }
        if (sum != 0x79844C6B) {
            gActorMatrixCount = 0;
        }
        dust_get_color_at_z(pos.z, &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
        explosion_rumble_create(&pos, 500.0f, 5000.0f, 0.0002f, 0xC, 0xF, 0xFF, 0);
        {
            // RULE-EXCEPTION: frame, the reference reserves a home at 0xDC that no instruction touches; without this block local the frame is 0x160 not 0x168 (score 1877)
            f32 scale = 21.800001f;

            packet.position = pos;
            packet.speed = 43.2f;
            packet.flags = 1;
            packet.checkCallback = -1;
            packet.segments = 0xD;
            packet.remaining = 0x65;
            packet.growUntil = 0x58;
            packet.growRate = scale / (packet.remaining - packet.growUntil);
            packet.shrinkFrom = 0x13;
            packet.shrinkRate = scale / packet.shrinkFrom;
            packet.emitCallback = 1;
            packet.updateCallback = 0;
            packet.emissionRate = 0.00008f;
            impact_ring_create(&packet, 0, 0xFF, 1);
        }
        if (hit != 0) {
            QuadEffectParams sprite;
            f32 fraction;
            u32 selectorRoll;
            f32 radius;
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 size;
            u32 countRoll;
            s16 colors[4][5];
            s16 count;
            u8 color[3];

            angle = -0x40 - (actor->facingAngle >> 8);
            sine = effect_cos_byte(angle);
            cosine = effect_cos_byte(angle - 0x40);
            fraction = random_fraction();
            // RULE-EXCEPTION: frame, the reference reserves a home at 0x98 that no instruction touches; radius alone gives frame 0x160 (score 2135), an unused f32 size scores 1250; radius = size = also scores 0
            size = radius = (fraction * 96.0f + 352.0f) * 0.5f;
            sprite.flags = 0x701;
            random_u32();
            sprite.timer = 0x408;
            sprite.frame = 0;
            sprite.frameSpeed = 0;
            selectorRoll = random_u32();
            sprite.alpha = selectorRoll % 41U + 0xB4;
            sprite.intensity = 0xFF;
            sprite.red = 0xFF;
            sprite.green = 0xFF;
            sprite.blue = 0xFF;
            sprite.colorAlpha = 0xFF;
            sprite.unk_18 = 0x260001;
            sprite.unk_16 = 0;
            sprite.unk_17 = 6;
            colors[0][3] = 0xFF;
            colors[0][4] = 0;
            colors[1][3] = 0xFF;
            colors[1][4] = 0;
            colors[2][3] = 0xFF;
            colors[2][4] = 0;
            colors[3][3] = 0xFF;
            colors[3][4] = 0;
            sprite.texture = 0x51;
            colors[0][0] = r;
            colors[1][0] = r;
            colors[2][0] = r;
            colors[3][0] = r;
            colors[0][1] = g;
            colors[1][1] = g;
            colors[2][1] = g;
            colors[3][1] = g;
            colors[0][2] = b;
            colors[1][2] = b;
            colors[2][2] = b;
            colors[3][2] = b;
            quad_effect_create_flat(&sprite, colors, 0xC, 0,
                          radius * sine + pos.x - radius * cosine, pos.y + 10.0f,
                          radius * sine + pos.z + radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            sprite.texture = 0x52;
            quad_effect_create_flat(&sprite, colors, 0xC, 0,
                          radius * sine + pos.x - -1.0f * radius * cosine, pos.y + 10.0f,
                          -1.0f * radius * sine + pos.z + radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            sprite.texture = 0x53;
            quad_effect_create_flat(&sprite, colors, 0xC, 0,
                          -1.0f * radius * sine + pos.x - radius * cosine, pos.y + 10.0f,
                          radius * sine + pos.z + -1.0f * radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            sprite.texture = 0x54;
            quad_effect_create_flat(&sprite, colors, 0xC, 0,
                          -1.0f * radius * sine + pos.x - -1.0f * radius * cosine, pos.y + 10.0f,
                          -1.0f * radius * sine + pos.z + -1.0f * radius * cosine, size, size, angle, 0, 0, 0xFF, 0);
            stomp_emit_dust_ring(&pos);
            countRoll = random_u32();
            count = countRoll % 21U + 0xA;
            color[0] = r;
            color[1] = g;
            color[2] = b;
            arc_run_point_callback(pos.x, pos.y, pos.z, random_fraction() * 81.0f + 150.0f,
                          0, 0xFF, count, 0x14, 0, 0.0f, (s32)color, 0xFF);
        }
    }
}

void stomp_emit_dust_ring(Vec3f *center) {
    s16 count;

    count = (s16)((random_u32() % 21U) + 0xA);
    arc_run_point_callback(center->x,
                  center->y,
                  center->z,
                  (random_fraction() * 59.0f) + 170.0f,
                  0, 0xFF, (s32)count, 0x13, 0, 0.0f, 0, 0xFF);
}
s32 stomp_quad_fade(QuadEffect *quad) {
    s16 timer;
    s32 alphaLimit;

    timer = quad->timer;
    if (timer < 0x20) {
        alphaLimit = timer * 8;
        if (alphaLimit < (s32)quad->alpha) {
            quad->alpha = (u8) alphaLimit;
        }
    }
    return 1;
}

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

s32 arc_point_stomp_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    SpriteEffect *sprite;
    SpriteEffectParams packet;
    f32 size;
    f32 damping;
    f32 fraction;
    u32 pitchRoll;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() % 26U) + 0x19;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 156U) + 0x64;
    packet.intensity = 0xFF;
    packet.primMode = 3;
    packet.envMode = 3;
    size = (random_fraction() * 401.0f) + 800.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    pitchRoll = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16) ((pitchRoll % 12U) - 0x15),
                             ((fraction * 300.0f) + 498.0f) * 0.1f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 9;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x19;
    packet.fadeRate = 0xA;
    packet.resizeTime = 0x20;
    packet.resizeRate = 1.04f;
    damping = 0.95100003f;
    sprite = sprite_effect_create(&packet, 1U, 4, ((u8 *)&eventKey)[3], 1);
    if (sprite != 0) {
        memcpy(sprite + 1, &damping, 4U);
    }
    return 1;
}

s32 stomp_dust_update(SpriteEffect *sprite, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(sprite + 1);
    remaining = gFrameTicks;
    while (remaining != 0) {
        sprite->velocity.x *= *factor;
        sprite->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
typedef struct StompFragmentPacket {
    ModelEffectParams params;
    u8 unk_7C[4];
} StompFragmentPacket;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 arc_point_stomp_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    StompFragmentPacket packet;
    f32 fraction;
    u32 random;

    packet.params.position.x = positionX;
    packet.params.position.y = positionY;
    packet.params.position.z = positionZ;
    packet.params.scale.z = packet.params.scale.y = packet.params.scale.x = 1.0f;
    packet.params.flags = 0x29E8;
    packet.params.rotation.z = packet.params.rotation.y = packet.params.rotation.x = 0.0f;
    packet.params.rotationSpeed.y = 0.0f;
    packet.params.groundOffset = 1.0f;
    packet.params.modelIndex = 0x20;
    packet.params.bounce = 0.2f;
    random = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16)((random % 21U) - 0x28),
                 ((fraction * 204.0f) + 500.0f) * 0.1f, &packet.params.velocity.x);
    packet.params.rotationSpeed.x = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.params.rotationSpeed.z = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.params.timer = (random_u32() % 51U) + 0x32;
    packet.params.gravity = ((random_fraction() * 1008.0f) + -3085.0f) * 0.001f;
    packet.params.xzScale = packet.params.yScale = ((random_fraction() * 601.0f) + 200.0f) * 0.001f;
    packet.params.callbackSet = 0;
    packet.params.visibility = 0;
    packet.params.alpha = (random_u32() % 76U) + 0xB4;
    packet.params.updateCallback = 4;
    packet.params.updateCallback2 = 0;
    packet.params.groundCallback = 0;
    packet.params.secondListCallback = 0;
    packet.params.wallCallback = 0;
    packet.params.expiredCallback = 0;
    packet.params.impactCallback = 0;
    packet.params.matrixCallback = 0;
    packet.params.lightMode = 2;
    packet.params.actor = 0;
    packet.params.actorKey = 0;
    packet.params.fadeTime = 0x20;
    packet.params.fadeRate = 7;
    model_effect_create(&packet.params, 3, 0xFF, 0, ((u8 *)&eventKey)[3], 0);
    return 1;
}
s32 stomp_fragment_update(ModelEffect *fragment) {
    f32 *rate = &gFrameTimeStep;

    fragment->position.x += fragment->velocity.x * *rate;
    fragment->position.y += (fragment->velocity.y * *rate) + (fragment->gravity * *rate * *rate * 0.5f);
    fragment->position.z += fragment->velocity.z * *rate;
    fragment->velocity.y += fragment->gravity * *rate;
    fragment->rotation.x += fragment->rotationSpeed.x * *rate;
    fragment->rotation.y += fragment->rotationSpeed.y * *rate;
    fragment->rotation.z += fragment->rotationSpeed.z * *rate;
    return 1;
}

/*
 * This unit's complete .data section, 0x80088820-0x80088868 plus end-of-object padding to 0x80088870.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

ImpactRingProfile gImpactRingProfile = { 5, (const u8 *)gImpactRingProfilePoints };

Gfx gImpactRingSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gImpactRingEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

void (*gImpactRingEmitCallbacks[])(void *, f32 *, u8, f32, f32) = {
    (void (*)(void *, f32 *, u8, f32, f32))impact_ring_emit_sprite,
    (void (*)(void *, f32 *, u8, f32, f32))impact_ring_emit_fragment,
};
s32 (*gImpactRingCheckCallbacks[])(void *) = { NULL };
void (*gImpactRingUpdateCallbacks[])(void *, f32) = { (void (*)(void *, f32))impact_ring_check_actor_hits };

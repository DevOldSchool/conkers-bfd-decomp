#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/weapons/shot_impact_particles.c
 * Boundary evidence: docs/evidence/boundaries/game/game_object_seams.md
 */

typedef struct {
    u16 spriteTexture, decalTexture;
    u8 sparkChance, particleKind, sizeBase, sizeRange;
} ShotImpactMaterial;

typedef struct {
    u8 unk_0[0x84];
    u16 width, height;
    u8 unk_88[4];
    s16 x, y, z, halfWidth, halfHeight;
    u8 unk_96[2];
    s16 flags;
    u8 unk_9A[6];
    u8 texture, unk_A1, callback, unk_A3, alpha, unk_A5[3];
} ShotImpactSpriteParams;

/* What a hit throws up on each surface material, then the size and the particle factor of each impact strength.
 * The counts 20 and 3 are those that fit up to the next object; no code checks an index against them. */
const ShotImpactMaterial gShotImpactMaterials[20] = {
    { 0, 0, 50, 0, 17, 40 },
    { 58, 59, 2, 10, 30, 12 },
    { 62, 0, 0, 10, 60, 20 },
    { 0, 63, 50, 4, 30, 12 },
    { 0, 63, 50, 4, 30, 12 },
    { 0, 63, 50, 5, 17, 40 },
    { 0, 63, 50, 9, 30, 12 },
    { 55, 0, 2, 0, 30, 12 },
    { 62, 19, 0, 8, 60, 20 },
    { 0, 63, 100, 0, 20, 6 },
    { 58, 59, 2, 10, 30, 12 },
    { 58, 59, 2, 10, 30, 12 },
    { 58, 0, 0, 10, 30, 12 },
    { 0, 0, 0, 0, 0, 0 },
    { 55, 0, 0, 17, 30, 12 },
    { 55, 56, 1, 17, 30, 12 },
    { 55, 56, 1, 17, 30, 12 },
    { 55, 56, 1, 17, 30, 12 },
    { 55, 56, 0, 17, 30, 12 },
    { 0, 0, 0, 0, 0, 0 },
};
const u16 gShotImpactSpriteSizes[3][2] = { { 128, 96 }, { 256, 256 }, { 384, 384 } };
const f32 gShotImpactDecalScales[3] = { 0.33f, 1.0f, 2.0f };

void bzero(void *, s32);
s32 guRandom(void);
void upright_sprite_init_vertices(u8 *, u8, u8, u8, u8);
void spark_burst_create(f32 *, u8, s32);
void shot_impact_emit_particles(f32, f32, f32, s32, s32, s32, s32);
void decal_create(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);
void decal_create_on_triangle(f32, f32, f32, s32, s16, u16, u8, s32, s32, s32, s32, u8, s32);

void shot_impact_create(f32 positionX, f32 positionY, f32 positionZ, s32 strength, s32 material, s32 surface,
                        s32 playerIndex) {
    s32 decalSize;
    s32 lifetime;
    s32 special;
    const ShotImpactMaterial *entry;
    ShotImpactSpriteParams packet;

    lifetime = 120;
    special = 0;
    if (material & 0x8000) {
        material ^= 0x8000;
        special = 0x8000;
    }
    entry = &gShotImpactMaterials[material];
    if (entry->decalTexture != 0) {
        decalSize = guRandom() % entry->sizeRange + entry->sizeBase + 1;
        if (strength != 1) {
            lifetime = 30;
        }
        decalSize = (s32)(gShotImpactDecalScales[strength] * (f32)decalSize);
        if (entry->decalTexture == 0x13) {
            decal_create(positionX, positionY, positionZ, 30, 0, 0x13, 0.0f, 0, decalSize, 0xF, 0x55, 0, 0xFF, 0);
        } else if (surface != 0) {
            decal_create_on_triangle(positionX, positionY, positionZ, surface, lifetime, 0xB5AD, entry->decalTexture,
                                     decalSize, 0, 0, 0, 0xFF, 0);
        } else {
            decal_create(positionX, positionY, positionZ, lifetime, 0xB5AD, entry->decalTexture, 0.0f, 0, decalSize,
                         0, 0,
                         0, 0xFF, 0);
        }
    }
    if (entry->particleKind != 0) {
        shot_impact_emit_particles(positionX, positionY, positionZ, entry->particleKind | special, strength,
                                   surface, playerIndex);
    }
    if (strength != 0 && guRandom() % 100 < entry->sparkChance) {
        {
            f32 position[3];

            position[0] = positionX;
            position[1] = positionY + 20.0f;
            position[2] = positionZ;
            spark_burst_create(position, 0xFF, 1);
        }
        if (playerIndex != 0xFF) {
            gPlayerShotImpacts[playerIndex].chance = 100;
        }
    } else if (playerIndex != 0xFF) {
        gPlayerShotImpacts[playerIndex].chance = 0;
    }
    if (entry->spriteTexture != 0) {
        const u16 *size;

        bzero(&packet, 0xA8);
        packet.x = (s32)positionX;
        packet.y = (s32)positionY;
        packet.z = (s32)positionZ;
        packet.callback = 0xD;
        packet.texture = entry->spriteTexture;
        size = gShotImpactSpriteSizes[strength];
        packet.width = size[0];
        packet.height = size[1];
        packet.flags = 0x2A00;
        packet.halfWidth = 1;
        packet.halfHeight = 1;
        packet.alpha = 0xFF;
        upright_sprite_init_vertices(&packet, 0xB4, 0xB4, 0xB4, 0xFF);
        upright_sprite_create(&packet, 0xFF, 0);
    }
}

typedef struct ShotImpactVertex {
    s16 x, y, z;
    u8 other[10];
} ShotImpactVertex;

s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void collision_select_layer(s32);
s32 guRandom(void);
void placed_object_build_transform(void *, void *);

void placed_object_create_shot_impact(PlacedObject *placedObject) {
    s16 selectedIndex;
    s32 attempts;
    s32 count;
    s32 bestHeight;
    ShotImpactVertex *vertices[3];
    // RULE-EXCEPTION: uninitialised read, selected stays unset when no surface beats -0x800000; the reference reads $s2 (beqz at 0x150E4B5C) and initialising it inserts move $s2,$zero at 0x150E4A88 (scores 200)
    s16 *(*selected)[3];
    s32 x;
    s32 index;
    s32 z;
    s32 i;
    s32 material;
    f32 height;
    ShotImpactVertex transformed[3];
    f32 outX, outY, outZ;
    f32 matrix[16];

    height = -10000.0f;
    index = placedObject - gPlacedObjects;
    attempts = 5;
    if (index < gPlacedObjectCount && index >= 0) {
        selectedIndex = index;
        count = 0;
        collision_select_layer(2);
        placed_object_build_vertices(1, &selectedIndex, 0);
        while (attempts != 0) {
            x = placedObject->x;
            z = placedObject->z;
            if (placedObject->width != 0) {
                x += (guRandom() % placedObject->width) * 2 - placedObject->width;
                z += (guRandom() % placedObject->width) * 2 - placedObject->width;
            }
            count = collision_find_placed_object_surfaces(x, z, 1, &selectedIndex);
            if (count != 0) {
                bestHeight = -0x800000;
                while (count--) {
                    if (bestHeight < gSurfaceCandidates[count].height) {
                        bestHeight = gSurfaceCandidates[count].height;
                        selected = gSurfaceCandidates[count].tri;
                        height = (f32)bestHeight * 0.00390625f;
                    }
                }
                attempts = 0;
                // RULE-EXCEPTION: same-value store, the reference sets count to 1 (li $a3,1 at 0x150E4AE0) although count is already non-zero; dropping it scores 205
                count = 1;
            } else {
                attempts--;
            }
        }
        if (count != 0) {
            s32 offset;

            if (placedObject->materials != NULL) {
                // RULE-EXCEPTION: reuse, index holds the actor index and then the surface index (as in shot_impacts_sample_ground); a separate surface local scores 152 (frame 0x128)
                index = selected - gCollisionTriangles;
                material = placedObject->materials[index - placedObject->firstTriangle];
            } else {
                material = placedObject->material;
            }
            placed_object_build_transform(matrix, placedObject);
            if (selected != NULL) {
                // RULE-EXCEPTION: in-place update, offset holds each vertex address in turn (addu $v0,$v0,$t0 at 0x150E4B84); vertices[n] = (ShotImpactVertex *)((u8 *)placedObject->vertices[gFrameBufferIndex] + (s32)(*selected)[n]) scores 200
                offset = (s32)(*selected)[0];
                offset += (u32)placedObject->vertices[gFrameBufferIndex];
                vertices[0] = (ShotImpactVertex *)offset;
                offset = (s32)(*selected)[1];
                offset += (u32)placedObject->vertices[gFrameBufferIndex];
                vertices[1] = (ShotImpactVertex *)offset;
                offset = (s32)(*selected)[2];
                offset += (u32)placedObject->vertices[gFrameBufferIndex];
                vertices[2] = (ShotImpactVertex *)offset;
                for (i = 0; i < 3; i++) {
                    matrix_transform_point(matrix, vertices[i]->x, vertices[i]->y,
                                  vertices[i]->z, &outX, &outY, &outZ);
                    transformed[i].x = outX;
                    transformed[i].y = outY;
                    transformed[i].z = outZ;
                    vertices[i] = &transformed[i];
                }
                // RULE-EXCEPTION: reuse, selected switches to the transformed triangle passed to shot_impact_create; a separate surface local scores 353 (frame 0x128)
                selected = (s16 *(*)[3])vertices;
            }
            shot_impact_create((f32)x, height, (f32)z, 1, material_get_kind(material), (s32)selected, 0);
        }
    }
}

typedef struct ShotImpactSprite {
    u8 unk_0[0x90];
    s32 age;
    s16 width;
    s16 height;
    s16 frame;
    u8 unk_9A[0xA2 - 0x9A];
    s16 halfWidth;
    s16 halfHeight;
    u8 unk_A6[0xB4 - 0xA6];
    u8 alpha;
} ShotImpactSprite;

void shot_impact_sprite_update(ShotImpactSprite *sprite) {
    if (sprite->age < 9) {
        sprite->halfHeight = (f32)(sprite->age * 90 / 9 * sprite->height) * 0.00390625f;
    } else {
        sprite->halfHeight = ((90 - (sprite->age * 90 - 810) / 600) * sprite->height) * 0.00390625f;
        if (sprite->alpha > gFrameTicks * 17) {
            sprite->alpha -= gFrameTicks * 17;
        } else {
            sprite->frame = -1;
        }
    }
    sprite->halfWidth = (s32)(sprite->width * 14.0f) >> 8;
    if (sprite->age > 0x260) {
        sprite->frame = -1;
    }
    sprite->age += gFrameTicks;
}
typedef struct ShotImpactTriangle {
    f32 values[3][3];
} ShotImpactTriangle;

void matrix_look_at_transform(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 random_fraction(void);
void collision_compute_triangle_plane();
void shot_impact_create_fragment(f32, f32, f32, f32, f32, f32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void shot_impact_emit_particles(f32 impactX, f32 impactY, f32 impactZ, s32 kind, s32 strength, s32 surface,
                                s32 playerIndex) {
    f32 base;
    f32 range;
    f32 x;
    f32 y;
    f32 z;
    s32 noMatrix;
    s32 doubled;
    s32 i;
    ShotImpactTriangle triangle;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 length;
    f32 speed;
    f32 matrix[16];
    MovingEffectParams packet;
    f32 scale;
    s32 count;
    s32 ok;
    s32 skip;
    u8 angle;

    scale = 815.0f;
    ok = 1;
    count = 1;
    noMatrix = 0;
    doubled = 0;
    skip = 0;
    speed = scale;
    bzero(&packet, 0x38);
    if (kind & 0x8000) {
        skip = 1;
        kind ^= 0x8000;
    }
    if (surface != 0) {
        for (i = 0; i < 3; i++) {
            triangle.values[i][0] = ((s16 **)surface)[i][0];
            triangle.values[i][1] = ((s16 **)surface)[i][1];
            triangle.values[i][2] = ((s16 **)surface)[i][2];
        }
        collision_compute_triangle_plane(triangle);
        nx = -gTrianglePlaneX;
        ny = -gTrianglePlaneY;
        nz = -gTrianglePlaneZ;
        length = sqrtf(nx * nx + ny * ny + nz * nz);
        if (length < 0.0001f) {
            return;
        }
        nx /= length;
        ny /= length;
        nz /= length;
        if (playerIndex != 0xFF && fabsf(ny) < 0.9f) {
            matrix_look_at_transform(matrix, 0.0f, 0.0f, 0.0f, nx, ny, nz, 0.0f, 1.0f, 0.0f);
            matrix_transform_point(matrix, 0.0f, 0.0f, 1.0f, &gPlayerShotImpacts[playerIndex].normal[0],
                          &gPlayerShotImpacts[playerIndex].normal[1], &gPlayerShotImpacts[playerIndex].normal[2]);
        } else {
            noMatrix = 1;
        }
    } else {
        noMatrix = 1;
    }
    if (playerIndex != 0xFF && noMatrix != 0) {
        gPlayerShotImpacts[playerIndex].chance = 0;
    }
    if (skip != 0) {
        return;
    }
    packet.x = (s32)impactX;
    packet.y = (s32)impactY;
    packet.z = (s32)impactZ;
    packet.red = 0xB4;
    packet.green = 0xB4;
    packet.blue = 0xB4;
    packet.alpha = 0xFF;
    packet.callback = -1;
    packet.flags = 0;
    packet.frame = 0;
    packet.step = 0;
    base = (f32)gShotImpactSpriteSizes[strength][1] * 95.0f * 0.00390625f;
    range = (f32)gShotImpactSpriteSizes[strength][1] * 130.0f * 0.00390625f;
    if (kind == 0x11) {
        packet.source = &gShotImpactKind17Texture;
    } else if (kind == 0xA) {
        packet.source = &gShotImpactSharedTexture;
    } else if (kind == 4 || kind == 9) {
        packet.source = &gShotImpactSharedTexture;
    } else if (kind == 8) {
        packet.source = &gShotImpactKind8Texture;
        base = 180.0f;
        range = 200.0f;
    } else {
        packet.source = &gShotImpactDefaultTexture;
    }
    if (strength == 2) {
        doubled = 1;
        packet.gravity = -0x175;
        count = 12;
        speed *= 0.5f * (f32)(guRandom() % 3 + 1);
    } else if (strength == 0) {
        packet.gravity = -0xDA;
        count = 12;
        speed = scale * 0.5f;
    } else {
        packet.gravity = -0xDA;
    }
    while (count-- && ok) {
        f32 velocity;
        velocity = random_fraction() * 957.0f + speed;
        angle = guRandom() % 256;
        if (doubled != 0) {
            velocity += velocity;
        }
        if (noMatrix != 0) {
            nx = math_sin_byte(angle);
            ny = 1.0f;
            nz = math_cos_byte(angle);
        } else {
            scale = math_sin_byte(angle);
            matrix_transform_point(matrix, scale * 0.5f, math_cos_byte(angle) * 0.5f, 1.0f,
                          &nx, &ny, &nz);
        }
        x = 0.315f * nx;
        y = ny;
        z = 0.315f * nz;
        packet.lifetime = guRandom() % 2 + 0x182;
        packet.vx = velocity * x;
        packet.vy = velocity * y;
        packet.vz = velocity * z;
        guRandom();
        packet.fade = 0xA;
        packet.scaleX = random_fraction() * range + base;
        packet.scaleY = random_fraction() * range + base;
        if (moving_effect_create(&packet, 0, 0, -1, 0xFF, 0) == NULL) {
            ok = 0;
        }
    }
    if ((kind == 4 || kind == 9 || kind == 5) && guRandom() % 5 == 0) {
        shot_impact_create_fragment(impactX, impactY, impactZ, nx, ny, nz, kind, strength);
    }
}
void bzero(void *, s32);
f32 math_atan2(f32, f32);
f32 random_fraction(void);
s32 guRandom(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void shot_impact_create_fragment(f32 impactX, f32 impactY, f32 impactZ, f32 normalX,
                   f32 normalY, f32 normalZ, s32 kind, s32 strength) {
    ModelEffectParams packet;
    f32 pitch;
    register f32 yaw;
    f32 fraction, one;

    bzero(&packet, 0x7C);
    if (normalY != 0.0f) {
        pitch = math_atan2(normalX, normalY) * 57.295776f;
    } else {
        pitch = 90.0f;
    }
    if (normalZ != 0.0f) {
        yaw = math_atan2(normalX, normalZ) * 57.295776f;
    } else {
        yaw = 90.0f;
    }
    one = 1.0f;
    packet.rotation.y = yaw;
    packet.rotation.z = pitch;
    packet.scale.x = one;
    packet.scale.y = one;
    packet.scale.z = one;
    packet.groundOffset = one;
    packet.xzScale = 0.17f;
    packet.yScale = 0.17f;
    packet.position.x = impactX;
    packet.position.y = impactY;
    packet.position.z = impactZ;
    packet.rotation.x = 0.0f;
    if (kind == 4) {
        packet.modelIndex = 6;
        packet.bounce = 0.6f;
    } else if (kind == 9) {
        packet.modelIndex = 8;
        packet.bounce = 0.3f;
    } else {
        packet.modelIndex = 7;
        packet.bounce = 0.3f;
    }
    packet.timer = guRandom() % 60 + 60;
    packet.flags = 0x29E9;
    fraction = random_fraction();
    packet.gravity = -0.78f;
    yaw = fraction * 4.6f + 1.5f;
    packet.velocity.x = yaw * normalX;
    packet.velocity.y = -yaw * normalY;
    packet.velocity.z = yaw * normalZ;
    packet.rotationSpeed.x = random_fraction() * 6.0f + -3.0f;
    packet.rotationSpeed.z = random_fraction() * 6.0f + -3.0f;
    fraction = random_fraction() * 6.0f + -3.0f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.rotationSpeed.y = fraction;
    packet.alpha = 0xFF;
    packet.updateCallback = 1;
    packet.updateCallback2 = 0;
    packet.groundCallback = 3;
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
    model_effect_create(&packet, 3, 0xFF, 0, 0xFF, 0);
}

typedef struct FragmentPoint {
    f32 values[3];
} FragmentPoint;

typedef struct FragmentTriangle {
    FragmentPoint vertices[3];
} FragmentTriangle;

typedef struct FragmentPackedPoint {
    s16 values[3];
} FragmentPackedPoint;

typedef struct BouncingFragment {
    u8 unk_0[0x10];
    f32 heightFactor, bounce;
    u8 unk_18[0x24];
    f32 height;
    u8 unk_40[4];
    f32 velocity[3], acceleration[3];
    u8 unk_5C[4];
    u32 flags;
} BouncingFragment;

void vector_subtract_second(void *, void *, void *);
void vector_scale(void *, f32, void *);
f32 vector_dot(f32 *, f32 *);
f32 vector_magnitude(void *);
void collision_compute_triangle_plane(FragmentTriangle);

s32 model_effect_bounce_on_ground(BouncingFragment *motion, s32 unused1, s32 unused2, s32 unused3,
                  f32 height, FragmentPackedPoint *vertices) {
    FragmentTriangle triangle;
    s32 i;

    motion->height = motion->heightFactor * 1.1f + height;
    if (motion->velocity[1] > -2.0f) {
        motion->velocity[0] = 0.0f;
        motion->flags &= ~0x6FU;
        motion->velocity[1] = 0.0f;
        motion->velocity[2] = 0.0f;
    } else {
        f32 bounce;

        if (vertices != NULL) {
            f32 mag;
            f32 dot;
            f32 velocity[3];
            Vec3f normal;
            f32 unit[3];

            for (i = 0; i < 3; i++) {
                triangle.vertices[i].values[0] = vertices[i].values[0];
                triangle.vertices[i].values[1] = vertices[i].values[1];
                triangle.vertices[i].values[2] = vertices[i].values[2];
            }
            collision_compute_triangle_plane(triangle);
            normal.x = -gTrianglePlaneX;
            normal.y = -gTrianglePlaneY;
            normal.z = -gTrianglePlaneZ;
            mag = vector_magnitude(&normal);
            if (mag > 0.00001f) {
                vector_scale(&normal, 1.0f / mag, unit);
                velocity[0] = motion->velocity[0];
                velocity[1] = motion->velocity[1];
                velocity[2] = motion->velocity[2];
                dot = vector_dot(unit, velocity);
                vector_scale(unit, 2.0f * dot, &normal);
                vector_subtract_second(velocity, &normal, &normal);
                bounce = motion->bounce;
                motion->velocity[0] = bounce * normal.x * 0.8f;
                motion->velocity[1] = bounce * normal.y;
                motion->velocity[2] = bounce * normal.z * 0.8f;
            }
        } else {
            bounce = motion->bounce;
            motion->velocity[0] *= bounce;
            motion->velocity[1] = -motion->velocity[1] * bounce;
            motion->velocity[2] *= bounce;
        }
        bounce = motion->bounce;
        motion->acceleration[0] *= bounce;
        motion->acceleration[1] *= bounce;
        motion->acceleration[2] *= bounce;
    }
    return 1;
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_111A00.c
 * Boundary evidence: docs/evidence/boundaries/game/game_object_seams.md
 */

typedef struct {
    u16 object, particle;
    u8 chance, secondary, minimum, range;
} GameE4550Material;

typedef struct {
    u8 pad00[0x84];
    u16 width, height;
    u8 pad88[4];
    s16 x, y, z, scaleX, scaleY;
    u8 pad96[2];
    s16 flags;
    u8 pad9A[6];
    u8 kind, padA1, type, padA3, alpha, padA5[3];
} GameE4550Packet;

/* What a hit throws up on each surface material, then the size and the particle factor of each impact strength.
 * The counts 20 and 3 are those that fit up to the next object; no code checks an index against them. */
const GameE4550Material D_800A1070[20] = {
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
const u16 D_800A1110[3][2] = { { 128, 96 }, { 256, 256 }, { 384, 384 } };
const f32 D_800A111C[3] = { 0.33f, 1.0f, 2.0f };

void bzero(void *, s32);
s32 guRandom(void);
void upright_sprite_init_vertices(u8 *, u8, u8, u8, u8);
void spark_burst_create(f32 *, u8, s32);
void func_150E4E04(f32, f32, f32, s32, s32, s32, s32);
void decal_create(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);
void decal_create_on_triangle(f32, f32, f32, s32, s16, u16, u8, s32, s32, s32, s32, u8, s32);

void func_150E4550(f32 positionX, f32 positionY, f32 positionZ, s32 arg3, s32 arg4, s32 surface, s32 arg6) {
    s32 count;
    s32 lifetime;
    s32 special;
    const GameE4550Material *entry;
    GameE4550Packet packet;

    lifetime = 120;
    special = 0;
    if (arg4 & 0x8000) {
        arg4 ^= 0x8000;
        special = 0x8000;
    }
    entry = &D_800A1070[arg4];
    if (entry->particle != 0) {
        count = guRandom() % entry->range + entry->minimum + 1;
        if (arg3 != 1) {
            lifetime = 30;
        }
        count = (s32)(D_800A111C[arg3] * (f32)count);
        if (entry->particle == 0x13) {
            decal_create(positionX, positionY, positionZ, 30, 0, 0x13, 0.0f, 0, count, 0xF, 0x55, 0, 0xFF, 0);
        } else if (surface != 0) {
            decal_create_on_triangle(positionX, positionY, positionZ, surface, lifetime, 0xB5AD, entry->particle,
                                     count, 0, 0, 0, 0xFF, 0);
        } else {
            decal_create(positionX, positionY, positionZ, lifetime, 0xB5AD, entry->particle, 0.0f, 0, count, 0, 0,
                         0, 0xFF, 0);
        }
    }
    if (entry->secondary != 0) {
        func_150E4E04(positionX, positionY, positionZ, entry->secondary | special, arg3, surface, arg6);
    }
    if (arg3 != 0 && guRandom() % 100 < entry->chance) {
        {
            f32 position[3];

            position[0] = positionX;
            position[1] = positionY + 20.0f;
            position[2] = positionZ;
            spark_burst_create(position, 0xFF, 1);
        }
        if (arg6 != 0xFF) {
            D_800D9960[arg6].chance = 100;
        }
    } else if (arg6 != 0xFF) {
        D_800D9960[arg6].chance = 0;
    }
    if (entry->object != 0) {
        const u16 *size;

        bzero(&packet, 0xA8);
        packet.x = (s32)positionX;
        packet.y = (s32)positionY;
        packet.z = (s32)positionZ;
        packet.type = 0xD;
        packet.kind = entry->object;
        size = D_800A1110[arg3];
        packet.width = size[0];
        packet.height = size[1];
        packet.flags = 0x2A00;
        packet.scaleX = 1;
        packet.scaleY = 1;
        packet.alpha = 0xFF;
        upright_sprite_init_vertices(&packet, 0xB4, 0xB4, 0xB4, 0xFF);
        upright_sprite_create(&packet, 0xFF, 0);
    }
}

typedef struct GameE4928Vertex {
    s16 x, y, z;
    u8 other[10];
} GameE4928Vertex;

s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void collision_select_layer(s32);
s32 guRandom(void);
void placed_object_build_transform(void *, void *);

void func_150E4928(PlacedObject *placedObject) {
    s16 selectedIndex;
    s32 attempts;
    s32 count;
    s32 bestHeight;
    GameE4928Vertex *vertices[3];
    // RULE-EXCEPTION: uninitialised read, selected stays unset when no surface beats -0x800000; the reference reads $s2 (beqz at 0x150E4B5C) and initialising it inserts move $s2,$zero at 0x150E4A88 (scores 200)
    s16 *(*selected)[3];
    s32 x;
    s32 index;
    s32 z;
    s32 i;
    s32 material;
    f32 height;
    GameE4928Vertex transformed[3];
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
                // RULE-EXCEPTION: reuse, index holds the actor index and then the surface index (as in func_150E42F8); a separate surface local scores 152 (frame 0x128)
                index = selected - gCollisionTriangles;
                material = placedObject->materials[index - placedObject->firstTriangle];
            } else {
                material = placedObject->material;
            }
            placed_object_build_transform(matrix, placedObject);
            if (selected != NULL) {
                // RULE-EXCEPTION: in-place update, offset holds each vertex address in turn (addu $v0,$v0,$t0 at 0x150E4B84); vertices[n] = (GameE4928Vertex *)((u8 *)placedObject->vertices[gFrameBufferIndex] + (s32)(*selected)[n]) scores 200
                offset = (s32)(*selected)[0];
                offset += (u32)placedObject->vertices[gFrameBufferIndex];
                vertices[0] = (GameE4928Vertex *)offset;
                offset = (s32)(*selected)[1];
                offset += (u32)placedObject->vertices[gFrameBufferIndex];
                vertices[1] = (GameE4928Vertex *)offset;
                offset = (s32)(*selected)[2];
                offset += (u32)placedObject->vertices[gFrameBufferIndex];
                vertices[2] = (GameE4928Vertex *)offset;
                for (i = 0; i < 3; i++) {
                    matrix_transform_point(matrix, vertices[i]->x, vertices[i]->y,
                                  vertices[i]->z, &outX, &outY, &outZ);
                    transformed[i].x = outX;
                    transformed[i].y = outY;
                    transformed[i].z = outZ;
                    vertices[i] = &transformed[i];
                }
                // RULE-EXCEPTION: reuse, selected switches to the transformed triangle passed to func_150E4550; a separate surface local scores 353 (frame 0x128)
                selected = (s16 *(*)[3])vertices;
            }
            func_150E4550((f32)x, height, (f32)z, 1, material_get_kind(material), (s32)selected, 0);
        }
    }
}

typedef struct Game111670Fader {
    u8 pad0[0x90];
    s32 f90;
    s16 f94;
    s16 f96;
    s16 f98;
    u8 pad9A[0xA2 - 0x9A];
    s16 fA2;
    s16 fA4;
    u8 padA6[0xB4 - 0xA6];
    u8 fB4;
} Game111670Fader;

void func_150E4CBC(Game111670Fader *a) {
    if (a->f90 < 9) {
        a->fA4 = (f32)(a->f90 * 90 / 9 * a->f96) * 0.00390625f;
    } else {
        a->fA4 = ((90 - (a->f90 * 90 - 810) / 600) * a->f96) * 0.00390625f;
        if (a->fB4 > gFrameTicks * 17) {
            a->fB4 -= gFrameTicks * 17;
        } else {
            a->f98 = -1;
        }
    }
    a->fA2 = (s32)(a->f94 * 14.0f) >> 8;
    if (a->f90 > 0x260) {
        a->f98 = -1;
    }
    a->f90 += gFrameTicks;
}
typedef struct GameE4E04Triangle {
    f32 values[3][3];
} GameE4E04Triangle;

void matrix_look_at_transform(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 random_fraction(void);
void func_15049350();
void func_150E5558(f32, f32, f32, f32, f32, f32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_150E4E04(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    f32 base;
    f32 range;
    f32 x;
    f32 y;
    f32 z;
    s32 noMatrix;
    s32 doubled;
    s32 i;
    GameE4E04Triangle triangle;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 length;
    f32 speed;
    f32 matrix[16];
    Game1944C0MovingEffectParams packet;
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
    if (arg3 & 0x8000) {
        skip = 1;
        arg3 ^= 0x8000;
    }
    if (arg5 != 0) {
        for (i = 0; i < 3; i++) {
            triangle.values[i][0] = ((s16 **)arg5)[i][0];
            triangle.values[i][1] = ((s16 **)arg5)[i][1];
            triangle.values[i][2] = ((s16 **)arg5)[i][2];
        }
        func_15049350(triangle);
        nx = -D_800CC210;
        ny = -D_800CC214;
        nz = -D_800CC218;
        length = sqrtf(nx * nx + ny * ny + nz * nz);
        if (length < 0.0001f) {
            return;
        }
        nx /= length;
        ny /= length;
        nz /= length;
        if (arg6 != 0xFF && fabsf(ny) < 0.9f) {
            matrix_look_at_transform(matrix, 0.0f, 0.0f, 0.0f, nx, ny, nz, 0.0f, 1.0f, 0.0f);
            matrix_transform_point(matrix, 0.0f, 0.0f, 1.0f, &D_800D9960[arg6].normal[0],
                          &D_800D9960[arg6].normal[1], &D_800D9960[arg6].normal[2]);
        } else {
            noMatrix = 1;
        }
    } else {
        noMatrix = 1;
    }
    if (arg6 != 0xFF && noMatrix != 0) {
        D_800D9960[arg6].chance = 0;
    }
    if (skip != 0) {
        return;
    }
    packet.x = (s32)arg0;
    packet.y = (s32)arg1;
    packet.z = (s32)arg2;
    packet.red = 0xB4;
    packet.green = 0xB4;
    packet.blue = 0xB4;
    packet.alpha = 0xFF;
    packet.callback = -1;
    packet.flags = 0;
    packet.frame = 0;
    packet.step = 0;
    base = (f32)D_800A1110[arg4][1] * 95.0f * 0.00390625f;
    range = (f32)D_800A1110[arg4][1] * 130.0f * 0.00390625f;
    if (arg3 == 0x11) {
        packet.source = &D_8009187C;
    } else if (arg3 == 0xA) {
        packet.source = &D_800918A0;
    } else if (arg3 == 4 || arg3 == 9) {
        packet.source = &D_800918A0;
    } else if (arg3 == 8) {
        packet.source = &D_80090520;
        base = 180.0f;
        range = 200.0f;
    } else {
        packet.source = &D_800918AC;
    }
    if (arg4 == 2) {
        doubled = 1;
        packet.gravity = -0x175;
        count = 12;
        speed *= 0.5f * (f32)(guRandom() % 3 + 1);
    } else if (arg4 == 0) {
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
    if ((arg3 == 4 || arg3 == 9 || arg3 == 5) && guRandom() % 5 == 0) {
        func_150E5558(arg0, arg1, arg2, nx, ny, nz, arg3, arg4);
    }
}
void bzero(void *, s32);
f32 math_atan2(f32, f32);
f32 random_fraction(void);
s32 guRandom(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void func_150E5558(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                   f32 arg4, f32 arg5, s32 arg6, s32 arg7) {
    ModelEffectParams packet;
    f32 pitch;
    register f32 yaw;
    f32 fraction, one;

    bzero(&packet, 0x7C);
    if (arg4 != 0.0f) {
        pitch = math_atan2(arg3, arg4) * 57.295776f;
    } else {
        pitch = 90.0f;
    }
    if (arg5 != 0.0f) {
        yaw = math_atan2(arg3, arg5) * 57.295776f;
    } else {
        yaw = 90.0f;
    }
    one = 1.0f;
    packet.rotation.y = yaw;
    packet.rotation.z = pitch;
    packet.scale.x = one;
    packet.scale.y = one;
    packet.scale.z = one;
    packet.unk_00 = one;
    packet.unk_08 = 0.17f;
    packet.unk_0C = 0.17f;
    packet.position.x = arg0;
    packet.position.y = arg1;
    packet.position.z = arg2;
    packet.rotation.x = 0.0f;
    if (arg6 == 4) {
        packet.modelIndex = 6;
        packet.unk_04 = 0.6f;
    } else if (arg6 == 9) {
        packet.modelIndex = 8;
        packet.unk_04 = 0.3f;
    } else {
        packet.modelIndex = 7;
        packet.unk_04 = 0.3f;
    }
    packet.timer = guRandom() % 60 + 60;
    packet.flags = 0x29E9;
    fraction = random_fraction();
    packet.gravity = -0.78f;
    yaw = fraction * 4.6f + 1.5f;
    packet.velocity.x = yaw * arg3;
    packet.velocity.y = -yaw * arg4;
    packet.velocity.z = yaw * arg5;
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
    packet.unk_64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.unk_67 = 0;
    packet.matrixCallback = 0;
    packet.unk_6A = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    model_effect_create(&packet, 3, 0xFF, 0, 0xFF, 0);
}

typedef struct Game111670Point {
    f32 values[3];
} Game111670Point;

typedef struct Game111670Triangle {
    Game111670Point vertices[3];
} Game111670Triangle;

typedef struct Game111670PackedPoint {
    s16 values[3];
} Game111670PackedPoint;

typedef struct Game111670Motion {
    u8 pad0[0x10];
    f32 heightFactor, bounce;
    u8 pad18[0x24];
    f32 height;
    u8 pad40[4];
    f32 velocity[3], acceleration[3];
    u8 pad5C[4];
    u32 flags;
} Game111670Motion;

void vector_subtract_second(void *, void *, void *);
void vector_scale(void *, f32, void *);
f32 vector_dot(f32 *, f32 *);
f32 vector_magnitude(void *);
void func_15049350(Game111670Triangle);

s32 func_150E5810(Game111670Motion *motion, s32 unused1, s32 unused2, s32 unused3,
                  f32 height, Game111670PackedPoint *vertices) {
    Game111670Triangle triangle;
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
            func_15049350(triangle);
            normal.x = -D_800CC210;
            normal.y = -D_800CC214;
            normal.z = -D_800CC218;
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

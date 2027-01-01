#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/model_0d_death_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

/* Three points in a model joint's own space that the unit turns into world positions to measure the joint's height and radius.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gModel0DDeathCenterOffset = { 0.0f, 0.0f, 0.0f };
const Vec3f gModel0DDeathHeightOffset = { 0.0f, 83.0f, 0.0f };
const Vec3f gModel0DDeathRadiusOffset = { 136.0f, -88.0f, 0.0f };

typedef struct Model0DTrailBurst {
    Vec3f position;
    f32 motionRanges[6];
    s16 countAnglesCapacityLife[10];
    u8 textureAndFlags[4];
    s32 callbacks[6];
    u8 intensityAndAlpha[4];
    s32 lightAndRenderSettings[9];
    u8 colorModes[4];
    s16 fadeTiming[2];
    s32 groundMaterial;
} Model0DTrailBurst;

void actor_death_model_0d_emit_debris(f32 *, f32 *, f32 *, f32 *, u8, s32);
void actor_death_model_0d_create_sprite(Vec3f *, f32 *, f32 *, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void collision_get_actor_ground(void *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, void *);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void trail_motion_emit(Model0DTrailBurst *, u8, s32);
f32 random_fraction(void);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void actor_death_model_0d_burst(Actor *actor, u8 eventKey, s32 group) {
    Vec3f targets[2];
    Vec3f origin;
    f32 speed;
    f32 sinYaw;
    f32 cosYaw;
    f32 sinPitch;
    f32 cosPitch;
    ModelEffectParams particle;
    f32 sinA;
    f32 cosA;
    f32 scaleA;
    f32 scaleB;
    f32 offsetX;
    f32 offsetZ;
    Vec3f pos;
    f32 height;
    f32 radius;
    f32 ratio;
    Vec3f heightPoint;
    Vec3f radiusPoint;
    f32 hit[12];
    Vec3f probe;

    if (actor == NULL) {
        return;
    }
    if (actor->jointMatrices != NULL) {
        matrix_get_position((void *)(s32)actor->jointMatrices, 4, &targets[0].x);
        matrix_get_position((void *)(s32)actor->jointMatrices, 5, &targets[1].x);
        matrix_get_position((void *)(s32)actor->jointMatrices, 0, &origin.x);
    } else {
        origin.x = actor->x_position;
        origin.y = actor->y_position;
        origin.z = actor->z_position;
        targets[0].x = origin.x + 20.0f;
        targets[0].y = origin.y + 130.0f;
        targets[0].z = origin.z;
        targets[1].x = origin.x - 20.0f;
        targets[1].y = origin.y + 130.0f;
        targets[1].z = origin.z;
    }
    sinA = effect_cos_byte(actor->moveAngle >> 8);
    cosA = effect_cos_byte((actor->moveAngle >> 8) + 0x40);
    offsetX = actor->xz_velocity * sinA;
    offsetZ = actor->xz_velocity * cosA;
    {
        s32 matrix;

        if (actor->jointMatrices != NULL) {
            matrix = (s32)&actor->jointMatrices[2];
            matrix_transform_offset(&gModel0DDeathCenterOffset.x, &pos.x, matrix);
            matrix_transform_offset(&gModel0DDeathHeightOffset.x, &heightPoint.x, matrix);
            matrix_transform_offset(&gModel0DDeathRadiusOffset.x, &radiusPoint.x, matrix);
            {
                f32 dx;
                f32 dz;

                height = fabsf(pos.y - heightPoint.y);
                dx = radiusPoint.x - heightPoint.x;
                dz = radiusPoint.z - heightPoint.z;
                radius = sqrtf(dx * dx + dz * dz);
            }
        } else {
            actor_get_collision_cylinder(actor, &pos, &radius, &height);
        }
    }
    if (radius) {
        ratio = height / radius;
    } else {
        ratio = 1.0f;
    }
    actor_death_model_0d_emit_debris(&pos, &height, &radius, &ratio, eventKey, group);
    actor_death_model_0d_create_sprite(&pos, &height, &radius, eventKey, group);
    {
        s16 yaw;
        s16 pitch;
        f32 horiz;
        s8 i;
        f32 scale;
        Model0DTrailBurst packet;

        probe.x = pos.x;
        probe.y = pos.y + 100.0f;
        probe.z = pos.z;
        collision_get_actor_ground(hit, actor);
        if (collision_find_ground(&probe, 0, pos.y - 2000.0f, hit) != 0) {
            probe.y = hit[0];
            arc_run_point_callback(probe.x, probe.y + 31.0f, probe.z, radius, 0, 0xFF, (random_u32() % 11U) + 30,
                                   0x19, 0, 0.0f, 0, eventKey);
        }
        particle.modelIndex = 0;
        particle.timer = 300;
        particle.bounce = 0.6f;
        particle.rotation.x = actor->pitch;
        particle.rotation.y = actor->yaw;
        particle.rotation.z = actor->roll;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x197D;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 1;
        particle.secondListCallback = 0;
        particle.wallCallback = 1;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.6f;
        scaleA = actor->xz_scale;
        if (scaleA > 1.0f) {
            scaleA = 1.0f;
        }
        if (scaleA < 0.5f) {
            scaleA = 0.5f;
        }
        scaleB = actor->y_scale;
        if (scaleB > 1.0f) {
            scaleB = 1.0f;
        }
        if (scaleB < 0.5f) {
            scaleB = 0.5f;
        }
        particle.groundOffset = (28.0f * scaleB + 28.0f * scaleA) * 0.5f;
        particle.xzScale = 3.0f * scaleA;
        particle.yScale = 3.0f * scaleB;
        for (i = 0; i < 2; i++) {
            speed = random_fraction() * 30.0f * actor->y_scale + 10.0f;
            yaw = random_u32() & 0x7F;
            pitch = -0x20 - (random_u32() & 0x1F);
            sinYaw = effect_cos_byte(yaw);
            cosYaw = effect_cos_byte(yaw - 0x40);
            sinPitch = effect_cos_byte(pitch);
            cosPitch = effect_cos_byte(pitch - 0x40);
            horiz = speed * sinPitch;
            particle.position = targets[i];
            particle.velocity.x = horiz * cosYaw + offsetX;
            particle.velocity.y = -speed * cosPitch;
            particle.velocity.z = horiz * sinYaw + offsetZ;
            particle.rotationSpeed.x = 30.0f - random_fraction() * 60.0f;
            particle.rotationSpeed.y = 30.0f - random_fraction() * 60.0f;
            model_effect_create(&particle, 3, 2, 0, eventKey, 0);
            scale = ((actor->xz_scale + actor->y_scale) * 0.5f) / 0.96f;
            packet.position = targets[i];
            packet.motionRanges[0] = 3.0f * scale;
            packet.motionRanges[1] = 3.0f * scale;
            packet.motionRanges[2] = 0.6f;
            packet.motionRanges[3] = 0.231f;
            packet.motionRanges[4] = 15.0f * scale;
            packet.motionRanges[5] = 10.0f * scale;
            packet.countAnglesCapacityLife[0] = 4;
            packet.countAnglesCapacityLife[1] = 4;
            packet.countAnglesCapacityLife[2] = 0;
            packet.countAnglesCapacityLife[3] = 0xFF;
            packet.countAnglesCapacityLife[4] = -0x3F;
            packet.countAnglesCapacityLife[5] = 0x4B;
            packet.countAnglesCapacityLife[6] = 3;
            packet.countAnglesCapacityLife[7] = 3;
            packet.countAnglesCapacityLife[8] = 0x32;
            packet.countAnglesCapacityLife[9] = 0x14;
            packet.textureAndFlags[0] = 1;
            packet.textureAndFlags[1] = 0x21;
            packet.textureAndFlags[2] = 0x48;
            packet.callbacks[0] = 1;
            packet.callbacks[1] = 0;
            packet.callbacks[2] = 0;
            packet.callbacks[3] = 0;
            packet.callbacks[4] = 0;
            packet.callbacks[5] = 0;
            packet.intensityAndAlpha[0] = 0;
            packet.intensityAndAlpha[1] = 0x9B;
            packet.intensityAndAlpha[2] = 0x64;
            packet.lightAndRenderSettings[0] = 3;
            packet.lightAndRenderSettings[1] = 0xFF;
            packet.lightAndRenderSettings[2] = 0;
            packet.lightAndRenderSettings[3] = 0x220005;
            packet.lightAndRenderSettings[4] = 0x1D0600;
            packet.lightAndRenderSettings[5] = 1;
            packet.lightAndRenderSettings[6] = 0x3B;
            packet.lightAndRenderSettings[7] = 0x80;
            packet.lightAndRenderSettings[8] = 0x20;
            packet.colorModes[0] = 0;
            packet.colorModes[1] = 7;
            packet.fadeTiming[0] = 0xA;
            packet.fadeTiming[1] = 0x19;
            packet.groundMaterial = actor->groundMaterial;
            trail_motion_emit(&packet, eventKey, group);
        }
    }
}
f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *display_list_debris_create(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, f32, u8, s16, u8, s32, u8, s32);

void actor_death_model_0d_emit_debris(f32 *center, f32 *height, f32 *radius, f32 *heightRatio, u8 eventKey,
                                      s32 group) {
    s16 yaw;
    s16 pitch;
    f32 position[3];
    f32 rotation[3];
    f32 velocity[3];
    f32 spin[3];
    s32 count;

    count = (random_u32() % 26U) + 0x23;
    if (count > 0) {
        do {
            yaw = random_u32() & 0xFF;
            pitch = (random_u32() % 61U) - 0x3F;
            math_spherical_to_vector(yaw, pitch, *radius, position);
            position[1] *= *heightRatio;
            position[0] += center[0];
            position[1] += center[1];
            position[2] += center[2];
            rotation[0] = random_fraction() * 360.0f;
            rotation[1] = random_fraction() * 360.0f;
            rotation[2] = random_fraction() * 360.0f;
            math_spherical_to_vector(yaw, pitch,
                           (random_fraction() * 1221.0f + 1806.0f) * 0.00999999978f,
                           velocity);
            spin[0] = (random_fraction() * 3140.0f + -1570.0f) * 0.00999999978f;
            spin[1] = 0.0f;
            spin[2] = (random_fraction() * 3140.0f + -1570.0f) * 0.00999999978f;
            display_list_debris_create(position, rotation,
                           (random_fraction() * 104.0f + 78.0f) * 0.001f,
                           velocity, spin,
                           (random_fraction() * 633.0f + -1064.0f) * 0.001f,
                           0.94253397f, 1, (random_u32() % 51U) + 0x4B,
                           0, 0, 0xFF, 1);
            count--;
        } while (count != 0);
    }
}

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void actor_death_model_0d_create_sprite(Vec3f *center, f32 *height, f32 *radius, u8 eventKey, s32 group) {
    SpriteEffectParams descriptor;
    s32 second;
    s32 first;

    descriptor.texture = 0x29;
    descriptor.modes = 0xE03;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0;
    descriptor.timer = (random_u32() % 11U) + 0x23;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red2 = 0xB0;
    descriptor.green2 = 0xA0;
    descriptor.blue2 = 0x2A;
    descriptor.red = 0x40;
    descriptor.green = 0xB;
    descriptor.blue = 0x6A;
    descriptor.colorAlpha = 0xFF;
    descriptor.alpha = (random_u32() % 51U) + 0x64;
    descriptor.intensity = 0xFF;
    descriptor.primMode = 3;
    descriptor.envMode = 3;
    descriptor.halfWidth = *radius * 20.0f;
    descriptor.halfHeight = *height * 20.0f;
    descriptor.position = *center;
    descriptor.offset.x = 0.0f;
    descriptor.offset.y = 0.0f;
    descriptor.offset.z = 0.0f;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.gravity = 0.0f;
    first = (random_u32() & 1) ? 0x40 : 0;
    second = (random_u32() & 1) ? 0x80 : 0;
    descriptor.flags = second | 0xE01 | first | 0x8000 | 0x4000;
    descriptor.updateCallback = -1;
    descriptor.expiredCallback = -1;
    descriptor.fadeTime = 0x19;
    descriptor.fadeRate = 0xA;
    descriptor.resizeTime = 0x28;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.resizeRate = 1.009518f;
    sprite_effect_create(&descriptor, 1, 0, eventKey, group);
}
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);

s32 arc_point_model_0d_sprite(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                  s32 originXBits, s32 originYBits, s32 originZBits, s32 heading, s32 baseAngle,
                  s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    f32 damping;
    s16 angle;
    SpriteEffectParams descriptor;
    SpriteEffect *object;
    s32 second;
    s32 first;

    descriptor.texture = 0x29;
    descriptor.modes = 0xE03;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0;
    damping = 0.917241f;
    descriptor.timer = (random_u32() & 0xF) + 0x19;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red2 = 0xB0;
    descriptor.green2 = 0xA0;
    descriptor.blue2 = 0x2A;
    descriptor.red = 0x40;
    descriptor.green = 0xB;
    descriptor.blue = 0x6A;
    descriptor.colorAlpha = 0xFF;
    descriptor.alpha = (random_u32() % 71U) + 0x3C;
    descriptor.intensity = 0xFF;
    descriptor.primMode = 3;
    descriptor.envMode = 3;
    descriptor.halfWidth = descriptor.halfHeight = (random_fraction() * 15738.0f + 24699.0f) * 0.01f;
    descriptor.position.x = x;
    descriptor.position.y = y;
    descriptor.position.z = z;
    descriptor.offset.x = 0.0f;
    descriptor.offset.y = 0.0f;
    descriptor.offset.z = 0.0f;
    angle = heading;
    math_polar_to_xy(angle, (random_fraction() * 154.0f + 205.0f) * 0.1f,
                   &descriptor.velocity.x, &descriptor.velocity.z);
    descriptor.velocity.y = 0.0f;
    descriptor.gravity = 0.0f;
    first = (random_u32() & 1) ? 0x40 : 0;
    if (random_u32() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    descriptor.flags = second | 0xE05 | first | 0x8000 | 0x4000;
    descriptor.updateCallback = 0xA;
    descriptor.expiredCallback = -1;
    descriptor.fadeTime = 0x1C;
    descriptor.fadeRate = 9;
    descriptor.resizeTime = 0x19;
    descriptor.drawCallback = -1;
    descriptor.callbackSet = 0;
    descriptor.resizeRate = 1.033333f;
    object = sprite_effect_create(&descriptor, 1, 4, (u8)eventKey, 1);
    if (object != 0) {
        memcpy(object + 1, &damping, 4);
    }
    return 1;
}

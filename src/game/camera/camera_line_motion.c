#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/camera/camera_line_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

f32 vector_magnitude(void *);

typedef struct Game15B200CameraSettings {
    u8 unk_0[8];
    u32 vertical;
    u8 unk_C[4];
    s16 center[3];
    s16 distance;
    u8 unk_18[4];
    s32 mode;
    u32 speed;
    f32 cosPitch;
    f32 sinPitch;
    f32 sinYaw;
    f32 cosYaw;
} Game15B200CameraSettings;

typedef struct Game15B200Camera {
    u8 mode;
    u8 unknown1[3];
    Vec3f origin;
    Vec3f direction;
    f32 inverse;
    f32 speed;
    f32 vertical;
    f32 acceleration;
    f32 maximum;
    f32 accelerationVelocity;
    f32 maximumVelocity;
    Vec3f target;
} Game15B200Camera;

typedef struct Game15B200Actor {
    u8 unknown0[0x23C];
    u8 immediate;
    u8 unknown23D[0x7F];
    Vec3f anchor;
    u8 unknown2C8[0x30];
    Vec3f position;
    u8 unknown304[0xBC];
    Vec3f velocity;
    u8 unknown3CC[0x330];
    Game15B200CameraSettings settings;
    u8 unk_730[0x84];
    f32 timestep;
    u8 unknown7B8[0xB8];
    Game15B200Camera camera;
} Game15B200Actor;

void camera_init_line(Game15B200Actor *actor) {
    f32 x;
    f32 z;
    f32 y;
    f32 distance;
    f32 dy;
    f32 dx;
    f32 dz;
    Vec3f vector;
    Game15B200Camera *camera;
    Game15B200CameraSettings *settings;

    camera = &actor->camera;
    settings = &actor->settings;
    x = settings->center[0];
    y = settings->center[1];
    z = settings->center[2];
    distance = settings->distance;
    // RULE-EXCEPTION: reuse, dx holds the horizontal distance before the x offset (0x1512DDA0 mul.s $fv0 computes cosPitch * distance into dx's register, 0x1512DDB0 mul.s $fv0,$ft3,$fv0 scales it in place); projecting distance in place instead (distance *= cosPitch) scores 280
    dx = settings->cosPitch * distance;
    dy = settings->sinPitch * distance;
    // RULE-EXCEPTION: reuse, distance holds the horizontal distance after dy (0x1512DDAC mov.s $fv1,$fv0 copies it into distance's register); copying it into dz instead scores 35 and reusing dz for it scores 670
    distance = dx;
    dx = settings->sinYaw * distance;
    dz = -distance * settings->cosYaw;
    camera->origin.x = x - dx;
    camera->origin.y = y - dy;
    camera->origin.z = z - dz;
    vector.x = 2.0f * dx;
    vector.y = 2.0f * dy;
    vector.z = 2.0f * dz;
    camera->inverse = 1.0f / vector_magnitude(&vector);
    camera->direction.x = camera->inverse * vector.x;
    camera->direction.y = camera->inverse * vector.y;
    camera->direction.z = camera->inverse * vector.z;
    camera->speed = settings->speed;
    camera->vertical = settings->vertical;
    camera->mode = settings->mode;
    camera->acceleration = 0.0f;
    camera->maximum = 0.0f;
}

f32 sqrtf(f32);
__pragma(1, sqrtf);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);

void camera_move_along_line(Game15B200Actor *actor) {
    Game15B200Camera *camera;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x60 that no instruction touches; without this local offset moves to sp+0x58 and the frame keeps 0x68 only by alignment (score 56)
    s32 mode;
    Vec3f offset;
    f32 distance;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x4C that no instruction touches; without this local the 0x1512DEF0 spill moves from sp+0x28 to sp+0x2C (score 8)
    Vec3f *origin;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x48 that no instruction touches; without this local the 0x1512DEF0 spill moves from sp+0x28 to sp+0x2C (score 8)
    Vec3f *anchor;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x44 that no instruction touches; without this local the 0x1512DEF0 spill moves from sp+0x28 to sp+0x2C (score 8); a head-only direction pointer also scores 0, and target used throughout scores 1047
    Vec3f *target;

    camera = &actor->camera;
    anchor = &actor->anchor;
    origin = &camera->origin;
    target = &camera->target;
    distance = sqrtf((origin->x - anchor->x) * (origin->x - anchor->x) + (origin->y - anchor->y) * (origin->y - anchor->y) + (origin->z - anchor->z) * (origin->z - anchor->z));
    target->x = origin->x + camera->direction.x * distance;
    target->y = origin->y + camera->direction.y * distance;
    target->z = origin->z + camera->direction.z * distance;
    offset.y = camera->vertical;
    mode = camera->mode;
    switch (mode) {
        case 0:
            offset.x = camera->speed * camera->direction.z;
            offset.z = camera->speed * -camera->direction.x;
            break;
        case 1:
            offset.x = camera->speed * -camera->direction.z;
            offset.z = camera->speed * camera->direction.x;
            break;
        case 2:
            offset.x = camera->speed * camera->direction.x;
            offset.z = camera->speed * camera->direction.z;
            break;
        case 3:
            offset.x = camera->speed * -camera->direction.x;
            offset.z = camera->speed * -camera->direction.z;
            break;
    }
    camera->target.x += offset.x;
    camera->target.y += offset.y;
    camera->target.z += offset.z;
    if (actor->immediate != 0) {
        actor->position.x = camera->target.x;
        actor->position.y = camera->target.y;
        actor->position.z = camera->target.z;
        camera->acceleration = 40.0f;
        camera->maximum = 40.0f;
        return;
    }
    math_spring_to_target(&camera->acceleration, 10.0f, &camera->accelerationVelocity, 0.6f, 1.4f, actor->timestep);
    math_spring_to_target(&camera->maximum, 10.0f, &camera->maximumVelocity, 0.6f, 1.4f, actor->timestep);
    math_spring_to_target(&actor->position.x, camera->target.x, &actor->velocity.x, camera->acceleration, camera->maximum, actor->timestep);
    math_spring_to_target(&actor->position.y, camera->target.y, &actor->velocity.y, camera->acceleration, camera->maximum, actor->timestep);
    math_spring_to_target(&actor->position.z, camera->target.z, &actor->velocity.z, camera->acceleration, camera->maximum, actor->timestep);
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_15B200.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1512DEA4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 func_150AD930(void *);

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

void func_1512DD50(Game15B200Actor *actor) {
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
    camera->inverse = 1.0f / func_150AD930(&vector);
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
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
extern f32 D_800A3710;
extern f32 D_800A3714;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1512DEA4 CURRENT (4583) */
void func_1512DEA4(Game15B200Actor *actor) {
    Vec3f offset;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    volatile f32 dz;
    f32 distance;
    f32 speed;
    Game15B200Camera *camera;
    s32 mode;

    x = actor->camera.origin.x;
    y = actor->camera.origin.y;
    dx = x - actor->anchor.x;
    z = actor->camera.origin.z;
    dy = y - actor->anchor.y;
    dz = z - actor->anchor.z;
    camera = &actor->camera;
    distance = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
    actor->camera.target.x = x + actor->camera.direction.x * distance;
    actor->camera.target.y = y + actor->camera.direction.y * distance;
    actor->camera.target.z = z + actor->camera.direction.z * distance;
    offset.y = actor->camera.vertical;
    mode = actor->camera.mode;
    if (mode != 0) {
        camera = &actor->camera;
        if (mode != 1) {
            camera = &actor->camera;
            if (mode != 2) {
                camera = &actor->camera;
                if (mode != 3) {
                    camera = &actor->camera;
                } else {
                    speed = camera->speed;
                    offset.x = speed * -camera->direction.x;
                    offset.z = speed * -camera->direction.z;
                }
            } else {
                speed = camera->speed;
                offset.x = speed * camera->direction.x;
                offset.z = speed * camera->direction.z;
            }
        } else {
            speed = camera->speed;
            offset.x = speed * -camera->direction.z;
            offset.z = speed * camera->direction.x;
        }
    } else {
        speed = camera->speed;
        offset.x = speed * camera->direction.z;
        offset.z = speed * -camera->direction.x;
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
    func_150495B0(&camera->acceleration, 10.0f, &camera->accelerationVelocity, 0.6f, D_800A3710, actor->timestep);
    func_150495B0(&camera->maximum, 10.0f, &camera->maximumVelocity, 0.6f, D_800A3714, actor->timestep);
    func_150495B0(&actor->position.x, camera->target.x, &actor->velocity.x, camera->acceleration, camera->maximum, actor->timestep);
    func_150495B0(&actor->position.y, camera->target.y, &actor->velocity.y, camera->acceleration, camera->maximum, actor->timestep);
    func_150495B0(&actor->position.z, camera->target.z, &actor->velocity.z, camera->acceleration, camera->maximum, actor->timestep);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1512DEA4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_15B200/func_1512DEA4.s")

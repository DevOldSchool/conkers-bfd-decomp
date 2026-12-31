#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/shed_pieces_and_edge_trails.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

f32 random_fraction(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 actor_shed_piece_ahead(Actor *actor) {
    ModelEffectParams particle;
    f32 width;
    f32 height;
    f32 sine;
    f32 cosine;
    f32 offsetX;
    f32 offsetZ;

    if (actor->id != 0x20) {
        return 1;
    }
    if (actor != NULL && *(s32 *)actor != 0 && actor->jointMatrices != 0) {
        width = actor->collisionRadius;
        height = actor->collisionHalfHeight;
        sine = effect_cos_byte(actor->moveAngle >> 8);
        cosine = effect_cos_byte((actor->moveAngle >> 8) + 0x40);
        offsetX = actor->xz_velocity * sine * 0.5f;
        offsetZ = actor->xz_velocity * cosine * 0.5f;
        particle.modelIndex = 1;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 1;
        particle.actor = (Actor *)actor;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.0f;
        particle.actorKey = actor->unique_id;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 size;

            angle = random_u32();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = random_fraction() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = (actor->moveAngle >> 8) - (random_u32() & 0x3F) - 0x20;
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = random_fraction() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            size = random_fraction() * 0.05f + 0.01f;
            distance = random_fraction() * 0.05f + 0.01f;
            particle.xzScale = size;
            particle.yScale = distance;
            particle.groundOffset = (size + distance) * 0.5f;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.position.x = actor->x_position + spreadX;
            particle.position.y = actor->y_position + random_fraction() * height + 4.0f;
            particle.position.z = actor->z_position + spreadZ;
            particle.velocity.x = velocityX + offsetX;
            particle.velocity.y = random_fraction() * 5.0f + 3.0f;
            particle.velocity.z = velocityZ + offsetZ;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            particle.timer = (random_u32() & 0x1F) + 0x3C;
            particle.bounce = random_fraction() * 0.2f + 0.25f;
            model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
    }
}
typedef struct Model20BurstSprite {
    u8 vertexData[0x80];
    s32 unk_80;
    u8 unk_84[4];
    s16 frame;
    s16 frameSpeed;
    s16 x;
    s16 y;
    s16 z;
    s16 halfWidth;
    s16 halfHeight;
    s16 groundY;
    s16 flags;
    u8 unk_9A[6];
    s8 texture;
    s8 unk_A1;
    s8 callback;
    u8 unk_A3[5];
} Model20BurstSprite;

void upright_sprite_init_vertices(u8 *, u8, u8, u8, u8);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 actor_death_model_20_burst(Actor *actor) {
    ModelEffectParams particle;
    s32 count;
    Model20BurstSprite packet;
    f32 width;
    f32 height;
    s32 total;
    f32 sine;
    f32 cosine;
    s32 alpha;
    s8 j;
    f32 offsetX;
    f32 offsetZ;

    if (actor->id != 0x20) {
        return 1;
    }
    if (actor != NULL && actor->interaction_state != 0) {
        width = actor->collisionRadius;
        height = actor->collisionHalfHeight;
        count = (random_u32() & 3) + 6;
        total = (random_u32() & 3) + 0xA;
        sine = effect_cos_byte(actor->moveAngle >> 8);
        cosine = effect_cos_byte((actor->moveAngle >> 8) + 0x40);
        offsetX = actor->xz_velocity * sine * 0.5f;
        offsetZ = actor->xz_velocity * cosine * 0.5f;
        if (actor->jointMatrices != 0) {
            alpha = (u8)(0xFF - ((u8)(actor->groundMaterial >> 5) << 6));
        } else {
            alpha = 0xFF;
        }
        packet.frameSpeed = 0x80;
        packet.frame = 0;
        packet.x = actor->x_position;
        packet.y = actor->groundY + 60.0f;
        packet.z = actor->z_position;
        packet.halfWidth = width;
        packet.halfHeight = height;
        packet.groundY = actor->groundY;
        packet.callback = -1;
        packet.texture = 0x2E;
        packet.flags = 0x34;
        packet.unk_80 = alpha;
        packet.unk_A1 = 0;
        upright_sprite_init_vertices((u8 *)&packet, 0xFF, 0xFF, 0xFF, 0xFF);
        upright_sprite_create(&packet, 0xFF, 0);
        particle.modelIndex = 1;
        particle.timer = 0x78;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        particle.bounce = 0.4f;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.5f;
        while (count > 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 sizeA;
            f32 sizeB;

            angle = random_u32();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = random_fraction() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = random_u32();
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = random_fraction() * 4.0f + 2.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            sizeA = random_fraction() * 0.03f + 0.03f;
            sizeB = random_fraction() * 0.03f + 0.03f;
            particle.xzScale = sizeA;
            particle.yScale = sizeB;
            particle.groundOffset = (sizeA + sizeB) * 0.5f;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.position.x = actor->x_position + spreadX;
            particle.position.y = actor->y_position + random_fraction() * height + 5.0f;
            particle.position.z = actor->z_position + spreadZ;
            particle.velocity.x = offsetX + velocityX;
            particle.velocity.y = random_fraction() * 7.0f + 13.0f;
            particle.velocity.z = offsetZ + velocityZ;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 0);
            count--;
        }
        while (total > 0) {
            f32 position[3];
            f32 velocity[3];
            f32 distance;
            f32 speed;
            s16 angle;
            f32 sine2;
            f32 cosine2;

            distance = random_fraction() * width;
            speed = random_fraction() * 7.0f + 7.0f;
            angle = random_u32() & 0xFF;
            sine2 = effect_cos_byte(angle);
            cosine2 = effect_cos_byte(angle - 0x40);
            position[0] = actor->x_position + sine2 * distance;
            position[1] = actor->y_position + random_fraction() * height + 5.0f;
            position[2] = actor->z_position - cosine2 * distance;
            velocity[0] = cosine2 * speed + offsetX;
            velocity[1] = random_fraction() * 9.0f + 15.0f;
            velocity[2] = sine2 * speed + offsetZ;
            liquid_trail_create(position, velocity, 1.6f, (random_u32() & 7) + 0x19,
                          (random_u32() & 0x7F) + 0x80,
                          random_fraction() * 0.2f * width + 13.0f, (random_u32() & 3) + 2, 0,
                          1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            total--;
        }
        particle.modelIndex = 0;
        particle.timer = (random_u32() & 0xF) + 0x10;
        particle.bounce = 0.6f;
        particle.rotation.x = actor->pitch;
        particle.rotation.y = actor->yaw;
        particle.rotation.z = actor->roll;
        particle.flags = 0x39E8;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.6f;
        particle.position.x = actor->x_position;
        particle.position.y = actor->y_position;
        particle.position.z = actor->z_position;
        particle.groundOffset = actor->xz_scale * 20.0f;
        particle.xzScale = actor->xz_scale * 2.0f;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.yScale = particle.xzScale;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x10;
        particle.fadeRate = 0xF;
        for (j = 0; j < 2; j++) {
            f32 speed;
            s16 heading;
            s16 pitch;
            f32 headingSine;
            f32 headingCosine;
            f32 pitchSine;
            f32 pitchCosine;
            f32 horizontal;

            speed = actor->y_scale * (random_fraction() * 30.0f) + 10.0f;
            heading = random_u32() & 0x7F;
            pitch = -0x20 - (random_u32() & 0x1F);
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            pitchSine = effect_cos_byte(pitch);
            pitchCosine = effect_cos_byte(pitch - 0x40);
            horizontal = speed * pitchSine;
            particle.velocity.x = horizontal * headingCosine + offsetX;
            particle.velocity.y = -speed * pitchCosine;
            particle.velocity.z = horizontal * headingSine + offsetZ;
            particle.rotationSpeed.x = 30.0f - random_fraction() * 60.0f;
            particle.rotationSpeed.y = 30.0f - random_fraction() * 60.0f;
            model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
        sound_play(0xAA, 0x6590, 0, 0, 0, actor->x_position, actor->y_position,
                      actor->z_position, 0xC8, 0x7D0);
    }
}
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 actor_death_model_20_fast_fall(Actor *actor) {
    f32 width;
    s32 count;
    s32 ok;
    s32 total;
    s32 n;
    ModelEffectParams particle;

    if (actor->id != 0x20) {
        return 1;
    }
    if (actor != NULL && *(s32 *)actor != 0) {
        width = actor->collisionRadius;
        count = (random_u32() & 3) + 6;
        particle.modelIndex = 1;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        ok = 1;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.bounce = 0.4f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.5f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            u8 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;
            f32 velocityY;
            f32 sizeA;
            f32 sizeB;

            angle = random_u32();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = random_fraction() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = random_u32();
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = random_fraction() * 4.0f + 4.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            velocityY = actor->y_velocity * 0.05f;
            sizeA = random_fraction() * 0.04f + 0.02f;
            sizeB = random_fraction() * 0.04f + 0.02f;
            particle.xzScale = sizeA;
            particle.yScale = sizeB;
            particle.groundOffset = (sizeA + sizeB) * 0.5f;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.position.x = actor->x_position + spreadX;
            particle.position.y = actor->y_position;
            particle.position.z = actor->z_position + spreadZ;
            particle.velocity.x = velocityX;
            particle.velocity.y = velocityY;
            particle.velocity.z = velocityZ;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            particle.timer = (random_u32() & 0x3F) + 0x64;
            if (model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
        {
            n = (random_u32() & 3) + 2;
            for (; n > 0; n--) {
                f32 position[3];
                f32 velocity[3];
                f32 speed;
                s16 angle;
                f32 sine;
                f32 cosine;

                speed = random_fraction() * 7.0f + 7.0f;
                angle = random_u32() & 0xFF;
                sine = effect_cos_byte(angle);
                cosine = effect_cos_byte(angle - 0x40);
                position[0] = actor->x_position;
                position[1] = actor->y_position + random_fraction() * 5.0f;
                position[2] = actor->z_position;
                velocity[0] = cosine * speed;
                velocity[1] = 0.0f;
                velocity[2] = sine * speed;
                liquid_trail_create(position, velocity, 1.6f, (random_u32() & 7) + 0x19,
                              (random_u32() & 0x7F) + 0x80,
                              random_fraction() * 0.2f * width + 5.0f, (random_u32() & 1) + 2, 0,
                              1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            }
        }
        total = (random_u32() & 1) + (random_u32() & 1);
        if (total != 0) {
            s8 j;

            particle.modelIndex = 0;
            particle.timer = (random_u32() & 0xF) + 0x10;
            particle.bounce = 0.6f;
            particle.rotation.x = actor->pitch;
            particle.rotation.y = actor->yaw;
            particle.rotation.z = actor->roll;
            particle.flags = 0x39E8;
            particle.scale.x = 1.0f;
            particle.scale.y = 1.0f;
            particle.scale.z = 1.0f;
            particle.rotationSpeed.z = 0.0f;
            particle.gravity = -1.6f;
            particle.position.x = actor->x_position;
            particle.position.y = actor->y_position;
            particle.position.z = actor->z_position;
            particle.groundOffset = actor->xz_scale * 20.0f;
            particle.xzScale = actor->xz_scale * 2.0f;
            particle.callbackSet = 0;
            particle.visibility = 0;
            particle.alpha = 0xFF;
            particle.updateCallback = 1;
            particle.updateCallback2 = 0;
            particle.yScale = particle.xzScale;
            particle.groundCallback = 0;
            particle.secondListCallback = 0;
            particle.wallCallback = 0;
            particle.expiredCallback = 0;
            particle.impactCallback = 0;
            particle.matrixCallback = 0;
            particle.lightMode = 0;
            particle.actor = 0;
            particle.actorKey = 0;
            particle.fadeTime = 0x10;
            particle.fadeRate = 0xF;
            for (j = 0; j < total; j++) {
                f32 speed;
                s16 heading;
                s16 pitch;
                f32 headingSine;
                f32 headingCosine;
                f32 pitchSine;
                f32 pitchCosine;
                f32 horizontal;

                speed = random_fraction() * 5.0f + 8.0f;
                heading = random_u32() & 0x7F;
                pitch = 0x20 - (random_u32() & 0x3F);
                headingSine = effect_cos_byte(heading);
                headingCosine = effect_cos_byte(heading - 0x40);
                pitchSine = effect_cos_byte(pitch);
                pitchCosine = effect_cos_byte(pitch - 0x40);
                horizontal = speed * pitchSine;
                particle.velocity.x = horizontal * headingCosine;
                particle.velocity.y = -speed * pitchCosine;
                particle.velocity.z = horizontal * headingSine;
                particle.rotationSpeed.x = 30.0f - random_fraction() * 60.0f;
                particle.rotationSpeed.y = 30.0f - random_fraction() * 60.0f;
                model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 0);
            }
        }
    }
}
s32 actor_shed_piece_aside(Actor *actor) {
    f32 radius;
    f32 halfHeight;
    s32 count;
    s32 ok;
    ModelEffectParams particle;

    if (actor->id != 0x20) {
        return 1;
    }
    if (actor != NULL && actor->interaction_state != 0) {
        radius = actor->collisionRadius;
        halfHeight = actor->collisionHalfHeight;
        count = random_u32() & 1;
        particle.modelIndex = 1;
        particle.timer = 0x96;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        ok = 1;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.bounce = 0.3f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.0f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            f32 yScale;
            s32 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;

            angle = random_u32();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = random_fraction() * radius;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            distance = random_fraction() * 0.03f + 0.01f;
            yScale = random_fraction() * 0.03f + 0.01f;
            if (random_u32() & 1) {
                heading = (u8)((actor->moveAngle >> 8) + (s32)(8 - (random_u32() & 0xF)));
            } else {
                heading = (u8)((actor->moveAngle >> 8) + (s32)(8 - (random_u32() & 0xF)) - 0x80);
            }
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = random_fraction() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            particle.xzScale = distance;
            particle.yScale = yScale;
            particle.groundOffset = (distance + yScale) * 0.5f;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.position.x = actor->x_position + spreadX;
            particle.position.y = actor->y_position + random_fraction() * halfHeight + 4.0f;
            particle.position.z = actor->z_position + spreadZ;
            particle.velocity.x = velocityX;
            particle.velocity.y = random_fraction() * 5.0f + 3.0f;
            particle.velocity.z = velocityZ;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            if (model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
    }
}

s32 model_effect_bounce_or_settle(ModelEffect *model, s32 priorX, s32 priorY, s32 priorZ, f32 groundHeight) {
    f32 verticalSpeed;
    f32 bounce;

    model->position.y = ((model->groundOffset * 1.1f) + groundHeight);
    if (-2.0f < (verticalSpeed = model->velocity.y)) {
        model->velocity.x = 0.0f;
        model->flags = (model->flags & ~0x6F);
        model->velocity.y = 0.0f;
        model->velocity.z = 0.0f;
    } else {
        bounce = model->bounce;
        model->velocity.x = (model->velocity.x * bounce);
        model->velocity.y = (f32) (-verticalSpeed * bounce);
        model->velocity.z = (model->velocity.z * bounce);
        model->rotationSpeed.x = (model->rotationSpeed.x * bounce);
        model->rotationSpeed.y = (model->rotationSpeed.y * bounce);
        model->rotationSpeed.z = (model->rotationSpeed.z * bounce);
    }
    return 1;
}

typedef struct ZoneExplosionFragment {
    ModelEffectParams params;
    u8 unk_7C[0x4];
} ZoneExplosionFragment;

typedef struct ZoneExplosionSmoke {
    u8 unk_0[0xA8];
    f32 damping;
} ZoneExplosionSmoke;

void *memcpy(void *, const void *, u32);
void math_spherical_to_vector(s16, s16, f32, void *);
void zone_random_point(Zone *, Vec3f *);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, void *, s32, u8, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);

void event_explode_zones_76_77(u8 eventKey, s32 group) {
    Zone *zones[2];
    const u8 zoneIds[2] = { 0x4C, 0x4D };

    zones[0] = &gZones[zoneIds[0]];
    zones[1] = &gZones[zoneIds[1]];
    {
        ZoneExplosionFragment fragment;
        s16 count;

        count = (random_u32() % 9) + 13;
        fragment.params.groundOffset = 1.0f;
        fragment.params.bounce = 1.0f;
        fragment.params.scale.x = 1.0f;
        fragment.params.scale.y = 1.0f;
        fragment.params.scale.z = 1.0f;
        fragment.params.rotationSpeed.y = 0.0f;
        fragment.params.flags = 0x12DE8;
        fragment.params.modelIndex = 1;
        fragment.params.callbackSet = 0;
        fragment.params.visibility = 0;
        fragment.params.alpha = 0xFF;
        fragment.params.updateCallback = 8;
        fragment.params.updateCallback2 = 0;
        fragment.params.groundCallback = 0;
        fragment.params.secondListCallback = 0;
        fragment.params.wallCallback = 0;
        fragment.params.expiredCallback = 0;
        fragment.params.impactCallback = 0;
        fragment.params.matrixCallback = 2;
        fragment.params.drawCallback = -1;
        fragment.params.lightMode = 2;
        fragment.params.actor = 0;
        fragment.params.actorKey = 0;
        fragment.params.fadeTime = 0xC;
        fragment.params.fadeRate = 0x15;
        fragment.params.soundHandle = 0;
        while (count > 0) {
            fragment.params.timer = (random_u32() % 26) + 40;
            fragment.params.xzScale = fragment.params.yScale = (random_fraction() * 0.24700001f) + 0.20300001f;
            fragment.params.rotation.x = random_fraction() * 360.0f;
            fragment.params.rotation.y = random_fraction() * 360.0f;
            fragment.params.rotation.z = random_fraction() * 360.0f;
            fragment.params.rotationSpeed.x = (random_fraction() * 45.466003f) + -22.733002f;
            fragment.params.rotationSpeed.z = (random_fraction() * 45.466003f) + -22.733002f;
            zone_random_point(zones[random_u32() & 1], &fragment.params.position);
            math_spherical_to_vector((random_u32() % 31) - 84, (random_u32() % 26) - 45,
                          (random_fraction() * 21.800001f) + 30.2f, &fragment.params.velocity);
            fragment.params.gravity = (random_fraction() * 1.1290001f) + -1.909f;
            model_effect_create_with_params(&fragment.params, 3, 0xFF, NULL, 0, eventKey, group);
            count--;
        }
        {
            SpriteEffectParams smoke;
            f32 damping;
            ZoneExplosionSmoke *sprite;
            Vec3f position;
            Vec3f origin;

            count = (random_u32() % 9) + 17;
            smoke.geometrySet = 0x200005;
            smoke.geometryClear = 0;
            smoke.modes = 0x5103;
            smoke.frame = 0;
            smoke.frameSpeed = 0;
            smoke.red = 0xD4;
            smoke.green = 0xAA;
            smoke.blue = 8;
            smoke.colorAlpha = 0xFF;
            smoke.red2 = 0x15;
            smoke.green2 = 4;
            smoke.blue2 = 0;
            smoke.intensity = 0xFF;
            smoke.texture = 0x6C;
            smoke.fadeTime = 0x23;
            smoke.fadeRate = 7;
            smoke.resizeRate = 1.012537f;
            smoke.offset = gVectorZero;
            smoke.flags = 7 | ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x20000 | 0x800000;
            smoke.visibility = 0;
            smoke.primMode = 8;
            smoke.envMode = 6;
            smoke.updateCallback = 0x10;
            smoke.expiredCallback = -1;
            smoke.drawCallback = -1;
            smoke.callbackSet = 0;
            smoke.viewMask = 0xFF;
            smoke.minSize = 0;
            smoke.maxSize = 0.0f;
            damping = 0.917015f;
            while (count > 0) {
                smoke.resizeTime = smoke.timer = (random_u32() % 31) + 30;
                smoke.alpha = (random_u32() % 101) + 155;
                smoke.halfWidth = smoke.halfHeight = (random_fraction() * 755.0f) + 1262.0f;
                zone_random_point(zones[random_u32() & 1], &smoke.position);
                math_spherical_to_vector((random_u32() % 41) - 89, (random_u32() % 51) - 64,
                              (random_fraction() * 45.600002f) + 18.800001f, &smoke.velocity);
                smoke.gravity = (random_fraction() * 0.559f) + -0.777f;
                sprite = sprite_effect_create_with_ground(&smoke, 1, NULL, 4, eventKey, group);
                if (sprite != NULL) {
                    memcpy(&sprite->damping, &damping, sizeof(damping));
                }
                count--;
            }
            position.x = zones[0]->x;
            position.y = zones[0]->y;
            position.z = zones[0]->z;
            explosion_shake_views(&position, 0.0f, 1000.0f, 0.001f, 5, eventKey, group);
            origin.x = zones[0]->x;
            origin.y = zones[0]->y;
            origin.z = zones[0]->z;
            explosion_rumble_create(&origin, 506.0f, 1013.0f, 0.0009871669f, 15, 20, eventKey, group);
        }
    }
}
f32 random_fraction(void);
void matrix_transform_offset(const f32 *, f32 *, s32);
void arc_run_line_callback(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);

void actor_emit_edge_trails(Actor *actor, u8 eventKey, s32 arg2) {
    f32 corners[12];
    f32 directionStarts[12];
    f32 directionEnds[12];
    s32 i;
    f32 direction1[3];
    f32 direction0[3];
    f32 *start0;
    f32 *end0;
    f32 count0;
    f32 *start1;
    f32 *end1;
    f32 count1;

    if (actor != 0) {
        if (actor->jointMatrices != 0) {
            for (i = 0; i < 4; i++) {
                matrix_transform_offset((f32 *)&gEdgeTrailCorners[i * 3], &corners[i * 3], (s32)actor->jointMatrices);
                matrix_transform_offset((f32 *)&gEdgeTrailDirectionStarts[i * 3], &directionStarts[i * 3],
                                        (s32)actor->jointMatrices);
                matrix_transform_offset((f32 *)&gEdgeTrailDirectionEnds[i * 3], &directionEnds[i * 3],
                                        (s32)actor->jointMatrices);
            }
            direction0[0] = directionEnds[6] - directionStarts[6];
            direction0[1] = directionEnds[7] - directionStarts[7];
            direction0[2] = directionEnds[8] - directionStarts[8];
            start0 = &corners[6];
            end0 = &corners[9];
            count0 = (random_fraction() * 6.0f) + 14.0f;
            arc_run_line_callback(start0[0], start0[1], start0[2], end0[0], end0[1], end0[2],
                           count0, 0xD, 0, 0.0f, (s32)direction0, eventKey);
            direction1[0] = directionEnds[9] - directionStarts[9];
            direction1[1] = directionEnds[10] - directionStarts[10];
            direction1[2] = directionEnds[11] - directionStarts[11];
            start1 = &corners[9];
            end1 = &corners[0];
            count1 = (random_fraction() * 6.0f) + 14.0f;
            arc_run_line_callback(start1[0], start1[1], start1[2], end1[0], end1[1], end1[2],
                           count1, 0xD, 0, 0.0f, (s32)direction1, eventKey);
        }
    }
}
f32 random_fraction(void);

s32 arc_point_edge_trail(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                   f32 originX, f32 originY, f32 originZ, s32 angle, s32 baseAngle,
                   f32 radius, s32 userParam, f32 userValue, f32 *directionData, u8 eventKey) {
    f32 *direction;
    TrailEffectParams params;
    TrailMotionParams motion;
    f32 scale;
    TrailRenderParams render;

    render.geometrySet = 1;
    render.geometryClear = 0x160600;
    render.renderFlags = 0;
    render.renderMode = 3;
    render.combineMode = 0x10;
    render.renderFlags2 = 0x80;
    render.renderFlags3 = 0x20;
    render.primMode = 0;
    render.envMode = 9;
    params.callbackSet = 1;
    params.flags = 1;
    params.position.x = x;
    params.position.y = y;
    motion.unk_14 = y;
    motion.texture = 9;
    motion.intensity = 0xFF;
    motion.flags = 8;
    params.position.z = z;
    direction = directionData;
    scale = ((random_fraction() * 127.0f) + 85.0f) * 0.001f;
    motion.velocity.x = direction[0] * scale;
    motion.velocity.y = direction[1] * scale;
    motion.velocity.z = direction[2] * scale;
    motion.alpha = (random_u32() % 86U) + 0xB4;
    params.capacity = (random_u32() & 3) + 3;
    params.timer = (random_u32() % 31U) + 0x27;
    motion.width = ((random_fraction() * 602.0f) + 407.0f) * 0.01f;
    motion.gravity = ((random_fraction() * 356.0f) + 1017.0f) * 0.001f;
    trail_effect_create_with_motion(&params, &motion, 0, 1, 0xB, 0, 0, 0, 0, 0, 0, &render, 0, eventKey, 1);
    return 1;
}
s32 edge_trail_fade(TrailEffect *trail) {
    s32 alphaLimit;
    TrailMotion *motion;

    motion = trail->data;
    alphaLimit = trail->timer * 8;
    if (alphaLimit < motion->alpha) {
        motion->alpha = alphaLimit;
    }
    return 1;
}

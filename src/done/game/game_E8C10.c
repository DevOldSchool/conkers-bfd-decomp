#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_E8C10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct GameE8C10Particle {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    u8 callbackSet;
    u8 pad59[0x3];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 field64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 field67;
    u8 matrixCallback;
    u8 pad69[0x1];
    u8 field6A;
    u8 pad6B[0x1];
    s32 actor;
    u8 actorKey;
    u8 pad71[0x1];
    s16 fadeTime;
    s16 fadeRate;
    u8 pad76[0x6];
} GameE8C10Particle;

f32 func_150ADA68(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

s32 func_150BB760(struct127 *actor) {
    GameE8C10Particle particle;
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
        particle.field56 = 1;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 1;
        particle.actor = (s32)actor;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        particle.rotationSpeedZ = 0.0f;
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

            angle = func_150ADA20();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = (actor->moveAngle >> 8) - (func_150ADA20() & 0x3F) - 0x20;
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = func_150ADA68() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            size = func_150ADA68() * 0.05f + 0.01f;
            distance = func_150ADA68() * 0.05f + 0.01f;
            particle.field8 = size;
            particle.fieldC = distance;
            particle.field0 = (size + distance) * 0.5f;
            particle.rotationX = func_150ADA68() * 360.0f;
            particle.rotationY = func_150ADA68() * 360.0f;
            particle.rotationZ = func_150ADA68() * 360.0f;
            particle.positionX = actor->x_position + spreadX;
            particle.positionY = actor->y_position + func_150ADA68() * height + 4.0f;
            particle.positionZ = actor->z_position + spreadZ;
            particle.velocityX = velocityX + offsetX;
            particle.velocityY = func_150ADA68() * 5.0f + 3.0f;
            particle.velocityZ = velocityZ + offsetZ;
            particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
            particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
            particle.timer = (func_150ADA20() & 0x1F) + 0x3C;
            particle.field4 = func_150ADA68() * 0.2f + 0.25f;
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
    }
}
typedef struct GameE8C10EffectPacket {
    u8 pad0[0x80];
    s32 field80;
    u8 pad84[4];
    s16 field88;
    s16 field8A;
    s16 field8C;
    s16 field8E;
    s16 field90;
    s16 field92;
    s16 field94;
    s16 groundY;
    s16 field98;
    u8 pad9A[6];
    s8 fieldA0;
    s8 fieldA1;
    s8 fieldA2;
    u8 padA3[5];
} GameE8C10EffectPacket;

void func_1516865C(u8 *, u8, u8, u8, u8);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 func_150BBB5C(struct127 *arg0) {
    GameE8C10Particle particle;
    s32 count;
    GameE8C10EffectPacket packet;
    f32 width;
    f32 height;
    s32 total;
    f32 sine;
    f32 cosine;
    s32 alpha;
    s8 j;
    f32 offsetX;
    f32 offsetZ;

    if (arg0->id != 0x20) {
        return 1;
    }
    if (arg0 != NULL && arg0->interaction_state != 0) {
        width = arg0->collisionRadius;
        height = arg0->collisionHalfHeight;
        count = (func_150ADA20() & 3) + 6;
        total = (func_150ADA20() & 3) + 0xA;
        sine = effect_cos_byte(arg0->moveAngle >> 8);
        cosine = effect_cos_byte((arg0->moveAngle >> 8) + 0x40);
        offsetX = arg0->xz_velocity * sine * 0.5f;
        offsetZ = arg0->xz_velocity * cosine * 0.5f;
        if (arg0->jointMatrices != 0) {
            alpha = (u8)(0xFF - ((u8)(arg0->groundMaterial >> 5) << 6));
        } else {
            alpha = 0xFF;
        }
        packet.field8A = 0x80;
        packet.field88 = 0;
        packet.field8C = arg0->x_position;
        packet.field8E = arg0->groundY + 60.0f;
        packet.field90 = arg0->z_position;
        packet.field92 = width;
        packet.field94 = height;
        packet.groundY = arg0->groundY;
        packet.fieldA2 = -1;
        packet.fieldA0 = 0x2E;
        packet.field98 = 0x34;
        packet.field80 = alpha;
        packet.fieldA1 = 0;
        func_1516865C((u8 *)&packet, 0xFF, 0xFF, 0xFF, 0xFF);
        func_15168800(&packet, 0xFF, 0);
        particle.field56 = 1;
        particle.timer = 0x78;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        particle.field4 = 0.4f;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        particle.rotationSpeedZ = 0.0f;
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

            angle = func_150ADA20();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = func_150ADA20();
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = func_150ADA68() * 4.0f + 2.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            sizeA = func_150ADA68() * 0.03f + 0.03f;
            sizeB = func_150ADA68() * 0.03f + 0.03f;
            particle.field8 = sizeA;
            particle.fieldC = sizeB;
            particle.field0 = (sizeA + sizeB) * 0.5f;
            particle.rotationX = func_150ADA68() * 360.0f;
            particle.rotationY = func_150ADA68() * 360.0f;
            particle.rotationZ = func_150ADA68() * 360.0f;
            particle.positionX = arg0->x_position + spreadX;
            particle.positionY = arg0->y_position + func_150ADA68() * height + 5.0f;
            particle.positionZ = arg0->z_position + spreadZ;
            particle.velocityX = offsetX + velocityX;
            particle.velocityY = func_150ADA68() * 7.0f + 13.0f;
            particle.velocityZ = offsetZ + velocityZ;
            particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
            particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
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

            distance = func_150ADA68() * width;
            speed = func_150ADA68() * 7.0f + 7.0f;
            angle = func_150ADA20() & 0xFF;
            sine2 = effect_cos_byte(angle);
            cosine2 = effect_cos_byte(angle - 0x40);
            position[0] = arg0->x_position + sine2 * distance;
            position[1] = arg0->y_position + func_150ADA68() * height + 5.0f;
            position[2] = arg0->z_position - cosine2 * distance;
            velocity[0] = cosine2 * speed + offsetX;
            velocity[1] = func_150ADA68() * 9.0f + 15.0f;
            velocity[2] = sine2 * speed + offsetZ;
            func_151DA6F8(position, velocity, 1.6f, (func_150ADA20() & 7) + 0x19,
                          (func_150ADA20() & 0x7F) + 0x80,
                          func_150ADA68() * 0.2f * width + 13.0f, (func_150ADA20() & 3) + 2, 0,
                          1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            total--;
        }
        particle.field56 = 0;
        particle.timer = (func_150ADA20() & 0xF) + 0x10;
        particle.field4 = 0.6f;
        particle.rotationX = arg0->pitch;
        particle.rotationY = arg0->yaw;
        particle.rotationZ = arg0->roll;
        particle.flags = 0x39E8;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        particle.rotationSpeedZ = 0.0f;
        particle.gravity = -1.6f;
        particle.positionX = arg0->x_position;
        particle.positionY = arg0->y_position;
        particle.positionZ = arg0->z_position;
        particle.field0 = arg0->xz_scale * 20.0f;
        particle.field8 = arg0->xz_scale * 2.0f;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.fieldC = particle.field8;
        particle.groundCallback = 0;
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 0;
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

            speed = arg0->y_scale * (func_150ADA68() * 30.0f) + 10.0f;
            heading = func_150ADA20() & 0x7F;
            pitch = -0x20 - (func_150ADA20() & 0x1F);
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            pitchSine = effect_cos_byte(pitch);
            pitchCosine = effect_cos_byte(pitch - 0x40);
            horizontal = speed * pitchSine;
            particle.velocityX = horizontal * headingCosine + offsetX;
            particle.velocityY = -speed * pitchCosine;
            particle.velocityZ = horizontal * headingSine + offsetZ;
            particle.rotationSpeedX = 30.0f - func_150ADA68() * 60.0f;
            particle.rotationSpeedY = 30.0f - func_150ADA68() * 60.0f;
            func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
        }
        sound_play(0xAA, 0x6590, 0, 0, 0, arg0->x_position, arg0->y_position,
                      arg0->z_position, 0xC8, 0x7D0);
    }
}
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

s32 func_150BC488(struct127 *arg0) {
    f32 width;
    s32 count;
    s32 ok;
    s32 total;
    s32 n;
    GameE8C10Particle particle;

    if (arg0->id != 0x20) {
        return 1;
    }
    if (arg0 != NULL && *(s32 *)arg0 != 0) {
        width = arg0->collisionRadius;
        count = (func_150ADA20() & 3) + 6;
        particle.field56 = 1;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        ok = 1;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        particle.field4 = 0.4f;
        particle.rotationSpeedZ = 0.0f;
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

            angle = func_150ADA20();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            heading = func_150ADA20();
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = func_150ADA68() * 4.0f + 4.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            velocityY = arg0->y_velocity * 0.05f;
            sizeA = func_150ADA68() * 0.04f + 0.02f;
            sizeB = func_150ADA68() * 0.04f + 0.02f;
            particle.field8 = sizeA;
            particle.fieldC = sizeB;
            particle.field0 = (sizeA + sizeB) * 0.5f;
            particle.rotationX = func_150ADA68() * 360.0f;
            particle.rotationY = func_150ADA68() * 360.0f;
            particle.rotationZ = func_150ADA68() * 360.0f;
            particle.positionX = arg0->x_position + spreadX;
            particle.positionY = arg0->y_position;
            particle.positionZ = arg0->z_position + spreadZ;
            particle.velocityX = velocityX;
            particle.velocityY = velocityY;
            particle.velocityZ = velocityZ;
            particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
            particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
            particle.timer = (func_150ADA20() & 0x3F) + 0x64;
            if (func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
        {
            n = (func_150ADA20() & 3) + 2;
            for (; n > 0; n--) {
                f32 position[3];
                f32 velocity[3];
                f32 speed;
                s16 angle;
                f32 sine;
                f32 cosine;

                speed = func_150ADA68() * 7.0f + 7.0f;
                angle = func_150ADA20() & 0xFF;
                sine = effect_cos_byte(angle);
                cosine = effect_cos_byte(angle - 0x40);
                position[0] = arg0->x_position;
                position[1] = arg0->y_position + func_150ADA68() * 5.0f;
                position[2] = arg0->z_position;
                velocity[0] = cosine * speed;
                velocity[1] = 0.0f;
                velocity[2] = sine * speed;
                func_151DA6F8(position, velocity, 1.6f, (func_150ADA20() & 7) + 0x19,
                              (func_150ADA20() & 0x7F) + 0x80,
                              func_150ADA68() * 0.2f * width + 5.0f, (func_150ADA20() & 1) + 2, 0,
                              1.0f, 1.0f, 1, 1, 0, 0x10, 0xF, 0, 0xFF, 0);
            }
        }
        total = (func_150ADA20() & 1) + (func_150ADA20() & 1);
        if (total != 0) {
            s8 j;

            particle.field56 = 0;
            particle.timer = (func_150ADA20() & 0xF) + 0x10;
            particle.field4 = 0.6f;
            particle.rotationX = arg0->pitch;
            particle.rotationY = arg0->yaw;
            particle.rotationZ = arg0->roll;
            particle.flags = 0x39E8;
            particle.scaleX = 1.0f;
            particle.scaleY = 1.0f;
            particle.scaleZ = 1.0f;
            particle.rotationSpeedZ = 0.0f;
            particle.gravity = -1.6f;
            particle.positionX = arg0->x_position;
            particle.positionY = arg0->y_position;
            particle.positionZ = arg0->z_position;
            particle.field0 = arg0->xz_scale * 20.0f;
            particle.field8 = arg0->xz_scale * 2.0f;
            particle.callbackSet = 0;
            particle.visibility = 0;
            particle.alpha = 0xFF;
            particle.updateCallback = 1;
            particle.updateCallback2 = 0;
            particle.fieldC = particle.field8;
            particle.groundCallback = 0;
            particle.field64 = 0;
            particle.wallCallback = 0;
            particle.expiredCallback = 0;
            particle.field67 = 0;
            particle.matrixCallback = 0;
            particle.field6A = 0;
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

                speed = func_150ADA68() * 5.0f + 8.0f;
                heading = func_150ADA20() & 0x7F;
                pitch = 0x20 - (func_150ADA20() & 0x3F);
                headingSine = effect_cos_byte(heading);
                headingCosine = effect_cos_byte(heading - 0x40);
                pitchSine = effect_cos_byte(pitch);
                pitchCosine = effect_cos_byte(pitch - 0x40);
                horizontal = speed * pitchSine;
                particle.velocityX = horizontal * headingCosine;
                particle.velocityY = -speed * pitchCosine;
                particle.velocityZ = horizontal * headingSine;
                particle.rotationSpeedX = 30.0f - func_150ADA68() * 60.0f;
                particle.rotationSpeedY = 30.0f - func_150ADA68() * 60.0f;
                func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0);
            }
        }
    }
}
s32 func_150BCBBC(struct127 *arg0) {
    f32 width;
    f32 height;
    s32 count;
    s32 ok;
    GameE8C10Particle particle;

    if (arg0->id != 0x20) {
        return 1;
    }
    if (arg0 != NULL && arg0->interaction_state != 0) {
        width = arg0->collisionRadius;
        height = arg0->collisionHalfHeight;
        count = func_150ADA20() & 1;
        particle.field56 = 1;
        particle.timer = 0x96;
        particle.flags = 0x29E9;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.updateCallback2 = 0;
        particle.groundCallback = 2;
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 0x20;
        particle.fadeRate = 7;
        ok = 1;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        particle.field4 = 0.3f;
        particle.rotationSpeedZ = 0.0f;
        particle.gravity = -1.0f;
        while (count != 0 && ok != 0) {
            u8 angle;
            f32 spreadSine;
            f32 spreadCosine;
            f32 distance;
            f32 spreadX;
            f32 spreadZ;
            f32 sizeA;
            s32 heading;
            f32 headingSine;
            f32 headingCosine;
            f32 speed;
            f32 velocityX;
            f32 velocityZ;

            angle = func_150ADA20();
            spreadSine = effect_cos_byte(angle);
            spreadCosine = effect_cos_byte(angle - 0x40);
            distance = func_150ADA68() * width;
            spreadX = spreadSine * distance;
            spreadZ = -spreadCosine * distance;
            distance = func_150ADA68() * 0.03f + 0.01f;
            sizeA = func_150ADA68() * 0.03f + 0.01f;
            if (func_150ADA20() & 1) {
                heading = (u8)((arg0->moveAngle >> 8) + (s32)(8 - (func_150ADA20() & 0xF)));
            } else {
                heading = (u8)((arg0->moveAngle >> 8) + (s32)(8 - (func_150ADA20() & 0xF)) - 0x80);
            }
            headingSine = effect_cos_byte(heading);
            headingCosine = effect_cos_byte(heading - 0x40);
            speed = func_150ADA68() * 5.0f + 3.0f;
            velocityX = headingCosine * speed;
            velocityZ = headingSine * speed;
            particle.field8 = distance;
            particle.fieldC = sizeA;
            particle.field0 = (distance + sizeA) * 0.5f;
            particle.rotationX = func_150ADA68() * 360.0f;
            particle.rotationY = func_150ADA68() * 360.0f;
            particle.rotationZ = func_150ADA68() * 360.0f;
            particle.positionX = arg0->x_position + spreadX;
            particle.positionY = arg0->y_position + func_150ADA68() * height + 4.0f;
            particle.positionZ = arg0->z_position + spreadZ;
            particle.velocityX = velocityX;
            particle.velocityY = func_150ADA68() * 5.0f + 3.0f;
            particle.velocityZ = velocityZ;
            particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
            particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
            if (func_15132A4C(&particle, 3, 0xFF, 0, 0xFF, 0) == NULL) {
                ok = 0;
            }
            count--;
        }
    }
}

s32 func_150BCFB8(ModelEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 temp_fv0;
    f32 temp_fv1;

    arg0->position.y = ((arg0->unk_10 * 1.1f) + arg4);
    if (-2.0f < (temp_fv0 = arg0->velocity.y)) {
        arg0->velocity.x = 0.0f;
        arg0->flags = (arg0->flags & ~0x6F);
        arg0->velocity.y = 0.0f;
        arg0->velocity.z = 0.0f;
    } else {
        temp_fv1 = arg0->unk_14;
        arg0->velocity.x = (arg0->velocity.x * temp_fv1);
        arg0->velocity.y = (f32) (-temp_fv0 * temp_fv1);
        arg0->velocity.z = (arg0->velocity.z * temp_fv1);
        arg0->rotationSpeed.x = (arg0->rotationSpeed.x * temp_fv1);
        arg0->rotationSpeed.y = (arg0->rotationSpeed.y * temp_fv1);
        arg0->rotationSpeed.z = (arg0->rotationSpeed.z * temp_fv1);
    }
    return 1;
}

typedef struct GameE8C10Spawn {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    Vec3f angles;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    u8 callbackSet;
    u8 pad59[0x3];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 field64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 field67;
    u8 matrixCallback;
    s8 drawCallback;
    u8 field6A;
    u8 pad6B;
    s32 actor;
    u8 actorKey;
    u8 pad71;
    s16 fadeTime;
    s16 fadeRate;
    u8 pad76[0x2];
    s32 soundHandle;
    u8 pad7C[0x4];
} GameE8C10Spawn;

typedef struct GameE8C10Smoke {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha;
    u8 intensity;
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    u8 field60;
    u8 field61;
    u8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    u8 callbackSet;
    u8 viewMask;
    u8 pad67;
    s16 minSize;
    u8 pad6A[0x2];
    f32 maxSize;
} GameE8C10Smoke;

typedef struct GameE8C10SmokeObject {
    u8 padding[0xA8];
    f32 scale;
} GameE8C10SmokeObject;

void *memcpy(void *, const void *, u32);
void math_spherical_to_vector(s16, s16, f32, void *);
void func_1514470C(struct178 *, Vec3f *);
void *func_1513264C(void *, s32, s32, void *, s32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);

void func_150BD070(u8 owner, s32 list) {
    struct178 *zones[2];
    const u8 ids[2] = { 0x4C, 0x4D };

    zones[0] = &gZones[ids[0]];
    zones[1] = &gZones[ids[1]];
    {
        GameE8C10Spawn spark;
        s16 count;

        count = (func_150ADA20() % 9) + 13;
        spark.field00 = 1.0f;
        spark.field04 = 1.0f;
        spark.scale.x = 1.0f;
        spark.scale.y = 1.0f;
        spark.scale.z = 1.0f;
        spark.rotationSpeed.y = 0.0f;
        spark.flags = 0x12DE8;
        spark.field56 = 1;
        spark.callbackSet = 0;
        spark.visibility = 0;
        spark.alpha = 0xFF;
        spark.updateCallback = 8;
        spark.updateCallback2 = 0;
        spark.groundCallback = 0;
        spark.field64 = 0;
        spark.wallCallback = 0;
        spark.expiredCallback = 0;
        spark.field67 = 0;
        spark.matrixCallback = 2;
        spark.drawCallback = -1;
        spark.field6A = 2;
        spark.actor = 0;
        spark.actorKey = 0;
        spark.fadeTime = 0xC;
        spark.fadeRate = 0x15;
        spark.soundHandle = 0;
        while (count > 0) {
            spark.timer = (func_150ADA20() % 26) + 40;
            spark.field08 = spark.field0C = (func_150ADA68() * 0.24700001f) + 0.20300001f;
            spark.angles.x = func_150ADA68() * 360.0f;
            spark.angles.y = func_150ADA68() * 360.0f;
            spark.angles.z = func_150ADA68() * 360.0f;
            spark.rotationSpeed.x = (func_150ADA68() * 45.466003f) + -22.733002f;
            spark.rotationSpeed.z = (func_150ADA68() * 45.466003f) + -22.733002f;
            func_1514470C(zones[func_150ADA20() & 1], &spark.position);
            math_spherical_to_vector((func_150ADA20() % 31) - 84, (func_150ADA20() % 26) - 45,
                          (func_150ADA68() * 21.800001f) + 30.2f, &spark.velocity);
            spark.gravity = (func_150ADA68() * 1.1290001f) + -1.909f;
            func_1513264C(&spark, 3, 0xFF, NULL, 0, owner, list);
            count--;
        }
        {
            GameE8C10Smoke smoke;
            f32 scale;
            GameE8C10SmokeObject *object;
            Vec3f position;
            Vec3f origin;

            count = (func_150ADA20() % 9) + 17;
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
            smoke.field24 = 1.012537f;
            smoke.offset = gVectorZero;
            smoke.flags = 7 | ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x20000 | 0x800000;
            smoke.visibility = 0;
            smoke.field60 = 8;
            smoke.field61 = 6;
            smoke.updateCallback = 0x10;
            smoke.expiredCallback = -1;
            smoke.drawCallback = -1;
            smoke.callbackSet = 0;
            smoke.viewMask = 0xFF;
            smoke.minSize = 0;
            smoke.maxSize = 0.0f;
            scale = 0.917015f;
            while (count > 0) {
                smoke.field22 = smoke.timer = (func_150ADA20() % 31) + 30;
                smoke.alpha = (func_150ADA20() % 101) + 155;
                smoke.halfWidth = smoke.halfHeight = (func_150ADA68() * 755.0f) + 1262.0f;
                func_1514470C(zones[func_150ADA20() & 1], &smoke.position);
                math_spherical_to_vector((func_150ADA20() % 41) - 89, (func_150ADA20() % 51) - 64,
                              (func_150ADA68() * 45.600002f) + 18.800001f, &smoke.velocity);
                smoke.gravity = (func_150ADA68() * 0.559f) + -0.777f;
                object = func_15130280(&smoke, 1, NULL, 4, owner, list);
                if (object != NULL) {
                    memcpy(&object->scale, &scale, sizeof(scale));
                }
                count--;
            }
            position.x = zones[0]->x;
            position.y = zones[0]->y;
            position.z = zones[0]->z;
            func_151D5334(&position, 0.0f, 1000.0f, 0.001f, 5, owner, list);
            origin.x = zones[0]->x;
            origin.y = zones[0]->y;
            origin.z = zones[0]->z;
            func_151D5404(&origin, 506.0f, 1013.0f, 0.0009871669f, 15, 20, owner, list);
        }
    }
}
f32 func_150ADA68(void);
void func_15143134(const f32 *, f32 *, s32);
void func_1514C470(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);

void func_150BD740(struct127 *arg0, u8 arg1, s32 arg2) {
    f32 pointsA[12];
    f32 pointsB[12];
    f32 pointsC[12];
    s32 i;
    f32 direction1[3];
    f32 direction0[3];
    f32 *start0;
    f32 *end0;
    f32 width0;
    f32 *start1;
    f32 *end1;
    f32 width1;

    if (arg0 != 0) {
        if (arg0->jointMatrices != 0) {
            for (i = 0; i < 4; i++) {
                func_15143134((f32 *)&D_8009FF40[i * 3], &pointsA[i * 3], (s32)arg0->jointMatrices);
                func_15143134((f32 *)&D_8009FF70[i * 3], &pointsB[i * 3], (s32)arg0->jointMatrices);
                func_15143134((f32 *)&D_8009FFA0[i * 3], &pointsC[i * 3], (s32)arg0->jointMatrices);
            }
            direction0[0] = pointsC[6] - pointsB[6];
            direction0[1] = pointsC[7] - pointsB[7];
            direction0[2] = pointsC[8] - pointsB[8];
            start0 = &pointsA[6];
            end0 = &pointsA[9];
            width0 = (func_150ADA68() * 6.0f) + 14.0f;
            func_1514C470(start0[0], start0[1], start0[2], end0[0], end0[1], end0[2],
                           width0, 0xD, 0, 0.0f, (s32)direction0, arg1);
            direction1[0] = pointsC[9] - pointsB[9];
            direction1[1] = pointsC[10] - pointsB[10];
            direction1[2] = pointsC[11] - pointsB[11];
            start1 = &pointsA[9];
            end1 = &pointsA[0];
            width1 = (func_150ADA68() * 6.0f) + 14.0f;
            func_1514C470(start1[0], start1[1], start1[2], end1[0], end1[1], end1[2],
                           width1, 0xD, 0, 0.0f, (s32)direction1, arg1);
        }
    }
}
f32 func_150ADA68(void);

typedef struct GameE8C10Emission {
    s32 zero, enabled, flags, kind, field10, field14, field18;
    u8 byte1C, byte1D;
    u8 pad1E[6];
    f32 angle, dx, dy, dz, speed, height;
    u8 mode, category, alpha, random;
    u8 pad40[4];
    f32 x, y, z;
    s16 count, one;
    s32 active;
    u8 pad58;
    u8 variant;
} GameE8C10Emission;

s32 func_150BD954(s32 arg0, s32 arg1, f32 arg2, f32 y, f32 arg4,
                   f32 arg5, f32 arg6, f32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, s32 arg11, f32 arg12, f32 *arg13, u8 arg14) {
    f32 *direction;
    f32 scale;
    GameE8C10Emission emission;

    emission.enabled = 1;
    emission.flags = 0x160600;
    emission.zero = 0;
    emission.kind = 3;
    emission.field10 = 0x10;
    emission.field14 = 0x80;
    emission.field18 = 0x20;
    emission.byte1C = 0;
    emission.byte1D = 9;
    emission.active = 1;
    emission.one = 1;
    emission.x = arg2;
    emission.y = y;
    emission.height = y;
    emission.category = 9;
    emission.alpha = 0xFF;
    emission.mode = 8;
    emission.z = arg4;
    direction = arg13;
    scale = ((func_150ADA68() * 127.0f) + 85.0f) * 0.001f;
    emission.dx = direction[0] * scale;
    emission.dy = direction[1] * scale;
    emission.dz = direction[2] * scale;
    emission.random = (func_150ADA20() % 86U) + 0xB4;
    emission.variant = (func_150ADA20() & 3) + 3;
    emission.count = (func_150ADA20() % 31U) + 0x27;
    emission.angle = ((func_150ADA68() * 602.0f) + 407.0f) * 0.01f;
    emission.speed = ((func_150ADA68() * 356.0f) + 1017.0f) * 0.001f;
    func_15147DA0(&emission.x, &emission.angle, 0, 1, 0xB, 0, 0, 0, 0, 0, 0, &emission.zero, 0, arg14, 1);
    return 1;
}
s32 func_150BDB3C(TrailEffect *arg0) {
    s32 temp_t6;
    TrailMotion *motion;

    motion = arg0->data;
    temp_t6 = arg0->timer * 8;
    if (temp_t6 < motion->alpha) {
        motion->alpha = temp_t6;
    }
    return 1;
}

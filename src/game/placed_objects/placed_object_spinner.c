#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_spinner.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

f32 cosf(f32);

void placed_object_bob_and_sway(PlacedObject *object) {
    f32 heightScale;
    s32 heightRate;
    s32 swayRate;
    f32 swayScale;
    s16 previousHeight;
    f32 previousSway;
    f32 result;

    heightRate = (object->settings.w >> 16) & 0xFF;
    heightScale = (f32)(object->settings.w & 0xFF);
    swayRate = (object->settings.w >> 24) & 0xFF;
    swayScale = (f32)(u32)((object->settings.w >> 8) & 0xFF) * 1.40625f;
    previousHeight = object->y;
    previousSway = object->angleX;
    object->yOffset = cosf((f32)object->unk_7C.w * 0.0000958738f) * heightScale;
    result = cosf((f32)object->unk_80.w * 0.0000958738f) * swayScale;
    object->angleX = result;
    object->unk_7C.w += heightRate * gFrameTicks;
    object->unk_80.w += swayRate * gFrameTicks;
    object->velocityY = object->y - previousHeight;
    object->spinX = result - previousSway;
}
void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 placed_object_actor_spin_push(s32, s32, s32, Actor *);
void sound_stop(u16);
void placed_object_spin_y(void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct Game143870Spinner {
    u8 unk_00[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x26];
    union {
        s32 packed;
        s16 speed;
    } unk_3C;
    u8 unk_40[0xF];
    u8 flags;
    u8 unk_50[0x14];
    f32 velocity;
    u8 unk_68[0xC];
    u16 sound;
    u8 unk_76[0x6];
    s32 unk_7C;
    s32 timer;
} Game143870Spinner;
void placed_object_update_spinner(Game143870Spinner *spinner, s32 flags, s32 soundId, f32 volumeScale) {
    s32 push;
    s32 value;
    s32 timer;
    s32 adjustment;

    if (!(spinner->flags & 4)) {
        push = 0;
    } else {
        push = placed_object_actor_spin_push(spinner->x, spinner->z, (s32)&spinner->unk_7C, gActors) >> 3;
    }
    if ((flags & 1) && push < 0) {
        push = 0;
    }
    value = spinner->unk_3C.speed;
    // RULE-EXCEPTION: in-place update, speed loads into $v0 and addu $v0,$v0,$a0 at 0x1511657C sums in place; value = speed + push scores 350
    value += push;
    if (push != 0) {
        spinner->timer = 0;
    }
    timer = spinner->timer;
    // RULE-EXCEPTION: early computation, mul.d/trunc.w.d at 0x15116598 run before bgtz $v1 at 0x151165A4 on both paths; computing it inside the block scores 665
    adjustment = value * -0.0032;
    if (timer <= 0) {
        value += adjustment;
        if (value > 0) {
            value--;
            if (value <= 0) {
                if (push == 0) {
                    if (timer == 0) {
                        spinner->timer = 20;
                    } else {
                        spinner->timer = 0;
                        value = 0;
                    }
                } else {
                    value = 0;
                }
            }
        } else if (value < 0) {
            value++;
            if (value >= 0) {
                if (push == 0) {
                    if (timer == 0) {
                        spinner->timer = 20;
                    } else {
                        spinner->timer = 0;
                        value = 0;
                    }
                } else {
                    value = 0;
                }
            }
        }
    // RULE-EXCEPTION: redundant test, the reference re-tests timer with blezl $v1 at 0x15116630; a plain else scores 475
    } else if (timer > 0) {
        if (value > 0) {
            value++;
            spinner->timer = timer - gFrameTicks;
            if (spinner->timer <= 0) {
                spinner->timer = -1;
            }
        } else {
            value--;
            spinner->timer = timer - gFrameTicks;
            if (spinner->timer <= 0) {
                spinner->timer = -1;
            }
        }
    }
    // RULE-EXCEPTION: in-place update, sll $t1,$v0,16 at 0x15116684 is allocated before the lw $t2 of the packed word; | (value << 16) scores 50
    value <<= 16;
    spinner->unk_3C.packed = (spinner->unk_3C.packed & 0xFFFF) | value;
    placed_object_spin_y(spinner);
    if (soundId != 0) {
        f32 velocity;
        f32 amount;
        u32 pitch;
        u16 sound;

        velocity = spinner->velocity;
        amount = fabsf(velocity) * 0.1f;
        if (amount > 1.0f) {
            amount = 1.0f;
        }
        pitch = 12767.0f * amount + 20000.0f;
        sound = spinner->sound;
        // RULE-EXCEPTION: reuse, sub.s $fa0 at 0x15116794 writes the volume over amount's register; a separate volume local scores 9628
        amount = amount * volumeScale - 500.0f;
        if (sound == 0) {
            if (velocity > 0.01f) {
                spinner->sound = sound_play(soundId, pitch, (s16)amount, 0, -1, spinner->x, spinner->y, spinner->z,
                                            1000, 6000);
            }
        } else if (velocity > 0.01f) {
            sound_update_position(sound, (u16)pitch, amount, 0, -1, spinner->x, spinner->y, spinner->z, 200, 2000);
        } else {
            sound_stop(sound);
            spinner->sound = 0;
        }
    }
}

s32 placed_object_actor_spin_push(s32 centerX, s32 centerZ, s32 arg2, Actor *actor) {
    s32 x;
    s32 z;
    s32 bearing;
    s32 angle;
    s32 tmp1;
    f32 result;
    f32 displacement[3];
    f32 cosine;

    x = (s32)actor->x_position;
    z = (s32)actor->z_position;
    tmp1 = z;
    displacement[0] = (f32)(x - centerX);
    displacement[2] = tmp1 - centerZ;
    bearing = vector_get_yaw_byte(displacement);
    angle = actor->moveAngle;
    angle = 0x40 - (angle >> 8);
    angle -= bearing;
    cosine = math_sin_byte(angle);
    result = actor->xz_velocity * cosine;
    return (s32)result;
}
void placed_object_update_71_noop(PlacedObject *object) {

}

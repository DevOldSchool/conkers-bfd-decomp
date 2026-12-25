#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1E6B40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

typedef struct Game1E6B40Packet {
    TextureSource *resource;
    u32 packed;
    s32 mode;
    s16 frame, step;
    s16 x, y, z, velocityX, velocityZ, decay;
    u8 pad1C[3], callback;
    s16 fall, acceleration, scaleX, scaleZ, lifetime;
    u8 fade, phase, red, green, blue;
    u8 alpha;
    u8 pad30[4];
    s16 flags;
    u8 pad36[2];
} Game1E6B40Packet;
f32 func_15047D60(f32);
f32 func_15047C00(f32);

void func_151B9690(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, f32 arg6, s16 arg7,
                   s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12, s16 arg13, s16 arg14, u8 arg15,
                   s32 group) {
    Game1E6B40Packet packet;
    s32 initialHeight;
    f32 deltaX;
    f32 deltaZ;
    f32 radius;
    s32 lifetime;
    f32 sine;
    f32 cosine;
    f32 angle;
    f32 speed;
    f32 magnitude;
    u8 red;
    u8 green;
    u8 blue;

    initialHeight = arg3;
    arg6 += 180.0f;
    arg6 += (s32)(func_150ADA20() % arg7 - (arg7 >> 1));
    angle = arg6 * 0.017453292f;
    sine = func_15047D60(angle);
    cosine = func_15047C00(angle);
    speed = arg10;
    if (arg11 == 0) {
        arg11 = 1;
    }
    speed += (s32)(func_150ADA20() % arg11 - (arg11 >> 1));
    // RULE-EXCEPTION: once-used copy, magnitude holds its own slot of the reference frame (addiu sp,sp,-144); using speed directly gives frame 0x88 and scores 3981; an unused local in its place restores the frame but scores 3206; `magnitude = speed + (s32)(...)` scores 3194
    magnitude = speed;
    radius = arg12;
    deltaX = arg2 + radius * sine;
    deltaZ = arg4 + radius * cosine;
    // RULE-EXCEPTION: parameter reuse, the reference stores the new position into the arg homes (sh $t9,0x9A at 0x151B97C8; sh $t4,0xA2 at 0x151B97D4) and reloads them; storing deltaX/deltaZ directly scores 8676
    arg2 = deltaX;
    arg4 = deltaZ;
    arg3++;
    lifetime = arg8;
    lifetime += (s32)(func_150ADA20() % arg9 - (arg9 >> 1));
    switch (arg1) {
        case 2:
            red = 0x68;
            green = 0x38;
            blue = 0x10;
            break;
        // RULE-EXCEPTION: redundant case labels, the reference tests 0, 1, 2 and 3 in turn (0x151B9808, 0x151B9814, 0x151B981C, 0x151B9828); without the labels scores 2075
        case 0:
        case 1:
        case 3:
        default:
            red = green = blue = 0xFF;
            break;
    }
    packet.resource = D_8008CA4C[arg0];
    packet.packed = (arg13 << 16) | (initialHeight & 0xFFFF);
    packet.mode = arg1;
    packet.frame = 0;
    packet.step = 0x100;
    packet.x = arg2;
    packet.y = arg3;
    packet.z = arg4;
    packet.velocityX = magnitude * sine;
    packet.velocityZ = magnitude * cosine;
    packet.decay = arg14;
    packet.callback = 0;
    packet.fall = lifetime;
    packet.acceleration = -0xA0;
    packet.scaleX = arg14;
    packet.scaleZ = arg14;
    packet.lifetime = 0x190;
    packet.fade = 0;
    packet.phase = func_150ADA20();
    packet.red = red;
    packet.green = green;
    packet.blue = blue;
    packet.alpha = 0xFF;
    packet.flags = 0;
    func_15167D84(&packet, 0, 0, -1, arg15, group);
}

typedef struct Game1E6B40Pulse {
    u8 pad0;
    u8 kind;
    u8 pad2[0xA];
    u8 owner;
    u8 padD[7];
    s32 packed;
    s32 mode;
    u8 pad1C[4];
    s16 x, y, z;
    u8 pad26[4];
    s16 decay;
    u8 pad2C[4];
    s16 fall;
    u8 pad32[2];
    s16 scaleX, scaleZ, contact;
    u8 pad3A;
    u8 phase;
    u8 pad3C[3];
    u8 alpha;
} Game1E6B40Pulse;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15171D4C(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);

void func_151B9964(Game1E6B40Pulse *arg0) {
    s32 target;
    s32 value;
    s32 diff;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x60 that no instruction touches; without this local the frame is 0x68 not 0x70 (score 50); other named call-result locals also score 0
    s32 chance;
    f32 decay;
    s16 height;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x54 that no instruction touches; without this local the frame is 0x68 not 0x70 (score 74); other named call-result locals also score 0
    s32 rnd;
    s32 mode;
    u8 phase;
    s32 scale;

    mode = arg0->mode;
    if (mode == 1) {
        // RULE-EXCEPTION: in-place update, the reference loads the phase byte into the variable's register (lbu $a0,0x3B($s0) at 0x151B9990) before adding; `phase = arg0->phase + ...` scores 350
        phase = arg0->phase;
        phase += D_800BE9E4 * 4 + D_800BE9E4 * 2;
        arg0->phase = phase;
        arg0->decay = arg0->decay * 0.99f;
        decay = arg0->decay;
        arg0->scaleX = (func_15048A40(phase) + 3.0f) * decay * 0.33333334f;
        arg0->scaleZ = (func_150489B0(phase) + 3.0f) * decay * 0.33333334f;
    } else {
        scale = arg0->scaleX;
        target = arg0->packed >> 16;
        if (target != scale) {
            value = scale - D_800BE9E4 * 4;
            if (value < target) {
                value = target;
            }
            arg0->scaleZ = value;
            arg0->scaleX = value;
        }
    }
    // RULE-EXCEPTION: value-neutral mask, the reference copies the word before narrowing it (move $a0,$v1 at 0x151B9AAC); `height = arg0->packed` scores 420
    height = (s16)(arg0->packed & 0xFFFF);
    // RULE-EXCEPTION: reuse, value holds the height limit (lh $v0,0x22($s0) at 0x151B9A7C/0x151B9AA8 loads into the clamp's register); reading arg0->y directly scores 95, a separate y local 95
    value = arg0->y;
    if (height >= value) {
        arg0->contact = 0;
        if (mode == 0) {
            rnd = func_150ADA20() & 0xFF;
            if (rnd < 0x40) {
                func_15171D4C((f32)arg0->x, (f32)height, (f32)arg0->z,
                    0xA, 0, 0x13, 0.0f, 0, 0x32, 0xF, 0x100, 0,
                    arg0->owner, arg0->kind);
            }
            chance = func_150ADA20() & 0xFF;
            if (chance < 0xF) {
                func_150ADA20();
                func_10010F88(0x70, 0x1388, 0, 0, 0, arg0->x, height, arg0->z, 0x1F4, 0x7D0);
            }
        }
    } else {
        diff = value - height;
        if (arg0->fall < 0 && diff < 0x40) {
            arg0->alpha = diff * 4;
        }
    }
}

/* Type 7, made by func_151B9BF0: starts `count` packets of func_151B9690 every frame, and four more
 * with 1.5 times the fall and twice its range. */
typedef struct Game1E6B40Controller {
    EffectLink link;
    u8 unk_0C;
    u8 unk_0D[3];
    f32 *position;          // x, y and z; NULL to use the three below
    u8 resource;            // the first argument of func_151B9690
    u8 mode;                // the second
    s16 x, y, z;
    s16 fall, fallRange;
    s16 speed, speedRange;
    s16 targetScale, scale;
    s16 count;
    s16 lifetime;
} Game1E6B40Controller;     // size 0x2C

void func_151B9BF0(s32 resource, s32 arg1, s16 arg2, s16 arg3, s16 arg4,
    s16 fall, s16 fallRange, s16 speed, s16 speedRange, s16 targetScale, s16 scale, s16 arg11,
    s16 lifetime, s32 position, u8 arg14, s32 group) {
    Game1E6B40Controller *temp_v0;

    temp_v0 = func_15167A68(7, group, 0x2C, 0, (s32)arg14, 1);
    if (temp_v0 != 0) {
        temp_v0->resource = resource;
        temp_v0->mode = arg1;
        temp_v0->x = arg2;
        temp_v0->y = arg3;
        temp_v0->z = arg4;
        temp_v0->fall = fall;
        temp_v0->fallRange = fallRange;
        temp_v0->speed = speed;
        temp_v0->speedRange = speedRange;
        temp_v0->targetScale = targetScale;
        temp_v0->scale = scale;
        temp_v0->count = arg11;
        temp_v0->lifetime = lifetime;
        temp_v0->position = (f32 *)position;
    }
}
void func_151B9690(s32, s32, s16, s16, s16, s32, f32, s16, s16, s16, s16, s16, s16, s16, s16, u8, s32);

void func_151B9CB0(u8 *arg0) {
    s32 remaining;
    s16 x, y, z;
    const Game1E6B40Controller *controller;
    s32 i;
    f32 *position;

    position = ((Game1E6B40Controller *)arg0)->position;
    controller = (const Game1E6B40Controller *)arg0;
    if (position == 0) {
        x = ((Game1E6B40Controller *)arg0)->x;
        y = ((Game1E6B40Controller *)arg0)->y;
        z = ((Game1E6B40Controller *)arg0)->z;
    } else {
        x = (s16)(s32)position[0];
        y = (s16)(s32)position[1];
        z = (s16)(s32)position[2];
    }
    i = 0;
    if (controller->count > 0) {
        do {
            func_151B9690(((Game1E6B40Controller *)arg0)->resource, ((Game1E6B40Controller *)arg0)->mode, x, y, z, -0x50,
                0.0f, 0x168, ((Game1E6B40Controller *)arg0)->fall, ((Game1E6B40Controller *)arg0)->fallRange,
                ((Game1E6B40Controller *)arg0)->speed, ((Game1E6B40Controller *)arg0)->speedRange, 0xF,
                ((Game1E6B40Controller *)arg0)->targetScale, ((Game1E6B40Controller *)arg0)->scale, ((Game1E6B40Controller *)arg0)->unk_0C, ((Game1E6B40Controller *)arg0)->link.group);
            i++;
        } while (i < controller->count);
        i = 0;
    }
    do {
        func_151B9690(((Game1E6B40Controller *)arg0)->resource, ((Game1E6B40Controller *)arg0)->mode, x, y, z, -0x50,
            0.0f, 0x168, (((Game1E6B40Controller *)arg0)->fall * 3) / 2,
            ((Game1E6B40Controller *)arg0)->fallRange * 2, ((Game1E6B40Controller *)arg0)->speed,
            ((Game1E6B40Controller *)arg0)->speedRange, 0xF, ((Game1E6B40Controller *)arg0)->targetScale,
            ((Game1E6B40Controller *)arg0)->scale, ((Game1E6B40Controller *)arg0)->unk_0C, ((Game1E6B40Controller *)arg0)->link.group);
        i++;
    } while (i != 4);
    remaining = controller->lifetime;
    remaining -= D_800BE9E4;
    if (remaining < 0) {
        func_1516972C(arg0);
        return;
    }
    ((Game1E6B40Controller *)arg0)->lifetime = remaining;
}

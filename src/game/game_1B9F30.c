#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B9F30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

typedef struct Game1B9F30Input {
    f32 x, y, z;
    s16 integer_x, integer_y, integer_z;
    u8 fraction_x, fraction_z, fraction_y, pad15;
    s16 scaleX, scaleY, delta_high, delta_low;
    s16 vx, vz, vy, gravity, lifetime;
    u8 color0[3];
    u8 color1[3];
    u8 brightness, alpha;
    s8 callback;
    u8 callback_flags;
} Game1B9F30Input;

void func_1518CA80(Game1B9F30Input *arg0, u8 arg1) {
    Game1944C0MovingEffectParams packet;
    u8 brightness;

    brightness = arg0->brightness;
    packet.red = (arg0->color0[0] * brightness) >> 8;
    packet.green = (arg0->color0[1] * brightness) >> 8;
    packet.blue = (arg0->color0[2] * brightness) >> 8;
    packet.env0 = (arg0->color1[0] * brightness) >> 8;
    packet.env1 = (arg0->color1[1] * brightness) >> 8;
    packet.env2 = (arg0->color1[2] * brightness) >> 8;
    packet.lifetime = arg0->lifetime;
    packet.alpha = arg0->alpha;
    packet.fade = arg0->callback;
    packet.source = gEffectTextureSources[0];
    packet.frame = 0;
    packet.step = 0x100;
    if (arg1 == 1) {
        packet.x = (s32)arg0->x;
        packet.y = (s32)arg0->y;
        packet.z = (s32)arg0->z;
        packet.fx = (u16)(s32)(arg0->x * 256.0f);
        packet.fy = (u16)(s32)(arg0->y * 256.0f);
        packet.fz = (u16)(s32)(arg0->z * 256.0f);
    } else {
        packet.x = arg0->integer_x;
        packet.y = arg0->integer_y;
        packet.z = arg0->integer_z;
        packet.fx = arg0->fraction_x;
        packet.fy = arg0->fraction_y;
        packet.fz = arg0->fraction_z;
    }
    packet.vx = arg0->vx;
    packet.vz = arg0->vz;
    packet.vy = arg0->vy;
    packet.gravity = arg0->gravity;
    packet.callback = 9;
    packet.flags = 1;
    packet.scaleX = arg0->scaleX;
    packet.scaleY = arg0->scaleY;
    packet.unk_04 = arg0->delta_high << 16;
    packet.unk_04 += arg0->delta_low;
    packet.unk_2B = arg0->callback_flags;
    packet.unk_1A = 0;
    packet.unk_08 = 0;
    moving_effect_create(&packet, 0, 0, -1, 0xFF, 1);
}
typedef struct Game1B9F30State {
    u8 pad0[0x14];
    s32 packed_delta;
    u8 pad18[0x1C];
    s16 field_34;
    s16 field_36;
    s16 field_38;
    u8 pad3A;
    u8 callback_flags;
} Game1B9F30State;

void func_1518CCA8(Game1B9F30State *arg0) {
    s32 packed_delta;

    packed_delta = arg0->packed_delta;
    arg0->field_34 += (u32)(packed_delta & 0xFFFF0000) >> 16;
    arg0->field_36 += packed_delta & 0xFFFF;
    if (arg0->field_38 == 0) {
        s32 callback_index;

        callback_index = arg0->callback_flags & 0xF;
        if (callback_index != 0) {
            D_8008D5D0[callback_index]();
        }
    }
}

/*
 * This unit's complete .data section, 0x8008D5D0-0x8008D5D8 plus end-of-object padding to 0x8008D5E0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void func_151927C0(s8 *);

void (*D_8008D5D0[])(void) = { NULL, (void (*)(void))func_151927C0 };

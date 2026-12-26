#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FBB80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct Game1FBB80Owner {
    s16 field00;
    s16 mask;
} Game1FBB80Owner;

typedef struct Game1FBB80Effect {
    void *shape;
    f32 rate;
    f32 accumulator;
    Game1FBB80Owner *owner;
    Game71820Hit ground;
} Game1FBB80Effect;

typedef struct Game1FBB80Object {
    u8 pad00, flags01;
    u8 pad02[0xA];
    u8 flags0C;
    u8 pad0D[0x1B];
    Game1FBB80Effect effect;
} Game1FBB80Object;

typedef struct Game1FBB80Packet {
    u8 texture, callbackSet;
    s16 modes, timer;
    u8 pad06[2];
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    f32 width, height;
    f32 x, y, z;
    f32 field28, field2C, field30, field34, field38, field3C;
    u32 flags;
    u8 alpha, intensity, field46, field47;
    Game1FBB80Owner *visibility;
    u8 pad4C[0xC]; /* func_1513D2F0 copies the complete 0x58-byte packet. */
} Game1FBB80Packet;

s32 func_1504530C(void *, f32, void *);
f32 func_150ADA68(void);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_151432BC(void *, f32 *, f32 *, f32 *, f32 *);

void func_151CE6D0(Game1FBB80Object *arg0) {
    Game1FBB80Effect *effect;
    s32 index;
    s16 mask;

    effect = &arg0->effect;
    effect->accumulator += (5624.0f + func_150ADA68() * 3973.0f) * 1.0e-10f * gFrameTimeStep * effect->rate;
    if (effect->accumulator > 1.0f) {
        index = 0;
        mask = 0;
        for (; index <= gViewLastIndex; index++) {
            mask |= 1 << index;
        }
        if (!(effect->owner->mask & mask)) {
            do {
                effect->accumulator -= 1.0f;
            } while (effect->accumulator > 1.0f);
            return;
        }
        {
            Game1FBB80Packet packet;
            f32 upperHeight;

            packet.texture = 0x6A;
            packet.callbackSet = 0;
            packet.modes = 0x2203;
            packet.timer = 0x64;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.colorAlpha = 0xFF;
            packet.field2C = 0.0f;
            packet.field30 = 0.0f;
            packet.field38 = 0.0f;
            packet.field3C = 1.0f;
            packet.flags = 0x01CC0061;
            packet.intensity = 0xFF;
            packet.field46 = 0;
            packet.field47 = 7;
            packet.visibility = effect->owner;
            do {
                packet.field28 = (func_150ADA68() * 409.0f + -1308.0f) * 0.001f;
                packet.field34 = (func_150ADA68() * 121.0f + 23.0f) * 0.001f;
                packet.width = func_150ADA68() * 25.0f + 10.0f;
                packet.height = func_150ADA68() * 60.0f + 60.0f;
                func_151432BC(effect->shape, &packet.x, &packet.z, &upperHeight, &packet.y);
                if (func_1504530C(&packet.x, upperHeight, &effect->ground) != 0) {
                    packet.y = effect->ground.height;
                    packet.alpha = func_150ADA20() % 101U + 0x9B;
                    func_1513D2F0(&packet, D_800A4AA0, 0x1C, 0, 0, 0x22, 0, 0, 0, 0, arg0->flags0C, arg0->flags01);
                }
                effect->accumulator -= 1.0f;
            } while (effect->accumulator > 1.0f);
        }
    }
}

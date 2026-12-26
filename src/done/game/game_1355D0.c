#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1355D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The one model id (0xE2) and its scale that func_15108120 gives to func_15152190.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800A2430[1] = { 226 };
const f32 D_800A2434[1] = { 1.0f };

void func_15136C3C(struct127 *, u8, u8, u8, u8, u8, u8, s32);
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);
void func_150E83AC(void *, s16, u8, s32);

typedef struct Game1355D0Packet {
    s32 countBase;
    s32 countRange;
    Vec3f position;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
} Game1355D0Packet;

void func_15108120(struct127 *arg0, u8 arg1, s32 group) {
    Vec3f target;
    Vec3f source;
    Game1355D0Packet packet;

    {
        s16 r;

        target.x = arg0->x_position;
        target.y = arg0->y_position;
        target.z = arg0->z_position;
        source.x = arg0->x_position;
        source.y = arg0->y_position + 30.0f;
        source.z = arg0->z_position;
        r = (func_150ADA20() % 201U) + 0x1F4;
        func_150E83AC(&target, r, arg1, group);
    }
    packet.countBase = 0xF;
    packet.countRange = 8;
    packet.position = source;
    packet.yawBase = 0;
    packet.yawRange = 0xFF;
    packet.pitchBase = -0x40;
    packet.pitchRange = 0x29;
    packet.lifeBase = 0x27;
    packet.lifeRange = 0x14;
    packet.sizeBase = 0.305f;
    packet.sizeRange = 0.305f;
    packet.speedBase = 8.0f;
    packet.speedRange = 10.0f;
    packet.gravityBase = -0.8f;
    packet.gravityRange = 0.344f;
    packet.spinRange = 26.411001f;
    func_15152190(&packet, D_800A2430, D_800A2434, 1, 40.0f, 0, arg1, group);
    func_15136C3C(arg0, 1, 1, 1, 0, 0, arg1, group);
}

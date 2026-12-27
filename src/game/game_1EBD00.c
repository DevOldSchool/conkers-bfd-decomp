#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1EBD00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Game1EBD00Shades {
    u8 value[3];
} Game1EBD00Shades;

/* The shade of each of three trail kinds (func_151BE850), then the sprite kinds of the digits 0 to 9 with which lives_display_create (game_1EC390) draws a two-digit number.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1EBD00Shades D_800AA8B0 = { { 3, 1, 2 } };
const Game1EC390Kinds D_800AA8B4 = { { 196, 197, 198, 199, 200, 201, 202, 203, 204, 205 } };

typedef struct Game1EBD00Trail {
    f32 rate;
    Vec3f position;
    u8 mode;
    u8 pad11[3];
} Game1EBD00Trail;

typedef struct Game1EBD00Packet {
    u8 flags;
    u8 field01, field02, field03;
    s8 field04;
    u8 pad05;
    s16 duration;
    s32 field08, field0C, field10, field14, field18, field1C, field20, field24, field28;
    u8 field2C, field2D;
    u8 pad2E[2];
    u8 color[8];
    u8 shade;
    u8 pad39[3];
    s32 field3C;
    u8 field40, field41;
    u8 pad42[2];
    Vec3f position;
    s32 surface;
    s16 unk_54;
    s16 unk_56;
} Game1EBD00Packet;

typedef struct Game1EBD00Object {
    u8 unk_0[0x120];
    Game1EBD00Trail trail;
} Game1EBD00Object;

void *memcpy(void *, const void *, u32);
void collision_select_layer(s32);
s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);
void *func_151BEEE0(f32, f32 *, s32, u8, u8, u8, s32, u8, s32);
s32 spatial_tree_find_leaf(s32, s32);

/* The three ROM callers pass seven arguments (0x15013D38, 0x1502460C, 0x150265CC); arg5 and arg6 are never read. */
s32 func_151BE850(Vec3f *arg0, f32 rate, u8 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6) {
    s32 result;
    s32 surface;

    collision_select_layer(0);
    surface = spatial_tree_find_leaf(arg0->x, arg0->z);
    if (arg4 >= 3) {
        return 0;
    }
    if ((gTaskDoneBits[TASK_FIRST_DEATH >> 3] & (1 << (TASK_FIRST_DEATH & 7))) || arg4 == 2) {
        Game1EBD00Packet packet;
        Game1EBD00Trail trail;
        Game1EBD00Shades shades;

        shades = D_800AA8B0;
        trail.rate = rate;
        packet.field3C = 0;
        packet.field40 = 0;
        packet.field41 = 0;
        packet.position = *arg0;
        trail.mode = arg2;
        {
            Vec3f offset;

            vector_from_yaw_pitch(rate * 0.017453292f, 0.0f, 39.0f, &offset);
            trail.position.x = arg0->x + offset.x;
            trail.position.y = arg0->y + offset.y - 40.0f;
            trail.position.z = arg0->z + offset.z;
        }
        packet.shade = shades.value[arg4];
        // RULE-EXCEPTION: value-neutral cast, the u8 narrowing of the flag ternary rotates the constant registers from li $t8,1 at 0x151BE974; without it 535, (u16) also scores 0 (interchangeable)
        packet.flags = (u8)(arg3 ? 0x10 : 0) | 0xE;
        packet.field01 = 1;
        if (gLevel == LEVEL_W1_DOG_FISH) {
            packet.field02 = 6;
        } else {
            packet.field02 = 2;
        }
        packet.field03 = 0;
        packet.field04 = -1;
        packet.duration = 0x12C;
        packet.field08 = 0xA2;
        packet.field0C = 8;
        packet.field14 = 0x620405;
        packet.field18 = 0x40200;
        packet.field1C = 0x14;
        packet.field20 = 0x37;
        packet.field24 = 0x80;
        packet.field10 = 0;
        packet.field2C = 0;
        packet.field28 = 0x20;
        packet.field2D = 8;
        packet.color[0] = 0xFF;
        packet.color[1] = 0xFF;
        packet.color[2] = 0xFF;
        packet.color[3] = 0xFF;
        packet.color[4] = 0xFF;
        packet.color[5] = 0xFF;
        packet.color[6] = 0xFF;
        packet.color[7] = 0xFF;
        packet.surface = surface;
        result = animated_model_effect_create((s32)&packet, 0, 1.0f, 3, 0xFF, 0x18, 0xFF, 1);
        if (result != 0) {
            memcpy(&((Game1EBD00Object *)result)->trail, &trail, 0x18);
        }
    } else {
        result = (s32)func_151BEEE0(rate, &arg0->x, 3, 0xFF, arg4, arg3, surface, 0xFF, 1);
    }
    return result;
}

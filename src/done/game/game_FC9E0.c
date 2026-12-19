#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_FC9E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

extern void func_151CF898(void *arg0, f32 arg1, f32 arg2);
typedef struct GameCollisionHeightActor {
    u8 pad00[0x18];
    f32 y;
    u8 pad1C[0x2FC];
    void *entity;
    u8 pad31C[0x10];
} GameCollisionHeightActor;

extern GameCollisionHeightActor D_800CC2D0[];

void func_150CF530(s32 arg0) {
    func_151CF898(&D_800CC2D0[0], D_800CC2D0[0].y + 300.0f, -10000.0f);
}
/* This unit's complete .data section, four zero words at 0x80088890-0x800888A0.
 * game_FE340 also updates them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088890 = 0;
s32 D_80088894 = 0;
s32 D_80088898 = 0;
s32 D_8008889C = 0;
extern s32 D_800BE9E4;

void func_150CF578(s32 arg0) {
    s32 count;
    s32 temp_v1;

    count = D_800BE9E4;
    D_80088890 += count * 0x1A;
    temp_v1 = count * 0x1C;
    D_80088894 -= temp_v1;
    D_80088898 -= temp_v1;
}

typedef struct GameFC9E0Command {
    u32 w0;
    u32 w1;
} GameFC9E0Command;

GameFC9E0Command *func_150CF5E8(GameFC9E0Command *arg0) {
    { GameFC9E0Command *command = arg0++; command->w0 = 0xF2000000 | (((D_80088890 >> 7) & 0xFFF) << 12) | ((D_80088894 >> 7) & 0xFFF); command->w1 = 0x47E47E; }
    { GameFC9E0Command *command = arg0++; command->w0 = 0xF2000000 | (((D_80088898 >> 7) & 0xFFF) << 12) | ((D_8008889C >> 7) & 0xFFF); command->w1 = 0x0147E47E; }
    return arg0;
}
void *func_10022EC0(void *, const void *, u32);
extern s32 D_80082FA0;

void func_150CF680(s16 arg0, u8 arg1, s32 arg2) {
    struct {
        struct {
            u8 mode;
            f32 x, y, z;
        } motion;
        struct {
            f32 x, y;
            f32 scaleX, scaleY;
            u8 selector;
            s16 lifetime, flags, field16, field18;
            u8 color0, color1, color2, color3, color4;
            u8 color5, color6, color7, color8, color9;
            s32 field24, field28, field2C, field30, field34, field38, field3C;
            u8 field40, field41;
            u8 pad42[2];
            s8 field44;
            f32 field48, field4C, field50, field54;
        } packet;
    } spawn;
    u8 *result;

    spawn.motion.mode = 0;
    spawn.motion.x = 0.0f;
    spawn.motion.y = spawn.packet.x = -300.0f;
    spawn.motion.z = 0.0f;
    spawn.packet.y = 72.0f;
    spawn.packet.scaleX = spawn.packet.scaleY = 7.5f;
    spawn.packet.selector = 0xC1;
    spawn.packet.lifetime = arg0;
    spawn.packet.flags = 0x31;
    spawn.packet.field16 = 1;
    spawn.packet.field18 = 0xFF;
    spawn.packet.color0 = 8;
    spawn.packet.color1 = 0xFF;
    spawn.packet.color2 = 0xFF;
    spawn.packet.color3 = 0xFF;
    spawn.packet.color4 = 0xFF;
    spawn.packet.color5 = 0xFF;
    spawn.packet.color6 = 0xFF;
    spawn.packet.color7 = 0xFF;
    spawn.packet.color8 = 0xFF;
    spawn.packet.color9 = 0xFF;
    spawn.packet.field24 = 0;
    spawn.packet.field28 = 0x200004;
    spawn.packet.field2C = 0x9F0601;
    spawn.packet.field40 = 0;
    spawn.packet.field41 = 0xA;
    spawn.packet.field30 = 0x17;
    spawn.packet.field34 = 0x44;
    spawn.packet.field38 = 0x80;
    spawn.packet.field3C = 0x20;
    spawn.packet.field44 = D_80082FA0;
    spawn.packet.field48 = spawn.packet.field4C = 1.0f;
    spawn.packet.field50 = spawn.packet.field54 = 0.0f;
    result = func_1515548C(&spawn.packet, 0xC, 0, 0, 0x10, arg1, arg2);
    if (result != NULL) {
        func_10022EC0(result + 0x70, &spawn.motion, sizeof(spawn.motion));
    }
}
f32 func_15047D60(f32);
f32 func_150ADA68(void);
extern s32 (*D_8008FCD0[])(void);
extern f32 D_800BE9A4;

typedef struct GameFC9E0Position2 {
    f32 x, y;
} GameFC9E0Position2;

typedef struct GameFC9E0SpawnPacket {
    GameFC9E0Position2 position;
    f32 scaleX, scaleY;
    s8 selector;
    u8 pad11;
    s16 lifetime, flags, field16, field18;
    u8 color0, color1, color2, color3, color4;
    u8 color5, color6, color7, color8, color9;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    s8 field40, field41;
    u8 pad42[2];
    s8 field44;
    u8 pad45[3];
    f32 field48, field4C, field50, field54;
} GameFC9E0SpawnPacket;

typedef struct GameFC9E0Motion {
    f32 x, y, z, height;
} GameFC9E0Motion;

typedef struct GameFC9E0State {
    u8 flags;
    u8 pad01[3];
    f32 phase, originX, deltaX;
} GameFC9E0State;

typedef struct GameFC9E0Actor {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[3];
    GameFC9E0Position2 position;
    u8 unk_18[0x58];
    GameFC9E0State state;
} GameFC9E0Actor;

s32 func_150CF800(GameFC9E0Actor *arg0) {
    f32 phase;
    GameFC9E0SpawnPacket packet;
    GameFC9E0Motion motion;
    GameFC9E0State *state;
    GameFC9E0Actor *result;
    s8 i;
    u8 flags;
    u32 random;

    state = &arg0->state;
    if (state->flags & 1) {
        state->phase += 0.19000001f * D_800BE9A4;
        phase = state->phase;
        if (phase >= 1.0f) {
            state->phase = 1.0f;
            state->flags &= 0xFFFE;
            i = (func_150ADA20() & 3) + 2;
            motion.height = arg0->position.y + 15.0f;
            packet.position = arg0->position;
            packet.field16 = 0xC;
            packet.field18 = 0x15;
            packet.color0 = 0;
            packet.color1 = 0xFF;
            packet.color2 = 0xFF;
            packet.color3 = 0xFF;
            packet.color5 = 0xFF;
            packet.color6 = 0xFF;
            packet.color7 = 0xFF;
            packet.color8 = 0xFF;
            packet.color9 = 0xFF;
            packet.field24 = 0;
            packet.field28 = 0x200004;
            packet.field2C = 0x9F0601;
            packet.field40 = 0;
            packet.field41 = 0xA;
            packet.field30 = 0x17;
            packet.field34 = 0x44;
            packet.field38 = 0x80;
            packet.field3C = 0x20;
            packet.field48 = 1.0f;
            packet.field4C = 1.0f;
            packet.field54 = 0.0f;
            packet.field50 = 0.0f;
            packet.field44 = D_80082FA0;
            for (; i > 0; i--) {
                packet.color4 = func_150ADA20() % 101U + 0x9B;
                packet.selector = D_8008FCD0[2]();
                random = func_150ADA20();
                // RULE-EXCEPTION: int literal, the reference keeps 2.0f live in $f20 (0x150CF9DC lui $at,0x4000; mtc1 $at,$f20); 2.0f scores 2105 with frame 0x100
                func_15143874((random % 65U) - 0xA0, func_150ADA68() * 2 + 2.5f, &motion.x, &motion.y);
                motion.z = func_150ADA68() * 0.333f + 0.404f;
                packet.scaleX = packet.scaleY = func_150ADA68() * 1.79f + 1.6999999f;
                packet.lifetime = func_150ADA20() % 26U + 0x1E;
                flags = (func_150ADA20() & 1) ? 2 : 0;
                // RULE-EXCEPTION: reuse, the reference keeps the raw random and the 4/0 flag in $s0 (0x150CFA38 or s0,v0; 0x150CFAE8 addiu s0,zero,4); a separate u32 local scores 1707 with frame 0x110
                random = (func_150ADA20() & 1) ? 4 : 0;
                // RULE-EXCEPTION: flag spelling, | 0x38 renumbers the temporaries from 0x150CFAF4 (or t9,t4,s1; ori t7,t9,0x38) and scores 60; | 8 | 0x30 and | 0x18 | 0x20 also 60
                packet.flags = random | 1 | flags | 8 | 0x10 | 0x20;
                result = func_1515548C(&packet, 0xD, 0, 0, 0x10, arg0->unk_C, arg0->unk_1);
                if (result != NULL) {
                    func_10022EC0(&result->state, &motion, 0x10);
                }
            }
            phase = state->phase;
        }
        arg0->position.x = state->originX + phase * state->deltaX;
        arg0->position.y = func_15047D60(state->phase * 3.1415927f) * -17.5f + 72.0f;
    }
    return 1;
}
void func_150CFBEC(u8 *arg0, f32 *arg1, u8 arg2) {
    u8 *temp_v0;

    temp_v0 = (void *)(arg0 + 0x70);
    if (arg2 == 0x52) {
        *temp_v0 = (u8)(*temp_v0 | 1);
        *(f32 *)((u8 *)temp_v0 + 4) = 0.0f;
        *(f32 *)((u8 *)temp_v0 + 8) = (f32) *(f32 *)((u8 *)arg0 + 0x10);
        *(f32 *)((u8 *)temp_v0 + 0xC) = (f32) (*arg1 - *(f32 *)((u8 *)arg0 + 0x10));
    }
}
void func_150CFC38(f32 arg0) {
    f32 sp1C;

    sp1C = arg0;
    func_1515572C(&sp1C, 0x52);
}

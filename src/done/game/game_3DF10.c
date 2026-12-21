#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3DF10.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

typedef struct {
    f32 scale[10];
    Vec3f position;
    f32 motion[7];
    u32 flags;
    s16 life, resource;
    u8 mode, pad59[3];
    void *surface;
    u8 values[12];
    s32 word6C;
    u8 byte70, pad71;
    s16 half72, half74;
    u8 pad76[6];
} Game3DF10Particle;
typedef struct {
    u8 mode, kind, count, pad03;
    s16 life;
    u8 pad06[0x2A];
    s32 resource, model;
    u8 byte38, pad39[3];
} Game3DF10Model;
typedef struct { f32 values[6]; Vec3f position; f32 zero[2]; } Game3DF10Motion;
typedef struct { u8 kind, mode; s16 life; u8 flags, pad05; } Game3DF10Light;
void *func_10022EC0(void *, const void *, u32);
u32 func_10024770(void);
void func_150E8854(void);
void func_1510F800(s32);
void *func_1510FD20(s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
struct Game168A90SpawnParams;
void *func_1513B5E0(struct Game168A90SpawnParams *, u8, s32, u8, s32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct { u8 unk_00[0x50]; s32 offset; } Game3DF10Object;
typedef struct { u8 unk_000[0x170]; f32 unk_170[6]; } Game3DF10Owner;
typedef struct { u8 unk_00[0x18]; void *unk_18; } Game3DF10LightEffect;

void func_15010A60(void) {
    static const Vec3f positions[6] = {
        { 3432.0f, 593.0f, -255.0f },
        { 3627.0f, 593.0f, 291.0f },
        { 3065.0f, 593.0f, 290.0f },
        { 2984.0f, 593.0f, -274.0f },
        { 2489.0f, 593.0f, 298.0f },
        { 2519.0f, 593.0f, -261.0f },
    };
    static const u8 enabled[6] = { 1, 0, 1, 0, 0, 1 };
    Game3DF10Particle particle;
    s32 i;
    Game3DF10Model model;
    Game3DF10Motion motion;
    f32 values[6];
    void *effect;
    void *owner;
    Game3DF10Light light;
    s32 position[3];
    void *parent;
    u32 ticks;
    Vec3f point;

    func_150E8854();
    model.kind = 3;
    model.count = 6;
    model.life = 300;
    model.resource = 9;
    model.mode = 0;
    model.model = 0x1AF;
    model.byte38 = 0;
    particle.flags = 0xD00;
    particle.life = 300;
    particle.resource = 0x56;
    particle.mode = 0;
    particle.values[0] = 255;
    particle.values[1] = 16;
    particle.values[2] = 0;
    particle.values[3] = 0;
    particle.values[4] = 0;
    particle.values[5] = 0;
    particle.values[6] = 0;
    particle.values[7] = 0;
    particle.values[8] = 2;
    particle.values[10] = 2;
    particle.word6C = 0;
    particle.byte70 = 0;
    particle.half72 = 1;
    particle.half74 = 255;
    particle.scale[4] = 0.0f;
    particle.scale[5] = 0.0f;
    particle.scale[6] = 0.0f;
    particle.motion[0] = 0.0f;
    particle.motion[1] = 0.0f;
    particle.motion[2] = 0.0f;
    particle.motion[3] = 0.0f;
    particle.motion[4] = 0.0f;
    particle.motion[5] = 0.0f;
    particle.motion[6] = 0.0f;
    motion.zero[0] = 0.0f;
    motion.zero[1] = 0.0f;
    particle.scale[0] = 1.0f;
    particle.scale[1] = 1.0f;
    particle.scale[3] = 1.0f;
    particle.scale[2] = 1.0f;
    particle.scale[7] = 1.0f;
    particle.scale[8] = 1.0f;
    particle.scale[9] = 1.0f;
    for (i = 0; i < 6; i++) {
        point = positions[i];
        particle.position = point;
        motion.position = point;
        func_1510F800(0);
        particle.surface = func_1510FD20((s32) particle.position.x, (s32) particle.position.z);
        ticks = func_10024770();
        values[0] = motion.values[0] = 2.0f * ((f32) ((func_150ADA20() * ticks) & 0xFFFF) * 0.000015259022f) * 3.1415927f;
        ticks = func_10024770();
        values[1] = motion.values[1] = 2.0f * ((f32) ((func_150ADA20() * ticks) & 0xFFFF) * 0.000015259022f) * 3.1415927f;
        ticks = func_10024770();
        values[4] = motion.values[4] = (f32) ((func_150ADA20() * ticks) & 0xFFFF) * 0.000015259022f * 3.8000002f + 2.0f;
        ticks = func_10024770();
        values[5] = motion.values[5] = (f32) ((func_150ADA20() * ticks) & 0xFFFF) * 0.000015259022f * 3.8000002f + 2.0f;
        ticks = func_10024770();
        values[2] = motion.values[2] = (f32) ((func_150ADA20() * ticks) & 0xFFFF) * 0.000015259022f * 0.11000001f + 0.05f;
        ticks = func_10024770();
        values[3] = motion.values[3] = (f32) ((func_150ADA20() * ticks) & 0xFFFF) * 0.000015259022f * 0.11000001f + 0.05f;
        owner = func_15132A4C(&particle, 3, 255, 0x18, 255, 1);
        if (owner != 0) {
            func_10022EC0(((Game3DF10Owner *) owner)->unk_170, values, 0x18);
        }
        if (enabled[i] != 0) {
            effect = func_1513B5E0((struct Game168A90SpawnParams *)&model, 0, 0x2C, 255, 1);
            if (effect != 0) {
                func_10022EC0((u8 *) effect + ((Game3DF10Object *) effect)->offset + 0xF8, &motion, 0x2C);
            }
            position[0] = (s32) positions[i].x;
            position[1] = (s32) positions[i].y;
            position[2] = (s32) positions[i].z;
            // RULE-EXCEPTION: copy, the reference stores owner to a separate home (0x15010EF0 sw s0,176(sp)); &owner makes owner memory-resident (score 410)
            parent = owner;
            light.kind = 2;
            light.mode = 0x16;
            light.life = 300;
            light.flags = 0;
            // RULE-EXCEPTION: interchangeable, effect is reused for the light result; the reference frame 0x1D0 holds one pointer home fewer than separate model and light results (a separate lightEffect local scores 596, frame 0x1D8); reusing owner or ticks also scores 0
            effect = (void *) func_151602C0((u8 *) &light, position, 12, 255, 255, 255, 255, 0, 4, 255, 1);
            if (effect != 0) {
                func_10022EC0(&((Game3DF10LightEffect *) effect)->unk_18, &parent, 4);
            }
        }
    }
}

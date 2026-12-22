#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_3E890.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_3E890.md
 */

typedef struct {
    f32 values[9];
    s32 handles[8];
    s32 count;
    f32 scale;
    s16 angles[4];
    u8 colors[4];
    u8 mode;
} Game3E890SceneParameters;
typedef struct {
    u8 kind, mode;
    s16 texture, lifetime;
    u8 pad06[2];
    s32 field08, field0C;
    u8 color[4];
    f32 sizes[2];
    f32 position[3], target[3], scales[3];
    s32 flags;
    u8 channels[4];
    u8 pad48[0x10]; /* func_1513D524 copies the complete 0x58-byte packet. */
} Game3E890SceneDescriptor;
typedef struct { f32 values[7]; } Game3E890SceneExtra;

void *func_10022EC0(void *, const void *, u32);
s32 func_151407D0(void *, u32, Game3E890SceneDescriptor *,
                  u8, u8, u8, u8, s8, u8, s32);

void func_150113E0(void) {
    Game3E890SceneParameters parameters;
    Game3E890SceneDescriptor descriptor;
    Game3E890SceneExtra extra;
    s32 result;

    extra.values[0] = 1.042f;
    extra.values[1] = 0.901f;
    extra.values[2] = 1.201f;
    extra.values[4] = 0.0f;
    extra.values[5] = 7.0f;
    extra.values[6] = 0.7023f;
    descriptor.position[2] = 2337.0f;
    descriptor.target[2] = 2220.0f;
    parameters.values[4] = 0.41f;
    descriptor.kind = 3;
    descriptor.texture = 0x3403;
    descriptor.lifetime = 0x12C;
    descriptor.color[0] = 0xE6;
    extra.values[3] = 1.0f;
    descriptor.field08 = 0;
    descriptor.field0C = 0;
    descriptor.color[1] = 0x64;
    descriptor.color[2] = 0;
    descriptor.color[3] = 0xFF;
    descriptor.sizes[0] = 100.0f;
    descriptor.sizes[1] = 100.0f;
    descriptor.position[0] = 520.0f;
    descriptor.position[1] = 72.0f;
    descriptor.target[0] = 520.0f;
    descriptor.target[1] = 72.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.flags = 0xD2012;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    parameters.values[1] = 175.5f;
    parameters.values[0] = 175.5f;
    parameters.values[3] = 115.4f;
    parameters.values[2] = 115.4f;
    parameters.colors[0] = 0;
    parameters.colors[1] = 0;
    parameters.colors[2] = 0;
    parameters.colors[3] = 0;
    parameters.scale = 1.0f;
    parameters.mode = 0;
    parameters.values[5] = 0.2f;
    parameters.values[6] = 0.35f;
    parameters.values[7] = 0.35f;
    parameters.values[8] = 0.000001f;
    result = func_151407D0(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &extra, 0x1CU);
    }
    descriptor.position[0] = -520.0f;
    descriptor.target[0] = -520.0f;
    descriptor.position[1] = 72.0f;
    descriptor.target[1] = 72.0f;
    descriptor.position[2] = 2337.0f;
    descriptor.target[2] = 2220.0f;
    result = func_151407D0(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &extra, 0x1CU);
    }
    descriptor.position[1] = 70.0f;
    descriptor.target[1] = 70.0f;
    descriptor.position[2] = 926.0f;
    descriptor.target[2] = 926.0f;
    descriptor.position[0] = -710.0f;
    descriptor.target[0] = -584.0f;
    result = func_151407D0(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &extra, 0x1CU);
    }
    descriptor.position[0] = 506.0f;
    descriptor.target[0] = 506.0f;
    descriptor.position[1] = 47.0f;
    descriptor.target[1] = 47.0f;
    descriptor.position[2] = -339.0f;
    descriptor.target[2] = -208.0f;
    result = func_151407D0(&parameters, 0x7C, &descriptor, 0, 0x20, 0, 0, -1, 0xFF, 1);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &extra, 0x1CU);
    }
}
typedef struct Game3E890Motion {
    void *owner;
    u8 id;
    f32 field08, field0C, field10, field14, field18, field1C, field20;
    f32 field24, field28, field2C, field30, field34, field38, field3C;
    f32 field40, field44, field48, field4C;
    void *controller;
    f32 size;
    s8 active;
} Game3E890Motion;

typedef struct Game3E890Words { s32 words[3]; } Game3E890Words;

typedef struct Game3E890Effect {
    u8 kind, mode;
    s16 texture, lifetime;
    s32 field08, field0C;
    u8 red, green, blue, alpha;
    f32 field14, field18;
    Game3E890Words first, second;
    f32 scaleX, scaleY, scaleZ;
    s32 field40;
    u8 field44, field45, field46, field47;
    s32 field48;
    u8 unk_4C[0xC]; /* func_1513D2F0 copies the 0x58-byte descriptor */
} Game3E890Effect;

typedef struct Game3E890Light {
    u8 kind;
    s8 id;
    s16 lifetime;
    s8 field4;
    s32 position[3];
} Game3E890Light;

typedef struct Game3E890Spawned {
    u8 unk_00[0x110];
    Game3E890Motion motion;
} Game3E890Spawned;

typedef struct Game3E890Controller {
    void *owner;
    u8 id;
    Game3E890Spawned *effect;
    s32 light;
} Game3E890Controller;

typedef struct Game3E890Object {
    u8 unk_00[0x28];
    Game3E890Controller controller;
} Game3E890Object;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern Game3E890Words D_800A5480;
extern u8 D_800A4AA0[0x28];

void func_1501175C(struct127 *arg0, u8 arg1, s32 arg2) {
    Game3E890Object *created;
    Game3E890Controller controller;
    Game3E890Controller *state;

    controller.owner = arg0;
    controller.id = arg0->unique_id;
    controller.effect = NULL;
    controller.light = 0;
    created = func_15149130(0x12C, -1, 0x54, -1, 0, 0x34, 0x10, arg1, arg2);
    state = &created->controller;
    if (created != NULL) {
        func_10022EC0(state, &controller, 0x10);
        {
            Game3E890Motion motion;
            Game3E890Effect effect;
            Game3E890Light light;
            s32 mode;

            motion.active = 0;
            motion.size = (arg0->xz_scale + arg0->y_scale) * 0.5f;
            motion.owner = arg0;
            motion.id = arg0->unique_id;
            motion.field08 = 15.045272f;
            motion.field10 = 5.8676558f;
            motion.field18 = 12.111444f;
            motion.field0C = 0.396174f;
            motion.field24 = 0.0f;
            motion.field28 = 0.0f;
            motion.field38 = 0.0f;
            effect.field14 = 0.0f;
            effect.field18 = 0.0f;
            motion.field3C = 0.0f;
            motion.field48 = 1.0f;
            motion.field40 = 1.0f;
            motion.field4C = 1.0f;
            motion.field44 = 1.0f;
            motion.controller = created;
            effect.kind = 0x5F;
            effect.mode = 9;
            effect.texture = 0x2203;
            effect.lifetime = 0x12C;
            effect.field08 = 0;
            effect.field0C = 0;
            effect.red = 0xFF;
            effect.green = 0xFF;
            effect.blue = 0xFF;
            effect.alpha = 0xFF;
            motion.field14 = 0.1042563f;
            motion.field20 = 0.5197371f;
            motion.field1C = 0.34404588f;
            motion.field2C = 160.0f;
            motion.field30 = 95.0f;
            motion.field34 = 207.5f;
            effect.first = D_800A5480;
            effect.second = D_800A5480;
            effect.scaleX = 1.0f;
            effect.scaleY = 1.0f;
            effect.scaleZ = 1.0f;
            effect.field40 = 0x40EC0000;
            effect.field44 = 0;
            effect.field45 = 0xFF;
            effect.field46 = 0;
            effect.field47 = 7;
            effect.field48 = 0;
            mode = (func_150ADA20() & 1) ? 2 : 0;
            state->effect = func_1513D2F0(&effect, &D_800A4AA0, 0, 0x25, 0,
                                    0x1D, mode + 1, 0, 0, 0x5C, arg1, arg2);
            if (state->effect != NULL) {
                func_10022EC0(&state->effect->motion, &motion, sizeof(motion));
            }
            light.kind = 2;
            light.id = -1;
            light.lifetime = 0x12C;
            light.field4 = 0;
            light.position[0] = 0;
            light.position[1] = 0;
            light.position[2] = 0;
            state->light = func_151602C0(&light.kind, light.position, 0x28, 0xFF, 0xFF,
                                        0xFF, 0xFF, 1, 0, arg1, arg2);
        }
    }
}
void *func_10022EC0(void *, const void *, u32);

typedef struct Game3E890Packet {
    void *owner;
    u8 type;
    u8 pad5;
    s16 field6;
} Game3E890Packet;

void func_15011A78(void *arg0, u8 arg1, s32 arg2) {
    Game3E890Packet packet;
    u8 *temp_v0;

    packet.owner = arg0;
    packet.type = *(u8 *)((u8 *)arg0 + 0x3B);
    packet.field6 = 0;
    temp_v0 = func_15149130(0x12C, -1, 0x55, -1, 0, 0x42, 8, (s32)arg1, arg2);
    if (temp_v0 != 0) {
        func_10022EC0(temp_v0 + 0x28, &packet, 8);
    }
}

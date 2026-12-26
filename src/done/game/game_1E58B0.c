#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E58B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

/* func_151400D0 (game_169510) stores the four colour fields as bytes of a vertex. */
typedef struct Game1E58B0VertexColor {
    s16 red;
    s16 green;
    s16 blue;
    s16 alpha;
    u16 flag; // vertex flag
} Game1E58B0VertexColor;

typedef struct Game1E58B0ChoiceTable {
    s32 values[4];
} Game1E58B0ChoiceTable;

/* The corner colours of the quad func_151B8400 makes, two opaque white and two transparent white, and the four texture ids func_151B8908 picks from at random.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1E58B0VertexColor D_800AA490[4] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 0, 0 },
    { 255, 255, 255, 0, 0 },
};
const Game1E58B0ChoiceTable D_800AA4B8 = { { 96, 97, 98, 99 } };

void *memcpy(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct Game1E58B0SpawnPacket {
    u8 kind;
    u8 zero;
    s16 identifier;
    s16 count;
    u8 pad06[2];
    s32 reserved0;
    s32 reserved1;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    f32 scale;
    f32 rate;
} Game1E58B0SpawnPacket;

typedef struct Game1E58B0MotionPacket {
    Vec3i first;
    Vec3i second;
    f32 velocity[3];
    s32 tag;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    s32 reserved0;
    u8 kind;
    u8 pad31[3];
    s32 reserved1;
    s16 count;
    s16 mode;
} Game1E58B0MotionPacket;

void *func_151B8400(void *arg0) {
    u8 *actor = arg0;
    void *saved_actor;
    struct {
        Game1E58B0SpawnPacket spawn;
        Game1E58B0MotionPacket motion;
    } packet;
    Vec3i position;
    BeamEffect *result;

    saved_actor = arg0;

    packet.spawn.kind = 0xFF;
    packet.spawn.zero = 0;
    packet.spawn.identifier = 0x5901;
    packet.spawn.count = 0x32;
    packet.spawn.reserved0 = 0;
    packet.spawn.reserved1 = 0;
    packet.spawn.red = 0xFF;
    packet.spawn.green = 0xE6;
    packet.spawn.blue = 0xB6;
    packet.spawn.alpha = 0xFF;
    packet.spawn.scale = 9.0f;
    packet.spawn.rate = 1.0f;

    position = *(Vec3i *)&((ModelEffect *)actor)->position;
    packet.motion.second = position;
    packet.motion.first = position;
    packet.motion.velocity[0] = ((ModelEffect *)actor)->velocity.x * 0.25f;
    packet.motion.velocity[1] = ((ModelEffect *)actor)->velocity.y * 0.25f;
    packet.motion.velocity[2] = ((ModelEffect *)actor)->velocity.z * 0.25f;
    packet.motion.tag = 0x0CCC0000;
    packet.motion.color0 = 0xC8;
    packet.motion.color1 = 0xFF;
    packet.motion.color2 = 0;
    packet.motion.color3 = 6;
    packet.motion.reserved0 = 0;
    packet.motion.kind = 0xFF;
    packet.motion.reserved1 = 0;
    packet.motion.count = 0x32;
    packet.motion.mode = 5;

    result = func_1513D2F0((s32)&packet, (s32)&D_800AA490, 0x1B, 0, 0, 0x19,
                           0, 0, 0, 4, ((ModelEffect *)actor)->unk_0C, ((ModelEffect *)actor)->link.group);
    if (result != 0) {
        memcpy(result + 1, &saved_actor, 4);
    }
    return result;
}

s32 func_151B85AC(void *arg0) {
    ModelEffect *temp_v0;

    temp_v0 = *(ModelEffect **)((BeamEffect *)arg0 + 1);
    if (temp_v0 != 0) {
        ((BeamEffect *)arg0)->position = temp_v0->position;
        ((BeamEffect *)arg0)->unk_40.x += ((BeamEffect *)arg0)->unk_4C.x * gFrameTimeStep;
        ((BeamEffect *)arg0)->unk_40.y += ((BeamEffect *)arg0)->unk_4C.y * gFrameTimeStep;
        ((BeamEffect *)arg0)->unk_40.z += ((BeamEffect *)arg0)->unk_4C.z * gFrameTimeStep;
    } else {
        ((BeamEffect *)arg0)->flags |= 1;
    }
    return 1;
}

void func_151B863C(void *owner, s16 arg1) {
    func_1513FA70(owner, arg1);
}

// Returns func_15134908's result: v0 is left as that call sets it (jal at 0x151B86DC), and func_151C0698 stores it (sw v0,0x8C at 0x151C0E64).
void *func_151B8668(s32 arg0, u8 arg1, s32 group) {
    struct {
        s32 x;
        s32 y;
        s32 z;
        f32 size;
        f32 scale;
        s16 lifetime;
        s8 flag;
        s8 kind;
        s8 extra;
        u32 pad;
    } packet;

    packet.size = 10.0f;
    packet.x = arg0 + 0x38;
    packet.y = arg0 + 0x3C;
    packet.z = arg0 + 0x40;
    packet.scale = 0.2075f * D_800DCA24;
    packet.lifetime = 0x12C;
    packet.flag = 0;
    packet.kind = 3;
    packet.extra = 0;
    return func_15134908(&packet, 0, arg1, group);
}
void math_spherical_to_vector(s16, s16, f32, void *);
s32 func_151A26EC(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32,
                    s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_150ADA68(void);

void func_151B86F4(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, BloodTrailEffect *arg6) {
    f32 position[3];
    f32 velocity[3];
    f32 zero[3];
    f32 velocityScale;
    f32 randomScale1;
    u32 random1;
    u32 random0;
    f32 randomScale0;

    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    random0 = func_150ADA20();
    random1 = func_150ADA20();
    randomScale0 = func_150ADA68();
    math_spherical_to_vector((s16)(random0 & 0xFF), (s16)((random1 % 65U) - 0x20),
                   randomScale0 * 945.0f * 0.01f, velocity);
    velocityScale = ((func_150ADA68() * 157.0f) + 604.0f) * 0.001f;
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    velocity[0] += -arg3 * gFrameTimeStepInverse * velocityScale;
    velocity[1] += -arg4 * gFrameTimeStepInverse * velocityScale;
    velocity[2] += -arg5 * gFrameTimeStepInverse * velocityScale;
    randomScale0 = func_150ADA68();
    randomScale1 = func_150ADA68();
    random0 = func_150ADA20();
    random1 = func_150ADA20();
    func_151A26EC(position, zero, velocity, 1.0f,
                   ((randomScale0 * 157.0f) + -151.0f) * 0.001f,
                   (randomScale1 * 55.0f) + 75.0f,
                   (random0 % 26U) + 0x19, (random1 % 101U) + 0x64,
                   0xA, 0x19, 0, -1, 0, 0, 0,
                   arg6->unk_0C, arg6->link.group);
}
typedef struct Game1E58B0ActorDescriptor {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 fields14[9];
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
    s8 fields60[6];
    u8 viewMask;
    u8 unknown67[9];
} Game1E58B0ActorDescriptor;

struct Game15D730CopyBlock;

void *func_151B8908(ModelEffect *arg0) {
    s32 flags;
    Game1E58B0ActorDescriptor descriptor;
    Game1E58B0ChoiceTable choices;

    choices = D_800AA4B8;
    descriptor.texture = choices.values[func_150ADA20() & 3];
    descriptor.modes = 0x1303;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0;
    descriptor.timer = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.fields14[0] = 0xFF;
    descriptor.fields14[1] = 0xFF;
    descriptor.fields14[2] = 0xFF;
    descriptor.fields14[3] = 0xFF;
    descriptor.fields14[4] = 0xFF;
    descriptor.fields14[5] = 0xFF;
    descriptor.fields14[6] = 0xFF;
    descriptor.fields14[7] = 0xFF;
    descriptor.fields14[8] = 0xFF;
    descriptor.halfWidth = descriptor.halfHeight = (func_150ADA68() * 500.0f) + 900.0f;
    descriptor.position = arg0->position;
    descriptor.offset = gVectorZero;
    descriptor.velocity = gVectorZero;
    descriptor.fadeTime = 1;
    descriptor.fadeRate = 0xFF;
    descriptor.field22 = 1;
    descriptor.gravity = 0.0f;
    descriptor.field24 = 1.0f;
    flags = ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0);
    descriptor.flags = flags | 0x8000 | 0x4000 | 0x40000 | 0x800000;
    descriptor.fields60[0] = 6;
    descriptor.fields60[1] = 5;
    descriptor.fields60[2] = -1;
    descriptor.fields60[3] = -1;
    descriptor.fields60[4] = -1;
    descriptor.fields60[5] = 0;
    descriptor.visibility = 0;
    descriptor.viewMask = 0xFF;
    return func_15130280(&descriptor, 1, 0, 0,
                          arg0->unk_0C, arg0->link.group);
}

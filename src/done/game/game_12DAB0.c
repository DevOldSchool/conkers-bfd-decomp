#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_12DAB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game12DAB0Holder {
    u8 pad000[0x23D];
    u8 team;
} Game12DAB0Holder;

typedef struct Game12DAB0Owner {
    u8 pad000[0x3B];
    u8 code;
    u8 pad03C[0x318 - 0x3C];
    Game12DAB0Holder *holder;
} Game12DAB0Owner;

typedef struct Game12DAB0Descriptor {
    u8 texture, callbackSet;
    u16 modes;
    s16 lifetime;
    u8 pad06[2];
    s32 frame, frameSpeed;
    u8 colors[4];
    f32 width, height;
    Vec3f position, direction;
    f32 scales[3];
    u32 flags;
    u8 channels[4];
    s32 visibility;
    u8 pad4C[0xC];
} Game12DAB0Descriptor;

typedef struct Game12DAB0ParticleDescriptor {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 lifetime;
    s32 frame;
    s32 frameSpeed;
    u8 color14[4];
    u8 color18[4];
    u8 intensity;
    s8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    f32 position[3];
    f32 offset[3];
    f32 velocity[3];
    f32 gravity;
    u32 flags;
    s32 visibility;
    s8 field60;
    s8 field61;
    s8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    s8 callbackSet;
    u8 pad66[0xA];
} Game12DAB0ParticleDescriptor;

typedef struct Game12DAB0RingParameters {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 state;
    s8 mode;
} Game12DAB0RingParameters;

typedef struct Game12DAB0Link {
    void *parent;
    s8 state;
} Game12DAB0Link;

typedef struct Game12DAB0GlowState {
    s8 state;
    u8 pad01[0x13];
    void *parent;
} Game12DAB0GlowState;

typedef struct Game12DAB0SparkState {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 angle18;
    f32 angle1C;
    f32 speed20;
    f32 speed24;
    void *parent;
    s8 state;
} Game12DAB0SparkState;

typedef struct Game12DAB0Glow {
    u8 pad000[0x110];
    Game12DAB0GlowState state;
} Game12DAB0Glow;

typedef struct Game12DAB0Spark {
    u8 pad00[0xA8];
    Game12DAB0SparkState state;
} Game12DAB0Spark;

typedef struct Game12DAB0Puff {
    u8 pad00[0xA8];
    Game12DAB0Link link;
} Game12DAB0Puff;

typedef struct Game12DAB0Ring {
    u8 pad000[0x170];
    Game12DAB0Link link;
} Game12DAB0Ring;

typedef struct Game12DAB0BeamState {
    Game12DAB0Owner *owner;
    u8 code;
    u8 pad05[3];
    Vec3f start;
    Vec3f end;
    u8 style;
    s8 index;
    u8 team;
    s8 aimed;
    Game12DAB0Spark *spark;
    Game12DAB0Glow *glow;
    LightEffect *light;
    Game12DAB0Ring *ring;
    Game12DAB0Puff *puff;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    f32 field58;
    f32 field5C;
    f32 field60;
    f32 field64;
    f32 field68;
    f32 field6C;
    f32 field70;
    f32 field74;
    f32 field78;
    f32 field7C;
    f32 field80;
    f32 field84;
    f32 field88;
    f32 field8C;
    s16 sound;
} Game12DAB0BeamState;

typedef struct Game12DAB0Beam {
    u8 pad000[0x110];
    Game12DAB0BeamState state;
} Game12DAB0Beam;

void *func_10022EC0(void *, const void *, u32);
s32 func_10010F30(s32, u16, u8, s16, s32);
f32 func_150ADA68(void);
void *func_15130374(void *, u8, s32, u8, s32);
void *func_1513D4B8(void *, void *, u8, u8, u8, u8, u8, s32, u8, s32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);

/*
 * Spawns a beam effect for an actor plus its attached glow, light, spark, ring and puff
 * effects; each child receives a link back to the beam. A lifetime of -1 means "no
 * lifetime" and is replaced with 300.
 */
Game12DAB0Beam *func_15100600(Game12DAB0Owner *owner, Vec3f *start, Vec3f *end, u8 style,
                              s16 lifetime, u8 red, u8 green, u8 blue, f32 arg8, f32 arg9,
                              f32 arg10, f32 arg11, u8 aimed, u8 arg13, s32 arg14) {
    Game12DAB0Beam *beam;
    Game12DAB0Descriptor descriptor;
    Game12DAB0BeamState state;
    u8 hasLifetime;
    Game12DAB0BeamState *data;

    if (lifetime == -1) {
        hasLifetime = FALSE;
        lifetime = 300;
    } else {
        hasLifetime = TRUE;
    }
    state.index = (struct127 *)owner - D_800CC2D0;
    if (owner->holder != NULL) {
        state.team = owner->holder->team;
    } else {
        state.team = 0xFF;
    }
    state.owner = owner;
    state.code = owner->code;
    state.style = style;
    state.aimed = (s32)(aimed ? 2 : 0);
    state.start = *start;
    state.end = *end;
    state.field38 = 0.0f;
    state.field3C = arg8;
    state.field40 = 0.102f;
    state.field48 = arg9;
    state.field4C = arg10;
    state.field50 = 0.0f;
    state.field54 = arg11;
    state.field58 = -32768.0f;
    state.field5C = 0.0f;
    state.field60 = 0.0f;
    state.field64 = 250.0f;
    state.field68 = 0.0f;
    state.field6C = 25.0f;
    state.field70 = 0.45f;
    state.field74 = 255.0f;
    state.field78 = 0.0f;
    state.field7C = 128.0f;
    state.field80 = 127.0f;
    state.field84 = 0.0f;
    state.field88 = 20.0f;
    state.field8C = 0.4f;
    if (owner->holder != NULL) {
        state.sound = func_10010F30(0x4D0, 0x7D0, 0x40, 0, 0);
    } else {
        state.sound = 0;
    }
    descriptor.texture = 0x59;
    descriptor.callbackSet = 1;
    descriptor.modes = 0x3103;
    descriptor.lifetime = lifetime;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.colors[0] = red;
    descriptor.colors[1] = green;
    descriptor.colors[2] = blue;
    descriptor.colors[3] = 0xFF;
    descriptor.width = 100.0f;
    descriptor.height = 100.0f;
    descriptor.position.x = 0.0f;
    descriptor.position.y = 0.0f;
    descriptor.position.z = 0.0f;
    descriptor.direction.x = 0.0f;
    descriptor.direction.y = 0.0f;
    descriptor.direction.z = 0.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.flags = (hasLifetime ? 1 : 0) | 0x40000 | 0x80000 | 0x200000 | 0x400000 |
                         0x80000000;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    if ((beam = func_1513D4B8(&descriptor, &D_800A4AA0, 0x15, 0x1F, 0, 0x12, 0,
                              sizeof(Game12DAB0BeamState), arg13, arg14)) != NULL) {
        data = &beam->state;
        func_10022EC0(data, &state, sizeof(Game12DAB0BeamState));
        {
            Game12DAB0Descriptor glowDescriptor;
            Game12DAB0GlowState glow;
            LightSettings light;
            s32 position[3];
            void *lightParent;

            glow.parent = beam;
            glow.state = 0;
            glowDescriptor.texture = 3;
            glowDescriptor.callbackSet = 2;
            glowDescriptor.modes = 0x3201;
            glowDescriptor.lifetime = lifetime;
            glowDescriptor.frame = 0;
            glowDescriptor.frameSpeed = 0;
            glowDescriptor.colors[0] = red;
            glowDescriptor.colors[1] = green;
            glowDescriptor.colors[2] = blue;
            glowDescriptor.colors[3] = 0xFF;
            glowDescriptor.height = 0.0f;
            glowDescriptor.width = 0.0f;
            glowDescriptor.position.x = 0.0f;
            glowDescriptor.position.y = 0.0f;
            glowDescriptor.position.z = 0.0f;
            glowDescriptor.direction.x = 0.0f;
            glowDescriptor.direction.y = 0.0f;
            glowDescriptor.direction.z = 0.0f;
            glowDescriptor.scales[0] = 1.0f;
            glowDescriptor.scales[1] = 1.0f;
            glowDescriptor.scales[2] = 1.0f;
            glowDescriptor.flags = (hasLifetime ? 1 : 0) | 0x40000 | 0x80000 | 0x400000;
            glowDescriptor.channels[0] = 0xFF;
            glowDescriptor.channels[1] = 0xFF;
            glowDescriptor.channels[2] = 0;
            glowDescriptor.channels[3] = 6;
            if ((data->glow = func_1513D4B8(&glowDescriptor, &D_800A4AA0, 0, 0, 0, 0x13, 0,
                                            sizeof(Game12DAB0GlowState), arg13, arg14)) != NULL) {
                func_10022EC0(&data->glow->state, &glow, sizeof(Game12DAB0GlowState));
            }
            position[0] = 0;
            position[1] = 0;
            position[2] = 0;
            lightParent = beam;
            light.flags = (hasLifetime ? 1 : 0) | 2;
            light.updateCallback = -1;
            light.timer = lifetime;
            light.callbackSet = 7;
            if ((data->light = func_151602C0(&light, position, 5, red,
                                              green, blue, 0xFF, 0, 4, arg13,
                                              arg14)) != NULL) {
                func_10022EC0(data->light + 1, &lightParent, sizeof(lightParent));
            }
        }
        {
            Game12DAB0ParticleDescriptor sparkDescriptor;
            Game12DAB0SparkState spark;

            spark.state = 0;
            spark.field00 = 0.0f;
            spark.field04 = 0.0f;
            spark.field08 = spark.field0C = 10.250001f;
            spark.field10 = spark.field14 = 2.7500002f;
            spark.parent = beam;
            spark.angle18 = func_150ADA68() * 6.2831855f;
            spark.angle1C = func_150ADA68() * 6.2831855f;
            spark.speed20 = func_150ADA68() * 0.59999996f + -0.29999998f;
            spark.speed24 = func_150ADA68() * 0.59999996f + -0.29999998f;
            sparkDescriptor.texture = 0x2B;
            sparkDescriptor.modes = 0x3303;
            sparkDescriptor.geometrySet = 0x200005;
            sparkDescriptor.lifetime = lifetime;
            sparkDescriptor.geometryClear = 0;
            sparkDescriptor.frame = 0;
            sparkDescriptor.frameSpeed = 0;
            sparkDescriptor.color14[0] = 0xFF;
            sparkDescriptor.color14[1] = 0xFF;
            sparkDescriptor.color14[2] = 0xFF;
            sparkDescriptor.color14[3] = 0xFF;
            sparkDescriptor.color18[0] = red;
            sparkDescriptor.color18[1] = green;
            sparkDescriptor.color18[2] = blue;
            sparkDescriptor.color18[3] = 0xFF;
            sparkDescriptor.intensity = 0xFF;
            sparkDescriptor.halfHeight = 0.0f;
            sparkDescriptor.halfWidth = 0.0f;
            sparkDescriptor.position[0] = 0.0f;
            sparkDescriptor.position[1] = 0.0f;
            sparkDescriptor.position[2] = 0.0f;
            sparkDescriptor.offset[0] = 0.0f;
            sparkDescriptor.offset[1] = 0.0f;
            sparkDescriptor.offset[2] = 0.0f;
            sparkDescriptor.velocity[0] = 0.0f;
            sparkDescriptor.velocity[1] = 0.0f;
            sparkDescriptor.velocity[2] = 0.0f;
            sparkDescriptor.gravity = 0.0f;
            sparkDescriptor.fadeTime = 1;
            sparkDescriptor.fadeRate = 0xFF;
            sparkDescriptor.field22 = 1;
            sparkDescriptor.field24 = 1.0f;
            sparkDescriptor.flags = (hasLifetime ? 1 : 0) | ((func_150ADA20() & 1) ? 0x40 : 0) |
                                      ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000;
            sparkDescriptor.field60 = 6;
            sparkDescriptor.field61 = 6;
            sparkDescriptor.updateCallback = 0xB;
            sparkDescriptor.expiredCallback = -1;
            sparkDescriptor.drawCallback = 0;
            sparkDescriptor.callbackSet = 1;
            if ((data->spark = func_15130374(&sparkDescriptor, 1, sizeof(Game12DAB0SparkState),
                                             arg13, arg14)) != NULL) {
                func_10022EC0(&data->spark->state, &spark, sizeof(Game12DAB0SparkState));
            }
        }
        {
            Game12DAB0RingParameters ring;
            Game12DAB0Descriptor ringDescriptor;
            Game12DAB0Link ringLink;

            ringLink.parent = beam;
            ringLink.state = 0;
            ringDescriptor.texture = 3;
            ringDescriptor.callbackSet = 3;
            ringDescriptor.modes = 0x3403;
            ringDescriptor.lifetime = lifetime;
            ringDescriptor.frame = 0;
            ringDescriptor.frameSpeed = 0;
            ringDescriptor.colors[0] = red;
            ringDescriptor.colors[1] = green;
            ringDescriptor.colors[2] = blue;
            ringDescriptor.colors[3] = 0xFF;
            ringDescriptor.width = 100.0f;
            ringDescriptor.height = 100.0f;
            ringDescriptor.position.x = 0.0f;
            ringDescriptor.position.y = 0.0f;
            ringDescriptor.position.z = 0.0f;
            ringDescriptor.direction.x = 0.0f;
            ringDescriptor.direction.y = 0.0f;
            ringDescriptor.direction.z = 500.0f;
            ringDescriptor.scales[0] = 1.0f;
            ringDescriptor.scales[1] = 1.0f;
            ringDescriptor.scales[2] = 1.0f;
            ringDescriptor.flags = (hasLifetime ? 1 : 0) | 0x2 | 0x10 | 0x2000 | 0x20000 |
                                     0x40000 | 0x80000 | 0x400000;
            ringDescriptor.channels[1] = 0xFF;
            ringDescriptor.channels[0] = 0xFF;
            ringDescriptor.channels[2] = 0;
            ringDescriptor.channels[3] = 6;
            ring.values[3] = 0.0f;
            ring.values[2] = 0.0f;
            ring.values[7] = 0.0f;
            ring.colors[0] = 0;
            ring.colors[1] = 0;
            ring.colors[2] = 0;
            ring.colors[3] = 0;
            ring.multiplier = 1.0f;
            ring.state = 1;
            ring.values[1] = 60.000004f;
            ring.values[0] = 60.000004f;
            ring.values[4] = 0.5f;
            ring.values[5] = 0.5f;
            ring.values[6] = 0.3f;
            ring.values[8] = 0.000001f;
            if ((data->ring = (Game12DAB0Ring *)func_151407D0(&ring, 0x68, &ringDescriptor, 0,
                                                              0, 0, 0, 0, arg13, arg14)) != NULL) {
                func_10022EC0(&data->ring->link, &ringLink, sizeof(Game12DAB0Link));
            }
        }
        {
            Game12DAB0ParticleDescriptor puffDescriptor;
            Game12DAB0Link puffLink;

            puffLink.state = 0;
            puffLink.parent = beam;
            puffDescriptor.texture = 0x15;
            puffDescriptor.modes = 0x3203;
            puffDescriptor.geometrySet = 0x200005;
            puffDescriptor.lifetime = lifetime;
            puffDescriptor.geometryClear = 0;
            puffDescriptor.frame = 0;
            puffDescriptor.frameSpeed = 0;
            puffDescriptor.color14[0] = 0xFF;
            puffDescriptor.color14[1] = 0xFF;
            puffDescriptor.color14[2] = 0xFF;
            puffDescriptor.color14[3] = 0xFF;
            puffDescriptor.color18[0] = red;
            puffDescriptor.color18[1] = green;
            puffDescriptor.color18[2] = blue;
            puffDescriptor.color18[3] = 0xFF;
            puffDescriptor.intensity = 0xFF;
            puffDescriptor.halfHeight = 125.0f;
            puffDescriptor.halfWidth = 125.0f;
            puffDescriptor.position[0] = 0.0f;
            puffDescriptor.position[1] = 0.0f;
            puffDescriptor.position[2] = 0.0f;
            puffDescriptor.offset[0] = 0.0f;
            puffDescriptor.offset[1] = 0.0f;
            puffDescriptor.offset[2] = 0.0f;
            puffDescriptor.velocity[0] = 0.0f;
            puffDescriptor.velocity[1] = 0.0f;
            puffDescriptor.velocity[2] = 0.0f;
            puffDescriptor.gravity = 0.0f;
            puffDescriptor.fadeTime = 1;
            puffDescriptor.fadeRate = 0xFF;
            puffDescriptor.field22 = 1;
            puffDescriptor.field24 = 1.0f;
            puffDescriptor.flags = (hasLifetime ? 1 : 0) | ((func_150ADA20() & 1) ? 0x40 : 0) |
                                     ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000;
            puffDescriptor.field60 = 6;
            puffDescriptor.field61 = 6;
            puffDescriptor.updateCallback = -1;
            puffDescriptor.expiredCallback = -1;
            puffDescriptor.drawCallback = 1;
            puffDescriptor.callbackSet = 5;
            if ((data->puff = func_15130374(&puffDescriptor, 1, sizeof(Game12DAB0Link), arg13,
                                            arg14)) != NULL) {
                func_10022EC0(&data->puff->link, &puffLink, sizeof(Game12DAB0Link));
            }
        }
    }
    return beam;
}

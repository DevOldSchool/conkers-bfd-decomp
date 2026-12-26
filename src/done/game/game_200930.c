#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_200930.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct Game200930ResourceSlots {
    s32 entries[4];
} Game200930ResourceSlots;

void memory_set_tag(void *, s32);

u16 func_10010E78(s32, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_150ADA68(void);
void *func_15102920(f32, u8, void *, f32 *, s16, u8, u8, s32, u8, s32);
void * func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void func_15145974(void *, f32 *, f32 *);
s32 func_15145C90(s32);

void func_15152B38(void *, u8, s32);
s32 D_1000EC24(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

typedef struct Game200930TransformPacket {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    Vec3f rotation;
    f32 scale[3];
    Vec3i position;
    f32 velocity[3];
    Vec3f spin;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    u8 callbackSet;
    u8 pad59[3];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 field64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 field67;
    u8 matrixCallback;
    u8 pad69;
    u8 field6A;
    u8 pad6B;
    void *owner;
    u8 owner_type;
    u8 pad71;
    s16 fadeTime;
    s16 fadeRate;
} Game200930TransformPacket;

typedef struct Game200930SurfacePoints {
    s16 words[9];
} Game200930SurfacePoints;
typedef struct Game200930Emitter {
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    u16 kind;
    u8 field42;
    u8 field43;
    u8 field44;
    u8 colorBase[4];
    u8 colorRange[4];
    u8 fadeBase[4];
    u8 fadeRange[4];
    u8 field55;
    u8 field56;
    u8 field57;
    u8 field58;
    u8 unk_59[3];
    s32 flags;
    s32 mode;
    s16 duration;
    s16 period;
    s16 repeat;
    u8 field6A;
    u8 unk_6B;
    f32 scale;
    s8 field70;
    s8 field71;
    s8 field72;
    s8 field73;
} Game200930Emitter;
typedef struct Game200930ImpactMotion {
    s16 timer;
    u8 pad2[2];
    f32 angle;
    f32 rate;
    f32 amplitude;
} Game200930ImpactMotion;

typedef struct Game200930ImpactEffect {
    u8 unk_0[0x170];
    Game200930ImpactMotion motion;
} Game200930ImpactEffect;

void func_151D3480(f32 *arg0, f32 *arg1, void *arg2, u8 arg3, u8 arg4, s32 group) {
    Vec3f position;
    Game200930SurfacePoints surface;
    u8 hasSurface;
    s32 surfaceKind;
    u8 material;
    s32 impactKind;
    s32 scatter;

    if (arg3 >= 6) {
        return;
    }
    switch (arg3) {
    case 4:
        impactKind = 0xC;
        break;
    case 2:
        impactKind = 0x57;
        break;
    case 3:
        impactKind = 0x58;
        break;
    case 0:
        impactKind = 0x34;
        break;
    case 1:
        impactKind = 0x4D;
        break;
    case 5:
    default:
        impactKind = 0;
        break;
    }
    if (arg2 == 0) {
        void *hitObject;
        f32 hitDistance;

        if (func_150AC9C0(arg0[0] - arg1[0], arg0[1] - arg1[1], arg0[2] - arg1[2], arg1[0], arg1[1], arg1[2], &hitObject, &surface.words[0], &position.x, &position.y, &position.z, &hitDistance, &surfaceKind, 0, 0.0f) != 0) {
            hasSurface = 1;
        } else {
            hasSurface = 0;
            surfaceKind = -1;
        }
    } else {
        surfaceKind = -1;
        position = *(Vec3f *)arg0;
        surface = *(Game200930SurfacePoints *)arg2;
        hasSurface = 1;
    }
    material = func_15145C90(surfaceKind);
    if ((func_150ADA20() & 1) || (material == 0)) {
        scatter = 1;
    } else {
        scatter = 0;
    }
    if (arg3 == 1) {
        s32 sound;

        if (scatter != 0) {
            sound = (func_150ADA20() % 3U) + 0x459;
            if (gViewLastIndex == 0) {
                func_1000FA64(sound, (s16)arg0[0], (s16)arg0[1], (s16)arg0[2], 0x4000, 0x4B0, 0x320, D_1000EC24, 0x28, 0, 0, 0);
                sound = 0x106;
            }
        } else {
            sound = 0xB0;
        }
        func_10010E78(0, sound, 0x6590U, (s16)((func_150ADA20() % 500U) - 0xFA), 0, 0, (s32)arg0[0], (s32)arg0[1], (s32)arg0[2], 0x1F4, 0x320);
    }
    if (func_150ADA68() < D_800DCA24) {
        Game200930Emitter emitter;
        s32 detail;

        detail = D_800DCA20;
        emitter.countBase = 5 >> detail;
        emitter.countRange = 4 >> detail;
        emitter.position = *(Vec3f *)arg0;
        emitter.sizeBase = 8.25f;
        emitter.sizeRange = 5.8599997f;
        emitter.spreadBase = 0;
        emitter.spreadRange = 0;
        emitter.speedBase = 7.0f;
        emitter.speedRange = 16.0f;
        emitter.yawBase = 0;
        emitter.yawRange = 0xFF;
        emitter.pitchBase = -0x3D;
        emitter.pitchRange = 0x50;
        emitter.burstBase = 3;
        emitter.burstRange = 1;
        emitter.lifeBase = 0xC;
        emitter.lifeRange = 0xA;
        emitter.kind = 1;
        emitter.field42 = 4;
        emitter.field43 = 2;
        emitter.field44 = 3;
        emitter.colorBase[0] = 0xFF;
        emitter.colorBase[1] = 0xFF;
        emitter.colorBase[2] = 0xFF;
        emitter.colorBase[3] = 0xFF;
        emitter.colorRange[0] = 0;
        emitter.colorRange[1] = 0;
        emitter.colorRange[2] = 0;
        emitter.colorRange[3] = 0;
        emitter.fadeBase[0] = 0xFF;
        emitter.fadeBase[1] = 0xFF;
        emitter.fadeBase[2] = 0xFF;
        emitter.fadeBase[3] = 0xFF;
        emitter.fadeRange[0] = 0;
        emitter.fadeRange[1] = 0;
        emitter.fadeRange[2] = 0;
        emitter.fadeRange[3] = 0;
        emitter.field55 = 0xFF;
        emitter.field56 = 0;
        emitter.field57 = 1;
        emitter.field58 = 0x24;
        emitter.flags = 0x200005;
        emitter.mode = 0x60600;
        emitter.duration = 0xA;
        emitter.period = 0x19;
        emitter.repeat = 1;
        emitter.field6A = 0;
        emitter.scale = 1.0f;
        emitter.field70 = -1;
        emitter.field71 = 0;
        emitter.field72 = -1;
        emitter.field73 = -1;
        func_15152B38(&emitter, arg4, group);
    }
    if ((impactKind != 0) && (gViewLastIndex < 2)) {
        Game200930TransformPacket packet;

        packet.position = *(Vec3i *)arg0;
        func_15145974(arg1, &packet.rotation.y, &packet.rotation.x);
        packet.field00 = 1.0f;
        packet.field04 = 1.0f;
        packet.field08 = packet.field0C = 0.65f;
        packet.rotation.z = 0;
        packet.scale[0] = 1.0f;
        packet.scale[1] = 1.0f;
        packet.scale[2] = 1.0f;
        packet.field56 = impactKind;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.groundCallback = 0;
        packet.field64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.field67 = 0;
        packet.matrixCallback = 2;
        packet.field6A = 0;
        packet.owner = NULL;
        packet.owner_type = 0;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        if (scatter != 0) {
            Vec3f normal;
            f32 sp80;
            f32 sp7C;
            f32 speed;

            if (vector_normalize(arg1, &normal.x, &sp80, &sp7C) != 0) {
                speed = (func_150ADA68() * 12.0f) + 3.0f;
                packet.timer = (func_150ADA20() % 11U) + 0x1E;
                packet.velocity[0] = -normal.x * speed;
                packet.velocity[1] = -normal.y * speed;
                packet.velocity[2] = -normal.z * speed;
                packet.spin.x = ((func_150ADA68() * 203280.0f) + -101640.0f) * 0.0001f;
                packet.spin.y = ((func_150ADA68() * 203280.0f) + -101640.0f) * 0.0001f;
                packet.spin.z = ((func_150ADA68() * 203280.0f) + -101640.0f) * 0.0001f;
                packet.gravity = ((func_150ADA68() * 449.0f) + -744.0f) * 0.001f;
                packet.flags = 0x39E8;
                packet.updateCallback = 8;
                func_15132A4C(&packet, 3, 0xFF, 0, arg4, group);
            }
        } else {
            Game200930ImpactMotion aux;
            Game200930ImpactEffect *effect;

            aux.timer = (func_150ADA20() & 0xF) + 0x14;
            aux.angle = 0;
            aux.rate = ((func_150ADA68() * 10000.0f) + 10000.0f) * 0.0001f;
            aux.amplitude = ((func_150ADA68() * 21000.0f) + 4000.0f) * 0.0001f;
            packet.timer = 0x12C;
            packet.velocity[0] = 0;
            packet.velocity[1] = 0;
            packet.velocity[2] = 0;
            packet.spin = packet.rotation;
            packet.flags = 0x3980;
            packet.updateCallback = 0xC;
            packet.gravity = 0;
            effect = func_15132A4C(&packet, 3, 0xFF, 0x10, arg4, group);
            if (effect != NULL) {
                memcpy(&effect->motion, &aux, sizeof(aux));
            }
        }
    }
    if ((hasSurface != 0) && (material != 0)) {
        func_15102920((func_150ADA68() * 20.0f) + 15.0f, 0xFF, &surface.words[0], &position.x, 0x12C, 1, 1, 0, arg4, group);
    }
}

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_151D3D50(u8 *arg0) {
    typedef struct {
        s16 timer;
        u8 pad2[2];
        f32 angle;
        f32 rate;
        f32 amplitude;
    } Game200930Swing;
    Game200930Swing *temp_v0;

    temp_v0 = (Game200930Swing *)((ModelEffect *)arg0 + 1);
    if (temp_v0->timer > 0) {
        temp_v0->angle += temp_v0->rate * gFrameTimeStep;
        temp_v0->angle = math_wrap_two_pi(temp_v0->angle);
        ((ModelEffect *)arg0)->rotation.y = ((ModelEffect *)arg0)->rotationSpeed.y + (func_15047D60(temp_v0->angle) * temp_v0->amplitude);
        temp_v0->timer = (s16) (temp_v0->timer - gFrameTicks);
    } else {
        ((ModelEffect *)arg0)->rotation = ((ModelEffect *)arg0)->rotationSpeed;
    }
    return 1;
}
/* Call context: func_15143134: unique active project prototype */
void func_15143134(const f32 *, f32 *, s32);

void func_151D3E04(struct127 *arg0, Vec3f *arg1, f32 *arg2, u8 arg3, f32 arg4) {
    f32 (*jointMatrices)[4][4];

    jointMatrices = arg0->jointMatrices;
    if (jointMatrices != NULL) {
        func_15143134(arg2, (f32 *)arg1, (s32)jointMatrices[arg3]);
        return;
    }
    arg1->x = arg0->x_position;
    arg1->y = (arg0->y_position + arg4);
    arg1->z = arg0->z_position;
}
void func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

void func_151D3E6C(struct127 *arg0, Vec3f *arg1, Vec3f *arg2, s32 arg3) {
    f32 x;
    f32 y;
    f32 z;

    x = (arg1->x + arg2->x) * 0.5f;
    y = (arg1->y + arg2->y) * 0.5f;
    z = (arg1->z + arg2->z) * 0.5f;
    {
        s32 index = arg0 - gActors;
        u16 moveAngle;

        if (arg0->extension != NULL) {
            moveAngle = arg0->moveAngle - arg0->extension->aimYawOffset;
        } else {
            moveAngle = arg0->moveAngle;
        }
        func_1505D1C4(x, y, z, arg3, index, moveAngle, 0, 0);
    }
}

void func_151D3F14(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (func_150ADA20() % 3U) + 4;
    particle.callbackSet = 0;
    position.x = (s32)arg0->x;
    position.y = (s32)arg0->y;
    position.z = (s32)arg0->z;
    light_effect_create(&particle, &position.x,
                   (func_150ADA20() % 13U) + 0x14,
                   0xFF, 0xE8, 0xAB, 0xFF, 0, 0, arg1, group);
}
void func_151D3FF4(f32 *arg0, u8 arg1, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (func_150ADA20() % 11U) + 0x14;
    particle.callbackSet = 0;
    position.x = (s32)arg0[0];
    position.y = (s32)arg0[1];
    position.z = (s32)arg0[2];
    light_effect_create(&particle, &position.x,
                   (func_150ADA20() % 24U) + 0x22,
                   0xFF, 0xA1, 0xA2, 0xFF, 0, 0, arg1, group);
}
f32 math_atan2(f32, f32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

void func_151D40D4(Vec3f *arg0, Vec3f *arg1, struct127 *arg2, void *actor,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    u16 angle;
    Vec3f point;
    s16 height;

    if (arg1 != NULL) {
        angle = math_atan2(arg1->x, arg1->z) * 10430.378f;
        angle = (angle - 0x4000) | 1;
        point.x = arg0->x + arg1->x * -90.0f;
        point.y = arg0->y + arg1->y * -90.0f;
        point.z = arg0->z + arg1->z * -90.0f;
    } else {
        point = *arg0;
        if (actor != NULL) {
            func_1507C3E0(actor, &height, NULL, NULL);
            point.y += height >> 1;
        }
        angle = 0;
    }
    func_1505D1C4(arg0->x, arg0->y, arg0->z, arg5, arg2 - gActors, angle, arg7, (s32)&point);
    func_1505D1C4(arg0->x, arg0->y, arg0->z, arg6, arg2 - gActors, angle, arg7, (s32)&point);
}

f32 math_atan2(f32, f32);

void func_151D42E8(Vec3f *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 f;
    u16 var_v0;

    if (arg1 != 0) {
        f = math_atan2(((Vec3f *)arg1)->x, ((Vec3f *)arg1)->z);
        var_v0 = (u16)(f * 10430.378f) - 0x4000 | 1;
    } else {
        var_v0 = 0;
    }
    func_1505D1C4(arg0->x, arg0->y, arg0->z, arg4,
                  (arg2 - (s32)gActors) / 0x32C, var_v0, 0, 0);
}
void func_1503F404(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_150ADA68(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_151D4408(void *arg0, Vec3f *arg1, s32 arg2, struct127 *owner,
                   f32 arg4, s32 arg5, s32 group) {
    f32 random;
    Game200930TransformPacket packet;
    f32 speed;

    {
    f32 first[3];
    f32 second[3];
    func_1503F404(arg2, (s32)&first[0], (s32)&first[1], (s32)&first[2],
                  (s32)&packet.rotation.x, (s32)&packet.rotation.y,
                  (s32)&packet.rotation.z, (s32)&second[0],
                  (s32)&second[1], (s32)&second[2]);
    packet.rotation.x += 180.0f;
    }
    random = func_150ADA68();
    packet.field00 = 1.0f;
    packet.field04 = 1.0f;
    packet.field0C = 0.042000003f * arg4;
    packet.field08 = packet.field0C;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.position = *(Vec3i *)arg0;
    speed = ((random * 105.0f) + 199.0f) * 0.001f;
    packet.velocity[0] = arg1->x * speed;
    packet.velocity[1] = arg1->y * speed;
    packet.velocity[2] = arg1->z * speed;
    packet.spin.x = ((func_150ADA68() * 6378.0f) + -3189.0f) * 0.001f;
    packet.spin.y = 0.0f;
    packet.spin.z = ((func_150ADA68() * 6378.0f) + -3189.0f) * 0.001f;
    packet.gravity = ((func_150ADA68() * 320.0f) + -707.0f) * 0.001f;
    packet.flags = 0x29E8;
    packet.timer = (func_150ADA20() & 7) + 0x1C;
    packet.field56 = 0x25;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = 0xFF;
    packet.updateCallback = 8;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.field64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.field67 = 0;
    packet.matrixCallback = 2;
    packet.field6A = 1;
    packet.owner = owner;
    packet.owner_type = owner->unique_id;
    packet.fadeTime = 6;
    packet.fadeRate = 0x2A;
    func_15132A4C(&packet, 3, 0xFF, 0, ((u8 *)&arg5)[3], group);
}

void func_151D4668(struct127 *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = arg0->unique_id;
    func_151494E0(&sp, 0x3C);
}
void *memcpy(void *, const void *, u32);

/* This unit's complete .data section, 0x8008FC70-0x8008FC9C plus end-of-object
 * padding to 0x8008FCA0. game_12CCF0 also reads the first entries of
 * D_8008FC8C and D_8008FC94.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef void (*Game200930Callback)(struct127 *, s16, void *);
void func_151C6974(s32, s32, s32);
void func_151C69A0(s32, s32, s32);
void func_150FE794(s32, s32, s32);
void func_150FE248(s32, s32, s32);
void func_150FFBDC(void *, s32, s32);
void func_150FEBC8(void *, s32, s32);
void func_150FEFD0(void *, s16, void *);

void (*D_8008FC70[])(struct127 *, s16, void *) = {
    (Game200930Callback)func_151C6974,
    (Game200930Callback)func_151C69A0,
    (Game200930Callback)func_150FE794,
    (Game200930Callback)func_150FE248,
    (Game200930Callback)func_150FFBDC,
    (Game200930Callback)func_150FEBC8,
    func_150FEFD0,
};
s32 D_8008FC8C[] = { (s32)&D_800A2130, (s32)&D_800A19E0 };
u8 *D_8008FC94[] = { &D_80088BB0, &D_80088B10 };

typedef struct Game200930SpawnPacket {
    struct127 *owner;
    u8 type;
    u8 pad5;
    s16 variant;
    u8 subtype;
    u8 pad9[3];
    f32 value;
    u8 flags;
    u8 pad11[3];
    s32 callback_data[3];
} Game200930SpawnPacket;

void func_151D469C(struct127 *owner, u8 subtype, s16 initialTimer, u8 arg3, s32 group) {
    Game200930SpawnPacket packet;
    TimedEffect *result;

    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.subtype = subtype;
    packet.value = 0.0f;
    packet.variant = -1;
    packet.flags = 0;
    if (subtype == 6) {
        packet.variant = 0x82;
    }
    if ((owner->jointMatrices != NULL) &&
        ((owner->hiddenViews & 0xF) != 0xF)) {
        D_8008FC70[subtype](owner, packet.variant, packet.callback_data);
        packet.flags |= 1;
    }
    result = timer_callback_object_create(initialTimer, -1, 0x41, -1, 1, 0x35, 0x20, arg3, group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0x20U);
    }
}

typedef struct Game200930TrailDescriptor {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha;
    u8 intensity;
    s8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    u32 flags;
    u8 pad5C[0x4];
    s8 field60;
    s8 field61;
    s8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    s8 callbackSet;
    u8 pad66[0xA];
} Game200930TrailDescriptor;

typedef struct Game200930TrailAux {
    s8 field0, field1, field2, field3;
    f32 field4, field8, fieldC;
} Game200930TrailAux;

typedef struct Game200930TrailEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D;
    s16 unk_E;
    u8 unk_10[0x18];
    Game200930SpawnPacket packet;
} Game200930TrailEmitter;

typedef struct Game200930TrailEffect {
    u8 unk_0[0xA8];
    Game200930TrailAux aux;
} Game200930TrailEffect;

void func_151D4794(Game200930TrailEmitter *arg0) {
    Game200930SpawnPacket *state;
    struct127 *owner;
    Vec3f old;
    u8 active;
    Vec3f delta;
    Game200930TrailDescriptor packet;

    owner = (struct127 *)arg0->packet.owner;
    old = *(Vec3f *)arg0->packet.callback_data;
    state = &arg0->packet;
    active = arg0->packet.flags & 1;
    if (owner->interaction_state == 0 || owner->unique_id != state->type) {
        arg0->unk_E = -1;
        return;
    }
    if (owner->jointMatrices != NULL && (owner->hiddenViews & 0xF) != 0xF) {
        D_8008FC70[state->subtype](owner, state->variant, state->callback_data);
        state->flags |= 1;
    }
    if (active == 0) {
        return;
    }
    delta.x = ((f32 *)state->callback_data)[0] - old.x;
    delta.y = ((f32 *)state->callback_data)[1] - old.y;
    delta.z = ((f32 *)state->callback_data)[2] - old.z;
    if (vector_length(&delta) > 5.0f) {
        return;
    }
    state->value += (0.2f + func_150ADA68() * 0.209f) * gFrameTimeStep;
    if (state->value > 1.0f) {
        Game200930TrailAux tail;

        tail.fieldC = 0.915686f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x46;
        packet.fadeRate = 3;
        packet.flags = 0x90DE07;
        packet.field60 = 8;
        packet.field61 = 6;
        packet.updateCallback = 0x20;
        packet.expiredCallback = -1;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.field22 = 0x46;
        packet.red = 0xDD;
        packet.green = 0xD3;
        packet.blue = 0xCD;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x57;
        packet.green2 = 0x55;
        packet.blue2 = 0x5A;
        packet.intensity = 0xFF;
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        packet.field24 = 1.02555f;
        do {
            Game200930TrailEffect *result;

            {
                f32 t = func_150ADA68();
                packet.positionX = delta.x * t + old.x;
                packet.positionY = delta.y * t + old.y;
                packet.positionZ = delta.z * t + old.z;
            }
            packet.velocityX = delta.x * gFrameTimeStepInverse * 0.298f;
            packet.velocityY = delta.y * gFrameTimeStepInverse * 0.298f;
            packet.velocityZ = delta.z * gFrameTimeStepInverse * 0.298f;
            tail.field0 = func_150ADA20() & 0xFF;
            tail.field1 = func_150ADA20() & 0xFF;
            tail.field2 = func_150ADA20() % 5 + 4;
            tail.field3 = func_150ADA20() % 5 + 4;
            tail.field4 = func_150ADA68() * 6.0f;
            tail.field8 = func_150ADA68() * 6.0f;
            packet.gravity = func_150ADA68() * 0.18f + 0.13000001f;
            packet.flags &= ~0xC0;
            packet.flags |= ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0);
            packet.alpha = func_150ADA20() % 61 + 0x3C;
            packet.timer = func_150ADA20() % 11 + 0x46;
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 40.0f + 40.0f;
            result = func_15130280(&packet, 1, NULL, 0x10, arg0->unk_C, arg0->group);
            if (result != NULL) {
                memcpy(&result->aux, &tail, 0x10);
            }
            state->value -= 1.0f;
        } while (state->value > 1.0f);
    }
}

void func_15149514(s32, u8, s32, s32, s32);

void func_151D4C38(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game200930SpawnPacket *p = (Game200930SpawnPacket *)(arg0 + 1);

    if (arg2 == 0x3C) {
        if ((arg1->subject.address == (s32)p->owner) || (arg1->unk_04.key == p->type)) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 4) {
        if ((arg1->subject.address == (s32)p->owner) || (arg1->unk_04.key == p->type)) {
            u8 *flags = &p->flags;
            *flags = *flags & 0xFFFE;
        }
    } else {
        func_15149514((s32)arg1, arg2, (s32)p, (s32)&p->type, (s32)arg0);
    }
}
void func_15131828(s32, s32, s32, s32);
void func_15131958(void *, f32, s32);

s32 func_151D4D04(s32 arg0, s32 arg1) {
    SpriteSway *sp20;
    SpriteSway *temp_a2;

    temp_a2 = (SpriteSway *)((SpriteEffect *)arg0 + 1);
    sp20 = temp_a2;
    func_15131828(arg0, (s32)((SpriteSway *)((SpriteEffect *)arg0 + 1))->speed, (s32)temp_a2, (s32)((SpriteSway *)((SpriteEffect *)arg0 + 1))->phaseStep);
    func_15131958(&((SpriteEffect *)arg0)->velocity, temp_a2->damping,
                  (s32)temp_a2);
    return 1;
}
/* Call context: func_151D469C: unique active project prototype */
void func_151D469C(struct127 *, u8, s16, u8, s32);

void func_151D4D58(struct127 *owner) {
    func_151D469C(owner, 0, 0x50, 0xFF, 1);
    func_151D469C(owner, 1, 0x50, 0xFF, 1);
}
void func_1507DE4C(void *);
void func_15137610(void *, void *, void *, s32, u8, s32);
s32 func_1505D024(void *, s32, s32, s32);
void func_15138C80(void *, u8, s32);
struct Game1C2050Owner;
struct Game1EF500EmitterVector;
void func_151C2050(struct Game1C2050Owner *, struct Game1EF500EmitterVector *, struct Game1EF500EmitterVector *, s32, f32);

void func_151D4DAC(void *actor, s32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5, s32 arg6, s32 arg7, s32 group) {
    s32 sp24;
    s32 temp_v0_3;

    if ((((struct127 *)actor)->id == 9) || (((struct127 *)actor)->id == 0xF) || (((struct127 *)actor)->id == 0x10) || (((struct127 *)actor)->id == 0x12) || (((struct127 *)actor)->id == 0x17) || (((struct127 *)actor)->id == 0x1B) || (((struct127 *)actor)->id == 0x1E) || (((struct127 *)actor)->id == 0x28) || (((struct127 *)actor)->id == 0x29) || (((struct127 *)actor)->id == 0x2A) || (((struct127 *)actor)->id == 0x2B) || (((struct127 *)actor)->id == 0x2C) || (((struct127 *)actor)->id == 0x2E) || (((struct127 *)actor)->id == 0x38) || (((struct127 *)actor)->id == 0x41) || (((struct127 *)actor)->id == 0x42) || (((struct127 *)actor)->id == 0x4B) || (((struct127 *)actor)->id == 0x46) || (((struct127 *)actor)->id == 0x47) || (((struct127 *)actor)->id == 0x49) || (((struct127 *)actor)->id == 0x4A) || (((struct127 *)actor)->id == 0x4C) || (((struct127 *)actor)->id == 0x4D) || (((struct127 *)actor)->id == 0x4E) || (((struct127 *)actor)->id == 0x4F) || (((struct127 *)actor)->id == 0x52) || (((struct127 *)actor)->id == 0x5D) || (((struct127 *)actor)->id == 0x60) || (((struct127 *)actor)->id == 0x61) || (((struct127 *)actor)->id == 0x66) || (((struct127 *)actor)->id == 0x67) || (((struct127 *)actor)->id == 0x70) || (((struct127 *)actor)->id == 0x73) || (((struct127 *)actor)->id == 0x77) || (((struct127 *)actor)->id == 0x7B) || (((struct127 *)actor)->id == 0x89) || (((struct127 *)actor)->id == 0x8C) || (((struct127 *)actor)->id == 0x8E) || (((struct127 *)actor)->id == 0x8F) || (((struct127 *)actor)->id == 0x91) || (((struct127 *)actor)->id == 0x9E) || (((struct127 *)actor)->id == 0xA6) || (((struct127 *)actor)->id == 0xAB) || (((struct127 *)actor)->id == 0xAC) || (((struct127 *)actor)->id == 0xB2) || (((struct127 *)actor)->id == 0xB4) || (((struct127 *)actor)->id == 0x5B)) {
        func_151C2050(arg1, arg2, arg6, 9,
                      arg4 != 0 ? ((Game1F1F60Hit *)arg4)->dist : 0.0f);
    }
    if (((struct127 *)actor)->health == 0) {
        sp24 = 1;
    } else {
        sp24 = 0;
    }
    arg5 = arg5 | 0x60000;
    if ((arg4 != 0) && (((Game1F1F60Hit *)arg4)->type == 3) && (((Game1F1F60Hit *)arg4)->field_58 == 0xA)) {
        if ((s32)((struct127 *)actor)->health >= 3) {
            ((struct127 *)actor)->health--;
        } else {
            ((struct127 *)actor)->health = 0U;
            func_1507DE4C(actor);
            func_15138C80(actor, 0xFF, 1);
            arg5 = 0x100020;
        }
    }
    func_15137610(actor, arg2, arg3, arg6, (s32)(u8)arg7, group);
    if (sp24 == 0) {
        temp_v0_3 = (u32) (math_atan2(((Vec3f *)arg6)->x, ((Vec3f *)arg6)->z) * 10430.378f) & 0xFFFF;
        func_1505D024(actor, arg5 | 0x80000, ((temp_v0_3 - 0x4000) | 1) & 0xFFFF, arg1 != 0 ? (arg1 - (s32)gActors) / 812 : -1);
    }
}

void func_151D5148(struct127 *arg0) {
    struct126 *extension;
    s16 temp_v1;

    extension = arg0->extension;
    temp_v1 = extension->gunBeforeReload;
    if (temp_v1 > 0) {
        extension->gunBeforeReload = (s16) (temp_v1 - 1);
        extension = arg0->extension;
    }
    extension->attackCount = (s16)(extension->attackCount + 1);
}
void func_151450B4(void *, void *, void *);

void func_151D5174(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4,
                   void *arg5, void *arg6, void **arg7, void **arg8, void *arg9) {
    if (((struct127 *)arg0)->jointMatrices != 0 && ((struct127 *)arg0)->extension != 0 &&
        (((struct127 *)arg0)->extension->aimState == 2 || ((struct127 *)arg0)->extension->computerControlled != 0)) {
        Vec3f *base;
        Vec3f first;
        Vec3f second;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 scale;

        base = &((struct127 *)arg0)->extension->viewOrigin;
        func_151450B4(arg2, arg3, &first);
        func_151450B4(&first, arg4, &second);
        if (arg9 != 0) {
            dx = ((Vec3f *)arg9)->x - base->x;
            dy = ((Vec3f *)arg9)->y - base->y;
            dz = ((Vec3f *)arg9)->z - base->z;
        } else {
            dx = ((Vec3f *)arg1)->x - base->x;
            dy = ((Vec3f *)arg1)->y - base->y;
            dz = ((Vec3f *)arg1)->z - base->z;
        }
        scale = (second.x * dx + second.y * dy + second.z * dz) /
                (second.x * ((struct127 *)arg0)->extension->viewDirection.x + second.y * ((struct127 *)arg0)->extension->viewDirection.y + second.z * ((struct127 *)arg0)->extension->viewDirection.z);
        ((Vec3f *)arg5)->x = base->x + scale * ((struct127 *)arg0)->extension->viewDirection.x;
        ((Vec3f *)arg5)->y = base->y + scale * ((struct127 *)arg0)->extension->viewDirection.y;
        ((Vec3f *)arg5)->z = base->z + scale * ((struct127 *)arg0)->extension->viewDirection.z;
        ((Vec3f *)arg6)->x = ((struct127 *)arg0)->extension->viewDirection.x;
        ((Vec3f *)arg6)->y = ((struct127 *)arg0)->extension->viewDirection.y;
        ((Vec3f *)arg6)->z = ((struct127 *)arg0)->extension->viewDirection.z;
        *arg7 = arg5;
        *arg8 = arg6;
    } else {
        *arg7 = 0;
        *arg8 = 0;
    }
}
void *func_15164F0C(u8, u8, void *, u8, s32);

typedef struct Game200930Spawn {
    Vec3f position;
    f32 value1;
    f32 value2;
    f32 value3;
} Game200930Spawn;

void func_151D5334(Vec3f *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4,
                   u8 arg5, s32 group) {
    s32 i;
    Game200930Spawn data;

    data.position = *arg0;
    data.value1 = arg1;
    data.value2 = arg2;
    data.value3 = arg3;
    for (i = 0; i < gViewLastIndex + 1; i++) {
        // RULE-EXCEPTION: value-neutral cast, the (s32) round trip keeps the copy on its own address (0x151D536C addiu t6,sp,0x3C) apart from the call's (0x151D537C addiu s1,sp,0x3C); plain &data scores 928, the cast on the copy target 728, (u32) also 0
        func_15164F0C(arg4, i, (void *)(s32)&data, arg5, group);
    }
}
u8 *func_151D8868(s8 *, s32, u8, s32);

typedef struct {
    s8 field0;
    u8 pad1;
    s16 field2;
    s8 field4;
    s8 field5;
    s8 field6;
    u8 pad7;
} Game200930EventDescriptor;

void func_151D5404(void *arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4,
                   s16 arg5, s32 arg6, s32 arg7) {
    struct {
        Game200930EventDescriptor descriptor;
        Game200930EventPayload payload;
        u32 pad54;
    } locals;
    u8 *temp_v0;
    s32 var_s0;

    locals.payload.position = *(Vec3f *)arg0;
    locals.payload.value1 = arg1;
    locals.payload.value2 = arg2;
    locals.descriptor.field0 = 1;
    locals.payload.value3 = arg3;
    locals.descriptor.field2 =
        (s16)((func_150ADA20() % (u32)(arg5 + 1)) + arg4);
    locals.descriptor.field4 = 0;
    locals.descriptor.field6 = 0;
    var_s0 = 0;
    if ((gViewLastIndex + 1) > 0) {
        do {
            locals.descriptor.field5 = 1 << var_s0;
            locals.payload.index = var_s0;
            temp_v0 = func_151D8868((s8 *)&locals.descriptor, 0x1C, 0xFF, 0);
            if (temp_v0 != 0) {
                memcpy(temp_v0 + 0x18, &locals.payload, 0x1CU);
            }
            var_s0 += 1;
        } while (gViewLastIndex >= var_s0);
    }
}
typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    s32 field08;
    s32 field0C;
    Vec3i position;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    s32 field34;
    s32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s8 field58;
    u8 pad59[3];
} Game200930Effect;

void func_1514FCE8(s16 *, u8, s32);

void func_151D5514(f32 *arg0, u8 arg1, s32 arg2) {
    Game200930Effect effect;

    effect.field00 = 0;
    effect.field02 = 0xFF;
    effect.field04 = -0x40;
    effect.field06 = 0x4A;
    effect.field08 = 9;
    effect.field0C = 3;
    effect.position = *(Vec3i *)arg0;
    effect.field1C = 323.0f;
    effect.field20 = 214.0f;
    effect.field24 = 203.0f;
    effect.field28 = 263.0f;
    effect.field34 = 7;
    effect.field38 = 3;
    effect.field4C = 0xF;
    effect.field4E = 0xF;
    effect.field50 = 0x64;
    effect.field52 = 0x64;
    effect.field54 = 0xC;
    effect.field56 = 0x14;
    effect.field58 = 0;
    effect.field2C = 677.0f;
    effect.field30 = 895.0f;
    effect.field3C = 45.0f;
    effect.field40 = 0.60200006f;
    effect.field44 = -1.7320001f;
    effect.field48 = 1.5120001f;
    func_1514FCE8(&effect.field00, arg1, arg2);
}
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
f32 func_150ADA68(void);
void func_151D5514(f32 *, u8, s32);

void func_151D5648(f32 *arg0, u8 arg1, s32 group) {
    u32 random;
    f32 random_float;
    u32 random_value;

    func_151D5514(arg0, arg1, group);
    func_151D3FF4(arg0, arg1, group);
    random_float = func_150ADA68();
    random = func_150ADA20();
    random_value = (random % 56U) + 0xC8;
    func_151541B8(arg0, (random_float * 4.0f) + 12.0f, 1.6409999f,
                  (f32)random_value, 0.0f, arg1, group);
}
void func_15145EA4(s32 *, s32 *, s32, s32);
void func_151D4408(void *, Vec3f *, s32, struct127 *, f32, s32, s32);

typedef struct Game200930RayLocals {
    Vec3f *second_ptr;
    Vec3f *first_ptr;
    s32 input[2];
    s32 transform;
    Vec3f first;
    Vec3f second;
} Game200930RayLocals;

void func_151D5714(struct127 *owner, s32 arg1, s32 arg2, u8 arg3,
                   f32 arg4, u8 arg5, s32 group) {
    Game200930RayLocals locals;

    {
        f32 (*transforms)[4][4] = owner->jointMatrices;

        if ((transforms == NULL) || ((owner->hiddenViews & 0xF) == 0xF)) {
            return;
        }
        locals.transform = (s32)transforms[arg3];
        locals.input[0] = arg1;
        locals.input[1] = arg2;
        locals.second_ptr = &locals.second;
        locals.first_ptr = &locals.first;
        func_15145EA4(locals.input, (s32 *)&locals.second_ptr, locals.transform, 2);
        locals.first.x -= locals.second.x;
        locals.first.y -= locals.second.y;
        locals.first.z -= locals.second.z;
    }
    func_151D4408(&locals.second, &locals.first, locals.transform, owner, arg4, arg5, group);
}
void func_151D5174(void *, void *, void *, void *, void *, void *, void *, void **, void **, void *);
void func_151D5A18(struct127 *, s32, void *, void *, void *, s32, u8);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void func_151D57F8(void *arg0, s32 arg1) {
    Vec3f position;
    Vec3f direction;
    Vec3f first;
    Vec3f second;
    Vec3f result_position;
    Vec3f result_direction;
    Vec3f *position_ptr;
    Vec3f *direction_ptr;

    func_151D5A18(arg0, (s32)&position, &direction, &first, &second,
                  D_8008FC8C[(u8)arg1], *D_8008FC94[(u8)arg1]);
    func_151D5174(arg0, &position, &direction, &first, &second,
                  &result_position, &result_direction, (void **)&position_ptr,
                  (void **)&direction_ptr, 0);
    ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->type = 1;
    if (position_ptr == 0) {
        position_ptr = &position;
    }
    if (direction_ptr == 0) {
        direction_ptr = &direction;
    }
    ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->hit.x = position_ptr->x + direction_ptr->x * 9999.0f;
    ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->hit.y = position_ptr->y + direction_ptr->y * 9999.0f;
    ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->hit.z = position_ptr->z + direction_ptr->z * 9999.0f;
    if (((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->type != 0) {
        Vec3f delta;
        f32 length;

        delta.x = ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->hit.x - position.x;
        delta.y = ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->hit.y - position.y;
        delta.z = ((Game1F1F60Hit *)((struct127 *)arg0)->extension->unk_B0)->hit.z - position.z;
        if (vector_normalize(&delta.x, &delta.x, &length, 0) != 0) {
            func_15081690(arg0, position.x, position.y, position.z,
                          delta.x, delta.y, delta.z,
                          ((struct127 *)arg0)->extension->unk_B0,
                          length * 1.01f, 0, 0, 0, -1, 0, 0);
        }
    }
    func_150636A4(arg0);
}

/* Call context: func_15145740: unique active project prototype */
/* Call context: func_15145EA4: unique active project prototype */
void func_15145740(void *, void *, void *, void *, f32);
void func_15145EA4(s32 *, s32 *, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151D5A18(struct127 *arg0, s32 arg1, void *arg2, void *arg3, void *arg4, s32 arg5, u8 arg6) {
    s32 sp44;
    s32 sp40;
    f32 directionX;
    f32 directionZ;

    func_15145740(arg0, arg2, arg3, arg4, 0.81100005f);
    if (arg0->jointMatrices != NULL) {
        sp40 = arg1;
        sp44 = arg5;
        func_15145EA4(&sp44, &sp40, (s32)&arg0->jointMatrices[arg6], 1);
    } else {
        f32 x;

        x = ((f32 *)arg2)[0];
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(((f32 *)arg2)[2])) {
            f32 z;
            f32 length;
            z = ((f32 *)arg2)[2];
            length = 1.0f / sqrtf((x * x) + (z * z));
            directionX = z * length;
            directionZ = -x * length;
        } else {
            directionX = 1.0f;
            directionZ = 0.0f;
        }
        ((f32 *)arg1)[0] = arg0->x_position + (34.0f * directionZ);
        ((f32 *)arg1)[1] = arg0->y_position + 49.0f;
        ((f32 *)arg1)[2] = arg0->z_position + (34.0f * directionX);
    }
}
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 func_151D5B6C(void *arg0, void *arg1, void *arg2, s8 arg3, s32 arg4) {
    s32 index;
    s32 result;
    struct127 *actor;

    result = -1;
    for (index = 0; index < 25; index = (index + 1) & 0xFF) {
        actor = &gActors[index];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->drawType == 3) {
            continue;
        }
        if (gLevel != LEVEL_W2_WARBOSS && actor->id == 0xFF) {
            continue;
        }
        if (actor == arg2) {
            continue;
        }
        if (!(actor->noShoveFlags & 0x40)) {
            continue;
        }
        if (arg3 != -1 && D_80086C90[arg3](actor, arg2, arg4) == 0) {
            continue;
        }
        {
            Vec3f position;
            Vec3f first;
            Vec3f second;
            f32 near_distance;
            f32 far_distance;
            f32 radius;
            s16 width;
            s16 depth;

            width = actor->hitRadius;
            depth = actor->hitHalfHeight;
            if (width < depth) {
                radius = depth;
            } else {
                radius = width;
            }
            position.x = actor->x_position;
            position.y = actor->y_position + actor->hitCenterY;
            position.z = actor->z_position;
            if (func_151452C4(arg0, arg1, &position, 2.0f * radius, &first, &second, &near_distance,
                              &far_distance) != 0) {
                result &= ~(1 << index);
            }
        }
    }
    return result;
}
s32 memory_alloc(s32, s32, s32, s32);

void func_151D5D60(void **arg0, s16 arg1, s32 arg2, void **arg3, u8 *arg4) {
    u8 fallback;

    if (arg4 == NULL) {
        arg4 = &fallback;
    }
    *arg4 = 0;
    if (arg0[arg1] == NULL) {
        arg0[arg1] = (void *)memory_alloc(arg2 * 2, 1, 2, 1);
        if (arg0[arg1] == NULL) {
            *arg3 = NULL;
            return;
        }
        *arg4 = 1;
    }
    *arg3 = (u8 *)arg0[arg1] + ((gFrameBufferIndex != 0) ? 0 : arg2);
}
void func_151D5E30(Game200930ResourceSlots *arg0) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (arg0->entries[i] != 0) {
            memory_set_tag((void *)arg0->entries[i], 3);
        }
    }
}

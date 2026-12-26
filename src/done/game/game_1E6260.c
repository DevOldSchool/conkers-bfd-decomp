#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1E6260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

/* Position and scale of the six effect sites.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800AA4E0[6] = {
    { 1993.0f, 367.0f, 7294.0f },
    { 1993.0f, 367.0f, 6183.0f },
    { 695.0f, 737.0f, -2.0f },
    { -453.0f, 737.0f, -2.0f },
    { -1860.0f, 737.0f, 1650.0f },
    { -1830.0f, 737.0f, 3017.0f },
};
const f32 D_800AA528[6] = { 1.0f, 1.0f, 2.0f, 2.0f, 2.0f, 2.0f };

void *memcpy(void *, const void *, u32);
f32 func_150ADA68(void);
void func_1510F800(s32);
void *func_1510FD20(s32, s32);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);

typedef struct Game1E6260Particle {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3];
    Vec3f position;
    f32 velocity[3];
    f32 rotationSpeedX, rotationSpeedY, rotationSpeedZ, gravity;
    s32 flags;
    s16 lifetime, kind;
    u8 callbackSet, unk_59[3];
    void *visibility;
    u8 channels[8];
    u8 matrixCallback, drawCallback, field6A, unk_6B;
    s32 actor;
    u8 actorKey, unk_71;
    s16 fadeTime, fadeRate;
    u8 unk_76[2];
} Game1E6260Particle;

typedef struct Game1E6260Link {
    void *object;
    s32 handle;
    f32 inverse;
} Game1E6260Link;

typedef struct Game1E6260Light {
    f32 field00[2];
    f32 field08[2];
    f32 field10, field14, field18, field1C, field20;
    s32 field24[4];
    s32 field34[4];
    s32 field44;
    f32 field48;
    s16 field4C[4];
    u8 field54[5];
    s8 field59;
    u8 unk_5A[6];
} Game1E6260Light;

typedef struct Game1E6260Beam {
    u8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 unk_06[2];
    s32 frame;
    s32 frameSpeed;
    u8 red, green, blue, colorAlpha;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f second;
    f32 velocity[3];
    s32 flags;
    u8 alpha, intensity, color2, color3;
    void *visibility;
    u8 viewMask;
    u8 unk_4D[3];
    s32 unk_50;
    s32 unk_54;
} Game1E6260Beam;

typedef struct {
    f32 out;
    f32 amp;
    f32 phase;
    f32 speed;
    f32 targetAmp;
    f32 targetSpeed;
    f32 timer;
    f32 ampRate;
    f32 speedRate;
} Osc151B9214;

typedef struct Game1E6260Owner {
    u8 unk_000[0x170];
    Osc151B9214 osc;
} Game1E6260Owner;

typedef struct Game1E6260Linked {
    LightEffect light;
    Game1E6260Link link;
} Game1E6260Linked;

void func_151B8DB0(PointLight *arg0, u8 arg1, u8 arg2, s32 group) {
    Game1E6260Owner *result;
    s32 flags;
    Game1E6260Particle particle;
    Osc151B9214 osc;
    LightSettings desc;

    osc.out = 0.0f;
    osc.amp = 17.316f;
    osc.targetAmp = 17.316f;
    osc.phase = func_150ADA68() * 6.2831855f;
    osc.speed = 0.088f;
    osc.targetSpeed = 0.088f;
    particle.field00 = 1.0f;
    particle.field04 = 1.0f;
    particle.scale[0] = 1.0f;
    particle.scale[1] = 1.0f;
    particle.scale[2] = 1.0f;
    osc.timer = 0.0f;
    osc.ampRate = 0.0f;
    osc.speedRate = 0.0f;
    particle.rotation[0] = 0.0f;
    particle.rotation[1] = 0.0f;
    particle.rotation[2] = 0.0f;
    particle.field0C = D_800AA528[arg1];
    particle.field08 = particle.field0C;
    particle.position = D_800AA4E0[arg1];
    particle.lifetime = 0x12C;
    particle.kind = 0x22;
    particle.velocity[0] = 0.0f;
    particle.velocity[1] = 0.0f;
    particle.velocity[2] = 0.0f;
    particle.rotationSpeedX = 0.0f;
    particle.rotationSpeedY = 0.0f;
    particle.rotationSpeedZ = 0.0f;
    particle.gravity = 0.0f;
    func_1510F800(0);
    particle.visibility = func_1510FD20((s32)particle.position.x, (s32)particle.position.z);
    if (particle.visibility) {
        flags = 0x400;
    } else {
        flags = 0;
    }
    particle.flags = flags | 0x800 | 0x100;
    particle.callbackSet = 0;
    particle.channels[0] = 0xFF;
    particle.channels[1] = 9;
    particle.channels[2] = 0;
    particle.channels[3] = 0;
    particle.channels[4] = 0;
    particle.channels[5] = 0;
    particle.channels[6] = 0;
    particle.channels[7] = 0;
    particle.matrixCallback = 4;
    particle.field6A = 2;
    particle.actor = 0;
    particle.actorKey = 0;
    particle.fadeTime = 1;
    particle.fadeRate = 0xFF;
    result = func_15132A4C(&particle, 3, 0xFF, 0x24, arg2, group);
    if (result != 0) {
        memcpy(&result->osc, &osc, sizeof(osc));
        // RULE-EXCEPTION: block, link is scoped after the osc copy so sw $zero,268($sp) stays after sw $v1,264($sp) (0x151B8FA8); declared in the if body scores 18 (both blocks removed 138)
        {
            Game1E6260Link link;
            Game1E6260Linked *object;

            link.object = result;
            link.handle = 0;
            link.inverse = 1.0f / D_800AA528[arg1];
            desc.flags = 0;
            desc.updateCallback = 7;
            desc.timer = 0x12C;
            desc.callbackSet = 0x12;
            object = (Game1E6260Linked *)func_1516037C(&desc, arg0, 0xC, arg2, group);
            if (object != 0) {
                memcpy(&object->link, &link, sizeof(link));
                // RULE-EXCEPTION: block, light/beam/target scoped after the link copy (0x151B9010 lw $t4,68($sp)); declared in the if body scores 120
                {
                    Game1E6260Light light;
                    Game1E6260Beam beam;
                    Game1E6260Link *target = &object->link;

                    light.field00[1] = D_800AA528[arg1] * 43.3f;
                    light.field08[1] = D_800AA528[arg1] * 30.2f;
                    light.field24[0] = -1;
                    light.field34[0] = -1;
                    light.field24[1] = -1;
                    light.field34[1] = -1;
                    light.field24[2] = -1;
                    light.field34[2] = -1;
                    light.field24[3] = -1;
                    light.field00[0] = light.field00[1];
                    light.field08[0] = light.field08[1];
                    light.field34[3] = -1;
                    light.field59 = -1;
                    light.field44 = 0;
                    light.field48 = 1.0f;
                    light.field4C[0] = 0;
                    light.field4C[1] = 0;
                    light.field4C[2] = 0;
                    light.field4C[3] = 0;
                    light.field54[0] = 0;
                    light.field54[1] = 0;
                    light.field54[2] = 0;
                    light.field54[3] = 0;
                    light.field54[4] = 0;
                    beam.texture = 0x69;
                    beam.callbackSet = 3;
                    beam.modes = 0x3403;
                    beam.timer = 0x12C;
                    beam.frame = 0;
                    beam.frameSpeed = 0;
                    beam.red = 0xFF;
                    beam.green = 0xFF;
                    beam.blue = 0xFF;
                    beam.colorAlpha = 0xFF;
                    beam.width = 100.0f;
                    beam.height = 100.0f;
                    light.field10 = 0.2f;
                    light.field14 = 0.25f;
                    light.field18 = 0.8f;
                    light.field1C = 0.6f;
                    light.field20 = 0.000001f;
                    beam.position = particle.position;
                    beam.second.x = particle.position.x;
                    beam.second.y = particle.position.y - 500.0f;
                    beam.second.z = particle.position.z;
                    beam.velocity[0] = 1.0f;
                    beam.velocity[1] = 1.0f;
                    beam.velocity[2] = 1.0f;
                    beam.flags = 0x01CD2006;
                    beam.alpha = 0xFF;
                    beam.intensity = 0xFF;
                    beam.color2 = 0;
                    beam.color3 = 6;
                    beam.visibility = particle.visibility;
                    beam.viewMask = 0xFF;
                    target->handle = func_151407D0(&light, 0x60, &beam, 0, 0, 0, 0, -1, arg2, group);
                }
            }
        }
    }
}

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_151B9214(ModelEffect *arg0) {
    Osc151B9214 *s;

    s = (Osc151B9214 *)(arg0 + 1);
    s->phase += s->speed * gFrameTimeStep;
    s->phase = math_wrap_two_pi(s->phase);
    s->out = func_15047D60(s->phase) * s->amp;
    if (s->timer > 0.0f) {
        s->timer -= gFrameTimeStep;
        s->speed += s->speedRate * gFrameTimeStep;
        s->amp = s->amp + s->ampRate * gFrameTimeStep;
    } else {
        s->speed += (s->targetSpeed - s->speed) * 0.0234f;
        s->amp += (s->targetAmp - s->amp) * 0.0234f;
    }
    return 1;
}

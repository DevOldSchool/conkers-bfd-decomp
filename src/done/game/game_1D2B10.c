#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1D2B10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 radiusX;
    s16 height;
    s16 radiusZ;
    u8 padC[4];
    f32 rotation;
    u8 state;
    u8 flags;
} Game1D2B10Region;

typedef struct {
    Game1D2B10Region *region;
    f32 rate;
    f32 scale;
    f32 pending;
    f32 field10;
    f32 xScaleBase;
    f32 xScaleRange;
    f32 yScaleBase;
    f32 yScaleRange;
    s16 field24Base;
    s16 field24Range;
    f32 field38Base;
    f32 field38Range;
    f32 field40Base;
    f32 field40Range;
    f32 field44Base;
    f32 field44Range;
    u8 useGround;
    u8 field2CBase;
    u8 field2CRange;
    u8 pad43[5];
    f32 groundY;
    u8 pad4C[0x20];
    s16 *shape;
} Game1D2B10Emitter;

typedef struct {
    Vec3f position;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    s16 field24;
    u8 color26[4];
    s16 field2A;
    u8 field2C;
    u8 field2D;
    u8 field2E;
    u8 field2F;
    s32 field30;
    u8 field34;
    u8 pad35[3];
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
} Game1D2B10Particle;

void *func_15149550(f32 *, u8, u8, u8, u8, s32);
f32 func_150ADA68(void);
s32 func_15046C80(f32 *, u16, f32, void *);

void func_151A5660(TimedEffect *arg0) {
    Game1D2B10Emitter *emitter;
    Game1D2B10Particle particle;
    f32 low;
    f32 high;
    f32 xScale;
    f32 yScale;

    emitter = (Game1D2B10Emitter *)(arg0 + 1);
    if (emitter->region == NULL) {
        arg0->timer = -1;
        return;
    }
    if (emitter->region->state == 1) {
        return;
    }
    if (emitter->shape != NULL && func_151464B8(emitter->shape) != 0) {
        return;
    }
    emitter->pending += emitter->scale * emitter->rate * D_800BE9A4;
    if (emitter->pending > 1.0f) {
        particle.field20 = 0x6231;
        particle.field22 = 0x1A4D;
        particle.color26[0] = 0;
        particle.color26[1] = 0;
        particle.color26[2] = 0;
        particle.color26[3] = 0xFF;
        particle.field2A = 1;
        particle.field2D = 0xFF;
        particle.field30 = 0;
        particle.field2E = 0;
        particle.field2F = 0;
        particle.field34 = 0x10;
        particle.field3C = emitter->field10;
        do {
            switch (emitter->region->flags & 3) {
            case 2: {
                u8 angle;
                f32 cosine;
                f32 sine;
                f32 x;
                f32 z;

                angle = emitter->region->rotation * 0.7111111f;
                cosine = func_151423D8(angle - 0x40);
                sine = func_151423D8(angle);
                x = func_150ADA68() * (2.0f * emitter->region->radiusX) + -emitter->region->radiusX;
                z = func_150ADA68() * (2.0f * emitter->region->radiusZ) + -emitter->region->radiusZ;
                particle.position.x = emitter->region->x + (x * sine + z * cosine);
                particle.position.z = emitter->region->z + (z * sine - x * cosine);
                high = emitter->region->y + emitter->region->height;
                low = emitter->region->y - emitter->region->height;
            } break;
            case 0: {
                u8 angle;
                f32 cosine;
                f32 sine;
                f32 x;

                angle = func_150ADA20() & 0xFF;
                cosine = func_151423D8(angle - 0x40);
                sine = func_151423D8(angle);
                x = func_150ADA68() * emitter->region->radiusX;
                particle.position.x = emitter->region->x + x * sine;
                particle.position.z = emitter->region->z - x * cosine;
                high = emitter->region->y + emitter->region->height;
                low = emitter->region->y;
            } break;
            case 1: {
                u8 angle;
                f32 cosine;
                f32 sine;
                f32 x;

                angle = func_150ADA20() & 0xFF;
                cosine = func_151423D8(angle - 0x40);
                sine = func_151423D8(angle);
                x = func_150ADA68() * emitter->region->radiusX;
                particle.position.x = emitter->region->x + x * sine;
                particle.position.z = emitter->region->z - x * cosine;
                high = emitter->region->y + emitter->region->height;
                low = emitter->region->y - emitter->region->height;
            } break;
            default:
                particle.position.x = emitter->region->x;
                particle.position.z = emitter->region->z;
                high = emitter->region->y + emitter->region->height;
                low = emitter->region->y - emitter->region->height;
                break;
            }
            if (emitter->useGround != 0) {
                Vec3f probe;

                probe.x = particle.position.x;
                probe.y = high;
                probe.z = particle.position.z;
                if (func_15046C80(&probe.x, 0, low, &emitter->groundY) != 0) {
                    particle.position.y = emitter->groundY;
                } else {
                    particle.position.y = low;
                }
            } else {
                particle.position.y = low;
            }
            xScale = func_150ADA68() * emitter->xScaleRange + emitter->xScaleBase;
            yScale = func_150ADA68() * emitter->yScaleRange + emitter->yScaleBase;
            particle.field0C = 22.6f * xScale;
            particle.field14 = 13.786f * xScale;
            particle.field10 = 57.969f * yScale;
            particle.field18 = 42.714f * yScale;
            particle.field1C = 118.763f * yScale;
            particle.field24 = func_150ADA20() % (emitter->field24Range + 1) + emitter->field24Base;
            particle.field38 = func_150ADA68() * emitter->field38Range + emitter->field38Base;
            particle.field40 = func_150ADA68() * emitter->field40Range + emitter->field40Base;
            particle.field44 = func_150ADA68() * emitter->field44Range + emitter->field44Base;
            particle.field2C = func_150ADA20() % (emitter->field2CRange + 1) + emitter->field2CBase;
            func_15149550(&particle.position.x, 10, 0, 0, arg0->unk_0C, arg0->link.group);
            emitter->pending -= 1.0f;
        } while (emitter->pending > 1.0f);
    }
}
/* Call context: func_1514933C: unique active project prototype */

extern void func_151A5D2C(u16 arg0, void *arg1);

/* The payload of the timed effect that func_151A5CAC ends. */
typedef struct Game1D2B10Sound {
    u8 unk_00[0x14];
    u16 handle;
} Game1D2B10Sound;

typedef struct Game1D2B10SoundPayload {
    u8 unk_00[0x30];
    Game1D2B10Sound sound;
} Game1D2B10SoundPayload;

void func_151A5CAC(TimedEffect *arg0) {
    Game1D2B10Sound *state;

    state = &((Game1D2B10SoundPayload *)(arg0 + 1))->sound;
    if (((Game1D2B10SoundPayload *)(arg0 + 1))->sound.handle != 0) {
        func_151A5D2C(state->handle, arg0);
    }
    func_1514933C(arg0);
}

void func_151A5CEC(TimedEffect *arg0) {
    Game1D2B10Sound *state;

    state = &((Game1D2B10SoundPayload *)(arg0 + 1))->sound;
    if (((Game1D2B10SoundPayload *)(arg0 + 1))->sound.handle != 0) {
        func_151A5D2C(state->handle, arg0);
    }
    func_15149368(arg0);
}
/* Call context: func_100111C8: unique active project prototype */
void func_100111C8(u16, void *);

void func_151A5D2C(u16 arg0, void *arg1) {
    func_100111C8(arg0, arg1);
}
typedef struct Game1D2B10Effect {
    s32 flags;
    s16 duration;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 step;
    u8 alpha, intensity, red, green;
    u8 blue, colorAlpha, field16, field17;
    s32 field18;
    u8 pad1C[4];
    u8 viewMask;
    u8 pad21;
    s16 fadeTime;
    s16 fadeRate;
    u8 pad26[2];
} Game1D2B10Effect;

void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);

void *func_151A5D58(f32 arg0, u8 alpha, s32 arg2, f32 *arg3, s16 arg4, u8 arg5, u8 arg6, u8 arg7, s32 group) {
    s32 visible;
    Game1D2B10Effect effect;

    if (arg4 <= 0) {
        return 0;
    }
    effect.fadeTime = 0x14;
    effect.fadeRate = 0xC;
    effect.texture = 0x38;
    effect.callbackSet = 0;
    visible = (arg4 == -1) ? 0 : 1;
    effect.flags = (arg5 ? 0x400 : 0) | visible | 0x1000 | 0x200 | 0x100 | 0x2000 | 0x8000 | 0x20000;
    effect.duration = (arg4 == -1) ? 0x12C : arg4 + 0x14;
    effect.frame = 0;
    effect.step = (arg4 == -1) ? 0 : 0x140000 / (arg4 + 0x14);
    effect.alpha = alpha;
    effect.intensity = 0xFF;
    effect.red = 0xFF;
    effect.green = 0x83;
    effect.blue = 0x1E;
    effect.colorAlpha = 0xFF;
    effect.field18 = (arg6 ? 2 : 3) + 0x440000;
    effect.field16 = 0;
    effect.field17 = 6;
    effect.viewMask = 0xFF;
    return func_1513C650((s32)&effect, 0, 0, arg2, arg3[0], arg3[1], arg3[2], arg0, arg0, func_150ADA20() & 0xFF,
                         (func_150ADA20() & 1) + (func_150ADA20() & 1) * 2, arg5 ? 3 : 0, arg5 ? 0xFF : 0, 0, arg7, group);
}

typedef struct Game1D3420Object {
    s16 position[3];
    s16 radius;
    s16 height;
    u8 unk_A[0xA];
    u8 active;
} Game1D3420Object;

void func_151A6068(Game1D3420Object *, s32, u8, u8, u8, s32);

typedef struct Game1D3420Message {
    s32 count;
    u8 *ids;
    s32 value;
} Game1D3420Message;

typedef struct Game1D3420Target {
    Game1D3420Object *object;
    u8 id;
    u8 pad05[3];
    s32 argument;
    u8 flags;
    u8 pad0D[3];
    s32 value;
} Game1D3420Target;

void func_151A5F70(TimedEffect *arg0, void *arg1, u8 arg2) {
    Game1D3420Message *msg = arg1;
    s32 i;
    s32 found;
    Game1D3420Target *target;

    if (arg2 == 0x35) {
        target = (Game1D3420Target *)(arg0 + 1);
        i = 0;
        found = 0;
        while (i < msg->count && found == 0) {
            if (target->id == msg->ids[i]) {
                found = 1;
            } else {
                i++;
            }
        }
        if (found != 0) {
            if (target->object->active == 1) {
                func_151A6068(target->object, target->argument, target->flags & 1, target->flags & 2, arg0->unk_0C, arg0->link.group);
                target->object->active = 0;
                target->value = msg->value;
            }
        }
    }
}
typedef struct Game1D3420Spawn {
    u8 texture, callbackSet;
    s16 modes, life;
    u8 reserved6[2];
    s32 frame, frameSpeed;
    u8 colors[4];
    f32 width, height;
    f32 position[3], angles[3], scale[3];
    s32 flags;
    u8 alpha, intensity, mode46, mode47;
    s32 visibility;
    u8 unused50, inactive51[3];
    s32 unk_50;
    s16 fadeTime, fadeRate;
} Game1D3420Spawn;

typedef struct Game1D3420Extension {
    void *owner;
    f32 angle, velocity, scale;
    LightEffect *light;
    u8 phase, step, brightness, enabled;
    f32 elapsed;
} Game1D3420Extension;

typedef struct Game1D3420Effect {
    u8 unk_0[0x110];
    Game1D3420Extension extension;
} Game1D3420Effect;

void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);
s32 D_1000EF40(void *, s32, s32 *, s32, s32, s32, s16 *);

#define RANDOM_U8() ((u8)func_150ADA20())
#define RAND_RANGE(min, range) (func_150ADA68() * (range) + (min))

void func_151A6068(Game1D3420Object *owner, s32 visibility, u8 arg2, u8 enabled, u8 arg4, s32 group) {
    Game1D3420Spawn spawn;
    Game1D3420Extension extension;
    Game1D3420Effect *result;

    extension.owner = owner;
    extension.angle = 0.0f;
    extension.velocity = RAND_RANGE(-380.0f, 80.0f);
    extension.scale = RAND_RANGE(2700.0f, 1300.0f);
    extension.light = 0;
    extension.phase = RANDOM_U8();
    extension.step = (RANDOM_U8() & 3) + 4;
    extension.brightness = 255;
    extension.elapsed = 0.0f;
    extension.enabled = enabled;
    spawn.texture = 0x6B;
    spawn.callbackSet = 10;
    spawn.modes = 0x4C03;
    spawn.life = 240;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.colors[0] = 255;
    spawn.colors[1] = 255;
    spawn.colors[2] = 255;
    spawn.colors[3] = 255;
    spawn.width = owner->radius;
    spawn.height = owner->height;
    spawn.position[0] = owner->position[0];
    spawn.position[1] = owner->position[1];
    spawn.position[2] = owner->position[2];
    spawn.flags = 0x01EC0009;
    spawn.alpha = 255;
    spawn.intensity = 255;
    spawn.mode46 = 0;
    spawn.mode47 = 0;
    spawn.visibility = visibility;
    spawn.unused50 = 255;
    spawn.angles[0] = 0.0f;
    spawn.angles[1] = 0.0f;
    spawn.angles[2] = 0.0f;
    spawn.scale[0] = 1.0f;
    spawn.scale[1] = 1.0f;
    spawn.scale[2] = 1.0f;
    result = func_1513D2F0((s32)&spawn, (s32)D_800A4AA0,
        0, 0x28, 0, 0x20, 0, 0, 0, 0x1C, arg4, group);
    if (result != NULL) {
        Game1D3420Extension *payload = &result->extension;

        func_10022EC0(payload, &extension, 0x1C);
        if (arg2 != 0) {
            LightSettings light;
            s32 position[3];

            position[0] = owner->position[0];
            position[1] = (owner->height >> 1) + owner->position[1];
            position[2] = owner->position[2];
            light.flags = 2;
            light.updateCallback = 2;
            light.timer = 300;
            light.callbackSet = 6;
            payload->light = func_1516284C(&light, position,
                255, 0x79, 0, 255, 0, 0, 14, arg4, group);
        }
    }
    if (arg2 != 0) {
        func_1000FA64(0x1AA, owner->position[0], owner->position[1],
            owner->position[2], 0x4000, 1000, 750, D_1000EF40,
            (s32)owner, 0, 8, func_150ADA20() & 0x300);
    }
}

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 color[3], alpha;
} Game1D3800Vertex;
typedef struct Game1D3800Owner {
    u8 pad0[0x2C];
    f32 scale, height, x, y, z;
    u8 pad40[0x80];
    Game1D3800Vertex template[4];
    Game1D3800Vertex *buffers[4];
    u8 pad110[4];
    f32 textureStart;
    u8 pad118[4];
    f32 textureLength;
    u8 pad120[6];
    u8 alpha;
} Game1D3800Owner;
void func_151D5D60(void *, s16, s32, void **, u8 *);

Game1D3800Vertex *func_151A6350(Game1D3800Owner *owner, s16 arg1) {
    Game1D3800Vertex *vertices;
    Game1D3800Vertex *result;
    f32 offsetZ;
    f32 offsetX;
    s32 firstS;
    s32 lastS;
    u8 fresh;

    func_151D5D60(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh) {
            func_10022EC0(owner->buffers[arg1], owner->template, 0x40);
            func_10022EC0(owner->buffers[arg1] + 4, owner->template, 0x40);
        }
    } else {
        return NULL;
    }
    {
        // Texture t of the bottom edge.
        // RULE-EXCEPTION: block, the ROM loads 0x7C0 into $a1 at 0x151A63D4, before the D_800DD1D8 address; with the literal at both uses the load moves down to the trunc.w.s at 0x151A6420 (score 60)
        s16 edge = 0x7C0;

        // RULE-EXCEPTION: value-neutral cast, the s16 casts emit no code, but without them mfc1 $t3,$ft0 at 0x151A6428 uses $v1 and the temporaries after it shift (score 415); as s16 locals the frame is 0x48, not 0x50 (score 240)
        firstS = (s16)owner->textureStart;
        lastS = (s16)(owner->textureStart + owner->textureLength);
        offsetZ = D_800DD1D8[arg1] * owner->scale;
        offsetX = D_800DD1E8[arg1] * owner->scale;
        vertices->x = owner->x + offsetX;
        vertices->y = owner->y;
        vertices->z = owner->z - offsetZ;
        vertices->s = firstS;
        vertices->t = edge;
        vertices->alpha = owner->alpha;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x - offsetX;
        vertices->y = owner->y;
        vertices->z = owner->z + offsetZ;
        vertices->s = firstS;
        vertices->t = 0;
        vertices->alpha = owner->alpha;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x - offsetX;
        vertices->y = owner->y + owner->height;
        vertices->z = owner->z + offsetZ;
        vertices->s = lastS;
        vertices->t = 0;
        vertices->alpha = 0;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x + offsetX;
        vertices->y = owner->y + owner->height;
        vertices->z = owner->z - offsetZ;
        vertices->s = lastS;
        vertices->t = edge;
        vertices->alpha = 0;
        vertices->flag = 0;
        return result;
    }
}

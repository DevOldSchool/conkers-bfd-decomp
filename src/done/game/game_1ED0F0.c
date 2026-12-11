#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1ED0F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

extern s32 D_80082FA0;
extern s8 D_8008FD8C;
extern f32 D_800AA97C;
extern f32 D_800AA980;
extern f32 D_800AA984;
extern f32 D_800AA988;
extern f32 D_800AA98C;

void func_151BFC40(void *arg0, f32 *arg1) {
    s32 firstShift;
    s32 secondShift;

    *(s32 *)((u8 *)arg0 + 0) = 3;
    firstShift = (D_80082FA0 >= 2) ? 1 : 0;
    *(s32 *)((u8 *)arg0 + 4) = (s32) (4 >> firstShift);
    *arg1 = 494.0f;
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) D_800AA97C;
    *(f32 *)((u8 *)arg0 + 0x18) = (f32) D_800AA980;
    *(f32 *)((u8 *)arg0 + 0x1C) = 45.0f;
    *(f32 *)((u8 *)arg0 + 0x20) = 53.0f;
    *(f32 *)((u8 *)arg0 + 0x24) = 203.0f;
    *(f32 *)((u8 *)arg0 + 0x28) = 414.0f;
    *(s32 *)((u8 *)arg0 + 0x2C) = 7;
    secondShift = ((D_80082FA0 >= 2) || (D_8008FD8C >= 8)) ? 1 : 0;
    *(s32 *)((u8 *)arg0 + 0x30) = (s32) (3 >> secondShift);
    *(f32 *)((u8 *)arg0 + 0x34) = 15.0f;
    *(f32 *)((u8 *)arg0 + 0x38) = (f32) D_800AA984;
    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) D_800AA988;
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) D_800AA98C;
    *(s16 *)((u8 *)arg0 + 0x44) = 0x19;
    *(s16 *)((u8 *)arg0 + 0x46) = 0xF;
    *(s16 *)((u8 *)arg0 + 0x48) = 0x64;
    *(s16 *)((u8 *)arg0 + 0x4A) = 0x64;
    *(s16 *)((u8 *)arg0 + 0x4C) = 0xC;
    *(s16 *)((u8 *)arg0 + 0x4E) = 0x14;
    *(s8 *)((u8 *)arg0 + 0x50) = ((D_80082FA0 >= 2) || (D_8008FD8C >= 8)) ? -1 : 0;
}
void func_151BFC40(void *, f32 *);
void func_151C0418(void *, u8, s32);
void func_1514FB98(void *, u8, s32);

void func_151BFDA0(void *arg0, f32 *arg1, s32 arg2, u8 arg3, s32 arg4) {
    typedef struct { f32 x, y, z; } Vec3;
    typedef struct {
        s32 field00, field04;
        Vec3 position;
        f32 field14, field18, field1C, field20, field24, field28;
        s32 field2C, field30;
        f32 field34, field38, field3C, field40;
        s16 fields44[6];
        s8 field50;
    } Config;
    struct {
        Vec3 velocity;
        f32 scale;
        Config config;
    } effect;

    func_151C0418(arg0, arg3, arg4);
    func_151C04F8((s32)arg0, arg3, arg4);
    func_151C05A4((s32)arg0, arg3, arg4);
    func_151C05F0((s32)arg0, arg3, arg4);
    if ((u8)arg2 != 0) {
        effect.velocity.x = -arg1[0];
        effect.velocity.y = -arg1[1];
        effect.velocity.z = -arg1[2];
        func_151BFC40(&effect.config, &effect.scale);
        effect.config.position = *(Vec3 *)arg0;
        func_1514FB98(&effect, arg3, arg4);
    }
}
s32 func_15144E80(void *, void *, void *, void *);
void func_151C0644(s32, u8, s32);
void func_151C0360(s32, s32, u8, s32);
void func_1514FBFC(void *, u8, s32);

void func_151BFE84(void *arg0, void *arg1, void *arg2,
                   s32 arg3, u8 arg4, s32 arg5) {
    typedef struct { f32 x, y, z; } Vec3;
    typedef struct { s16 values[9]; } Triangle;
    typedef struct {
        s32 field00, field04;
        Vec3 position;
        f32 field14, field18, field1C, field20, field24, field28;
        s32 field2C, field30;
        f32 field34, field38, field3C, field40;
        s16 fields44[6];
        s8 field50;
    } Config;
    typedef struct {
        Vec3 velocity;
        Triangle triangle;
        f32 scale;
        Config config;
    } Upper;
    typedef struct {
        Vec3 velocity;
        f32 scale;
        Config config;
    } Lower;

    func_151C0418(arg1, arg4, arg5);
    func_151C04F8((s32)arg1, arg4, arg5);
    func_151C05A4((s32)arg1, arg4, arg5);
    func_151C05F0((s32)arg1, arg4, arg5);
    if (arg0 != 0 && (u8)arg3 != 0) {
        Vec3 first;
        Vec3 second;
        Vec3 third;

        if (func_15144E80(arg0, &first, &second, &third) != 0 && third.y < 0.0f) {
            func_151C0644((s32)arg1, arg4, arg5);
        }
    }
    if (arg0 != 0 && (u8)arg3 != 0) {
        func_151C0360((s32)arg0, (s32)arg1, arg4, arg5);
    }
    if (((u8 *)&arg3)[3] != 0) {
        if (arg0 != 0) {
            Upper upper;

            upper.velocity.x = -((f32 *)arg2)[0];
            upper.velocity.y = -((f32 *)arg2)[1];
            upper.velocity.z = -((f32 *)arg2)[2];
            upper.triangle = *(Triangle *)arg0;
            upper.config.position = *(Vec3 *)arg1;
            func_151BFC40(&upper.config, &upper.scale);
            func_1514FBFC(&upper, arg4, arg5);
        } else {
            Lower lower;

            lower.velocity.x = -((f32 *)arg2)[0];
            lower.velocity.y = -((f32 *)arg2)[1];
            lower.velocity.z = -((f32 *)arg2)[2];
            func_151BFC40(&lower.config, &lower.scale);
            lower.config.position = *(Vec3 *)arg1;
            func_1514FB98(&lower, arg4, arg5);
        }
    }
}


typedef struct {
    s16 angleBase, angleRange, pitchBase, pitchRange;
    s32 countBase, countRange;
    Vec3f position;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    u8 field58;
    u8 pad59[3];
} Game1C0098Config;

typedef struct {
    f32 height;
    u8 surface[0x20];
} Game1C0098Hit;

void func_1514FCE8(s16 *, u8, s32);
void func_1504715C(Game1C0098Hit *, void *);
s32 func_15046C80(Vec3f *, u16, f32, Game1C0098Hit *);
extern f32 D_800AA990, D_800AA994, D_800AA998;

void func_151C0098(Vec3f *arg0, void *arg1, s32 arg2, u8 arg3, s32 arg4) {
    Game1C0098Config config;
    Vec3f start;
    Game1C0098Hit hit;
    Vec3f position;

    func_151C0418(arg0, arg3, arg4);
    func_151C04F8(&arg0->x, arg3, arg4);
    func_151C05A4(&arg0->x, arg3, arg4);
    func_151C05F0(&arg0->x, arg3, arg4);
    if (((u8 *)&arg2)[3] != 0) {
        config.angleBase = 0;
        config.angleRange = 0xFF;
        config.pitchBase = -0x40;
        config.pitchRange = 0x47;
        config.countBase = 6;
        config.countRange = 4;
        config.position = *arg0;
        config.field1C = 23.0f;
        config.field20 = 30.0f;
        config.field24 = 45.0f;
        config.field28 = 53.0f;
        config.field34 = 7;
        config.field38 = 3;
        config.field4C = 0x19;
        config.field4E = 0xF;
        config.field50 = 0x64;
        config.field52 = 0x64;
        config.field54 = 0xC;
        config.field56 = 0x14;
        config.field58 = 0;
        config.field2C = 203.0f;
        config.field30 = 414.0f;
        config.field3C = 15.0f;
        config.field40 = D_800AA990;
        config.field44 = D_800AA994;
        config.field48 = D_800AA998;
        func_1514FCE8(&config.angleBase, arg3, arg4);
    }
    if ((u8)arg2 != 0 && arg1 != 0) {
        start.x = arg0->x;
        start.y = arg0->y + 100.0f;
        start.z = arg0->z;
        func_1504715C(&hit, arg1);
        if (func_15046C80(&start, 0, arg0->y - 1000.0f, &hit) != 0) {
            position.x = start.x;
            position.y = hit.height;
            position.z = start.z;
            func_151C0360((s32)hit.surface, (s32)&position, arg3, arg4);
            func_151C0644((s32)arg0, arg3, arg4);
        }
    }
}
s32 func_151C02E4(void *arg0, void *arg1, s32 arg2, void **arg3) {
    u8 i;

    for (i = 0; i < arg2; i++) {
        if (arg0 == arg3[i]) {
            return 0;
        }
    }
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)arg0 == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}
void func_150E7FEC(f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151C0360(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    f32 func_150ADA68(void);
    struct { f32 scale; u32 value; u32 duration; } random;

    random.scale = func_150ADA68();
    random.value = func_150ADA20();
    random.duration = func_150ADA20();
    func_150E7FEC((random.scale * 75.0f) + 75.0f,
                  ((random.value % 56U) + 0xC8) & 0xFF,
                  arg0, arg1,
                  (random.duration % 205U) + 0x12B,
                  1, 1, 0, 0, 0, (s32)arg2, 0);
}
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct Game1ED0F0Particle {
    u8 type;
    s8 subtype;
    s16 duration;
    s8 flags;
} Game1ED0F0Particle;

void func_151C0418(void *arg0, u8 arg1, s32 arg2) {
    Game1ED0F0Particle particle;
    Vec3i position;

    particle.type = 3;
    particle.subtype = -1;
    particle.duration = (func_150ADA20() % 11U) + 0x14;
    particle.flags = 0;
    position.x = (s32)*(f32 *)((u8 *)arg0 + 0);
    position.y = (s32)*(f32 *)((u8 *)arg0 + 4);
    position.z = (s32)*(f32 *)((u8 *)arg0 + 8);
    func_151602C0((u8 *)&particle, &position.x,
                   (func_150ADA20(arg0) % 121U) + 0x3C,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg1, arg2);
}
void *func_151541B8(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, s32 arg6);

f32 func_150ADA68(void);

void func_151C04F8(f32 *arg0, u8 arg1, s32 arg2) {
    struct { f32 scale; u32 duration; } random;

    random.scale = func_150ADA68();
    random.duration = func_150ADA20();
    func_151541B8(arg0, (random.scale * 4.0f) + 14.0f, 1.1820899f,
                  (f32)((random.duration % 56U) + 0xC8), 0.0f, arg1, arg2);
}
void func_151D5334(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_151C05A4(f32 *arg0, u8 arg1, s32 arg2) {
    func_151D5334(arg0, 800.0f, 2000.0f, 0.0005f, 5, arg1, arg2);
}
void func_151C05F0(f32 *arg0, u8 arg1, s32 arg2) {
    func_151D5404(arg0, 800.0f, 2000.0f, 0.0005f, 0xF, 0x14, arg1, arg2);
}
void func_150E83AC(s32, s16, u8, s32);

void func_151C0644(s32 arg0, u8 arg1, s32 arg2) {
    func_150E83AC(arg0, (s16) ((func_150ADA20() % 62U) + 0x78), arg1, arg2);
}
typedef struct {
    u16 values[9];
} Game1ED0F0Surface;

typedef struct {
    s32 field00;
    f32 distance;
    Vec3f position;
    Vec3f position14;
    Vec3f position20;
    Vec3f start;
    Vec3f normal;
    Game1ED0F0Surface surface;
    s16 field56;
    u8 field58;
    u8 field59;
    u8 field5A;
    u8 pad5B;
    u8 *hit;
    s32 field60;
} Game1ED0F0Trace;

typedef struct {
    f32 height;
    Game1ED0F0Surface surface;
    u8 pad16[2];
    s32 field18;
    u8 type, subtype;
    u8 pad1E[2];
    void *hit;
} Game1ED0F0TraceHit;

typedef struct {
    s32 flags;
    void *owner;
    void *partner;
    void *source;
} Game1ED0F0Query;

typedef struct {
    u8 pad00[0xE];
    s16 x, y, z;
} Game1ED0F0PositionShort;

typedef struct {
    u8 pad00[0x14];
    Game1ED0F0PositionShort *position;
} Game1ED0F0PositionNode;

typedef struct {
    u8 pad00[0x40];
    Vec3f position;
} Game1ED0F0PositionTarget;

typedef struct {
    Game1ED0F0Trace trace;
    f32 lifetime;
    f32 speed;
    void *object;
    Game1ED0F0Query query;
    Game1ED0F0PositionNode *positionNode;
    Game1ED0F0PositionTarget *positionTarget;
    void *unk88;
    void *unk8C;
    u16 sound;
    u8 kind;
    u8 pad93;
    f32 timer;
    Vec3f effectPosition;
    Game1ED0F0TraceHit effectData;
    u8 flags;
    u8 padC9[3];
    s32 filter;
} Game1ED0F0UpdateState;

typedef struct {
    u8 pad00;
    u8 layer;
    u8 pad02[0xA];
    u8 screen;
    u8 pad0D[0x2B];
    Vec3f position;
    Vec3f velocity;
    u8 pad50[0x120];
    Game1ED0F0UpdateState state;
} Game1ED0F0UpdateActor;

typedef struct {
    u8 pad000[0x130];
    Vec3f direction;
    Vec3f position;
    u8 pad148[0x4F];
    u8 unk197;
} Game1ED0F0Rider;

typedef struct {
    u8 pad000[0x23D];
    u8 unk23D;
} Game1ED0F0Mount;

typedef struct {
    u8 pad0[4];
    u8 type;
    u8 pad5[0xF];
    Vec3f position;
    u8 pad20[0x45];
    u8 unk65;
    u8 pad66[0xE];
    u8 unk74;
    u8 pad75[0x15F];
    s32 transform;
    u8 pad1D8[0x140];
    Game1ED0F0Mount *unk318;
    Game1ED0F0Rider *unk31C;
} Game1ED0F0Object;

typedef struct {
    f32 field0, field4, field8, fieldC;
    Vec3f rotation, scale, position, velocity, acceleration;
    f32 field4C;
    u32 flags;
    s16 lifetime;
    u16 resource;
    u8 field58, pad59[3];
    s32 field5C;
    u8 field60, field61, field62, field63, field64, field65, field66, field67;
    u8 field68, pad69, field6A, pad6B;
    s32 field6C;
    u8 field70, pad71;
    s16 step;
    u16 rate;
    u8 tail76[6];
} Game1ED0F0Spawn;

void func_151C1798(Game1ED0F0Object *arg0, f32 *arg1);
s32 func_151C196C(Game1ED0F0Trace *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, Vec3f *arg4,
                  void *arg5, s32 arg6, Vec3f *arg7, f32 *arg8, Game1ED0F0TraceHit *arg9, s32 arg10);
s32 func_151C110C(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6);
f32 func_15144AA8(s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_15145740(void *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 func_151D5B6C(void *, void *, void *, s8, s32);
void func_15145974(void *, f32 *, f32 *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
void *func_151B8908(void *);
void *func_151B8400(void *);
void *func_151B8668(s32, u8, s32);
void func_15145EA4(f32 **, f32 **, s32, s32);
void *func_15102B38(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void func_15103254(s32, s32, f32, Vec3f *, s32, u8, s32);
void func_151C1860(void *arg0, u8 arg1, s32 arg2);
extern u8 D_800BE616;
extern s32 D_800BE9F0;
extern Vec3f D_800AA930;
extern Vec3f D_800AA93C;
extern Vec3f D_800AA948;

void func_151C0698(Game1ED0F0Object *arg0, Game1ED0F0Object *arg1, Game1ED0F0Query *arg2,
                   u8 arg3, u8 arg4, s32 arg5) {
    Game1ED0F0Trace trace;
    f32 traceDistance;
    Vec3f hitPosition;
    Game1ED0F0TraceHit hit;
    u8 hasTarget;
    Vec3f position;
    Vec3f direction;
    Vec3f targetPosition;
    Vec3f targetDirection;
    s32 handle;
    Vec3f *riderPosition;
    Game1ED0F0Mount *mount;

    traceDistance = 0.0f;
    if (D_800BE616 != 0) {
        if (arg0->transform != 0) {
            func_151C1798(arg0, &position.x);
        } else {
            position.x = arg0->position.x;
            position.y = arg0->position.y + 65.0f;
            position.z = arg0->position.z;
        }
    } else {
        mount = arg0->unk318;
        riderPosition = &arg0->unk31C->position;
        if (mount != NULL) {
            if (arg0->unk65 != 0) {
                position.x = riderPosition->x;
                position.y = riderPosition->y + -13.0f;
                position.z = riderPosition->z;
            } else if (arg0->unk31C->unk197 != 0) {
                f32 angle;

                angle = func_15144AA8(mount->unk23D) * 0.017453292f;
                position.x = func_15047C00(angle) * 25.0f + riderPosition->x;
                position.y = riderPosition->y;
                position.z = riderPosition->z - func_15047D60(angle) * 25.0f;
            } else if (arg0->transform != 0) {
                func_151C1798(arg0, &position.x);
            } else {
                position.x = arg0->position.x;
                position.y = arg0->position.y + 65.0f;
                position.z = arg0->position.z;
            }
        } else if (arg0->transform != 0) {
            func_151C1798(arg0, &position.x);
        } else {
            position.x = arg0->position.x;
            position.y = arg0->position.y + 65.0f;
            position.z = arg0->position.z;
        }
    }
    if ((arg0->unk31C != NULL && arg0->unk31C->unk197 != 0) || arg1 != NULL) {
        Game1ED0F0Object *source;
        Vec3f *sourcePosition;

        source = (arg1 != NULL) ? arg1 : arg0;
        hasTarget = 1;
        // RULE-EXCEPTION: once-used pointer, the reference materialises the address (addiu v1,v1,316 at 0x151C08A8) before the copy; reading source->unk31C->position directly scores 2313
        sourcePosition = &source->unk31C->position;
        targetPosition = *sourcePosition;
        targetDirection.x = source->unk31C->direction.x;
        targetDirection.y = source->unk31C->direction.y;
        targetDirection.z = source->unk31C->direction.z;
    } else {
        Vec3f side;

        func_15145740(arg0, &direction, &side, NULL, 0.0f);
        hasTarget = 0;
        direction.x *= 0.001f;
        direction.y *= 0.001f;
        direction.z *= 0.001f;
    }
    if (D_800BE9F0 == 0x24) {
        handle = 0;
    } else {
        handle = func_151D5B6C(hasTarget ? &targetPosition : &position,
                               hasTarget ? &targetDirection : &direction, arg0, 3, (s32)arg2);
    }
    if (func_151C196C(&trace, &position, hasTarget ? NULL : &direction,
                      hasTarget ? &targetPosition : NULL, hasTarget ? &targetDirection : NULL,
                      arg0, (s32)arg2, &hitPosition, &traceDistance, &hit, handle) != 0) {
        Game1ED0F0UpdateState state;
        Game1ED0F0Spawn spawn;
        Game1ED0F0UpdateActor *actor;
        Game1ED0F0UpdateState *actorState;

        state.filter = handle;
        state.positionNode = NULL;
        state.trace = trace;
        state.positionTarget = NULL;
        spawn.field0 = 1.0f;
        spawn.field4 = 1.0f;
        spawn.field8 = 0.047000002f;
        spawn.fieldC = 0.047000002f;
        spawn.rotation.x = 0.0f;
        spawn.rotation.y = 0.0f;
        spawn.rotation.z = 0.0f;
        spawn.scale.x = 1.0f;
        spawn.scale.y = 1.0f;
        spawn.scale.z = 1.0f;
        spawn.position = position;
        spawn.field4C = 0.0f;
        spawn.flags = 0x500920;
        spawn.lifetime = 300;
        spawn.resource = 0x2F;
        spawn.field58 = 1;
        state.object = arg0;
        state.query = *arg2;
        state.timer = traceDistance * 0.005f;
        state.effectPosition = hitPosition;
        // RULE-EXCEPTION: cast, the ternary goes through the word temp 0x58(sp) (sw at 0x151C0B78/0x151C0B80, lw at 0x151C0B88) before the sb; without it 2150, (s32) also scores 0
        state.flags = (u32)(traceDistance ? 1 : 0);
        state.effectData = hit;
        state.speed = 200.0f;
        spawn.velocity.x = state.trace.normal.x * 200.0f;
        spawn.velocity.y = state.trace.normal.y * 200.0f;
        spawn.velocity.z = state.trace.normal.z * 200.0f;
        func_15145974(&spawn.velocity, &spawn.rotation.y, &spawn.rotation.x);
        spawn.rotation.z = 0.0f;
        spawn.acceleration.x = 0.0f;
        spawn.acceleration.y = 0.0f;
        spawn.acceleration.z = 0.0f;
        state.kind = arg3;
        state.lifetime = state.trace.distance * 0.005f;
        spawn.field5C = 0;
        spawn.field60 = 0xFF;
        spawn.field61 = 0xA;
        spawn.field62 = 0;
        spawn.field63 = 0;
        spawn.field64 = 0;
        spawn.field65 = 0;
        spawn.field66 = 0;
        spawn.field67 = 0;
        spawn.field68 = 2;
        spawn.field6A = 2;
        spawn.field6C = 0;
        spawn.field70 = 0;
        spawn.step = 1;
        spawn.rate = 0xFF;
        actor = func_15132A4C(&spawn, 3, 0xFF, sizeof(state), arg4, arg5);
        if (actor != NULL) {
            Game1ED0F0Particle particle;
            Vec3i lightPosition;

            actorState = &actor->state;
            func_10022EC0(actorState, &state, sizeof(state));
            particle.type = 2;
            particle.subtype = -1;
            particle.duration = 300;
            particle.flags = 0;
            lightPosition.x = (s32)position.x;
            lightPosition.y = (s32)position.y;
            lightPosition.z = (s32)position.z;
            actorState->positionNode = (Game1ED0F0PositionNode *)func_151602C0(
                (u8 *)&particle, &lightPosition.x, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg4, arg5);
            actorState->positionTarget = func_151B8908(actor);
            actorState->sound = func_1000FA64((func_150ADA20() % 3U) + 0x2EE, (s16)position.x,
                                               (s16)position.y, (s16)position.z, 0x7530, 0x3E8,
                                               0x1F4, func_151C110C, (s32)actor, 0, 4, 0);
            actorState->unk88 = func_151B8400(actor);
            if (D_80082FA0 < 2 && D_8008FD8C < 4) {
                actorState->unk8C = func_151B8668((s32)actor, arg4, arg5);
            } else {
                actorState->unk8C = NULL;
            }
        } else {
            if (state.positionNode != NULL) {
                func_1516972C(state.positionNode);
            }
            if (state.positionTarget != NULL) {
                func_1516972C(state.positionTarget);
            }
        }
        if (arg0->transform != 0 && (arg0->unk74 & 0xF) != 0xF) {
            if (arg0->type != 0x77 && arg0->type != 0x28) {
                Vec3f start;
                Vec3f middle;
                Vec3f end;
                f32 sizes[2];
                Vec3f outputStart;
                Vec3f outputEnd;
                f32 *inputPointers[2];
                f32 *outputPointers[2];

                start = D_800AA930;
                middle = D_800AA93C;
                end = D_800AA948;
                sizes[0] = func_150ADA68() * 10.0f + 25.0f;
                sizes[1] = func_150ADA68() * 1.0090001f + 2.013f;
                inputPointers[0] = &start.x;
                inputPointers[1] = &middle.x;
                outputPointers[0] = &outputStart.x;
                outputPointers[1] = &outputEnd.x;
                func_15145EA4(inputPointers, outputPointers, arg0->transform + 0x240, 2);
                func_15102B38(arg0, 9, &start, &end, sizes,
                              (func_150ADA20() % 3U) + 8, (func_150ADA20() % 56U) + 0xC8,
                              func_150ADA68() * 204.0f + 601.0f, (s32)&outputStart, 0xFF, 0,
                              -1, arg4, arg5);
                func_15103254((s16)((func_150ADA20() % 3U) + 8),
                              ((func_150ADA20() % 56U) + 0xC8) & 0xFF,
                              func_150ADA68() * 204.0f + 601.0f, &outputEnd, 0xFF, arg4, arg5);
                func_151C1860(&outputEnd, arg4, arg5);
            }
        }
    }
}
s32 func_151C110C(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x18);
    if ((temp_v1 != 0) && (*arg2 != 0)) {
        *(s16 *)((u8 *)arg0 + 2) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x38);
        *(s16 *)((u8 *)arg0 + 4) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x3C);
        *(s16 *)((u8 *)arg0 + 6) = (s16) (s32) *(f32 *)((u8 *)temp_v1 + 0x40);
        return 0;
    }
    *arg6 = 0;
    return 0;
}

typedef struct {
    void *surface;
    u8 pad04[4];
    Vec3f position;
    u8 pad14[0x45];
    u8 status;
    u8 pad5A[0xA];
} Game1ED0F0Collision;

void func_15055A2C(s32, f32, f32, f32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_151C1654(void *, s32, s32, u8, s32);
void func_151BFDA0(void *, f32 *, s32, u8, s32);
void func_151BFE84(void *, void *, void *, s32, u8, s32);
void func_151ABE40(void *, void *, s32, s32, s32);
extern f32 D_800BE9A4;
extern s32 (*D_800E0930)(void *, f32 *, f32 *);

s32 func_151C1180(Game1ED0F0UpdateActor *arg0) {
    Game1ED0F0UpdateState *state;
    f32 scale;
    Vec3f delta;

    state = &arg0->state;
    if (state->lifetime < D_800BE9A4) {
        scale = state->speed * state->lifetime;
    } else {
        scale = state->speed * D_800BE9A4;
    }
    delta.x = state->trace.normal.x * scale;
    delta.y = state->trace.normal.y * scale;
    delta.z = state->trace.normal.z * scale;
    if (D_800E0930 != NULL) {
        Vec3f callbackHit;

        if (D_800E0930(&arg0->position, &delta.x, &callbackHit.x) != 0) {
            func_15055A2C(0, callbackHit.x, callbackHit.y, callbackHit.z, 0);
            func_151C1654(&callbackHit, (s32)&state->trace.normal, (s32)state->object, state->kind, 0);
            func_151BFDA0(&callbackHit, &state->trace.normal.x, (u8)!(state->flags & 1),
                          arg0->screen, arg0->layer);
            return 0;
        }
    }
    if (scale != 0) {
        Game1ED0F0Collision hit;

        func_15081690(state->object, arg0->position.x, arg0->position.y, arg0->position.z,
                      delta.x, delta.y, delta.z, &hit, scale, 1, 0, 1, 3,
                      (s32)&state->query, state->filter);
        if (hit.status >= 2) {
            func_15055A2C(1, hit.position.x, hit.position.y, hit.position.z, 0);
            func_151C1654(&hit.position, (s32)&state->trace.normal, (s32)state->object, state->kind, 0);
            func_151C0098(&hit.position, hit.surface, (u8)!(state->flags & 1),
                          arg0->screen, arg0->layer);
            return 0;
        }
    }
    arg0->position.x += arg0->velocity.x * D_800BE9A4;
    arg0->position.y += arg0->velocity.y * D_800BE9A4;
    arg0->position.z += arg0->velocity.z * D_800BE9A4;
    if (state->flags & 1) {
        scale = state->timer;
        if (scale > 0.0f) {
            state->timer = scale - D_800BE9A4;
            if (state->timer <= 0.0f) {
                func_151ABE40(&state->effectPosition, &state->effectData, 2, arg0->screen, arg0->layer);
            }
        }
    }
    state->lifetime -= D_800BE9A4;
    if (state->lifetime <= 0.0f) {
        if (state->trace.field59 == 1) {
            func_15055A2C(0, state->trace.position.x, state->trace.position.y, state->trace.position.z, 0);
            func_151C1654(&state->trace.position, (s32)&state->trace.normal, (s32)state->object, state->kind,
                          (s32)&state->trace.surface);
            func_151BFE84(&state->trace.surface, &state->trace.position, &arg0->velocity,
                          (u8)!(state->flags & 1), arg0->screen, arg0->layer);
        }
        return 0;
    }
    if (state->positionNode != NULL) {
        Game1ED0F0PositionNode *node = state->positionNode;

        node->position->x = arg0->position.x;
        node->position->y = arg0->position.y;
        node->position->z = arg0->position.z;
    }
    if (state->positionTarget != NULL) {
        state->positionTarget->position = arg0->position;
    }
    return 1;
}
void func_1000FD38(s32 (*)(void *, s32, s32 *, s32, s32, s32, s16 *), s32, s32);

typedef struct { u8 pad0[0x110]; s32 unk110; } Game1ED0F0Obj88;
typedef struct { u8 pad0[0x80]; void *unk80; void *unk84; Game1ED0F0Obj88 *unk88; void *unk8C; } Game1ED0F0Sub170;
void func_151C1570(void *arg0) {
    Game1ED0F0Sub170 *sub = (Game1ED0F0Sub170 *)((u8 *)arg0 + 0x170);

    if (sub->unk80 != NULL) {
        func_1516972C(sub->unk80);
    }
    if (sub->unk84 != NULL) {
        func_1516972C(sub->unk84);
    }
    if (sub->unk88 != NULL) {
        s32 *p = &sub->unk88->unk110;

        *p = 0;
    }
    if (sub->unk8C != NULL) {
        func_1516972C(sub->unk8C);
    }
    func_1000FD38(func_151C110C, (s32)arg0, 0);
}
void func_151C1570(void *arg0);

void func_151C15FC(void *arg0) {
    func_151C1570(arg0);
    func_15132570(arg0);
}
void func_151C1628(void *arg0) {
    func_151C1570(arg0);
    func_1513259C(arg0);
}
void func_151D40D4(void *, s32, s32, s32, s32, s32, s32, s32);
void func_151D42E8(void *, s32, s32, s32, s32);
extern void (*D_800E0934)(s32, s32, s32);

void func_151C1654(void *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    if (D_800E0934 != 0) {
        D_800E0934((s32)*(f32 *)((u8 *)arg0 + 0),
                   (s32)*(f32 *)((u8 *)arg0 + 4),
                   (s32)*(f32 *)((u8 *)arg0 + 8));
    }
    switch (arg3) {
    case 1:
        func_151D42E8(arg0, arg1, arg2, arg4, 0x24);
        return;
    case 2:
        func_151D42E8(arg0, arg1, arg2, arg4, 0x25);
        return;
    case 3:
        func_151D40D4(arg0, arg1, arg2, 0, arg4, 0x16, 0x26, 0);
        return;
    default:
    case 0:
        func_151D40D4(arg0, arg1, arg2, 0, arg4, 0x16, 0x15, 0);
        return;
    }
}


void func_15143134(f32 *, f32 *, s32); /* extern */
extern u8 D_800AA954[];
extern Vec3f D_800AA958[];

void func_151C1798(Game1ED0F0Object *arg0, f32 *arg1) {
    s32 index;
    u8 type;

    type = arg0->type;
    if (type != 0x28) {
        if (type != 0x77) {
            index = 0;
        } else {
            index = 1;
        }
    } else {
        index = 2;
    }
    func_15143134(&D_800AA958[index].x, arg1,
                  (D_800AA954[index] << 6) + arg0->transform);
}
void func_151C1814(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 temp_v1;
    u8 *temp_v0;

    temp_v0 = (void *)(arg0 + 0x170);
    if (arg2 == 0x2D) {
        temp_v1 = *(s32 *)((u8 *)arg1 + 0);
        if (temp_v1 == *(s32 *)((u8 *)temp_v0 + 0x6C)) {
            *(s32 *)((u8 *)temp_v0 + 0x6C) = (s32) *(s32 *)((u8 *)arg1 + 4);
            return;
        }
        if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)temp_v0 + 0x6C)) {
            *(s32 *)((u8 *)temp_v0 + 0x6C) = temp_v1;
        }
    }
}
void func_151C1860(void *arg0, u8 arg1, s32 arg2) {
    Game1ED0F0Particle particle;
    Vec3i position;

    particle.type = 3;
    particle.subtype = -1;
    particle.duration = (func_150ADA20() % 5U) + 5;
    particle.flags = 0;
    position.x = (s32)*(f32 *)((u8 *)arg0 + 0);
    position.y = (s32)*(f32 *)((u8 *)arg0 + 4);
    position.z = (s32)*(f32 *)((u8 *)arg0 + 8);
    func_151602C0((u8 *)&particle, &position.x,
                   (func_150ADA20(arg0) % 11U) + 5,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg1, arg2);
}
s32 func_151C02E4(void *arg0, void *arg1, s32 arg2, void **arg3);

void func_151C1940(void *arg0, void *arg1, s32 *arg2) {
    func_151C02E4(arg0, arg1, *arg2, (void **)((u8 *)arg2 + 4));
}

void func_151C1D5C(void *, Vec3f *, Vec3f *, Game1ED0F0Trace *, f32, s32, s32, s32,
                   s8, s32, Vec3f *, f32 *, Game1ED0F0TraceHit *, s32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);

s32 func_151C196C(Game1ED0F0Trace *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, Vec3f *arg4,
                  void *arg5, s32 arg6, Vec3f *arg7, f32 *arg8, Game1ED0F0TraceHit *arg9, s32 arg10) {
    u8 again = 1;
    u8 hit = 0;
    f32 distance;

    if (arg3 != NULL && arg4 != NULL) {
        arg0->start = *arg3;
        arg0->normal = *arg4;
        func_151C1D5C(arg5, &arg0->start, &arg0->normal, arg0, 0.0f, 0, 0, 1, 3, arg6, arg7, arg8, arg9, arg10);
        if (arg0->field59 == 0) {
            if (arg1->x != arg0->start.x || arg1->y != arg0->start.y || arg1->z != arg0->start.z) {
                arg0->start = *arg1;
                arg0->normal = *arg4;
            } else {
                again = 0;
            }
        } else if (arg1->x != arg0->start.x || arg1->y != arg0->start.y || arg1->z != arg0->start.z) {
            arg0->start = *arg1;
            arg0->normal.x = arg0->position.x - arg1->x;
            arg0->normal.y = arg0->position.y - arg1->y;
            arg0->normal.z = arg0->position.z - arg1->z;
            if (func_15145128(&arg0->normal.x, &arg0->normal.x, &arg0->distance, NULL) == 0) {
                return 0;
            }
        }
    } else {
        arg0->start = *arg1;
        arg0->normal = *arg2;
    }
    if (again) {
        func_151C1D5C(arg5, &arg0->start, &arg0->normal, arg0, 0.0f, 0, 1, 1, 3, arg6, arg7, arg8, arg9, arg10);
        if (arg0->field59 != 0) {
            hit = 1;
        }
    }
    if (hit == 0) {
        distance = 5000.0f;
        arg0->field00 = 0;
        arg0->distance = distance;
        arg0->start = *arg1;
        arg0->normal = *((arg4 != NULL) ? arg4 : arg2);
        arg0->position.x = arg0->start.x + arg0->normal.x * distance;
        arg0->position.y = arg0->start.y + arg0->normal.y * distance;
        arg0->position.z = arg0->start.z + arg0->normal.z * distance;
        arg0->position14 = arg0->position;
        arg0->position20 = arg0->position;
        arg0->field56 = 0;
        arg0->field58 = 0;
        arg0->field59 = 0;
        arg0->field5A = 0;
        arg0->hit = NULL;
        arg0->field60 = 0;
    }
    return 1;
}

void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_151C1D5C(void *arg0, Vec3f *arg1, Vec3f *arg2, Game1ED0F0Trace *arg3,
                   f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s8 arg8, s32 arg9, Vec3f *arg10,
                   f32 *arg11, Game1ED0F0TraceHit *arg12, s32 arg13) {
    f32 epsilon;
    Vec3f position;
    f32 distance;
    s32 again;

    distance = 0.0f;
    *arg11 = 0.0f;
    position = *arg1;
    epsilon = 0.1f;
    do {
        func_15081690(arg0, position.x, position.y, position.z,
                       arg2->x, arg2->y, arg2->z, arg3, arg4,
                       arg5, arg6, arg7, arg8, arg9, arg13);
        distance += arg3->distance;
        if (arg3->hit != 0) {
            u8 *hit = arg3->hit;
            if ((hit[0x4F] & 0x60) == 0x40) {
                position.x = arg3->position.x + arg3->normal.x * epsilon;
                position.y = arg3->position.y + arg3->normal.y * epsilon;
                position.z = arg3->position.z + arg3->normal.z * epsilon;
                *arg10 = arg3->position;
                *arg11 = distance;
                distance += epsilon;
                arg12->height = arg3->position.y;
                arg12->surface = arg3->surface;
                arg12->field18 = arg3->field60;
                arg12->type = 7;
                arg12->subtype = 3;
                arg12->hit = hit;
                again = 1;
            } else {
                again = 0;
            }
        } else {
            again = 0;
        }
    } while (again != 0);
    arg3->start = *arg1;
    arg3->distance = distance;
}
typedef struct {
    s8 field_0;
    s8 pad1;
    s16 field_2;
    s8 field_4;
    s8 field_5;
    s8 field_6;
} Game1ED0F0EventPacket;

void *func_151D8868(s8 *, s32, u8, s32);

void func_151C1FB8(void *arg0) {
    Game1ED0F0EventPacket packet;

    if (*(void **)((u8 *)arg0 + 0x318) != 0) {
        packet.field_0 = 1;
        packet.field_2 = (func_150ADA20(arg0) & 7) + 0xD;
        packet.field_5 = 1 << *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x318) + 0x23D);
        packet.field_4 = (func_150ADA20(arg0) % 3U) + 6;
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}

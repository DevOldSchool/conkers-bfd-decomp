#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_124260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 */

void func_150F739C(TimedEffect *arg0);

void func_150F6DB0(struct127 *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = arg0->unique_id;
    func_151494E0(&sp, 0x3E);
}

typedef struct Game124260Spawn {
    void *owner;
    u8 channel;
    u8 pad5[3];
    void *children[2];
    u8 pad10[0x64];
    u8 active;
    u8 pad75[3];
} Game124260Spawn;

typedef struct Game124260Descriptor {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 duration;
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    u8 secondary[4];
    u8 opacity;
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
    u8 field60;
    u8 field61;
    s8 updateCallback;
    s8 expiredCallback;
    u8 drawCallback;
    u8 callbackSet;
    u8 viewMask;
    u8 pad67;
    s16 minSize;
    u8 pad6A[2];
    f32 maxSize;
} Game124260Descriptor;

void *memcpy(void *, const void *, u32);

typedef struct Game124260Owner {
    s32 live;
    u8 pad4[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 channel;
} Game124260Owner;

typedef struct Game124260Child {
    u8 pad0[0x40];
    Vec3f position;
    u8 pad4C[0x28];
    s8 mode;
} Game124260Child;

typedef struct Game124260Root {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D;
    s16 status;
    u8 pad10[0x18];
    Game124260Spawn state;
} Game124260Root;

void *func_150F6DE4(Game124260Owner *owner) {
    Game124260Spawn spawn;
    Game124260Root *result;
    u8 i;

    spawn.owner = owner;
    spawn.channel = owner->channel;
    for (i = 0; i < 2; i++) {
        spawn.children[i] = 0;
    }
    spawn.active = 0;
    result = timer_callback_object_create(300, -1, 0x43, -1, 0, 0x37, 0x78, 255, 1);
    if (result != 0) {
        Game124260Spawn *target = &result->state;

        memcpy(target, &spawn, sizeof(spawn));
        // RULE-EXCEPTION: block, descriptor is scoped after the spawn copy so addiu $s0,$sp,0x3C stays at 0x150F6E90; declared in the if body scores 600
        {
            Game124260Descriptor descriptor;

            descriptor.modes = 0x4417;
            descriptor.geometrySet = 0x200004;
            descriptor.geometryClear = 0;
            descriptor.duration = 300;
            descriptor.frame = 0;
            descriptor.frameSpeed = 0;
            descriptor.color[0] = 255;
            descriptor.color[1] = 255;
            descriptor.color[2] = 255;
            descriptor.color[3] = 255;
            descriptor.opacity = 255;
            descriptor.halfHeight = 1511.0f;
            descriptor.halfWidth = 1511.0f;
            descriptor.position = gVectorZero;
            descriptor.offset = gVectorZero;
            descriptor.velocity = gVectorZero;
            descriptor.fadeTime = 1;
            descriptor.fadeRate = 255;
            descriptor.field22 = 1;
            descriptor.flags = 0x64C000;
            descriptor.field60 = 8;
            descriptor.field61 = 6;
            descriptor.updateCallback = -1;
            descriptor.expiredCallback = -1;
            descriptor.drawCallback = 3;
            descriptor.callbackSet = 0;
            descriptor.visibility = 0;
            descriptor.viewMask = 255;
            descriptor.minSize = 10;
            descriptor.texture = 100;
            descriptor.secondary[0] = 0;
            descriptor.secondary[1] = 0;
            descriptor.secondary[2] = 255;
            descriptor.secondary[3] = 255;
            descriptor.gravity = 0.0f;
            descriptor.field24 = 1.0f;
            descriptor.maxSize = 20.0f;
            target->children[0] = func_15130280(&descriptor, 1, 0, 0, result->unk_C, result->group);
            descriptor.secondary[0] = 255;
            descriptor.secondary[1] = 0;
            descriptor.secondary[2] = 0;
            descriptor.secondary[3] = 255;
            target->children[1] = func_15130280(&descriptor, 1, 0, 0, result->unk_C, result->group);
        }
    }
    return result;
}

void func_15145740(void *, void *, void *, void *, f32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_150F706C(Game124260Root *arg0) {
    Game124260Spawn *state;
    Game124260Owner *owner;
    struct {
        Vec3f copied;
        Vec3f position;
    } work;

    owner = arg0->state.owner;
    state = &arg0->state;
    if (owner->live == 0 || owner->channel != state->channel) {
        arg0->status = -1;
        return;
    }
    if (D_800C35EA[0] == 1) {
        if (state->children[0] != 0 && state->children[1] != 0) {
            ((Game124260Child *)state->children[0])->mode = 3;
            ((Game124260Child *)state->children[1])->mode = 3;
        }
    } else {
        work.position.x = owner->position.x;
        work.position.y = owner->position.y + 46.0f;
        work.position.z = owner->position.z;
        func_15145740(owner, D_800D9A50, 0, 0, 0.0f);
        D_800D9A50[0] *= 0.001f;
        D_800D9A50[1] *= 0.001f;
        D_800D9A50[2] *= 0.001f;
        func_15081690(owner, work.position.x, work.position.y, work.position.z,
            D_800D9A50[0], D_800D9A50[1], D_800D9A50[2], state->pad10,
            5000.0f, 0, 0, 1, -1, 0, 0);
        state->active |= 1;
        if (state->children[0] != 0 && state->children[1] != 0) {
            if (state->pad10[0x59] == 0) {
                ((Game124260Child *)state->children[1])->mode = 3;
                ((Game124260Child *)state->children[0])->mode =
                    ((Game124260Child *)state->children[1])->mode;
                return;
            }
            work.copied = *(Vec3f *)(state->pad10 + 8);
            ((Game124260Child *)state->children[1])->position = work.copied;
            ((Game124260Child *)state->children[0])->position = work.copied;
            if (state->pad10[0x59] == 1) {
                ((Game124260Child *)state->children[0])->mode = -1;
                ((Game124260Child *)state->children[1])->mode = 3;
                return;
            }
            if (func_1506196C(*(struct127 **)state->pad10, 0) < 255) {
                ((Game124260Child *)state->children[0])->mode = -1;
                ((Game124260Child *)state->children[1])->mode = 3;
                return;
            }
            func_1502EA98(*(struct127 **)state->pad10, 255, 0, 0, 127, 0, 16);
            ((Game124260Child *)state->children[0])->mode = 3;
            ((Game124260Child *)state->children[1])->mode = -1;
        }
    }
}
void func_15149514(s32, u8, s32, s32, s32);

void func_150F7310(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *owner;

    owner = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x3E) {
        if (arg1->subject.address == (s32)owner->actor) {
            goto hit;
        }
        if (arg1->unk_04.key == owner->actorKey) {
        hit:
            effect_destroy(arg0);
        }
    } else {
        func_15149514((s32) arg1, arg2, (s32) &owner->actor, (s32) &owner->actorKey, (s32) arg0);
    }
}
/* Call context: func_1514EDF0: unique active project prototype */

void func_150F739C(TimedEffect *arg0) {
    s32 var_s0;
    void *temp_a0;
    Game124260Spawn *state;

    state = (Game124260Spawn *)(arg0 + 1);
    var_s0 = 0;
    do {
        temp_a0 = state->children[var_s0];
        if (temp_a0 != 0) {
            effect_destroy(temp_a0);
        }
        var_s0++;
        var_s0 &= 0xFF;
    } while (var_s0 < 2);
    func_1514EDF0(arg0, state->owner);
}
void func_150F740C(void *arg0) {
    func_150F739C(arg0);
    func_1514933C(arg0);
}
void func_150F7438(void *arg0) {
    func_150F739C(arg0);
    func_15149368(arg0);
}

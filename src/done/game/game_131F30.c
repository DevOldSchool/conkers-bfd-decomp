#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_131F30.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct Game131F30Choices {
    u8 bytes[9];
} Game131F30Choices;

typedef struct Game131F30Color { s32 value; } Game131F30Color;

typedef struct Game131F30Factor { f32 value; } Game131F30Factor;

/* Three nine-entry choice lists for placed objects 0xF9, 0xF8 and 0xF7 (func_15104A80), then the one model id and scale of func_1510558C.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game131F30Choices D_800A2380 = { { 0, 1, 2, 3, 4, 5, 15, 16, 17 } };
const Game131F30Choices D_800A238C = { { 6, 7, 8, 24, 25, 26, 18, 19, 20 } };
const Game131F30Choices D_800A2398 = { { 9, 10, 11, 12, 13, 14, 21, 22, 23 } };
const Game131F30Color D_800A23A4 = { 133 };
const Game131F30Factor D_800A23A8 = { 0.1f };

typedef struct Game131F30Request {
    s32 count;
    Game131F30Choices *choices;
    void *selected;
} Game131F30Request;

void func_15104A80(PlacedObject *arg0) {
    struct127 *selected;
    s32 mask;
    s32 index;

    selected = NULL;
    {
        s32 player = arg0 - gPlacedObjects;

        mask = D_800DBF94[player];

        if (mask != 0) {
            for (index = 0; index < 0x19 && selected == NULL; index++) {
                if ((gActors[index].interaction_state != 0) && (mask & (1U << index))) {
                    selected = &gActors[index];
                }
            }
        }
    }
    if ((arg0->objectId == 0xF9) || (arg0->objectId == 0xF8) || (arg0->objectId == 0xF7)) {
        Game131F30Request request;

        request.selected = selected;
        if (arg0->objectId == 0xF9) {
            Game131F30Choices choicesF9 = D_800A2380;

            request.count = 9;
            request.choices = &choicesF9;
        } else if (arg0->objectId == 0xF8) {
            Game131F30Choices choicesF8 = D_800A238C;

            request.count = 9;
            request.choices = &choicesF8;
        } else if (arg0->objectId == 0xF7) {
            Game131F30Choices choicesF7 = D_800A2398;

            request.count = 9;
            request.choices = &choicesF7;
        }
        func_151494E0(&request, 0x35);
    } else if (arg0->objectId == 0xF6) {
        // RULE-EXCEPTION: frame, the reference reserves homes at sp+0x1C..0x20 below single.selected (sp+0x24) that no instruction touches; without this local the frame is 0x60 not 0x68 (score 117); an unused s32[2] also scores 0
        Game131F30Request single;

        single.selected = selected;
        func_151494E0(&single.selected, 0x38);
    }
}
typedef struct Game104C44Beam {
    s16 life;
    s8 enabled;
    u8 pad3;
    Vec3f position, axis0, axis1, contact;
    s8 flag;
    u8 pad35[3];
    s32 count;
    f32 width, scale;
    s16 lower, upper;
    u8 color[4];
    s8 mode;
    u8 pad4D[3];
} Game104C44Beam;
typedef struct Game104C44State {
    void *owner;
    f32 pending;
    s16 timer;
    u8 padA[2];
    Vec3f position;
    f32 radius, height, contactHeight;
    u8 pad24[0x20];
    s16 *shape;
} Game104C44State;
typedef struct Game104C44Pair { f32 x, z; } Game104C44Pair;
struct Game133190Object;
struct Game133190Object *func_15105CE0(Game104C44Beam *, s32, u8, s32);
s32 func_15046C80(f32 *, u16, f32, void *);
s32 sound_stop_dynamic();
s32 D_1000EF40(void *, s32, s32 *, s32, s32, s32, s16 *);
f32 func_150ADA68(void);

typedef struct Game104C44Actor {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[0x1B];
    Game104C44State state;
} Game104C44Actor;

void func_15104C44(Game104C44Actor *arg0) {
    Game104C44State *state;

    state = &arg0->state;
    if (state->timer >= 0) {
        state->timer -= gFrameTicks;
        if (state->timer < 0) {
            sound_stop_dynamic(D_1000EF40, state->owner, 0);
        }
        if (func_151464B8(state->shape) == 0) {
            state->pending += (0.19700001f + func_150ADA68() * 0.3f) * gFrameTimeStep;
            if (state->pending > 1.0f) {
                Game104C44Beam beam;
                Vec3f point;
                Game104C44Pair first;
                Game104C44Pair second;

                point.y = state->position.y + state->height;
                beam.enabled = 1;
                beam.flag = -1;
                beam.lower = 3;
                beam.upper = 4;
                beam.mode = 0;
                beam.scale = 45.0f;
                beam.width = 25.0f;
                beam.position.x = state->position.x;
                beam.position.y = state->position.y + state->height;
                beam.position.z = state->position.z;
                beam.axis0.y = state->position.y + state->height - 180.0f;
                beam.color[0] = 0x61;
                beam.color[1] = 0xF2;
                beam.color[2] = 0xFF;
                do {
                    math_polar_to_xy(func_150ADA20() & 0xFF, (func_150ADA68() * 0.5f + 0.5f) * state->radius, &point.x, &point.z);
                    point.x += state->position.x;
                    point.z += state->position.z;
                    if (func_15046C80(&point.x, 0, state->position.y, &state->contactHeight) != 0) {
                        math_polar_to_xy(func_150ADA20() & 0xFF, func_150ADA68() * 220.0f, &first.x, &first.z);
                        math_polar_to_xy(func_150ADA20() & 0xFF, func_150ADA68() * 220.0f, &second.x, &second.z);
                        beam.axis0.x = state->position.x + first.x;
                        beam.axis0.z = state->position.z + first.z;
                        beam.contact.x = point.x;
                        beam.contact.y = state->contactHeight;
                        beam.contact.z = point.z;
                        beam.axis1.x = point.x + second.x;
                        beam.axis1.y = beam.contact.y + 180.0f;
                        beam.axis1.z = point.z + second.z;
                        beam.life = func_150ADA20() % 13U + 8;
                        beam.color[3] = func_150ADA20() % 156U + 0x64;
                        beam.count = func_150ADA20() % 3U + 5;
                        func_15105CE0(&beam, 0, arg0->unk_C, arg0->group);
                    }
                    state->pending -= 1.0f;
                } while (state->pending > 1.0f);
            }
        }
    }
}

typedef struct struct205 { u8 pad0[0x14]; u8 unk14; } struct205;
typedef struct struct206 { struct205 *owner; u16 unk4; u8 pad6[2]; s16 unk8; u8 padA[2]; u8 unkC; u8 padD[0x63]; s32 *unk70; } struct206;
typedef struct struct207 { u8 pad0[0x28]; struct206 *unk28; } struct207;

void func_15104FF8(struct207 *arg0, s32 arg1, u8 arg2) {
    struct206 *m = (struct206 *)&arg0->unk28;
    if ((arg2 == 0x38) && (m->owner->unk14 == 1)) {
        m->unk8 = 300;
        sound_stop_dynamic(D_1000EF40, (struct205 *)((s32)m->owner), 0);
        func_1000FA64(
            0x236,
            ((s16 *)m->owner)[0],
            ((s16 *)m->owner)[1],
            ((s16 *)m->owner)[2],
            0x4000,
            0x5DC,
            0x3E8,
            D_1000EF40,
            m->owner,
            0,
            8,
            0);
    }
}
typedef struct Game131F30Burst {
    f32 scales[5];
    s16 count;
    s16 field16;
    s16 field18;
    s16 field1A;
    s16 field1C;
    s32 field20;
    s32 field24;
    u8 color[5];
} Game131F30Burst;
typedef struct Game131F30Spark {
    struct205 *owner;
    s16 timer;
    u8 pad6[2];
    f32 pending;
    Vec3f points[4];
    Vec3f spans[4];
    s16 *shape;
    s32 unk_70;             // of event 0x38
} Game131F30Spark;
s32 func_15106F98(Vec3f *, Vec3f *, s32, Game131F30Burst *, f32, u8, u8, s32);

void func_151050B0(TimedEffect *arg0) {
    Game131F30Spark *spark;
    Game131F30Burst burst;
    Vec3f from;
    Vec3f to;
    u8 first;
    u8 second;
    f32 t;

    spark = (Game131F30Spark *)(arg0 + 1);
    if (spark->timer < 0) {
        spark->owner->unk14 = 1;
        return;
    }
    spark->owner->unk14 = 0;
    spark->timer -= gFrameTicks;
    if (spark->timer < 0) {
        func_151494E0(NULL, 0x39);
        func_151494E0(NULL, 0x4B);
    }
    if (func_151464B8(spark->shape) == 0) {
        spark->pending += (0.040000003f + func_150ADA68() * 0.07f) * gFrameTimeStep;
        if (spark->pending > 1.0f) {
            burst.scales[0] = 10.0f;
            burst.scales[1] = 15.0f;
            burst.scales[2] = 20.0f;
            burst.scales[3] = 44.0f;
            burst.scales[4] = 37.0f;
            burst.count = 100;
            burst.field16 = 0;
            burst.field18 = 10;
            burst.field1A = 1;
            burst.field1C = 10;
            burst.field20 = 4;
            burst.field24 = 2;
            burst.color[0] = 0x7E;
            burst.color[1] = 0xF9;
            burst.color[2] = 0xFF;
            burst.color[3] = 0x37;
            burst.color[4] = 0xC8;
            do {
                first = func_150ADA68() * 3.0f;
                second = func_150ADA68() * 2 + 1 + first;
                if (second >= 4) {
                    second -= 4;
                }
                t = func_150ADA68();
                from.x = spark->points[first].x + spark->spans[first].x * t;
                from.y = spark->points[first].y + spark->spans[first].y * t;
                from.z = spark->points[first].z + spark->spans[first].z * t;
                t = func_150ADA68();
                to.x = spark->points[second].x + spark->spans[second].x * t;
                to.y = spark->points[second].y + spark->spans[second].y * t;
                to.z = spark->points[second].z + spark->spans[second].z * t;
                func_15106F98(&from, &to, 3, &burst, 0.32500002f, 2, arg0->unk_0C, arg0->link.group);
                spark->pending -= 1.0f;
            } while (spark->pending > 1.0f);
        }
    }
}

void func_1510550C(s32 arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x4B) {
        effect_destroy((u8 *)arg0);
    }
}
void func_15105548(TimedEffect *arg0, s32 *arg1, u8 arg2) {
    Game131F30Spark *temp_v0;

    temp_v0 = (Game131F30Spark *)(arg0 + 1);
    if ((arg2 == 0x38) && (temp_v0->owner->unk14 == 1)) {
        temp_v0->unk_70 = *arg1;
        temp_v0->timer = 0x12C;
    }
}
typedef struct Game131F30Surface { s16 values[9]; } Game131F30Surface;
typedef struct Game131F30Descriptor {
    s32 countBase, countRange;
    Vec3f position, normal;
    Game131F30Surface surface;
    u8 pad32[2];
    f32 spread, speedBase, speedRange, gravityBase, gravityRange;
    s16 duration, lifeRange;
    f32 sizeBase, sizeRange, spinRange;
} Game131F30Descriptor;
typedef struct Game131F30Part {
    u8 pad0[0x30];
    Vec3f position;
    u8 pad3C[0x24];
    Vec3f velocity;
    Game131F30Surface surface;
    u8 pad7E[0xA];
    s32 flags;
} Game131F30Part;
typedef struct Game131F30Emitter {
    u8 pad0, group, pad2[0xA], mode, padD[0x103];
    Game131F30Part part;
} Game131F30Emitter;

s32 func_15102920(f32, s32, void *, void *, s16, u8, u8, s32, u8, s32);
f32 func_150ADA68(void);
void func_151C329C(void *, u8, s32);
void func_15151D6C(Game131F30Descriptor *, Game131F30Color *, Game131F30Factor *, u32, u8, s32);

void func_1510558C(Game131F30Emitter *arg0) {
    Game131F30Part *part;
    u32 flags;
    struct {
        Game131F30Factor factor;
        Game131F30Color color;
        Game131F30Descriptor descriptor;
    } work;
    u32 lifetime;
    u32 random;
    f32 fraction;

    part = &arg0->part;
    fraction = func_150ADA68();
    random = func_150ADA20();
    lifetime = func_150ADA20() % 81U + 0x32;
    func_15102920(fraction * 25.0f + 15.0f, ((random % 56U) + 0xC8) & 0xFF,
                  &part->surface, &part->position, lifetime, 1, 1,
                  part->flags, arg0->mode, arg0->group);
    flags = part->flags;
    if ((flags & 0x1F) == 9) {
        if (func_150ADA68() < 0.4f) {
            func_151C329C(&part->position, arg0->mode, arg0->group);
        }
    } else {
        if (func_150ADA68() < 0.1f) {
            func_151C329C(&part->position, arg0->mode, arg0->group);
        }
        if (func_150ADA68() < 0.4f) {
            work.color = D_800A23A4;
            work.factor = D_800A23A8;
            work.descriptor.countBase = 1;
            work.descriptor.countRange = 3;
            work.descriptor.position = part->position;
            work.descriptor.normal.x = -part->velocity.x;
            work.descriptor.normal.y = -part->velocity.y;
            work.descriptor.normal.z = -part->velocity.z;
            work.descriptor.surface = part->surface;
            work.descriptor.spread = 614.0f;
            work.descriptor.speedBase = 0.009000001f;
            work.descriptor.duration = 15;
            work.descriptor.lifeRange = 15;
            work.descriptor.speedRange = 0.010000001f;
            work.descriptor.gravityBase = -0.90400004f;
            work.descriptor.gravityRange = 0.395f;
            work.descriptor.sizeBase = 0.060000002f;
            work.descriptor.sizeRange = 0.142f;
            work.descriptor.spinRange = 25.777f;
            func_15151D6C(&work.descriptor, &work.color, &work.factor, 1, arg0->mode, arg0->group);
        }
    }
}


void func_151058B4(TimedEffect *);

void func_15105848(TimedEffect *arg0, s32 arg1, u8 arg2) {
    u8 *part = (u8 *)(arg0 + 1);

    if ((s32)arg2 == 0x38) {
        func_151058B4(arg0);
        part[0xC] = part[0xC] | 1;
        return;
    }
    if ((s32)arg2 == 0x39) {
        part[0xC] = part[0xC] & ~1;
    }
}
typedef struct Game131F30Handle {
    s16 *shape;
    f32 scale;
    s16 *visibility;
    u8 flags;
} Game131F30Handle;

typedef struct Game131F30Spawn {
    Vec3f position;
    s16 lifetime, flags;
    s32 callbackSet;
    s8 updateCallback3, capacity;
} Game131F30Spawn;

typedef struct Game131F30Motion {
    f32 size;
    Vec3f velocity;
    f32 spread;
    u8 field14, field15, field16, field17, field18, field19, field1A;
    u8 field1B, field1C, field1D, field1E, field1F, field20, field21;
    s32 flags, mode;
    s16 duration, period, repeat;
    u8 field32;
    f32 scale;
    s8 field38, field39;
} Game131F30Motion;

void func_151432BC(void *, f32 *, f32 *, f32 *, f32 *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *func_1515C2F0(void *, void *, s32, s32, u8, s32);

void func_151058B4(TimedEffect *arg0) {
    f32 count;
    Game131F30Handle *handle;
    Game131F30Motion *m;
    Game131F30Spawn spawn;
    Game131F30Motion motion;
    f32 upper;
    f32 lower;

    if (func_151464B8(((Game131F30Handle *)(arg0 + 1))->visibility) == 0) {
        handle = (Game131F30Handle *)(arg0 + 1);
        count = (func_150ADA68() * 0.0013f + 0.0018999999f) * handle->scale;
        if (count > 1.0f) {
            spawn.flags = 0x15;
            spawn.callbackSet = 0xA;
            spawn.updateCallback3 = -1;
            motion.field14 = 4;
            motion.field15 = 2;
            motion.field16 = 3;
            motion.field17 = 0x61;
            motion.field18 = 0xF2;
            motion.field19 = 0xFF;
            motion.field1B = 0xFF;
            motion.field1C = 0xFF;
            motion.field1D = 0xFF;
            motion.field1E = 0xFF;
            motion.field1F = 0xFF;
            motion.field20 = 3;
            motion.field21 = 0x24;
            motion.flags = 0x200005;
            motion.mode = 0x60600;
            motion.duration = 0x14;
            motion.period = 0xC;
            motion.repeat = 1;
            motion.field32 = 0;
            motion.scale = 1.0f;
            motion.field38 = -1;
            motion.field39 = 0;
            spawn.position.y = handle->shape[1];
            m = &motion;
            do {
                motion.field1A = func_150ADA20() % 101U + 0x9B;
                spawn.capacity = (func_150ADA20() & 3) + 3;
                func_151432BC(handle->shape, &spawn.position.x, &spawn.position.z, &upper, &lower);
                spawn.lifetime = func_150ADA20() % 31U + 0x1E;
                motion.size = func_150ADA68() * 10.13f + 7.3999996f;
                math_spherical_to_vector(func_150ADA20() & 0xFF, func_150ADA20() % 22U - 0x36,
                              func_150ADA68() * 20.0f + 30.0f, &motion.velocity);
                motion.spread = func_150ADA68() * 1.4860001f + -3.048f;
                func_1515C2F0(&spawn, NULL, (s32)m, 0,
                              arg0->unk_0C, arg0->link.group);
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
}
void func_1508B20C(f32, f32, f32, s32);

void func_15105BC8(TimedEffect *arg0) {
    s16 *shape;

    if (((Game131F30Handle *)(arg0 + 1))->flags & 1) {
        shape = ((Game131F30Handle *)(arg0 + 1))->shape;
        func_1508B20C((f32)shape[0], (f32)shape[1],
                       (f32)shape[2], 0x43FA0000);
    }
}
typedef struct Game131F30Effect {
    EffectLink link;
    u8 padC[7];
    u8 unk_13;
    u8 pad14[0x14];
    s32 unk_28;
} Game131F30Effect;

void *func_15105C24(s32 arg0) {
    u8 var_v0;
    u8 var_v1;
    EffectLink *var_a0;
    EffectLink *(*table)[104];

    table = gEffectLists; var_v0 = 0; loop_1: var_v1 = 0; loop_2: var_a0 = table[var_v1][D_800A5770[var_v0]];
    if (var_a0 != 0) {
loop_3:
        if ((((Game131F30Effect *)var_a0)->unk_13 == 0x2E) &&
            (arg0 == ((Game131F30Effect *)var_a0)->unk_28)) {
            return var_a0;
        }
        var_a0 = var_a0->next;
        if (var_a0 == 0) {
            goto block_7;
        }
        goto loop_3;
    }
block_7:
    var_v1++;
    if (var_v1 >= 2) {
        var_v0++;
        if (var_v0 >= 2) {
            return 0;
        }
        goto loop_1;
    }
    goto loop_2;
}

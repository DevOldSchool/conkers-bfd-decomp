#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DBA60.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct GameDBA60Entry {
    u8 attachPoint;
    u8 pad_1;
    s16 initialTimer;
} GameDBA60Entry;

/* The five emitters func_150AEB9C attaches to a character: the attachment point and the emitter's kind.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const GameDBA60Entry D_8009F760[5] = { { 0, 0, 0 }, { 16, 0, 18 }, { 23, 0, 24 }, { 25, 0, 40 }, { 26, 0, 50 } };

typedef struct GameDBA60Camera {
    u8 pad00[0x2C];
    s32 flags2C;
    u8 pad30[0x54];
    u32 flags84;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[0x7C];
    s16 mode1B4;
} GameDBA60Camera;
s32 func_1509BE40(s32, s32, s32, ...);
void func_151254F4(void *, s32);
void func_15124B18(u8 *);

void level_the_windmill_camera_update(GameDBA60Camera *arg0) {
    s32 flags;

    if (!(gTaskDoneBits[TASK_ROLL_AND_RAT >> 3] & (1 << (TASK_ROLL_AND_RAT & 7)))) {
        if (func_1509BE40(0, 0x2000, 0xBB) != -1) {
            if (func_15123934(arg0, arg0->flags2C, 0, arg0->angleOffsetPreset, CAMERA_SLOT_PICKED_UP) != 0) {
                arg0->flags84 |= 0x01000000;
                func_151254F4(arg0, D_800CC335 - 1);
            }
        } else if (func_151239CC(arg0, CAMERA_SLOT_PICKED_UP) != 0) {
            func_151254F4(arg0, 0);
        }
    }
    arg0->flags84 &= ~0x4000;
    if (!(gTaskDoneBits[TASK_THE_SAD_BEES_HIVE >> 3] & (1 << (TASK_THE_SAD_BEES_HIVE & 7)))) {
        if (func_1509BE40(1, 0x2000, 0x95, func_1509BE40(0, 0x2014, 0xB7) | 0x2000) != 0) {
            arg0->flags84 |= 0x01000000;
            flags = arg0->flags2C;
            if ((flags & 1) && (func_15123934(arg0, flags, 0, arg0->angleOffsetPreset, CAMERA_SLOT_NORMAL) != 0)) {
                arg0->mode1B4 = 3;
                arg0->flags84 &= ~4;
                func_15124B18((u8 *)arg0);
            }
        } else if (func_151239CC(arg0, CAMERA_SLOT_NORMAL) != 0) {
            func_15124B18((u8 *)arg0);
            arg0->flags84 &= 0xFEFFFFFF;
        }
    }
    if (func_1509BE40(1, 0x4082, 6, 0x9000) != 0) {
        arg0->flags84 |= 0x10000;
        return;
    }
    arg0->flags84 &= 0xFFFEFFFF;
}
typedef struct GameDBA60Emitter {
    u8 pad00;
    u8 group;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[0x1B];
    struct GameDBA60Link {
        struct127 *owner;
        u8 ownerId;
        u8 attachPoint;
    } link;
} GameDBA60Emitter;

typedef struct GameDBA60Spawn {
    f32 x, y, z;
    s16 lifetime, flags;
    s32 callbackSet;
    u8 updateCallback3, capacity;
} GameDBA60Spawn;

typedef struct GameDBA60Motion {
    f32 width, vx, vy, vz, gravity;
    f32 field14;
    u8 flags, texture, intensity, alpha;
    u8 pad1C[4];
} GameDBA60Motion;

typedef struct GameDBA60Options {
    s32 renderFlags, geometrySet, geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode;
} GameDBA60Options;

/* func_15167D84 copies the full 0x38-byte descriptor. */
typedef struct GameDBA60Particle {
    s32 resource;
    s32 field04;
    s32 field08;
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz, field1A;
    u8 fx, fz, fy;
    u8 callback;
    s16 vy, gravity, scaleX, scaleY, lifetime;
    u8 fade, field2B;
    u8 red, green, blue, alpha;
    u8 env0, env1, env2;
    u8 pad33;
    s16 flags;
    u8 pad36[2];
} GameDBA60Particle;

f32 func_150ADA68(void);

void func_150AE790(GameDBA60Emitter *arg0) {
    struct GameDBA60Link *link;
    struct127 *owner;
    GameDBA60Spawn spawn;
    GameDBA60Motion motion;
    s32 count;
    GameDBA60Options options;
    f32 speed;
    f32 sinAngle, cosAngle, sinPitch, cosPitch;
    f32 horizontal;
    GameDBA60Particle particle;
    u8 angle;
    f32 duration;
    u8 pitch;
    f32 distance;

    link = &arg0->link;
    if (arg0->link.owner != NULL) {
        owner = link->owner;
        if (owner->interaction_state != 0) {
            if (owner->jointMatrices != NULL && owner->unique_id == link->ownerId) {
                func_15142314((void *)(s32)owner->jointMatrices, link->attachPoint, &spawn.x);
                spawn.callbackSet = 1;
                spawn.flags = 1;
                motion.texture = 0;
                motion.intensity = 0xFF - ((link->owner->groundMaterial >> 5) & 3) * 64;
                motion.field14 = link->owner->groundY;
                motion.flags = 8;
                motion.alpha = 0xFF;
                count = func_150ADA20() % 9U + 12;
                options.renderFlags = 0;
                options.geometrySet = 1;
                options.geometryClear = 0x160600;
                options.renderMode = 3;
                options.combineMode = 0x10;
                options.renderFlags2 = 0x80;
                options.renderFlags3 = 0x20;
                options.primMode = 0;
                options.envMode = 9;
                for (; count != 0; count--) {
                    angle = func_150ADA20() & 0xFF;
                    pitch = func_150ADA20() % 51U;
                    sinAngle = effect_cos_byte(angle);
                    cosAngle = effect_cos_byte(angle - 0x40);
                    sinPitch = effect_cos_byte(pitch);
                    cosPitch = effect_cos_byte(pitch - 0x40);
                    speed = func_150ADA68() * 0.5f + 18.8f;
                    spawn.capacity = 4;
                    spawn.lifetime = (func_150ADA20() & 0xF) + 0x23;
                    motion.width = func_150ADA68() * 2.3f + 2.9f;
                    motion.gravity = func_150ADA68() * 0.1f + 0.7f;
                    horizontal = speed * sinPitch;
                    motion.vx = horizontal * cosAngle;
                    motion.vy = -speed * cosPitch;
                    motion.vz = horizontal * sinAngle;
                    func_15147DA0(&spawn, &motion, 0, 1, 2, 0, 0, 0, 0, 0, 0,
                                  &options, 0, arg0->field0C, arg0->group);
                }
                duration = func_150ADA68() + 2.5f;
                distance = func_150ADA68() * 200.0f + 600.0f;
                particle.field1A = distance;
                particle.scaleY = 0;
                particle.field04 = distance / duration;
                particle.scaleX = 0;
                particle.red = 0xFF;
                particle.green = 0xFF;
                particle.blue = 0xFF;
                particle.env0 = 0;
                particle.env1 = 0;
                particle.env2 = 0;
                particle.lifetime = 0x64;
                particle.alpha = 0xFF;
                particle.resource = D_8008CB14;
                particle.fade = 0;
                particle.frame = 0;
                particle.step = 0;
                particle.x = spawn.x;
                particle.y = spawn.y;
                particle.z = spawn.z;
                particle.fx = 0;
                particle.fy = 0;
                particle.fz = 0;
                particle.vx = 0;
                particle.vz = 0;
                particle.gravity = 0;
                particle.vy = 0;
                particle.callback = 0xB;
                particle.flags = 0;
                particle.field2B = 0;
                particle.field08 = 0;
                func_15167D84(&particle, 0, 0, -1, arg0->field0C, arg0->group);
            }
        }
    }
}
typedef struct GameDBA60EntryList {
    s32 count;
    const GameDBA60Entry *entries;
} GameDBA60EntryList;

void func_15001A08(void);
void func_15001B08(void);
extern GameDBA60EntryList D_800886E0[];

void func_150AEB9C(struct127 *owner) {
    u32 *cursor;
    u32 end;
    u32 checksum;
    s32 set;
    s32 i;

    // RULE-EXCEPTION: constant-only local, the reference keeps set in s3 (or s3,zero,zero at 0x150AEBBC; sll t8,s3,3 at 0x150AEC68); indexing [0] scores 2308
    set = 0;
    if (owner != NULL) {
        // RULE-EXCEPTION: constant-only local, the bound gets its own register (addiu a0,a1,%lo(func_15001B08) at 0x150AEBC8); an inline bound scores 45
        end = (u32)func_15001B08;
        checksum = 0;
        for (cursor = (u32 *)func_15001A08; (u32)cursor < end; cursor++) {
            checksum ^= *cursor;
            checksum <<= 1;
        }
        if (checksum != 0xB4E42D60) {
            gEffectLists[0][35] = NULL;
            gEffectLists[1][35] = NULL;
        }
        for (i = 0; i < D_800886E0[set].count; i++) {
            GameDBA60Emitter *effect = timer_callback_object_create_without_draw_callback(D_800886E0[set].entries[i].initialTimer, 0, -1, 1, 0x27, 8, 0xFF, 0);
            if (effect != NULL) {
                struct GameDBA60Link *link = &effect->link;

                link->owner = owner;
                link->ownerId = owner->unique_id;
                link->attachPoint = D_800886E0[set].entries[i].attachPoint;
            } else {
                // RULE-EXCEPTION: branch order, the stores sit in the taken arm; if (effect == NULL) return; scores 1420 (s3 for set is dropped, sw s2,44(sp) at 0x150AEBA0 moves)
                return;
            }
        }
    }
}

void func_150AECCC(void *arg0) {
    Game1C0840Effect *effect = arg0;

    effect->packet.unk_86 += effect->packet.unk_84 * gFrameTicks;
    if (effect->packet.unk_86 >= 0x1401) {
        effect->packet.unk_86 = 0x1400;
    }
    effect->packet.y -= (effect->packet.unk_86 >> 8);
    effect->packet.halfHeight += gFrameTicks;
    if (effect->packet.halfHeight >= 0x1A) {
        effect->packet.halfHeight = 0x19;
    }
}

void func_150AED4C(Game1944C0MovingEffect *arg0) {
    s32 value;
    s32 limit;

    arg0->scaleX += arg0->unk_14 * (u32)gFrameTicks;
    value = arg0->scaleX;
    limit = arg0->unk_2A;
    if (limit < value) {
        arg0->scaleX = limit;
        arg0->fade = 0x46;
        value = arg0->scaleX;
    }
    arg0->scaleY = value;
}
s32 func_150AED9C(TrailEffect *arg0) {
    s32 value;
    TrailMotion *motion;

    motion = arg0->data;
    value = arg0->timer;
    value *= 8;
    if (value >= 0x100) {
        value = 0xFF;
    }
    motion->alpha = value;
    if ((value & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
typedef struct GameDBA60Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
} GameDBA60Object;

s32 func_150AEDD8(GameDBA60Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x20) {
        arg0->field_28 = value * 8;
    }

    return 1;
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void func_150AEDF8(void *arg0, void *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)((TimedEffect *)arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == ((EffectEvent *)arg1)->subject.address) {
            temp_v0->actor = (struct127 *)((EffectEvent *)arg1)->unk_04.address;
            temp_v0->actorKey = ((EffectEvent *)arg1)->unk_09;
        } else if ((s32)temp_v0->actor == ((EffectEvent *)arg1)->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct127 *)((EffectEvent *)arg1)->subject.address;
            dst->actorKey = ((EffectEvent *)arg1)->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = ((EffectEvent *)arg1)->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (((EffectEvent *)arg1)->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    }
}

/*
 * This unit's .data section, 0x800886E0-0x800886E8 plus end-of-object padding
 * to 0x800886F0: one five-entry list in this unit's .rodata.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
GameDBA60EntryList D_800886E0[] = { { 5, D_8009F760 } };

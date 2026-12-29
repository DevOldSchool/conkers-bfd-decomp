#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_EC420.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct GameEC420Word { s32 value; } GameEC420Word;

typedef struct GameEC420Scale { f32 value; } GameEC420Scale;

typedef struct GameEC420Head {
    f32 value;
} GameEC420Head;

/* Initial values of four small locals, one entry each: the model id and scale that func_150C01DC passes to the debris spawner model_effect_emit, and the scales that func_150C04C0 and func_150C0648 pass to func_15150400.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const GameEC420Word D_800A0100 = { 5 };
const GameEC420Scale D_800A0104 = { 1.0f };
const GameEC420Head D_800A0108 = { 1.0f };
const GameEC420Head D_800A010C = { 1.0f };

void level_w1_bronto_cavern_update(s32 arg0) {

}
/* Call context: particle_emitter_create: matched US definition in src/game/game_19A8B0.c */
void particle_emitter_create(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);

void func_150BEF7C(s32 arg0) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = 0x17C;
    var_s1 = 0;
    do {
        particle_emitter_create(
            0x1FDB, 0x25, (s16)var_s0, 0xD,
            0, 0x50, 0x8F, 0,
            0, 0, 0, 0,
            8, 0xC8, 0xA, 0,
            0, 0, 0, 0,
            0x28, 0x28, 4, 0,
            0, 0, 0, 0x555,
            0x555, 0x555, 0x555, arg0 & 0xFFFF,
            0x32, 0, 0xFF, 0x14,
            0xFA0, 0x7D0, 1, 6,
            0, 1, 0, 0,
            0, 0, 3, 0xFFU,
            0);
        var_s1 += 1;
        var_s0 = -var_s0;
    } while (var_s1 != 2);
}

s32 particle_sprite_update_alpha_steps(void *arg0) {
    ParticleSprite *motion = arg0;
    s32 var_v1;
    s32 var_v0;

    var_v0 = motion->alpha;
    var_v1 = (u8)motion->velocityXHigh;
    if (motion->active != 0) {
        if (var_v0 != var_v1) {
            var_v0 += gFrameTicks * motion->velocityXLow;
            if ((s32) var_v1 < (s32) var_v0) {
                var_v0 = var_v1;
            }
            motion->alpha = var_v0;
        }
    } else if (var_v0 != 0) {
        var_v0 -= gFrameTicks * motion->unk_2F;
        if ((s32) var_v0 < 0) {
            var_v0 = 0;
        }
        motion->alpha = var_v0;
    }
    if ((motion->active == 0) && (var_v0 == 0)) {
        return 1;
    }
    var_v0 = (s8)motion->sizeLow;
    var_v0 *= gFrameTicks;
    motion->scaleX += var_v0;
    var_v1 = motion->scaleX;
    var_v0 = motion->unk_2E;
    var_v0 *= gFrameTicks;
    motion->scaleY += var_v0;
    if ((var_v1 <= 0) || (var_v1 <= 0)) {
        motion->scaleY = 0;
        motion->scaleX = motion->scaleY;
        return 1;
    }
    var_v1 = motion->sizeHigh;
    var_v1 += gFrameTicks;
    if (var_v1 >= 0x80) {
        var_v1 = 0x7F;
    }
    motion->sizeHigh = (u8) var_v1;
    return 0;
}
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
} Game150BF21CVtx;

typedef struct Game150BF21CObj {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[4];
    s16 rx;
    s16 ry;
    s16 rz;
    u16 count;
    u8 pad18[8];
    Game150BF21CVtx *dst[2];
    Game150BF21CVtx *src;
    f32 sx;
    f32 sy;
    f32 sz;
    u8 pad38[4];
    s32 target;
    u8 pad40[0x33];
    u8 flags;
    u16 unk74;
    u8 pad76[6];
    f32 pos;
    f32 phase;
    f32 vel;
    u8 pad88[0x54];
    s32 unkDC;
    u8 padE0[0x44];
    f32 unk124;
} Game150BF21CObj;

void placed_object_play_sound(void *, s32, s32, s16, s32, s32);
void placed_object_set_sound_volume_and_pitch(s32, s32, s32);
f32 cosf(f32);
f32 sinf(f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_multiply(void *, void *, void *);
void matrix_translate(void *, f32, f32, f32);
void matrix_scale_rotate_translate(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void placed_object_update_cavern_mesh_motion(Game150BF21CObj *object) {
    Game150BF21CVtx *dst;
    Game150BF21CVtx *src;
    f32 diff;
    f32 spE8;
    f32 spE4;
    f32 spE0;
    f32 vel;
    f32 step;
    f32 scale;
    f32 mtx1[16];
    f32 mtx2[16];
    f32 rate;
    s32 i;
    s32 skip;
    step = 0.05f;
    spE4 = object->pos;
    scale = 0.0f;
    rate = step;
    if (gCutsceneState[0] == 0) {
        skip = 0;
    } else if (gCutsceneIndex[0] == 1) {
        skip = 0;
    } else {
        skip = 1;
    }
    if (gLevelStartKind != 0) {
        spE4 = object->target;
        object->pos = spE4;
    }
    if (skip == 0) {
        diff = object->target - spE4;
        if (diff == 0.0f) {
            object->phase += step;
            object->vel = 0.0f;
            scale = ((spE4 / 1500.0f) + 1.0f) * gFrameTimeStep;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            placed_object_play_sound(object, -1, 0x7D00, 0x1F4, 0x7D0, 0);
        } else {
            rate = 0.2f;
            object->phase = 0.0f;
            vel = object->vel;
            if (diff < 0.0f) {
                if (vel > -60.0f) {
                    vel -= 5.0f;
                }
            } else {
                if (vel < 6.0f) {
                    vel += 0.5f;
                }
                placed_object_play_sound(object, 0xB9, 0x7D00, 0x1F4, 0x7D0, 1);
            }
            object->vel = vel;
            if (fabsf(vel) < fabsf(diff)) {
                spE4 += vel * gFrameTimeStep;
                if (vel < -25.0f) {
                    object->unk124 = -10.0f;
                } else {
                    object->unk124 = vel * 0.4f;
                }
                object->unkDC = 0x7D00;
                object->flags &= ~3;
                object->flags |= 2;
                if (object->unk74 == 0) {
                    placed_object_play_sound(object, 0xB9, 0x3E80, 0x3E8, 0xFA0, 0);
                }
                placed_object_set_sound_volume_and_pitch((s32)object, 0x3E80, vel * 500.0f);
            } else {
                spE4 = object->target;
                if (vel < 0.0f) {
                    object->unkDC = 0x80;
                }
                object->unk124 = 0.0f;
                object->flags &= ~3;
                object->flags |= 3;
                placed_object_play_sound(object, -1, 0, 0, 0, 0);
            }
            object->pos = spE4;
            object->vel = vel;
        }
        object->x += (scale * 3.0f * sinf(object->phase) - object->x) * rate;
        object->y += (scale * 4.0f * sinf(object->phase * 1.1f) - object->y) * rate;
        object->z += (scale * 3.0f * cosf(object->phase) - object->z) * rate;
    } else {
        spE4 = 0.0f;
    }
    matrix_translate(mtx1, 0.0f, spE4, 0.0f);
    matrix_scale_rotate_translate(mtx2, object->x, object->y, object->z, object->sx, object->sy, object->sz,
                                  object->rx, object->ry, object->rz);
    matrix_multiply(mtx1, mtx2, mtx1);
    src = object->src;
    dst = object->dst[gFrameBufferIndex];
    for (i = 0; i < object->count; i++) {
        matrix_transform_point(mtx1, src->x, src->y, src->z, &spE8, &spE4, &spE0);
        dst->x = spE8;
        dst->y = spE4;
        dst->z = spE0;
        src++;
        dst++;
    }
}
void actor_remove(u8 *, s32);
s32 spawns_try_record(s32, s32);
s32 spawn_find_index_by_id(u8);
void *actor_find_by_id(u8);
void func_1511B51C(void *);

/* This object also turns the next object of the list. */

void placed_object_update_cavern_rotation_and_scroll(u8 *object) {
    Actor *actor;
    struct197 *motion;
    s32 mode;
    s32 index;
    f32 ratio = 0.0f;

    if (gCutsceneState[0] != 1 || gCutsceneIndex[0] == 1) {
        func_1511B51C(object);
        if (((PlacedObject *)object)[1].unk_84.p == 0) {
            ((PlacedObject *)object)[1].unk_84.p = texture_scroll_add_to_object((PlacedObject *)object,
                gSharedTextureIds[8], 1, -1, 0, 0, -8);
        }
        actor = actor_find_by_id(0x14);
        mode = ((PlacedObject *)object)->state & 3;
        if (actor != 0) {
            motion = actor->animation;
            ratio = motion->animationTime / (motion->duration - 2.0f);
        }
        ((PlacedObject *)object)[1].angleZ = 0.0f;
        if (mode == 2) {
            if (ratio <= 0.75f) {
                ((PlacedObject *)object)[1].angleZ = -sinf(ratio * 3.1415927f * 1.3333333f) * 10.0f;
            }
            if (actor == 0) {
                index = spawn_find_index_by_id(0x14);
                gSpawnRecords[index].inactive = 0;
                spawns_try_record(index, 0);
                actor = actor_find_by_id(0x14);
            }
            if (actor->scriptKey != 2) {
                actor->scriptKey = 2;
                actor->scriptCommand = 0;
            }
        } else if (mode == 3) {
            if (actor != 0 && ratio >= 1.0f) {
                actor_remove((u8 *)actor, 0);
            }
        } else if (mode == 0) {
            if (ratio >= 0.25f) {
                ((PlacedObject *)object)[1].angleZ = sinf(ratio * 4.1887894f - 4.1887894f) * 10.0f;
            }
            if (actor != 0 && ratio >= 1.0f) {
                actor_remove((u8 *)actor, 0);
            }
        } else if (mode == 1) {
            if (ratio >= 0.25f) {
                ((PlacedObject *)object)[1].angleZ = sinf(ratio * 4.1887894f - 4.1887894f) * 10.0f;
            }
            if (actor == 0) {
                index = spawn_find_index_by_id(0x14);
                gSpawnRecords[index].inactive = 0;
                spawns_try_record(index, 0);
                actor = actor_find_by_id(0x14);
            }
            /* Preserve the null test in the original US routine. */
            if (actor == 0 && actor->scriptKey != 3) {
                actor->scriptKey = 3;
                actor->scriptCommand = 0;
            }
        }
    }
}

void scene_group_remove_by_member(u16, u16);
void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void fragment_burst_create(f32, f32, f32, u8, s32);
void func_1518CD20(void *, u8, s32);
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);
s32 guRandom(void);

/* Move the platform and keep its paired section at the same displacement.
 * unk_7C is the origin height with bit 31 set, unk_80 the offset or timer, unk_84 the effect flag. */
void placed_object_update_lift(PlacedObject *lift) {
    s16 rest;
    s16 level;
    s16 bottom;
    s32 delta;
    s32 travel;
    s32 speed;
    s32 difference;
    s32 state;
    s32 kind;
    Game205C90EffectParams pulse;

    speed = 16;
    kind = (lift->settings.w >> 16) & 0xFFFF;
    state = lift->state;
    travel = 0;
    state &= 3;
    if (kind == 0) {
        travel = 130;
    } else if (kind == 2) {
        travel = 1570;
        speed = 48;
    }
    if (lift->unk_7C.w == 0) {
        lift->unk_7C.w = lift->y | 0x80000000;
    }
    level = lift->unk_7C.w & 0x7FFFFFFF;
    rest = level - 80;
    bottom = rest - travel;
    if (kind == 1) {
        difference = level - lift->y;
        if (difference != lift->unk_80.w) {
            lift->y = level + lift->unk_80.w;
        }
        return;
    }

    if ((lift->flags & 4) && gActors[0].extension->slamLanded == 1) {
        fragment_burst_create(gActors[0].x_position, gActors[0].y_position,
                      gActors[0].z_position, 255, 0);
        if (state == 0) {
            camera_shake_effect_create(3, D_800BE9EB, NULL, 255, 0);
            pulse.flags = 1;
            pulse.timer = 60;
            pulse.viewMask = 1;
            pulse.strength = 8;
            pulse.updateCallback = -1;
            rumble_effect_create(&pulse, 0, 255, 0);
        }
    }
    if (state == 3) {
        if (rest != lift->y) {
            lift->y = rest;
        }
        if (!(lift->flags & 4) && !(lift->state & 4)) {
            state = 1;
        }
    } else if (state == 0) {
        if (level != lift->y) {
            lift->y = level;
        }
    } else if (state == 2) {
        lift->unk_80.w += gFrameTicks;
        if (lift->unk_80.w < 0) {
            lift->angleX = (guRandom() % 5 - 2.0f) * 0.125f;
            lift->angleZ = (guRandom() % 5 - 2.0f) * 0.125f;
        } else {
            if (lift->unk_80.w < 40) {
                lift->angleX = (guRandom() % 5 - 2.0f) / 12.0f;
                lift->angleZ = (guRandom() % 5 - 2.0f) / 12.0f;
            } else {
                lift->angleZ = 0.0f;
                lift->angleX = 0.0f;
            }
            if (lift->y < rest) {
                if (kind == 0) {
                    speed = ((lift->y - bottom + 16) * speed) / travel;
                    if (lift->unk_84.w == 0) {
                        func_1518CD20(lift, 255, 0);
                        lift->unk_84.w = 1;
                    }
                }
                lift->y -= speed;
                lift[1].unk_80.w = lift->y - rest;
            } else {
                lift->y -= speed;
                lift->unk_84.w = 0;
            }
            if (lift->y <= bottom || speed == 0) {
                level = bottom;
                lift->y = level;
                delta = level - rest;
                lift->unk_7C.w += delta;
                lift->unk_7C.w |= 0x80000000;
                lift->unk_80.w = 0;
                lift[1].unk_7C.w += delta;
                lift[1].unk_7C.w |= 0x80000000;
                lift[1].unk_80.w = 0;
                if (kind == 4 && state != 3) {
                    func_1518CD20(lift, 255, 0);
                }
                state = 3;
                lift->angleX = lift->angleZ = 0.0f;
                if (kind == 2) {
                    lift->disabled = 1;
                    lift[1].disabled = 1;
                    scene_group_remove_by_member(2, lift - gPlacedObjects);
                    scene_group_remove_by_member(2, &lift[1] - gPlacedObjects);
                }
            }
        }
    } else if (state == 1) {
        // rom-evidence: 150BFF94 loads the rising state (li $t1, 1) before checking the height.
        state = 1;
        lift->y += 3;
        if (lift->y >= level) {
            lift->y = level;
            state = 0;
        }
    }
    lift->state &= ~3;
    lift->state |= state;
}

typedef struct GameEC420Spawn {
    s16 field00;
    s16 field02;
    u8 field04;
    s16 field06;
    s32 field08;
    s32 field0C;
    s16 field10;
    s16 field12;
    s32 field14;
    s32 field18;
    u8 field1C;
    u8 field1D;
    u8 field1E;
    u8 field1F;
    u8 field20;
    u8 field21;
    u8 field22;
    u8 field23;
    u8 field24;
    u8 field25;
    s16 field26;
    s16 field28;
    s16 field2A;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    s16 field44;
    s16 field46;
    s16 field48;
    s16 field4A;
    f32 field4C;
    f32 field50;
    f32 field54;
    f32 field58;
    s32 field5C;
    s8 field60;
    s8 field61;
    s8 field62;
    s8 field63;
    s8 field64;
    f32 field68;
} GameEC420Spawn;

void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void sprite_effect_emit(GameEC420Spawn *, u8, u8, s32);

void actor_death_parts_and_sprites(Actor *actor) {
    f32 position[3];
    GameEC420Spawn spawn;

    position[0] = actor->x_position;
    position[1] = actor->groundY + 70.0f;
    position[2] = actor->z_position;
    actor_burst_into_parts(actor, 0, 0, 1, 0, 0, 0xFF, 1);
    spawn.field00 = 0x11;
    spawn.field02 = 7;
    spawn.field04 = 0x6C;
    spawn.field06 = 0x5103;
    spawn.field08 = 0x200005;
    spawn.field0C = 0;
    spawn.field10 = 0x28;
    spawn.field12 = 0x14;
    spawn.field14 = 0;
    spawn.field18 = 0;
    spawn.field1F = 0xFF;
    spawn.field1C = 0x4E;
    spawn.field1D = 0x54;
    spawn.field1E = 0x7B;
    spawn.field20 = 0xA4;
    spawn.field21 = 0xA1;
    spawn.field22 = 0xC8;
    spawn.field23 = 0x9B;
    spawn.field24 = 0x64;
    spawn.field25 = 0xFF;
    spawn.field26 = 0x1E;
    spawn.field28 = 8;
    spawn.field2A = 0x1E;
    spawn.field2C = 1.02f;
    spawn.field30 = 451.0f;
    spawn.field34 = 501.0f;
    spawn.field38 = position[0];
    spawn.field3C = position[1] + 35.0f;
    spawn.field40 = position[2];
    spawn.field44 = 0;
    spawn.field46 = -0x14;
    spawn.field48 = 0xFF;
    spawn.field4A = 0x1E;
    spawn.field4C = 15.0f;
    spawn.field50 = 39.0f;
    spawn.field54 = 0.354f;
    spawn.field58 = 0.62600005f;
    spawn.field5C = 0x40040E07;
    spawn.field60 = 0x10;
    spawn.field61 = -1;
    spawn.field62 = 8;
    spawn.field63 = 6;
    spawn.field64 = 1;
    spawn.field68 = 0.877551f;
    sprite_effect_emit(&spawn, 0xFF, 0xFF, 1);
}
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

s32 func_150C01DC(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    Vec3f position;

    position.x = ((ModelEffect *)arg0)->position.x;
    position.y = arg4 + 20.0f;
    position.z = ((ModelEffect *)arg0)->position.z;
    {
        RandomModelBurst burst;
        GameEC420Word word1;
        GameEC420Scale word2;
        word1 = D_800A0100;
        word2 = D_800A0104;
        burst.countBase = 5;
        burst.countRange = 4;
        burst.position = position;
        burst.speedBase = 12.0f;
        burst.speedRange = 8.0f;
        burst.yawBase = 0;
        burst.yawRange = 0xFF;
        burst.pitchBase = -0x40;
        burst.pitchRange = 0x22;
        burst.lifeBase = 0x1E;
        burst.lifeRange = 0xF;
        burst.gravityBase = -1.697f;
        burst.gravityRange = 0.499f;
        burst.sizeBase = 0.8f;
        burst.sizeRange = 1.2f;
        burst.spinRange = 15.299001f;
        model_effect_emit(&burst, &word1, &word2, 1, 0.0f, 1, (s32) ((ModelEffect *)arg0)->eventKey,
                          (s32) ((ModelEffect *)arg0)->link.group);
    }
    {
        GameEC420Spawn spawn;
        spawn.field00 = 5;
        spawn.field02 = 8;
        spawn.field04 = 0x6C;
        spawn.field06 = 0x5103;
        spawn.field08 = 0x200005;
        spawn.field0C = 0;
        spawn.field10 = 0x1E;
        spawn.field12 = 0xF;
        spawn.field14 = 0;
        spawn.field18 = 0;
        spawn.field1F = 0xFF;
        spawn.field1C = 0x4E;
        spawn.field1D = 0x54;
        spawn.field1E = 0x7B;
        spawn.field20 = 0xA4;
        spawn.field21 = 0xA1;
        spawn.field22 = 0xC8;
        spawn.field23 = 0x64;
        spawn.field24 = 0x9B;
        spawn.field25 = 0xFF;
        spawn.field26 = 0xE;
        spawn.field28 = 0x12;
        spawn.field2A = 0xE;
        spawn.field2C = 1.046154f;
        spawn.field30 = 218.0f;
        spawn.field34 = 305.0f;
        *(Vec3f *)&spawn.field38 = position;
        spawn.field44 = 0;
        spawn.field46 = -0x28;
        spawn.field48 = 0xFF;
        spawn.field4A = 0x28;
        spawn.field4C = 19.0f;
        spawn.field50 = 8.0f;
        spawn.field54 = 0.26200002f;
        spawn.field58 = 0.26200002f;
        spawn.field5C = 0x840E07;
        spawn.field60 = 0x10;
        spawn.field61 = -1;
        spawn.field62 = 8;
        spawn.field63 = 6;
        spawn.field64 = 1;
        spawn.field68 = 0.897767f;
        sprite_effect_emit(&spawn, 0xFF, (s32) ((ModelEffect *)arg0)->eventKey,
                           (s32) ((ModelEffect *)arg0)->link.group);
    }
    return 0;
}

typedef struct GameEC420Packet {
    f32 base;
    GameEC420Head head;
    s32 arg2;
    s16 config[4];
    s32 count;
    s32 mode;
    Vec3i position;
    f32 value4;
    f32 value7;
    f32 value2C;
    f32 value30;
    s16 value50;
    s16 value3C;
    f32 value38;
    f32 value3CFloat;
    f32 value40;
    s32 arg1;
    f32 value48;
    f32 value4C;
    f32 value50Float;
    f32 value10;
    s32 *arg2Pointer;
    s32 *headPointer;
    s32 one;
    f32 value78;
    s8 enabled;
    s8 value14;
    u8 pad6A[2];
    s32 four;
    f32 *basePointer;
} GameEC420Packet;

void func_15150400(s32 *, s16 *, u8, s32);

void func_150C04C0(void *arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, s32 group) {
    GameEC420Packet packet;
    s8 enabled;

    packet.head = D_800A0108;
    packet.arg2 = arg2;
    packet.count = 9;
    packet.mode = 4;
    packet.base = 0.65000004f;
    packet.position = *(Vec3i *)arg0;
    packet.value4 = 4.0f;
    packet.value7 = 7.0f;
    packet.value2C = -1.2800001f;
    packet.value30 = 0.33600003f;
    packet.value38 = 0.6f;
    packet.value3CFloat = 0.45000002f;
    packet.value50 = 0x50;
    packet.value3C = 0x3C;
    packet.arg1 = arg1;
    packet.arg2Pointer = &packet.arg2;
    packet.headPointer = &packet.head.value;
    packet.one = 1;
    packet.value40 = 17.077002f;
    packet.value48 = 0.75200003f;
    packet.value4C = 0.20400001f;
    packet.value50Float = 0.164f;
    packet.value10 = 10.0f;
    packet.value78 = 78.0f;
    if (arg3 != 0) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    packet.enabled = enabled;
    packet.value14 = 0xE;
    packet.four = 4;
    packet.basePointer = &packet.base;
    packet.config[0] = 0;
    packet.config[1] = 0xFF;
    packet.config[2] = -0x32;
    packet.config[3] = 0x23;
    func_15150400(&packet.count, packet.config, arg4, group);
}
typedef struct GameEC420CollisionPacket {
    GameEC420Head head;
    s32 arg2;
    s16 config[4];
    s32 count;
    s32 mode;
    Vec3f position;
    f32 value4;
    f32 value7;
    f32 value2C;
    f32 value30;
    s16 value50;
    s16 value3C;
    f32 value38;
    f32 value3CFloat;
    f32 value40;
    s32 arg1;
    f32 value48;
    f32 value4C;
    f32 value50Float;
    f32 value10;
    s32 *arg2Pointer;
    s32 *headPointer;
    s32 one;
    f32 value78;
    s8 enabled;
    s8 value14;
    u8 pad6A[2];
    s32 four;
    f32 *basePointer;
} GameEC420CollisionPacket;

f32 random_fraction(void);
s32 model_effect_bounce_until_slow(ModelEffect *, f32, f32, f32, f32, s32);

s32 func_150C0648(ModelEffect *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    s32 enabled;

    if (random_fraction() < *(f32 *)(arg0 + 1)) {
        {
            GameEC420CollisionPacket packet;

            packet.head = D_800A010C;
            packet.arg2 = arg0->modelIndex;
            packet.count = 2;
            packet.mode = 0;
            packet.position.x = arg0->position.x;
            packet.position.y = arg4 + 20.0f;
            packet.position.z = arg0->position.z;
            packet.value50 = 0x28;
            packet.value3C = 0x1E;
            packet.value4 = 5.0f;
            packet.value7 = 4.0f;
            packet.value2C = -1.21f;
            packet.value30 = 0.47200003f;
            packet.value38 = arg0->xzScale * 0.36f;
            packet.value3CFloat = arg0->xzScale * 0.41300002f;
            packet.arg1 = (s32)&arg0->ground;
            packet.value4C = 0;
            packet.value50Float = 0;
            packet.arg2Pointer = &packet.arg2;
            packet.headPointer = &packet.head.value;
            packet.one = 1;
            packet.value78 = 0;
            packet.value40 = 31.527002f;
            packet.value48 = 1.0f;
            packet.value10 = 10.0f;
            if (arg0->flags & 0x800) {
                enabled = 1;
            } else {
                enabled = 0;
            }
            packet.enabled = enabled;
            packet.value14 = 10;
            packet.four = 0;
            packet.basePointer = 0;
            packet.config[0] = 0;
            packet.config[1] = 0xFF;
            packet.config[2] = -0x2A;
            packet.config[3] = 0x19;
            func_15150400(&packet.count, packet.config, arg0->eventKey, arg0->link.group);
        }
        {
            GameEC420Spawn spawn;

            spawn.field00 = 1;
            spawn.field02 = 2;
            spawn.field04 = 0x6C;
            spawn.field06 = 0x5103;
            spawn.field08 = 0x200005;
            spawn.field10 = 0x1E;
            spawn.field12 = 0x10;
            spawn.field1F = 0xFF;
            spawn.field1C = 0x4E;
            spawn.field1D = 0x54;
            spawn.field0C = 0;
            spawn.field14 = 0;
            spawn.field18 = 0;
            spawn.field1E = 0x7B;
            spawn.field20 = 0xA4;
            spawn.field21 = 0xA1;
            spawn.field22 = 0xC8;
            spawn.field23 = 0xC8;
            spawn.field24 = 0x37;
            spawn.field25 = 0xFF;
            spawn.field26 = 0x14;
            spawn.field28 = 0xC;
            spawn.field2A = 0x14;
            spawn.field2C = 1.024462f;
            spawn.field30 = 178.0f;
            spawn.field34 = 91.0f;
            spawn.field38 = arg0->position.x;
            spawn.field3C = arg4 + 20.0f;
            spawn.field40 = arg0->position.z;
            spawn.field44 = 0;
            spawn.field46 = -0x12;
            spawn.field48 = 0xFF;
            spawn.field4A = 0xB;
            spawn.field5C = 0x40040E07;
            spawn.field60 = 0x10;
            spawn.field61 = -1;
            spawn.field62 = 8;
            spawn.field63 = 6;
            spawn.field64 = 1;
            spawn.field4C = 4.0f;
            spawn.field50 = 6.0f;
            spawn.field54 = 0.006f;
            spawn.field58 = 0.0f;
            spawn.field68 = 0.9536f;
            sprite_effect_emit(&spawn, 0xFF, arg0->eventKey, arg0->link.group);
        }
        return 0;
    }
    return model_effect_bounce_until_slow(arg0, arg1, arg2, arg3, arg4, arg5);
}

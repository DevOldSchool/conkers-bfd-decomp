#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/bronto_cavern_and_impact_debris.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct RockChipModel { s32 value; } RockChipModel;

typedef struct RockChipScale { f32 value; } RockChipScale;

typedef struct ImpactDebrisScale {
    f32 value;
} ImpactDebrisScale;

/* The rock contact uses a single model and scale. The two generations of splitting
 * debris have separate copies of a unit scale.
 * Extent is recorded in docs/evidence/data-layout/game_rodata_tables.md.
 */
const RockChipModel gRockFragmentChipModel = { 5 };
const RockChipScale gRockFragmentChipScale = { 1.0f };
const ImpactDebrisScale gImpactDebrisScale = { 1.0f };
const ImpactDebrisScale gSplitDebrisScale = { 1.0f };

void level_w1_bronto_cavern_update(s32 arg0) {

}
/* Call context: particle_emitter_create: matched US definition in src/game/effects/particles/particle_emitters_and_sprites.c */
void particle_emitter_create(s16, s16, s16, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8, s32, u8, s32, u8, u8, u8,
                             s32, s32, u8, u8, u8, u8, u8, u8, s16, s16, s16, s16, s32, s32, s32, s32, u8,
                             s16, u16, s32, u8, u8, u8, u8, u8, s32, s32, u8, u8, s32);

void particle_emitter_create_mirrored_z_pair(s32 lifetime) {
    s32 z;
    s32 index;

    z = 0x17C;
    index = 0;
    do {
        particle_emitter_create(
            0x1FDB, 0x25, (s16)z, 0xD,
            0, 0x50, 0x8F, 0,
            0, 0, 0, 0,
            8, 0xC8, 0xA, 0,
            0, 0, 0, 0,
            0x28, 0x28, 4, 0,
            0, 0, 0, 0x555,
            0x555, 0x555, 0x555, lifetime & 0xFFFF,
            0x32, 0, 0xFF, 0x14,
            0xFA0, 0x7D0, 1, 6,
            0, 1, 0, 0,
            0, 0, 3, 0xFFU,
            0);
        index += 1;
        z = -z;
    } while (index != 2);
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
    u8 unk_6[0xA];
} CavernMotionVertex;

typedef struct CavernMotionMesh {
    f32 angleX;
    f32 angleY;
    f32 angleZ;
    u8 unk_C[4];
    s16 x;
    s16 y;
    s16 z;
    u16 count;
    u8 unk_18[8];
    CavernMotionVertex *dst[2];
    CavernMotionVertex *src;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 unk_38[4];
    s32 target;
    u8 unk_40[0x33];
    u8 state;
    u16 sound;
    u8 unk_76[6];
    f32 height;
    f32 phase;
    f32 velocity;
    u8 unk_88[0x54];
    s32 unk_DC;
    u8 unk_E0[0x44];
    f32 unk_124;
} CavernMotionMesh;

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

void placed_object_update_cavern_mesh_motion(CavernMotionMesh *object) {
    CavernMotionVertex *dst;
    CavernMotionVertex *src;
    f32 diff;
    f32 transformedX;
    f32 y;
    f32 transformedZ;
    f32 vel;
    f32 step;
    f32 scale;
    f32 mtx1[16];
    f32 mtx2[16];
    f32 rate;
    s32 i;
    s32 skip;
    step = 0.05f;
    y = object->height;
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
        y = object->target;
        object->height = y;
    }
    if (skip == 0) {
        diff = object->target - y;
        if (diff == 0.0f) {
            object->phase += step;
            object->velocity = 0.0f;
            scale = ((y / 1500.0f) + 1.0f) * gFrameTimeStep;
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            placed_object_play_sound(object, -1, 0x7D00, 0x1F4, 0x7D0, 0);
        } else {
            rate = 0.2f;
            object->phase = 0.0f;
            vel = object->velocity;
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
            object->velocity = vel;
            if (fabsf(vel) < fabsf(diff)) {
                y += vel * gFrameTimeStep;
                if (vel < -25.0f) {
                    object->unk_124 = -10.0f;
                } else {
                    object->unk_124 = vel * 0.4f;
                }
                object->unk_DC = 0x7D00;
                object->state &= ~3;
                object->state |= 2;
                if (object->sound == 0) {
                    placed_object_play_sound(object, 0xB9, 0x3E80, 0x3E8, 0xFA0, 0);
                }
                placed_object_set_sound_volume_and_pitch((s32)object, 0x3E80, vel * 500.0f);
            } else {
                y = object->target;
                if (vel < 0.0f) {
                    object->unk_DC = 0x80;
                }
                object->unk_124 = 0.0f;
                object->state &= ~3;
                object->state |= 3;
                placed_object_play_sound(object, -1, 0, 0, 0, 0);
            }
            object->height = y;
            object->velocity = vel;
        }
        object->angleX += (scale * 3.0f * sinf(object->phase) - object->angleX) * rate;
        object->angleY += (scale * 4.0f * sinf(object->phase * 1.1f) - object->angleY) * rate;
        object->angleZ += (scale * 3.0f * cosf(object->phase) - object->angleZ) * rate;
    } else {
        y = 0.0f;
    }
    matrix_translate(mtx1, 0.0f, y, 0.0f);
    matrix_scale_rotate_translate(mtx2, object->angleX, object->angleY, object->angleZ,
                                  object->scaleX, object->scaleY, object->scaleZ, object->x, object->y, object->z);
    matrix_multiply(mtx1, mtx2, mtx1);
    src = object->src;
    dst = object->dst[gFrameBufferIndex];
    for (i = 0; i < object->count; i++) {
        matrix_transform_point(mtx1, src->x, src->y, src->z, &transformedX, &y, &transformedZ);
        dst->x = transformedX;
        dst->y = y;
        dst->z = transformedZ;
        src++;
        dst++;
    }
}
void actor_remove(u8 *, s32);
s32 spawns_try_record(s32, s32);
s32 spawn_find_index_by_id(u8);
void *actor_find_by_id(u8);
void placed_object_update_cavern_angle(void *);

/* This object also turns the next object of the list. */

void placed_object_update_cavern_rotation_and_scroll(u8 *object) {
    Actor *actor;
    AnimationPlayback *motion;
    s32 mode;
    s32 index;
    f32 ratio = 0.0f;

    if (gCutsceneState[0] != 1 || gCutsceneIndex[0] == 1) {
        placed_object_update_cavern_angle(object);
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
void lift_emit_semicircle_sprites(void *, u8, s32);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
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
    RumbleEffectParams pulse;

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
            camera_shake_effect_create(3, gPlayerViewLastIndexByte, NULL, 255, 0);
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
                        lift_emit_semicircle_sprites(lift, 255, 0);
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
                    lift_emit_semicircle_sprites(lift, 255, 0);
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

typedef struct ImpactSpriteBurst {
    s16 countBase;
    s16 countRange;
    u8 texture;
    s16 renderModes;
    s32 geometrySet;
    s32 geometryClear;
    s16 lifeBase;
    s16 lifeRange;
    s32 frameSpeedBase;
    s32 frameSpeedRange;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alphaBase;
    u8 alphaRange;
    u8 intensity;
    s16 fadeTime;
    s16 fadeRate;
    s16 resizeTime;
    f32 resizeRate;
    f32 sizeBase;
    f32 sizeRange;
    f32 x;
    f32 y;
    f32 z;
    s16 yawBase;
    s16 pitchBase;
    s16 yawRange;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s32 spriteFlags;
    s8 updateCallback;
    s8 expiredCallback;
    s8 primMode;
    s8 envMode;
    s8 spawnKind;
    f32 damping;
} ImpactSpriteBurst;

void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void sprite_effect_emit(ImpactSpriteBurst *, u8, u8, s32);

void actor_death_parts_and_sprites(Actor *actor) {
    f32 position[3];
    ImpactSpriteBurst spawn;

    position[0] = actor->x_position;
    position[1] = actor->groundY + 70.0f;
    position[2] = actor->z_position;
    actor_burst_into_parts(actor, 0, 0, 1, 0, 0, 0xFF, 1);
    spawn.countBase = 0x11;
    spawn.countRange = 7;
    spawn.texture = 0x6C;
    spawn.renderModes = 0x5103;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0;
    spawn.lifeBase = 0x28;
    spawn.lifeRange = 0x14;
    spawn.frameSpeedBase = 0;
    spawn.frameSpeedRange = 0;
    spawn.colorAlpha = 0xFF;
    spawn.red = 0x4E;
    spawn.green = 0x54;
    spawn.blue = 0x7B;
    spawn.red2 = 0xA4;
    spawn.green2 = 0xA1;
    spawn.blue2 = 0xC8;
    spawn.alphaBase = 0x9B;
    spawn.alphaRange = 0x64;
    spawn.intensity = 0xFF;
    spawn.fadeTime = 0x1E;
    spawn.fadeRate = 8;
    spawn.resizeTime = 0x1E;
    spawn.resizeRate = 1.02f;
    spawn.sizeBase = 451.0f;
    spawn.sizeRange = 501.0f;
    spawn.x = position[0];
    spawn.y = position[1] + 35.0f;
    spawn.z = position[2];
    spawn.yawBase = 0;
    spawn.pitchBase = -0x14;
    spawn.yawRange = 0xFF;
    spawn.pitchRange = 0x1E;
    spawn.speedBase = 15.0f;
    spawn.speedRange = 39.0f;
    spawn.gravityBase = 0.354f;
    spawn.gravityRange = 0.62600005f;
    spawn.spriteFlags = 0x40040E07;
    spawn.updateCallback = 0x10;
    spawn.expiredCallback = -1;
    spawn.primMode = 8;
    spawn.envMode = 6;
    spawn.spawnKind = 1;
    spawn.damping = 0.877551f;
    sprite_effect_emit(&spawn, 0xFF, 0xFF, 1);
}
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

s32 rock_fragment_break_on_ground(void *effect, s32 previousX, s32 previousY, s32 previousZ, f32 groundHeight) {
    Vec3f position;

    position.x = ((ModelEffect *)effect)->position.x;
    position.y = groundHeight + 20.0f;
    position.z = ((ModelEffect *)effect)->position.z;
    {
        RandomModelBurst burst;
        RockChipModel model;
        RockChipScale scale;
        model = gRockFragmentChipModel;
        scale = gRockFragmentChipScale;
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
        model_effect_emit(&burst, &model, &scale, 1, 0.0f, 1, (s32) ((ModelEffect *)effect)->eventKey,
                          (s32) ((ModelEffect *)effect)->link.group);
    }
    {
        ImpactSpriteBurst spawn;
        spawn.countBase = 5;
        spawn.countRange = 8;
        spawn.texture = 0x6C;
        spawn.renderModes = 0x5103;
        spawn.geometrySet = 0x200005;
        spawn.geometryClear = 0;
        spawn.lifeBase = 0x1E;
        spawn.lifeRange = 0xF;
        spawn.frameSpeedBase = 0;
        spawn.frameSpeedRange = 0;
        spawn.colorAlpha = 0xFF;
        spawn.red = 0x4E;
        spawn.green = 0x54;
        spawn.blue = 0x7B;
        spawn.red2 = 0xA4;
        spawn.green2 = 0xA1;
        spawn.blue2 = 0xC8;
        spawn.alphaBase = 0x64;
        spawn.alphaRange = 0x9B;
        spawn.intensity = 0xFF;
        spawn.fadeTime = 0xE;
        spawn.fadeRate = 0x12;
        spawn.resizeTime = 0xE;
        spawn.resizeRate = 1.046154f;
        spawn.sizeBase = 218.0f;
        spawn.sizeRange = 305.0f;
        *(Vec3f *)&spawn.x = position;
        spawn.yawBase = 0;
        spawn.pitchBase = -0x28;
        spawn.yawRange = 0xFF;
        spawn.pitchRange = 0x28;
        spawn.speedBase = 19.0f;
        spawn.speedRange = 8.0f;
        spawn.gravityBase = 0.26200002f;
        spawn.gravityRange = 0.26200002f;
        spawn.spriteFlags = 0x840E07;
        spawn.updateCallback = 0x10;
        spawn.expiredCallback = -1;
        spawn.primMode = 8;
        spawn.envMode = 6;
        spawn.spawnKind = 1;
        spawn.damping = 0.897767f;
        sprite_effect_emit(&spawn, 0xFF, (s32) ((ModelEffect *)effect)->eventKey,
                           (s32) ((ModelEffect *)effect)->link.group);
    }
    return 0;
}

typedef struct ImpactDebrisBurst {
    f32 splitChance;
    ImpactDebrisScale scale;
    s32 modelIndex;
    s16 angles[4];
    s32 countBase;
    s32 countRange;
    Vec3i position;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
    s32 ground;
    f32 groundChance;
    f32 bounceBase;
    f32 bounceRange;
    f32 groundOffsetFactor;
    s32 *models;
    s32 *scales;
    s32 modelCount;
    f32 radius;
    s8 flags;
    s8 groundCallback;
    u8 unk_6E[2];
    s32 payloadSize;
    f32 *payload;
} ImpactDebrisBurst;

void model_effect_emit_with_ground(s32 *, s16 *, u8, s32);

void impact_create_splitting_debris(void *position, s32 ground, s32 modelIndex, u8 lit, u8 eventKey, s32 group) {
    ImpactDebrisBurst packet;
    s8 lightFlag;

    packet.scale = gImpactDebrisScale;
    packet.modelIndex = modelIndex;
    packet.countBase = 9;
    packet.countRange = 4;
    packet.splitChance = 0.65000004f;
    packet.position = *(Vec3i *)position;
    packet.speedBase = 4.0f;
    packet.speedRange = 7.0f;
    packet.gravityBase = -1.2800001f;
    packet.gravityRange = 0.33600003f;
    packet.sizeBase = 0.6f;
    packet.sizeRange = 0.45000002f;
    packet.lifeBase = 0x50;
    packet.lifeRange = 0x3C;
    packet.ground = ground;
    packet.models = &packet.modelIndex;
    packet.scales = &packet.scale.value;
    packet.modelCount = 1;
    packet.spinRange = 17.077002f;
    packet.groundChance = 0.75200003f;
    packet.bounceBase = 0.20400001f;
    packet.bounceRange = 0.164f;
    packet.groundOffsetFactor = 10.0f;
    packet.radius = 78.0f;
    if (lit != 0) {
        lightFlag = 1;
    } else {
        lightFlag = 0;
    }
    packet.flags = lightFlag;
    packet.groundCallback = 0xE;
    packet.payloadSize = 4;
    packet.payload = &packet.splitChance;
    packet.angles[0] = 0;
    packet.angles[1] = 0xFF;
    packet.angles[2] = -0x32;
    packet.angles[3] = 0x23;
    model_effect_emit_with_ground(&packet.countBase, packet.angles, eventKey, group);
}
typedef struct SplitDebrisBurst {
    ImpactDebrisScale scale;
    s32 modelIndex;
    s16 angles[4];
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
    s32 ground;
    f32 groundChance;
    f32 bounceBase;
    f32 bounceRange;
    f32 groundOffsetFactor;
    s32 *models;
    s32 *scales;
    s32 modelCount;
    f32 radius;
    s8 flags;
    s8 groundCallback;
    u8 unk_6A[2];
    s32 payloadSize;
    f32 *payload;
} SplitDebrisBurst;

f32 random_fraction(void);
s32 model_effect_bounce_until_slow(ModelEffect *, f32, f32, f32, f32, s32);

s32 impact_debris_split_or_bounce(ModelEffect *effect, f32 previousX, f32 previousY, f32 previousZ,
                                  f32 groundHeight, s32 triangle) {
    s32 lightFlag;

    if (random_fraction() < *(f32 *)(effect + 1)) {
        {
            SplitDebrisBurst packet;

            packet.scale = gSplitDebrisScale;
            packet.modelIndex = effect->modelIndex;
            packet.countBase = 2;
            packet.countRange = 0;
            packet.position.x = effect->position.x;
            packet.position.y = groundHeight + 20.0f;
            packet.position.z = effect->position.z;
            packet.lifeBase = 0x28;
            packet.lifeRange = 0x1E;
            packet.speedBase = 5.0f;
            packet.speedRange = 4.0f;
            packet.gravityBase = -1.21f;
            packet.gravityRange = 0.47200003f;
            packet.sizeBase = effect->xzScale * 0.36f;
            packet.sizeRange = effect->xzScale * 0.41300002f;
            packet.ground = (s32)&effect->ground;
            packet.bounceBase = 0;
            packet.bounceRange = 0;
            packet.models = &packet.modelIndex;
            packet.scales = &packet.scale.value;
            packet.modelCount = 1;
            packet.radius = 0;
            packet.spinRange = 31.527002f;
            packet.groundChance = 1.0f;
            packet.groundOffsetFactor = 10.0f;
            if (effect->flags & 0x800) {
                lightFlag = 1;
            } else {
                lightFlag = 0;
            }
            packet.flags = lightFlag;
            packet.groundCallback = 10;
            packet.payloadSize = 0;
            packet.payload = 0;
            packet.angles[0] = 0;
            packet.angles[1] = 0xFF;
            packet.angles[2] = -0x2A;
            packet.angles[3] = 0x19;
            model_effect_emit_with_ground(&packet.countBase, packet.angles, effect->eventKey, effect->link.group);
        }
        {
            ImpactSpriteBurst spawn;

            spawn.countBase = 1;
            spawn.countRange = 2;
            spawn.texture = 0x6C;
            spawn.renderModes = 0x5103;
            spawn.geometrySet = 0x200005;
            spawn.lifeBase = 0x1E;
            spawn.lifeRange = 0x10;
            spawn.colorAlpha = 0xFF;
            spawn.red = 0x4E;
            spawn.green = 0x54;
            spawn.geometryClear = 0;
            spawn.frameSpeedBase = 0;
            spawn.frameSpeedRange = 0;
            spawn.blue = 0x7B;
            spawn.red2 = 0xA4;
            spawn.green2 = 0xA1;
            spawn.blue2 = 0xC8;
            spawn.alphaBase = 0xC8;
            spawn.alphaRange = 0x37;
            spawn.intensity = 0xFF;
            spawn.fadeTime = 0x14;
            spawn.fadeRate = 0xC;
            spawn.resizeTime = 0x14;
            spawn.resizeRate = 1.024462f;
            spawn.sizeBase = 178.0f;
            spawn.sizeRange = 91.0f;
            spawn.x = effect->position.x;
            spawn.y = groundHeight + 20.0f;
            spawn.z = effect->position.z;
            spawn.yawBase = 0;
            spawn.pitchBase = -0x12;
            spawn.yawRange = 0xFF;
            spawn.pitchRange = 0xB;
            spawn.spriteFlags = 0x40040E07;
            spawn.updateCallback = 0x10;
            spawn.expiredCallback = -1;
            spawn.primMode = 8;
            spawn.envMode = 6;
            spawn.spawnKind = 1;
            spawn.speedBase = 4.0f;
            spawn.speedRange = 6.0f;
            spawn.gravityBase = 0.006f;
            spawn.gravityRange = 0.0f;
            spawn.damping = 0.9536f;
            sprite_effect_emit(&spawn, 0xFF, effect->eventKey, effect->link.group);
        }
        return 0;
    }
    return model_effect_bounce_until_slow(effect, previousX, previousY, previousZ, groundHeight, triangle);
}

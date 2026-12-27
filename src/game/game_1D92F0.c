#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D92F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game1D92F0Surface {
    u8 pad0[4];
    f32 normal[3];
    u8 pad10[0xC];
    u8 flags;
} Game1D92F0Surface;

typedef struct Game1D92F0Payload {
    Game1D92F0Surface *surface;
    s32 allocatorArg;
    u8 kind;
} Game1D92F0Payload;

u8 liquid_get_level_kind(void);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);
void liquid_ripple_create_on_ground(u8, f32, f32, s16, void *, void *, u8, u8, u8, s32);

void surface_splash_create(Vec3f *arg0, Game1D92F0Surface *surface,
                   s32 arg2, s32 arg3, s32 group) {
    const Game1D92F0Selection *selection;
    u8 kind;

    kind = liquid_get_level_kind();
    if (surface != 0) {
        selection = &D_800A9020[arg2];
        if (selection->first != -1) {
            Game1D92F0Payload firstPayload;

            firstPayload.surface = surface;
            firstPayload.allocatorArg = group;
            firstPayload.kind = kind;
            {
                const Game1D92F0Range *first = &D_800A9040[selection->first];

                arc_run_point_callback(arg0->x, arg0->y, arg0->z, first->radius, 0, 0xFF,
                             (random_u32() % (u32)(first->range + 1)) + first->base,
                             0xB, arg2, 0.0f, &firstPayload, ((u8 *)&arg3)[3]);
            }
        }
        if (selection->second != -1) {
            Game1D92F0Payload secondPayload;

            secondPayload.surface = surface;
            secondPayload.allocatorArg = group;
            secondPayload.kind = kind;
            {
                const Game1D92F0Range *second = &D_800A9158[selection->second];

                arc_run_point_callback(arg0->x, arg0->y, arg0->z, second->radius, 0, 0xFF,
                             (random_u32() % (u32)(second->range + 1)) + second->base,
                             0xC, arg2, 0.0f, &secondPayload, ((u8 *)&arg3)[3]);
            }
        }
        if ((selection->third != -1) && (surface->flags & 1)) {
            const Game1D92F0Impact *impact = &D_800A925C[selection->third];

            liquid_ripple_create_on_ground(kind, impact->scale, impact->magnitude, impact->duration,
                         arg0, surface->normal, 0x96, 0, ((u8 *)&arg3)[3], group);
        }
    }
}
f32 random_fraction(void);

s32 func_151AC078(s32 arg0, s32 arg1, f32 arg2, f32 y, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, Game1D92F0Payload *arg13,
                   s32 arg14) {
    TrailEffectParams spawn;
    TrailMotionParams motion;
    f32 roll;
    TrailRenderParams flags;
    f32 sineYaw;
    f32 cosineYaw;
    f32 speed;
    f32 horizontal;
    f32 vertical;
    s16 pitch;
    f32 sinePitch;
    f32 cosinePitch;
    u32 random;
    s32 firstFlag;
    s32 secondFlag;
    const Game1D92F0ParticleStyle *style;

    {
        s32 colorFlag;

        style = &D_800A9068[D_800A9020[arg11].firstStyle];
        sineYaw = effect_cos_byte(((u8 *)&arg8)[3]);
        cosineYaw = effect_cos_byte(arg8 - 0x40);
        flags.renderFlags = 0;
        flags.geometrySet = 1;
        flags.geometryClear = 0x160600;
        flags.renderMode = 1;
        flags.combineMode = 0x10;
        flags.renderFlags2 = 0x80;
        flags.renderFlags3 = 0x20;
        flags.primMode = 0;
        flags.envMode = 9;
        spawn.callbackSet = 1;
        spawn.flags = 1;
        spawn.position.y = y;
        motion.unk_14 = y;
        spawn.position.x = arg2;
        spawn.position.z = arg4;
        motion.texture = gLiquidTrailTextures[arg13->kind];
        motion.intensity = 0xFF;
        colorFlag = D_800AB404[arg13->kind] != 0 ? 0x20 : 0;
        motion.flags = colorFlag | 8;
    }
    roll = random_fraction();
    if (roll < style->chance) {
        motion.flags |= 3;
        firstFlag = 6;
        secondFlag = 2;
    } else {
        firstFlag = 0;
        secondFlag = 0;
        motion.flags &= 0xFFFC;
    }
    random = random_u32();
    motion.alpha = random % (u32)(style->alphaRange + 1) + style->alphaBase;
    random = random_u32();
    pitch = random % (u32)(style->pitchRange + 1) + style->pitchBase;
    sinePitch = effect_cos_byte(pitch);
    cosinePitch = effect_cos_byte(pitch - 0x40);
    speed = random_fraction() * style->speedRange + style->speedBase;
    horizontal = speed * sinePitch;
    motion.velocity.x = horizontal * cosineYaw;
    vertical = -speed * cosinePitch;
    motion.velocity.y = vertical;
    motion.velocity.z = horizontal * sineYaw;
    random = random_u32();
    spawn.capacity = random % (u32)(style->fadeRange + 1) + style->fadeBase;
    random = random_u32();
    spawn.timer = random % (u32)(style->lifeRange + 1) + style->lifeBase;
    motion.width = random_fraction() * style->sizeRange + style->sizeBase;
    motion.gravity = random_fraction() * style->growthRange + style->growthBase;
    trail_effect_create_with_motion(&spawn, &motion, 0, 1, 8, 0, firstFlag, secondFlag, 0, 0, 0,
                  &flags, (s32)arg13->surface, ((u8 *)&arg14)[3], arg13->allocatorArg);
    return 1;
}
s32 func_151AC3CC(TrailEffect *arg0) {
    s32 var_v1;
    TrailMotion *motion;

    motion = arg0->data;
    var_v1 = arg0->timer;
    var_v1 *= 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    if (var_v1 < motion->alpha) {
        motion->alpha = var_v1;
    }
    return 1;
}
u8 liquid_get_level_kind(void);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

s32 func_151AC408(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3,
                  f32 arg4, s32 arg5) {
    TrailMotionPoint *points;
    TrailMotion *motion;
    f32 position[3];
    u8 effect;

    points = arg0->points;
    motion = arg0->data;
    position[0] = points[arg0->tail].position.x;
    position[1] = arg4;
    position[2] = points[arg0->tail].position.z;
    effect = liquid_get_level_kind();
    if (random_u32() & 1) {
        liquid_splat_create(effect, motion->width * 6.0f, motion->alpha, arg5,
                       position, (random_u32() % 41U) + 0x50, 1, 1, 0,
                       arg0->unk_0C, arg0->link.group);
    } else {
        liquid_splash_sprite_create(effect, motion->width * 1.5f, motion->alpha,
                       position, 1, arg0->unk_0C,
                       arg0->link.group);
    }
    motion->update = 4;
    return 1;
}

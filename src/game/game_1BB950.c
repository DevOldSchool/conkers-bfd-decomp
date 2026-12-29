#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BB950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */


void joint_emitter_release(JointEmitterEffect *emitter) {
    joint_emitter_clear((struct JointEmitterState *)emitter);
    actor_detach_effect(emitter, emitter->actor);
}
void joint_emitter_free_later(void *emitter) {
    joint_emitter_release(emitter);
    effect_free_later(emitter);
}
void joint_emitter_free(void *emitter) {
    joint_emitter_release(emitter);
    effect_free(emitter);
}

void joint_particle_setup_flame(s8 *texture, u8 *flips, s8 *red, s8 *green, s8 *blue, u8 *colorAlpha, s16 *modes) {
    s32 variant;

    *flips = 2;
    if (random_u32() & 1) {
        *flips |= 1;
    }
    variant = random_u32() & 1;
    switch (variant) {                              /* irregular */
    case 0:
        *texture = 0x13;
        break;
    case 1:
        *texture = 0x14;
        break;
    }
    *red = 0;
    *green = 0;
    *blue = 0;
    *colorAlpha = 0xFF;
    *modes = 0x301;
}
/* Call context: color_palette_random: unique active project prototype */
void color_palette_random(u8, u8 *, u8 *, u8 *);

void joint_particle_setup_smoke(s8 *texture, u8 *flips, u8 *red, u8 *green, u8 *blue, u8 *colorAlpha, s16 *modes) {
    s32 palette;

    if (random_u32() & 1) {
        *flips |= 1;
    }
    *texture = 0x16;
    if (random_u32() & 1) {
        palette = 3;
    } else {
        palette = 4;
    }
    color_palette_random(palette, red, green, blue);
    *colorAlpha = 0xC8;
    *modes = 0x401;
}
void *joint_emitter_create_preset(s32, s16, s16, u8, u8, s32, const void *);

s32 effect_character_body_fire_to_smoke(JointEmitterEffect *emitter) {
    joint_emitter_create_preset((s32)emitter->actor, 3, 0, 0, emitter->eventKey, emitter->link.group,
                                gBodyFireToSmokeName);
    emitter->timer = 0x80;
    emitter->callback = -1;
    return 0;
}
s32 effect_character_tail_fire_to_smoke(JointEmitterEffect *emitter) {
    joint_emitter_create_preset((s32)emitter->actor, 4, 0, 0, emitter->eventKey, emitter->link.group,
                                gTailFireToSmokeName);
    emitter->timer = 0x80;
    emitter->callback = -1;
    return 0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* Call context: memcpy: verified SDK alias memcpy=0x10022EC0 in config/game/us-sdk.ld; prototype and unsigned size_t in lib/ultralib/include/compiler/ido/memory.h */
/* Call context: double_buffer_get: unique active project prototype */
void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct Game1BB950Strip {
    u8 unk_0[0x2C];
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f target;
    u8 unk_4C[0x74];
    u8 vertexTemplate[0x40];
    void *buffers[4];
    u8 unk_110[0x50];
    f32 swing;
} Game1BB950Strip;

void *func_1518E73C(Game1BB950Strip *arg0, s16 arg1) {
    Vtx *verts;
    void *result;
    f32 sinY;
    f32 cosY;
    f32 c;
    f32 s;
    f32 dist;
    f32 speed;
    f32 ac;
    f32 bs;
    f32 bc;
    f32 as;

    {
        u8 angle;
        s32 sign;
        u8 fresh;

        double_buffer_get(arg0->buffers, arg1, 0x40, (void **)&verts, &fresh);
        // RULE-EXCEPTION: once-used copy, the reference stores the returned copy to its own slot (0x1518E77C sw $v0,0x70($sp)); returning verts scores 755 (frame 0x70)
        result = verts;
        if (verts != NULL) {
            if (fresh) {
                memcpy(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
                memcpy((Vtx *)arg0->buffers[arg1] + 4, arg0->vertexTemplate, 0x40);
            }
        } else {
            return NULL;
        }
        cosY = gViewYawSin[arg1];
        sinY = gViewYawCos[arg1];
        sign = -1;
        dist = ((arg0->target.x - arg0->position.x) * sinY - cosY * (arg0->target.z - arg0->position.z)) * gFrameTimeStepInverse;
        if (dist < 0.0f) {
            dist = -dist;
            sign = 0;
        }
        speed = arg0->swing * sqrtf(dist);
        if (1.5707964f < speed) {
            speed = 1.5707964f;
        }
        if (sign) {
            speed = -speed;
        }
        angle = speed * 40.743664f;
        s = math_sin_byte(angle);
        c = math_cos_byte(angle);
    }
    ac = arg0->width * c;
    as = arg0->width * s;
    bs = arg0->height * s;
    bc = arg0->height * c;
    verts[0].v.ob[0] = arg0->position.x + ac * sinY;
    verts[0].v.ob[1] = arg0->position.y + as;
    verts[0].v.ob[2] = arg0->position.z - ac * cosY;
    verts[1].v.ob[0] = arg0->position.x + -ac * sinY;
    verts[1].v.ob[1] = arg0->position.y - as;
    verts[1].v.ob[2] = arg0->position.z - -ac * cosY;
    verts[2].v.ob[0] = arg0->position.x + -(ac + bs) * sinY;
    verts[2].v.ob[1] = arg0->position.y + bc - as;
    verts[2].v.ob[2] = arg0->position.z - -(ac + bs) * cosY;
    verts[3].v.ob[0] = arg0->position.x + (ac - bs) * sinY;
    verts[3].v.ob[1] = arg0->position.y + bc + as;
    verts[3].v.ob[2] = arg0->position.z - (ac - bs) * cosY;
    return result;
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12A460.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_150FCFB0(s32 arg0) {
    func_15103828();
}
typedef struct {
    /* 0x00 */ Actor *actor;
    /* 0x04 */ u8 unk4;
    /* 0x08 */ f32 width;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ LightEffect *unk24;
    /* 0x28 */ BeamEffect *unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ Game71820Hit hit;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ u8 unk56[2];
    /* 0x58 */ u8 unk58;
    /* 0x59 */ u8 unk59;
} Sub150FD514;

void collision_get_actor_ground(Game71820Hit *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, Game71820Hit *);
s32 actor_take_hit(void *, s32, u16, s32);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *beam_effect_create_on_ground_with_lights(BeamEffectParams *, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);

void func_150FCFD4(Actor *actor, u8 arg1, s32 group) {
    Game71820Hit hit;
    Vec3f pos;
    u8 grounded;
    s8 flag;
    Vec3f top;
    BeamEffectParams packet;
    Sub150FD514 effect;
    BeamEffect *object;

    if (actor->opacity >= 0xFF) {
        pos.x = actor->x_position;
        top.x = pos.x;
        top.y = actor->y_position + 100.0f;
        pos.z = actor->z_position;
        top.z = pos.z;
        collision_get_actor_ground(&hit, actor);
        if (collision_find_ground(&top, 0, -10000.0f, &hit) != 0) {
            pos.y = hit.height;
            grounded = 1;
        } else {
            pos.y = actor->y_position;
            grounded = 0;
        }
        actor_take_hit(actor, 0x39, actor->facingAngle, -1);
        effect.actor = actor;
        effect.unk4 = actor->unique_id;
        effect.width = 60.0f;
        effect.unkC = 50.0f;
        effect.unk10 = random_fraction() * 6.2831855f;
        effect.unk58 = 0;
        effect.unk14 = -2048.0f;
        effect.unk18 = -2048.0f;
        effect.unk1C = random_fraction() * 6.2831855f;
        effect.unk20 = random_fraction() * 6.2831855f;
        effect.unk24 = NULL;
        effect.unk28 = NULL;
        effect.unk2C = 0.0f;
        effect.hit = hit;
        effect.unk54 = sound_start_dynamic(0x69E, pos.x, pos.y, pos.z, 0x7D00, 0xBB8, 0x1F4, 0, 0, 0, 0, 0);
        if (grounded) {
            flag = 1;
        } else {
            flag = 0;
        }
        effect.unk59 = flag;
        packet.texture = 0x59;
        packet.callbackSet = 0xB;
        packet.modes = 0x5B1A;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red = 0xFF;
        packet.green = 0;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.alpha = 0xFF;
        packet.width = 0.0f;
        packet.height = 1500.0f;
        packet.position = pos;
        packet.unk_28 = gVectorZero;
        packet.unk_34.y = 0.0f;
        packet.flags = 0x24EC0008;
        packet.intensity = 0xFF;
        packet.unk_46 = 0;
        packet.unk_47 = 6;
        packet.visibility = 0;
        packet.viewMask = 0xFF;
        packet.groundMaterial = 0;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.unk_34.x = 1.0f;
        packet.unk_34.z = 1.0f;
        object = beam_effect_create_with_colors(&packet, (s32)&D_800A1EEC, 0, 0x2B, 0, 0x24, 0, 0, 0, 0x5C, arg1, group);
        if (object != NULL) {
            Sub150FD514 *data = (Sub150FD514 *)(object + 1);

            memcpy(data, &effect, sizeof(effect));
            {
                LightSettings light;
                s32 coords[3];

                light.flags = 2;
                light.updateCallback = 2;
                light.timer = 0x12C;
                light.callbackSet = 6;
                coords[0] = pos.x;
                coords[1] = pos.y;
                coords[2] = pos.z;
                data->unk24 = light_effect_create_flicker_at(&light, coords, 0xFF, 0, 0, 0xFF, 0, 0, 0x17, arg1, group);
            }
            if (grounded) {
                BeamEffectParams glow;

                glow.texture = 3;
                glow.callbackSet = 0;
                glow.modes = 0x3103;
                glow.timer = 0x12C;
                glow.frame = 0;
                glow.frameSpeed = 0;
                glow.red = 0xFF;
                glow.green = 0;
                glow.blue = 0;
                glow.colorAlpha = 0xFF;
                glow.alpha = 0xFF;
                glow.width = 1.0f;
                glow.height = 1.0f;
                glow.position.x = pos.x;
                glow.position.y = pos.y + 5.0f;
                glow.position.z = pos.z;
                glow.unk_28 = gVectorZero;
                glow.unk_34.x = 1.0f;
                glow.unk_34.y = 1.0f;
                glow.unk_34.z = 1.0f;
                glow.flags = 0x04EC0008;
                glow.intensity = 0xFF;
                glow.unk_46 = 0;
                glow.unk_47 = 6;
                glow.visibility = 0;
                glow.viewMask = 0xFF;
                glow.groundMaterial = 0;
                glow.fadeTime = 1;
                glow.fadeRate = 0xFF;
                data->unk28 = beam_effect_create_on_ground_with_lights(&glow, (s32)&gBeamDefaultColors, 0, 0, 0, 0, 0, 50.0f, 50.0f, 0, (s32)hit.points, 0, 0, 0, 0, arg1, group);
            }
        }
    }
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sinf(f32);
f32 math_sin(f32);
void *scorch_mark_create(f32, s32, void *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);
void actor_spark_burst_create(void *, s16, s16, u8, s32);
f32 math_wrap_two_pi(f32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);

s32 func_150FD514(BeamEffect *arg0) {
    Actor *obj;
    Sub150FD514 *sub;
    f32 z;
    f32 x;
    f32 pos[3];

    obj = *(Actor **)(arg0 + 1);
    if (obj != NULL) {
        sub = (Sub150FD514 *)(arg0 + 1);
        if (obj->interaction_state == 0 || obj->unique_id != sub->unk4) {
            sub->actor = NULL;
            obj = NULL;
        }
        x = obj->x_position;
        z = obj->z_position;
    } else {
        sub = (Sub150FD514 *)(arg0 + 1);
        x = arg0->position.x;
        z = arg0->position.z;
    }
    if (obj != NULL) {
        actor_request_tint(obj, 0xFF, 0, 0, 0xFF, 0, 4);
        sub->unk2C += (0.091000006f + random_fraction() * 0.07f) * gFrameTimeStep;
        while (sub->unk2C > 1.0f) {
            actor_spark_burst_create(obj, random_u32() & 0xFF, random_u32() % 101 - 0x3F, arg0->unk_0C, arg0->link.group);
            sub->unk2C -= 1.0f;
        }
    }
    if (sub->unkC > 20.0f) {
        arg0->width = (50.0f - sub->unkC) * 0.033333335f * sub->width;
    } else if (sub->unkC > 10.0f) {
        arg0->width = sub->width;
    } else {
        arg0->width = sub->unkC * 0.1f * sub->width;
        if (sub->unk58 == 0) {
            if (obj != NULL) {
                actor_take_hit(obj, 0x16, obj->facingAngle, -1);
                sound_play(0x69D, 0x7D00, 0, 0, 0, arg0->position.x, arg0->position.y, arg0->position.z, 500, 3000);
            }
            sub->unk58 = 1;
            explosion_rumble_create(&arg0->position, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg0->unk_0C, arg0->link.group);
            explosion_shake_views(&arg0->position, 506.0f, 1013.0f, 0.0009871669f, 5, arg0->unk_0C, arg0->link.group);
            if (sub->unk59 & 1) {
                pos[0] = arg0->position.x;
                pos[1] = sub->hit.height;
                pos[2] = arg0->position.z;
                scorch_mark_create(random_fraction() * 78.0f + 125.0f, (random_u32() % 76 + 0xB4) & 0xFF, sub->hit.points, pos, random_u32() % 207 + 0x12E, 0, 1, 0, 0, 0, arg0->unk_0C, 0);
                smoke_column_create(pos, random_u32() % 80 + 0xF3, arg0->unk_0C, arg0->link.group);
            }
        }
    }
    arg0->alpha = sinf(sub->unk10) * 57.0f + 198.0f;
    sub->unk10 += 0.28500003f * gFrameTimeStep;
    sub->unk10 = math_wrap_two_pi(sub->unk10);
    sub->unk1C += 0.10700001f * gFrameTimeStep;
    sub->unk20 += -0.086f * gFrameTimeStep;
    sub->unk1C = math_wrap_two_pi(sub->unk1C);
    sub->unk20 = math_wrap_two_pi(sub->unk20);
    sub->unk14 = math_sin(sub->unk1C) * 1666.0f + -4633.0f;
    sub->unk18 = math_sin(sub->unk20) * 1192.0f + 1242.0f;
    if (sub->unk28 != NULL) {
        sub->unk28->width = sub->unk28->height = arg0->width * 0.02f;
        sub->unk28->alpha = arg0->alpha;
        sub->unk28->position.x = x;
        sub->unk28->position.z = z;
    }
    arg0->position.x = x;
    arg0->position.z = z;
    sub->unkC -= gFrameTimeStep;
    if (sub->unkC < 0.0f) {
        return 0;
    }
    return 1;
}
void func_150FDB0C(BeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *temp_v0;

    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (arg2 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            temp_v0->actor = 0;
        }
    }
}

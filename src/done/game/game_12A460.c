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
    /* 0x00 */ struct127 *actor;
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

typedef struct Game12A460Packet {
    u8 texture;
    s8 callbackSet;
    s16 modes;
    s16 timer;
    u8 unk_6[2];
    s32 frame;
    s32 frameSpeed;
    u8 colour[4];
    f32 scale[2];
    Vec3f position;
    Vec3f rotation;
    f32 size[3];
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46;
    u8 unk_47;
    s32 visibility;
    u8 viewMask;
    u8 unk_4D[3];
    s32 unk_50;
    s16 fadeTime;
    s16 fadeRate;
} Game12A460Packet;

void func_1504715C(Game71820Hit *, void *);
s32 func_15046C80(Vec3f *, u16, f32, Game71820Hit *);
s32 func_1505D024(void *, s32, u16, s32);
f32 func_150ADA68(void);
void *memcpy(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void *func_1513D594(s32, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);

void func_150FCFD4(struct127 *actor, u8 arg1, s32 group) {
    Game71820Hit hit;
    Vec3f pos;
    u8 grounded;
    s8 flag;
    Vec3f top;
    Game12A460Packet packet;
    Sub150FD514 effect;
    BeamEffect *object;

    if (actor->opacity >= 0xFF) {
        pos.x = actor->x_position;
        top.x = pos.x;
        top.y = actor->y_position + 100.0f;
        pos.z = actor->z_position;
        top.z = pos.z;
        func_1504715C(&hit, actor);
        if (func_15046C80(&top, 0, -10000.0f, &hit) != 0) {
            pos.y = hit.height;
            grounded = 1;
        } else {
            pos.y = actor->y_position;
            grounded = 0;
        }
        func_1505D024(actor, 0x39, actor->facingAngle, -1);
        effect.actor = actor;
        effect.unk4 = actor->unique_id;
        effect.width = 60.0f;
        effect.unkC = 50.0f;
        effect.unk10 = func_150ADA68() * 6.2831855f;
        effect.unk58 = 0;
        effect.unk14 = -2048.0f;
        effect.unk18 = -2048.0f;
        effect.unk1C = func_150ADA68() * 6.2831855f;
        effect.unk20 = func_150ADA68() * 6.2831855f;
        effect.unk24 = NULL;
        effect.unk28 = NULL;
        effect.unk2C = 0.0f;
        effect.hit = hit;
        effect.unk54 = func_1000FA64(0x69E, pos.x, pos.y, pos.z, 0x7D00, 0xBB8, 0x1F4, 0, 0, 0, 0, 0);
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
        packet.colour[0] = 0xFF;
        packet.colour[1] = 0;
        packet.colour[2] = 0;
        packet.colour[3] = 0xFF;
        packet.alpha = 0xFF;
        packet.scale[0] = 0.0f;
        packet.scale[1] = 1500.0f;
        packet.position = pos;
        packet.rotation = gVectorZero;
        packet.size[1] = 0.0f;
        packet.flags = 0x24EC0008;
        packet.intensity = 0xFF;
        packet.unk_46 = 0;
        packet.unk_47 = 6;
        packet.visibility = 0;
        packet.viewMask = 0xFF;
        packet.unk_50 = 0;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.size[0] = 1.0f;
        packet.size[2] = 1.0f;
        object = func_1513D2F0((s32)&packet, (s32)&D_800A1EEC, 0, 0x2B, 0, 0x24, 0, 0, 0, 0x5C, arg1, group);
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
                data->unk24 = func_1516284C(&light, coords, 0xFF, 0, 0, 0xFF, 0, 0, 0x17, arg1, group);
            }
            if (grounded) {
                Game12A460Packet glow;

                glow.texture = 3;
                glow.callbackSet = 0;
                glow.modes = 0x3103;
                glow.timer = 0x12C;
                glow.frame = 0;
                glow.frameSpeed = 0;
                glow.colour[0] = 0xFF;
                glow.colour[1] = 0;
                glow.colour[2] = 0;
                glow.colour[3] = 0xFF;
                glow.alpha = 0xFF;
                glow.scale[0] = 1.0f;
                glow.scale[1] = 1.0f;
                glow.position.x = pos.x;
                glow.position.y = pos.y + 5.0f;
                glow.position.z = pos.z;
                glow.rotation = gVectorZero;
                glow.size[0] = 1.0f;
                glow.size[1] = 1.0f;
                glow.size[2] = 1.0f;
                glow.flags = 0x04EC0008;
                glow.intensity = 0xFF;
                glow.unk_46 = 0;
                glow.unk_47 = 6;
                glow.visibility = 0;
                glow.viewMask = 0xFF;
                glow.unk_50 = 0;
                glow.fadeTime = 1;
                glow.fadeRate = 0xFF;
                data->unk28 = func_1513D594((s32)&glow, (s32)&D_800A4AA0, 0, 0, 0, 0, 0, 50.0f, 50.0f, 0, (s32)hit.points, 0, 0, 0, 0, arg1, group);
            }
        }
    }
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_15047D60(f32);
f32 func_150AD78C(f32);
void *func_150E7FEC(f32, s32, void *, void *, s16, u8, u8, u8, u8, u8, u8, s32);
void func_150E83AC(void *, s16, u8, s32);
void func_15107B78(void *, s16, s16, u8, s32);
f32 math_wrap_two_pi(f32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);

s32 func_150FD514(BeamEffect *arg0) {
    struct127 *obj;
    Sub150FD514 *sub;
    f32 z;
    f32 x;
    f32 pos[3];

    obj = *(struct127 **)(arg0 + 1);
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
        func_1502EA98(obj, 0xFF, 0, 0, 0xFF, 0, 4);
        sub->unk2C += (0.091000006f + func_150ADA68() * 0.07f) * gFrameTimeStep;
        while (sub->unk2C > 1.0f) {
            func_15107B78(obj, func_150ADA20() & 0xFF, func_150ADA20() % 101 - 0x3F, arg0->unk_0C, arg0->link.group);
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
                func_1505D024(obj, 0x16, obj->facingAngle, -1);
                sound_play(0x69D, 0x7D00, 0, 0, 0, arg0->position.x, arg0->position.y, arg0->position.z, 500, 3000);
            }
            sub->unk58 = 1;
            func_151D5404(&arg0->position, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg0->unk_0C, arg0->link.group);
            func_151D5334(&arg0->position, 506.0f, 1013.0f, 0.0009871669f, 5, arg0->unk_0C, arg0->link.group);
            if (sub->unk59 & 1) {
                pos[0] = arg0->position.x;
                pos[1] = sub->hit.height;
                pos[2] = arg0->position.z;
                func_150E7FEC(func_150ADA68() * 78.0f + 125.0f, (func_150ADA20() % 76 + 0xB4) & 0xFF, sub->hit.points, pos, func_150ADA20() % 207 + 0x12E, 0, 1, 0, 0, 0, arg0->unk_0C, 0);
                func_150E83AC(pos, func_150ADA20() % 80 + 0xF3, arg0->unk_0C, arg0->link.group);
            }
        }
    }
    arg0->alpha = func_15047D60(sub->unk10) * 57.0f + 198.0f;
    sub->unk10 += 0.28500003f * gFrameTimeStep;
    sub->unk10 = math_wrap_two_pi(sub->unk10);
    sub->unk1C += 0.10700001f * gFrameTimeStep;
    sub->unk20 += -0.086f * gFrameTimeStep;
    sub->unk1C = math_wrap_two_pi(sub->unk1C);
    sub->unk20 = math_wrap_two_pi(sub->unk20);
    sub->unk14 = func_150AD78C(sub->unk1C) * 1666.0f + -4633.0f;
    sub->unk18 = func_150AD78C(sub->unk20) * 1192.0f + 1242.0f;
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
            temp_v0->actor = (struct struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct struct127 *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (arg2 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            temp_v0->actor = 0;
        }
    }
}

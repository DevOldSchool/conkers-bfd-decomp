#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1EB6C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

f32 func_150ADA68();                                /* extern */

s32 func_151BE210(BeamEffect *arg0) {
    Game127060BurstSpark *s = (Game127060BurstSpark *)(arg0 + 1);
    f32 scale;

    s->field24 -= D_800BE9A4;
    if (s->field24 < 0.0f) {
        s->field24 = func_150ADA68() * 4.0f;
        s->field18 = func_150ADA68() * s->field10 + s->field08;
    }
    arg0->width += (s->field18 - arg0->width) * 0.35f;
    s->field28 -= D_800BE9A4;
    if (s->field28 < 0.0f) {
        s->field28 = func_150ADA68() * 9.0f;
        if (func_150ADA20() & 1) {
            s->field1C = func_150ADA68() * s->field14 + s->field0C;
        } else {
            s->field1C = func_150ADA68() * s->field20 + s->field0C;
        }
    }
    arg0->height += (s->field1C - arg0->height) * 0.4f;
    s->field38 -= D_800BE9A4;
    if (s->field38 < 0.0f) {
        s->field38 = func_150ADA68() * 10.0f;
        s->field34 = func_150ADA68() * s->field30 + s->field2C;
    }
    scale = 0.65000004f;
    s->field3C += (s->field34 - s->field3C) * 0.4f;
    arg0->alpha = s->field3C;
    s->field40 += (s->field48 - s->field40) * scale;
    s->field44 += (s->field4C - s->field44) * scale;
    return 1;
}

typedef struct Game169510RibbonScale {
    f32 width, length;
} Game169510RibbonScale;

void *func_1513FAB4(void *arg0, u8 arg1, Game169510RibbonScale *arg2, s16 arg3);

void *func_151BE4B8(BeamEffect *arg0, s16 arg1) {
    Game127060BurstSpark *state;
    struct127 *linked;
    Game169510RibbonScale scale;

    linked = ((Game127060BurstSpark *)(arg0 + 1))->owner;
    if ((linked->unique_id != ((Game127060BurstSpark *)(arg0 + 1))->id) ||
        (state = (Game127060BurstSpark *)(arg0 + 1), linked->interaction_state == 0)) {
        func_1516972C(arg0);
        return 0;
    }
    if (!(state->field58 & 1)) {
        return 0;
    }
    scale.width = state->field40 * state->field54;
    scale.length = state->field44 * state->field54;
    return func_1513FAB4(arg0, 0, &scale, arg1);
}
/* What follows the sprites that func_151BD43C makes. */
typedef struct Game1EB6C0SpritePayload {
    f32 drag;
    u8 unk_04[4];
    EffectOwner owner;
} Game1EB6C0SpritePayload;

void func_151BE558(void *arg0, void *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = &((Game1EB6C0SpritePayload *)((SpriteEffect *)arg0 + 1))->owner;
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
            func_1516972C((u8 *)arg0);
        }
    }
}

void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151BE604(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, (s32) arg2, arg0 + 0x110, arg0 + 0x114, arg0);
}
void func_151BE644(void *arg0) {
    Game127060BurstSpark *temp_v0;
    TimedEffect *temp_v1;

    temp_v0 = (Game127060BurstSpark *)((BeamEffect *)arg0 + 1);
    if (((Game127060BurstSpark *)((BeamEffect *)arg0 + 1))->object != 0) {
        temp_v1 = temp_v0->object;
        temp_v1++;
        ((Game127060BurstData *)temp_v1)->sparks[temp_v0->index] = 0;
    }
}
void func_151BE644(void *arg0);

void func_151BE674(void *arg0) {
    func_151BE644(arg0);
    func_1513CA6C(arg0);
}
void func_151BE6A0(void *arg0) {
    func_151BE644(arg0);
    func_1513CAA0(arg0);
}
typedef struct Game1EB6C0Choices {
    s32 values[4];
} Game1EB6C0Choices;

extern const Game1EB6C0Choices D_800AA7A8;

s32 func_151BE6CC(void *arg0) {
    f32 current;
    Game1EB6C0Choices choices;
    Game16DC80Inner *state;

    choices = D_800AA7A8;
    state = &((FlareBeamEffect *)arg0)->flare;
    ((Game127060BurstGlow *)((FlareBeamEffect *)arg0 + 1))->field00 -= D_800BE9E4;
    if (((Game127060BurstGlow *)((FlareBeamEffect *)arg0 + 1))->field00 < 0) {
        ((FlareBeamEffect *)arg0)->beam.texture = (s8)choices.values[func_150ADA20() & 3];
        ((Game127060BurstGlow *)((FlareBeamEffect *)arg0 + 1))->field00 = (s16)((func_150ADA20() & 7) + 3);
    }
    current = state->size;
    state->size += (((Game127060BurstGlow *)((FlareBeamEffect *)arg0 + 1))->field04 - current) * 0.65000004f;
    return 1;
}
void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151BE788(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, (s32) arg2, arg0 + 0x180, arg0 + 0x184, arg0);
}
void func_151BE7C8(void *arg0) {
    Game127060BurstGlow *temp_v0;
    TimedEffect *temp_v1;

    temp_v0 = (Game127060BurstGlow *)((FlareBeamEffect *)arg0 + 1);
    if (((Game127060BurstGlow *)((FlareBeamEffect *)arg0 + 1))->object != 0) {
        temp_v1 = temp_v0->object;
        temp_v1++;
        ((Game127060BurstData *)temp_v1)->glows[temp_v0->index] = 0;
    }
}
void func_151BE7C8(void *arg0);

void func_151BE7F8(void *arg0) {
    func_151BE7C8(arg0);
    func_151411A4(arg0);
}
void func_151BE824(void *arg0) {
    func_151BE7C8(arg0);
    func_151411C4(arg0);
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FC5F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct GameFC5F0Surface {
    f32 height;
    s16 vertices[9];
    u8 pad16[2];
    s32 value18;
    u8 flags, kind, pad1E[2];
    void *object;
} GameFC5F0Surface;

void func_1504715C(GameFC5F0Surface *, void *);
f32 func_150ADA68(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

typedef struct GameFC5F0Payload {
    EffectOwner owner;
    f32 pending;            // particles still to make
} GameFC5F0Payload;

void func_150CF140(u8 *arg0) {
    u8 angle;
    struct127 *owner;
    Vec3f origin;
    f32 radius;
    GameFC5F0Surface surface;
    f32 upper, lower;
    Vec3f position, direction;
    GameFC5F0Payload *state;

    owner = ((GameFC5F0Payload *)((TimedEffect *)arg0 + 1))->owner.actor;
    state = (GameFC5F0Payload *)((TimedEffect *)arg0 + 1);
    if (owner->interaction_state == 0 || owner->unique_id != state->owner.actorKey) {
        ((TimedEffect *)arg0)->timer = -1;
        return;
    }
    if (owner->jointMatrices != NULL) {
        state->pending += (0.06f + func_150ADA68() * 0.0704f) * gFrameTimeStep;
        func_1515C244(owner, &origin, &upper, &lower);
        radius = (upper + lower) * 0.5f;
        func_1504715C(&surface, owner);
        while (state->pending > 1.0f) {
            angle = func_150ADA20() & 0xFF;
            math_spherical_to_vector(angle, (s16)((func_150ADA20() % 76U) - 0x40), radius, &position);
            position.x += origin.x;
            position.y += origin.y;
            position.z += origin.z;
            math_spherical_to_vector(angle, (s16)((func_150ADA20() % 54U) - 0x38),
                           func_150ADA68() * 1.4430001f + 2.2680001f, &direction);
            func_151D9014(&position.x, &direction.x, 5, func_150ADA68() * 0.286f + -0.78700006f,
                           (func_150ADA20() % 21U) + 0x1E, (func_150ADA20() % 156U) + 0x64,
                           func_150ADA68() * 50.0f + 48.0f, 1, 1.0f, 1.0f,
                           0, &surface, 1, 0, arg0[0xC], arg0[1]);
            state->pending -= 1.0f;
        }
    }
}


void func_150CF484(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *temp_v0;
    s32 first;

    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0) {
        first = arg1->subject.address;
        if ((first == (s32)temp_v0->actor) || (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            temp_v0->actor = (struct struct127 *)arg1->subject.address;
            temp_v0->actorKey = arg1->unk_08;
        }
    }
}

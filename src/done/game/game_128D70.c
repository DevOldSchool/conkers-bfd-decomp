#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_128D70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct Game128D70Sprite {
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 field11;
    s16 lifetime;
    s16 flags;
    s16 fadeTime;
    s16 fadeRate;
    u8 field1A;
    u8 color[9];
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;
    s32 combineMode;
    s32 renderFlags2;
    s32 renderFlags3;
    u8 primMode;
    u8 envMode;
    u8 pad42[2];
    u8 player;
    u8 pad45[0x13];
} Game128D70Sprite;

typedef struct Game128D70Target {
    u8 side;
    struct108 *player;
} Game128D70Target;

s32 *func_1507515C(s32);
f32 func_150ADA68(void);
void func_15145EA4(f32 **, f32 **, s32, s32);
void func_151450B4(void *, void *, void *);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *, u8, u8, u8, u8, u8,
                    u8, s8, s32, f32, u8, s8, s32, u8, s32);
void *func_15102B38(s32, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void func_1515572C(s32, u8);

void func_150FB8C0(struct127 *arg0, u8 arg1, f32 arg2, u8 arg3, u8 arg4, s32 arg5) {
    static const u8 D_800A1DD0[2] = { 5, 7 };
    static const Vec3f D_800A1DD4[2] = { { 13.0f, 0.0f, 200.0f }, { -13.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1DEC[2] = { { 13.0f, 0.0f, 300.0f }, { -13.0f, 0.0f, 300.0f } };
    static const Vec3f D_800A1E04[2] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1E1C[2] = { { 13.0f, 50.0f, 220.0f }, { -13.0f, 50.0f, 220.0f } };
    static const u8 D_800A1E34[2] = { 3, 2 };
    static const Vec3f D_800A1E38[2] = { { 0.0f, 0.0f, 200.0f }, { 0.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1E50[2] = { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 300.0f } };
    static const Vec3f D_800A1E68[2] = { { 50.0f, 0.0f, 200.0f }, { -50.0f, 0.0f, 200.0f } };
    static const Vec3f D_800A1E80[2] = { { 0.0f, 50.0f, 220.0f }, { 0.0f, 50.0f, 220.0f } };
    struct127 *actor;
    u8 aiming;
    Vec3f position;
    Vec3f target;
    Vec3f hit;
    Vec3f direction;
    Vec3f start;
    Vec3f end;
    f32 *inputs[3];
    f32 *outputs[3];
    s32 transform;
    Vec3f offset;

    // RULE-EXCEPTION: always-false test, the reference compares the u8 arg1 with zero (bltz $v0 at 0x150FB8F0);
    // without it the score is 2365
    if (arg0 == NULL || arg1 < 0 || arg1 >= 2) {
        return;
    }
    if (arg3) {
        actor = NULL;
        aiming = 0;
    } else {
        actor = (struct127 *)func_1507515C((s32)arg0);
        if (actor == NULL || actor->extension == NULL) {
            return;
        }
        if (actor->extension->firstPersonView) {
            aiming = 1;
        } else {
            aiming = 0;
        }
    }
    if (arg0->jointMatrices == NULL) {
        return;
    }
    if (arg0->id == 0x23) {
        inputs[0] = (f32 *)&D_800A1E38[arg1];
        if (aiming) {
            inputs[1] = (f32 *)&D_800A1E68[arg1];
        } else {
            inputs[1] = (f32 *)&D_800A1E50[arg1];
        }
        inputs[2] = (f32 *)&D_800A1E80[arg1];
        transform = (s32)&arg0->jointMatrices[D_800A1E34[arg1]];
    } else {
        offset.x = (13.0f - (1.0f + func_150ADA68() * 6.0f)) * (arg1 ? -1 : 1);
        offset.y = D_800A1DEC[arg1].y;
        offset.z = D_800A1DEC[arg1].z;
        inputs[0] = (f32 *)&D_800A1DD4[arg1];
        if (aiming) {
            inputs[1] = (f32 *)&D_800A1E04[arg1];
        } else {
            inputs[1] = &offset.x;
        }
        inputs[2] = (f32 *)&D_800A1E1C[arg1];
        transform = (s32)&arg0->jointMatrices[D_800A1DD0[arg1]];
    }
    outputs[0] = &position.x;
    if (aiming) {
        outputs[1] = &start.x;
    } else {
        outputs[1] = &target.x;
    }
    outputs[2] = &end.x;
    func_15145EA4(inputs, outputs, transform, aiming ? 3 : 2);
    if (aiming) {
        Vec3f normal;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 t;
        Vec3f *point;

        point = &actor->extension->viewOrigin;
        start.x -= position.x;
        start.y -= position.y;
        start.z -= position.z;
        end.x -= position.x;
        end.y -= position.y;
        end.z -= position.z;
        func_151450B4(&start, &end, &normal);
        dx = position.x - point->x;
        dy = position.y - point->y;
        dz = position.z - point->z;
        t = (normal.x * dx + normal.y * dy + normal.z * dz) /
            (normal.x * actor->extension->viewDirection.x + normal.y * actor->extension->viewDirection.y +
             normal.z * actor->extension->viewDirection.z);
        hit.x = point->x + t * actor->extension->viewDirection.x;
        hit.y = point->y + t * actor->extension->viewDirection.y;
        hit.z = point->z + t * actor->extension->viewDirection.z;
        direction.x = actor->extension->viewDirection.x;
        direction.y = actor->extension->viewDirection.y;
        direction.z = actor->extension->viewDirection.z;
    } else {
        target.x -= position.x;
        target.y -= position.y;
        target.z -= position.z;
    }
    // RULE-EXCEPTION: block scope, mask and kind have homes (0x12F, 0x12E) just below the locals of the aiming arm
    // above, so they are declared after them; declared at the top of the function the frame is 0x1D0 instead of 0x1C8
    {
        u8 mask;
        s8 kind;

        if (!aiming || actor->camera == NULL) {
            mask = 0xFF;
        } else {
            // RULE-EXCEPTION: compiler-deleted & 0xFF (as in func_150FC368), without it here and for flashMask below
            // the temporaries are renumbered and the score is 1695
            mask = ~(1U << actor->camera->viewIndex) & 0xFF;
        }
        if (D_800BE9F0 == LEVEL_WMP_TUNNELS || D_800BE9F0 == LEVEL_W2_MACHINEGUNNEST) {
            kind = 5;
        } else {
            kind = 4;
        }
        func_151C229C(&position, aiming ? NULL : &target, aiming ? (s32)&hit : 0,
                      aiming ? &direction : NULL, aiming ? 1 : 0, 0, 252.0f, 0.003968254f,
                      func_150ADA68() * 20.0f + 75.0f, func_150ADA68() * 250.0f + 502.0f, 50.0f,
                      func_150ADA20() % 31U + 0xE1, actor != NULL ? (u8 *)actor : (u8 *)arg0, 1, 1,
                      D_800BE616 ? 0 : 1, 0x32, 0, 1, kind, 0x2C, arg2, mask, 0, 0, arg4, arg5);
    }
    if ((arg0->hiddenViews & 0xF) != 0xF) {
        if (!(func_150ADA20() & 7)) {
            LightSettings light;
            s32 lightPosition[3];

            light.flags = 3;
            light.updateCallback = -1;
            light.timer = func_150ADA20() % 5U + 4;
            light.callbackSet = 0;
            lightPosition[0] = position.x;
            lightPosition[1] = position.y;
            lightPosition[2] = position.z;
            func_151602C0(&light, lightPosition, func_150ADA20() % 31U + 0x46, 0xFF, 0xFF, 0xFF,
                          0xFF, 0, 0, arg4, arg5);
        }
        if (!(func_150ADA20() & 1)) {
            f32 values[2];
            u8 flashMask;

            values[1] = func_150ADA68() * 2.4350002f + 3.5340002f;
            values[0] = func_150ADA68() * 43.4f + 48.4f;
            if (!aiming || actor->camera == NULL) {
                flashMask = 0xFF;
            } else {
                flashMask = ~(1U << actor->camera->viewIndex) & 0xFF;
            }
            func_15102B38((s32)arg0,
                          arg0->id == 0x23 ? D_800A1E34[arg1] : D_800A1DD0[arg1],
                          (Vec3f *)(arg0->id == 0x23 ? &D_800A1E38[arg1] : &D_800A1DD4[arg1]),
                          (Vec3f *)(arg0->id == 0x23 ? &D_800A1E50[arg1] : &D_800A1DEC[arg1]),
                          values, func_150ADA20() % 3U + 4, func_150ADA20() % 101U + 0x9B,
                          func_150ADA68() * 1012.0f + 1497.0f, (s32)&position, flashMask, 0, -1,
                          arg4, arg5);
        }
    }
    if (aiming && actor->camera != NULL) {
        Game128D70Sprite sprite;
        Game128D70Target pair;

        if (arg1) {
            sprite.x = -59.0f;
        } else {
            sprite.x = 59.0f;
        }
        sprite.y = 68.0f;
        sprite.halfWidth = func_150ADA68() * 20.0f + 40.0f;
        sprite.halfHeight = func_150ADA68() * 20.0f + 80.0f;
        sprite.texture = 0x80;
        sprite.lifetime = (func_150ADA20() & 3) + 5;
        // RULE-EXCEPTION: flag spelling, | 0x39 renumbers the temporaries (ori $t4,$v1,0x39 at 0x150FC248) and scores
        // 2020; | 1 | 0x38 and | 1 | 8 | 0x30 also 2020; the reverse order of the four bits also scores 0
        sprite.flags = (arg1 ? 2 : 0) | 1 | 8 | 0x10 | 0x20;
        sprite.fadeTime = 3;
        sprite.fadeRate = 0x55;
        sprite.field1A = 0;
        sprite.color[0] = 0xFF;
        sprite.color[1] = 0xFF;
        sprite.color[2] = 0xFF;
        sprite.color[3] = func_150ADA20() % 56U + 0xC8;
        sprite.color[4] = 0xFF;
        sprite.color[5] = 0xFF;
        sprite.color[6] = 0xFF;
        sprite.color[7] = 0xFF;
        sprite.color[8] = 0xFF;
        sprite.renderFlags = 0;
        sprite.geometrySet = 0x200004;
        sprite.geometryClear = 0x1F0601;
        sprite.renderMode = 3;
        sprite.combineMode = 0x22;
        sprite.renderFlags2 = 0x80;
        sprite.renderFlags3 = 0x20;
        sprite.primMode = 0;
        sprite.envMode = 7;
        sprite.player = actor->camera->viewIndex;
        func_1515548C(&sprite, 0, 0, 0, 0, 0, arg5);
        pair.side = arg1;
        pair.player = actor->camera;
        func_1515572C((s32)&pair, 0x37);
    }
}

/* Call context: func_151C3B0C: unique active project prototype */
void func_151C3B0C(void *, f32, f32, f32, f32, u8, u8, u8);

/* What func_151C229C (game_1EF500) puts behind its beam, 0xB0 bytes, as far as it is used here. */
typedef struct Game128D70Shot {
    u8 unk_00[0x90];
    struct127 *owner;       // who fired it
    u8 ownerId;             // the unique_id of owner
} Game128D70Shot;

void func_150FC368(BeamEffect *arg0) {
    u8 var_v0;
    struct127 *temp_v0;
    struct126 *temp_v1;
    struct108 *temp_v1_2;

    temp_v0 = ((Game128D70Shot *)(arg0 + 1))->owner;
    if ((temp_v0 == 0) || (temp_v0->interaction_state == 0) || (temp_v0->id == 0xFF) || (temp_v0->unique_id != ((Game128D70Shot *)(arg0 + 1))->ownerId) || (temp_v1 = temp_v0->extension, (temp_v1 == 0)) || (temp_v1->computerControlled != 0) || (temp_v0->playerIndex == 0xFF) || (temp_v1_2 = temp_v0->camera, (temp_v1_2 == 0))) {
        var_v0 = 0xFF;
    } else {
        var_v0 = ~(1U << temp_v1_2->viewIndex) & 0xFF;
    }
    func_151C3B0C(arg0, 1.0f, 1.0f, 0.6f, 0.0f, 0xFF, 0xFF, var_v0);
}

typedef struct Game128D70Owner {
    struct127 *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
    u8 fieldC;
    u8 mode;
    u8 padE[2];
    void *effect;
    s16 field14;
    s8 player;
    u8 pad17;
    struct127 *other;
    u8 otherType;
    u8 field1D;
    u8 pad1E[2];
} Game128D70Owner;

typedef struct Game128D70Effect {
    u8 kind;
    s8 field1;
    s8 field2;
    u8 pad3;
    s16 lifetime;
    u8 player;
    u8 pad7;
    f32 field8, fieldC, field10, field14, field18, field1C;
    f32 field20, field24, field28, field2C, field30, field34;
} Game128D70Effect;

void *func_10022EC0(void *, const void *, u32);
void *func_15164780(u8 *, s32, u8, s32);

void func_150FC438(struct127 *arg0, struct127 *arg1, u8 arg2, u8 arg3) {
    Game128D70Owner owner;
    u8 *object;
    struct108 *player;
    Game128D70Effect effect;
    Game128D70Owner *result;

    owner.owner = arg0;
    owner.type = arg0->unique_id;
    owner.value = 0.0f;
    owner.fieldC = 0;
    owner.mode = arg2;
    owner.effect = 0;
    owner.field14 = 0;
    owner.field1D = arg3;
    if (arg1 != 0 && (player = arg1->camera) != 0) {
        owner.player = player->viewIndex;
    } else {
        owner.player = -1;
    }
    owner.other = arg1;
    if (arg1 != 0) {
        owner.otherType = arg1->unique_id;
    } else {
        owner.otherType = 0xFF;
    }
    object = func_15149130(0x12C, -1, 0x27, -1, 0, 0x25, 0x20, 0xFF, 1);
    result = (Game128D70Owner *)((u32)object + 0x28U);
    if (object != 0) {
        func_10022EC0(result, &owner, 0x20);
        if (arg1 != 0 && arg1->camera != 0) {
            effect.kind = 4;
            effect.field1 = -1;
            effect.field2 = -1;
            effect.lifetime = 0x12C;
            effect.player = arg1->camera->viewIndex;
            effect.field8 = 12.0f;
            effect.fieldC = 20.0f;
            effect.field10 = 19.0f;
            effect.field14 = 0.1977f;
            effect.field18 = 0.2346f;
            effect.field1C = 0.1586f;
            effect.field20 = 0.569f;
            effect.field24 = 0.72f;
            effect.field28 = 1.149f;
            effect.field2C = 1.8865999f;
            effect.field30 = 1.9912f;
            effect.field34 = 1.2549f;
            result->effect = func_15164780((u8 *)&effect, 0, 0xFF, 1);
        }
    }
}
void *func_151D8868(s8 *, s32, u8, s32);

void func_150FC614(TimedEffect *arg0) {
    struct127 *actor;
    Game128D70Owner *owner;
    s8 event[8];
    struct126 *state;

    actor = *(struct127 **)(arg0 + 1);
    if (actor->interaction_state == 0 ||
        (owner = (Game128D70Owner *)(arg0 + 1), actor->id == 0xFF) ||
        actor->unique_id != owner->type || D_800C35EA[0] == 1) {
        arg0->timer = -1;
        return;
    }
    if (actor->animationId.uh != owner->field1D) {
        arg0->timer = -1;
        return;
    }
    owner->value -= D_800BE9A4;
    if (owner->value < 0.0f) {
        do {
            func_150FB8C0(actor, owner->fieldC, -owner->value, owner->mode,
                           arg0->unk_0C, arg0->link.group);
            owner->fieldC ^= 1;
            if (owner->other != 0) {
                state = owner->other->extension;
                if (state != 0) {
                    state->attackCount += 1;
                }
            }
            owner->value += 4.0f + func_150ADA68() * 4.0f;
        } while (owner->value < 0.0f);
    }
    if (owner->player != -1) {
        owner->field14 -= D_800BE9E4;
        if (owner->field14 < 0) {
            event[0] = 1;
            func_150ADA20();
            *(s16 *)&event[2] = 0x1E;
            event[5] = 1 << owner->player;
            event[4] = (func_150ADA20() % 6U) + 3;
            event[6] = -1;
            func_151D8868(event, 0, arg0->unk_0C, arg0->link.group);
            func_150ADA20();
            owner->field14 = 0xFA;
        }
    }
}

void func_150FC818(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game128D70Owner *state = (Game128D70Owner *)(arg0 + 1);
    s32 current;

    if (arg2 == 0) {
        s32 first;
        s32 subtype;

        first = arg1->subject.address;
        current = (s32)state->owner;
        if ((current == first) ||
            ((subtype = arg1->unk_04.key) == state->type)) {
            func_1516972C(arg0);
            return;
        }
        current = (s32)state->other;
        if ((current != 0) &&
            ((first == current) || (subtype == state->otherType))) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        s32 first;
        s32 second;

        first = arg1->subject.address;
        current = (s32)state->owner;
        if (first == current) {
            state->owner = (struct127 *)arg1->unk_04.address;
            state->type = arg1->unk_09;
            return;
        }
        second = arg1->unk_04.address;
        if (second == current) {
            state->owner = (struct127 *)first;
            state->type = arg1->unk_08;
            return;
        }
        current = (s32)state->other;
        if (current != 0) {
            if (first == current) {
                state->other = (struct127 *)second;
                state->otherType = arg1->unk_09;
                return;
            }
            if (second == current) {
                state->other = (struct127 *)first;
                state->otherType = arg1->unk_08;
            }
        }
    }
}

#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_122B60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

/* Joint-space points of effects attached to an actor: the start and end of the particle stream of func_150F5C98, the two points func_150F6178 passes for its linked effects, and the light and spark origin of game_123960.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A1B00 = { 0.0f, 0.0f, 14.0f };
const Vec3f D_800A1B0C = { 0.0f, 0.0f, 78.0f };
const Vec3f D_800A1B18 = { 0.0f, -55.0f, 0.0f };
const Vec3f D_800A1B24 = { 0.0f, -115.0f, 0.0f };
const f32 D_800A1B30[3] = { 0.0f, 465.0f, -102.0f };

void func_150F631C(TimedEffect *);
void *memcpy(void *, const void *, u32);

s32 func_150F56B0(ActorAttachment *attachment, struct127 *actor) {
    struct197 *animation;
    f32 weight;
    s32 frame;

    animation = actor->animation;
    if (animation == 0) {
        return 0;
    }
    frame = 6;
    if (actor->animationId.uh == 0xAE) {
        if ((36.0f <= animation->animationTime) && (animation->animationTime <= 51.0f)) {
            weight = animation->animationTime - 36.0f;
            weight *= 0.0625f;
            weight = 1.0f - weight;
            frame = (s32)(6 * weight);
        } else if ((51.0f < animation->animationTime) && (animation->animationTime <= 54.0f)) {
            frame = 0;
        } else if ((54.0f < animation->animationTime) && (animation->animationTime <= 60.0f)) {
            weight = animation->animationTime - 54.0f;
            weight *= 0.14285715f;
            frame = (s32)(6 * weight);
        } else if ((60.0f < animation->animationTime) && (animation->animationTime <= 65.0f)) {
            weight = animation->animationTime - 60.0f;
            weight *= 0.16666667f;
            frame = (s32)(2 * weight) + 7;
        } else if ((65.0f < animation->animationTime) && (animation->animationTime <= 67.0f)) {
            weight = animation->animationTime - 65.0f;
            weight *= 0.33333334f;
            weight = 1.0f - weight;
            frame = (s32)(2 * weight) + 7;
        } else if ((67.0f < animation->animationTime) && (animation->animationTime <= 70.0f)) {
            weight = animation->animationTime - 67.0f;
            weight *= 0.25f;
            weight = 1.0f - weight;
            frame = (s32)(2 * weight) + 4;
        } else if ((70.0f < animation->animationTime) && (animation->animationTime <= 74.0f)) {
            weight = animation->animationTime - 70.0f;
            weight *= 0.2f;
            frame = (s32)(2 * weight) + 4;
        } else if ((74.0f < animation->animationTime) && (animation->animationTime <= 119.0f)) {
            weight = animation->animationTime - 74.0f;
            weight *= 0.02173913f;
            frame = (s32)(2 * weight) + 7;
        } else if ((119.0f < animation->animationTime) && (animation->animationTime <= 150.0f)) {
            weight = animation->animationTime - 119.0f;
            weight *= 0.03125f;
            weight = 1.0f - weight;
            frame = (s32)(2 * weight) + 7;
        }
    }
    attachment->textures[0] = D_80090274[frame];
    return 0;
}
typedef struct Game122B60Command {
    u32 w0;
    u32 w1;
} Game122B60Command;

s32 func_150F5A54(ActorAttachment *arg0, struct127 *arg1) {
    struct197 *animation;
    Game122B60Command *commands;
    s32 remaining;
    s32 flag;
    // RULE-EXCEPTION: uninitialised read, the reference loads weight's slot 0x4($sp) without a store at 0x150F5A94 (switch default) and 0x150F5AD0 (case 0, flag path); initialising it (f32 weight = 0.0f) scores 1955
    f32 weight;
    s32 index;
    s32 value;

    animation = arg1->animation;
    if (animation == NULL) {
        return 0;
    }
    commands = (Game122B60Command *)*arg0->displayLists;
    remaining = 1;
    flag = 0;
    switch (arg0->unk_38) {
    case 0:
        if (arg1->animationId.uh == 5) {
            arg0->unk_38 = 1;
            weight = 1.0f;
        } else {
            flag = 1;
        }
        break;
    case 1:
        weight = 1.0f;
        break;
    case 2:
        weight = 0.0f;
        break;
    }
    if (arg1->animationId.uh == 5) {
        if (animation->animationTime < 69.0f) {
            weight = 1.0f;
        } else if (animation->animationTime > 84.0f) {
            weight = 0.0f;
            arg0->unk_38 = 2;
        } else {
            // RULE-EXCEPTION: in-place update, the quotient lands in weight's $f0 at 0x150F5B5C (div.s $fv0,$ft1,$ft2); one expression scores 70, a separate ratio local 30
            weight = (animation->animationTime - 69.0f) / 15.0f;
            weight = 1.0f - weight;
        }
    }
    index = 0;
    do {
        remaining--;
        while (*(s8 *)&commands[index].w0 != -14) {
            index++;
        }
        if (remaining != 0) {
            index++;
        }
    } while (remaining != 0);
    if (flag != 0) {
        value = 2;
    } else {
        value = (s32)((58.0f * weight) + 44.0f);
    }
    commands[index].w0 = (value & 0xFFF) | 0xF2002000;
    return 0;
}
void func_150F5C08(struct127 *arg0, s16 initialTimer, u8 arg2, s32 group) {
    struct {
        void *field_0;
        u8 field_4;
        u8 pad5[3];
        f32 field_8;
    } packet;
    u8 *temp_v0;

    packet.field_0 = arg0;
    packet.field_4 = arg0->unique_id;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create(initialTimer, -1, 0x51, -1, 1, 0x3E, 0xC, (s32) arg2, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, (void **)&packet, 0xC);
    }
}
typedef struct Game122B60SparkPacket {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 lifetime;
    s32 frame;
    s32 frameSpeed;
    u8 colors[10];
    s16 fadeTime;
    s16 fadeRate;
    s16 field_22;
    f32 scale;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    s8 bytes[6];
    u8 viewMask;
    u8 pad67;
    s16 minSize;
    u8 pad6A[2];
    f32 maxSize;
} Game122B60SparkPacket;

f32 func_150ADA68(void);
void func_15145EA4(s32 *, s32 *, s32, s32);

typedef struct Game122B60Payload {
    EffectOwner owner;
    f32 pending;            // sparks to make
} Game122B60Payload;

void func_150F5C98(TimedEffect *arg0) {
    Game122B60Payload *state;
    struct127 *actor;
    Game122B60SparkPacket packet;
    f32 tail;
    Vec3f start;
    Vec3f end;
    f32 dx;
    f32 dy;
    f32 dz;
    u8 *sources[2];
    Vec3f *targets[2];
    f32 scale;
    f32 t;
    s32 n;
    s32 flags2;
    s32 flags1;
    SpriteEffect *result;

    state = (Game122B60Payload *)(arg0 + 1);
    actor = state->owner.actor;
    if (actor->interaction_state == 0 || actor->unique_id != state->owner.actorKey) {
        arg0->timer = -1;
        return;
    }
    if (actor->jointMatrices != NULL) {
        state->pending += (0.26000002f + func_150ADA68() * 0.19500001f) * gFrameTimeStep;
        if (state->pending > 1.0f) {
            packet.colors[0] = 0xFF;
            packet.colors[1] = 0xFF;
            packet.colors[2] = 0xFF;
            packet.colors[4] = 0xB4;
            packet.colors[5] = 0xB4;
            packet.colors[6] = 0xB4;
            sources[0] = (u8 *)&D_800A1B00;
            sources[1] = (u8 *)&D_800A1B0C;
            targets[0] = &start;
            targets[1] = &end;
            func_15145EA4((s32 *)sources, (s32 *)targets, (s32)&actor->jointMatrices[0x5], 2);
            packet.colors[9] = 0x6C;
            packet.modes = 0x5103;
            packet.geometrySet = 0x200005;
            packet.geometryClear = 0x9F0600;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.colors[3] = 0xFF;
            packet.colors[8] = 0xFF;
            dx = end.x - start.x;
            dy = end.y - start.y;
            dz = end.z - start.z;
            packet.offset = gVectorZero;
            packet.flags = 0x84CE07;
            packet.bytes[0] = 8;
            packet.bytes[1] = 6;
            packet.bytes[2] = 0x10;
            packet.bytes[3] = -1;
            packet.bytes[4] = -1;
            packet.bytes[5] = 0;
            packet.visibility = 0;
            packet.viewMask = 0xFF;
            packet.minSize = 1000;
            packet.maxSize = 1000.0f;
            tail = 0.973034f;
            packet.scale = 1.022472f;
            do {
                n = (s16)(func_150ADA20() % 21U + 20);
                packet.field_22 = n;
                packet.fadeTime = n;
                packet.fadeRate = 255 / n;
                packet.lifetime = n;
                packet.colors[7] = func_150ADA20() % 26U + 8;
                packet.halfWidth = packet.halfHeight = func_150ADA68() * 70.0f + 148.0f;
                packet.gravity = func_150ADA68() * 0.21900001f + 0.086f;
                scale = func_150ADA68() * 0.041f + 0.078f;
                packet.velocity.x = dx * scale;
                packet.velocity.y = dy * scale;
                packet.velocity.z = dz * scale;
                t = func_150ADA68() * gFrameTimeStep;
                packet.flags &= ~0xC0;
                packet.position.x = packet.velocity.x * t + start.x;
                packet.position.y = packet.velocity.y * t + start.y;
                packet.position.z = packet.velocity.z * t + start.z;
                if (func_150ADA20() & 1) {
                    flags2 = 0x80;
                } else {
                    flags2 = 0;
                }
                if (func_150ADA20() & 1) {
                    flags1 = 0x40;
                } else {
                    flags1 = 0;
                }
                packet.flags |= (u32)(flags1 | flags2);
                result = func_15130280(&packet, 1, NULL, 4, arg0->unk_0C, arg0->link.group);
                if (result != NULL) {
                    memcpy(result + 1, &tail, 4);
                }
                state->pending -= 1.0f;
            } while (state->pending > 1.0f);
        }
    }
}
extern void func_15149514(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_150F6138(s32 arg0, s32 arg1, u8 arg2) {
    func_15149514(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void func_15145EA4(s32 *, s32 *, s32, s32);

void func_150F6178(TimedEffect *arg0) {
    struct127 *actor;
    Game3E890Controller *entry;
    Vec3f vector0;
    Vec3f vector1;
    u8 *source[2];
    Vec3f *target[2];
    LightEffect *light;
    PointLight *hiddenLight;
    Game127060BurstSpark *hidden;
    Game127060BurstSpark *spark;

    entry = (Game3E890Controller *)(arg0 + 1);
    actor = entry->owner;
    if (actor->interaction_state == 0 || actor->unique_id != entry->id) {
        arg0->timer = -1;
        return;
    }
    if (actor->jointMatrices != 0 && !(actor->hiddenParts & 2)) {
        source[0] = (u8 *)&D_800A1B18;
        source[1] = (u8 *)&D_800A1B24;
        target[0] = &vector0;
        target[1] = &vector1;
        func_15145EA4((s32 *)source, (s32 *)target, (s32)actor->jointMatrices, 2);
        if (entry->effect != 0) {
            BeamEffect *beam = entry->effect;
            ((Game127060BurstSpark *)(beam + 1))->field58 |= 1;
            beam->position = vector0;
            beam->unk_40 = vector1;
        }
        light = entry->light;
        if (light != 0) {
            PointLight *point = light->light;
            point->disabled = 0;
            point->position[0] = (s32)vector0.x;
            point->position[1] = (s32)vector0.y;
            point->position[2] = (s32)vector0.z;
        }
    } else {
        if (entry->effect != 0) {
            hidden = (Game127060BurstSpark *)(entry->effect + 1);
            hidden->field58 &= ~1;
        }
        light = entry->light;
        if (light != 0) {
            hiddenLight = light->light;
            hiddenLight->disabled = 1;
        }
    }
    if (entry->effect != 0) {
        spark = (Game127060BurstSpark *)(entry->effect + 1);
        spark->field48 = 4.0f;
        spark->field4C = 8.0f;
    }
}
/* The payload of the effect that func_150F631C releases: two linked effects that end with it. */
typedef struct Game122B60LinkedEffects {
    u8 unk_00[8];
    void *effects[2];
} Game122B60LinkedEffects;

void func_150F631C(TimedEffect *arg0) {
    Game122B60LinkedEffects *linked = (Game122B60LinkedEffects *)(arg0 + 1);

    if (linked->effects[0] != NULL) {
        effect_destroy(linked->effects[0]);
    }
    if (linked->effects[1] != NULL) {
        effect_destroy(linked->effects[1]);
    }
}
void func_150F6368(void *arg0) {
    func_150F631C(arg0);
    func_1514933C(arg0);
}
void func_150F6394(void *arg0) {
    func_150F631C(arg0);
    func_15149368(arg0);
}

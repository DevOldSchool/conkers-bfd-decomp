#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/blood.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_blood.md
 */

typedef struct {
    s32 value[3];
} HeadTriple;

typedef struct {
    s32 value[4];
} HeadFourParts;

typedef struct {
    s32 value[2];
} HeadTwoParts;

typedef struct FragmentTeamTextures {
    u16 values[4];
} FragmentTeamTextures;

/* Tables of the fragment and burst effects. The ROM has them in two runs, with the two strings of
 * blood_spray_power_from_tuning and then the 20 entries in gFragmentProfiles between them. The compiler writes
 * tables and string literals in source order, so the second run is defined after blood_spray_power_from_tuning.
 * Only the profiles are not defined here.
 *
 * First run, indexed by the actor fragment profile (0 to 19). gFragmentModelsByProfile
 * points to the fragment model lists. gFragmentModelCounts and gFragmentGroundCallbacks give the lengths
 * and ground callbacks. gFragmentScales holds the unit scales for actor_burst_into_parts and
 * player_burst_on_ground. ground_spray_and_fragments reads the lists and lengths as well.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gFragmentScales[15] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};
const s32 gConkerFragmentModels[10] = { 2, 3, 58, 59, 59, 61, 61, 62, 60, 60 };
const s32 gWeaselFragmentModels[8] = { 2, 3, 48, 146, 146, 145, 49, 49 };
const s32 gTedizFragmentModels[8] = { 2, 3, 68, 70, 70, 71, 69, 69 };
const s32 gSoldierFragmentModels[8] = { 2, 3, 73, 73, 75, 76, 74, 74 };
const s32 gUgaBugaFragmentModels[8] = { 2, 3, 129, 128, 127, 127, 126, 126 };
const s32 gBrownHatFragmentModels[8] = { 2, 3, 178, 160, 160, 161, 159, 159 };
const s32 gBonnetFragmentModels[8] = { 2, 3, 178, 157, 157, 158, 156, 156 };
const s32 gBlackOutfitFragmentModels[10] = { 2, 3, 58, 142, 142, 61, 61, 143, 144, 144 };
const s32 gPurpleDressZombieFragmentModels[8] = { 2, 3, 187, 172, 172, 174, 173, 173 };
const s32 gDarkSuitZombieFragmentModels[8] = { 2, 3, 188, 175, 175, 177, 176, 176 };
const s32 gRoboSpiderFragmentModels[12] = { 149, 149, 150, 151, 149, 149, 45, 46, 45, 46, 149, 149 };
const s32 gTntImpFragmentModels[8] = { 2, 3, 152, 153, 153, 155, 154, 154 };
const s32 gHelmetWeaselFragmentModels[8] = { 2, 3, 192, 192, 194, 195, 193, 193 };
const s32 gRockFragmentModels[7] = { 231, 231, 216, 216, 231, 215, 215 };
const s32 gDecoratedSoldierFragmentModels[10] = { 2, 3, 220, 220, 219, 219, 219, 218, 217, 217 };
const s32 gBroadShoulderTedizFragmentModels[8] = { 2, 3, 222, 222, 232, 68, 221, 221 };
const s32 gUnrobedGreggFragmentModels[9] = { 226, 226, 225, 225, 223, 227, 229, 224, 224 };
const s32 gHoodedGreggFragmentModels[8] = { 226, 226, 213, 213, 211, 214, 212, 212 };
const s32 gModelABFragmentModels[7] = { 14, 14, 14, 14, 14, 14, 14 };
const s32 gModel9AFragmentModels[9] = { 2, 3, 50, 23, 23, 51, 51, 26, 26 };
const s32 gFragmentModelCounts[20] = { 10, 8, 8, 8, 8, 8, 8, 10, 8, 8, 12, 8, 8, 7, 10, 8, 9, 8, 7, 9 };
const s32 gFragmentGroundCallbacks[20] = { 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 12, 11, 11, 13, 11, 11, 11, 11,
    10, 11 };

void blood_trail_owner_event(BloodTrailEffect *arg0, EffectEvent *arg1, u8 arg2);
void fragment_small_bits_burst(s32 arg0, u8 arg1, s32 arg2);

enum {
    MODEL_CONKER = 0,
    MODEL_CONKER_VARIANT_1 = 1,
    MODEL_CONKER_VARIANT_2 = 2,
    MODEL_CONKER_VARIANT_3 = 3,
    MODEL_CONKER_VARIANT_4 = 4,
    MODEL_ROCKMAN = 16,
    MODEL_WEASEL_GUARD_TALL_VARIANT = 17,
    MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT = 20,
    MODEL_UGA_BUGA_BLUE_HEADGEAR = 22,
    MODEL_TNT_IMP = 52,
    MODEL_ROCKMAN_BOW_TIE = 56,
    MODEL_WISE_GUY = 59,
    MODEL_ROBO_SPIDER = 71,
    MODEL_SHC_SOLDIER = 88,
    MODEL_TEDIZ = 90,
    MODEL_RODENT = 91,
    MODEL_TEDIZ_AMMUNITION_BELT = 95,
    MODEL_GREGG_THE_GRIM_REAPER_SCYTHE = 112,
    MODEL_TEDIZ_VARIANT_1 = 116,
    MODEL_TEDIZ_VARIANT_2 = 117,
    MODEL_TEDIZ_VARIANT_3 = 122,
    MODEL_SHC_SOLDIER_VARIANT = 128,
    MODEL_SHC_SOLDIER_DECORATED_UNIFORM = 135,
    MODEL_UGA_BUGA = 136,
    MODEL_SURF_PUNK_SUNGLASSES = 144,
    MODEL_ROCKWOMAN = 145,
    MODEL_CONKER_BLACK_OUTFIT = 150,
    MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM = 152,
    MODEL_VILLAGER_BROWN_HAT = 156,
    MODEL_VILLAGER_STRIPED_BONNET = 157,
    MODEL_ZOMBIE_DARK_SUIT = 159,
    MODEL_ZOMBIE_PURPLE_DRESS = 160,
    MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT = 176,
    MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT = 177,
    MODEL_GREGG_THE_GRIM_REAPER_HOODED = 178,
    MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE = 180
};

/*
 * Descriptive role: actor_get_fragment_effect_profile_index.
 * Actor model byte +0x04 selects a shared 20-entry descriptor/fragment
 * profile, or 99 when unsupported. The profile indexes gFragmentProfiles,
 * gFragmentModelsByProfile and gFragmentModelCounts; it is not a bank or model ID.
 */
s32 actor_get_fragment_effect_profile_index(Actor *actor) {
    switch (actor->id) {
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM:
    case MODEL_SHC_SOLDIER_DECORATED_UNIFORM_VARIANT:
        return 0xE;
    case MODEL_TEDIZ_BROAD_SHOULDERED_VARIANT:
        return 0xF;
    case MODEL_GREGG_THE_GRIM_REAPER_WITHOUT_ROBE:
        return 0x10;
    case MODEL_GREGG_THE_GRIM_REAPER_SCYTHE:
    case MODEL_GREGG_THE_GRIM_REAPER_HOODED:
        return 0x11;
    case 0xAB:
        return 0x12;
    case MODEL_ROCKMAN:
    case MODEL_ROCKMAN_BOW_TIE:
    case MODEL_ROCKWOMAN:
        return 0xD;
    case MODEL_WEASEL_BLACK_HELMET_AND_UNIFORM:
        return 0xC;
    case MODEL_TNT_IMP:
        return 0xB;
    case MODEL_ROBO_SPIDER:
        return 0xA;
    case MODEL_WEASEL_GUARD_TALL_VARIANT:
    case MODEL_WEASEL_GUARD_SHORT_SHIELD_VARIANT:
    case MODEL_WISE_GUY:
        return 1;
    case MODEL_TEDIZ:
    case MODEL_TEDIZ_AMMUNITION_BELT:
    case MODEL_TEDIZ_VARIANT_1:
    case MODEL_TEDIZ_VARIANT_2:
    case MODEL_TEDIZ_VARIANT_3:
        return 2;
    case MODEL_SHC_SOLDIER:
    case MODEL_RODENT:
    case MODEL_SHC_SOLDIER_VARIANT:
        return 3;
    case MODEL_UGA_BUGA_BLUE_HEADGEAR:
    case MODEL_UGA_BUGA:
    case MODEL_SURF_PUNK_SUNGLASSES:
        return 4;
    case MODEL_VILLAGER_BROWN_HAT:
        return 5;
    case MODEL_VILLAGER_STRIPED_BONNET:
        return 6;
    case MODEL_CONKER_BLACK_OUTFIT:
        return 7;
    case MODEL_ZOMBIE_PURPLE_DRESS:
        return 8;
    case MODEL_ZOMBIE_DARK_SUIT:
        return 9;
    case 0x9A:
        return 0x13;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
        return 0;
    default:
        return 0x63;
    }
}
s32 quad_effect_update_fade_out(QuadEffect *effect) {
    short timer;

    timer = effect->timer;
    if (timer < 0x20) {
        effect->alpha = (char)(timer * 8);
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void matrix_transform_offset(const f32 *, f32 *, s32);

void *blood_drip_create(void *arg0, s32 arg1, u8 arg2, s32 group) {
    void *temp_v0;
    BloodDripEffect *sp24;
    f32 (*jointMatrices)[4][4];
    u8 flags;
    Actor *actor;
    f32 one;
    f32 denominator;
    f32 zero;

    temp_v0 = effect_create(0x28, group, arg1 + 0x58, 1, (s32)arg2, 1);
    if (temp_v0 == (void *)0) {
        return (void *)0;
    }
    sp24 = temp_v0;
    memcpy(sp24->unk_10, arg0, 0x30);
    flags = sp24->flags;
    if (flags & 2) {
        actor = sp24->actor;
        if ((actor->interaction_state == 0) ||
            (actor->unique_id != sp24->actorKey)) {
            effect_destroy(sp24);
            return (void *)0;
        }
        jointMatrices = actor->jointMatrices;
        if ((jointMatrices != 0) && ((actor->hiddenViews & 0xF) != 0xF)) {
            matrix_transform_offset(&sp24->offset.x,
                          &sp24->previous.x,
                          (s32)jointMatrices[sp24->joint]);
        } else {
            sp24->flags = flags | 8;
        }
    } else {
        sp24->flags = flags | 0x18;
    }
    sp24->inverseDiameter = 1.0f / (sp24->radius + sp24->radius);
    sp24->accumulator = 0.0f;
    return sp24;
}
f32 random_fraction(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void blood_drip_update(BloodDripEffect *drip) {
    f32 *source;
    u8 dead;
    u8 flags;
    f32 position[3];
    s32 target;
    f32 (*bones)[4][4];
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;
    f32 randomX;
    f32 randomY;
    s32 index;
    f32 scale;
    f32 distance;

    dead = 0;
    if (drip->flags & 4) {
        drip->timer -= gFrameTicks;
        if (drip->timer < 0) {
            dead = 1;
        }
    }
    flags = drip->flags;
    source = (flags & 8) ? position : &drip->previous.x;
    if (flags & 1) {
        position[0] = drip->actor->x_position;
        position[1] = drip->actor->y_position;
        position[2] = drip->actor->z_position;
    } else {
        if (flags & 2) {
            if ((drip->actor->interaction_state == 0) || (drip->actor->interaction_state == 8) || (drip->actor->unique_id != drip->actorKey)) {
                effect_destroy(drip);
                return;
            }
            bones = drip->actor->jointMatrices;
            if ((bones == NULL) || ((drip->actor->hiddenViews & 0xF) == 0xF)) {
                drip->flags = flags | 8;
                return;
            }
            target = (s32)bones[drip->joint];
        } else if (!(flags & 0x10)) {
            index = gFrameBufferIndex ? 0 : 1;
            target = drip->unk_10[index];
        } else {
            return;
        }
        matrix_transform_offset(&drip->offset.x, position, target);
    }
    deltaX = source[0] - position[0];
    deltaY = source[1] - position[1];
    deltaZ = source[2] - position[2];
    distance = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
    scale = drip->inverseDiameter * distance + 1.0f;
    drip->accumulator += scale * gFrameTimeStep * drip->rate;
    if (drip->accumulator > 7.0f) {
        drip->accumulator = 7.0f;
    }
    if ((drip->flags & 0x20) && (gCutsceneState[0] == 1)) {
        while (drip->accumulator > 1.0f) {
            drip->accumulator -= 1.0f;
        }
    } else {
        while (drip->accumulator > 1.0f) {
            f32 diameter;
            f32 fraction;

            diameter = drip->radius + drip->radius;
            fraction = random_fraction();
            if (gBloodDripEmitCallbacks[drip->emitter] != NULL) {
                randomX = random_fraction();
                randomY = random_fraction();
                gBloodDripEmitCallbacks[drip->emitter](
                    (position[0] + deltaX * fraction + drip->radius) - randomX * diameter,
                    (position[1] + deltaY * fraction + drip->radius) - randomY * diameter,
                    (position[2] + deltaZ * fraction + drip->radius) - random_fraction() * diameter,
                    deltaX, deltaY, deltaZ, drip);
            }
            drip->accumulator -= 1.0f;
        }
    }
    drip->previous = *(Vec3f *)position;
    drip->flags &= ~8;
    if (!dead) {
        if ((drip->updateCallback != -1) && (gBloodDripUpdateCallbacks[drip->updateCallback](drip) == 0)) {
            dead = 1;
        }
    }
    if (dead) {
        effect_destroy(drip);
    }
}
s32 blood_drip_draw(s32 displayList, BloodDripEffect *effect, s32 view) {
    effect->flags = (u8)(effect->flags & 0xFFEF);
    return displayList;
}
void blood_drip_free_later(void *effect) {
    effect_free_later(effect);
}
void blood_drip_free(void *effect) {
    effect_free(effect);
}

void blood_drip_call_free_later(BloodDripEffect *effect) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSet;
    if (callbackIndex < 0) {
        callbackIndex = 0;
    }
    if (callbackIndex >= 0xA) {
        callbackIndex = 0;
    }
    gBloodDripFreeLaterCallbacks[callbackIndex]();
}

void blood_drip_call_free(BloodDripEffect *effect) {
    s32 callbackIndex;

    callbackIndex = effect->callbackSet;
    if (callbackIndex < 0) {
        callbackIndex = 0;
    }
    if (callbackIndex >= 0xA) {
        callbackIndex = 0;
    }
    gBloodDripFreeCallbacks[callbackIndex]();
}
typedef struct DripEventTarget {
    u8 unk_0[0x18];
    u8 actorKey;
    u8 unk_19[3];
    s32 actor;
    u8 unk_20[0x1D];
    u8 callbackSet;
} DripEventTarget;

typedef struct DripActorEvent {
    s32 actor;
    union {
        s32 word;
        u8 bytes[4];
    } keyOrActor;
    u8 firstKey;
    u8 secondKey;
} DripActorEvent;

void blood_drip_event(DripEventTarget *drip, DripActorEvent *event, u8 code) {
    s32 codeOrActor;

    codeOrActor = code;
    if ((code == 0) || (code == 3)) {
        if ((event->actor == drip->actor) ||
            (drip->actorKey == event->keyOrActor.bytes[0])) {
            effect_destroy(drip);
        }
    } else if (codeOrActor == 0x11) {
        if ((drip->callbackSet == 5) &&
            ((event->actor == drip->actor) ||
             (drip->actorKey == event->keyOrActor.bytes[0]))) {
            effect_destroy(drip);
        }
    } else if (codeOrActor == 0x16) {
        if ((s32)event == drip->actor) {
            effect_destroy(drip);
        }
    } else if (codeOrActor == 0x2D) {
        codeOrActor = event->actor;
        if (codeOrActor == drip->actor) {
            drip->actor = event->keyOrActor.word;
            drip->actorKey = event->secondKey;
            return;
        }
        if (drip->actor != event->keyOrActor.word) {
            return;
        }
        drip->actor = codeOrActor;
        drip->actorKey = event->firstKey;
    }
}
void blood_drip_emit_none(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}

typedef struct BloodTrailParams {
    f32 *x;
    f32 *y;
    f32 *z;
    f32 radius;
    f32 rate;
    s16 lifetime;
    u8 flags;
    u8 emitter;
    u8 callbackSet;
    s8 callback;
    u8 unk_1A[2];
} BloodTrailParams;

/* Seed the trail at its current position before the first update. */
void *blood_trail_create(void *arg0, s32 arg1, u8 arg2, s32 group) {
    BloodTrailEffect *trail;
    BloodTrailParams *params = arg0;
    f32 radius;
    f32 inverseDiameter;

    trail = effect_create(0x2A, group, arg1 + sizeof(BloodTrailEffect), 1, arg2, 1);
    if (trail == 0) {
        return 0;
    }
    params->flags |= 2;
    memcpy(&trail->x, params, sizeof(*params));
    radius = trail->radius;
    inverseDiameter = 1.0f / (radius + radius);
    trail->previous.x = *trail->x;
    trail->previous.y = *trail->y;
    trail->previous.z = *trail->z;
    trail->inverseDiameter = inverseDiameter;
    trail->accumulator = 0.0f;
    return trail;
}

f32 random_fraction(void);
f32 sqrtf(f32);
void blood_trail_update(BloodTrailEffect *trail) {
    u8 flags;
    f32 position[3];
    f32 deltaZ;
    f32 deltaY;
    f32 deltaX;
    f32 randomX;
    f32 randomY;

    position[0] = *trail->x;
    position[1] = *trail->y;
    position[2] = *trail->z;
    if (trail->flags & 4) {
        if ((trail->callback != -1) && (gBloodTrailUpdateCallbacks[trail->callback](trail) == 0)) {
            effect_destroy(trail);
            return;
        }
    }
    flags = trail->flags;
    if (flags & 2) {
        trail->flags = flags & ~2;
    } else {
        f32 scale;
        f32 distance;

        deltaX = trail->previous.x - position[0];
        deltaY = trail->previous.y - position[1];
        deltaZ = trail->previous.z - position[2];
        distance = sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
        scale = trail->inverseDiameter * distance + 1.0f;
        trail->accumulator += scale * gFrameTimeStep * trail->rate;
        if (trail->accumulator > 7.0f) {
            trail->accumulator = 7.0f;
        }
        while (trail->accumulator > 1.0f) {
            f32 diameter;
            f32 fraction;

            diameter = trail->radius + trail->radius;
            fraction = random_fraction();
            if (gBloodTrailEmitCallbacks[trail->emitter] != NULL) {
                randomX = random_fraction();
                randomY = random_fraction();
                gBloodTrailEmitCallbacks[trail->emitter](
                    (position[0] + deltaX * fraction + trail->radius) - randomX * diameter,
                    (position[1] + deltaY * fraction + trail->radius) - randomY * diameter,
                    (position[2] + deltaZ * fraction + trail->radius) - random_fraction() * diameter,
                    deltaX, deltaY, deltaZ, trail);
            }
            trail->accumulator -= 1.0f;
        }
    }
    trail->previous = *(Vec3f *)position;
    if (trail->flags & 1) {
        trail->lifetime -= gFrameTicks;
        if (trail->lifetime < 0) {
            effect_destroy(trail);
        }
    }
}
void blood_trail_event(BloodTrailEffect *effect, EffectEvent *payload, u8 eventId) {
    if (effect->callbackSet == 1) {
        blood_trail_owner_event(effect, payload, eventId);
    }
}
void blood_trail_emit_none(f32 arg0, f32 arg1, s32 arg2, s32 arg3) {

}

/* Payload of update row 1 of the screen sprites (gScreenEffectUpdateCallbacks). No call that asks for the row was found. */
typedef struct BloodScreenDrip {
    f32 velocityY;
    f32 heightSpeed;
} BloodScreenDrip;

s32 blood_screen_drip_update(ScreenEffect *sprite) {
    s32 temp_v1;

    temp_v1 = sprite->env[3];
    ((BloodScreenDrip *)(sprite + 1))->velocityY =
        (f32) (((BloodScreenDrip *)(sprite + 1))->velocityY + (0.125f * gFrameTimeStep));
    ((BloodScreenDrip *)(sprite + 1))->heightSpeed =
        (f32) (((BloodScreenDrip *)(sprite + 1))->heightSpeed + (0.08f * gFrameTimeStep));
    sprite->y += ((BloodScreenDrip *)(sprite + 1))->velocityY * gFrameTimeStep;
    sprite->halfHeight += ((BloodScreenDrip *)(sprite + 1))->heightSpeed * gFrameTimeStep;
    if (sprite->y > 130.0f) {
        return 0;
    }
    temp_v1 -= gFrameTicks * 2;
    if (temp_v1 < 0) {
        return 0;
    }
    sprite->env[3] = (u8) temp_v1;
    return 1;
}

typedef struct BloodSprayParams {
    u8 unk_0[0x28];
    s16 offTime;
    u8 unk_2A[0x12];
} BloodSprayParams;

/* Start at the end of the off interval so the next tick can begin a spray cycle. */
void *blood_spray_create(void *arg0, s32 arg1) {
    BloodSprayEffect *spray;
    BloodSprayParams *params = arg0;

    spray = effect_create(0x29, 0, arg1 + sizeof(BloodSprayEffect), 1, 0xFF, 1);
    if (spray == 0) {
        return 0;
    }
    memcpy(&spray->actorKey, params, sizeof(*params));
    spray->cycleTimer = -params->offTime;
    spray->flags = 1;
    spray->unk_14 = 0;
    spray->accumulator = 0.0f;
    spray->power = 0.0f;
    spray->sampleAge = 0.0f;
    return spray;
}

typedef struct BloodSpray {
    u8 unk_0[0x10];
    s32 flags;
    u8 unk_14[4];
    u8 actorKey;
    u8 unk_19[3];
    Actor *owner;
    u8 joint;
    u8 unk_21[3];
    Vec3f startOffset;
    Vec3f endOffset;
    u8 cycleFlags;
    u8 unk_3D;
    s16 onTime;
    s16 offTime;
    s16 timer;
    u8 unk_44[2];
    s8 cycleCallback;
    s8 shapeCallback;
    s8 scaleCallback;
    u8 unk_49[3];
    f32 rate;
    u8 unk_50;
    s8 updateCallback;
    u8 unk_52[2];
    s16 cycleTimer;
    u8 unk_56[2];
    Vec3f startPoint;
    Vec3f endPoint;
    f32 accumulator;
    f32 power;
    f32 sampleAge;
} BloodSpray;

typedef s32 (*BloodSprayCallback)(BloodSpray *);
typedef void (*BloodSprayShape)(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, BloodSpray *);
typedef f32 (*BloodSprayScale)(BloodSpray *);

extern BloodSprayCallback gBloodSprayUpdateCallbacks[];
extern BloodSprayShape gBloodSprayEmitCallbacks[];
extern BloodSprayScale gBloodSprayPowerCallbacks[];
extern BloodSprayCallback gBloodSprayActiveCallbacks[];
void blood_spray_transform_points(s32 matrix, s32 startOffset, s32 endOffset, s32 start, s32 end);

void blood_spray_update(void *effect) {
    BloodSpray *spray = effect;
    u8 remove;
    u8 *bone;

    remove = 0;
    if ((spray->owner->interaction_state == 0) || (spray->owner->unique_id != spray->actorKey)) {
        remove = 1;
    }
    if (spray->flags & 1) {
        if (remove == 0) {
            if ((spray->owner->jointMatrices != NULL) && ((spray->owner->hiddenViews & 0xF) != 0xF)) {
                bone = (u8 *)&spray->owner->jointMatrices[spray->joint];
                spray->cycleTimer -= gFrameTicks;
                if (spray->cycleTimer < -spray->offTime) {
                    spray->cycleTimer = spray->onTime;
                    blood_spray_transform_points((s32)bone, (s32)&spray->startOffset, (s32)&spray->endOffset,
                        (s32)&spray->startPoint, (s32)&spray->endPoint);
                    if ((spray->cycleCallback != -1) &&
                         (gBloodSprayUpdateCallbacks[spray->cycleCallback](spray) == 0)) {
                        remove = 1;
                        spray->cycleTimer = -1;
                    }
                }
                if (spray->cycleTimer > 0) {
                    if (spray->scaleCallback != -1) {
                        spray->power = gBloodSprayPowerCallbacks[spray->scaleCallback](spray);
                    }
                    spray->accumulator += spray->rate * gFrameTimeStep;
                    if (spray->accumulator > 1.0f) {
                        Vec3f target1;
                        Vec3f target2;
                        Vec3f startVelocity;
                        Vec3f endVelocity;
                        f32 inv;
                        f32 age;
                        f32 ageStep;
                        Vec3f pos1;
                        Vec3f pos2;
                        f32 dz;
                        f32 dy;
                        f32 dx;
                        f32 ez;
                        f32 ey;
                        f32 ex;
                        f32 stepX;
                        f32 stepY;
                        f32 stepZ;
                        f32 stepEX;
                        f32 stepEY;
                        f32 stepEZ;

                        inv = 1.0f / spray->accumulator;
                        age = spray->sampleAge + gFrameTimeStep;
                        ageStep = age * inv;
                        pos1 = spray->startPoint;
                        pos2 = spray->endPoint;
                        blood_spray_transform_points((s32)bone, (s32)&spray->startOffset, (s32)&spray->endOffset,
                            (s32)&target1, (s32)&target2);
                        dx = target1.x - spray->startPoint.x;
                        dy = target1.y - spray->startPoint.y;
                        dz = target1.z - spray->startPoint.z;
                        ex = target2.x - spray->endPoint.x;
                        ey = target2.y - spray->endPoint.y;
                        ez = target2.z - spray->endPoint.z;
                        stepX = dx * inv;
                        stepY = dy * inv;
                        stepZ = dz * inv;
                        stepEX = ex * inv;
                        stepEY = ey * inv;
                        stepEZ = ez * inv;
                        startVelocity.x = dx * gFrameTimeStepInverse;
                        startVelocity.y = dy * gFrameTimeStepInverse;
                        startVelocity.z = dz * gFrameTimeStepInverse;
                        endVelocity.x = ex * gFrameTimeStepInverse;
                        endVelocity.y = ey * gFrameTimeStepInverse;
                        endVelocity.z = ez * gFrameTimeStepInverse;
                        do {
                            if (spray->shapeCallback != -1) {
                                gBloodSprayEmitCallbacks[spray->shapeCallback](&pos1, &pos2, &startVelocity,
                                    &endVelocity, age, spray);
                            }
                            pos1.x += stepX;
                            pos1.y += stepY;
                            pos1.z += stepZ;
                            pos2.x += stepEX;
                            pos2.y += stepEY;
                            pos2.z += stepEZ;
                            age -= ageStep;
                            spray->accumulator -= 1.0f;
                        } while (spray->accumulator > 1.0f);
                        spray->startPoint = pos1;
                        spray->endPoint = pos2;
                        spray->sampleAge = age;
                    }
                }
            }
        }
        if ((spray->updateCallback != -1) && (gBloodSprayActiveCallbacks[spray->updateCallback](spray) == 0)) {
            remove = 1;
        }
        if (spray->cycleFlags & 2) {
            spray->timer -= gFrameTicks;
            if (spray->timer < 0) {
                remove = 1;
            }
        }
    }
    if (remove != 0) {
        effect_destroy(spray);
    }
}
void blood_spray_free_later(void *effect) {
    effect_free_later(effect);
}
void blood_spray_free(void *effect) {
    effect_free(effect);
}
/* extern */

void sound_stop(u16 arg0);
void blood_spray_call_free_later(BloodSprayEffect *spray) {
    void (**callbacks)(BloodSprayEffect *) = gBloodSprayFreeLaterCallbacks;
    s32 callbackSet = spray->callbackSet;
    u16 sound;

    if (callbackSet < 0) {
        callbackSet = 0;
    } else if (callbackSet >= 6) {
        callbackSet = 0;
    }
    sound = spray->sound;
    if (sound != 0) {
        sound_stop(sound);
        spray->sound = 0;
    }
    callbacks[callbackSet](spray);
}

void blood_spray_call_free(BloodSprayEffect *spray) {
    void (**callbacks)(BloodSprayEffect *) = gBloodSprayFreeCallbacks;
    s32 callbackSet = spray->callbackSet;
    u16 sound;

    if (callbackSet < 0) {
        callbackSet = 0;
    } else if (callbackSet >= 6) {
        callbackSet = 0;
    }
    sound = spray->sound;
    if (sound != 0) {
        sound_stop(sound);
        spray->sound = 0;
    }
    callbacks[callbackSet](spray);
}
void matrix_transform_offsets(s32 *, s32 *, s32, s32);

void blood_spray_transform_points(s32 matrix, s32 startOffset, s32 endOffset, s32 start, s32 end) {
    s32 inputs[2];
    s32 outputs[2];

    inputs[0] = startOffset;
    inputs[1] = endOffset;
    outputs[0] = start;
    outputs[1] = end;
    matrix_transform_offsets(inputs, outputs, matrix, 2);
}
void blood_spray_event_set_2(BloodSprayEffect *, EffectEvent *, u8);
void blood_spray_event_set_1(struct102 *, s32 *, u8);

void blood_spray_event(void *effect, s32 *payload, u8 eventId) {
    BloodSprayEffect *spray = effect;
    EffectEvent *removed;

    if (eventId == 0x2D) {
        EffectEvent *event = (EffectEvent *)payload;

        if (spray->actor == event->subject.actor) {
            spray->actor = event->unk_04.actor;
            spray->actorKey = event->unk_09;
        } else if (spray->actor == event->unk_04.actor) {
            spray->actor = event->subject.actor;
            spray->actorKey = event->unk_08;
        }
    }
    switch (spray->callbackSet) {
    case 1:
        blood_spray_event_set_1(effect, payload, eventId);
        break;
    case 2:
        blood_spray_event_set_2(spray, (EffectEvent *)payload, eventId);
        break;
    default:
        if (eventId == 0) {
            removed = (EffectEvent *)payload;
        } else {
            break;
        }
        if (((s32)spray->actor == removed->subject.address) || (spray->actorKey == removed->unk_04.key)) {
            effect_destroy(spray);
        }
        break;
    }
}

void blood_spray_event_set_2(BloodSprayEffect *arg0, EffectEvent *arg1, u8 arg2) {
    if (((arg2 == 0) || (arg2 == 0x12)) &&
        ((arg0->actor == arg1->subject.actor) ||
         (arg0->actorKey == arg1->unk_04.key))) {
        effect_destroy(arg0);
    }
}
/* Call context: effect_destroy: unique active declaration in the allowed source */

void blood_spray_event_set_1(struct102 *arg0, s32 *arg1, u8 arg2) {
    switch (arg2) {
    case 0:
        if ((arg1[0] == *(s32 *)((s32)arg0 + 0x1C)) ||
            (*(u8 *)((s32)arg1 + 4) == *(u8 *)((s32)arg0 + 0x18))) {
            effect_destroy(arg0);
        }
        break;
    case 3:
        if ((arg1[0] == *(s32 *)((s32)arg0 + 0x1C)) ||
            (*(u8 *)((s32)arg1 + 4) == *(u8 *)((s32)arg0 + 0x18))) {
            s32 *p = (s32 *)((s32)arg0 + 0x10);
            s32 t;
            *p &= ~1;
            t = *p;
            *p = t;
        }
        break;
    }
}
s32 blood_spray_update_full_power(f32 *effect) {
    effect[0x1D] = 1.0f;
    return 1;
}

f32 blood_spray_power_from_tuning(s32 arg0) {
    return (f32)tuning_value_get(0, "power", 0, 0x7D0, 0x3E8,
                             "../Effects/Blood/blood.c", 0xB7A) * 0.001f;
}

/* actor_get_fragment_effect_profile_index maps the actor's model to one of these 20 profiles.
 * The US GAME symbol map assigns names to the eight elements compared by address. See include/globals.h.
 * The ROM loads each address independently. With &gFragmentProfiles[n] the compiler reuses a register
 * for the table address in actor_burst_into_parts. See docs/evidence/data-layout/game_blood_fragment_profiles.md. */
const FragmentProfile gFragmentProfiles[20] = {
    { { 0.0f, 30.0f, 8.0f }, 58, 0 },  /* 0 */
    { { 0.0f, 20.0f, 30.0f }, 48, 0 },  /* 1 */
    { { 0.0f, 30.0f, 8.0f }, 68, 1 },  /* [2], also named gTedizFragments */
    { { 0.0f, 30.0f, 8.0f }, 75, 0 },  /* 3 */
    { { 0.0f, 30.0f, 8.0f }, 129, 0 },  /* [4], also named gUgaAndPunkFragments */
    { { 0.0f, 30.0f, 8.0f }, 178, 0 },  /* [5], also named gHatVillagerFragments */
    { { 0.0f, 30.0f, 8.0f }, 178, 0 },  /* [6], also named gBonnetVillagerFragments */
    { { 0.0f, 30.0f, 8.0f }, 58, 0 },  /* 7 */
    { { 0.0f, 30.0f, 8.0f }, 187, 0 },  /* [8], also named gDressZombieFragments */
    { { 0.0f, 30.0f, 8.0f }, 188, 0 },  /* [9], also named gSuitZombieFragments */
    { { 0.0f, 30.0f, 8.0f }, 188, 1 },  /* 10 */
    { { 0.0f, 30.0f, 8.0f }, 152, 0 },  /* 11 */
    { { 0.0f, 20.0f, 30.0f }, 48, 0 },  /* 12 */
    { { 0.0f, 20.0f, 30.0f }, 48, 0 },  /* 13 */
    { { 0.0f, 20.0f, 30.0f }, 218, 0 },  /* 14 */
    { { 0.0f, 20.0f, 30.0f }, 68, 1 },  /* [15], also named gBroadTedizFragments */
    { { 0.0f, 20.0f, 30.0f }, 227, 2 },  /* 16 */
    { { 0.0f, 20.0f, 30.0f }, 211, 2 },  /* 17 */
    { { 0.0f, 20.0f, 30.0f }, 211, 1 },  /* [18], also named gModel171Fragments */
    { { 0.0f, 30.0f, 8.0f }, 58, 0 },  /* 19 */
};

/* Second run of tables. In the ROM it stands after the strings of blood_spray_power_from_tuning and the fragment
 * profiles; where after that function it stood in the source is not known.
 *
 * In the order of the functions that read it: model ids and part masks of actor_throw_head,
 * then for each of head_burst_create_profile_3_5_6, head_burst_create_profile_2_15, head_burst_create_profile_1_12_13, head_burst_create_profile_0_7, head_burst_create_profile_8_9 and
 * head_burst_create_profile_16 the masks of the parts that stay on, the model ids of both sets of parts and the
 * joint-space points the parts start from; between them the team texture lookup of actor_emit_fragments and the
 * ids and scales that fragment_large_bits_burst and fragment_small_bits_burst pass on.
 */
const HeadTriple gUgaBugaHeadAttachmentKinds = { { 118, 119, 120 } };
const HeadTriple gUgaBugaHeadExtraModels = { { 132, 131, 130 } };
const HeadFourParts gBrownHatHeadHiddenMasks = { { 2, 8, 16, 32 } };
const HeadFourParts gBrownHatHeadExtraModels = { { 135, 136, 137, 138 } };
const HeadTwoParts gBonnetHeadHiddenMasks = { { 2, 8 } };
const HeadTwoParts gBonnetHeadExtraModels = { { 141, 139 } };
const u8 gSoldierHeadPartMasks[6] = { 8, 12, 10, 14, 13, 0 };
const s32 gSoldierHeadAttachedModels[4] = { 89, 90, 91, 92 };
const s32 gSoldierHeadFlyingModels[4] = { 78, 79, 80, 81 };
const Vec3f gSoldierHeadPartOffsets[4] = {
    { -7.2473803f, 40.4506f, 6.7134f },
    { 10.305f, 37.725998f, 5.6588f },
    { -18.678f, 15.5406f, 0.3136f },
    { 4.6474f, 13.705f, 17.1138f },
};
const Vec3f gSoldierHeadExtraOffset = { -0.2532f, 47.663998f, -2.545f };
const u8 gTedizHeadPartMasks[4] = { 8, 12, 10, 0 };
const s32 gTedizHeadAttachedModels[4] = { 97, 98, 99, 100 };
const s32 gTedizHeadFlyingModels[4] = { 93, 94, 95, 96 };
const Vec3f gTedizHeadPartOffsets[4] = {
    { -15.082999f, 50.3348f, 3.2628f },
    { 14.2554f, 52.1254f, 4.4064f },
    { -14.681799f, 17.8482f, -1.3326f },
    { 9.2282f, 23.578999f, 8.4736f },
};
const u8 gWeaselRockHeadPartMasks[3] = { 0, 4, 0 };
const s32 gWeaselRockHeadAttachedModels[3] = { 105, 106, 107 };
const s32 gWeaselRockHeadFlyingModels[3] = { 102, 103, 104 };
const Vec3f gWeaselRockHeadPartOffsets[3] = {
    { 0.06725f, 14.119f, 66.579254f },
    { 4.36975f, 22.8435f, 17.31975f },
    { -2.76875f, 8.011f, 10.78625f },
};
const FragmentTeamTextures gWeaselFragmentTeamTextures = { { 131, 129, 130, 132 } };
const s32 gLargeBitModels[1] = { 57 };
const f32 gLargeBitScales[1] = { 1.0f };
const s32 gSmallBitModels[2] = { 57, 101 };
const f32 gSmallBitScales[2] = { 1.0f, 4.0f };
const u8 gConkerHeadPartMasks[6] = { 4, 12, 6, 7, 13, 0 };
const s32 gConkerHeadAttachedModels[4] = { 122, 123, 124, 125 };
const s32 gConkerHeadFlyingModels[4] = { 118, 119, 120, 121 };
const Vec3f gConkerHeadPartOffsets[4] = {
    { 14.159599f, 51.866f, 11.1582f },
    { -16.682f, 45.5596f, 13.6838f },
    { -8.215199f, 13.5648f, 26.177399f },
    { 16.7724f, 15.549001f, 19.3364f },
};
const u8 gZombieHeadPartMasks[3] = { 0, 1, 2 };
const s32 gZombieHeadAttachedModels[2][2] = { { 179, 180 }, { 183, 184 } };
const s32 gZombieHeadFlyingModels[2][2] = { { 181, 182 }, { 185, 186 } };
const Vec3f gZombieHeadPartOffsets[2][2] = {
    { { 12.4256f, 18.9344f, 17.148f }, { -17.1182f, 32.8964f, 4.2846003f } },
    { { 11.5694f, 18.168f, 18.0524f }, { -13.6272f, 34.7778f, 7.015f } },
};
const u8 gGreggHeadPartMasks[3] = { 0, 1, 2 };
const s32 gGreggHeadAttachedModels[2] = { 227, 229 };
const s32 gGreggHeadFlyingModels[2] = { 228, 230 };
const f32 gGreggHeadPartOffsets[2][3] = { { -15.369999f, 15.095f, 13.3182f }, { -0.0834f, -19.5498f, 23.541f } };

typedef struct {
    f32 x, y;
} BloodSplatPosition;

typedef struct {
    BloodSplatPosition position;
    f32 halfWidth, halfHeight;
    u8 texture;
    u8 unk_11;
    s16 timer;
    u16 flags;
    s16 fadeTime, fadeRate;
    u8 eventCallback, envRed, envGreen, envBlue, envAlpha, primRed;
    u8 primGreen, primBlue, primAlpha, intensity;
    s32 renderFlags, geometrySet, geometryClear;
    s32 renderMode, combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode;
    u8 unk_42[0x16];
} BloodScreenParams;

typedef struct {
    s16 growthTimer;
    f32 growth, velocityX, velocityY, accelerationY, growthScale;
} BloodSplatInitialMotion;

typedef struct {
    u8 value[2];
} BloodScreenTexturePair;

extern BloodScreenTexturePair gBloodScreenSplatTextures;
extern BloodScreenTexturePair gBloodScreenFleckTextures;

void *blood_screen_splat_create(BloodSplatPosition *position, f32 halfSize, f32 accelerationY, f32 growthScale,
                                u8 alpha, u8 intensity, s16 growthTime, s16 lifetime, s16 fadeTime, s16 fadeRate,
                                u8 eventKey, s32 group) {
    ScreenEffect *result;
    BloodScreenParams splat;
    BloodSplatInitialMotion motion;
    BloodScreenTexturePair textures;
    s32 overlapEvent;
    f32 scale;
    f32 count;
    BloodScreenParams fleck;
    BloodScreenTexturePair fleckTextures;
    s32 flip;

    textures = gBloodScreenSplatTextures;
    overlapEvent = gBloodScreenOverlapEvent;
    motion.growthTimer = growthTime;
    motion.growth = (random_fraction() * 100.0f + 100.0f) * halfSize * 0.001f;
    motion.velocityX = random_fraction() * 6.0f * position->x * 0.001f;
    motion.velocityY = random_fraction() * 6.0f * position->y * 0.001f;
    motion.accelerationY = accelerationY;
    motion.growthScale = growthScale;
    splat.position = *position;
    splat.halfWidth = halfSize;
    splat.halfHeight = halfSize;
    splat.texture = textures.value[random_u32() & 1];
    splat.timer = lifetime;
    flip = (random_u32() & 1) ? 2 : 0;
    splat.flags = ((splat.texture == 0x3A) ? ((random_u32() & 1) ? 4 : 0) : 0) | 9 | flip;
    splat.fadeTime = fadeTime;
    splat.fadeRate = fadeRate;
    splat.eventCallback = 2;
    splat.envRed = 0xFF;
    splat.envGreen = 0xFF;
    splat.envBlue = 0xFF;
    splat.primRed = 0xFF;
    splat.primGreen = 0xFF;
    splat.primBlue = 0xFF;
    splat.primAlpha = 0xFF;
    splat.renderFlags = 0;
    splat.geometrySet = 0;
    splat.geometryClear = 0;
    splat.primMode = 0;
    splat.envMode = 9;
    splat.renderMode = 7;
    splat.combineMode = 0x3C;
    splat.renderFlags2 = 0x80;
    splat.renderFlags3 = 0x20;
    splat.envAlpha = alpha;
    splat.intensity = intensity;
    result = screen_effect_create(&splat, 3, (s32)&overlapEvent, 1, 0x18, eventKey, group);
    if (result != NULL) {
        memcpy(result + 1, &motion, 0x18);
        scale = (splat.halfWidth + splat.halfHeight) * 0.5f;
        count = (random_fraction() * 300.0f + 100.0f) * halfSize * 0.001f;
        fleck.timer = 0x32;
        fleck.flags = 9;
        fleck.fadeTime = 0x10;
        fleck.fadeRate = 0xF;
        fleck.eventCallback = 3;
        fleck.envRed = 0xFF;
        fleck.envGreen = 0xFF;
        fleck.envBlue = 0xFF;
        fleck.envAlpha = alpha;
        fleck.primRed = 0xFF;
        fleck.primGreen = 0xFF;
        fleck.primBlue = 0xFF;
        fleck.primAlpha = 0xFF;
        fleck.intensity = intensity;
        fleck.renderFlags = 0;
        fleck.geometrySet = 0;
        fleck.geometryClear = 0;
        fleck.primMode = 0;
        fleck.envMode = 9;
        fleck.renderMode = 7;
        fleck.combineMode = 0x3C;
        fleck.renderFlags2 = 0x40;
        fleck.renderFlags3 = 0;
        fleck.halfWidth = (random_fraction() * 120.0f + 80.0f) * (halfSize * scale) * 0.0001f;
        fleck.halfHeight = (random_fraction() * 120.0f + 80.0f) * (halfSize * scale) * 0.0001f;
        while (count > 1.0f) {
            fleckTextures = gBloodScreenFleckTextures;
            {
                s16 angle;
                f32 offsetY;
                f32 offsetX;
                f32 distance;

                angle = random_u32() & 0xFF;
                offsetY = effect_cos_byte(angle - 0x40);
                offsetX = effect_cos_byte(angle);
                distance = (random_fraction() * 300.0f + 1300.0f) * scale * 0.001f;
                fleck.position.x = position->x + distance * offsetX;
                fleck.position.y = position->y + distance * offsetY;
            }
            fleck.texture = fleckTextures.value[random_u32() & 1];
            fleck.flags &= ~6;
            if (random_u32() & 1) {
                fleck.flags |= 2;
            }
            if (random_u32() & 1) {
                fleck.flags |= 4;
            }
            screen_effect_create(&fleck, 0, 0, 0, 0, eventKey, group);
            count -= 1.0f;
        }
    }
    return result;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct {
    f32 x;
    f32 y;
} BloodSplatVelocity;

typedef struct {
    s16 growthTimer;
    f32 growth;
    BloodSplatVelocity velocity;
    f32 accelerationY;
    f32 growthScale;
} BloodSplatMotion;

s32 blood_screen_splat_update(ScreenEffect *sprite) {
    s32 inBounds = 1;
    BloodSplatMotion *motion;

    motion = (BloodSplatMotion *)(sprite + 1);
    if (motion->growthTimer > 0) {
        motion->growthTimer -= gFrameTicks;
        sprite->x += motion->velocity.x * gFrameTimeStep;
        sprite->y += motion->velocity.y * gFrameTimeStep;
        sprite->halfWidth += motion->growth * gFrameTimeStep;
        sprite->halfHeight += motion->growth * gFrameTimeStep;
    } else {
        BloodSplatVelocity average;

        average = motion->velocity;
        sprite->y += motion->velocity.y * gFrameTimeStep +
                                 motion->accelerationY * gFrameTimeStep * gFrameTimeStep * 0.5f;
        motion->velocity.y += motion->accelerationY * gFrameTimeStep;
        average.x += motion->velocity.x;
        average.y += motion->velocity.y;
        average.x *= 0.5f;
        average.y *= 0.5f;
        {
            f32 growth = fabsf(average.x) * motion->growthScale;

            sprite->halfWidth += growth * gFrameTimeStep;
            sprite->halfHeight += growth * gFrameTimeStep;
        }
    }
    if (sprite->x > 200.0f || sprite->x < -200.0f ||
        sprite->y > 200.0f || sprite->y < -200.0f) {
        inBounds = 0;
    }
    return inBounds;
}
s32 collision_search_placed_object_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_mist_create(u8, void *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);
f32 random_fraction(void);

void blood_create_along_direction(f32 *arg0, f32 *arg1, f32 arg2, u8 arg3, s32 group) {
    Vec3f direction;
    s32 drops;
    Vec3f position;
    CollisionSurfaceHit hit;
    s32 count;
    Vec3f velocity;
    f32 speed;
    s16 life;
    u32 angle;

    hit.surfaceFlags = 0;
    hit.flags = 0;
    hit.active = 0;
    hit.placedObject = 0;
    hit.height = -10000.0f;
    direction.x = arg1[0] - arg0[0];
    direction.y = arg1[1] - arg0[1];
    direction.z = arg1[2] - arg0[2];
    position.x = arg0[0];
    position.y = 10000.0f;
    position.z = arg0[2];
    if (collision_search_placed_object_ground(&position, 0, arg0[1], &hit) != 0 && hit.active == 3) {
        drops = (random_u32() % 11) + 10;
        for (; drops > 0; drops--) {
            speed = ((random_fraction() * 67.0f) + 86.0f) * 0.001f;
            velocity.x = direction.x * speed;
            velocity.y = direction.y * speed;
            velocity.z = direction.z * speed;
            life = (random_u32() % 52) + 0x63;
            liquid_mist_create(0, arg0, &velocity.x, (random_fraction() * 50.0f) + 30.0f, (random_fraction() * 0) + 1.01f,
                          1.0f, random_fraction() * 0.041f, life, (random_u32() % 156) + 0x64, life,
                          0xFF / life, 1, arg3, group);
        }
    } else {
        {
            Vec3f offset;

            count = (random_u32() % 5) + 3;
            for (; count > 0; count--) {
                {
                    f32 offsetSpeed;
                    u32 offsetAngle;

                    offsetSpeed = ((random_fraction() * 618.0f) + 201.0f) * 0.001f;
                    offsetAngle = random_u32();
                    math_spherical_to_vector(offsetAngle & 0xFF, (random_u32() & 0x7F) - 0x3F, arg2, &offset);
                    offset.x += direction.x * offsetSpeed;
                    offset.y += direction.y * offsetSpeed;
                    offset.z += direction.z * offsetSpeed;
                }
                liquid_trail_create(arg0, &offset.x, random_fraction() * 1.013f, (random_u32() % 21) + 0x14,
                              (random_u32() % 101) + 0x64, (random_fraction() * 4.2000003f) + 1.9f,
                              (random_u32() % 3) + 3, 0, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, arg3, group);
            }
        }
        {
            Vec3f spread;

            count = (random_u32() % 11) + 10;
            for (; count > 0; count--) {
                {
                    f32 spreadSpeed;

                    spreadSpeed = random_fraction() * 200.0f * 0.001f;
                    angle = random_u32();
                    math_spherical_to_vector(angle & 0xFF, (random_u32() & 0x7F) - 0x3F, arg2, &spread);
                    spread.x += direction.x * spreadSpeed;
                    spread.y += direction.y * spreadSpeed;
                    spread.z += direction.z * spreadSpeed;
                }
                liquid_drop_create(arg0, &spread.x, 0, (random_fraction() * 0.147f) + -0.30200002f,
                              (random_u32() % 52) + 0x1F, (random_u32() % 101) + 0x9B,
                              (random_fraction() * 50.0f) + 50.0f, 0, 1.0f, 1.0f, 0, 0, 1, 0, arg3, group);
            }
        }
    }
}


typedef struct Blood364Actor {
    u8 unknown0[0x14];
    Vec3f position;
} Blood364Actor;

typedef struct Blood364Hit {
    f32 height;
    s16 vertices[9];
    u8 unknown16[2];
    s32 handle;
    u8 flags;
    u8 type;
    u8 unknown1E[2];
    void *surface;
} Blood364Hit;

void collision_get_actor_ground(void *, void *);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
f32 random_fraction(void);

void blood_splat_around_actor(Blood364Actor *actor, f32 radius, u8 kind, s32 mode) {
    f32 scale;
    f32 count;
    Blood364Hit hit;
    Vec3f probe;
    Vec3f output;

    if (actor != NULL) {
        scale = 3.1415927f * radius * radius;
        count = ((random_fraction() * 305.0f) + 108.0f) * 0.000001f * scale;
        collision_get_actor_ground(&hit, actor);
        while (count > 1.0f) {
            math_polar_to_xy(random_u32() & 0xFF, random_fraction() * radius, &probe.x, &probe.z);
            probe.x += actor->position.x;
            probe.z += actor->position.z;
            probe.y = actor->position.y + 500.0f;
            if ((collision_find_ground(&probe.x, 0, actor->position.y - 5000.0f, &hit) != 0) && (hit.type != 3)) {
                output.x = probe.x;
                output.y = hit.height;
                output.z = probe.z;
                liquid_splat_create(0, random_fraction() * 20.0f + 10.0f, (random_u32() % 101U) + 100,
                              hit.vertices, &output.x, (random_u32() % 201U) + 400,
                              1, 1, 0, kind, mode);
            }
            count -= 1.0f;
        }
    }
}

typedef struct {
    u8 texture;
    u8 unk_1;
    s16 modes;
    s16 timer;
    u8 unk_6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f velocity;
    Vec3f scale;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46[0x12];
} GrowingStainParams;

void *beam_effect_create_on_ground_with_lights(s32, s32, u8, u8, u8, u8, s16, f32, f32,
                    s32, s32, s32, s32, u8, s32, u8, s32);

void *ground_stain_create_growing(f32 size, f32 growthRate, u8 alpha, u8 colorIntensity, s16 lifetime,
                                  s32 coordinates, void *position, u8 arg7, u8 lit, u8 eventKey, s32 group) {
    u8 *result;
    GrowingStainParams descriptor;
    f32 rate;
    EffectTextureChoices textures;
    s32 maxLights;
    s32 lightMask;
    s32 mode;
    u32 random1;
    u32 random0;

    textures = gGrowingStainTextures;
    rate = growthRate;
    descriptor.texture = textures.values[random_u32() & 3];
    if (arg7 != 0) {
        mode = 2;
    } else {
        mode = 1;
    }
    descriptor.modes = mode + 0x300;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.color[0] = 0;
    descriptor.color[1] = 0;
    descriptor.color[2] = 0;
    descriptor.color[3] = 0xFF;
    descriptor.height = size;
    descriptor.width = size;
    descriptor.position = *(Vec3f *)position;
    descriptor.flags = 0;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    if (lifetime == -1) {
        descriptor.timer = 0x12C;
    } else {
        descriptor.timer = lifetime + 0x20;
        descriptor.flags = 1;
    }
    descriptor.alpha = alpha;
    descriptor.intensity = colorIntensity;
    if (lit != 0) {
        maxLights = 3;
        lightMask = 0xFF;
    } else {
        maxLights = 0;
        lightMask = 0;
    }
    random0 = random_u32();
    random1 = random_u32();
    result = beam_effect_create_on_ground_with_lights((s32)&descriptor, 0, 0, 0x1A, 0,
                          (random1 & 1) + (random0 & 1),
                          random_u32() & 0xFF, 500.0f, 500.0f, 0,
                          coordinates, maxLights, lightMask, 0, 4, eventKey, group);
    if (result != 0) {
        memcpy(result + 0x128, &rate, 4);
    }
    return result;
}

s32 ground_stain_update_growing(struct102 *stain) {
    s16 timer = *(s16 *)((s32)stain + 0x1C);
    f32 *growthRate = (f32 *)((s32)stain + 0x128);

    if (timer < 0x20) {
        s32 alpha = timer * 8;
        if (alpha < *(u8 *)((s32)stain + 0x5C)) {
            *(u8 *)((s32)stain + 0x5C) = alpha;
        }
    }
    *(f32 *)((s32)stain + 0x2C) += *growthRate * gFrameTimeStep;
    *(f32 *)((s32)stain + 0x30) += *growthRate * gFrameTimeStep;
    return 1;
}
typedef struct {
    s32 flags;
    s16 timer;
    s8 texture;
    u8 unk_7;
    s32 frame;
    s32 frameSpeed;
    u8 colorsAndFlags[8];
    s32 unk_18;
    u8 unk_1C[0xC];
} BloodGroundQuadParams;


void blood_quad_create_on_triangle(f32 size, u8 alpha, u8 intensity, s16 lifetime, s16 angle,
                   void *coordinates, f32 *source, u8 eventKey, s32 group) {
    BloodGroundQuadParams packet;
    f32 *position;
    f32 scale;

    position = source;
    scale = size;
    packet.texture = 0x55;
    packet.flags = 0x300;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.colorsAndFlags[0] = alpha;
    packet.colorsAndFlags[1] = intensity;
    packet.colorsAndFlags[2] = 0;
    packet.colorsAndFlags[3] = 0;
    packet.colorsAndFlags[4] = 0;
    packet.colorsAndFlags[5] = 0;
    packet.unk_18 = 0x280001;
    packet.colorsAndFlags[6] = 1;
    packet.colorsAndFlags[7] = 1;
    if (lifetime == -1) {
        packet.timer = 0x12C;
    } else {
        packet.flags = 0x301;
        packet.timer = lifetime + 0x20;
    }
    quad_effect_create_on_triangle((s32) &packet.flags, 0xD, 0, (s32) coordinates, position[0], position[1],
                  position[2], scale, scale, angle, 0, 0, eventKey, group);
}
s32 quad_effect_fade_out(QuadEffect *quad) {
    s16 timer = quad->timer;

    if (timer < 0x20) {
        s32 alpha = timer * 8;
        if (alpha < quad->alpha) {
            quad->alpha = alpha;
        }
    }
    return 1;
}

void blood_trail_create_with_drops(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 group) {
    struct {
        s32 x;
        s32 y;
        s32 z;
        f32 scale;
        f32 speed;
        s16 amount;
        s8 kind;
        s8 count;
        s8 mode;
        s8 sentinel;
    } packet;

    packet.x = arg0;
    packet.y = arg1;
    packet.z = arg2;
    packet.scale = 10.3f;
    packet.speed = 0.5009f;
    packet.amount = arg3;
    packet.kind = 5;
    packet.count = 5;
    packet.mode = 2;
    packet.sentinel = -1;

    blood_trail_create(&packet.x, 0, arg4, group);
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);

void blood_trail_emit_drop(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, BloodTrailEffect *arg6) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 temp_fv1;
    f32 random_float;
    u32 sp54;
    u32 sp50;
    f32 sp4C;

    sp6C[0] = arg0;
    sp6C[1] = arg1;
    sp6C[2] = arg2;
    temp_fv1 = ((random_fraction() * 112.0f) + 247.0f) * 0.001f;
    sp60[0] = -arg3 * temp_fv1;
    sp60[1] = -arg4 * temp_fv1;
    sp60[2] = -arg5 * temp_fv1;
    sp4C = random_fraction();
    sp50 = random_u32();
    sp54 = random_u32();
    random_float = random_fraction();
    liquid_drop_create(sp6C, sp60, 0, (sp4C * 0.27f) + -0.31f,
                   (sp50 & 0xF) + 0x19, (sp54 % 101U) + 0x9B,
                   (random_float * 119.0f) + 129.0f, 0, 1.0f, 1.0f,
                   1, 0, 1, 0, arg6->eventKey,
                   arg6->link.group);
}
typedef struct Blood36C3CActor {
    u8 pad0[4];
    u8 id;
    u8 pad5[0x147];
    f32 xzScale;
    f32 yScale;
} Blood36C3CActor;

typedef struct Blood36C3CHit {
    f32 height;
    u8 geometry[0x20];
} Blood36C3CHit;

typedef struct Blood36C3CSpray {
    s32 countBase;
    s32 countRange;
    Vec3f origin;
    s16 angleBase;
    s16 angleRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 maxDistance;
    f32 sizeBase;
    f32 sizeRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 kind;
} Blood36C3CSpray;

void actor_emit_fragments(Vec3f *, const s32 *, const f32 *, s32, f32, u8, u8, u8 *, void *,
                   u8, s32);
void liquid_splat_emit_by_rays(Blood36C3CSpray *, u8, s32);
void ground_points_run_callback(Vec3f *, f32, f32, void *, s32, u8, s8 *, u8, s32);
void stuffing_create_burst(s32, s32, u8, s32);
void fragment_large_bits_burst(Vec3i *, u8, s32);

void actor_burst_into_parts(Actor *actor, u8 emitSplats, u8 emitGroundPoints, u8 emitModels, u8 emitBits,
                            u8 trimLastTwo, u8 eventKey, s32 group) {
    Vec3f position;
    f32 unused0;
    f32 unused1;
    f32 meanScale;
    Blood36C3CHit hit;
    s32 profile;
    Blood36C3CSpray spray;
    s8 heavy;

    if (actor == NULL) {
        return;
    }
    meanScale = (actor->xz_scale + actor->y_scale) * 0.5f;
    actor_get_collision_cylinder(actor, &position, &unused0, &unused1);
    profile = actor_get_fragment_effect_profile_index(actor);
    if (profile == 0x63) {
        return;
    }
    collision_get_actor_ground(&hit, actor);
    if (emitModels != 0) {
        actor_emit_fragments(&position, gFragmentModelsByProfile[profile], gFragmentScales,
                      ((trimLastTwo != 0) || ((profile == 4) && (actor->id != 0x16)))
                          ? gFragmentModelCounts[profile] - 2
                          : gFragmentModelCounts[profile],
                      meanScale, profile, gFragmentGroundCallbacks[profile], (u8 *)actor, &hit, eventKey,
                      group);
    }
    if (gFragmentProfiles[profile].variant == 2) {
        return;
    }
    if (emitSplats != 0) {
        spray.countBase = 0xC;
        spray.countRange = 3;
        spray.origin = position;
        spray.angleBase = 0;
        spray.angleRange = 0xFF;
        spray.pitchBase = -0x40;
        spray.pitchRange = 0x45;
        spray.lifeBase = 0x96;
        spray.lifeRange = 0x64;
        spray.maxDistance = 998.0f;
        spray.sizeBase = 25.0f;
        spray.sizeRange = 10.0f;
        if ((&gTedizFragments == &gFragmentProfiles[profile]) ||
            (&gBroadTedizFragments == &gFragmentProfiles[profile]) ||
            (&gModel171Fragments == &gFragmentProfiles[profile])) {
            spray.kind = 1;
        } else {
            spray.kind = 0;
        }
        liquid_splat_emit_by_rays(&spray, eventKey, group);
    }
    if (emitGroundPoints != 0) {
        if ((&gTedizFragments == &gFragmentProfiles[profile]) ||
            (&gBroadTedizFragments == &gFragmentProfiles[profile]) ||
            (&gModel171Fragments == &gFragmentProfiles[profile])) {
            heavy = 1;
        } else {
            heavy = 0;
        }
        ground_points_run_callback(&position, position.y - 300.0f, 300.0f, &hit,
                      (random_u32() % 6U) + 0x12, 0, &heavy, eventKey, group);
    }
    if (emitBits != 0) {
        if ((&gTedizFragments == &gFragmentProfiles[profile]) ||
            (&gBroadTedizFragments == &gFragmentProfiles[profile])) {
            stuffing_create_burst((s32)&position, (s32)&hit, eventKey, group);
        } else {
            fragment_large_bits_burst((Vec3i *)&position, eventKey, group);
        }
    }
}
s32 blood_get_hit_axes(Vec3f *, Vec3f *, Vec3f *, s32, s32, Vec3f *, Vec3f *, Vec3f *);
void liquid_hit_sprite_create(Vec3f *, f32, u8, s16, u8, u8, s32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 placed_object_allows_surface_mark(s32);

void blood_create_hit(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, u8 arg3, u8 arg4, s32 group) {
    Vec3f start;
    Vec3f end;
    Vec3f dir;
    Vec3f side;
    Vec3f up;
    u8 kind;
    u8 splat;
    u8 drip;
    s32 count;

    kind = arg3;
    splat = 1;
    drip = 1;
    switch (blood_get_hit_axes(&start, &end, &dir, (s32)&side, (s32)&up, arg0, arg1, arg2)) {
    case 0:
        return;
    case 2:
        splat = 0;
        drip = 0;
        break;
    }
    liquid_hit_sprite_create(&start, (random_fraction() * 192) + 192, (random_u32() % 101U) + 0x9B,
                  (random_u32() & 7) + 0xF, kind, arg4, group);
    {
        f32 sprayZ;
        f32 sprayX;
        Vec3f sprayVelocity;
        f32 sprayScale;
        f32 spraySpeed;

        for (count = (random_u32() & 3) + 4; count > 0; count--) {
            sprayScale = (random_fraction() * 0.0929f) + 0.0643f;
            math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 50, &sprayX, &sprayZ);
            sprayVelocity.x = ((dir.x * 100) + (side.x * sprayX) + (up.x * sprayZ)) * sprayScale;
            sprayVelocity.y = ((dir.y * 100) + (side.y * sprayX) + (up.y * sprayZ)) * sprayScale;
            sprayVelocity.z = ((dir.z * 100) + (side.z * sprayX) + (up.z * sprayZ)) * sprayScale;
            spraySpeed = random_fraction();
            liquid_mist_create(kind, &end, &sprayVelocity.x, (spraySpeed * 80) + 120, 1.033618f, 0.959544f,
                          random_fraction() * 0, (random_u32() % 31U) + 0x1E, (random_u32() % 156U) + 0x64,
                          0x2E, 5, 0, arg4, group);
        }
    }
    if (splat != 0) {
        f32 dropZ;
        f32 dropX;
        Vec3f dropVelocity;
        s16 i;
        u32 dropAngle;
        u32 dropSize;
        f32 dropScale;

        i = (random_u32() & 3) + 4;
        for (; i != 0; i--) {
            dropAngle = random_u32();
            math_polar_to_xy(dropAngle & 0xFF, (random_fraction() * 2) + 6, &dropX, &dropZ);
            dropVelocity.x = (side.x * dropX) + (up.x * dropZ);
            dropVelocity.y = (side.y * dropX) + (up.y * dropZ);
            dropVelocity.z = (side.z * dropX) + (up.z * dropZ);
            dropSize = random_u32();
            dropScale = random_fraction();
            liquid_trail_create(&start.x, &dropVelocity.x, 0.0f, (dropSize % 6U) + 8, 0xFF,
                          (dropScale * 1.3000001f) + 1.9f, (random_u32() % 3U) + 4, 0,
                          1.0f, 1.0f, 1, kind, 0, 0x10, 0xF, 0, arg4, group);
        }
    }
    if ((drip != 0) && (gMultiplayer != 0)) {
        f32 splatZ;
        f32 splatX;
        s16 vertices[10];
        Vec3f position;
        f32 height;
        s32 surface;

        for (count = (random_u32() & 3) + 3; count != 0; count--) {
            math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 140, &splatX, &splatZ);
            if ((collision_cast_ray(end.x, end.y, end.z,
                               (dir.x * 100) + (side.x * splatX) + (up.x * splatZ),
                               (dir.y * 100) + (side.y * splatX) + (up.y * splatZ),
                               (dir.z * 100) + (side.z * splatX) + (up.z * splatZ),
                               NULL, vertices, &position.x, &position.y, &position.z, &height, &surface, NULL, 0.0f) != 0) &&
                (placed_object_allows_surface_mark(surface) != 0) && (height < 1999.0f)) {
                liquid_splat_create(kind, (random_fraction() * 16) + 25, (random_u32() % 156U) + 0x64,
                              vertices, &position.x, (random_u32() % 101U) + 0x64, 1, 1, 1, arg4, group);
            }
        }
    }
}

void blood_create_hit(Vec3f *, Vec3f *, Vec3f *, u8, u8, s32);
void spark_burst_create(void *, u8, s32);
void stuffing_create_hit(Vec3f *, Vec3f *, Vec3f *, u8, u8, u8, u8, s32);

void actor_create_hit_effects(Actor *arg0, Vec3f *arg1, Vec3f *arg2,
                   Vec3f *arg3, u8 arg4, s32 group) {
    s32 mode;

    if (arg0 != 0) {
        if (arg0->jointMatrices == NULL || (arg0->hiddenViews & 0xF) == 0xF ||
            (s32)arg0->health <= 0) {
            return;
        }
        mode = arg0->id;
        switch (mode) {
            case 5:
            case 0xAD:
            case 0xAE:
            case 0xAF:
                mode = 3;
                break;
            case 0x5B:
            case 0x70:
            case 0xA6:
            case 0xB2:
            case 0xB4:
                fragment_model_226_burst(arg1, arg4, group);
                mode = 2;
                break;
            case 0x28:
            case 0x77:
            case 0x8A:
            case 0x8C:
                if ((random_u32() & 1) == 0) {
                    mode = 2;
                    break;
                }
                return;
            case 0x42:
                if ((random_u32() & 3) == 0) {
                    mode = 2;
                    break;
                }
                return;
            case 0x5A:
            case 0x5F:
            case 0x74:
            case 0x75:
            case 0x7A:
            case 0x8D:
            case 0xB1:
                mode = arg0->immune;
                if (mode == 0xFF) {
                    if ((random_u32() & 0x1F) == 0) {
                        mode = 1;
                        break;
                    }
                } else if (mode == 0 && arg0->stunned == 0) {
                    mode = 1;
                    break;
                }
                return;
            default:
                if (arg0->immune == 0 && arg0->stunned == 0) {
                    mode = 0;
                } else {
                    return;
                }
                break;
        }
    } else {
        mode = 0;
    }
    switch (mode) {
        case 1:
            stuffing_create_hit(arg1, arg2, arg3, 1, 1, 1, arg4, group);
            return;
        case 2:
            spark_burst_create(arg1, arg4, group);
            return;
        case 3:
            blood_create_hit(arg1, arg2, arg3, 1, arg4, group);
            return;
        default:
        case 0:
            blood_create_hit(arg1, arg2, arg3, 0, arg4, group);
            return;
    }
}
typedef struct Blood3783CHit {
    f32 height;
    u8 geometry[0x18];
    u8 flags;
    u8 pad1D[7];
} Blood3783CHit;

typedef void *(*Blood3783CSpawn)(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32,
                                 s32, s32, s32, f32, s32, s32, s32, s32);

s32 vector_is_in_world(f32 *);
void actor_hide_body(void *);
void *pulsing_model_2_create(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s16, u8, s32, f32, u8, u8, u8, s32);
void *pulsing_model_3_create(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s16, u8, s32, f32, u8, u8, u8, s32);

void player_burst_on_ground(Blood36C3CActor *actor, u8 eventKey, s32 group) {
    Vec3f position;
    f32 unused0;
    f32 unused1;
    f32 meanScale;
    Vec3f probe;
    Blood3783CHit hit;
    s32 profile;
    u8 heavy;
    Vec3f origin;
    Vec3f velocity;
    Vec3f rotation;
    Vec3f spin;
    Blood3783CSpawn spawn;

    if (actor == NULL) {
        return;
    }
    profile = actor_get_fragment_effect_profile_index((Actor *)actor);
    if (profile == 0x63) {
        return;
    }
    meanScale = (actor->xzScale + actor->yScale) * 0.5f;
    actor_get_collision_cylinder(actor, &position, &unused0, &unused1);
    collision_get_actor_ground(&hit, actor);
    probe.x = position.x;
    probe.y = position.y + 100.0f;
    probe.z = position.z;
    if (vector_is_in_world(&probe.x) == 0) {
        return;
    }
    if (collision_find_ground(&probe.x, 0, probe.y - 500.0f, &hit) != 0) {
        if (hit.flags & 1) {
            heavy = 1;
        } else {
            heavy = 0;
        }
        probe.y = hit.height;
    } else {
        heavy = 0;
        probe = position;
    }
    actor_emit_fragments(&position, gFragmentModelsByProfile[profile] + 2, gFragmentScales,
                  gFragmentModelCounts[profile] - 2, meanScale, profile, gFragmentGroundCallbacks[profile],
                  (u8 *)actor, &hit, eventKey, group);
    if (gFragmentProfiles[profile].variant != 2) {
        fragment_large_bits_burst((Vec3i *)&position, eventKey, group);
        if (heavy != 0) {
            ground_stain_create_growing(((random_fraction() * 25.0f) + 75.0f) * 0.001f,
                          ((random_fraction() * 106.0f) + 75.0f) * 0.00001f,
                          (random_u32() % 101U) + 0x9B,
                          (random_u32() % 101U) + 0x64,
                          (random_u32() % 56U) + 0xCB, (s32)hit.geometry,
                          &probe, 1, 1, eventKey, group);
            if (random_u32() & 1) {
                spawn = pulsing_model_2_create;
            } else {
                spawn = pulsing_model_3_create;
            }
            origin.x = probe.x;
            velocity.x = 0.0f;
            origin.y = probe.y + 10.0f;
            velocity.y = 0.0f;
            velocity.z = 0.0f;
            origin.z = probe.z;
            rotation.x = random_fraction() * 360.0f;
            rotation.y = random_fraction() * 360.0f;
            rotation.z = random_fraction() * 360.0f;
            spin.x = 0.0f;
            spin.y = 0.0f;
            spin.z = 0.0f;
            spawn(&origin, &velocity,
                  ((random_fraction() * 101.0f) + 600.0f) * 0.001f, &rotation,
                  &spin, 0.0f, 1000, 0xFF, 0xFF, 1.0f, 3, 0, eventKey, group);
        }
    }
    actor_hide_body(actor);
}
s32 vector_normalize(Vec3f *, Vec3f *, f32 *, f32 *);
s32 vector_get_perpendiculars(void *, void *, void *);

s32 blood_get_hit_axes(Vec3f *arg0, Vec3f *arg1, Vec3f *direction,
                    s32 arg3, s32 arg4, Vec3f *arg5,
                    Vec3f *arg6, Vec3f *arg7) {
    f32 sp2C;
    f32 sp28;

    if (arg5 != 0 && arg6 != 0) {
        *arg0 = *arg5;
        *arg1 = *arg6;
    } else if (arg5 != 0) {
        *arg0 = *arg5;
        *arg1 = *arg5;
    } else if (arg6 != 0) {
        *arg0 = *arg6;
        *arg1 = *arg6;
    } else {
        return 0;
    }
    if (arg7 == 0) {
        direction->x = arg1->x - arg0->x;
        direction->y = arg1->y - arg0->y;
        direction->z = arg1->z - arg0->z;
        if (vector_normalize(direction, direction, &sp2C, &sp28) == 0) {
            return 0;
        }
    } else {
        *direction = *arg7;
    }
    if (vector_get_perpendiculars(direction, (void *)arg3, (void *)arg4) == 0) {
        return 2;
    }
    return 1;
}
f32 random_fraction();                                /* extern */

s32 blood_spray_update_random_power(BloodSprayEffect *effect) {
    effect->power = (f32) (((random_fraction() * 50.0f) + 580.0f) * 0.001f);
    return 1;
}
typedef struct BloodStruct259 { u8 pad0[0x74]; f32 unk74; } struct259;
void blood_spray_get_drop(f32 *, f32 *, f32 *, f32 *, f32, struct259 *, f32 *, f32 *,
                   f32 *, f32 *, s16 *, u8 *, f32 *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);

void blood_spray_emit_drop(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4,
                   u8 *arg5) {
    f32 position[3];
    f32 direction[3];
    f32 vector[3];
    f32 value;
    s16 count;
    s8 alpha;
    f32 scale;

    blood_spray_get_drop(arg0, arg1, arg2, arg3, arg4, (struct259 *)arg5, position, direction,
                   vector, &value, &count, (u8 *)&alpha, &scale);
    liquid_drop_create(position, vector, 0, value, count, (u8)alpha, scale, 0,
                   1.0f, 1.0f, 1, 0, 1, 0, arg5[0xC], arg5[1]);
}

void blood_spray_get_drop(
    f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3,
    f32 arg4, struct259 *arg5,
    f32 *arg6, f32 *arg7, f32 *arg8,
    f32 *arg9, s16 *argA, u8 *argB, f32 *argC)

{
    arg6[0] = (arg2[0] * arg4) + arg0[0];
    arg6[1] = (arg2[1] * arg4) + arg0[1];
    arg6[2] = (arg2[2] * arg4) + arg0[2];
    arg7[0] = (arg3[0] * arg4) + arg1[0];
    arg7[1] = (arg3[1] * arg4) + arg1[1];
    arg7[2] = (arg3[2] * arg4) + arg1[2];
    arg8[0] = (arg7[0] - arg6[0]) * arg5->unk74;
    arg8[1] = (arg7[1] - arg6[1]) * arg5->unk74;
    arg8[2] = (arg7[2] - arg6[2]) * arg5->unk74;

    *arg9 = ((random_fraction() * 217.0f) + (-456.0f)) * 0.001f;
    *argA = (random_u32() % 31U) + 0x1E;
    *argB = (random_u32() % 156U) + 0x64;
    *argC = (random_fraction() * 35.0f) + 40.0f;
}
void matrix_transform_offset(const f32 *, f32 *, s32);

/*
 * Descriptive role: actor_transform_effect_profile_offset.
 * Transforms the profile's first three floats through actorMatrices +0x300.
 * Returns zero without writing outPosition when actor +0x1D4 is null or
 * (+0x74 & 0xF) is 0xF; otherwise returns one. The descriptor's fourth word
 * contains packed selector/variant data, not another offset component.
 */
s32 actor_transform_effect_profile_offset(Actor *actor, s32 effectProfileIndex, f32 *outPosition) {
    f32 (*actorMatrices)[4][4];

    actorMatrices = actor->jointMatrices;
    if (actorMatrices == NULL) {
        return 0;
    }
    if ((actor->hiddenViews & 0xF) == 0xF) {
        return 0;
    }
    matrix_transform_offset(gFragmentProfiles[effectProfileIndex].offset, outPosition, (s32)&actorMatrices[12]);
    return 1;
}
void *blood_spray_create(void *, s32);

void actor_create_neck_spray(Actor *arg0, s32 arg1, u8 arg2) {
    struct {
        u8 color;
        u8 pad01[3];
        Actor *owner;
        s8 type;
        u8 pad09[3];
        f32 values[6];
        s8 mode;
        u8 pad25;
        s16 width;
        s16 height;
        s16 alpha;
        s16 sound;
        s8 count;
        s8 amount;
        s8 loop;
        u8 pad31[3];
        f32 scale;
        s8 byte38;
        s8 byte39;
    } packet;

    if (gFragmentProfiles[arg1].variant == 2) {
        return;
    }
    packet.color = arg0->unique_id;
    packet.owner = arg0;
    if (arg2) {
        packet.type = 0xC;
    } else {
        packet.type = 1;
    }
    packet.mode = 2;
    packet.width = 0x28;
    packet.height = 0x10;
    packet.values[0] = 0.0f;
    packet.values[1] = 0.0f;
    packet.values[2] = 0.0f;
    packet.values[3] = 0.0f;
    packet.values[5] = 0.0f;
    packet.values[4] = 20.0f;
    if (&gDressZombieFragments == &gFragmentProfiles[arg1] || &gSuitZombieFragments == &gFragmentProfiles[arg1]) {
        packet.alpha = (arg0->hiddenParts & 0xE) ? 0x78 : 0xF0;
    } else {
        packet.alpha = 0x258;
    }
    packet.count = 5;
    if (gFragmentProfiles[arg1].variant == 0) {
        packet.amount = 5;
    } else {
        packet.amount = 6;
    }
    packet.loop = -1;
    packet.byte38 = 0;
    packet.byte39 = -1;
    packet.scale = 1.0f;
    packet.sound = (s16)sound_start_dynamic(0x4FE,
        (s16)(s32)arg0->x_position,
        (s16)(s32)arg0->y_position,
        (s16)(s32)arg0->z_position,
        0x5DC0, 0x258, 0x12C, &sound_callback_fade_out_runtime, 0x78, 0, 0, 0);
    blood_spray_create(&packet.color, 0);
}

typedef struct Blood382E0Packet {
    s16 field_00;
    s16 field_02;
    s16 field_04;
    s16 field_06;
    Vec3i position;
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    s16 field_30;
    s16 field_32;
    s16 field_34;
    s16 field_36;
    s16 field_38;
    s16 field_3A;
    u8 field_3C;
    u8 pad_3D[3];
    f32 field_40;
    s16 field_44;
    s16 field_46;
    s32 field_48;
} Blood382E0Packet;

void liquid_trail_emit(s16 *, void *, void *, u8, s32);

void actor_create_head_trail_burst(f32 *arg0, s32 arg1, void *arg2, u8 arg3, s32 group) {
    Blood382E0Packet packet;
    s32 kind;

    kind = gFragmentProfiles[arg1].variant;
    if (kind != 2) {
        packet.position = *(Vec3i *)arg0;
        packet.field_14 = 1.9799999f;
        packet.field_2C = 0x12;
        packet.field_2E = 7;
        packet.field_02 = 0xFF;
        packet.field_00 = 0;
        packet.field_04 = -0x3F;
        packet.field_06 = 0x4E;
        packet.field_30 = 3;
        packet.field_32 = 3;
        packet.field_34 = 0x14;
        packet.field_36 = 0x1E;
        packet.field_38 = 0x9B;
        packet.field_3A = 0x64;
        packet.field_44 = 0x10;
        packet.field_46 = 0xF;
        packet.field_48 = 0;
        packet.field_18 = 2.01f;
        packet.field_1C = 0.202f;
        packet.field_20 = 0.646f;
        packet.field_24 = 4.0f;
        packet.field_28 = 9.0f;
        packet.field_40 = 0.3f;
        if (kind == 1) {
            packet.field_3C = 1;
        } else {
            packet.field_3C = 0;
        }
        liquid_trail_emit(&packet.field_00, &packet.position, arg2,
                       arg3, group);
    }
}
typedef struct {
    f32 groundOffset, bounce, xzScale, yScale;
    Vec3f rotation, scale, position, velocity;
    f32 spinX, spinY, spinZ, gravity;
    s32 flags;
    s16 timer;
    u16 modelIndex;
    u8 callbackSet, unk_59[3];
    s32 visibility;
    u8 alphaAndCallbacks[9], unk_69, unk_6A, unk_6B;
    Actor *actor;
    u8 actorKey, unk_71;
    s16 fadeTime, fadeRate;
    u8 unk_76[6];
} ThrownHeadParams;
void actor_matrix_decompose(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *actor_find_attachment(void *, s32, s32);
void *model_effect_create_with_params(void *, s32, s32, s32, s32, u8, s32);
void *model_effect_create(void *, s32, s32, s32, u8, s32);

void actor_throw_head(Actor *parent, f32 *position, s32 profile, void *ground, u8 eventKey, s32 group) {
    Vec3f angles;
    ThrownHeadParams burst;
    Vec3f first;
    Vec3f second;

    actor_matrix_decompose((s32)&parent->jointMatrices[0xC], (s32)&first.x, (s32)&first.y, (s32)&first.z,
                  (s32)&angles.x, (s32)&angles.y, (s32)&angles.z, (s32)&second.x,
                  (s32)&second.y, (s32)&second.z);
    burst.scale.x = 1.0f;
    burst.groundOffset = 20.0f;
    burst.bounce = 0.56100005f;
    if (gFragmentProfiles[profile].variant == 1) {
        burst.scale.y = 1.0f;
    } else {
        burst.scale.y = 0.0f;
    }
    if (gFragmentProfiles[profile].variant == 2) {
        burst.scale.y = 2.0f;
    }
    burst.scale.z = 1.0f;
    burst.flags = 0x39E9;
    burst.spinY = 0.0f;
    burst.timer = (random_u32() % 51U) + 0xFA;
    burst.modelIndex = gFragmentProfiles[profile].kind;
    burst.yScale = ((parent->xz_scale + parent->y_scale) * 0.5f) *
                   ((&gBroadTedizFragments == &gFragmentProfiles[profile]) ? 0.6f : 1.0f);
    burst.xzScale = burst.yScale;
    burst.gravity = ((random_fraction() * 292.0f) + -1099.0f) * 0.001f;
    burst.position = *(Vec3f *)position;
    math_spherical_to_vector(random_u32() & 0xFF, (random_u32() % 21U) - 0x53,
                  (random_fraction() * 8.0f) + 9.0f, &burst.velocity);
    burst.rotation = angles;
    burst.spinX = ((random_fraction() * 24496.0f) + -12248.0f) * 0.001f;
    burst.spinZ = ((random_fraction() * 24496.0f) + -12248.0f) * 0.001f;
    burst.callbackSet = 0;
    burst.visibility = 0;
    burst.alphaAndCallbacks[0] = 0xFF;
    burst.alphaAndCallbacks[1] = 0xD;
    burst.alphaAndCallbacks[2] = 0;
    burst.alphaAndCallbacks[3] = 8;
    burst.alphaAndCallbacks[4] = 0;
    burst.alphaAndCallbacks[5] = 0;
    burst.alphaAndCallbacks[6] = 0;
    burst.alphaAndCallbacks[7] = 0;
    burst.alphaAndCallbacks[8] = 2;
    burst.unk_6A = 1;
    burst.actor = parent;
    burst.actorKey = parent->unique_id;
    burst.fadeTime = 0xC;
    burst.fadeRate = 0x15;
    model_effect_create_with_params(&burst, 3, 0xFF, (s32)ground, 0, eventKey, group);
    if (&gUgaAndPunkFragments == &gFragmentProfiles[profile]) {
        HeadTriple attachmentKinds = gUgaBugaHeadAttachmentKinds;
        u8 i;
        u8 found;

        i = 0;
        found = 0;
        while (i < 3 && found == 0) {
            if (actor_find_attachment(parent, attachmentKinds.value[i], 0) != NULL) {
                found = 1;
            } else {
                i++;
            }
        }
        if (found) {
            HeadTriple extraModels = gUgaBugaHeadExtraModels;

            burst.modelIndex = extraModels.value[i];
            model_effect_create(&burst, 3, 0xFF, 0, eventKey, group);
        }
    } else if (&gHatVillagerFragments == &gFragmentProfiles[profile]) {
        HeadFourParts masks = gBrownHatHeadHiddenMasks;
        u8 i;
        HeadFourParts partModels = gBrownHatHeadExtraModels;

        for (i = 0; i < 4; i++) {
            if (!(parent->hiddenParts & masks.value[i])) {
                burst.modelIndex = partModels.value[i];
                model_effect_create(&burst, 3, 0xFF, 0, eventKey, group);
            }
        }
    } else if (&gBonnetVillagerFragments == &gFragmentProfiles[profile]) {
        HeadTwoParts masks = gBonnetHeadHiddenMasks;
        u8 i;
        HeadTwoParts partModels = gBonnetHeadExtraModels;

        for (i = 0; i < 2; i++) {
            if (!(parent->hiddenParts & masks.value[i])) {
                burst.modelIndex = partModels.value[i];
                model_effect_create(&burst, 3, 0xFF, 0, eventKey, group);
            }
        }
    }
}
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

s32 head_model_land(ModelEffect *effect, s32 previousX, s32 previousY,
                  s32 previousZ, f32 groundHeight, s32 triangle) {
    Vec3f position;
    f32 bounce;
    u32 random;
    f32 randomScale;
    s32 mode;

    bounce = effect->bounce;
    effect->position.y = effect->groundOffset + groundHeight;
    effect->velocity.x *= bounce;
    effect->velocity.y *= -bounce;
    effect->velocity.z *= bounce;
    effect->rotationSpeed.x *= bounce;
    effect->rotationSpeed.y *= bounce;
    effect->rotationSpeed.z *= bounce;
    if (fabsf(effect->velocity.y) < 4.0f) {
        effect->velocity.x = 0.0f;
        effect->flags &= ~0x69;
        effect->velocity.y = 0.0f;
        effect->velocity.z = 0.0f;
        effect->rotationSpeed.x = 0.0f;
        effect->rotationSpeed.y = 0.0f;
        effect->rotationSpeed.z = 0.0f;
        effect->gravity = 0.0f;
    }
    if (effect->scale.y != 2.0f) {
        position.x = effect->position.x;
        position.y = groundHeight;
        position.z = effect->position.z;
        if (effect->scale.y) {
            mode = 1;
        } else {
            mode = 0;
        }
        randomScale = random_fraction();
        random = random_u32();
        liquid_splat_create((u8)mode,
            ((randomScale * 25.4f) + 39.8f) *
                ((effect->xzScale + effect->yScale) * 0.5f),
            (random % 101U) + 0x64, (void *)triangle, &position.x,
            (random_u32() % 101U) + 0x50, 1, 1, 0,
            effect->eventKey, effect->link.group);
        effect->scale.x = 0.0f;
    }
    return 1;
}
s32 actor_get_fragment_effect_profile_index(Actor *);
void actor_create_neck_spray(Actor *, s32, u8);
void actor_create_head_trail_burst(f32 *, s32, void *, u8, s32);
void actor_throw_head(Actor *, f32 *, s32, void *, u8, s32);

void actor_create_head_loss(s32 actor, u8 eventKey, s32 group) {
    s32 position[4];
    u8 sp28[0x20];
    s32 profile;
    u8 *key = &eventKey;
    profile = actor_get_fragment_effect_profile_index((Actor *)actor);
    if (profile != 0x63) {
        sp28[0x1F] = actor_transform_effect_profile_offset((Actor *)actor, profile, (f32 *)position);
        actor_create_neck_spray((Actor *)actor, profile, 1);
        if (sp28[0x1F] != 0) {
            collision_get_actor_ground(sp28 - 8, (void *)actor);
            actor_create_head_trail_burst((f32 *)position, profile, (void *)(sp28 - 8), *key, group);
            actor_throw_head((Actor *)actor, (f32 *)position, profile, sp28 - 8, *key, group);
        }
    }
}
typedef struct {
    f32 height;
    u8 geometry[0x20];
} HeadBurstGround;

void collision_get_actor_ground(void *, void *);
void actor_create_head_trail_burst(f32 *, s32, void *, u8, s32);
void head_burst_create_profile_3_5_6(Actor *, f32 *, u8, void *, u8, s32);
void head_burst_create_profile_2_15(Actor *, f32 *, f32, void *, u8, s32);
void head_burst_create_profile_1_12_13(Actor *, f32 *, void *, u8, s32);
void head_burst_create_profile_0_7(Actor *, f32 *, void *, u8, s32);
void head_burst_create_profile_8_9(Actor *, f32 *, u8, void *, u8, s32);
void head_burst_create_profile_16(Actor *, f32 *, void *, u8, s32);
void head_burst_create_profile_4(Actor *, f32 *, void *, u8, s32);

void actor_create_head_burst(Actor *actor, u8 eventKey, s32 group) {
    s32 profile;
    Vec3f position;
    u8 valid;
    HeadBurstGround hit;

    profile = actor_get_fragment_effect_profile_index(actor);
    if (profile != 0x63) {
        valid = actor_transform_effect_profile_offset(actor, profile, &position.x);
        actor_create_neck_spray(actor, profile, 1);
        if (valid != 0) {
            collision_get_actor_ground(&hit, actor);
            actor_create_head_trail_burst(&position.x, profile, &hit, eventKey, group);
            switch (profile) {
            case 16:
                head_burst_create_profile_16(actor, &position.x, &hit, eventKey, group);
                return;
            case 17:
                fragment_model_226_burst(&position.x, eventKey, group);
                return;
            case 0:
            case 7:
                head_burst_create_profile_0_7(actor, &position.x, &hit, eventKey, group);
                return;
            case 3:
                head_burst_create_profile_3_5_6(actor, &position.x, 1, &hit, eventKey, group);
                return;
            case 5:
            case 6:
                head_burst_create_profile_3_5_6(actor, &position.x, 0, &hit, eventKey, group);
                return;
            case 15:
                head_burst_create_profile_2_15(actor, &position.x, 0.6f, &hit, eventKey, group);
                return;
            case 2:
                head_burst_create_profile_2_15(actor, &position.x, 1.0f, &hit, eventKey, group);
                return;
            case 4:
                head_burst_create_profile_4(actor, &position.x, &hit, eventKey, group);
                return;
            case 8:
            case 9:
                head_burst_create_profile_8_9(actor, &position.x, profile == 9, &hit, eventKey, group);
                return;
            case 10:
            case 11:
            case 14:
            case 18:
            case 19:
                return;
            case 1:
            case 12:
            case 13:
            default:
                head_burst_create_profile_1_12_13(actor, &position.x, &hit, eventKey, group);
                break;
            }
        }
    }
}
typedef struct HeadPartParams {
    f32 groundOffset, bounce, xzScale, yScale;
    Vec3f rotation, scale, position, velocity, rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer, modelIndex;
    u8 callbackSet, unk_59[3];
    s32 visibility;
    u8 alpha, updateCallback, updateCallback2, groundCallback;
    u8 unk_64, wallCallback, expiredCallback, unk_67;
    u8 matrixCallback, unk_69, unk_6A, unk_6B;
    void *owner;
    u8 actorKey, unk_71;
    s16 fadeTime, fadeRate;
    u8 unk_76[2];
    s32 soundHandle;
} HeadPartParams;

void actor_matrix_decompose(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void *model_effect_create(void *, s32, s32, s32, u8, s32);
void *model_effect_create_with_params(void *, s32, s32, s32, s32, u8, s32);

void head_burst_create_profile_3_5_6(Actor *owner, f32 *origin, u8 addExtra, void *ground, u8 eventKey, s32 group) {
    u8 index;
    Vec3f position;

    index = random_u32() % 6U;
    {
        HeadPartParams burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.groundOffset = 1.0f;
        burst.bounce = 1.0f;
        burst.xzScale = burst.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        burst.rotation.x = 0.0f;
        burst.rotation.y = 0.0f;
        burst.rotation.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.rotationSpeed.x = 0.0f;
        burst.rotationSpeed.y = 0.0f;
        burst.rotationSpeed.z = 0.0f;
        burst.gravity = 0.0f;
        burst.flags = 0x101900;
        burst.timer = 100;
        burst.callbackSet = 5;
        burst.visibility = 0;
        burst.alpha = 0xFF;
        burst.updateCallback = 0;
        burst.updateCallback2 = 0;
        burst.groundCallback = 0;
        burst.unk_64 = 0;
        burst.wallCallback = 0;
        burst.expiredCallback = 0;
        burst.unk_67 = 0;
        burst.matrixCallback = 5;
        burst.unk_6A = 1;
        burst.owner = owner;
        burst.actorKey = owner->unique_id;
        burst.fadeTime = 0xC;
        burst.fadeRate = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (!(gSoldierHeadPartMasks[index] & mask)) {
                continue;
            }
            burst.modelIndex = gSoldierHeadAttachedModels[i];
            result = model_effect_create(&burst, 3, 0xFF, 1, eventKey, group);
            if (result != NULL) {
                memcpy((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    fragment_small_bits_burst((s32)origin, eventKey, group);
    {
        f32 first[3];
        f32 second[3];
        HeadPartParams packet;
        u8 j;
        u8 bit;
        HeadPartParams spray;
        u32 yaw;
        u32 pitch;

        actor_matrix_decompose((s32)&owner->jointMatrices[0xC], (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.groundOffset = 1.0f;
        packet.bounce = 0.64900005f;
        packet.xzScale = packet.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        packet.rotation = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.rotationSpeed.y = 0.0f;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.unk_6A = 1;
        packet.owner = owner;
        packet.actorKey = owner->unique_id;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        packet.flags = 0x1039E9;
        packet.updateCallback = 0xD;
        packet.matrixCallback = 2;
        packet.groundCallback = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(gSoldierHeadPartMasks[index] & bit)) {
                packet.modelIndex = gSoldierHeadFlyingModels[j];
                matrix_transform_offset(&gSoldierHeadPartOffsets[j].x, &packet.position.x,
                                        (s32)&owner->jointMatrices[0xC]);
                yaw = random_u32();
                pitch = random_u32();
                math_spherical_to_vector((u8)yaw, (s16)(pitch % 35U - 0x54), random_fraction() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.rotationSpeed.x = random_fraction() * 30.746002f + -15.373001f;
                packet.rotationSpeed.z = random_fraction() * 30.746002f + -15.373001f;
                packet.gravity = random_fraction() * 0.208f + -0.708f;
                packet.timer = random_u32() % 101U + 60;
                model_effect_create_with_params(&packet, 3, 0xFF, (s32)ground, 0, eventKey, group);
            }
        }
        if (addExtra == 0) {
            return;
        }
        spray.groundOffset = 1.0f;
        spray.bounce = 0.64900005f;
        spray.xzScale = spray.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        spray.rotation = position;
        spray.scale.x = 1.0f;
        spray.scale.y = 1.0f;
        spray.scale.z = 1.0f;
        spray.rotationSpeed.y = 0.0f;
        spray.callbackSet = 0;
        spray.visibility = 0;
        spray.alpha = 0xFF;
        spray.updateCallback2 = 0;
        spray.unk_64 = 0;
        spray.wallCallback = 0;
        spray.expiredCallback = 0;
        spray.unk_67 = 0;
        spray.unk_6A = 1;
        spray.owner = owner;
        spray.actorKey = owner->unique_id;
        spray.fadeTime = 0xC;
        spray.fadeRate = 0x15;
        spray.flags = 0x1039E9;
        spray.updateCallback = 0xD;
        spray.matrixCallback = 2;
        spray.groundCallback = 0xB;
        spray.modelIndex = 0x48;
        matrix_transform_offset(&gSoldierHeadExtraOffset.x, &spray.position.x, (s32)&owner->jointMatrices[0xC]);
        yaw = random_u32();
        pitch = random_u32();
        math_spherical_to_vector((u8)yaw, (s16)(pitch % 16U - 0x3C), random_fraction() * 7.1499996f + 10.889999f,
                      &spray.velocity);
        spray.rotationSpeed.x = random_fraction() * 48.158f + -24.079f;
        spray.rotationSpeed.z = random_fraction() * 48.158f + -24.079f;
        spray.gravity = random_fraction() * 0.323f + -1.4210001f;
        spray.timer = random_u32() % 61U + 100;
        model_effect_create_with_params(&spray, 3, 0xFF, (s32)ground, 0, eventKey, group);
    }
}

s32 head_part_land(ModelEffect *effect, s32 previousX, s32 previousY,
                   s32 previousZ, f32 groundHeight, s32 triangle) {
    Vec3f position;
    f32 bounce;
    u32 random;
    f32 randomScale;
    s32 mode;

    bounce = effect->bounce;
    effect->position.y = effect->groundOffset + groundHeight;
    effect->velocity.x *= bounce;
    effect->velocity.y *= -bounce;
    effect->velocity.z *= bounce;
    effect->rotationSpeed.x *= bounce;
    effect->rotationSpeed.y *= bounce;
    effect->rotationSpeed.z *= bounce;
    if (fabsf(effect->velocity.y) < 4.0f) {
        effect->velocity.x = 0.0f;
        effect->flags &= ~0x69;
        effect->velocity.y = 0.0f;
        effect->velocity.z = 0.0f;
        effect->rotationSpeed.x = 0.0f;
        effect->rotationSpeed.y = 0.0f;
        effect->rotationSpeed.z = 0.0f;
        effect->gravity = 0.0f;
    }
    if (effect->scale.y != 2.0f) {
        position.x = effect->position.x;
        position.y = groundHeight;
        position.z = effect->position.z;
        if (effect->scale.y) {
            mode = 1;
        } else {
            mode = 0;
        }
        randomScale = random_fraction();
        random = random_u32();
        liquid_splat_create((u8)mode,
            ((randomScale * 27.6f) + 19.7f) *
                ((effect->xzScale + effect->yScale) * 0.5f),
            (random % 101U) + 100, (void *)triangle, &position.x,
            (random_u32() % 144U) + 80, 1, 1, 0, effect->eventKey, effect->link.group);
    }
    return 1;
}

s32 stuffing_sprite_create(f32 *, Vec3f *, f32, f32, u8, s16, f32, u8, void *, u8, s32);

void head_burst_create_profile_2_15(Actor *owner, f32 *origin, f32 scaleFactor, void *ground, u8 eventKey, s32 group) {
    u8 index;
    Vec3f position;

    index = random_u32() & 3;
    {
        HeadPartParams burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.groundOffset = 1.0f;
        burst.bounce = 1.0f;
        burst.xzScale = burst.yScale = (owner->xz_scale + owner->y_scale) * 0.5f * scaleFactor;
        burst.rotation.x = 0.0f;
        burst.rotation.y = 0.0f;
        burst.rotation.z = 0.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.rotationSpeed.x = 0.0f;
        burst.rotationSpeed.y = 0.0f;
        burst.rotationSpeed.z = 0.0f;
        burst.gravity = 0.0f;
        burst.flags = 0x101900;
        burst.timer = 0x64;
        burst.callbackSet = 5;
        burst.visibility = 0;
        burst.alpha = 0xFF;
        burst.updateCallback = 0;
        burst.updateCallback2 = 0;
        burst.groundCallback = 0;
        burst.unk_64 = 0;
        burst.wallCallback = 0;
        burst.expiredCallback = 0;
        burst.unk_67 = 0;
        burst.matrixCallback = 5;
        burst.unk_6A = 1;
        burst.owner = owner;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.actorKey = owner->unique_id;
        burst.fadeTime = 0xC;
        burst.fadeRate = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (gTedizHeadPartMasks[index] & mask) {
                burst.modelIndex = gTedizHeadAttachedModels[i];
                result = model_effect_create(&burst, 3, 0xFF, 1, eventKey, group);
                if (result != NULL) {
                    memcpy((u8 *)(result + 1), tag, 1);
                }
            }
        }
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    {
        s32 count;

        count = (random_u32() & 3) + 5;
        while (count > 0) {
            Vec3f direction;

            math_spherical_to_vector(random_u32() & 0xFF, random_u32() % 71U - 0x3C, random_fraction() * 6.0f + 6.0f,
                          &direction);
            stuffing_sprite_create(origin, &direction, random_fraction() * 0.117000006f + -0.19700001f, 0.950865f,
                          random_u32() % 66U + 0xBE, random_u32() % 45U + 0x2C, random_fraction() * 20.0f + 50.0f,
                          0, ground, eventKey, group);
            count--;
        }
    }
    {
        f32 first[3];
        f32 second[3];
        HeadPartParams packet;
        u8 j;
        u8 bit;

        actor_matrix_decompose((s32)&owner->jointMatrices[0xC], (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.groundOffset = 1.0f;
        packet.bounce = 0.64900005f;
        packet.xzScale = packet.yScale = (owner->xz_scale + owner->y_scale) * 0.5f * scaleFactor;
        packet.rotation = position;
        packet.rotationSpeed.y = 0.0f;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.unk_6A = 1;
        packet.owner = owner;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.actorKey = owner->unique_id;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        packet.flags = 0x1039E9;
        packet.updateCallback = 0xD;
        packet.matrixCallback = 2;
        packet.groundCallback = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(gTedizHeadPartMasks[index] & bit)) {
                packet.modelIndex = gTedizHeadFlyingModels[j];
                matrix_transform_offset(&gTedizHeadPartOffsets[j].x, &packet.position.x,
                                        (s32)&owner->jointMatrices[0xC]);
                math_spherical_to_vector(random_u32() & 0xFF, random_u32() % 35U - 0x54, random_fraction() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.rotationSpeed.x = random_fraction() * 30.746002f + -15.373001f;
                packet.rotationSpeed.z = random_fraction() * 30.746002f + -15.373001f;
                packet.gravity = random_fraction() * 0.208f + -0.708f;
                packet.timer = random_u32() % 101U + 60;
                model_effect_create_with_params(&packet, 3, 0xFF, (s32)ground, 0, eventKey, group);
            }
        }
    }
}

void head_burst_create_profile_1_12_13(Actor *owner, f32 *origin, void *ground, u8 eventKey, s32 group) {
    u8 index;
    Vec3f position;

    index = random_u32() % 3U;
    {
        HeadPartParams burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.groundOffset = 1.0f;
        burst.bounce = 1.0f;
        burst.xzScale = burst.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        burst.rotation.x = 0.0f;
        burst.rotation.y = 0.0f;
        burst.rotation.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.rotationSpeed.x = 0.0f;
        burst.rotationSpeed.y = 0.0f;
        burst.rotationSpeed.z = 0.0f;
        burst.gravity = 0.0f;
        burst.flags = 0x101900;
        burst.timer = 0x190;
        burst.callbackSet = 5;
        burst.visibility = 0;
        burst.alpha = 0xFF;
        burst.updateCallback = 0;
        burst.updateCallback2 = 0;
        burst.groundCallback = 0;
        burst.unk_64 = 0;
        burst.wallCallback = 0;
        burst.expiredCallback = 0;
        burst.unk_67 = 0;
        burst.matrixCallback = 5;
        burst.unk_6A = 1;
        burst.owner = owner;
        burst.actorKey = owner->unique_id;
        burst.fadeTime = 0xC;
        burst.fadeRate = 0x15;
        for (i = 0, mask = 1; i < 3; i++, mask <<= 1) {
            if (!(gWeaselRockHeadPartMasks[index] & mask)) {
                continue;
            }
            burst.modelIndex = gWeaselRockHeadAttachedModels[i];
            result = model_effect_create(&burst, 3, 0xFF, 1, eventKey, group);
            if (result != NULL) {
                memcpy((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    fragment_small_bits_burst((s32)origin, eventKey, group);
    {
        f32 first[3];
        f32 second[3];
        HeadPartParams packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        actor_matrix_decompose((s32)&owner->jointMatrices[0xC], (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.groundOffset = 1.0f;
        packet.bounce = 0.64900005f;
        packet.xzScale = packet.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        packet.rotation = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.rotationSpeed.y = 0.0f;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.unk_6A = 1;
        packet.owner = owner;
        packet.actorKey = owner->unique_id;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        packet.flags = 0x1039E9;
        packet.updateCallback = 0xD;
        packet.matrixCallback = 2;
        packet.groundCallback = 9;
        for (j = 0, bit = 1; j < 3; j++, bit <<= 1) {
            if (!(gWeaselRockHeadPartMasks[index] & bit)) {
                packet.modelIndex = gWeaselRockHeadFlyingModels[j];
                matrix_transform_offset(&gWeaselRockHeadPartOffsets[j].x, &packet.position.x,
                                        (s32)&owner->jointMatrices[0xC]);
                yaw = random_u32();
                pitch = random_u32();
                math_spherical_to_vector((u8)yaw, (s16)(pitch % 35U - 0x54), random_fraction() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.rotationSpeed.x = random_fraction() * 30.746002f + -15.373001f;
                packet.rotationSpeed.z = random_fraction() * 30.746002f + -15.373001f;
                packet.gravity = random_fraction() * 0.208f + -0.708f;
                packet.timer = random_u32() % 101U + 60;
                model_effect_create_with_params(&packet, 3, 0xFF, (s32)ground, 0, eventKey, group);
            }
        }
    }
}

typedef struct FragmentBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, spinRange, chance;
    u8 groundCallback;
    u8 unk_41[3];
} FragmentBurst;

typedef struct FragmentPayload {
    s32 eventsLeft;                // events 0x45 left, counted down by fragment_model_event
    u16 texture;
    u8 segment, unk_7;
    s32 minUsers;
} FragmentPayload;

void model_effect_send_event(s32, u8);
void model_effect_emit_each(FragmentBurst *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, void *, f32,
                            u8, u8, u8, s32);

void actor_emit_fragments(Vec3f *position, const s32 *models, const f32 *scales, s32 modelCount,
                          f32 meanScale, u8 profile, u8 groundCallback, u8 *actor, void *ground,
                          u8 eventKey, s32 group) {
    FragmentBurst descriptor;
    FragmentPayload header;
    s32 drawCallback;

    descriptor.countBase = 0x28;
    descriptor.countRange = 0;
    descriptor.position = *position;
    descriptor.sizeBase = 1 * meanScale;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.lifeBase = 0x1E0;
    descriptor.lifeRange = 0xF0;
    descriptor.groundCallback = groundCallback;
    descriptor.sizeRange = 0 * meanScale;
    header.eventsLeft = 4;
    drawCallback = -1;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0xC;
    descriptor.speedRange = 5.0f;
    descriptor.chance = 1.0f;
    descriptor.speedBase = 13.0f;
    descriptor.gravityBase = -1.0070001f;
    descriptor.gravityRange = 0.252f;
    descriptor.spinRange = 16.102001f;
    if (profile != 1) {
        if (profile != 0xD) {
            if (profile == 0x13 && gLevel == LEVEL_W3_HAUNTED_HOUSE) {
                descriptor.chance = 0.0f;
            }
        } else {
            descriptor.pitchBase = -0x2E;
            descriptor.pitchRange = 0x14;
            descriptor.speedBase = 15.0f;
            descriptor.speedRange = 8.0f;
            descriptor.gravityBase = -1.2620001f;
            descriptor.gravityRange = 0.49f;
            descriptor.spinRange = 12.911f;
        }
    } else {
        FragmentTeamTextures lookup;
        u8 team;

        lookup = gWeaselFragmentTeamTextures;
        team = actor[0x128];
        if (team >= 4) {
            team = 3;
        }
        header.texture = lookup.values[team];
        header.segment = 6;
        header.minUsers = 3;
        drawCallback = 1;
    }
    {
        s32 multiplayer;

        if (gMultiplayer != 0) {
            multiplayer = 1;
        } else {
            multiplayer = 0;
        }
        model_effect_emit_each(&descriptor, models, scales, modelCount, &header, 0xC,
                      6, 1, drawCallback, ground, 5.0f, 1, multiplayer, eventKey, group);
    }
    model_effect_send_event(0, 0x45);
}

typedef struct {
    s32 countBase;
    s32 countRange;
    Vec3i position;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
} LargeBitBurst;

void model_effect_emit(void *, const void *, const void *, u32, f32, u8, u8, s32);

void fragment_large_bits_burst(Vec3i *origin, u8 eventKey, s32 group) {
    LargeBitBurst config;

    config.countBase = 8;
    config.countRange = 4;
    config.position = *origin;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x37;
    config.pitchRange = 0x20;
    config.lifeBase = 0x28;
    config.lifeRange = 0x14;
    config.sizeBase = 0.07f;
    config.sizeRange = 0.07f;
    config.speedBase = 10.0f;
    config.speedRange = 9.0f;
    config.gravityBase = -1.0040001f;
    config.gravityRange = 0.254f;
    config.spinRange = 23.446001f;
    model_effect_emit(&config, gLargeBitModels, gLargeBitScales, 1, 0.0f, 1,
                  (s32)eventKey, group);
}
void head_burst_create_profile_4(Actor *owner, f32 *origin, void *ground, u8 eventKey, s32 group) {
    fragment_small_bits_burst((s32)origin, eventKey, group);
    // RULE-EXCEPTION: return-only guard, the reference tests jointMatrices at 0x1513A5CC/0x1513A5D0 (lw, beqz) with an empty branch
    if (owner->jointMatrices == NULL) {
        return;
    }
    // RULE-EXCEPTION: test of twin head_burst_create_profile_3_5_6 (ruling of 2026-12-25): the ROM shows no test here,
    // but it runs the same guard pair in the twin (0x1513909C-0x151390AC). It changes the
    // argument homing and reloads before 0x1513A5C4; without it 789; `owner == NULL` also scores 0.
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
}

typedef struct {
    s32 countBase;
    s32 countRange;
    Vec3i position;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
} SmallBitBurst;

void model_effect_emit(void *, const void *, const void *, u32, f32, u8, u8, s32);

void fragment_small_bits_burst(s32 origin, u8 eventKey, s32 group) {
    SmallBitBurst config;

    config.countBase = 7;
    config.countRange = 7;
    config.position = *(Vec3i *)origin;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x32;
    config.pitchRange = 0x1B;
    config.speedBase = 4.0f;
    config.speedRange = 4.0f;
    config.lifeBase = 0x19;
    config.lifeRange = 0x28;
    config.sizeBase = 0.0201f;
    config.sizeRange = 0.0201f;
    config.gravityBase = -0.43f;
    config.gravityRange = 0.272f;
    config.spinRange = 20.187f;
    model_effect_emit(&config, gSmallBitModels, gSmallBitScales, 2, 0.0f, 1,
                  eventKey, group);
}

void head_burst_create_profile_0_7(Actor *owner, f32 *origin, void *ground, u8 eventKey, s32 group) {
    u8 index;
    Vec3f position;

    index = random_u32() % 6U;
    {
        HeadPartParams burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.groundOffset = 1.0f;
        burst.bounce = 1.0f;
        burst.xzScale = burst.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        burst.rotation.x = 0.0f;
        burst.rotation.y = 0.0f;
        burst.rotation.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.rotationSpeed.x = 0.0f;
        burst.rotationSpeed.y = 0.0f;
        burst.rotationSpeed.z = 0.0f;
        burst.gravity = 0.0f;
        burst.flags = 0x101900;
        burst.timer = 0x64;
        burst.callbackSet = 5;
        burst.visibility = 0;
        burst.alpha = 0xFF;
        burst.updateCallback = 0;
        burst.updateCallback2 = 0;
        burst.groundCallback = 0;
        burst.unk_64 = 0;
        burst.wallCallback = 0;
        burst.expiredCallback = 0;
        burst.unk_67 = 0;
        burst.matrixCallback = 5;
        burst.unk_6A = 1;
        burst.owner = owner;
        burst.actorKey = owner->unique_id;
        burst.fadeTime = 0xC;
        burst.fadeRate = 0x15;
        for (i = 0, mask = 1; i < 4; i++, mask <<= 1) {
            if (!(gConkerHeadPartMasks[index] & mask)) {
                continue;
            }
            burst.modelIndex = gConkerHeadAttachedModels[i];
            result = model_effect_create(&burst, 3, 0xFF, 1, eventKey, group);
            if (result != NULL) {
                memcpy((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    fragment_small_bits_burst((s32)origin, eventKey, group);
    {
        f32 first[3];
        f32 second[3];
        HeadPartParams packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        actor_matrix_decompose((s32)&owner->jointMatrices[0xC], (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.groundOffset = 1.0f;
        packet.bounce = 0.64900005f;
        packet.xzScale = packet.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        packet.rotation = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.rotationSpeed.y = 0.0f;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.unk_6A = 1;
        packet.owner = owner;
        packet.actorKey = owner->unique_id;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        packet.flags = 0x1039E9;
        packet.updateCallback = 0xD;
        packet.matrixCallback = 2;
        packet.groundCallback = 9;
        for (j = 0, bit = 1; j < 4; j++, bit <<= 1) {
            if (!(gConkerHeadPartMasks[index] & bit)) {
                packet.modelIndex = gConkerHeadFlyingModels[j];
                matrix_transform_offset(&gConkerHeadPartOffsets[j].x, &packet.position.x,
                                        (s32)&owner->jointMatrices[0xC]);
                yaw = random_u32();
                pitch = random_u32();
                math_spherical_to_vector((u8)yaw, (s16)(pitch % 35U - 0x54), random_fraction() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.rotationSpeed.x = random_fraction() * 30.746002f + -15.373001f;
                packet.rotationSpeed.z = random_fraction() * 30.746002f + -15.373001f;
                packet.gravity = random_fraction() * 0.208f + -0.708f;
                packet.timer = random_u32() % 101U + 60;
                model_effect_create_with_params(&packet, 3, 0xFF, (s32)ground, 0, eventKey, group);
            }
        }
    }
}

void head_burst_create_profile_8_9(Actor *owner, f32 *origin, u8 darkSuit, void *ground, u8 eventKey, s32 group) {
    u8 index;
    Vec3f position;

    index = random_u32() % 3U;
    {
        HeadPartParams burst;
        u8 tag[1];
        ModelEffect *result;
        u8 i;
        u8 mask;

        tag[0] = 0xC;
        burst.groundOffset = 1.0f;
        burst.bounce = 1.0f;
        burst.xzScale = burst.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        burst.rotation.x = 0.0f;
        burst.rotation.y = 0.0f;
        burst.rotation.z = 0.0f;
        burst.scale.x = 1.0f;
        burst.scale.y = 1.0f;
        burst.scale.z = 1.0f;
        burst.position.x = 0.0f;
        burst.position.y = 0.0f;
        burst.position.z = 0.0f;
        burst.velocity.x = 0.0f;
        burst.velocity.y = 0.0f;
        burst.velocity.z = 0.0f;
        burst.rotationSpeed.x = 0.0f;
        burst.rotationSpeed.y = 0.0f;
        burst.rotationSpeed.z = 0.0f;
        burst.gravity = 0.0f;
        burst.flags = 0x101900;
        burst.timer = 0x64;
        burst.callbackSet = 5;
        burst.visibility = 0;
        burst.alpha = 0xFF;
        burst.updateCallback = 0;
        burst.updateCallback2 = 0;
        burst.groundCallback = 0;
        burst.unk_64 = 0;
        burst.wallCallback = 0;
        burst.expiredCallback = 0;
        burst.unk_67 = 0;
        burst.matrixCallback = 5;
        burst.unk_6A = 1;
        burst.owner = owner;
        burst.actorKey = owner->unique_id;
        burst.fadeTime = 0xC;
        burst.fadeRate = 0x15;
        for (i = 0, mask = 1; i < 2; i++, mask <<= 1) {
            if (!(gZombieHeadPartMasks[index] & mask)) {
                continue;
            }
            burst.modelIndex = gZombieHeadAttachedModels[darkSuit][i];
            result = model_effect_create(&burst, 3, 0xFF, 1, eventKey, group);
            if (result != NULL) {
                memcpy((u8 *)(result + 1), tag, 1);
            }
        }
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    fragment_small_bits_burst((s32)origin, eventKey, group);
    {
        f32 first[3];
        f32 second[3];
        HeadPartParams packet;
        u32 yaw;
        u32 pitch;
        u8 j;
        u8 bit;

        actor_matrix_decompose((s32)&owner->jointMatrices[0xC], (s32)&first[0], (s32)&first[1], (s32)&first[2],
                      (s32)&position.x, (s32)&position.y, (s32)&position.z,
                      (s32)&second[0], (s32)&second[1], (s32)&second[2]);
        packet.groundOffset = 1.0f;
        packet.bounce = 0.64900005f;
        packet.xzScale = packet.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
        packet.rotation = position;
        packet.scale.x = 1.0f;
        packet.scale.y = 0.0f;
        packet.scale.z = 1.0f;
        packet.rotationSpeed.y = 0.0f;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback2 = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.unk_6A = 1;
        packet.owner = owner;
        packet.actorKey = owner->unique_id;
        packet.fadeTime = 0xC;
        packet.fadeRate = 0x15;
        packet.flags = 0x1039E9;
        packet.updateCallback = 0xD;
        packet.matrixCallback = 2;
        packet.groundCallback = 9;
        for (j = 0, bit = 1; j < 2; j++, bit <<= 1) {
            if (!(gZombieHeadPartMasks[index] & bit)) {
                packet.modelIndex = gZombieHeadFlyingModels[darkSuit][j];
                matrix_transform_offset(&gZombieHeadPartOffsets[darkSuit][j].x, &packet.position.x,
                                        (s32)&owner->jointMatrices[0xC]);
                yaw = random_u32();
                pitch = random_u32();
                math_spherical_to_vector((u8)yaw, (s16)(pitch % 35U - 0x54), random_fraction() * 6.12f + 3.0f,
                              &packet.velocity);
                packet.rotationSpeed.x = random_fraction() * 30.746002f + -15.373001f;
                packet.rotationSpeed.z = random_fraction() * 30.746002f + -15.373001f;
                packet.gravity = random_fraction() * 0.208f + -0.708f;
                packet.timer = random_u32() % 101U + 60;
                model_effect_create_with_params(&packet, 3, 0xFF, (s32)ground, 0, eventKey, group);
            }
        }
    }
}

void fragment_model_event(ModelEffect *effect, s32 event, u8 code) {
    s32 *counter = &((FragmentPayload *)(effect + 1))->eventsLeft;

    if (code == 0x45) {
        if (--*counter < 0) {
            effect->flags |= 0x80;
        }
    }
}

void head_burst_create_profile_16(Actor *owner, f32 *origin, void *ground, u8 eventKey, s32 group) {
    u8 index;
    Vec3f rotation;
    HeadPartParams spawn;
    u8 i;
    u8 mask;
    u8 bit;
    u8 tag;
    u32 yaw;
    u32 pitch;
    f32 first[3];
    f32 second[3];
    HeadPartParams drop;

    fragment_model_226_burst((Vec3i *)origin, eventKey, group);
    {
        u32 random = random_u32();

        index = random % 3;
    }
    tag = 0xC;
    spawn.groundOffset = 1.0f;
    spawn.bounce = 1.0f;
    spawn.xzScale = spawn.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
    spawn.rotation.x = 0.0f;
    spawn.rotation.y = 0.0f;
    spawn.rotation.z = 0.0f;
    spawn.scale.x = 1.0f;
    spawn.scale.y = 1.0f;
    spawn.scale.z = 1.0f;
    spawn.position.x = 0.0f;
    spawn.position.y = 0.0f;
    spawn.position.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.rotationSpeed.x = 0.0f;
    spawn.rotationSpeed.y = 0.0f;
    spawn.rotationSpeed.z = 0.0f;
    spawn.gravity = 0.0f;
    spawn.flags = 0x101900;
    spawn.timer = 100;
    spawn.callbackSet = 5;
    spawn.visibility = 0;
    spawn.alpha = 0xFF;
    spawn.updateCallback = 0;
    spawn.updateCallback2 = 0;
    spawn.groundCallback = 0;
    spawn.unk_64 = 0;
    spawn.wallCallback = 0;
    spawn.expiredCallback = 0;
    spawn.unk_67 = 0;
    spawn.matrixCallback = 5;
    spawn.unk_6A = 1;
    spawn.owner = owner;
    spawn.actorKey = owner->unique_id;
    spawn.fadeTime = 0xC;
    spawn.fadeRate = 0x15;
    for (i = 0, mask = 1; i < 2; i++, mask <<= 1) {
        if (gGreggHeadPartMasks[index] & mask) {
            ModelEffect *particle;

            spawn.modelIndex = gGreggHeadAttachedModels[i];
            particle = model_effect_create(&spawn, 3, 0xFF, 1, eventKey, group);
            if (particle != NULL) {
                memcpy((u8 *)(particle + 1), &tag, 1);
            }
        }
    }
    if (owner->jointMatrices == NULL) {
        return;
    }
    if ((owner->hiddenViews & 0xF) == 0xF) {
        return;
    }
    actor_matrix_decompose((s32)&owner->jointMatrices[0xC], (s32)&first[0], (s32)&first[1], (s32)&first[2],
                  (s32)&rotation.x, (s32)&rotation.y, (s32)&rotation.z,
                  (s32)&second[0], (s32)&second[1], (s32)&second[2]);
    drop.groundOffset = 1.0f;
    drop.bounce = 0.64900005f;
    drop.xzScale = drop.yScale = (owner->xz_scale + owner->y_scale) * 0.5f;
    drop.rotation = rotation;
    drop.scale.x = 1.0f;
    drop.scale.y = 2.0f;
    drop.scale.z = 1.0f;
    drop.rotationSpeed.y = 0.0f;
    drop.callbackSet = 0;
    drop.visibility = 0;
    drop.alpha = 0xFF;
    drop.updateCallback2 = 0;
    drop.unk_64 = 0;
    drop.wallCallback = 0;
    drop.expiredCallback = 0;
    drop.unk_67 = 0;
    drop.unk_6A = 1;
    drop.owner = owner;
    drop.actorKey = owner->unique_id;
    drop.fadeTime = 0xC;
    drop.fadeRate = 0x15;
    drop.flags = 0x1039E9;
    drop.updateCallback = 0xD;
    drop.matrixCallback = 2;
    drop.groundCallback = 9;
    for (i = 0, bit = 1; i < 2; i++, bit <<= 1) {
        if (!(gGreggHeadPartMasks[index] & bit)) {
            u32 random;

            drop.modelIndex = gGreggHeadFlyingModels[i];
            matrix_transform_offset(gGreggHeadPartOffsets[i], &drop.position.x, (s32)&owner->jointMatrices[0xC]);
            yaw = random_u32();
            pitch = random_u32();
            math_spherical_to_vector((u8)yaw, (pitch % 35U) - 0x54, (random_fraction() * 6.12f) + 3.0f, &drop.velocity);
            drop.rotationSpeed.x = (random_fraction() * 30.746002f) + -15.373001f;
            drop.rotationSpeed.z = (random_fraction() * 30.746002f) + -15.373001f;
            drop.gravity = (random_fraction() * 0.208f) + -0.708f;
            random = random_u32();
            drop.timer = (random % 101U) + 0x3C;
            model_effect_create_with_params(&drop, 3, 0xFF, (s32)ground, 0, eventKey, group);
        }
    }
}

typedef void (*BloodEmitter)(f32, f32, f32, f32, f32, f32, void *);
typedef s32 (*BloodDripCallback)(void *);
typedef void (*BloodHook)(void);
typedef void (*BloodSprayHook)(BloodSprayEffect *);

void blood_drip_emit_red_sprite(f32, f32, f32, f32, f32, f32, u8 *);
void blood_drip_emit_in_water(f32, f32, f32, s32, f32, s32, void *);
void blood_drip_emit_submerged_bubbles(f32, f32, f32, f32, f32, f32, void *);
void blood_drip_emit_bubbles_4(f32, f32, f32, f32, f32, f32, void *);
void blood_drip_emit_bubbles_5(f32, f32, f32, f32, f32, f32, void *);
void blood_drip_emit_impact_liquid(f32, f32, f32, f32, f32, f32, u8 *);
void blood_drip_emit_rising_bubble(f32, f32, f32, f32, f32, f32);
void blood_drip_emit_profile_drop(f32, f32, f32, f32, f32, f32, void *);
void blood_drip_emit_grab_drop(f32, f32, f32, f32, f32, f32, void *);
void blood_drip_emit_bite_drop(f32, f32, f32, f32, f32, f32, void *);
void blood_drip_emit_sparks(f32, f32, f32, f32, f32, f32, void *);
u8 blood_drip_update_submerged(void *);
s32 blood_drip_update_emitter_4(void *);
s32 blood_drip_update_emitter_5(void *);
void blood_drip_free_later_submerged(void *);
void blood_drip_free_later_emitter_4(u8 *);
void blood_drip_free_later_emitter_5(u8 *);
void blood_drip_free_submerged(void *);
void blood_drip_free_emitter_4(u8 *);
void blood_drip_free_emitter_5(u8 *);
void blood_trail_emit_sprite(f32, f32, f32, f32, f32, f32, u8 *);
void blood_trail_emit_bubble(f32, f32, f32, s32, s32, s32, void *);
void blood_trail_emit_black_sprite(f32, f32, f32, f32, f32, f32, void *);
void blood_trail_emit_red_sprite(f32, f32, f32, f32, f32, f32, void *);
void blood_trail_emit_drop_kind_6(f32, f32, f32, f32, f32, f32, void *);
s32 blood_trail_check_owner(void *);
s32 blood_spray_update_with_sound(void *);
s32 blood_spray_restart_phase(u8 *);
s32 blood_spray_update_constant_power(u8 *);
s32 blood_spray_update_smoke(u8 *);
s32 blood_spray_update_random_low_power(void *);
void blood_spray_emit_cloud(Vec3f *, Vec3f *, s32, s32, f32, void *);
void blood_spray_emit_axis_mist(f32 *, f32 *, s32, s32, s32, u8 *);
void blood_spray_emit_bubble(Vec3f *, Vec3f *, s32, s32, f32, void *);
void blood_spray_emit_pieces_when_moving(Vec3f *, Vec3f *, s32, s32, f32, void *);
void blood_spray_emit_smoke(Vec3f *, Vec3f *, s32, s32, f32, void *);
void blood_spray_emit_drop_kind_1(void *, void *, void *, void *, f32, u8 *);
void blood_spray_emit_mist(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32, void *);
void blood_spray_emit_drop_random_size(void *, void *, void *, void *, f32, u8 *);
f32 blood_spray_power_cosine(u8 *);
f32 blood_spray_power_sine(void *);
f32 blood_spray_power_growing(void *);
s32 blood_spray_check_active(void *);
void blood_spray_free_later_owned(u8 *);
void blood_spray_free_owned(u8 *);

/*
 * This unit's complete .data section, 0x80089A20-0x80089BBC plus end-of-object
 * padding to 0x80089BC0: 20 pointers to id lists in .rodata, the
 * particle callback tables and four kind groups. ground_spray_and_fragments also reads
 * gFragmentModelsByProfile.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const s32 *gFragmentModelsByProfile[] = {
    gConkerFragmentModels, gWeaselFragmentModels, gTedizFragmentModels, gSoldierFragmentModels,
    gUgaBugaFragmentModels, gBrownHatFragmentModels, gBonnetFragmentModels, gBlackOutfitFragmentModels,
    gPurpleDressZombieFragmentModels, gDarkSuitZombieFragmentModels, gRoboSpiderFragmentModels, gTntImpFragmentModels,
    gHelmetWeaselFragmentModels, gRockFragmentModels, gDecoratedSoldierFragmentModels,
        gBroadShoulderTedizFragmentModels,
    gUnrobedGreggFragmentModels, gHoodedGreggFragmentModels, gModelABFragmentModels, gModel9AFragmentModels,
};
void (*gBloodDripEmitCallbacks[])(f32, f32, f32, f32, f32, f32, void *) = {
    (BloodEmitter)blood_drip_emit_none,
    (BloodEmitter)blood_drip_emit_red_sprite,
    (BloodEmitter)blood_drip_emit_in_water,
    (BloodEmitter)blood_drip_emit_submerged_bubbles,
    (BloodEmitter)blood_drip_emit_bubbles_4,
    (BloodEmitter)blood_drip_emit_bubbles_5,
    (BloodEmitter)blood_drip_emit_impact_liquid,
    (BloodEmitter)blood_drip_emit_rising_bubble,
    (BloodEmitter)blood_drip_emit_profile_drop,
    (BloodEmitter)blood_drip_emit_grab_drop,
    (BloodEmitter)blood_drip_emit_bite_drop,
    (BloodEmitter)blood_drip_emit_sparks,
};
s32 (*gBloodDripUpdateCallbacks[])(void *) = {
    (BloodDripCallback)blood_drip_update_submerged,
    (BloodDripCallback)blood_drip_update_emitter_4,
    (BloodDripCallback)blood_drip_update_emitter_5,
};
void (*gBloodDripFreeLaterCallbacks[])(void) = {
    (BloodHook)blood_drip_free_later,
    (BloodHook)blood_drip_free_later_submerged,
    (BloodHook)blood_drip_free_later_emitter_4,
    (BloodHook)blood_drip_free_later_emitter_5,
    (BloodHook)blood_drip_free_later,
    (BloodHook)blood_drip_free_later,
    (BloodHook)blood_drip_free_later,
    (BloodHook)blood_drip_free_later,
    (BloodHook)blood_drip_free_later,
    (BloodHook)blood_drip_free_later,
};
void (*gBloodDripFreeCallbacks[])(void) = {
    (BloodHook)blood_drip_free,
    (BloodHook)blood_drip_free_submerged,
    (BloodHook)blood_drip_free_emitter_4,
    (BloodHook)blood_drip_free_emitter_5,
    (BloodHook)blood_drip_free,
    (BloodHook)blood_drip_free,
    (BloodHook)blood_drip_free,
    (BloodHook)blood_drip_free,
    (BloodHook)blood_drip_free,
    (BloodHook)blood_drip_free,
};
void (*gBloodTrailEmitCallbacks[])(f32, f32, f32, f32, f32, f32, void *) = {
    (BloodEmitter)blood_trail_emit_none,
    (BloodEmitter)blood_trail_emit_sprite,
    (BloodEmitter)blood_trail_emit_bubble,
    (BloodEmitter)blood_trail_emit_black_sprite,
    (BloodEmitter)blood_trail_emit_red_sprite,
    (BloodEmitter)blood_trail_emit_drop,
    (BloodEmitter)blood_trail_emit_drop_kind_6,
};
s32 (*gBloodTrailUpdateCallbacks[])(void *) = {
    (BloodDripCallback)blood_trail_check_owner,
};
BloodSprayCallback gBloodSprayUpdateCallbacks[] = {
    (BloodSprayCallback)blood_spray_update_full_power,
    (BloodSprayCallback)blood_spray_update_with_sound,
    (BloodSprayCallback)blood_spray_restart_phase,
    (BloodSprayCallback)blood_spray_update_constant_power,
    (BloodSprayCallback)blood_spray_update_smoke,
    (BloodSprayCallback)blood_spray_update_random_power,
    (BloodSprayCallback)blood_spray_update_random_low_power,
};
BloodSprayShape gBloodSprayEmitCallbacks[] = {
    (BloodSprayShape)blood_spray_emit_cloud,
    (BloodSprayShape)blood_spray_emit_axis_mist,
    (BloodSprayShape)blood_spray_emit_bubble,
    (BloodSprayShape)blood_spray_emit_pieces_when_moving,
    (BloodSprayShape)blood_spray_emit_smoke,
    (BloodSprayShape)blood_spray_emit_drop,
    (BloodSprayShape)blood_spray_emit_drop_kind_1,
    (BloodSprayShape)blood_spray_emit_mist,
    (BloodSprayShape)blood_spray_emit_drop_random_size,
};
BloodSprayScale gBloodSprayPowerCallbacks[] = {
    (BloodSprayScale)blood_spray_power_from_tuning,
    (BloodSprayScale)blood_spray_power_cosine,
    (BloodSprayScale)blood_spray_power_sine,
    (BloodSprayScale)blood_spray_power_growing,
};
BloodSprayCallback gBloodSprayActiveCallbacks[] = {
    (BloodSprayCallback)blood_spray_check_active,
};
BloodSprayHook gBloodSprayFreeLaterCallbacks[] = {
    (BloodSprayHook)blood_spray_free_later,
    (BloodSprayHook)blood_spray_free_later_owned,
    (BloodSprayHook)blood_spray_free_later,
    (BloodSprayHook)blood_spray_free_later,
    (BloodSprayHook)blood_spray_free_later,
    (BloodSprayHook)blood_spray_free_later,
};
BloodSprayHook gBloodSprayFreeCallbacks[] = {
    (BloodSprayHook)blood_spray_free,
    (BloodSprayHook)blood_spray_free_owned,
    (BloodSprayHook)blood_spray_free,
    (BloodSprayHook)blood_spray_free,
    (BloodSprayHook)blood_spray_free,
    (BloodSprayHook)blood_spray_free,
};
BloodScreenTexturePair gBloodScreenSplatTextures = { { 0x3A, 0x3B } };
s32 gBloodScreenOverlapEvent = 2;
BloodScreenTexturePair gBloodScreenFleckTextures = { { 0x3C, 0x3D } };
EffectTextureChoices gGrowingStainTextures = { { 0x3A, 0x3B, 0x3C, 0x3D } };

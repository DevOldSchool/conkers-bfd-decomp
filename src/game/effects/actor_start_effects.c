#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actor_start_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Two effect attachment points and, between them, the two ends of a beam.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gActorWhiteLightOffset = { 0.0f, 75.0f, 96.0f };
const Vec3f gSet60RayStartOffset = { 0.0f, 66.0f, 50.0f };
const Vec3f gSet60RayEndOffset = { 0.0f, 66.0f, 274.0f };
const Vec3f gSet60JointLightOffset = { 0.0f, 31.0f, 73.0f };

/* Reviewed attachment action selectors, distinct from bank-09 model IDs.
 * See docs/evidence/assets/naming/model_resource_role_names.md.
 */
enum {
    ACTION_SELECTOR_35 = 35,
    ACTION_SELECTOR_68 = 68
};

s32 actor_get_start_effects(Actor *actor, s32 *column, s32 *levelSlot, s32 *modelSlot) {
    u8 flags = 0;

    switch (actor->id) {
        case 94:
            *modelSlot = 0x19;
            flags |= 4;
            break;
        case 154:
            *modelSlot = 0x18;
            flags |= 4;
            break;
        case 16:
        case 46:
            *modelSlot = 0x17;
            flags |= 4;
            break;
        case 127:
            *modelSlot = 0x16;
            flags |= 4;
            break;
        case 153:
            *modelSlot = 0x15;
            flags |= 4;
            break;
        case 137:
        case 186:
            *modelSlot = 0x14;
            flags |= 4;
            break;
        case 173:
            *modelSlot = 0x11;
            flags |= 4;
            break;
        case 134:
            *modelSlot = 0x12;
            flags |= 4;
            break;
        case 82:
            *modelSlot = 0x13;
            flags |= 4;
            break;
        case 95:
            *modelSlot = 0x1B;
            flags |= 4;
            break;
        case 107:
            *modelSlot = 0x10;
            flags |= 4;
            break;
        case 148:
            *modelSlot = 0xE;
            flags |= 4;
            break;
        case 37:
            *modelSlot = 0x1A;
            flags |= 4;
            break;
        case 146:
            *modelSlot = 0xF;
            flags |= 4;
            break;
        case 159:
        case 160:
            *modelSlot = 0xD;
            flags |= 4;
            break;
        case 147:
            *modelSlot = 0xC;
            flags |= 4;
            break;
        case 141:
            *modelSlot = 0xB;
            flags |= 4;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 150:
            *modelSlot = 0;
            flags |= 4;
            break;
        case 8:
            *modelSlot = 2;
            flags |= 4;
            break;
        case 10:
            *modelSlot = 3;
            flags |= 4;
            break;
        case 41:
        case 42:
            *modelSlot = 4;
            flags |= 4;
            break;
        case 83:
            *modelSlot = 5;
            flags |= 4;
            break;
        case 119:
            *modelSlot = 6;
            flags |= 4;
            break;
        case 71:
            *modelSlot = 7;
            flags |= 4;
            break;
        case 40:
            *modelSlot = 8;
            flags |= 4;
            break;
        case 123:
            *modelSlot = 9;
            flags |= 4;
            break;
        case 18:
            *modelSlot = 0xA;
            flags |= 4;
            break;
    }
    switch (gLevel) {
        case LEVEL_WMP_BEACH:
            *levelSlot = 0x15;
            flags |= 2;
            if (actor->id == 0x9C || actor->id == 0x9D) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_FRONTEND:
            *levelSlot = 0x14;
            flags |= 2;
            if (actor->unique_id == 9) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_BULL_PADDOCK:
            *levelSlot = 0x10;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_POO_CABIN:
            *levelSlot = 0x11;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_WARBOSS:
            *levelSlot = 0xF;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_LAB:
            *levelSlot = 0x12;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_POO_BOSS:
            *levelSlot = 0x13;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_TANKTUNNEL:
            *levelSlot = 0xE;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_LIFTTUNNEL:
            *levelSlot = 0xA;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_FLAMETUNNEL:
            *levelSlot = 0xB;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_MACHINEGUNNEST:
            *levelSlot = 0xC;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_CANYON:
            *levelSlot = 0xD;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_TANK_FACTORY:
            *levelSlot = 7;
            flags |= 2;
            switch (actor->unique_id) {
                case 8:
                    *column = 0;
                    flags |= 1;
                    break;
                case 1:
                    *column = 1;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_W2_OUTSIDE_MOLEHOLE:
            *levelSlot = 6;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DOG_FISH:
            *levelSlot = 5;
            flags |= 2;
            if (actor->unique_id == 0x10) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_BARN_OUTSIDE:
            *levelSlot = 3;
            flags |= 2;
            break;
        case LEVEL_W1_BRONTO_CAVERN:
            *levelSlot = 0;
            flags |= 2;
            switch (actor->unique_id) {
                case 9:
                    *column = 0;
                    flags |= 1;
                    break;
                case 7:
                    *column = 1;
                    flags |= 1;
                    break;
                case 14:
                case 15:
                case 23:
                case 25:
                    *column = 2;
                    flags |= 1;
                    break;
                case 13:
                    *column = 3;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_W2_BOILERROOM:
            *levelSlot = 1;
            flags |= 2;
            switch (actor->unique_id) {
                case 6:
                    *column = 0;
                    flags |= 1;
                    break;
                case 7:
                    *column = 1;
                    flags |= 1;
                    break;
                case 8:
                    *column = 2;
                    flags |= 1;
                    break;
                case 9:
                    *column = 3;
                    flags |= 1;
                    break;
                case 10:
                    *column = 4;
                    flags |= 1;
                    break;
                case 11:
                    *column = 5;
                    flags |= 1;
                    break;
                case 12:
                    *column = 6;
                    flags |= 1;
                    break;
                case 13:
                    *column = 7;
                    flags |= 1;
                    break;
                case 15:
                    *column = 8;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_THE_WINDMILL:
            *levelSlot = 2;
            flags |= 2;
            break;
        case LEVEL_W1_BARN_ARENA:
            *levelSlot = 4;
            flags |= 2;
            if (actor->unique_id == 6) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DINO_ARENA:
            *levelSlot = 8;
            flags |= 2;
            if (actor->unique_id == 0x10) {
                *column = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DOG_FISH_NURSERY_PART1:
            *levelSlot = 9;
            flags |= 2;
            if (actor->unique_id == 1) {
                *column = 0;
                flags |= 1;
            }
            break;
    }
    return flags;
}
void *action_marker_find(s32);
s32 actor_get_start_effects(Actor *, s32 *, s32 *, s32 *);

s32 actor_create_start_effects(Actor *actor) {
    s32 column;
    s32 levelSlot;
    s32 modelSlot;
    u8 mask;
    void *marker;
    s32 result;
    s32 actorIndex;

    column = -1;
    levelSlot = -1;
    modelSlot = -1;
    if (actor->attachedEffects != 0) {
        return 0;
    }
    actorIndex = ((s32)actor - (s32)gActors) / 0x32C;
    do {
        marker = action_marker_find(actorIndex);
        if (marker != 0) {
            effect_destroy(marker);
        }
    } while (marker != 0);
    if (actorIndex == 0 && gMultiplayer == 0) {
        action_marker_create(actorIndex, 0xFF);
    }
    gActorStartEffectCallbacks[23](actor);
    result = actor_get_start_effects(actor, &column, &levelSlot, &modelSlot);
    mask = result;
    if (result == 0) {
        return 0;
    }
    if (mask & 4) {
        if (gActorStartEffectsByModel[modelSlot] != 0) {
            gActorStartEffectCallbacks[gActorStartEffectsByModel[modelSlot]](actor);
        }
    }
    if (mask & 2) {
        if (gActorStartEffectLevelDefaults[levelSlot] != 0) {
            gActorStartEffectCallbacks[gActorStartEffectLevelDefaults[levelSlot]](actor);
        }
    }
    if ((mask & 2) && (mask & 1)) {
        if (gActorStartEffectCallbacks[gActorStartEffectsByLevel[levelSlot][column]] != 0) {
            gActorStartEffectCallbacks[gActorStartEffectsByLevel[levelSlot][column]](actor);
        }
    }
    return 1;
}
s32 actor_destroy_attached_effects(Actor *actor) {
    AttachedEffect *node;
    AttachedEffect *next;
    s16 sentinel;
    const s16 (**entries)[4];

    sentinel = -1;
    node = actor->attachedEffects;
    if (node != 0) {
        entries = gAttachedEffectKinds;
        do {
            next = node->next;

            if (sentinel != (*entries[node->kind])[1]) {
                gAttachedEffectDestroyCallbacks[(*entries[node->kind])[1]]((s32)node->object);
            }
            effect_destroy(node);
            node = next;
        } while (node != 0);
    }
    return 1;
}
s32 attached_effect_kind_includes(s16, s16);

s32 actor_control_attached_effects(Actor *actor, s16 kind, s32 command, s32 value) {
    s32 result;
    AttachedEffect *node;

    result = 0;
    node = actor->attachedEffects;
    while (node != 0) {
        if (kind == node->kind ||
            attached_effect_kind_includes((*gAttachedEffectKinds[kind])[2], node->kind) != 0) {
            if ((*gAttachedEffectKinds[node->kind])[0] != -1) {
                result = gAttachedEffectControlCallbacks[(*gAttachedEffectKinds[node->kind])[0]]((s32)node->object,
                    command, value) != 0 ? 1 : 0;
            }
        }
        node = node->next;
    }
    return result;
}
s32 attached_effect_kind_includes(s16 kind, s16 wanted) {
    if (kind == -1) {
        return 0;
    }
    if (kind == wanted) {
        return 1;
    }
    if (attached_effect_kind_includes((*gAttachedEffectKinds[kind])[3], wanted) != 0) {
        return 1;
    }
    if (attached_effect_kind_includes((*gAttachedEffectKinds[kind])[2], wanted) != 0) {
        return 1;
    }
    return 0;
}
void *memcpy(void *, const void *, u32);
s32 tether_line_create(f32 *, s32);

typedef struct {
    void *actor;
    u8 actorKey;
    s8 joint;
    u8 unk_06[2];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
} TetherLineJointParams;

typedef struct {
    f32 anchorX;
    f32 anchorY;
    f32 anchorZ;
    f32 endpointX;
    f32 endpointY;
    f32 endpointZ;
    s8 updateCallback;
    u8 unk_19[3];
    f32 textureScale;
    s8 callbackSet;
    u8 unk_21[3];
} TetherLineParams;

void actor_start_effect_tether_line(Actor *actor) {
    TetherLineParams params;
    s32 line;
    TetherLineJointParams attachment;

    attachment.actor = actor;
    attachment.actorKey = actor->unique_id;
    attachment.joint = 6;
    params.updateCallback = 1;
    attachment.offsetX = 0.0f;
    attachment.offsetY = -180.0f;
    attachment.offsetZ = 77.0f;
    params.anchorX = -477.0f;
    params.anchorY = -2015.0f;
    params.anchorZ = 2244.0f;
    params.endpointX = actor->x_position;
    params.endpointY = actor->y_position;
    params.endpointZ = actor->z_position;
    params.callbackSet = 1;
    params.textureScale = 0.32f;
    line = tether_line_create(&params.anchorX, 0x14);
    if (line != 0) {
        memcpy((void *)(line + 0xC8), (void *)&attachment.actor, 0x14);
        actor_attach_effect(line, (s32)actor, 0x15);
    }
}
/* Raw US callees establish pointer arguments and the stack byte parameters. */
s32 flare_beam_create_on_joint(BeamEffectParams *, void *, void *, u8, u8, u8, u8);
PointLight *point_light_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void actor_start_effect_red_flare_beams(Actor *actor) {
    FlareBeamState flare;
    BeamEffectParams beam;
    JointFlareAttachment attachment;
    s32 allocated;

    beam.texture = 3;
    beam.frame = 0;
    beam.frameSpeed = 0;
    beam.flags = 0x12012;
    beam.timer = 0;
    beam.intensity = 0xFF;
    beam.red = 0xFF;
    beam.green = 0;
    beam.blue = 0;
    beam.colorAlpha = 0xFF;
    beam.modes = 0x401;
    beam.position.x = 0.0f;
    beam.position.y = 0.0f;
    beam.position.z = 0.0f;
    beam.unk_28.x = 0.0f;
    beam.unk_28.y = 0.0f;
    beam.unk_28.z = 0.0f;
    flare.nearWidth = 28.0f;
    flare.nearHeight = 28.0f;
    flare.nearOffset = 0.5f;
    flare.farOffset = 0.5f;
    flare.farWidth = 4.0f;
    flare.farHeight = 17.0f;
    flare.nearTint = 0.75f;
    flare.farTint = 0.25f;
    flare.falloff = 0.000001f;
    attachment.actorKey = actor->unique_id;
    attachment.target = actor;
    attachment.startOffset[0] = 0.0f;
    attachment.startOffset[1] = 0.0f;
    attachment.endOffset[0] = 0.0f;
    attachment.endOffset[1] = 0.0f;
    attachment.jointIndex = 0x2B;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.visibilityTest = 1;
    attachment.startOffset[2] = 25.0f;
    attachment.endOffset[2] = 75.0f;
    flare.size = 1.0f;
    allocated = flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U);
    actor_attach_effect(allocated, (s32)actor, 9);
    beam.texture = 3;
    beam.frame = 0;
    beam.frameSpeed = 0;
    beam.flags = 0x12012;
    beam.timer = 0;
    beam.intensity = 0xFF;
    beam.red = 0xFF;
    beam.green = 0;
    beam.blue = 0;
    beam.colorAlpha = 0xFF;
    beam.modes = 0x401;
    flare.nearWidth = 30.0f;
    flare.nearHeight = 30.0f;
    flare.farWidth = 10.0f;
    flare.nearOffset = 0.8f;
    flare.farOffset = 0.8f;
    beam.position.x = 0.0f;
    beam.position.y = 0.0f;
    beam.position.z = 0.0f;
    beam.unk_28.x = 0.0f;
    beam.unk_28.y = 0.0f;
    beam.unk_28.z = 0.0f;
    flare.nearTint = 0.6f;
    flare.farTint = 0.6f;
    flare.farHeight = 16.0f;
    flare.falloff = 0.000001f;
    attachment.actorKey = actor->unique_id;
    attachment.target = actor;
    attachment.jointIndex = 5;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.visibilityTest = 0;
    attachment.startOffset[1] = 10.0f;
    attachment.startOffset[0] = 0.0f;
    attachment.endOffset[0] = 0.0f;
    attachment.startOffset[2] = -70.0f;
    attachment.endOffset[1] = 20.0f;
    attachment.endOffset[2] = -140.0f;
    flare.size = 1.0f;
    allocated = flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U);
    actor_attach_effect(allocated, (s32)actor, 0xA);
    light_effect_create_at_joint(actor, 5, &attachment.startOffset, 2, 0x12C, 0x28, 0xFF, 0, 0, 0xFF, 0, 1, 0, 0,
                                 0xFF, 1);
}

void actor_start_effect_noop_11(s32 actor) {

}
typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    f32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
} Game179F30LargePacket;

void *memcpy(void *, const void *, u32);
u8 *actor_state_effect_create();

void actor_start_effect_state_effect_1(s32 actor) {
    Game179F30LargePacket packet;
    s32 object;

    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    packet.field_10 = 12.0f;
    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_1C = 0;
    object = (s32) actor_state_effect_create(actor, 1, sizeof(packet));
    if (object != 0) {
        memcpy((void *)(object + 0x58), &packet, sizeof(packet));
        actor_attach_effect(object, actor, 0x13);
    }
}

void actor_start_effect_state_effect_1_and_type_30(s32 actor) {
    actor_start_effect_state_effect_1(actor);
    actor_attach_effect((s32) rope_rider_create((void *) actor, 20.0f, 0), actor, 0x14);
}

typedef struct ActorStatePacket28 {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    u8 unk_10[4];
    s32 unk_14;
    s32 unk_18;
} ActorStatePacket28;

void actor_start_effect_state_28_bytes(s32 actor) {
    s32 object;
    ActorStatePacket28 packet;

    packet.unk_14 = 0;
    packet.unk_18 = 0;
    packet.unk_0 = 0;
    packet.unk_4 = 0;
    packet.unk_8 = 0;
    packet.unk_C = 0;
    object = (s32) actor_state_effect_create(actor, 1, sizeof(packet));
    if (object != 0) {
        memcpy((void *)(object + 0x58), &packet, sizeof(packet));
        actor_attach_effect(object, actor, 0x13);
    }
}

typedef struct StartEffectHiddenParts {
    u8 unk_0[0x94];
    u32 hiddenParts;
} StartEffectHiddenParts;

typedef struct ActorStatePacket8 {
    s32 unk_0;
    s32 unk_4;
} ActorStatePacket8;

void actor_start_effect_state_8_bytes(s32 actor) {
    s32 object;

    ((StartEffectHiddenParts *)actor)->hiddenParts |= 2;
    {
        ActorStatePacket8 packet;
        packet.unk_0 = 0;
        packet.unk_4 = 0;
        object = (s32) actor_state_effect_create(actor, 1, sizeof(packet));
        if (object != 0) {
            memcpy((void *)(object + 0x58), &packet, sizeof(packet));
            actor_attach_effect(object, actor, 0x13);
        }
    }
}

void actor_start_effect_state_empty(s32 actor) {
    s32 object;

    object = (s32) actor_state_effect_create(actor, 1, 0);
    if (object != 0) {
        actor_attach_effect(object, actor, 0x13);
    }
}
void actor_start_effect_noop_13(s32 actor) {

}
void actor_create_vehicle_effects();

void actor_start_effect_reins(void *actor) {
    if (gLevel == LEVEL_W1_DINO_ARENA) {
        reins_create(actor);
    }
}
void actor_start_effect_vehicle_set_16(void) {
    actor_create_vehicle_effects();
}

void actor_start_effect_white_light(void *actor) {
    light_effect_create_at_joint(actor, 2, (Vec3f *)&gActorWhiteLightOffset, 2, 0x12C, 0x28, 0xFF, 0xFF, 0xFF, 0xFF,
                                 0, -1, 0, 0, 0xFF, 1);
}

void actor_start_effect_random_sparks(void *owner) {
    actor_spark_bursts_create(owner, 0xFF, 1);
}

void actor_start_effect_ground_track(void *arg0) {
    actor_ground_track_create(arg0, 0, 0xFF, 1);
}
void actor_start_effect_hide_part_1(Actor *arg0) {
    arg0->hiddenParts |= 2;
}
void actor_start_effect_hide_parts_710(Actor *arg0) {
    arg0->hiddenParts |= 0x710;
}
void actor_request_attachment_actions_35_and_68(Actor *arg0);

void *actor_add_attachment_set(void *, s32, s32, s32);

/* Descriptive role: actor_request_attachment_actions_35_and_68.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void actor_request_attachment_actions_35_and_68(Actor *parentActor) {
    parentActor->hiddenJoints = 0x6000;
    actor_add_attachment_set(parentActor, ACTION_SELECTOR_35, 0x3F800000, 0);
    actor_add_attachment_set(parentActor, ACTION_SELECTOR_68, 0x3F800000, 0);
}
void *actor_add_attachment_set(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void actor_attach_set_23(Actor *actor) {
    ActorExtension *extension;

    extension = actor->extension;
    if (extension != 0) {
        extension->unk94 = 1;
    }
    actor_add_attachment_set(actor, 0x17, 0x3F800000, 0);
}
void actor_start_effect_w2_lifttunnel_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_flametunnel_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_machinegunnest_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_canyon_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_tank_factory_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_tanktunnel_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_warboss_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_w2_lab_attachments(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void actor_start_effect_noop_40(s32 actor) {

}
void actor_start_effect_noop_34(s32 actor) {

}
void actor_start_effect_noop_35(s32 actor) {

}

void actor_start_effect_after_padlock(void *parentActor) {
    if (gTaskDoneBits[TASK_BUNKER_PADLOCK >> 3] & (1 << (TASK_BUNKER_PADLOCK & 7))) {
        actor_request_attachment_actions_35_and_68(parentActor);
    }
}
void actor_start_effect_noop_21(s32 actor) {

}

void actor_attach_set_60_lights(Actor *actor) {
    void *effect;

    light_effect_create_ray(actor, 0xC, (void *)&gSet60RayStartOffset, (void *)&gSet60RayEndOffset, 0.008333f,
                  2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 0, 1, 1, 0xFF, 1);
    effect = actor_add_attachment_set((void *)actor, 0x3C, 0x3F800000, 0);
    if (gLevelStartKind == 0) {
        ((ActorAttachment *)effect)->unk_38 = 0x960;
    }
    effect = light_effect_create_at_joint((void *)actor, 0, (Vec3f *)&gSet60JointLightOffset, 2, 0x12C,
                           0xB, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0,
                           0xFF, 1);
    actor_attach_effect((s32)effect, (s32)actor, 0x19);
}
/* Call context: actor_find_index_by_id: unique active project prototype */

void actor_start_effect_join_actor_9(Actor *arg0) {
    arg0->parentIndexPlusOne = (s8) (actor_find_index_by_id(9U) + 1);
    arg0->unk101 = (u8)(arg0->unk101 | 0x34);
}

void actor_start_effect_orange_beam_20(Actor *actor) {
    FlareBeamState flare;
    BeamEffectParams beam;
    JointFlareAttachment attachment;

    beam.texture = 3;
    beam.frame = 0;
    beam.frameSpeed = 0;
    beam.flags = 0x12002;
    beam.timer = 0;
    beam.intensity = 0xFF;
    beam.red = 0xFF;
    beam.green = 0x8E;
    beam.blue = 0x19;
    beam.colorAlpha = 0xFF;
    beam.modes = 0x401;
    beam.position.x = 0.0f;
    beam.position.y = 0.0f;
    beam.position.z = 0.0f;
    beam.unk_28.x = 0.0f;
    beam.unk_28.y = 0.0f;
    beam.unk_28.z = 0.0f;
    flare.nearWidth = 20.0f;
    flare.nearHeight = 20.0f;
    flare.farWidth = 20.0f;
    flare.farHeight = 20.0f;
    flare.nearOffset = 0.0f;
    flare.farOffset = 0.0f;
    flare.nearTint = 0.5f;
    flare.farTint = 0.5f;
    flare.falloff = 1e-06f;
    attachment.actorKey = actor->unique_id;
    attachment.startOffset[0] = 35.0f;
    attachment.startOffset[1] = 27.0f;
    attachment.endOffset[0] = 35.0f;
    attachment.endOffset[1] = 27.0f;
    attachment.target = actor;
    attachment.jointIndex = 6;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.visibilityTest = -1;
    attachment.startOffset[2] = 59.0f;
    attachment.endOffset[2] = 559.0f;
    flare.size = 1.0f;
    actor_attach_effect(flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U), (s32)actor, 6);
    actor_point_trail_create(actor, 5, -1, 0xFF, 1);
}

void actor_start_effect_orange_beam_16(Actor *actor) {
    FlareBeamState flare;
    BeamEffectParams beam;
    JointFlareAttachment attachment;

    beam.texture = 3;
    beam.frame = 0;
    beam.frameSpeed = 0;
    beam.flags = 0x12002;
    beam.timer = 0;
    beam.intensity = 0xFF;
    beam.red = 0xFF;
    beam.green = 0x8E;
    beam.blue = 0x19;
    beam.colorAlpha = 0xFF;
    beam.modes = 0x401;
    beam.position.x = 0.0f;
    beam.position.y = 0.0f;
    beam.position.z = 0.0f;
    beam.unk_28.x = 0.0f;
    beam.unk_28.y = 0.0f;
    beam.unk_28.z = 0.0f;
    flare.nearWidth = 16.0f;
    flare.nearHeight = 16.0f;
    flare.farWidth = 16.0f;
    flare.farHeight = 16.0f;
    flare.nearOffset = 0.0f;
    flare.farOffset = 0.0f;
    flare.nearTint = 0.5f;
    flare.farTint = 0.5f;
    flare.falloff = 1e-06f;
    attachment.actorKey = actor->unique_id;
    attachment.startOffset[0] = 35.0f;
    attachment.startOffset[1] = 27.0f;
    attachment.endOffset[0] = 35.0f;
    attachment.endOffset[1] = 27.0f;
    attachment.target = actor;
    attachment.jointIndex = 6;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.visibilityTest = -1;
    attachment.startOffset[2] = 59.0f;
    attachment.endOffset[2] = 559.0f;
    flare.size = 1.0f;
    actor_attach_effect(flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U), (s32)actor, 6);
    actor_point_trail_create(actor, 5, -1, 0xFF, 1);
}

void actor_start_effect_yellow_beam(Actor *actor) {
    FlareBeamState flare;
    BeamEffectParams beam;
    JointFlareAttachment attachment;

    beam.texture = 3;
    beam.frame = 0;
    beam.frameSpeed = 0;
    beam.flags = 0x2012;
    beam.timer = 0;
    beam.intensity = 0xFF;
    beam.red = 0xFF;
    beam.green = 0xE6;
    beam.blue = 0;
    beam.colorAlpha = 0xFF;
    beam.modes = 0x401;
    beam.position.x = 0.0f;
    beam.position.y = 0.0f;
    beam.position.z = 0.0f;
    beam.unk_28.x = 0.0f;
    beam.unk_28.y = 0.0f;
    beam.unk_28.z = 0.0f;
    flare.nearWidth = 45.0f;
    flare.farHeight = 45.0f;
    flare.nearOffset = 0.5f;
    flare.farOffset = 0.5f;
    flare.farTint = 0.0f;
    flare.nearHeight = 55.0f;
    flare.farWidth = 25.0f;
    flare.nearTint = 0.9f;
    flare.falloff = 1e-06f;
    attachment.actorKey = actor->unique_id;
    attachment.startOffset[0] = 0.0f;
    attachment.startOffset[1] = 0.0f;
    attachment.endOffset[0] = 0.0f;
    attachment.endOffset[1] = 0.0f;
    attachment.target = actor;
    attachment.jointIndex = 0xC;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.visibilityTest = 2;
    attachment.startOffset[2] = 100.0f;
    attachment.endOffset[2] = 600.0f;
    flare.size = 1.0f;
    actor_attach_effect(flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 3U, 0U, 0U), (s32)actor, 7);
    {
        f32 effect_position[3];

        effect_position[0] = 0.0f;
        effect_position[1] = 0.0f;
        effect_position[2] = 150.0f;
        light_effect_create_at_joint(actor, 0xC, effect_position, 2, 0x12C, 0x28, 0xFF, 0xB5, 0, 0xFF, 0, 2, 0, 0, 0xFF, 1);
    }
}

void *joint_emitter_create_preset(Actor *, s16, s16, u8, u8, s32, const void *);

/* With -0x8000 in place of x, point lights follow the three coordinates
 * beginning at the encoded address (lights_draw_nearest, light_write_point_light). */
void actor_start_effect_boiler_light_13(void *owner) {
    s32 position;

    actor_attach_effect((s32) joint_emitter_create_preset(owner, 5, 0, 1, 0xFF, 1, "Charactereffect 0"), (s32)owner, 0xD);
    position = (s32)&((Actor *)owner)->x_position;
    actor_attach_effect((s32) point_light_create(-0x8000, position >> 16, position & 0xFFFF,
                                                 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0), (s32)owner, 0x18);
}

void actor_start_effect_boiler_light_11(void *owner) {
    s32 position;

    actor_attach_effect((s32) joint_emitter_create_preset(owner, 5, 0, 1, 0xFF, 1, "Charactereffect -1"), (s32)owner, 0xD);
    position = (s32)&((Actor *)owner)->x_position;
    actor_attach_effect((s32) point_light_create(-0x8000, position >> 16, position & 0xFFFF,
                                                 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0), (s32)owner, 0x18);
}

void actor_start_effect_boiler_light_12(void *owner) {
    s32 position;

    actor_attach_effect((s32) joint_emitter_create_preset(owner, 5, 0, 1, 0xFF, 1, "Charactereffect 1"), (s32)owner, 0xD);
    position = (s32)&((Actor *)owner)->x_position;
    actor_attach_effect((s32) point_light_create(-0x8000, position >> 16, position & 0xFFFF,
                                                 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0), (s32)owner, 0x18);
}

void actor_start_effect_emitter_5_and_light(void *owner) {
    s32 position;

    actor_attach_effect((s32) joint_emitter_create_preset(owner, 5, 0, 1, 0xFF, 1, "Charactereffect 2"), (s32)owner, 0xE);
    position = (s32)&((Actor *)owner)->x_position;
    actor_attach_effect((s32) point_light_create(-0x8000, position >> 16, position & 0xFFFF,
                                                 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0), (s32)owner, 0x18);
}

void actor_start_effect_emitter_7(void *owner) {
    void *temp_v0;

    temp_v0 = joint_emitter_create_preset(owner, 7, 0, 1, 0xFF, 1, "Charactereffect 3");
    actor_attach_effect((s32)temp_v0, (s32)owner, 0xF);
}
/* Attachment points and beam ends of the later effects.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gExpressionLightOffset = { 0.0f, 90.0f, 0.0f };
const Vec3f gExpressionFlareStart = { 0.0f, 70.0f, 0.0f };
const Vec3f gExpressionFlareEnd = { 0.0f, 120.0f, 0.0f };
const Vec3f gVehicleWhiteLightOffset = { 0.0f, 112.0f, 151.0f };
const Vec3f gVehicleRedLightOffset = { 0.0f, 74.0f, -161.0f };
const Vec3f gJoint5LightRayStart = { 52.0f, 0.0f, 80.0f };
const Vec3f gJoint5LightRayEnd = { 52.0f, 0.0f, 353.0f };
void actor_start_effect_noop_9(s32 actor) {

}

void attached_effect_destroy_object(void *arg0) {
    effect_destroy(arg0);
}

void attached_effect_destroy_joint_emitter(void *arg0) {
    joint_emitter_clear(arg0);
    effect_destroy(arg0);
}

void attached_effect_destroy_point_light(void *arg0) {
    point_light_free(arg0);
}
s32 effect_control_active(UpdatedEffect *arg0, s32 arg1, s32 arg2) {
    s32 flags;

    switch (arg1) {
    case 0:
        flags = arg0->flags;
        if (flags & 1) {
            arg0->flags = flags & ~1;
        } else {
            arg0->flags = flags | 1;
        }
        break;
    case 2:
        arg0->flags &= ~1;
        break;
    case 1:
        arg0->flags |= 1;
        break;
    default:
        return 0;
    }
    return 1;
}
s32 effect_control_active(UpdatedEffect *, s32, s32);
s32 attached_effect_control_flare_beam(s32, s32, s32);

s32 attached_effect_control_flare_beam(s32 arg0, s32 arg1, s32 arg2) {
    s32 flags;
    s32 state;
    s32 object;

    state = arg0 + 0x110;
    switch (arg1) {
        case 0:
            flags = *(s32 *)(arg0 + 0x10);
            if (flags & 1) {
                *(s32 *)(arg0 + 0x10) = flags & ~1;
                object = *(s32 *)(state + 0x44);
                if (object != 0) {
                    *(s8 *)(object + 0x30) = 0;
                }
            } else {
                *(s32 *)(arg0 + 0x10) = flags | 1;
            }
            break;
        case 2:
            *(s32 *)(arg0 + 0x10) &= ~1;
            object = *(s32 *)(state + 0x44);
            if (object != 0) {
                *(s8 *)(object + 0x30) = 0;
            }
            break;
        case 1:
            *(s32 *)(arg0 + 0x10) |= 1;
            break;
        default:
            return effect_control_active((void *)arg0, arg1, arg2);
    }
    return 1;
}
void attached_effect_control_kind_6_beam(s32 effect, s32 command, s32 value) {
    attached_effect_control_flare_beam(effect, command, value);
}
void attached_effect_control_group_active(void *effect, s32 command, s32 value) {
    effect_control_active(effect, command, value);
}
void joint_emitter_set_table(void *, u8);

s32 joint_emitter_control(JointEmitterEffect *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 3:
            if (arg0->table == 2) {
                joint_emitter_set_table(arg0, 3);
            } else {
                joint_emitter_set_table(arg0, 2);
            }
            break;
        case 4:
            joint_emitter_set_table(arg0, 3);
            break;
        case 5:
            joint_emitter_set_table(arg0, 2);
            break;
        case 6:
            if (arg0->table == 2) {
                joint_emitter_set_table(arg0, 5);
            } else {
                joint_emitter_set_table(arg0, 2);
            }
            break;
        case 7:
            joint_emitter_set_table(arg0, 5);
            break;
        case 8:
            joint_emitter_set_table(arg0, 2);
            break;
        case 9:
            if (arg0->table == 2) {
                joint_emitter_set_table(arg0, 6);
            } else {
                joint_emitter_set_table(arg0, 2);
            }
            break;
        case 10:
            joint_emitter_set_table(arg0, 6);
            break;
        case 11:
            joint_emitter_set_table(arg0, 2);
            break;
        case 12:
            joint_emitter_set_table(arg0, 2);
            break;
        default:
            return effect_control_active((UpdatedEffect *)arg0, arg1, arg2);
    }
    return 1;
}
void attached_effect_control_kind_20_active(void *effect, s32 command, s32 value) {
    effect_control_active(effect, command, value);
}
s32 attached_effect_control_success(s32 arg0, s32 arg1, s32 arg2) {
    return 1;
}
AttachedEffect *attached_effect_create(void *arg0, s16 arg1, s32 arg2) {
    AttachedEffect *effect;

    effect = effect_create(0x24, 1, arg2 + sizeof(AttachedEffect), 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->object = arg0;
    effect->next = 0;
    effect->previous = 0;
    effect->kind = arg1;
    return effect;
}
s32 actor_attach_effect(s32 arg0, s32 arg1, s16 arg2) {
    AttachedEffect *var_t0;
    s16 temp_v0_2;

    var_t0 = 0;
    if (arg0 != 0) {
        var_t0 = attached_effect_create((void *)arg0, arg2, 0);
        if (var_t0 != 0) {
            var_t0->next = ((Actor *)arg1)->attachedEffects;
            ((Actor *)arg1)->attachedEffects = var_t0;
            var_t0->previous = 0;
            if (var_t0->next != 0) {
                var_t0->next->previous = var_t0;
            }
        } else {
            temp_v0_2 = (*gAttachedEffectKinds[arg2])[1];
            if (temp_v0_2 != -1) {
                gAttachedEffectDestroyCallbacks[temp_v0_2](arg0);
            } else {
                effect_destroy((void *)arg0);
            }
        }
    }
    return (s32)var_t0;
}
s32 attached_effect_find(void *arg0, s16 arg1, void **arg2) {
    s32 var_v1;
    AttachedEffect *var_v0;
    AttachedEffect *next;

    var_v1 = 0;
    var_v0 = arg0;
    while ((var_v0 != 0) && (var_v1 == 0)) {
        next = var_v0->next;
        if (arg1 == var_v0->kind) {
            var_v1 = 1;
        } else {
            var_v0 = next;
        }
    }
    if (arg2 != 0) {
        *arg2 = var_v0;
    }
    return var_v1;
}
s32 attached_effect_find_object(void *arg0, void *arg1, void **arg2) {
    s32 var_v1;
    AttachedEffect *var_v0;
    AttachedEffect *next;

    var_v1 = 0;
    var_v0 = arg0;
    while ((var_v0 != 0) && (var_v1 == 0)) {
        next = var_v0->next;
        if (arg1 == var_v0->object) {
            var_v1 = 1;
        } else {
            var_v0 = next;
        }
    }
    if (arg2 != 0) {
        *arg2 = var_v0;
    }
    return var_v1;
}
s32 attached_effect_remove(AttachedEffect *arg0, Actor *arg1) {
    s32 sp1C;
    AttachedEffect *temp_v0;
    AttachedEffect *temp_v0_2;

    if (arg0 == arg1->attachedEffects) {
        arg1->attachedEffects = arg0->next;
    }
    temp_v0 = arg0->next;
    if (temp_v0 != 0) {
        temp_v0->previous = arg0->previous;
    }
    temp_v0_2 = arg0->previous;
    if (temp_v0_2 != 0) {
        temp_v0_2->next = arg0->next;
    }
    sp1C = (s32)arg0->object;
    effect_destroy(arg0);
    return sp1C;
}
/* Call context: attached_effect_remove: unique active project prototype */

void actor_detach_effect(void *arg0, Actor *arg1) {
    s32 temp_v0;
    AttachedEffect *var_s1;

    var_s1 = arg1->attachedEffects;
    {
        AttachedEffect *sp34 = 0;
        u8 loop_flag;
        do {
            temp_v0 = attached_effect_find_object(var_s1, arg0, (void **)&sp34);
            loop_flag = temp_v0;
            if (temp_v0 != 0) {
                var_s1 = sp34->next;
                attached_effect_remove(sp34, arg1);
            }
        } while (loop_flag != 0);
    }
}
void *actor_velocity_effect_create(void *, s32, u8, s32);

void actor_start_effect_velocity(Actor *arg0) {
    struct {
        void *field_0;
        u8 field_4;
        u8 field_5;
        s16 field_6;
    } sp20;
    void *temp_v0;

    sp20.field_0 = arg0;
    sp20.field_4 = arg0->unique_id;
    sp20.field_5 = 0;
    sp20.field_6 = 0x12C;
    temp_v0 = actor_velocity_effect_create(&sp20, 0, 0xFF, 1);
    actor_attach_effect((s32)temp_v0, (s32)arg0, 0x16);
}

typedef struct {
    f32 nearWidth;
    f32 nearHeight;
    f32 farWidth;
    f32 farHeight;
    f32 nearOffset;
    f32 farOffset;
    f32 nearTint;
    f32 farTint;
    f32 falloff;
    u8 unk_24[0x24];
    f32 size;
    u8 unk_4C[8];
    u8 alpha0;
    u8 alpha1;
    u8 alpha2;
    u8 alpha3;
    u8 callbackSet;
    u8 unk_59[3];
} ExpressionFlareShape;

typedef struct {
    Vec3f startOffset;
    Vec3f endOffset;
    void *owner;
    u8 jointIndex;
    u8 actorKey;
    u8 visibilityTest;
    u8 unk_1F;
} ExpressionFlareAttachment;

void actor_start_effect_expression_light(Actor *actor) {
    LightEffect *effect;

    effect = light_effect_create_at_joint(actor, 1, (Vec3f *)&gExpressionLightOffset, 2, 0x12C, 2, 0xFF, 0, 0, 0xFF,
                                          0, 3, 0, 0, 0xFF, 1);
    actor_attach_effect((s32)effect, (s32)actor, 0x19);
    {
        BeamEffectParams emitter;
        ExpressionFlareShape shape;
        ExpressionFlareAttachment attachment;

        emitter.texture = 0x69;
        emitter.flags = 0x04ED200A;
        emitter.timer = 0x12C;
        emitter.frame = 0;
        emitter.frameSpeed = 0;
        emitter.intensity = 0xFF;
        emitter.red = 0xFF;
        emitter.green = 0;
        emitter.blue = 0;
        emitter.colorAlpha = 0xFF;
        emitter.modes = 0x4403;
        emitter.position.x = 0.0f;
        emitter.position.y = 0.0f;
        emitter.position.z = 0.0f;
        emitter.unk_28.x = 0.0f;
        emitter.unk_28.y = 0.0f;
        emitter.unk_28.z = 0.0f;
        emitter.callbackSet = 3;
        emitter.height = 100.0f;
        emitter.width = 100.0f;
        emitter.unk_34.x = 1.0f;
        emitter.unk_34.y = 1.0f;
        emitter.unk_34.z = 1.0f;
        emitter.alpha = 0xFF;
        emitter.unk_46 = 0;
        emitter.unk_47 = 6;
        emitter.visibility = 0;
        emitter.viewMask = 0xFF;
        emitter.groundMaterial = 0;
        emitter.fadeTime = 1;
        emitter.fadeRate = 0xFF;
        shape.nearHeight = 95.0f;
        shape.nearWidth = 95.0f;
        shape.farHeight = 65.0f;
        shape.farWidth = 65.0f;
        shape.nearOffset = 0.15f;
        shape.farOffset = 0.15f;
        shape.nearTint = 0.7f;
        shape.farTint = 0.4f;
        shape.falloff = 0.000001f;
        attachment.actorKey = actor->unique_id;
        attachment.owner = actor;
        attachment.startOffset = gExpressionFlareStart;
        attachment.endOffset = gExpressionFlareEnd;
        attachment.jointIndex = 1;
        shape.alpha0 = 0;
        shape.alpha1 = 0;
        shape.alpha2 = 0;
        shape.alpha3 = 0;
        shape.size = 1.0f;
        attachment.visibilityTest = 3;
        flare_beam_create_on_joint(&emitter, &shape, &attachment, 2, 0U, 0U, 0U);
    }
}
void actor_start_effect_vehicle_set_1d(void) {
    actor_create_vehicle_effects();
}
s32 effect_control_active(UpdatedEffect *, s32, s32);

s32 light_effect_control(LightEffect *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xD:
            arg0->light->disabled = 0;
            break;
        case 0xE:
            arg0->light->disabled = 1;
            break;
        default:
            return effect_control_active((void *)arg0, arg1, arg2);
    }
    return 1;
}
void vehicle_start_engine_sound(void *);
void vehicle_create_light_ray(Actor *);
void actor_create_smoke_spray_pair(void *, s32, s32);
void *vehicle_create_mesh(Actor *, u8, s32);

void actor_create_vehicle_effects(void *actor) {
    void *effect;

    actor_ground_track_create(actor, 1, 0xFF, 1);
    actor_ground_track_create(actor, 2, 0xFF, 1);
    vehicle_start_engine_sound(actor);
    if (gMultiplayer == 0) {
        vehicle_create_light_ray(actor);
    }
    actor_create_smoke_spray_pair(actor, 0xFF, 1);
    vehicle_create_mesh(actor, 0xFF, 1);
    light_effect_create_at_joint(actor, 1, (Vec3f *)&gVehicleWhiteLightOffset, 2,
                   0x12C, 0xC, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0, 0xFF, 1);
    effect = light_effect_create_at_joint(actor, 1, (Vec3f *)&gVehicleRedLightOffset, 2,
                            0x12C, 0xF, 0xFF, 0, 0, 0xFF, 1, -1, 0, 0, 0xFF, 1);
    if (effect != 0) {
        actor_attach_effect((s32)effect, (s32)actor, 0x19);
    }
}

void actor_start_effect_ray_light(Actor *actor) {
    Vec3f start;
    Vec3f end;

    start = gJoint5LightRayStart;
    end = gJoint5LightRayEnd;
    light_effect_create_ray(actor, 5, &start, &end, 0.023502f, 2, 0x12C, 0xFF,
        0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
}
typedef struct Game179F30F3CCPacket {
    void *actor;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game179F30F3CCPacket;

void actor_start_effect_body_drops(Actor *actor) {
    Game179F30F3CCPacket packet;
    TimedEffect *temp_v0;

    packet.actor = actor;
    packet.type = actor->unique_id;
    packet.value = 0.0f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x3A, -1, 0, 0x2B, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0xC);
    }
}

void actor_start_effect_emitter_5(void *owner) {
    void *temp_v0;

    temp_v0 = joint_emitter_create_preset(owner, 5, 0, 1, 0xFF, 1, "Charactereffect frontend fire imp");
    actor_attach_effect((s32)temp_v0, (s32)owner, 0xD);
}
void actor_start_effect_point_trail_1(void *actor) {
    actor_point_trail_create(actor, 1, -1, 0xFF, 1);
}
void actor_start_effect_point_trail_2(void *actor) {
    actor_point_trail_create(actor, 2, 1, 0xFF, 1);
}
void actor_start_effect_point_trail_3(void *actor) {
    actor_point_trail_create(actor, 3, 0, 0xFF, 1);
}
void actor_start_effect_point_trail_4(void *actor) {
    actor_point_trail_create(actor, 4, -1, 0xFF, 1);
}
void actor_fuse_effect_create(u8 *, s16, u8, s32);

void actor_start_effect_fuse(void *owner) {
    actor_fuse_effect_create(owner, -1, 0xFF, 1);
}
void actor_create_underside_beam(Actor *, u8, s32);

void actor_start_effect_beam_and_arcs(void *owner) {
    actor_create_underside_beam(owner, 0xFF, 1);
    actor_create_joint_arcs(owner, 0xFF, 1);
}
typedef struct Game179F30Actor {
    u8 pad0[0x3B];
    u8 type;
} Game179F30Actor;

void *ground_sprite_emitter_create(GroundSpriteEmitterParams *, u8, s32);

void actor_start_effect_type_25(Actor *actor) {
    GroundSpriteEmitterParams packet;

    packet.source = 0;
    packet.actor = actor;
    packet.unk_4 = 0.0f;
    packet.targetId = actor->unique_id;
    packet.rate = 0.35f;
    packet.capacity = 0x14;
    packet.timer = 0x12C;
    packet.flags = 4;
    ground_sprite_emitter_create(&packet, 0xFF, 1);
}

typedef void (*ActorStartEffectCallback)(void *);
typedef void (*Game179F30Signal)(s32);
typedef s32 (*Game179F30Query)(s32, s32, s32);

void actor_start_effect_dual_lights(Actor *);
void actor_start_effect_electrified(Actor *);
void actor_start_effect_transport_spray(void *);
void actor_start_effect_target_rings(void *);
void actor_start_effect_body_drip(void *);

/*
 * This unit's complete .data section, 0x8008AA70-0x8008AC58 plus end-of-object
 * padding to 0x8008AC60: a 58-entry action table (the index lists in .rodata
 * reach 57; actor_create_start_effects calls entry 23 directly), signal and query tables,
 * 22 pointers to index lists and 28 pointers to dispatch entries, both in
 * data/game_data_800A5E60.c. cutscene_events also reads gAttachedEffectKinds.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gActorStartEffectCallbacks[])(void *) = {
    NULL,
    (ActorStartEffectCallback)actor_start_effect_orange_beam_20,
    (ActorStartEffectCallback)actor_start_effect_orange_beam_16,
    (ActorStartEffectCallback)actor_start_effect_yellow_beam,
    actor_start_effect_boiler_light_11,
    actor_start_effect_boiler_light_12,
    actor_start_effect_boiler_light_13,
    actor_start_effect_emitter_5_and_light,
    actor_start_effect_emitter_7,
    (ActorStartEffectCallback)actor_start_effect_noop_9,
    (ActorStartEffectCallback)actor_start_effect_state_effect_1_and_type_30,
    (ActorStartEffectCallback)actor_start_effect_noop_11,
    (ActorStartEffectCallback)actor_start_effect_red_flare_beams,
    (ActorStartEffectCallback)actor_start_effect_noop_13,
    (ActorStartEffectCallback)actor_start_effect_after_padlock,
    (ActorStartEffectCallback)actor_start_effect_join_actor_9,
    (ActorStartEffectCallback)actor_start_effect_tether_line,
    (ActorStartEffectCallback)actor_start_effect_state_28_bytes,
    (ActorStartEffectCallback)actor_start_effect_state_8_bytes,
    (ActorStartEffectCallback)actor_start_effect_state_empty,
    (ActorStartEffectCallback)actor_start_effect_reins,
    (ActorStartEffectCallback)actor_start_effect_noop_21,
    (ActorStartEffectCallback)actor_start_effect_vehicle_set_16,
    (ActorStartEffectCallback)actor_start_effect_velocity,
    (ActorStartEffectCallback)actor_start_effect_w2_lifttunnel_attachments,
    (ActorStartEffectCallback)actor_start_effect_w2_flametunnel_attachments,
    (ActorStartEffectCallback)actor_start_effect_w2_machinegunnest_attachments,
    (ActorStartEffectCallback)actor_start_effect_w2_canyon_attachments,
    (ActorStartEffectCallback)actor_start_effect_expression_light,
    (ActorStartEffectCallback)actor_start_effect_vehicle_set_1d,
    (ActorStartEffectCallback)actor_start_effect_dual_lights,
    (ActorStartEffectCallback)actor_start_effect_w2_tank_factory_attachments,
    (ActorStartEffectCallback)actor_start_effect_w2_tanktunnel_attachments,
    (ActorStartEffectCallback)actor_start_effect_w2_warboss_attachments,
    (ActorStartEffectCallback)actor_start_effect_noop_34,
    (ActorStartEffectCallback)actor_start_effect_noop_35,
    (ActorStartEffectCallback)actor_start_effect_ray_light,
    (ActorStartEffectCallback)actor_start_effect_w2_lab_attachments,
    (ActorStartEffectCallback)actor_start_effect_hide_part_1,
    (ActorStartEffectCallback)actor_start_effect_body_drops,
    (ActorStartEffectCallback)actor_start_effect_noop_40,
    (ActorStartEffectCallback)actor_start_effect_hide_parts_710,
    (ActorStartEffectCallback)actor_start_effect_random_sparks,
    (ActorStartEffectCallback)actor_start_effect_white_light,
    actor_start_effect_emitter_5,
    (ActorStartEffectCallback)actor_start_effect_electrified,
    (ActorStartEffectCallback)actor_start_effect_point_trail_1,
    (ActorStartEffectCallback)actor_start_effect_point_trail_2,
    (ActorStartEffectCallback)actor_start_effect_point_trail_3,
    (ActorStartEffectCallback)actor_start_effect_fuse,
    (ActorStartEffectCallback)actor_start_effect_beam_and_arcs,
    actor_start_effect_transport_spray,
    (ActorStartEffectCallback)actor_start_effect_type_25,
    actor_start_effect_target_rings,
    actor_start_effect_body_drip,
    (ActorStartEffectCallback)actor_start_effect_ground_track,
    (ActorStartEffectCallback)actor_start_effect_point_trail_4,
    (ActorStartEffectCallback)actor_start_effect_state_effect_1,
};
void (*gAttachedEffectDestroyCallbacks[])(s32) = {
    (Game179F30Signal)attached_effect_destroy_object,
    (Game179F30Signal)attached_effect_destroy_joint_emitter,
    (Game179F30Signal)attached_effect_destroy_point_light,
};
s32 (*gAttachedEffectControlCallbacks[])(s32, s32, s32) = {
    (Game179F30Query)effect_control_active,
    (Game179F30Query)attached_effect_control_flare_beam,
    (Game179F30Query)attached_effect_control_kind_6_beam,
    (Game179F30Query)attached_effect_control_group_active,
    (Game179F30Query)joint_emitter_control,
    (Game179F30Query)attached_effect_control_kind_20_active,
    (Game179F30Query)light_effect_control,
    (Game179F30Query)attached_effect_control_success,
    NULL,
    NULL,
    NULL,
};
const u8 *gActorStartEffectsByLevel[] = {
    gStartEffectsBrontoCavern, gStartEffectsBoilerRoom, gStartEffectsTheWindmill, gStartEffectsBarnOutside,
    gStartEffectsBarnArena, gStartEffectsDogFish, gStartEffectsOutsideMolehole, gStartEffectsTankFactory,
    gStartEffectsDinoArena, gStartEffectsDogFishNurseryPart1, gStartEffectsLiftTunnel, gStartEffectsFlameTunnel,
    gStartEffectsMachineGunNest, gStartEffectsCanyon, gStartEffectsTankTunnel, gStartEffectsWarBoss,
    gStartEffectsBullPaddock, gStartEffectsPooCabin, gStartEffectsLab, gStartEffectsPooBoss,
    gStartEffectsFrontend, gStartEffectsMultiplayerBeach,
};
const s16 (*gAttachedEffectKinds[28])[4] = {
    &gAttachedEffectKind0, &gAttachedEffectKind1, &gAttachedEffectKind2, &gAttachedEffectKind3,
    &gAttachedEffectKind4, &gAttachedEffectKind5, &gAttachedEffectKind6, &gAttachedEffectKind7,
    &gAttachedEffectKind8, &gAttachedEffectKind9, &gAttachedEffectKind10, &gAttachedEffectKind11,
    &gAttachedEffectKind12, &gAttachedEffectKind13, &gAttachedEffectKind14, &gAttachedEffectKind15,
    &gAttachedEffectKind16, &gAttachedEffectKind17, &gAttachedEffectKind18, &gAttachedEffectKind19,
    &gAttachedEffectKind20, &gAttachedEffectKind21, &gAttachedEffectKind22, &gAttachedEffectKind23,
    &gAttachedEffectKind24, &gAttachedEffectKind25, &gAttachedEffectKind26, &gAttachedEffectKind27,
};

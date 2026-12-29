#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_179F30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Two effect attachment points and, between them, the two ends of a beam.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A58A0 = { 0.0f, 75.0f, 96.0f };
const Vec3f D_800A58AC = { 0.0f, 66.0f, 50.0f };
const Vec3f D_800A58B8 = { 0.0f, 66.0f, 274.0f };
const Vec3f D_800A58C4 = { 0.0f, 31.0f, 73.0f };

/* Reviewed attachment action selectors, distinct from bank-09 model IDs.
 * See docs/evidence/assets/naming/model_resource_role_names.md.
 */
enum {
    ACTION_SELECTOR_35 = 35,
    ACTION_SELECTOR_68 = 68
};

s32 actor_get_start_effects(Actor *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    u8 flags = 0;

    switch (arg0->id) {
        case 94:
            *arg3 = 0x19;
            flags |= 4;
            break;
        case 154:
            *arg3 = 0x18;
            flags |= 4;
            break;
        case 16:
        case 46:
            *arg3 = 0x17;
            flags |= 4;
            break;
        case 127:
            *arg3 = 0x16;
            flags |= 4;
            break;
        case 153:
            *arg3 = 0x15;
            flags |= 4;
            break;
        case 137:
        case 186:
            *arg3 = 0x14;
            flags |= 4;
            break;
        case 173:
            *arg3 = 0x11;
            flags |= 4;
            break;
        case 134:
            *arg3 = 0x12;
            flags |= 4;
            break;
        case 82:
            *arg3 = 0x13;
            flags |= 4;
            break;
        case 95:
            *arg3 = 0x1B;
            flags |= 4;
            break;
        case 107:
            *arg3 = 0x10;
            flags |= 4;
            break;
        case 148:
            *arg3 = 0xE;
            flags |= 4;
            break;
        case 37:
            *arg3 = 0x1A;
            flags |= 4;
            break;
        case 146:
            *arg3 = 0xF;
            flags |= 4;
            break;
        case 159:
        case 160:
            *arg3 = 0xD;
            flags |= 4;
            break;
        case 147:
            *arg3 = 0xC;
            flags |= 4;
            break;
        case 141:
            *arg3 = 0xB;
            flags |= 4;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 150:
            *arg3 = 0;
            flags |= 4;
            break;
        case 8:
            *arg3 = 2;
            flags |= 4;
            break;
        case 10:
            *arg3 = 3;
            flags |= 4;
            break;
        case 41:
        case 42:
            *arg3 = 4;
            flags |= 4;
            break;
        case 83:
            *arg3 = 5;
            flags |= 4;
            break;
        case 119:
            *arg3 = 6;
            flags |= 4;
            break;
        case 71:
            *arg3 = 7;
            flags |= 4;
            break;
        case 40:
            *arg3 = 8;
            flags |= 4;
            break;
        case 123:
            *arg3 = 9;
            flags |= 4;
            break;
        case 18:
            *arg3 = 0xA;
            flags |= 4;
            break;
    }
    switch (gLevel) {
        case LEVEL_WMP_BEACH:
            *arg2 = 0x15;
            flags |= 2;
            if (arg0->id == 0x9C || arg0->id == 0x9D) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_FRONTEND:
            *arg2 = 0x14;
            flags |= 2;
            if (arg0->unique_id == 9) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_BULL_PADDOCK:
            *arg2 = 0x10;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_POO_CABIN:
            *arg2 = 0x11;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_WARBOSS:
            *arg2 = 0xF;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_LAB:
            *arg2 = 0x12;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_POO_BOSS:
            *arg2 = 0x13;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_TANKTUNNEL:
            *arg2 = 0xE;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_LIFTTUNNEL:
            *arg2 = 0xA;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_FLAMETUNNEL:
            *arg2 = 0xB;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_MACHINEGUNNEST:
            *arg2 = 0xC;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_CANYON:
            *arg2 = 0xD;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_TANK_FACTORY:
            *arg2 = 7;
            flags |= 2;
            switch (arg0->unique_id) {
                case 8:
                    *arg1 = 0;
                    flags |= 1;
                    break;
                case 1:
                    *arg1 = 1;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_W2_OUTSIDE_MOLEHOLE:
            *arg2 = 6;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DOG_FISH:
            *arg2 = 5;
            flags |= 2;
            if (arg0->unique_id == 0x10) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_BARN_OUTSIDE:
            *arg2 = 3;
            flags |= 2;
            break;
        case LEVEL_W1_BRONTO_CAVERN:
            *arg2 = 0;
            flags |= 2;
            switch (arg0->unique_id) {
                case 9:
                    *arg1 = 0;
                    flags |= 1;
                    break;
                case 7:
                    *arg1 = 1;
                    flags |= 1;
                    break;
                case 14:
                case 15:
                case 23:
                case 25:
                    *arg1 = 2;
                    flags |= 1;
                    break;
                case 13:
                    *arg1 = 3;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_W2_BOILERROOM:
            *arg2 = 1;
            flags |= 2;
            switch (arg0->unique_id) {
                case 6:
                    *arg1 = 0;
                    flags |= 1;
                    break;
                case 7:
                    *arg1 = 1;
                    flags |= 1;
                    break;
                case 8:
                    *arg1 = 2;
                    flags |= 1;
                    break;
                case 9:
                    *arg1 = 3;
                    flags |= 1;
                    break;
                case 10:
                    *arg1 = 4;
                    flags |= 1;
                    break;
                case 11:
                    *arg1 = 5;
                    flags |= 1;
                    break;
                case 12:
                    *arg1 = 6;
                    flags |= 1;
                    break;
                case 13:
                    *arg1 = 7;
                    flags |= 1;
                    break;
                case 15:
                    *arg1 = 8;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_THE_WINDMILL:
            *arg2 = 2;
            flags |= 2;
            break;
        case LEVEL_W1_BARN_ARENA:
            *arg2 = 4;
            flags |= 2;
            if (arg0->unique_id == 6) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DINO_ARENA:
            *arg2 = 8;
            flags |= 2;
            if (arg0->unique_id == 0x10) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DOG_FISH_NURSERY_PART1:
            *arg2 = 9;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
    }
    return flags;
}
void *action_marker_find(s32);
s32 actor_get_start_effects(Actor *, s32 *, s32 *, s32 *);

s32 actor_create_start_effects(Actor *arg0) {
    s32 first;
    s32 second;
    s32 third;
    u8 mask;
    void *node;
    s32 result;
    s32 actorIndex;

    first = -1;
    second = -1;
    third = -1;
    if (arg0->attachedEffects != 0) {
        return 0;
    }
    actorIndex = ((s32)arg0 - (s32)gActors) / 0x32C;
    do {
        node = action_marker_find(actorIndex);
        if (node != 0) {
            effect_destroy(node);
        }
    } while (node != 0);
    if (actorIndex == 0 && gMultiplayer == 0) {
        action_marker_create(actorIndex, 0xFF);
    }
    gActorStartEffectCallbacks[23](arg0);
    result = actor_get_start_effects(arg0, &first, &second, &third);
    mask = result;
    if (result == 0) {
        return 0;
    }
    if (mask & 4) {
        if (gActorStartEffectsByModel[third] != 0) {
            gActorStartEffectCallbacks[gActorStartEffectsByModel[third]](arg0);
        }
    }
    if (mask & 2) {
        if (D_800A5EC0[second] != 0) {
            gActorStartEffectCallbacks[D_800A5EC0[second]](arg0);
        }
    }
    if ((mask & 2) && (mask & 1)) {
        if (gActorStartEffectCallbacks[gActorStartEffectsByLevel[second][first]] != 0) {
            gActorStartEffectCallbacks[gActorStartEffectsByLevel[second][first]](arg0);
        }
    }
    return 1;
}
s32 actor_destroy_attached_effects(Actor *arg0) {
    AttachedEffect *node;
    AttachedEffect *next;
    s16 sentinel;
    const s16 (**entries)[4];

    sentinel = -1;
    node = arg0->attachedEffects;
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

s32 actor_control_attached_effects(Actor *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 result;
    AttachedEffect *node;

    result = 0;
    node = arg0->attachedEffects;
    while (node != 0) {
        if (arg1 == node->kind ||
            attached_effect_kind_includes((*gAttachedEffectKinds[arg1])[2], node->kind) != 0) {
            if ((*gAttachedEffectKinds[node->kind])[0] != -1) {
                result = gAttachedEffectControlCallbacks[(*gAttachedEffectKinds[node->kind])[0]]((s32)node->object, arg2, arg3) != 0 ? 1 : 0;
            }
        }
        node = node->next;
    }
    return result;
}
s32 attached_effect_kind_includes(s16 arg0, s16 arg1) {
    if (arg0 == -1) {
        return 0;
    }
    if (arg0 == arg1) {
        return 1;
    }
    if (attached_effect_kind_includes((*gAttachedEffectKinds[arg0])[3], arg1) != 0) {
        return 1;
    }
    if (attached_effect_kind_includes((*gAttachedEffectKinds[arg0])[2], arg1) != 0) {
        return 1;
    }
    return 0;
}
void *memcpy(void *, const void *, u32);
s32 tether_line_create(f32 *, s32);

typedef struct {
    void *sp1C;
    u8 sp20;
    s8 sp21;
    u8 pad22[2];
    f32 sp24;
    f32 sp28;
    f32 sp2C;
} Game179F30SetupHead;

typedef struct {
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    s8 sp4C;
    u8 pad4D[3];
    f32 sp50;
    s8 sp54;
    u8 pad55[3];
} Game179F30SetupTail;

void actor_start_effect_tether_line(Actor *arg0) {
    Game179F30SetupTail tail;
    s32 temp_v0;
    Game179F30SetupHead head;

    head.sp1C = arg0;
    head.sp20 = arg0->unique_id;
    head.sp21 = 6;
    tail.sp4C = 1;
    head.sp24 = 0.0f;
    head.sp28 = -180.0f;
    head.sp2C = 77.0f;
    tail.sp34 = -477.0f;
    tail.sp38 = -2015.0f;
    tail.sp3C = 2244.0f;
    tail.sp40 = arg0->x_position;
    tail.sp44 = arg0->y_position;
    tail.sp48 = arg0->z_position;
    tail.sp54 = 1;
    tail.sp50 = 0.32f;
    temp_v0 = tether_line_create(&tail.sp34, 0x14);
    if (temp_v0 != 0) {
        memcpy((void *)(temp_v0 + 0xC8), (void *)&head.sp1C, 0x14);
        actor_attach_effect(temp_v0, (s32)arg0, 0x15);
    }
}
/* Raw US callees establish pointer arguments and the stack byte parameters. */
s32 flare_beam_create_on_joint(BeamEffectParams *, void *, void *, u8, u8, u8, u8);
PointLight *point_light_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void actor_start_effect_red_flare_beams(Actor *actor) {
    Game16DC80Inner flare;
    BeamEffectParams beam;
    Game18A094Inner attachment;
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
    flare.width_near = 28.0f;
    flare.height_near = 28.0f;
    flare.offset_near = 0.5f;
    flare.offset_far = 0.5f;
    flare.width_far = 4.0f;
    flare.height_far = 17.0f;
    flare.tint_near = 0.75f;
    flare.tint_far = 0.25f;
    flare.falloff = 0.000001f;
    attachment.id = actor->unique_id;
    attachment.target = actor;
    attachment.posA[0] = 0.0f;
    attachment.posA[1] = 0.0f;
    attachment.posB[0] = 0.0f;
    attachment.posB[1] = 0.0f;
    attachment.frameIndex = 0x2B;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.callback = 1;
    attachment.posA[2] = 25.0f;
    attachment.posB[2] = 75.0f;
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
    flare.width_near = 30.0f;
    flare.height_near = 30.0f;
    flare.width_far = 10.0f;
    flare.offset_near = 0.8f;
    flare.offset_far = 0.8f;
    beam.position.x = 0.0f;
    beam.position.y = 0.0f;
    beam.position.z = 0.0f;
    beam.unk_28.x = 0.0f;
    beam.unk_28.y = 0.0f;
    beam.unk_28.z = 0.0f;
    flare.tint_near = 0.6f;
    flare.tint_far = 0.6f;
    flare.height_far = 16.0f;
    flare.falloff = 0.000001f;
    attachment.id = actor->unique_id;
    attachment.target = actor;
    attachment.frameIndex = 5;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.callback = 0;
    attachment.posA[1] = 10.0f;
    attachment.posA[0] = 0.0f;
    attachment.posB[0] = 0.0f;
    attachment.posA[2] = -70.0f;
    attachment.posB[1] = 20.0f;
    attachment.posB[2] = -140.0f;
    flare.size = 1.0f;
    allocated = flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U);
    actor_attach_effect(allocated, (s32)actor, 0xA);
    light_effect_create_at_joint(actor, 5, &attachment.posA, 2, 0x12C, 0x28, 0xFF, 0, 0, 0xFF, 0, 1, 0, 0, 0xFF, 1);
}

void func_1514D96C(s32 arg0) {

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
    actor_attach_effect((s32) func_151ACA60((void *) actor, 20.0f, 0), actor, 0x14);
}

typedef struct Game179F30Packet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 pad10[4];
    s32 field_14;
    s32 field_18;
} Game179F30Packet;

void func_1514DA38(s32 actor) {
    s32 object;
    Game179F30Packet packet;

    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    object = (s32) actor_state_effect_create(actor, 1, sizeof(packet));
    if (object != 0) {
        memcpy((void *)(object + 0x58), &packet, sizeof(packet));
        actor_attach_effect(object, actor, 0x13);
    }
}

typedef struct Game179F30State {
    u8 pad0[0x94];
    u32 flags;
} Game179F30State;

typedef struct Game179F30SmallPacket {
    s32 field_0;
    s32 field_4;
} Game179F30SmallPacket;

void func_1514DAA4(s32 actor) {
    s32 object;

    ((Game179F30State *)actor)->flags |= 2;
    {
        Game179F30SmallPacket packet;
        packet.field_0 = 0;
        packet.field_4 = 0;
        object = (s32) actor_state_effect_create(actor, 1, sizeof(packet));
        if (object != 0) {
            memcpy((void *)(object + 0x58), &packet, sizeof(packet));
            actor_attach_effect(object, actor, 0x13);
        }
    }
}

void func_1514DB18(s32 actor) {
    s32 temp_v0;

    temp_v0 = (s32) actor_state_effect_create(actor, 1, 0);
    if (temp_v0 != 0) {
        actor_attach_effect(temp_v0, actor, 0x13);
    }
}
void func_1514DB58(s32 arg0) {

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
    light_effect_create_at_joint(actor, 2, (Vec3f *)&D_800A58A0, 2, 0x12C, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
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

void func_1514DCF4(Actor *arg0) {
    ActorExtension *extension;

    extension = arg0->extension;
    if (extension != 0) {
        extension->unk94 = 1;
    }
    actor_add_attachment_set(arg0, 0x17, 0x3F800000, 0);
}
void func_1514DD2C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DD4C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DD6C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DD8C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DDAC(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DDCC(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DDEC(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DE0C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DE2C(s32 arg0) {

}
void func_1514DE38(s32 arg0) {

}
void func_1514DE44(s32 arg0) {

}

void actor_start_effect_after_padlock(void *parentActor) {
    if (gTaskDoneBits[TASK_BUNKER_PADLOCK >> 3] & (1 << (TASK_BUNKER_PADLOCK & 7))) {
        actor_request_attachment_actions_35_and_68(parentActor);
    }
}
void func_1514DE88(s32 arg0) {

}

void func_1514DE94(Actor *actor) {
    void *effect;

    light_effect_create_ray(actor, 0xC, (void *)&D_800A58AC, (void *)&D_800A58B8, 0.008333f,
                  2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 0, 1, 1, 0xFF, 1);
    effect = actor_add_attachment_set((void *)actor, 0x3C, 0x3F800000, 0);
    if (gLevelStartKind == 0) {
        ((ActorAttachment *)effect)->unk_38 = 0x960;
    }
    effect = light_effect_create_at_joint((void *)actor, 0, (Vec3f *)&D_800A58C4, 2, 0x12C,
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
    Game16DC80Inner flare;
    BeamEffectParams beam;
    Game18A094Inner attachment;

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
    flare.width_near = 20.0f;
    flare.height_near = 20.0f;
    flare.width_far = 20.0f;
    flare.height_far = 20.0f;
    flare.offset_near = 0.0f;
    flare.offset_far = 0.0f;
    flare.tint_near = 0.5f;
    flare.tint_far = 0.5f;
    flare.falloff = 1e-06f;
    attachment.id = actor->unique_id;
    attachment.posA[0] = 35.0f;
    attachment.posA[1] = 27.0f;
    attachment.posB[0] = 35.0f;
    attachment.posB[1] = 27.0f;
    attachment.target = actor;
    attachment.frameIndex = 6;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.callback = -1;
    attachment.posA[2] = 59.0f;
    attachment.posB[2] = 559.0f;
    flare.size = 1.0f;
    actor_attach_effect(flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U), (s32)actor, 6);
    actor_point_trail_create(actor, 5, -1, 0xFF, 1);
}

void actor_start_effect_orange_beam_16(Actor *actor) {
    Game16DC80Inner flare;
    BeamEffectParams beam;
    Game18A094Inner attachment;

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
    flare.width_near = 16.0f;
    flare.height_near = 16.0f;
    flare.width_far = 16.0f;
    flare.height_far = 16.0f;
    flare.offset_near = 0.0f;
    flare.offset_far = 0.0f;
    flare.tint_near = 0.5f;
    flare.tint_far = 0.5f;
    flare.falloff = 1e-06f;
    attachment.id = actor->unique_id;
    attachment.posA[0] = 35.0f;
    attachment.posA[1] = 27.0f;
    attachment.posB[0] = 35.0f;
    attachment.posB[1] = 27.0f;
    attachment.target = actor;
    attachment.frameIndex = 6;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.callback = -1;
    attachment.posA[2] = 59.0f;
    attachment.posB[2] = 559.0f;
    flare.size = 1.0f;
    actor_attach_effect(flare_beam_create_on_joint(&beam, &flare, &attachment, 2, 0U, 0U, 0U), (s32)actor, 6);
    actor_point_trail_create(actor, 5, -1, 0xFF, 1);
}

void actor_start_effect_yellow_beam(Actor *actor) {
    Game16DC80Inner flare;
    BeamEffectParams beam;
    Game18A094Inner attachment;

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
    flare.width_near = 45.0f;
    flare.height_far = 45.0f;
    flare.offset_near = 0.5f;
    flare.offset_far = 0.5f;
    flare.tint_far = 0.0f;
    flare.height_near = 55.0f;
    flare.width_far = 25.0f;
    flare.tint_near = 0.9f;
    flare.falloff = 1e-06f;
    attachment.id = actor->unique_id;
    attachment.posA[0] = 0.0f;
    attachment.posA[1] = 0.0f;
    attachment.posB[0] = 0.0f;
    attachment.posB[1] = 0.0f;
    attachment.target = actor;
    attachment.frameIndex = 0xC;
    flare.alpha[0] = 0;
    flare.alpha[1] = 0;
    flare.alpha[2] = 0;
    flare.alpha[3] = 0;
    attachment.callback = 2;
    attachment.posA[2] = 100.0f;
    attachment.posB[2] = 600.0f;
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
const Vec3f D_800A5934 = { 0.0f, 90.0f, 0.0f };
const Vec3f D_800A5940 = { 0.0f, 70.0f, 0.0f };
const Vec3f D_800A594C = { 0.0f, 120.0f, 0.0f };
const Vec3f gVehicleWhiteLightOffset = { 0.0f, 112.0f, 151.0f };
const Vec3f gVehicleRedLightOffset = { 0.0f, 74.0f, -161.0f };
const Vec3f gJoint5LightRayStart = { 52.0f, 0.0f, 80.0f };
const Vec3f gJoint5LightRayEnd = { 52.0f, 0.0f, 353.0f };
void func_1514E824(s32 arg0) {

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
void func_1514E9DC(s32 arg0, s32 arg1, s32 arg2) {
    attached_effect_control_flare_beam(arg0, arg1, arg2);
}
void func_1514E9FC(void *arg0, s32 arg1, s32 arg2) {
    effect_control_active(arg0, arg1, arg2);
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
void func_1514EB6C(void *arg0, s32 arg1, s32 arg2) {
    effect_control_active(arg0, arg1, arg2);
}
s32 func_1514EB8C(s32 arg0, s32 arg1, s32 arg2) {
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
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    f32 sp74;
    f32 sp78;
    f32 sp7C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    u8 pad8C[0x24];
    f32 spB0;
    u8 padB4[8];
    u8 spBC;
    u8 spBD;
    u8 spBE;
    u8 spBF;
    u8 kindC0;
    u8 padC1[3];
} Game179F30EECCParticle;

typedef struct {
    Vec3f first;
    Vec3f second;
    void *owner;
    u8 mode;
    u8 ownerId;
    u8 kind;
    u8 pad1F;
} Game179F30EECCAttachment;

void actor_start_effect_expression_light(Actor *arg0) {
    LightEffect *effect;

    effect = light_effect_create_at_joint(arg0, 1, (Vec3f *)&D_800A5934, 2, 0x12C, 2, 0xFF, 0, 0, 0xFF, 0, 3, 0, 0, 0xFF, 1);
    actor_attach_effect((s32)effect, (s32)arg0, 0x19);
    {
        BeamEffectParams emitter;
        Game179F30EECCParticle particle;
        Game179F30EECCAttachment attachment;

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
        emitter.unk_50 = 0;
        emitter.fadeTime = 1;
        emitter.fadeRate = 0xFF;
        particle.sp6C = 95.0f;
        particle.sp68 = 95.0f;
        particle.sp74 = 65.0f;
        particle.sp70 = 65.0f;
        particle.sp78 = 0.15f;
        particle.sp7C = 0.15f;
        particle.sp80 = 0.7f;
        particle.sp84 = 0.4f;
        particle.sp88 = 0.000001f;
        attachment.ownerId = arg0->unique_id;
        attachment.owner = arg0;
        attachment.first = D_800A5940;
        attachment.second = D_800A594C;
        attachment.mode = 1;
        particle.spBC = 0;
        particle.spBD = 0;
        particle.spBE = 0;
        particle.spBF = 0;
        particle.spB0 = 1.0f;
        attachment.kind = 3;
        flare_beam_create_on_joint(&emitter, &particle, &attachment, 2, 0U, 0U, 0U);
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

void *func_150C0AC0(AttachedEffectPacket *, u8, s32);

void actor_start_effect_type_25(Actor *actor) {
    AttachedEffectPacket packet;

    packet.field_0 = 0;
    packet.actor = actor;
    packet.field_4 = 0.0f;
    packet.type = actor->unique_id;
    packet.field_10 = 0.35f;
    packet.field_14 = 0x14;
    packet.field_16 = 0x12C;
    packet.field_18 = 4;
    func_150C0AC0(&packet, 0xFF, 1);
}

typedef void (*Game179F30Action)(void *);
typedef void (*Game179F30Signal)(s32);
typedef s32 (*Game179F30Query)(s32, s32, s32);

void func_150F0938(Actor *);
void actor_start_effect_electrified(Actor *);
void func_150B0C34(void *);
void actor_start_effect_target_rings(void *);
void func_1501214C(void *);

/*
 * This unit's complete .data section, 0x8008AA70-0x8008AC58 plus end-of-object
 * padding to 0x8008AC60: a 58-entry action table (the index lists in .rodata
 * reach 57; actor_create_start_effects calls entry 23 directly), signal and query tables,
 * 22 pointers to index lists and 28 pointers to dispatch entries, both in
 * data/game_data_800A5E60.c. game_50D80 also reads gAttachedEffectKinds.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gActorStartEffectCallbacks[])(void *) = {
    NULL,
    (Game179F30Action)actor_start_effect_orange_beam_20,
    (Game179F30Action)actor_start_effect_orange_beam_16,
    (Game179F30Action)actor_start_effect_yellow_beam,
    actor_start_effect_boiler_light_11,
    actor_start_effect_boiler_light_12,
    actor_start_effect_boiler_light_13,
    actor_start_effect_emitter_5_and_light,
    actor_start_effect_emitter_7,
    (Game179F30Action)func_1514E824,
    (Game179F30Action)actor_start_effect_state_effect_1_and_type_30,
    (Game179F30Action)func_1514D96C,
    (Game179F30Action)actor_start_effect_red_flare_beams,
    (Game179F30Action)func_1514DB58,
    (Game179F30Action)actor_start_effect_after_padlock,
    (Game179F30Action)actor_start_effect_join_actor_9,
    (Game179F30Action)actor_start_effect_tether_line,
    (Game179F30Action)func_1514DA38,
    (Game179F30Action)func_1514DAA4,
    (Game179F30Action)func_1514DB18,
    (Game179F30Action)actor_start_effect_reins,
    (Game179F30Action)func_1514DE88,
    (Game179F30Action)actor_start_effect_vehicle_set_16,
    (Game179F30Action)actor_start_effect_velocity,
    (Game179F30Action)func_1514DD2C,
    (Game179F30Action)func_1514DD4C,
    (Game179F30Action)func_1514DD6C,
    (Game179F30Action)func_1514DD8C,
    (Game179F30Action)actor_start_effect_expression_light,
    (Game179F30Action)actor_start_effect_vehicle_set_1d,
    (Game179F30Action)func_150F0938,
    (Game179F30Action)func_1514DDAC,
    (Game179F30Action)func_1514DDCC,
    (Game179F30Action)func_1514DDEC,
    (Game179F30Action)func_1514DE38,
    (Game179F30Action)func_1514DE44,
    (Game179F30Action)actor_start_effect_ray_light,
    (Game179F30Action)func_1514DE0C,
    (Game179F30Action)actor_start_effect_hide_part_1,
    (Game179F30Action)actor_start_effect_body_drops,
    (Game179F30Action)func_1514DE2C,
    (Game179F30Action)actor_start_effect_hide_parts_710,
    (Game179F30Action)actor_start_effect_random_sparks,
    (Game179F30Action)actor_start_effect_white_light,
    actor_start_effect_emitter_5,
    (Game179F30Action)actor_start_effect_electrified,
    (Game179F30Action)actor_start_effect_point_trail_1,
    (Game179F30Action)actor_start_effect_point_trail_2,
    (Game179F30Action)actor_start_effect_point_trail_3,
    (Game179F30Action)actor_start_effect_fuse,
    (Game179F30Action)actor_start_effect_beam_and_arcs,
    func_150B0C34,
    (Game179F30Action)actor_start_effect_type_25,
    actor_start_effect_target_rings,
    func_1501214C,
    (Game179F30Action)actor_start_effect_ground_track,
    (Game179F30Action)actor_start_effect_point_trail_4,
    (Game179F30Action)actor_start_effect_state_effect_1,
};
void (*gAttachedEffectDestroyCallbacks[])(s32) = {
    (Game179F30Signal)attached_effect_destroy_object,
    (Game179F30Signal)attached_effect_destroy_joint_emitter,
    (Game179F30Signal)attached_effect_destroy_point_light,
};
s32 (*gAttachedEffectControlCallbacks[])(s32, s32, s32) = {
    (Game179F30Query)effect_control_active,
    (Game179F30Query)attached_effect_control_flare_beam,
    (Game179F30Query)func_1514E9DC,
    (Game179F30Query)func_1514E9FC,
    (Game179F30Query)joint_emitter_control,
    (Game179F30Query)func_1514EB6C,
    (Game179F30Query)light_effect_control,
    (Game179F30Query)func_1514EB8C,
    NULL,
    NULL,
    NULL,
};
const u8 *gActorStartEffectsByLevel[] = {
    D_800A5E64, D_800A5E68, D_800A5E74, D_800A5E60,
    D_800A5E78, D_800A5E7C, D_800A5E80, D_800A5E84,
    D_800A5E88, D_800A5E8C, D_800A5E90, D_800A5E94,
    D_800A5E98, D_800A5E9C, D_800A5EA0, D_800A5EA4,
    D_800A5EA8, D_800A5EAC, D_800A5EB0, D_800A5EB4,
    D_800A5EB8, D_800A5EBC,
};
const s16 (*gAttachedEffectKinds[28])[4] = {
    &D_800A5FCC, &D_800A5FC4, &D_800A5FBC, &D_800A5FAC,
    &D_800A5FA4, &D_800A5FB4, &D_800A5F9C, &D_800A5F94,
    &D_800A5F2C, &D_800A5F34, &D_800A5F3C, &D_800A5F4C,
    &D_800A5F7C, &D_800A5F84, &D_800A5F8C, &D_800A5F74,
    &D_800A5F54, &D_800A5F5C, &D_800A5F44, &D_800A5F64,
    &D_800A5F6C, &D_800A5F24, &D_800A5F1C, &D_800A5F14,
    &D_800A5F0C, &D_800A5F04, &D_800A5EFC, &D_800A5EF4,
};

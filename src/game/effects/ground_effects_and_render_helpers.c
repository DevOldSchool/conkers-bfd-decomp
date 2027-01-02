#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
/* Keep the initial shared headers visible to declaration discovery.
 * The encoding check below rejects an incompatible earlier GBI include. */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "PR/mbi.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/effects/ground_effects_and_render_helpers.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

/* The six ids that actor_in_molehole_ground_effect_zone looks for on a character.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gMoleholeGroundEffectZones[6] = { 0x402E, 0x402F, 0x4030, 0x4031, 0x4032, 0x4033 };

/* A second run, after the unit's first switch tables in the ROM: the zero vector that 39 other units
 * copy or pass (this unit does not read it; it stands in one object with the table after it), and
 * the quarter-circle heights (step 0.01f, index 100 still 0.001145f) and a last zero, which
 * math_quarter_circle_height reads.
 */
const Vec3f gVectorZero = { 0.0f, 0.0f, 0.0f };
const f32 gQuarterCircleHeights[102] = {
    1.0f, 0.99995f, 0.9998f, 0.99955f, 0.9992f, 0.998749f, 0.998198f, 0.997547f,
    0.996795f, 0.995942f, 0.994987f, 0.993932f, 0.992774f, 0.991514f, 0.990152f, 0.988686f,
    0.987117f, 0.985444f, 0.983667f, 0.981784f, 0.979796f, 0.977701f, 0.9755f, 0.973191f,
    0.970773f, 0.968246f, 0.965609f, 0.96286f, 0.96f, 0.957027f, 0.953939f, 0.950737f,
    0.947418f, 0.943981f, 0.940425f, 0.93675f, 0.932952f, 0.929032f, 0.924987f, 0.920815f,
    0.916515f, 0.912086f, 0.907524f, 0.902829f, 0.897998f, 0.893029f, 0.887919f, 0.882667f,
    0.877269f, 0.871723f, 0.866026f, 0.860175f, 0.854166f, 0.847998f, 0.841665f, 0.835165f,
    0.828493f, 0.821645f, 0.814617f, 0.807403f, 0.8f, 0.792402f, 0.784602f, 0.776595f,
    0.768375f, 0.759934f, 0.751266f, 0.742361f, 0.733212f, 0.72381f, 0.714143f, 0.704202f,
    0.693974f, 0.683448f, 0.672607f, 0.661438f, 0.649924f, 0.638044f, 0.62578f, 0.613107f,
    0.600001f, 0.58643f, 0.572364f, 0.557764f, 0.542587f, 0.526784f, 0.510295f, 0.493053f,
    0.474975f, 0.455962f, 0.435891f, 0.41461f, 0.39192f, 0.367561f, 0.341176f, 0.312252f,
    0.280002f, 0.243107f, 0.199001f, 0.141072f, 0.001145f, 0.0f,
};

typedef struct Game118400Record Game118400Record;
typedef struct GameEEE70State GameEEE70State;

s32 conker_select_ground_effect(u32 arg0, void *arg1);
s32 rock_select_ground_effect(s32 arg0, s32 arg1);
s32 big_big_guy_select_ground_effect(s32 arg0, s32 arg1);
s32 hay_covered_haybot_select_ground_effect(s32 arg0, s32 arg1);
s32 haybot_select_ground_effect(s32 arg0, s32 arg1);
s32 buga_select_ground_effect(s32 arg0, s32 arg1);
s32 dinosaur_select_ground_effect(s32 arg0, s32 arg1);
s32 shc_soldier_select_ground_effect(s32 arg0, Game118400Record *arg1);
s32 experiment_select_ground_effect(s32 arg0, s32 arg1);
s32 bugger_lugs_select_ground_effect(s32 arg0, s32 arg1);
s32 cow_select_ground_effect(s32 arg0, s32 arg1);
void conker_ground_decal_11(s32 arg0, s32 arg1, s32 arg2);
void conker_ground_decal_12(s32 arg0, s32 arg1, s32 arg2);
void conker_ground_particle_burst(Actor *arg0, s32 arg1, s32 arg2);
void conker_ground_decal_10(Actor *arg0, s32 arg1, s32 arg2);
void conker_ground_liquid_splash(void *arg0, s32 arg1, s32 arg2);
void conker_ground_dust_ring(Actor *arg0, s32 arg1, s32 arg2);
void conker_ground_liquid_decal_0(Actor *arg0, s32 arg1, s32 arg2);
void rock_ground_effect(GameEEE70State *arg0, s32 arg1, s32 arg2);
void big_big_guy_ground_effect(Actor *arg0, s32 arg1, s32 arg2);
void hay_covered_haybot_ground_effect(Actor *arg0, u8 arg1, s32 arg2);
void haybot_ground_effect(Actor *arg0, s32 arg1, s32 arg2);
void buga_ground_effect(Actor *arg0, s32 arg1, s32 arg2);
void dinosaur_ground_effect(Actor *arg0, s32 arg1, s32 arg2);
void ground_decal_at_joint_33_or_29(Actor *arg0, s32 arg1, s32 arg2);
void experiment_ground_sparks(void *arg0, s32 arg1, void *arg2);
void conker_ground_liquid_decal_6(Actor *arg0, s32 arg1, s32 arg2);
void conker_ground_liquid_decal_11(Actor *arg0, s32 arg1, s32 arg2);
void bugger_lugs_ground_decal(Actor *arg0, s32 arg1, s32 arg2);
void cow_ground_decal(Actor *arg0, s32 arg1, s32 arg2);

/*
 * This unit's .data, 0x8008A080-0x8008A1CB, plus four zero bytes to 0x8008A1D0.
 * game_16DC80's last object ends at 0x8008A07B and this unit reads 0x8008A084, so one boundary lies between;
 * the word at 0x8008A080, which only game_1A11B0 names, is given to this unit by position. The colour table
 * ends at 0x8008A1CB. The lists at 0x8008A1D0 are taken as the start of game_174BF0's data (data words of
 * effect_dispatch_and_lifetime name them; game_174BF0's own code first reads 0x8008A200), and game_173D40, which links between,
 * has no .data. If the lists were this unit's, the section would be longer; the bytes defined here are this
 * unit's in every reading.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

/* One zero word. This unit does not read it. depth_samples_process of game_1A11B0 indexes it as a table of colour
 * callbacks, in a call that never runs: the GAME code has no call to depth_sample_queue, the only function that sets
 * the index, and the GAME data no pointer to it. Whether the word is an object of its own or entry 0 of one
 * 13-entry table with gActorGroundEffectSelectors the ROM does not show; the callbacks from gActorGroundEffectSelectors on take other arguments
 * than that call passes. */
void (*gDepthSampleColorCallbacks[1])(void *, s32, s32, s32) = { NULL };

/* The effect selector of each kind of actor model: actor_get_effect_selector_callback_index gives the index, 0 to 11, and entry 11 is null.
 * actor_start_ground_effect calls an entry with the value of ground_material_get_effect_kind and the actor; the result is an index into
 * gActorGroundEffectHandlers, or -1 for no effect. The table has no parameter list: the caller passes the actor as the second
 * argument, the one selector that reads it (shc_soldier_select_ground_effect) takes a pointer, conker_select_ground_effect takes void *, and the
 * nine that do not read it are defined with an s32. */
s32 (*gActorGroundEffectSelectors[12])() = {
    conker_select_ground_effect,
    rock_select_ground_effect,
    big_big_guy_select_ground_effect,
    hay_covered_haybot_select_ground_effect,
    haybot_select_ground_effect,
    buga_select_ground_effect,
    dinosaur_select_ground_effect,
    shc_soldier_select_ground_effect,
    experiment_select_ground_effect,
    bugger_lugs_select_ground_effect,
    cow_select_ground_effect,
    NULL,
};

/* The 20 effects a selector can return; actor_request_timed_effect_handler tests the index against 20, and entry 19 is null. The
 * member has no parameter list, because the ROM calls it with three arguments in one place and four in
 * another (actor_start_ground_effect), and six handlers are defined with other parameter types than the rest. */
ActorEffectHandler gActorGroundEffectHandlers[20] = {
    { conker_ground_decal_11, 130 },
    { conker_ground_decal_12, 130 },
    { conker_ground_particle_burst, 85 },
    { conker_ground_decal_10, 85 },
    { conker_ground_liquid_splash, 80 },
    { conker_ground_dust_ring, -1 },
    { conker_ground_liquid_decal_0, 130 },
    { rock_ground_effect, -1 },
    { big_big_guy_ground_effect, -1 },
    { (void (*)())hay_covered_haybot_ground_effect, -1 }, /* its second parameter is a u8, which an unprototyped pointer does not take without the cast */
    { haybot_ground_effect, -1 },
    { buga_ground_effect, -1 },
    { dinosaur_ground_effect, -1 },
    { ground_decal_at_joint_33_or_29, 85 },
    { experiment_ground_sparks, -1 },
    { conker_ground_liquid_decal_6, 130 },
    { conker_ground_liquid_decal_11, 130 },
    { bugger_lugs_ground_decal, 85 },
    { cow_ground_decal, 85 },
    { NULL, -1 },
};

/* The combined unit needs twelve bytes to align the palettes. A 21st handler record and
 * one word would also fit. No reader establishes the original division. */
s32 gRandomColorPaletteAlignment[3] = { 0, 0, 0 };

/* Four shades of each of nine colours, read by color_palette_random, which picks one of the four at random. The callers
 * pass rows 0, 1, 3, 4 and 8; nothing bounds the row, and nine is what stands before the end of the section. */
ColorRgb gRandomColorPalettes[9][4] = {
    { { 0x83, 0x94, 0xAA }, { 0x50, 0x5E, 0x76 }, { 0x28, 0x34, 0x40 }, { 0x1A, 0x24, 0x30 } },
    { { 0xFF, 0xFF, 0xDE }, { 0xCA, 0xAA, 0x7A }, { 0xE9, 0xD4, 0x9F }, { 0xD5, 0xBC, 0x8A } },
    { { 0xFF, 0xFF, 0x00 }, { 0xF0, 0xDC, 0x00 }, { 0xFF, 0xDC, 0x14 }, { 0xF5, 0xEB, 0x0A } },
    { { 0xDC, 0xDC, 0xDC }, { 0xBE, 0xBE, 0xBE }, { 0xA0, 0xA0, 0xA0 }, { 0x82, 0x82, 0x82 } },
    { { 0x6E, 0x6E, 0x6E }, { 0x50, 0x50, 0x50 }, { 0x3C, 0x3C, 0x3C }, { 0x28, 0x28, 0x28 } },
    { { 0x96, 0x96, 0xFF }, { 0x64, 0x64, 0xFF }, { 0x32, 0x32, 0xFF }, { 0x00, 0x00, 0xFF } },
    { { 0xFF, 0x96, 0x96 }, { 0xFF, 0x64, 0x64 }, { 0xFF, 0x32, 0x32 }, { 0xFF, 0x00, 0x00 } },
    { { 0x96, 0xFF, 0x96 }, { 0x64, 0xFF, 0x64 }, { 0x32, 0xFF, 0x32 }, { 0x00, 0xFF, 0x00 } },
    { { 0xFF, 0xFF, 0xFF }, { 0xFA, 0xFA, 0xFA }, { 0xE6, 0xE6, 0xE6 }, { 0xC8, 0xC8, 0xC8 } },
};

#if !defined(G_GEOMETRYMODE) || G_GEOMETRYMODE != 0xD9
/* IDO treats #error and negative array bounds as warnings. */
struct ConkerRequiresRetailGbi { int geometry_command_must_be_0xd9 : -1; };
#endif

/* Reviewed bank-01 model records; descriptive labels, not original symbols.
 * See config/model-semantic-names.json.
 */
enum {
    MODEL_CONKER = 0,
    MODEL_CONKER_VARIANT_1 = 1,
    MODEL_CONKER_VARIANT_2 = 2,
    MODEL_CONKER_VARIANT_3 = 3,
    MODEL_CONKER_VARIANT_4 = 4,
    MODEL_ROCKMAN = 16,
    MODEL_BUGGER_LUGS = 33,
    MODEL_BIG_BIG_GUY = 43,
    MODEL_DINO_BABY = 54,
    MODEL_HAYBOT_HAY_COVERED = 69,
    MODEL_HAYBOT = 75,
    MODEL_FANGY = 83,
    MODEL_BUGA_THE_KNUT = 84,
    MODEL_SHC_SOLDIER = 88,
    MODEL_COW = 121,
    MODEL_THE_EXPERIMENT = 123,
    MODEL_ROCKWOMAN = 145,
    MODEL_CONKER_BLACK_OUTFIT = 150,
    MODEL_RED_DINOSAUR = 165
};

void ground_effect_timer_detach(void **timer) {
    actor_detach_effect(timer, timer[0xB]);
}
void ground_effect_timer_free_later(void **timer) {
    ground_effect_timer_detach(timer);
}
void ground_effect_timer_free(void **timer) {
    ground_effect_timer_detach(timer);
}

/* The payload of the timed effect that actor_start_effect_handler makes and attaches to the actor as kind 0x1A. */
typedef struct GroundEffectTimerData {
    s32 handlerIndex;       // row of gActorGroundEffectHandlers
    EffectOwner owner;
} GroundEffectTimerData;

void timed_effect_actor_event(TimedEffect *timer, EffectEvent *event, u8 eventType) {
    GroundEffectTimerData *payload;
    s32 first;

    payload = (GroundEffectTimerData *)(timer + 1);
    if (eventType == 0) {
        first = event->subject.address;
        if ((first == (s32)payload->owner.actor) || (event->unk_04.key == payload->owner.actorKey)) {
            effect_destroy(timer);
        }
    } else if (eventType == 0x2D) {
        if (payload->owner.actor == event->subject.actor) {
            payload->owner.actor = event->unk_04.actor;
            payload->owner.actorKey = event->unk_09;
        } else if (payload->owner.actor == event->unk_04.actor) {
            payload->owner.actor = event->subject.actor;
            payload->owner.actorKey = event->unk_08;
        }
    }
}
s32 material_get_kind(s32);
s32 actor_get_effect_selector_callback_index(Actor *);
s32 ground_material_get_effect_kind(u32);
void actor_start_effect_handler(Actor *, s32);
s32 attached_effect_find(void *, s16, void **);

void actor_start_ground_effect(Actor *actor, s32 eventParam) {
    s32 result;
    ActorEffectHandler *entry;
    AttachedEffect *current;

    if (gMultiplayer != 0) {
        return;
    }
    // RULE-EXCEPTION: block, a block-scoped local keeps lw $a0,0x2F4($s2) out of the delay slots the reference leaves as nop (0x15141AD0, 0x15141B24, 0x15141B48); function-scope index scores 1179 (which local the block declares is not determined: result or entry there also score 0)
    {
        s32 index = actor_get_effect_selector_callback_index(actor);

        if (gActorGroundEffectSelectors[index] != NULL) {
            result = gActorGroundEffectSelectors[index](ground_material_get_effect_kind(material_get_kind(actor->groundMaterial)), actor);

            if (result != -1) {
                entry = &gActorGroundEffectHandlers[result];
                if (entry->handler != NULL) {
                    if (entry->timer > 0) {
                        actor_start_effect_handler(actor, result);
                    } else {
                        // The ROM passes a fourth argument here, the effect index (or $a3,$v0,$zero at 0x15141B08, kept to the jalr at 0x15141B58); the loop below passes three.
                        entry->handler(actor, eventParam, 0, result);
                    }
                }
            }
        }
    }
    current = actor->attachedEffects;
    while (attached_effect_find(current, 0x1A, (void **)&current) != 0) {
        TimedEffect *obj = current->object;

        // RULE-EXCEPTION: two names, the test reads current->object directly so the call reloads the handlerIndex of obj at 0x15141BA8 (lw $t4,0x28($v0)); testing it through obj scores 1643; direct read at the call index instead (test through obj) scores 20, an unused obj 1706; obj->timer may equally be read directly
        if (gActorGroundEffectHandlers[((GroundEffectTimerData *)((TimedEffect *)current->object + 1))->handlerIndex].handler != NULL) {
            gActorGroundEffectHandlers[((GroundEffectTimerData *)(obj + 1))->handlerIndex].handler(actor,
                                        eventParam, obj->timer);
        }
        current = current->next;
    }
}
/*
 * Descriptive role: actor_get_effect_selector_callback_index.
 * Actor model byte +0x04 selects one of 12 callbacks in gActorGroundEffectSelectors;
 * default 11 is the null slot. A selected callback returns a separate
 * gActorGroundEffectHandlers effect-handler index, or -1 when no handler is selected.
 */
s32 actor_get_effect_selector_callback_index(Actor *actor) {
    switch (actor->id) {
    case MODEL_COW:
        return 0xA;
    case MODEL_BUGGER_LUGS:
        return 9;
    case MODEL_THE_EXPERIMENT:
        return 8;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
    case MODEL_CONKER_BLACK_OUTFIT:
        return 0;
    case MODEL_ROCKMAN:
    case MODEL_ROCKWOMAN:
        return 1;
    case MODEL_BIG_BIG_GUY:
        return 2;
    case MODEL_BUGA_THE_KNUT:
        return 5;
    case MODEL_DINO_BABY:
    case MODEL_FANGY:
    case MODEL_RED_DINOSAUR:
        return 6;
    case MODEL_SHC_SOLDIER:
        return 7;
    case MODEL_HAYBOT_HAY_COVERED:
        return 3;
    case MODEL_HAYBOT:
        return 4;
    default:
        return 0xB;
    }
}

s32 ground_material_get_effect_kind(u32 arg0) {
    if (gLevel == LEVEL_W2_LAB) {
        return 6;
    }
    if (gLevel == LEVEL_W1_BRONTO_THROAT) {
        return 7;
    }
    if (gLevel == LEVEL_W1_BEE_CAVERN) {
        return 8;
    }
    if (gLevel == LEVEL_W1_VOLCANO_INSIDE) {
        return 5;
    }
    switch (arg0) {
    case 10:
        return 0;
    case 7:
        return 2;
    case 11:
        return 1;
    case 15:
        return 3;
    case 2:
    case 8:
    case 12:
        if (gLevel == LEVEL_W1_BRONTO_CAVERN) {
            return 7;
        }
        return 4;
    case 5:
        if (gLevel == LEVEL_W1_DINO_ARENA) {
            return 5;
        }
        return 9;
    case 0:
        return 9;
    default:
        return 9;
    }
}
void actor_start_effect_handler(Actor *, s32);

/*
 * Descriptive role: actor_request_timed_effect_handler.
 * Checks the separate 12-callback and 20-handler index domains, their null
 * slots and the global gate; requests a handler only for a positive duration.
 * actorAddress retains the existing integer ABI.
 */
void actor_request_timed_effect_handler(s32 actorAddress, s32 selectorCallbackIndex, s32 effectHandlerIndex) {
    ActorEffectHandler *handlerRecord;

    if ((selectorCallbackIndex < 0xC) && (selectorCallbackIndex >= 0) && (effectHandlerIndex < 0x14) && (effectHandlerIndex >= 0) &&
        (gMultiplayer == 0) && (gActorGroundEffectSelectors[selectorCallbackIndex] != NULL) &&
         (effectHandlerIndex != -1)) {
        handlerRecord = &gActorGroundEffectHandlers[effectHandlerIndex];
        if ((handlerRecord->handler != NULL) && (handlerRecord->timer > 0)) {
            actor_start_effect_handler((Actor *)actorAddress, effectHandlerIndex);
        }
    }
}
s32 attached_effect_find(void *, s16, void **);
void *memcpy(void *, const void *, u32);

void actor_start_effect_handler(Actor *actor, s32 handlerIndex) {
    AttachedEffect *found;
    AttachedEffect *current;

    current = actor->attachedEffects;
    found = NULL;
    if (attached_effect_find(current, 0x1A, (void **)&current) != 0) {
        do {
            TimedEffect *obj;
            ActorEffectHandler *entry;

            obj = current->object;
            if (handlerIndex == ((GroundEffectTimerData *)(obj + 1))->handlerIndex) {
                entry = &gActorGroundEffectHandlers[handlerIndex];
                found = current;
                obj->timer = entry->timer;
            }
            current = current->next;
        } while (attached_effect_find(current, 0x1A, (void **)&current) != 0);
    }
    if (found == NULL) {
        TimedEffect *created;
        GroundEffectTimerData packet;

        packet.handlerIndex = handlerIndex;
        packet.owner.actor = actor;
        packet.owner.actorKey = actor->unique_id;
        created = timer_callback_object_create((s16)gActorGroundEffectHandlers[handlerIndex].timer, -1, -1, -1,
                               1, 0x32, 0xC, 0xFF, 1);
        if (created != NULL) {
            memcpy(created + 1, &packet, sizeof(packet));
            actor_attach_effect((s32)created, (s32)actor, 0x1A);
        }
    }
}
typedef struct Game141F78Packet {
    s32 flags;
    s16 timer;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 color[6];
    u8 zero16;
    u8 seven;
    s32 type;
    s32 owner;
    u8 viewMask;
    u8 pad21;
    s16 fadeTime;
    s16 fadeRate;
} Game141F78Packet;

void *quad_effect_create_on_triangle_with_lights(s32, u8, u8, s32, f32, f32, f32, f32, f32,
                     u8, u8, s32, s32, s32, u8, s32);
f32 random_fraction();

void ground_decal_create(u8 arg0, CollisionSurfaceHit *arg1, f32 arg2, u8 arg3,
                   f32 *arg4, u8 arg5) {
    Game141F78Packet packet;
    f32 scale;

    packet.texture = arg0;
    packet.callbackSet = 0;
    packet.flags = 0x6F701;
    packet.timer = (random_u32() % 61U) + 0x64;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color[0] = (random_u32() & 0x7F) + 0x80;
    packet.color[1] = 0xFF;
    packet.color[2] = 0xFF;
    packet.color[3] = 0xFF;
    packet.color[4] = 0xFF;
    packet.color[5] = 0xFF;
    packet.type = 0x3B0002;
    packet.zero16 = 0;
    packet.seven = 7;
    packet.viewMask = 0xFF;
    packet.owner = arg1->surfaceFlags;
    packet.fadeTime = 0x28;
    packet.fadeRate = 6;
    scale = ((random_fraction() * 5.0f) + 10.0f) * arg2;
    quad_effect_create_on_triangle_with_lights((s32)&packet, 0, 0, (s32)arg1->points,
                   arg4[0], arg1->height, arg4[2],
                   scale, scale, arg3, arg5 == 2 ? 1 : 0, 3, 1, 0, 0xFF, 1);
}
u32 zone_find_first_actor_hit(u32, s32, s32 *, s32);

s32 actor_in_molehole_ground_effect_zone(s32 actorAddress) {
    typedef struct { s32 words[6]; } Copy6;
    Copy6 zones;

    zones = *(Copy6 *)gMoleholeGroundEffectZones;
    if (zone_find_first_actor_hit((actorAddress - (s32)gActors) / 0x32C, 6, zones.words, actorAddress) == -1) {
        return 0;
    }
    return 1;
}
void liquid_trail_emit(s16 *, void *, s32, u8, s32);

typedef struct GroundEffectTrailParams {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    Vec3i position;
    f32 widthBase;
    f32 widthRange;
    f32 gravityBase;
    f32 gravityRange;
    f32 speedBase;
    f32 speedRange;
    s16 countBase;
    s16 countRange;
    s16 capacityBase;
    s16 capacityRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 alphaBase;
    s16 alphaRange;
    u8 kind;
    u8 unk_3D[3];
    f32 chance;
    s16 fadeOutStart;
    s16 fadeOutRate;
    s32 groundObject;
} GroundEffectTrailParams;

void ground_effect_emit_liquid_trails(u8 kind, s32 *point, s32 groundObject, f32 widthScale, f32 speedScale) {
    GroundEffectTrailParams packet;

    packet.position = *(Vec3i *)point;
    packet.widthBase = 2.5f * widthScale;
    packet.widthRange = 2 * widthScale;
    packet.gravityBase = 0.108f;
    packet.gravityRange = 0.20500001f;
    packet.countBase = 3;
    packet.countRange = 3;
    packet.yawRange = 0xFF;
    packet.pitchBase = -0x19;
    packet.pitchRange = 0xA;
    packet.capacityBase = 3;
    packet.speedBase = 3.0f * speedScale;
    packet.speedRange = 3.5f * speedScale;
    packet.yawBase = 0;
    packet.capacityRange = 1;
    packet.lifeBase = 9;
    packet.lifeRange = 0xF;
    packet.alphaBase = 0xB4;
    packet.alphaRange = 0x4B;
    packet.fadeOutStart = 0xC;
    packet.fadeOutRate = 0x15;
    packet.chance = 0.0f;
    packet.groundObject = groundObject;
    packet.kind = kind;
    liquid_trail_emit(&packet.yawBase, &packet.position, 0, 0xFF, 1);
}
s32 tuning_value_midpoint(s32 arg0, void *name, s32 lower, s32 upper, void *file, s32 line) {
    return (upper + lower) >> 1;
}
s32 tuning_value_get(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6) {
    return arg4;
}
s32 tuning_define_default(s32 arg0, s32 label, s32 lower, s32 upper, s32 defaultValue) {
    return defaultValue;
}

/* One joint matrix, in the RSP's fixed-point layout (integer halves, then fractions) or as floats. */
typedef struct FixedJointMatrix {
    s16 whole[4][4];
    s16 fraction[4][4];
} FixedJointMatrix;

typedef struct FloatJointMatrix {
    f32 m[4][4];
} FloatJointMatrix;

void matrix_get_position(void *matrices, s32 index, f32 *position) {
    if (gActorMatricesFixed != 0) {
        FixedJointMatrix *matrix = &((FixedJointMatrix *)matrices)[index];

        position[0] = ((f32)(matrix->whole[3][0] << 16) + (f32)matrix->fraction[3][0]) * 0.000015258789f;
        position[1] = ((f32)(matrix->whole[3][1] << 16) + (f32)matrix->fraction[3][1]) * 0.000015258789f;
        position[2] = ((f32)(matrix->whole[3][2] << 16) + (f32)matrix->fraction[3][2]) * 0.000015258789f;
    } else {
        FloatJointMatrix *matrix = &((FloatJointMatrix *)matrices)[index];

        position[0] = matrix->m[3][0];
        position[1] = matrix->m[3][1];
        position[2] = matrix->m[3][2];
    }
}

f32 effect_cos_byte(u8 angle) {
    u8 quadrant;
    s32 phase;
    s32 index;

    phase = angle;
    if (phase & 0x40) {
        index = 0x40 - (phase & 0x3F);
    } else {
        index = phase & 0x3F;
    }
    quadrant = phase & 0xC0;
    if ((quadrant == 0) || (quadrant == 0xC0)) {
        return gMathCosTable[index];
    }
    return -gMathCosTable[index];
}
/* Call context: actor_find_by_id: unique active project prototype */
void * actor_find_by_id(u8);

Actor *actor_find_with_joints(u8 actorKey, Actor *actor) {
    Actor *found;

    if (actorKey == 0xFF) {
        if (actor->jointMatrices != NULL) {
            return actor;
        }
        return NULL;
    }
    if ((actor != NULL) && (actor->interaction_state != 0) && (actor->unique_id == actorKey)) {
        if (actor->jointMatrices != NULL) {
            return actor;
        }
        return NULL;
    }
    found = actor_find_by_id(actorKey);
    if ((found != NULL) && (found->jointMatrices != NULL)) {
        return found;
    }
    return NULL;
}
/* Call context: matrix_to_fixed: unique active project prototype */
void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

void matrix_build_fixed_scaled(void *matrix, f32 xzScale, f32 yScale, f32 rotationX, f32 rotationY, f32 rotationZ,
                               f32 scaleX, f32 scaleY, f32 scaleZ, f32 x, f32 y, f32 z) {
    f32 mtx[4][4];

    matrix_rotate(mtx, rotationX, rotationY, rotationZ);
    mtx[3][0] = x;
    mtx[3][1] = y;
    mtx[3][2] = z;
    mtx[0][0] *= scaleX * xzScale;
    mtx[0][1] *= scaleY * xzScale;
    mtx[0][2] *= scaleZ * xzScale;
    mtx[1][0] *= scaleX * yScale;
    mtx[1][1] *= scaleY * yScale;
    mtx[1][2] *= scaleZ * yScale;
    mtx[2][0] *= scaleX * xzScale;
    mtx[2][1] *= scaleY * xzScale;
    mtx[2][2] *= scaleZ * xzScale;
    matrix_to_fixed(mtx, (s32)matrix);
}
/* Call context: matrix_to_fixed: unique active declaration in the allowed source */
f32 sqrtf(f32);

#pragma intrinsic(sqrtf)
void matrix_build_look_along(s32 matrix, f32 xzScale, f32 yScale, f32 scaleX, f32 scaleY, f32 scaleZ, f32 x, f32 y,
                             f32 z, f32 targetX, f32 targetY, f32 targetZ) {
    f32 transform[4][4];
    f32 inverseLength;
    f32 forwardX;
    f32 forwardY;
    f32 forwardZ;
    f32 rightX;
    f32 rightZ;
    f32 upX;
    f32 upY;
    f32 upZ;

    forwardX = targetX - x;
    forwardY = targetY - y;
    forwardZ = targetZ - z;
    inverseLength = 1.0f / sqrtf((forwardX * forwardX) + (forwardY * forwardY) + (forwardZ * forwardZ));
    forwardX *= inverseLength;
    forwardY *= inverseLength;
    forwardZ *= inverseLength;
    rightX = forwardZ;
    rightZ = -forwardX;
    inverseLength = 1.0f / sqrtf((rightX * rightX) + (rightZ * rightZ));
    rightX *= inverseLength;
    rightZ *= inverseLength;
    upX = forwardY * rightZ;
    upY = (forwardZ * rightX) - (forwardX * rightZ);
    upZ = -forwardY * rightX;
    inverseLength = 1.0f / sqrtf((upX * upX) + (upY * upY) + (upZ * upZ));
    transform[0][0] = rightX * scaleX * xzScale;
    transform[1][0] = upX * inverseLength * scaleX * yScale;
    transform[2][0] = forwardX * scaleX * xzScale;
    transform[3][0] = x;
    transform[0][1] = 0.0f;
    transform[1][1] = upY * inverseLength * scaleY * yScale;
    transform[2][1] = forwardY * scaleY * xzScale;
    transform[3][1] = y;
    transform[0][2] = rightZ * scaleZ * xzScale;
    transform[1][2] = upZ * inverseLength * scaleZ * yScale;
    transform[2][2] = forwardZ * scaleZ * xzScale;
    transform[3][2] = z;
    transform[0][3] = 0.0f;
    transform[1][3] = 0.0f;
    transform[2][3] = 0.0f;
    transform[3][3] = 1.0f;
    matrix_to_fixed(transform, matrix);
}
/* Call context: matrix_to_fixed: unique active project prototype */
void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

void matrix_build_fixed(s32 matrix, f32 xzScale, f32 yScale, f32 rotationX, f32 rotationY, f32 rotationZ, f32 x,
                        f32 y, f32 z) {
    f32 transform[4][4];

    matrix_rotate(transform, rotationX, rotationY, rotationZ);
    transform[3][0] = x;
    transform[3][1] = y;
    transform[3][2] = z;
    transform[0][0] *= xzScale;
    transform[0][1] *= xzScale;
    transform[0][2] *= xzScale;
    transform[1][0] *= yScale;
    transform[1][1] *= yScale;
    transform[1][2] *= yScale;
    transform[2][0] *= xzScale;
    transform[2][1] *= xzScale;
    transform[2][2] *= xzScale;
    matrix_to_fixed(transform, matrix);
}
/* Call context: matrix_rotate: unique active project prototype */
void matrix_rotate(void *, f32, f32, f32);

void matrix_build(f32 (*matrix)[4], f32 xzScale, f32 yScale, f32 rotationX, f32 rotationY, f32 rotationZ, f32 x,
                  f32 y, f32 z) {
    matrix_rotate(matrix, rotationX, rotationY, rotationZ);
    matrix[3][0] = x;
    matrix[3][1] = y;
    matrix[3][2] = z;
    matrix[0][0] *= xzScale;
    matrix[0][1] *= xzScale;
    matrix[0][2] *= xzScale;
    matrix[1][0] *= yScale;
    matrix[1][1] *= yScale;
    matrix[1][2] *= yScale;
    matrix[2][0] *= xzScale;
    matrix[2][1] *= xzScale;
    matrix[2][2] *= xzScale;
}

void color_palette_random(u8 palette, u8 *red, u8 *green, u8 *blue) {
    ColorRgb *entry;

    entry = gRandomColorPalettes[palette] + (random_u32() & 3);
    *red = entry->red;
    *green = entry->green;
    *blue = entry->blue;
}
s32 actor_animation_is_blending(Actor *actor) {
    s16 *animationHalfwords = (s16 *)actor->animation;

    if (animationHalfwords[0x1E] > 0) {
        return 1;
    }
    return 0;
}

f32 cubic_weight_0(f32 arg0) {
    return (1.0f - arg0) * (arg0 - 2.0f) * arg0 * 0.16666667f;
}
f32 cubic_weight_1(f32 arg0) {
    return (arg0 + 1.0f) * (arg0 - 1.0f) * (arg0 - 2.0f) * 0.5f;
}
f32 cubic_weight_2(f32 arg0) {
    return (2.0f - arg0) * (arg0 + 1.0f) * arg0 * 0.5f;
}

f32 cubic_weight_3(f32 arg0) {
    return (arg0 + 1.0f) * (arg0 - 1.0f) * arg0 * 0.16666667f;
}

Gfx *render_set_geometry_mode(Gfx *gdl, s32 arg1, s32 arg2) {

    if ((~gRenderGeometryModeCleared) & arg2) {
        gSPClearGeometryMode(gdl++, arg2);
        gRenderGeometryModeCleared |= arg2;
    }
    if ((~gRenderGeometryModeSet) & arg1) {
        gSPSetGeometryMode(gdl++, arg1);
        gRenderGeometryModeSet |= arg1;
    }
    return gdl;
}

Gfx *render_set_env_color(Gfx *gdl, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5) {

    if ((arg1 != gRenderEnvRed) || (arg2 != gRenderEnvGreen) || (arg3 != gRenderEnvBlue) ||
         (arg4 != gRenderEnvAlpha)) {
        if (*arg5 == 1) {
            gDPPipeSync(gdl++);
            *arg5 = 0;
        }
        gDPSetEnvColor(gdl++, arg1, arg2, arg3, arg4);
        gRenderEnvRed = arg1;
        gRenderEnvGreen = arg2;
        gRenderEnvBlue = arg3;
        gRenderEnvAlpha = arg4;
    }
    return gdl;
}

Gfx *render_set_prim_color(Gfx *gdl, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 *arg7) {

    if ((arg1 != gRenderPrimMinLevel) || (arg2 != gRenderPrimLodFraction) || (arg3 != gRenderPrimRed) ||
         (arg4 != gRenderPrimGreen) || (arg5 != gRenderPrimBlue) || (arg6 != gRenderPrimAlpha)) {
        if (*arg7 == 1) {
            gDPPipeSync(gdl++);
            *arg7 = 0;
        }
        gDPSetPrimColor(gdl++, arg1, arg2, arg3, arg4, arg5, arg6);
        gRenderPrimMinLevel = arg1;
        gRenderPrimLodFraction = arg2;
        gRenderPrimRed = arg3;
        gRenderPrimGreen = arg4;
        gRenderPrimBlue = arg5;
        gRenderPrimAlpha = arg6;
    }
    return gdl;
}
s32 texture_source_load_with_offset();
u32 texture_get_image(s32, s32, s32, u8);               /* extern */

s32 render_load_texture(s32 gdl, s32 source, s32 frame, s32 wrapMode, s32 offsetS, s32 offsetT,
                        s32 textureIndex, u8 mode, s32 owner, u8 *sync, s32 minUsers) {
    u32 image;

    image = texture_get_image(source, textureIndex, frame >> 16, mode);
    if ((image != gRenderLastTexture) || (wrapMode != gRenderTextureWrapMode) || (offsetS != gRenderTextureOffsetS) ||
         (offsetT != gRenderTextureOffsetT) || (owner != gRenderTextureOwnerKey)) {
        if (*sync == 1) {
            *sync = 0;
        }
        if ((gLevel == LEVEL_W5_THRONE_ROOM) || (gLevel == LEVEL_W2_HARBOUR) || (gLevel == LEVEL_THE_WINDMILL) || (gLevel == LEVEL_W1_WINDMILL_EXPLODED) || (gLevel == LEVEL_W1_BRONTO_CAVERN) || (gMultiplayer != 0)) {
            minUsers = 3;
        }
        gdl = texture_source_load_with_offset(gdl, source, frame >> 8, owner, 0, 0, 0, wrapMode, offsetS, offsetT,
                                              minUsers);
        gRenderLastTexture = image;
        gRenderTextureWrapMode = wrapMode;
        gRenderTextureOffsetS = offsetS;
        gRenderTextureOffsetT = offsetT;
        // rom-evidence: lw $t7,0x0($a0) at 0x15142F9C and sw $t7,0x0($a0) at 0x15142FA4. Using owner here scores 610.
        gRenderTextureOwnerKey = gRenderTextureOwnerKey;
    }
    return gdl;
}

Gfx *render_set_other_mode(Gfx *gdl, s32 arg1, s32 arg2, u8 *arg3) {

    if ((arg1 != gRenderOtherModeHigh) || (arg2 != gRenderOtherModeLow)) {
        if (*arg3 == 1) {
            gDPPipeSync(gdl++);
            *arg3 = 0;
        }
        gDPSetOtherMode(gdl++, arg1 | 0xF, arg2);
        gRenderOtherModeHigh = arg1;
        gRenderOtherModeLow = arg2;
    }
    return gdl;
}
s16 render_combine_mode_key(u8 mode, s32 arg1) {
    return (s16) (0x7FFF - mode);
}

u32 texture_get_image(s32 source, s32 index, s32 frame, u8 mode) {
    u32 image;
    u32 *table;

    switch (mode) {
    case 4:
        image = gFlameJetTexture.image;
        break;
    case 3:
        image = gEffectMode3Texture.image;
        break;
    case 1:
        image = 0;
        break;
    case 2:
        image = gTrailMotionTextureIds[index];
        break;
    case 5:
        image = index;
        break;
    case 6:
        // RULE-EXCEPTION: once-used copy, the reference copies the slot word. Direct image.table[frame] scores 565.
        // 0x151430DC lw $v0,0($a0), 0x151430F0 or $a1,$v0,$zero
        table = ((TextureSource *)source)->image.table;
        if (((TextureSource *)source)->image.id >= 0x10000000U) {
            image = table[frame];
        } else {
            image = ((TextureSource *)source)->image.id;
        }
        break;
    default:
        image = gTextureSources[index].image.table[frame];
        break;
    }
    return image;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void guMtxL2F(f32 [4][4], Mtx *);

void matrix_transform_offset(const f32 *offset, f32 *position, void *matrix) {
    gMatrixOffsetStage = 1;
    if (offset != NULL && (offset[0] != 0.0f || offset[1] != 0.0f || offset[2] != 0.0f)) {
        gMatrixOffsetStage = 2;
        gMatrixOffsetX = offset[0];
        gMatrixOffsetY = offset[1];
        gMatrixOffsetZ = offset[2];
        if (gActorMatricesFixed != 0) {
            f32 transform[4][4];

            gMatrixOffsetStage = 3;
            gMatrixOffsetSourceMatrix = (s32)matrix;
            guMtxL2F(transform, matrix);
            matrix_transform_point(transform, offset[0], offset[1], offset[2],
                                   &position[0], &position[1], &position[2]);
            gMatrixOffsetStage = 4;
        } else {
            gMatrixOffsetStage = 5;
            gMatrixOffsetSourceMatrix = (s32)matrix;
            matrix_transform_point(matrix, offset[0], offset[1], offset[2],
                                   &position[0], &position[1], &position[2]);
            gMatrixOffsetStage = 6;
        }
    } else {
        gMatrixOffsetStage = 7;
        matrix_get_position(matrix, 0, position);
        gMatrixOffsetStage = 8;
    }
    gMatrixOffsetStage = 0;
}
typedef struct ZoneGroundShape {
    s16 x;
    s16 y;
    s16 z;
    s16 radiusX;
    s16 height;
    s16 radiusZ;
    u8 padC[4];
    f32 rotation;
    u8 pad14;
    u8 flags;
} ZoneGroundShape;

void zone_random_ground_point(ZoneGroundShape *shape, f32 *outX, f32 *outZ, f32 *upperY, f32 *lowerY) {
    switch (shape->flags & 3) {
    default:
        *outX = shape->x;
        *outZ = shape->z;
        *upperY = shape->y + shape->height;
        *lowerY = shape->y - shape->height;
        return;
    case 2:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 offsetX;
            f32 offsetZ;

            angle = shape->rotation * 0.7111111f;
            cosine = effect_cos_byte(angle - 0x40);
            sine = effect_cos_byte(angle);
            offsetX = random_fraction() * (2.0f * shape->radiusX) + -shape->radiusX;
            offsetZ = random_fraction() * (2.0f * shape->radiusZ) + -shape->radiusZ;
            *outX = shape->x + (offsetX * sine + offsetZ * cosine);
            *outZ = shape->z + (offsetZ * sine - offsetX * cosine);
            *upperY = shape->y + shape->height;
            *lowerY = shape->y;
        }
        return;
    case 0:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 radius;

            angle = random_u32() & 0xFF;
            cosine = effect_cos_byte(angle - 0x40);
            sine = effect_cos_byte(angle);
            radius = random_fraction() * shape->radiusX;
            *outX = shape->x + radius * sine;
            *outZ = shape->z - radius * cosine;
            *upperY = shape->y + shape->height;
            *lowerY = shape->y;
        }
        return;
    case 1:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 radius;

            angle = random_u32() & 0xFF;
            cosine = effect_cos_byte(angle - 0x40);
            sine = effect_cos_byte(angle);
            radius = random_fraction() * shape->radiusX;
            *outX = shape->x + radius * sine;
            *outZ = shape->z - radius * cosine;
            *upperY = shape->y + shape->height;
            *lowerY = shape->y - shape->height;
        }
        return;
    }
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 cosf(f32);                             /* extern */

void vector_from_yaw_pitch(f32 yawRadians, f32 pitchRadians, f32 length, f32 *out) {
    f32 cosYaw = cosf(yawRadians);
    f32 sinYaw = sinf(yawRadians);
    f32 cosPitch = cosf(pitchRadians);
    f32 sinPitch = sinf(pitchRadians);
    f32 horizontal = length * cosPitch;

    out[0] = horizontal * sinYaw;
    out[1] = -length * sinPitch;
    out[2] = horizontal * cosYaw;
}
f32 cosf(f32);                             /* extern */
f32 sinf(f32);                             /* extern */

void math_polar_to_xz(f32 radians, f32 radius, f32 *outX, f32 *outZ) {
    f32 cosine;
    f32 sine;

    cosine = cosf(radians);
    sine = sinf(radians);
    *outX = radius * sine;
    *outZ = radius * cosine;
}
/* Call context: effect_cos_byte: unique active project prototype */

void math_spherical_to_vector(s16 yaw, s16 pitch, f32 distance, Vec3f *vector) {
    f32 yawCos;
    f32 yawSin;
    f32 pitchCos;
    f32 horizontal;
    f32 vertical;
    f32 pitchSin;
    s32 yawOffset;
    s32 pitchOffset;

    yawCos = effect_cos_byte(yaw);
    yawOffset = yaw;
    yawOffset -= 0x40;
    yawSin = effect_cos_byte(yawOffset);
    pitchCos = effect_cos_byte(pitch);
    pitchOffset = pitch;
    pitchOffset -= 0x40;
    pitchSin = effect_cos_byte(pitchOffset);
    vertical = -distance * pitchSin;
    horizontal = distance * pitchCos;
    vector->x = horizontal * yawSin;
    vector->y = vertical;
    vector->z = horizontal * yawCos;
}
void math_spherical_to_vector_wrapper(s16 yaw, s16 pitch, f32 distance, Vec3f *vector) {
    math_spherical_to_vector(yaw, pitch, distance, vector);
}

void math_polar_to_xy(s16 angleByte, f32 radius, f32 *outX, f32 *outY) {
    f32 cosineY;
    f32 sineX;
    s32 shiftedAngle;

    cosineY = effect_cos_byte(angleByte);
    shiftedAngle = angleByte;
    shiftedAngle -= 0x40;
    sineX = effect_cos_byte(shiftedAngle);
    *outX = radius * sineX;
    *outY = radius * cosineY;
}

void range_clamp(s32 *, s32 *, s32, s32);

Zone *zone_find_last_matching(s32 start, s32 end, u16 matchMask, Zone *pattern) {
    s32 i;
    Zone *result;
    u16 satisfiedMask;
    u16 matchedMask;

    result = 0;
    if (pattern == NULL) {
        return 0;
    }
    range_clamp(&start, &end, 0, gZoneCount);
    for (i = start; i < end; i++) {
        satisfiedMask = 0;
        matchedMask = 0;
        if (matchMask & 1) {
            if (pattern->x == gZones[i].x &&
                pattern->y == gZones[i].y &&
                pattern->z == gZones[i].z) {
                satisfiedMask = 1;
                matchedMask = 1;
            }
        } else {
            satisfiedMask = 1;
        }
        if (matchMask & 2) {
            if (pattern->halfWidth == gZones[i].halfWidth &&
                pattern->height == gZones[i].height &&
                pattern->halfDepth == gZones[i].halfDepth) {
                satisfiedMask |= 2;
                matchedMask |= 2;
            }
        } else {
            satisfiedMask |= 2;
        }
        if (matchMask & 4) {
            if (pattern->pitch == gZones[i].pitch) {
                satisfiedMask |= 4;
                matchedMask |= 4;
            }
        } else {
            satisfiedMask |= 4;
        }
        if (matchMask & 8) {
            if (pattern->yaw == gZones[i].yaw) {
                satisfiedMask |= 8;
                matchedMask |= 8;
            }
        } else {
            satisfiedMask |= 8;
        }
        if (matchMask & 0x10) {
            if (pattern->disabled == gZones[i].disabled) {
                satisfiedMask |= 0x10;
                matchedMask |= 0x10;
            }
        } else {
            satisfiedMask |= 0x10;
        }
        if (matchMask & 0x20) {
            if (pattern->kindAndShape == gZones[i].kindAndShape >> 2) {
                satisfiedMask |= 0x20;
                matchedMask |= 0x20;
            }
        } else {
            satisfiedMask |= 0x20;
        }
        if (matchMask & 0x40) {
            if (pattern->flags == gZones[i].flags) {
                satisfiedMask |= 0x40;
                matchedMask |= 0x40;
            }
        } else {
            satisfiedMask |= 0x40;
        }
        if (matchMask & 0x80) {
            if (pattern->subType == gZones[i].subType) {
                satisfiedMask |= 0x80;
                matchedMask |= 0x80;
            }
        } else {
            satisfiedMask |= 0x80;
        }
        if (matchMask & 0x100) {
            if (pattern->unk_18.w == gZones[i].unk_18.w) {
                satisfiedMask |= 0x100;
                matchedMask |= 0x100;
            }
        } else {
            satisfiedMask |= 0x100;
        }
        if (matchMask & 0x200) {
            if (pattern->unk_1C.w == gZones[i].unk_1C.w) {
                satisfiedMask |= 0x200;
                matchedMask |= 0x200;
            }
        } else {
            satisfiedMask |= 0x200;
        }
        if (matchMask & 0x400) {
            if (pattern->unk_20 == gZones[i].unk_20) {
                satisfiedMask |= 0x400;
                matchedMask |= 0x400;
            }
        } else {
            satisfiedMask |= 0x400;
        }
        if (matchMask & 0x1000) {
            if (satisfiedMask == 0x7FF) {
                result = &gZones[i];
            }
        } else if (matchedMask != 0) {
            result = &gZones[i];
        }
    }
    return result;
}

void range_clamp(s32 *start, s32 *end, s32 lower, s32 upper) {
    s32 diff;
    s32 swapped;
    s32 hi;
    s32 lo;

    if (upper < lower) {
        diff = lower ^ upper;
        swapped = upper ^ diff;
        upper = swapped;
        lower = diff ^ swapped;
    }
    hi = *end;
    lo = *start;
    diff = lo ^ hi;
    if (hi < lo) {
        *start = diff;
        swapped = *end ^ diff;
        *end = swapped;
        lo = (*start ^= swapped);
    }
    if (lo < lower) {
        *start = lower;
    }
    if (upper < *end) {
        *end = upper;
    }
}
s32 math_clamp_s32_in_place(s32 *value, s32 lower, s32 upper) {
    s32 swappedUpper;
    s32 current;

    if (upper < lower) {
        s32 boundsXor = lower ^ upper;
        swappedUpper = upper ^ boundsXor;
        upper = swappedUpper;
        lower = boundsXor ^ swappedUpper;
    }
    current = *value;
    if (current < lower) {
        *value = lower;
        return 1;
    }
    if (upper < current) {
        *value = upper;
        return 2;
    }
    return 0;
}
s32 actor_facing_byte_plus_quarter_turn(u16 *actorHalfwords) {
    return (((s32)actorHalfwords[0x3D] >> 8) + 0x40) & 0xFF;
}
s16 actor_get_aim_heading(Actor *actor) {
    ActorExtension *extension;

    extension = actor->extension;
    if (extension != 0) {
        return (s16)((actor->facingAngle - extension->aimYawOffset) >> 8);
    }
    return (s16)((s32)actor->facingAngle >> 8);
}
f32 vector_length(void *vector) {
    f32 y;
    f32 z;
    f32 x;

    x = ((Vec3f *)vector)->x;
    y = ((Vec3f *)vector)->y;
    z = ((Vec3f *)vector)->z;
    return sqrtf((x * x) + (y * y) + (z * z));
}
typedef struct Game143E94Packet {
    s8 flags;
    u8 pad1;
    s16 lifetime;
    s8 strength;
    s8 viewMask;
    s8 updateCallback;
} Game143E94Packet;

s32 zone_test_actor_by_index(u32, u32);
void camera_shake(Camera *, s32, s32);
void *rumble_effect_create(Game143E94Packet *, s32, u8, s32);


u8 camera_shake_unless_in_zone(s32 preset, s32 zone) {
    u8 success = 0;

    {
        s8 limit = gViewLastIndex + 1;
        s8 index = 0;
        s8 found = 0;
        s8 effect_found;

        while (!found && index < limit) {
            if (gActors[index].health != 0) {
                found = 1;
            } else {
                index++;
            }
        }
        if (found != 0) {
            index = 0;
            effect_found = 0;
            while (!effect_found && index < limit) {
                if (zone_test_actor_by_index(index, zone) == 0) {
                    effect_found = 1;
                } else {
                    index++;
                }
            }
            if (effect_found != 0) {
                Game143E94Packet packet;

                camera_shake(&gCameras[gPlayerViewLastIndex], preset, 1);
                packet.flags = 1;
                packet.lifetime = (random_u32() & 0xF) + 0x14;
                packet.strength = (random_u32() & 3) + 4;
                packet.updateCallback = -1;
                packet.viewMask = 1;
                rumble_effect_create(&packet, 0, 0xFF, 0);
                success = 1;
            }
        }
    }
    return success;
}

s32 texture_animate_frame(u8 textureIndex, s32 *frameStep, s32 *framePosition, u8 flags) {
    s32 boundary;
    s32 result = 0;
    u8 frameCount;

    frameCount = gTextureSources[textureIndex].frames;
    boundary = (frameCount << 16) - 1;
    *framePosition += *frameStep * gFrameTicks;
    if (boundary < *framePosition) {
        if (flags & 1) {
            result = 1;
        } else if (flags & 2) {
            *frameStep = 0;
            *framePosition = boundary;
        } else if (flags & 4) {
            *framePosition = boundary - (*framePosition % boundary);
            *frameStep = -*frameStep;
        } else {
            do {
                *framePosition -= boundary;
            } while (boundary < *framePosition);
        }
    } else if (*framePosition < 0 && !(flags & 8)) {
        if (flags & 0x10) {
            *frameStep = 0;
            *framePosition = 0;
        } else if (flags & 4) {
            *framePosition = -*framePosition % boundary;
            *frameStep = -*frameStep;
        } else {
            do {
                *framePosition += boundary;
            } while (*framePosition < 0);
        }
    }
    return result;
}
void effect_get_prim_color(s16 *outRed, s16 *outGreen, s16 *outBlue, s16 *outAlpha, u8 red, u8 green, u8 blue,
                           s32 colorAlpha, u8 secondRed, u8 secondGreen, u8 secondBlue, u8 alpha, u8 intensity,
                           u8 mode) {
    s16 zeroAlpha;
    s16 zeroBlue;

    switch (mode) {
    case 2:
        *outRed = (s16) secondRed;
        *outGreen = (s16) secondGreen;
        *outBlue = (s16) secondBlue;
        *outAlpha = (s16) alpha;
        return;
    case 0:
        *outAlpha = 0;
        zeroAlpha = *outAlpha;
        *outBlue = zeroAlpha;
        *outGreen = zeroAlpha;
        *outRed = zeroAlpha;
        return;
    case 1:
        *outBlue = 0;
        zeroBlue = *outBlue;
        *outGreen = zeroBlue;
        *outRed = zeroBlue;
        *outAlpha = (s16) alpha;
        return;
    case 3:
        *outRed = (s16) ((s32) (red * intensity) >> 8);
        *outGreen = (s16) ((s32) (green * intensity) >> 8);
        *outBlue = (s16) ((s32) (blue * intensity) >> 8);
        *outAlpha = 0;
        return;
    case 4:
        *outRed = (s16) ((s32) (red * intensity) >> 8);
        *outGreen = (s16) ((s32) (green * intensity) >> 8);
        *outBlue = (s16) ((s32) (blue * intensity) >> 8);
        *outAlpha = 0;
        return;
    default:
        *outRed = (s16) ((s32) (red * intensity) >> 8);
        *outGreen = (s16) ((s32) (green * intensity) >> 8);
        *outBlue = (s16) ((s32) (blue * intensity) >> 8);
        *outAlpha = 0;
        return;
    }
}
void effect_get_env_color(s16 *outRed, s16 *outGreen, s16 *outBlue, s16 *outAlpha, u8 red, u8 green, u8 blue,
                          u8 colorAlpha, u8 secondRed, u8 secondGreen, u8 secondBlue, u8 alpha, u8 intensity,
                          u8 mode) {
    s16 zeroAlpha;
    s16 zeroBlue;
    s16 black;

    switch (mode) {
    case 2:
    case 3:
        *outRed = (s16) red;
        *outGreen = (s16) green;
        *outBlue = (s16) blue;
        *outAlpha = (s16) colorAlpha;
        return;
    case 13:
        *outRed = (s16) red;
        *outGreen = (s16) green;
        *outBlue = (s16) blue;
        *outAlpha = 0;
        return;
    case 0:
        *outAlpha = 0;
        zeroAlpha = *outAlpha;
        *outBlue = zeroAlpha;
        *outGreen = zeroAlpha;
        *outRed = zeroAlpha;
        return;
    case 1:
        *outBlue = (s16) intensity;
        *outGreen = (s16) intensity;
        *outRed = (s16) intensity;
        *outAlpha = 0;
        return;
    case 7:
    case 12:
        *outBlue = 0;
        zeroBlue = *outBlue;
        *outGreen = zeroBlue;
        *outRed = zeroBlue;
        *outAlpha = (s16) alpha;
        return;
    case 8:
        *outBlue = 0;
        black = *outBlue;
        *outGreen = black;
        *outRed = black;
        *outAlpha = (s16) colorAlpha;
        return;
    case 4:
        *outBlue = (s16) intensity;
        *outGreen = (s16) intensity;
        *outRed = (s16) intensity;
        *outAlpha = (s16) ((s32) (colorAlpha * alpha) >> 8);
        return;
    case 5:
        *outBlue = (s16) intensity;
        *outGreen = (s16) intensity;
        *outRed = (s16) intensity;
        *outAlpha = (s16) ((s32) (colorAlpha * alpha) >> 8);
        return;
    case 6:
        *outRed = (s16) red;
        *outGreen = (s16) green;
        *outBlue = (s16) blue;
        *outAlpha = (s16) alpha;
        return;
    case 10:
        *outRed = (s16) secondRed;
        *outGreen = (s16) secondGreen;
        *outBlue = (s16) secondBlue;
        *outAlpha = (s16) alpha;
        return;
    case 11:
        *outRed = (s16) secondRed;
        *outGreen = (s16) secondGreen;
        *outBlue = (s16) secondBlue;
        *outAlpha = (s16) colorAlpha;
        return;
    case 9:
        *outBlue = (s16) intensity;
        *outGreen = (s16) intensity;
        *outRed = (s16) intensity;
        *outAlpha = (s16) alpha;
        return;
    default:
        *outBlue = (s16) intensity;
        *outGreen = (s16) intensity;
        *outRed = (s16) intensity;
        *outAlpha = (s16) ((s32) (colorAlpha * alpha) >> 8);
        return;
    }
}
s32 wrap_to_range(s32 value, s32 upper, s32 lower) {
    if (upper < value) {
        s32 delta = (upper - lower) + 1;
        do {
            value -= delta;
        } while (upper < value);
    }
    if (value < lower) {
        s32 delta = (upper - lower) + 1;
        do {
            value += delta;
        } while (value < lower);
    }
    return value;
}
f32 math_wrap_range(f32 value, f32 upper, f32 lower) {
    if (upper < value) {
        do {
            value -= upper - lower;
        } while (upper < value);
    }
    if (value < lower) {
        do {
            value += upper - lower;
        } while (value < lower);
    }
    return value;
}

f32 zone_get_area(Zone *zone) {
    f32 area;
    s16 halfWidth;
    s32 shape;

    shape = zone->kindAndShape & 3;
    switch (shape) {                              /* irregular */
    default:
        area = 1.0f;
        break;
    case 2:
        area = (f32) (zone->halfWidth * zone->halfDepth) * 4.0f;
        break;
    case 0:
    case 1:
        halfWidth = zone->halfWidth;
        area = (f32) (halfWidth * halfWidth) * 3.1415927f;
        break;
    }
    return area;
}

f32 zone_get_volume(Zone *zone) {
    s16 cylinderRadius;
    f32 sphereRadius;
    f32 volume;

    switch (zone->kindAndShape & 3) {
    case 2:
        volume = zone->halfWidth * zone->height * zone->halfDepth;
        break;
    case 0:
        cylinderRadius = zone->halfWidth;
        volume = (cylinderRadius * cylinderRadius) * 3.1415927f * zone->height;
        break;
    case 1:
        sphereRadius = zone->halfWidth;
        volume = ((sphereRadius * 1.0471976f) * sphereRadius) * sphereRadius;
        break;
    default:
        volume = 1.0f;
        break;
    }
    return volume;
}
void zone_random_point(Zone *zone, f32 *point) {
    f32 halfDepth;
    f32 height;
    f32 halfWidth;
    f32 sinPitch;
    f32 cosPitch;
    f32 sinYaw;
    f32 cosYaw;
    s32 mode;

    halfWidth = zone->halfWidth;
    height = zone->height;
    halfDepth = zone->halfDepth;
    sinPitch = zone->sinPitch;
    cosPitch = zone->cosPitch;
    sinYaw = zone->sinYaw;
    cosYaw = zone->cosYaw;
    mode = zone->kindAndShape & 3;
    switch (mode) {
    default:
        point[0] = zone->x;
        point[1] = zone->y;
        point[2] = zone->z;
        return;
    case 2:
        {
            f32 y;
            f32 x;
            f32 mixed;
            f32 z;
            f32 savedX;
            f32 rotatedZ;

            x = random_fraction() * (2.0f * halfWidth) - halfWidth;
            y = random_fraction() * height;
            z = random_fraction() * (2.0f * halfDepth) - halfDepth;
            savedX = x;
            mixed = y * sinPitch + z * cosPitch;
            x = x * cosYaw + mixed * sinYaw;
            y = y * cosPitch - z * sinPitch;
            point[0] = zone->x + x;
            point[1] = zone->y + y;
            rotatedZ = mixed * cosYaw - savedX * sinYaw;
            point[2] = zone->z + rotatedZ;
        }
        return;
    case 0:
        {
            f32 y;
            f32 x;
            f32 mixed;
            f32 z;
            f32 savedX;
            f32 radius;
            u8 angle;

            radius = random_fraction() * halfWidth;
            angle = random_u32() & 0xFF;
            x = effect_cos_byte(angle - 0x40) * radius;
            y = random_fraction() * height;
            z = effect_cos_byte(angle) * radius;
            savedX = x;
            mixed = y * sinPitch + z * cosPitch;
            x = x * cosYaw + mixed * sinYaw;
            y = y * cosPitch - z * sinPitch;
            point[0] = zone->x + x;
            point[1] = zone->y + y;
            point[2] = zone->z + (mixed * cosYaw - savedX * sinYaw);
        }
        return;
    case 1:
        {
            Vec3f offset;

            vector_from_yaw_pitch(random_fraction() * 6.2831855f, random_fraction() * 6.2831855f,
                          random_fraction() * halfWidth, &offset.x);
            point[0] = zone->x + offset.x;
            point[1] = zone->y + offset.y;
            point[2] = zone->z + offset.z;
        }
        return;
    }
}
f32 vec3f_dot(Vec3f *left, Vec3f *right) {
    return left->x * right->x + left->y * right->y + left->z * right->z;
}

f32 camera_get_view_yaw(s32 view) {
    f32 viewYaw;

    viewYaw = gCameras[view].viewYaw;
    if (viewYaw > 360.0f) {
        do {
            viewYaw -= 360.0f;
        } while (viewYaw > 360.0f);
    }
    if (viewYaw < 0.0f) {
        do {
            viewYaw += 360.0f;
        } while (viewYaw < 0.0f);
    }
    return viewYaw;
}

Vec3f *camera_get_position(s32 view) {
    return &gCameras[view].position;
}

f32 math_wrap_two_pi(f32 radians) {
    f32 hi = 6.2831855f;
    {
        f32 x = radians;
        if (hi < radians) {
            do {
                x -= hi;
            } while (hi < x);
        }
        if (x < 0.0f) {
            do {
                x += hi;
            } while (x < 0.0f);
        }
        return x;
    }
}
f32 math_wrap_degrees(f32 degrees) {
    f32 wrapped;

    wrapped = degrees;
    if (degrees > 360.0f) {
        do {
            wrapped -= 360.0f;
        } while (wrapped > 360.0f);
    }
    if (wrapped < 0.0f) {
        do {
            wrapped += 360.0f;
        } while (wrapped < 0.0f);
    }
    return wrapped;
}
s16 math_wrap_by_255(s16 value) {
    s16 wrapped;

    wrapped = value;
    if (value >= 0x100) {
        do {
            wrapped -= 0xFF;
        } while (wrapped >= 0x100);
    }
    if (wrapped < 0) {
        do {
            wrapped += 0xFF;
        } while (wrapped < 0);
    }
    return wrapped;
}
f32 math_wrap_two_pi(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 angle_difference_radians(f32 first, f32 second) {
    f32 shortest;

    first = math_wrap_two_pi(first);
    {
        f32 difference = fabsf(first - math_wrap_two_pi(second));
    shortest = difference;
    if (3.1415927f < difference) {
        shortest = 6.2831855f - difference;
    }
    return shortest;
    }
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

s32 view_project_point(f32 *world, f32 *screen, f32 *clipZ,
                       f32 *clipW, f32 *inverseW, u8 view) {
    f32 savedZ;
    f32 savedW;
    f32 savedInverseW;
    f32 sx;
    f32 sy;

    if (clipZ == NULL) {
        clipZ = &savedZ;
    }
    if (clipW == NULL) {
        clipW = &savedW;
    }
    if (inverseW == NULL) {
        inverseW = &savedInverseW;
    }
    matrix_transform_point_w(gViewProjectionMatrices[view], world[0], world[1], world[2],
                   screen, screen + 1, clipZ, clipW);
    if ((6000.0f <= *clipW) || (*clipW <= gNearPlane)) {
        return 0;
    }
    if (*clipW != 0.0f) {
        *inverseW = 1.0f / *clipW;
    } else {
        return 0;
    }
    sx = gViews[view].halfWidth;
    sy = gViews[view].halfHeight;
    screen[0] = gViews[view].centerX + (screen[0] * (sx + 5.0f) * *inverseW);
    screen[1] = gViews[view].centerY - (screen[1] * (sy + 5.0f) * *inverseW);
    return 1;
}

void vec3f_cross(Vec3f *, Vec3f *, Vec3f *);

s32 triangle_get_normal(void *triangle, void *outTangent, void *outEdge, void *outNormal) {
    Vec3f vertices[3];
    Vec3f normal;
    Vec3f first_edge;
    Vec3f second_edge;

    if (outNormal == 0) {
        outNormal = &normal;
    }
    vertices[0].x = (f32)((s16 *)triangle)[0];
    vertices[0].y = (f32)((s16 *)triangle)[1];
    vertices[0].z = (f32)((s16 *)triangle)[2];
    vertices[1].x = (f32)((s16 *)triangle)[3];
    vertices[1].y = (f32)((s16 *)triangle)[4];
    vertices[1].z = (f32)((s16 *)triangle)[5];
    vertices[2].x = (f32)((s16 *)triangle)[6];
    vertices[2].y = (f32)((s16 *)triangle)[7];
    vertices[2].z = (f32)((s16 *)triangle)[8];
    if ((vertices[0].x == vertices[1].x) &&
        (vertices[0].y == vertices[1].y) &&
        (vertices[0].z == vertices[1].z)) {
        return 0;
    }
    if ((vertices[0].x == vertices[2].x) &&
        (vertices[0].y == vertices[2].y) &&
        (vertices[0].z == vertices[2].z)) {
        return 0;
    }
    if ((vertices[1].x == vertices[2].x) &&
        (vertices[1].y == vertices[2].y) &&
        (vertices[1].z == vertices[2].z)) {
        return 0;
    }
    first_edge.x = vertices[0].x - vertices[1].x;
    first_edge.y = vertices[0].y - vertices[1].y;
    first_edge.z = vertices[0].z - vertices[1].z;
    second_edge.x = vertices[2].x - vertices[1].x;
    second_edge.y = vertices[2].y - vertices[1].y;
    second_edge.z = vertices[2].z - vertices[1].z;
    vec3f_cross(&first_edge, &second_edge, outNormal);
    vec3f_cross(&first_edge, outNormal, outTangent);
    *(Vec3f *)outEdge = first_edge;
    return 1;
}
void vec3f_cross(Vec3f *left, Vec3f *right, Vec3f *out) {
    out->x = left->y * right->z - left->z * right->y;
    out->y = left->z * right->x - left->x * right->z;
    out->z = left->x * right->y - left->y * right->x;
}
s32 vector_normalize(Vec3f *vector, Vec3f *unit,
    f32 *outLength, f32 *outInverseLength) {
    f32 lengthSquared;
    f32 inverse;

    if (outInverseLength == 0) {
        outInverseLength = &inverse;
    }
    lengthSquared = (vector->x * vector->x) + (vector->y * vector->y) +
                        (vector->z * vector->z);
    if (lengthSquared == 0.0f) {
        return 0;
    }
    if (outLength != 0) {
        *outLength = sqrtf(lengthSquared);
        *outInverseLength = 1.0f / *outLength;
    } else {
        *outInverseLength = 1.0f / sqrtf(lengthSquared);
    }
    unit->x = *outInverseLength * vector->x;
    unit->y = *outInverseLength * vector->y;
    unit->z = *outInverseLength * vector->z;
    return 1;
}
s32 ray_intersect_sphere(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 ray_intersect_sphere_within(void *rayOrigin, void *rayDirection, Vec3f *center, f32 radius,
                                f32 length, Vec3f *firstPoint, Vec3f *secondPoint,
                                f32 *firstDistance, f32 *secondDistance) {
    f32 value;

    if (ray_intersect_sphere(rayOrigin, rayDirection, center, radius, firstPoint, secondPoint,
                             firstDistance, secondDistance) != 0) {
        value = *firstDistance;
        if ((value < 0.0f) && (*secondDistance < 0.0f)) {
            return 0;
        }
        if ((value >= 0.0f) && (*secondDistance < 0.0f)) {
            return 1;
        }
        if (value < length) {
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}
f32 vec3f_dot(Vec3f *, Vec3f *);

s32 ray_intersect_sphere(void *rayOrigin, void *rayDirection, Vec3f *center, f32 radius,
                  Vec3f *firstPoint, Vec3f *secondPoint, f32 *firstDistance, f32 *secondDistance) {
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3f direction;
    Vec3f origin;
    f32 lenSq;
    f32 projection;
    f32 root;
    f32 nearDistance;
    f32 farDistance;
    f32 dot;

    dx = center->x - ((Vec3f *)rayOrigin)->x;
    dy = center->y - ((Vec3f *)rayOrigin)->y;
    dz = center->z - ((Vec3f *)rayOrigin)->z;
    direction = *(Vec3f *)rayDirection;
    origin = *(Vec3f *)rayOrigin;
    projection = dx * direction.x + dy * direction.y + dz * direction.z;
    lenSq = dx * dx + dy * dy + dz * dz;
    if (radius * radius < lenSq - projection * projection) {
        return 0;
    }
    root = sqrtf(radius * radius - (lenSq - projection * projection));
    if (projection < root) {
        root = -root;
    }
    nearDistance = projection - root;
    farDistance = projection + root;
    firstPoint->x = nearDistance * direction.x + origin.x;
    firstPoint->y = nearDistance * direction.y + origin.y;
    firstPoint->z = nearDistance * direction.z + origin.z;
    *firstDistance = nearDistance;
    secondPoint->x = farDistance * direction.x + origin.x;
    secondPoint->y = farDistance * direction.y + origin.y;
    secondPoint->z = farDistance * direction.z + origin.z;
    *secondDistance = farDistance;
    {
        Vec3f delta;

        delta.x = firstPoint->x - ((Vec3f *)rayOrigin)->x;
        delta.y = firstPoint->y - ((Vec3f *)rayOrigin)->y;
        delta.z = firstPoint->z - ((Vec3f *)rayOrigin)->z;
        dot = vec3f_dot(&delta, rayDirection);
    }
    if (dot < 0.0f) {
        return 0;
    }
    return 1;
}

s32 camera_is_within_distance(u8 view, f32 distance, Vec3f *point) {
    f32 dz;
    f32 dx;
    f32 dy;
    Vec3f *position;

    position = camera_get_position((s32) view);
    dx = point->x - position->x;
    dy = point->y - position->y;
    dz = point->z - position->z;
    if ((distance * distance) < ((dx * dx) + (dy * dy) + (dz * dz))) {
        return 0;
    }
    return 1;
}
s32 line_closest_point(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);

void segment_closest_point(Vec3f *origin, Vec3f *delta, Vec3f *point, Vec3f *result,
                           f32 *fractionOut) {
    f32 unusedFraction;
    f32 fraction;

    if (fractionOut == 0) {
        fractionOut = &unusedFraction;
    }
    if (line_closest_point(origin, delta, point, result, fractionOut) != 0) {
        fraction = *fractionOut;
        if (fraction < 0.0f) {
            *result = *origin;
        } else if (fraction > 1.0f) {
            result->x = origin->x + delta->x;
            result->y = origin->y + delta->y;
            result->z = origin->z + delta->z;
        }
    } else {
        *result = *origin;
    }
}
s32 line_closest_point(Vec3f *origin, Vec3f *delta, Vec3f *point, Vec3f *result,
                       f32 *fractionOut) {
    f32 len;
    f32 d0;
    f32 d2;
    f32 dflt;

    if (fractionOut == 0) {
        fractionOut = &dflt;
    }
    len = delta->x * delta->x + delta->y * delta->y + delta->z * delta->z;
    if (len == 0.0f) {
        return 0;
    }
    d0 = delta->x * origin->x + delta->y * origin->y + delta->z * origin->z;
    d2 = delta->x * point->x + delta->y * point->y + delta->z * point->z;
    *fractionOut = (d2 - d0) / len;
    result->x = origin->x + delta->x * *fractionOut;
    result->y = origin->y + delta->y * *fractionOut;
    result->z = origin->z + delta->z * *fractionOut;
    return 1;
}

void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);

void actor_get_aim_vectors(Actor *actor, Vec3f *direction,
                   Vec3f *pitchAxis, Vec3f *tiltedAxis, f32 pitchStep) {
    s16 yaw;
    s16 pitchScale = 200;
    f32 pitch;
    f32 pitchRadians;
    f32 radius;
    f32 yawRadians;

    if (actor->id == 0x96 && actor->extension->matrix_physics != 0) {
        yaw = actor->facingAngle + actor->extension->unk80;
    } else if (actor->extension != NULL) {
        yaw = actor->facingAngle - actor->extension->aimYawOffset;
    } else {
        yaw = actor->facingAngle;
    }
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
    // so its wording and position are a guess, as is the name pitchScale; other always-true tests give the same bytes.
    // Without it 0x15145740 addiu $sp,$sp,-0x40 becomes -0x48. What the ROM does show is pitch stored to sp+0x38 and
    // reloaded at once (0x1514581C, 0x15145820), as for a value set on only one of two paths. pitchUnits has to be
    // declared inside the block. Only this note makes the checker flag it; none of the flagged forms tried gives the ROM bytes.
    if (pitchScale != 0) {
        s16 pitchUnits;

        if (actor->id == 0x96 && actor->extension->matrix_physics != 0) {
            pitchUnits = actor->extension->unk82 + 0x400;
        } else {
            pitchUnits = actor->aimPitch * pitchScale;
        }
        pitch = pitchUnits * 0.0054931640625f;
    }
    yawRadians = yaw * 0.0000958738f;
    pitchRadians = pitch * 0.017453292f;
    math_heading_offset(yaw, 2000.0f, pitch, &direction->x, &direction->z, &direction->y);
    if (pitchAxis != NULL) {
        pitchAxis->y = cosf(pitchRadians) * 1000.0f;
        radius = sinf(pitchRadians) * 1000.0f;
        pitchAxis->x = cosf(yawRadians) * radius;
        pitchAxis->z = sinf(yawRadians) * -radius;
        if (tiltedAxis != NULL) {
            pitchRadians += pitchStep;
            tiltedAxis->y = cosf(pitchRadians) * 1000.0f;
            radius = sinf(pitchRadians) * 1000.0f;
            tiltedAxis->x = cosf(yawRadians) * radius;
            tiltedAxis->z = sinf(yawRadians) * -radius;
        }
    }
}

/* Call context: math_atan2: unique active project prototype */
f32 math_atan2(f32, f32);

void vector_to_yaw_pitch(Vec3f *vector, f32 *outYawDegrees, f32 *outPitchDegrees) {
    f32 z;
    f32 x;

    *outYawDegrees = math_atan2(vector->x, vector->z) * 57.295776f;
    if (outPitchDegrees != 0) {
        x = vector->x;
        z = vector->z;
        *outPitchDegrees = (math_atan2(sqrtf((x * x) + (z * z)), vector->y) * 57.295776f) - 90.0f;
    }
}

f32 math_quarter_circle_height(f32 coordinate, f32 radius, f32 inverseRadius) {
    return gQuarterCircleHeights[(s32) (coordinate * inverseRadius * 100.0f)] * radius;
}
void actor_die_with_fade(Actor *);

void actor_hide_body(Actor *arg0) {
    s32 temp_v0;
    ActorExtension *extension;

    arg0->drawType = 3;
    if (gLevel != LEVEL_WMP_VOLCANO_RACE) {
        if ((gMultiplayer != 0) || (temp_v0 = arg0->interaction_state, (temp_v0 == 5)) || (temp_v0 == 1) || (temp_v0 == 0x15)) {
            extension = arg0->extension;
            arg0->interaction_state = 5;
            if (extension != NULL) {
                extension->currentAction = 0;
            }
        } else {
            actor_die_with_fade(arg0);
        }
    }
}

void actor_get_hit_cylinder(void *, void *, f32 *, f32 *);

typedef struct ActorHitRatios {
    u8 unk_0[0xDC];
    f32 hitRadiusOverHeight;
    f32 hitHeightOverRadius;
} ActorHitRatios;

s32 actor_ray_hits_ellipsoid(Vec3f *rayOrigin, Vec3f *rayDelta, ActorHitRatios *actor,
                             Vec3f *firstPoint, Vec3f *secondPoint, f32 *radiusPtr,
                             f32 *halfHeightPtr, Vec3f *centerPtr) {
    Vec3f position;
    f32 radius;
    f32 height;

    // RULE-EXCEPTION: reuse, radiusPtr takes &radius in its own home
    // (0x15145B04 sw $t7,0x9C($sp)). A separate pointer local scores 2675
    if (radiusPtr != NULL) {
        radiusPtr = &radius;
    }
    // RULE-EXCEPTION: reuse, halfHeightPtr takes &height in its own home
    // (0x15145B34 sw $a3,0xA0($sp)). A separate pointer local scores 1609
    if (halfHeightPtr != NULL) {
        halfHeightPtr = &height;
    }
    // RULE-EXCEPTION: reuse, centerPtr takes &position in $s0 loaded from its home
    // (0x15145B28 addiu $s0,$sp,0x7C). A separate pointer local scores 587
    if (centerPtr != NULL) {
        centerPtr = &position;
    }
    actor_get_hit_cylinder(actor, centerPtr, radiusPtr, halfHeightPtr);
    if (*halfHeightPtr == 0.0f) {
        return 0;
    }
    if (*radiusPtr == 0.0f) {
        return 0;
    }
    {
        Vec3f start;
        Vec3f direction;
        Vec3f center;
        f32 length;
        f32 nearHit;
        f32 farHit;
        f32 scale;
        f32 unscale;

        scale = actor->hitRadiusOverHeight;
        unscale = actor->hitHeightOverRadius;
        start.x = rayOrigin->x;
        start.y = rayOrigin->y * scale;
        start.z = rayOrigin->z;
        direction.x = rayDelta->x;
        direction.y = rayDelta->y * scale;
        direction.z = rayDelta->z;
        {
            f32 inverse;

            if (vector_normalize(&direction, &direction, &length, &inverse) == 0) {
                return 0;
            }
            center.x = centerPtr->x;
            center.y = centerPtr->y * scale;
            center.z = centerPtr->z;
            if (ray_intersect_sphere_within(&start, &direction, &center, *radiusPtr, length,
                                            firstPoint, secondPoint, &nearHit, &farHit) == 0) {
                return 0;
            }
            firstPoint->y *= unscale;
            secondPoint->y *= unscale;
            return 1;
        }
    }
}

s32 placed_object_allows_surface_mark(s32 objectIndex) {
    if (objectIndex < 0) {
        return 1;
    }
    return ((gPlacedObjects[objectIndex].viewMask & 0x80) == 0x80) & 0xFF;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void placed_object_transform_point_list(PlacedObject *object, f32 **offsets, f32 **positions, s32 count) {
    f32 matrix[4][4];
    f32 **src;
    f32 **dst;
    f32 *in;
    f32 *out;

    matrix_rotate(matrix, object->angleX, object->angleY, object->angleZ);
    matrix[3][0] = object->x;
    matrix[3][1] = object->y;
    matrix[3][2] = object->z;
    if (count <= 0) {
        return;
    }
    src = offsets;
    dst = positions;
    do {
        in = *src;
        out = *dst;
        matrix_transform_point(matrix, in[0], in[1], in[2], out, out + 1, out + 2);
        count--;
        src++;
        dst++;
    } while (count > 0);
}
void placed_object_transform_points(PlacedObject *object, Vec3f *offsets, Vec3f *positions, s32 count) {
    f32 matrix[4][4];
    s32 i;

    matrix_rotate(matrix, object->angleX, object->angleY, object->angleZ);
    matrix[3][0] = object->x;
    matrix[3][1] = object->y;
    matrix[3][2] = object->z;
    for (i = 0; count > 0; i++) {
        matrix_transform_point(matrix, offsets[i].x, offsets[i].y, offsets[i].z, &positions[i].x, &positions[i].y,
                               &positions[i].z);
        count--;
    }
}
void matrix_transform_offsets(const f32 **offsets, f32 **positions, void *matrix, s32 count) {
    const f32 *input;
    f32 transform[4][4];
    f32 *output;
    f32 **outputs;

    if (gActorMatricesFixed != 0) {
        guMtxL2F(transform, matrix);
        if (count > 0) {
            const f32 **inputs = offsets;

            outputs = positions;
            do {
                input = *inputs;
                if (input != NULL && (input[0] != 0.0f || input[1] != 0.0f || input[2] != 0.0f)) {
                    output = *outputs;
                    matrix_transform_point(transform, input[0], input[1], input[2], output, output + 1, output + 2);
                } else {
                    matrix_get_position(matrix, 0, *outputs);
                }
                count--;
                inputs++;
                outputs++;
            } while (count > 0);
        }
    } else {
        if (count > 0) {
            const f32 **inputs = offsets;

            outputs = positions;
            do {
                input = *inputs;
                if (input != NULL && (input[0] != 0.0f || input[1] != 0.0f || input[2] != 0.0f)) {
                    output = *outputs;
                    matrix_transform_point(matrix, input[0], input[1], input[2], output, output + 1,
                                           output + 2);
                } else {
                    matrix_get_position(matrix, 0, *outputs);
                }
                count--;
                inputs++;
                outputs++;
            } while (count > 0);
        }
    }
}
s32 vector_get_perpendiculars(f32 *direction, Vec3f *first,
                   Vec3f *second) {
    u8 zero_count;
    u8 nonzero_axis;
    u8 zero_axis;
    u32 second_axis;
    u32 first_axis;
    f32 zero;
    f32 magnitude;
    f32 inverse;

    zero = 0.0f;
    if (zero == direction[0] && zero == direction[1] && zero == direction[2]) {
        return 0;
    }
    zero_count = 0;
    if (zero == direction[0]) {
        zero_count++;
        zero_axis = 0;
    } else {
        nonzero_axis = 0;
    }
    if (zero == direction[1]) {
        zero_count++;
        zero_axis = 1;
    } else {
        nonzero_axis = 1;
    }
    if (zero == direction[2]) {
        zero_count++;
        zero_axis = 2;
    } else {
        nonzero_axis = 2;
    }
    if (zero_count == 2) {
        switch (nonzero_axis) {
        case 0:
            first->x = 0.0;
            first->z = 0.0;
            first->y = 1.0;
            second->x = 0.0;
            second->y = 0.0;
            second->z = 1.0;
            return 1;
        case 1:
            first->y = 0.0;
            first->z = 0.0;
            first->x = 1.0;
            second->x = 0.0;
            second->y = 0.0;
            second->z = 1.0;
            return 1;
        case 2:
            first->y = 0.0;
            first->z = 0.0;
            first->x = 1.0;
            second->x = 0.0;
            second->z = 0.0;
            second->y = 1.0;
            break;
        }
        return 1;
    } else {
        first_axis = 1;
        second_axis = 2;
        if (zero_count == 1 && zero_axis == 2) {
            first_axis = 2;
            second_axis = 1;
        }
        first->x = 1.0;
        ((f32 *)first)[first_axis] = 1.0;
        ((f32 *)first)[second_axis] = -direction[0] - direction[first_axis] / direction[second_axis];
        vec3f_cross(first, (Vec3f *)direction, second);
        vec3f_cross(second, (Vec3f *)direction, first);
        vector_normalize(first, first, &magnitude, &inverse);
        vector_normalize(second, second, &magnitude, &inverse);
    }
    return 1;
}
struct Game18A8F0LightOutput;
Gfx *lights_draw_nearest(Gfx *, s32, s32, s32, s32, u32, struct Game18A8F0LightOutput *, s32,
                   Ambient *, u8 *, s32, u8 *, s32, PointLight **);
Gfx *lights_write_commands(Gfx *, const struct Game18A8F0LightOutput *, u8, u8, const Ambient *);

s32 effect_draw_lights(s32 gdl, EffectLights *lights, u8 mode, Actor *actor,
                   u8 actorKey, s16 viewport, f32 *position, u8 flags, s32 groundMaterial) {
    struct Game18A8F0LightOutput *model;
    Ambient *data;

    model = lights->lights[viewport];
    if (model != 0) {
        data = lights->ambient;
        if (data != 0) {
            if (mode == 1) {
                if (actor != NULL) {
                    if (actor->interaction_state == 0 || actor->unique_id != actorKey ||
                        actor->id == 0xFF || actor->lightCounts[1] == 0) {
                        mode = 2;
                    }
                } else {
                    mode = 0;
                }
            }
            switch (mode) {
                case 1:
                    gdl = (s32)lights_write_commands((Gfx *)gdl, actor->viewLights[viewport],
                        actor->lightCounts[0], actor->lightCounts[1], actor->ambientLight);
                    break;
                case 2:
                    gdl = (s32)lights_write_commands((Gfx *)gdl, (struct Game18A8F0LightOutput *)gLevelLightBuffers[viewport],
                        gLevelLightMax, gLevelLightCount, &gLevelAmbientLights[viewport][gFrameBufferIndex]);
                    break;
                default:
                case 0:
                    gdl = (s32)lights_draw_nearest((Gfx *)gdl, viewport, (s32)position[0],
                        (s32)position[1], (s32)position[2], groundMaterial, model,
                        lights->maxLights, data, &lights->count, lights->mask,
                        NULL, 8 | ((flags & 1) ? 2 : 0) | ((flags & 2) ? 0x10 : 0), NULL);
                    break;
            }
        }
    }
    return gdl;
}

u8 view_mask_is_hidden(s16 *arg0) {
    s32 i = 0;
    s16 mask = 0;
    s32 bits;

    for (; i <= gViewLastIndex; i++) {
        mask |= 1 << i;
    }
    bits = arg0[1] & mask;
    return (bits == 0) & 0xFF;
}
extern void effect_send_event_to_all(s32 arg0, u8 arg1);

void effect_send_actors_swapped_event(Actor *arg0, Actor *arg1) {
    struct {
        void *field0;
        void *field4;
        u8 field8;
        u8 field9;
    } sp1C;

    sp1C.field0 = arg0;
    sp1C.field4 = arg1;
    sp1C.field8 = arg0->unique_id;
    sp1C.field9 = arg1->unique_id;
    effect_send_event_to_all((s32) &sp1C, 0x2D);
}
s32 attachment_resolve_matrices(ActorAttachment *, Actor *, s32 *, s32 *);
ActorAttachment *actor_find_attachment(Actor *, s32, s32);

s32 attachment_transform_points(Actor *actor, ActorAttachment *attachment, s32 joint,
                   const f32 **offsets, f32 **positions, s32 count) {
    f32 (*base)[4][4];
    s32 matrix;
    s32 i;
    s32 selected;
    s32 auxiliary;
    f32 transform[4][4];

    if ((actor == 0) || (attachment == 0) ||
        ((base = actor->jointMatrices) == 0)) {
        return 0;
    }
    if (attachment->model != 0) {
        if (attachment->model->matricesReady == 0) {
            return 0;
        }
        matrix = (s32)attachment->model->matrices[gFrameBufferIndex] + (joint << 6);
    } else if (attachment->parentId) {
        ActorAttachment *parent;

        parent = actor_find_attachment(actor, attachment->parentId, 0);
        if (parent == 0) {
            return 0;
        }
        if (attachment_resolve_matrices(parent, actor, &selected, &auxiliary) == 0) {
            return 0;
        }
        if (parent->model != 0) {
            matrix = (attachment->parentJoint << 6) + selected;
        } else {
            matrix = selected;
        }
    } else if (attachment->matrices != 0) {
        matrix = (s32)attachment->matrices + (gFrameBufferIndex << 6);
    } else {
        matrix_transform_offsets(offsets, positions, base[attachment->joint], count);
        return 1;
    }
    if (matrix != 0) {
        guMtxL2F(transform, (Mtx *)matrix);
        for (i = 0; i < count; i++) {
            matrix_transform_point(transform, offsets[i][0], offsets[i][1], offsets[i][2],
                          positions[i], positions[i] + 1, positions[i] + 2);
        }
    } else {
        return 0;
    }
    return 1;
}



s32 vector_is_in_world(WorldVector *position) {
    f32 hi = 19500.0f;
    {
        f32 x = fabsf(position->x);
        if ((hi < x) || (hi < fabsf(position->z)) || (hi < position->y) || (position->y < -9500.0f)) {
            return 0;
        }
        return 1;
    }
}
f32 random_fraction();                                /* extern */

void effect_update_flicker_value(f32 *timer, f32 maxInterval, f32 *target, f32 low, f32 split, f32 high, f32 blend,
                                 f32 *value) {

    *timer -= gFrameTimeStep;
    if (*timer < 0.0f) {
        *timer = random_fraction() * maxInterval;
        if (random_u32(timer) & 3) {
            *target = (random_fraction() * (split - low)) + low;
        } else {
            *target = (random_fraction() * (high - split)) + split;
        }
    }
    *value = (*target - *value) * blend + *value;
}

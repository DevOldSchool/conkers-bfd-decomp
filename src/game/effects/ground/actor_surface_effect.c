#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/ground/actor_surface_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct SurfaceEffectActorPrefix {
    u8 unk_0[4];
    u8 id;
} SurfaceEffectActorPrefix;

typedef void (*SurfaceEffectHandler)(void *actor);

extern s32 actor_get_surface_effect_row(void *actor, s32 *row);
extern s32 material_get_kind(s32 arg0);

void actor_start_surface_effect(Actor *actor, s32 eventParameter) {
    s32 row;
    SurfaceEffectHandler callback;
    s32 materialKind;
    s32 slot;

    if ((actor != 0) && (actor_get_surface_effect_row(actor, &row) != 0)) {
        materialKind = material_get_kind(actor->groundMaterial);
        switch (materialKind) {
        default:
            slot = 1;
            break;
        case 5:
            if (gLevel == LEVEL_W1_DINO_ARENA) {
                slot = 2;
            } else {
                slot = 1;
            }
            break;
        case 6:
            slot = 3;
            break;
        }
        callback = gSurfaceEffectHandlers[row][slot];
        if (callback != 0) {
            callback(actor);
        }
    }
}

s32 actor_get_surface_effect_row(void *actor, s32 *row) {
    s32 result;

    switch (((SurfaceEffectActorPrefix *)actor)->id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        result = 1;
        *row = 0;
        break;
    case 0x53:
        result = 1;
        *row = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/*
 * This unit's .data from 0x8008F840 to 0x8008F868 plus end-of-object padding to
 * 0x8008F870 (maintainer ruling 2026-12-12, one end fixed): one four-entry
 * handler table per record kind, indexed by the mode 1-3 that actor_start_surface_effect
 * picks, and the kind table that points at them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
SurfaceEffectHandler gFeetDustHandlers[] = { NULL, NULL, actor_feet_dust_create, NULL };
SurfaceEffectHandler gJointDustPairHandlers[] = { NULL, NULL, actor_joint_dust_pair_create, NULL };
SurfaceEffectHandler *gSurfaceEffectHandlers[] = { gFeetDustHandlers, gJointDustPairHandlers };

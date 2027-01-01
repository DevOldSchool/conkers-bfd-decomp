#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/model_4b_facing.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct FacingAngleCommand {
    s16 opcode;
    u16 value;
} FacingAngleCommand;

FacingAngleCommand *model_4b_append_facing_angle(FacingAngleCommand *commands, s32 actorIndex) {
    if (gCutsceneState[0] == 1) {
        return commands;
    }
    commands->opcode = 0x1A;
    commands->value = *(u16 *)((u8 *)&gFirstActorFacingAngle + actorIndex * 0x32C);
    return commands + 1;
}

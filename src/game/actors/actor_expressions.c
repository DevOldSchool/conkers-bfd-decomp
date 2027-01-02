#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_expressions.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

void actor_update_blink_timer(Actor *actor) {
    s32 timer;
    s32 timestep;

    if ((actor->id != 0x2B) && (gCutsceneState[0] != 1)) {
        if ((actor->playerIndex != 0xFF) && (actor->extension->deathStage != 0)) {
            actor->blinkControl[0] = 1;
            actor->blinkControl[1] = 1;
            return;
        }
        if (actor->blinkControl[0] >= 3) {
            actor->blinkControl[0] = 0;
        }
        if (actor->blinkControl[1] >= 3) {
            actor->blinkControl[1] = 0;
        }
        timer = actor->blinkTimer;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
        // only the 1 loaded at 0x1507E340 (addiu $a1,$zero,1); without it the 1 is in $v0 (score 235). Other deleted
        // tests of the timer against an unsigned 1 also score 0, so the original statement is not determined
        if (timer == 1U) {
        }
        timestep = gFrameTicks;
        if (timer >= timestep) {
            actor->blinkTimer = timer - timestep;
            return;
        }
        actor->blinkTimer = 0;
        if (actor->blinkCode[0] != 1) {
            actor->blinkControl[0] ^= 1;
            actor->blinkControl[1] ^= 1;
            if (actor->blinkControl[0] == 0) {
                actor->blinkTimer = (random_u32() % 140U) + 0xA;
                return;
            }
            actor->blinkTimer = 1;
        }
    }
}
/* Descriptive role: actor_update_lady_cog_eye_parts.
 * Models 15/70/76 select paired eye parts from actor +0x6C/+0x6D; set bits
 * in actor +0x94 hide parts. Channel order does not establish left/right.
 * Evidence: docs/evidence/assets/naming/lady_cog_eye_part_semantics.md.
 * Naming only: the excluded candidate remains unmatched.
 */
void actor_update_lady_cog_eye_parts(Actor *actor) {
    s32 i;
    s32 eyePartStates[2];
    u8 modelIndex;
    Actor *actorBytes;

    actorBytes = actor;
    modelIndex = actorBytes->id;
    if ((modelIndex == 0xF) || (modelIndex == 0x46) || (modelIndex == 0x4C)) {
        for (i = 0; i < 2; i++) {
            eyePartStates[i] = actorBytes->blinkCode[i];
            if (eyePartStates[i] >= 0xA) {
                eyePartStates[i] -= 0xA;
                if (eyePartStates[i] == 5) {
                    eyePartStates[i] = 0;
                } else if (eyePartStates[i] == 1) {
                    eyePartStates[i] = 1;
                } else {
                    eyePartStates[i] = 2;
                }
            } else if (eyePartStates[i] < 2) {
                eyePartStates[i] += 1;
            }
        }
        actorBytes->hiddenParts |= 0x7E;
        if (eyePartStates[0] == 0) {
            actorBytes->hiddenParts &= ~8;
        } else if (eyePartStates[0] == 1) {
            actorBytes->hiddenParts &= ~0x10;
        } else {
            actorBytes->hiddenParts &= ~4;
        }
        if (eyePartStates[1] == 0) {
            actorBytes->hiddenParts &= ~0x20;
        } else if (eyePartStates[1] == 1) {
            actorBytes->hiddenParts &= ~0x40;
        } else {
            actorBytes->hiddenParts &= ~2;
        }
    }
}
void actor_remove_attachments_by_id(void *, s32);
void actor_apply_current_expression(Actor *, s32);
ModelExpression *actor_get_expression_record(Actor *, s32);
void actor_dispatch_expression_action(Actor *, s32, s32);
s32 actor_get_expression_count(Actor *);
u8 *actor_get_expression_action_table(Actor *, s32 *);

/* Descriptive role: actor_set_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actor_set_expression(Actor *actor, s32 expressionIndex, s32 morphDurationOverride) {
    ModelExpression *previousExpression;
    u8 *actionIds;

    if (expressionIndex < actor_get_expression_count(actor)) {
        previousExpression = actor_get_expression_record(actor, actor->expression);
        if (previousExpression->actionSelector != 0) {
            actionIds = actor_get_expression_action_table(actor, 0);
            if (actionIds != 0) {
                actor_remove_attachments_by_id(actor, actionIds[previousExpression->actionSelector - 1]);
            }
        }
        actor->expression = expressionIndex;
        actor_apply_current_expression(actor, morphDurationOverride);
        if (morphDurationOverride != 0) {
            actor->morphDuration = morphDurationOverride;
            return;
        }
        actor->morphDuration = actor_get_expression_record(actor, expressionIndex)->morphDuration;
    }
}
/* Semantic role: actor_apply_current_expression, including its action and selectors.
 * See docs/evidence/assets/naming/character_expression_semantics.md; keep the linked symbol stable.
 */
void actor_apply_current_expression(Actor *actor, s32 morphDurationOverride) {
    ModelExpression *expressionRecord;
    u8 value;

    expressionRecord = actor_get_expression_record(actor, actor->expression);
    if (expressionRecord != 0) {
        actor_dispatch_expression_action(actor, expressionRecord->actionSelector, expressionRecord->actionParameterRaw);
        value = expressionRecord->morph;
        if (actor->morph != value) {
            actor->morph = value;
            if (morphDurationOverride == 0) {
                actor->morphDuration = expressionRecord->morphDuration;
            } else {
                actor->morphDuration = morphDurationOverride;
            }
        }
        actor->blinkCode[0] = expressionRecord->blinkCode[0] + 0xA;
        actor->blinkCode[1] = expressionRecord->blinkCode[1] + 0xA;
        value = expressionRecord->texture[0];
        if (value != 0) {
            actor->textureIndex[0] = value;
        } else {
            actor->textureIndex[0] = gModelDescriptors[actor->id]->texture0;
        }
        value = expressionRecord->texture[1];
        if (value != 0) {
            actor->textureIndex[1] = value;
            return;
        }
        actor->textureIndex[1] = gModelDescriptors[actor->id]->texture1;
    }
}

/* Descriptive role: actor_can_update_blink.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 actor_can_update_blink(Actor *actor) {
    s32 representationModelIndex;
    u8 expressionIndex;

    if (actor->health == 0) {
        return 0;
    }
    if (actor->expression == actor->defaultExpression) {
        return 1;
    }
    representationModelIndex = actor_get_override_or_base_representation_model(actor);
    expressionIndex = actor->expression;
    if (representationModelIndex == 0) {
        if (expressionIndex == 0x15) {
            return 1;
        }
    } else if (representationModelIndex == 0x52) {
        return 1;
    }
    return 0;
}

/* The expression timer retains its 0xFFFE/0xFFFF sentinel meanings; 0xFFFE also skips the blink update.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actor_update_expression(Actor *actor) {
    s32 t;

    if (actor->drawType != 2) {
        if (actor->expressionTimer != 0) {
            t = actor->expressionTimer;
            if (t == 0xFFFE) {
                return;
            }
            if (t != 0xFFFF) {
                if (gFrameTicks < t) {
                    actor->expressionTimer = t - gFrameTicks;
                } else {
                    actor->expressionTimer = 0;
                }
            }
        }
        if (actor_can_update_blink(actor) != 0) {
            actor_update_blink_timer(actor);
        }
        if ((actor->expressionTimer == 0) && (actor->expression != actor->defaultExpression)) {
            actor_restore_default_expression(actor);
        }
    }
}
void actor_set_timed_expression(Actor *actor, u8 expression, u8 priority, u16 timer, s32 morphDuration) {
    ModelExpression *previous;

    if ((expression == actor->expression) && (priority == actor->expressionPriority) &&
        (timer == actor->expressionTimer)) {
        return;
    }
    if ((priority == 3) || (actor->expression == actor->defaultExpression) || (actor->expression == expression) ||
        (actor->expressionTimer == 0) || (actor->expressionPriority < priority)) {
        if (expression < actor_get_expression_count(actor)) {
            previous = actor_get_expression_record(actor, actor->expression);
            if (previous->actionSelector != 0) {
                u8 *actionIds = actor_get_expression_action_table(actor, 0);
                if (actionIds != NULL) {
                    actor_remove_attachments_by_id(actor, actionIds[previous->actionSelector - 1]);
                }
            }
            actor->expression = expression;
            actor->expressionTimer = timer;
            actor->expressionPriority = priority;
            actor_apply_current_expression(actor, morphDuration);
        }
    }
}

/* Relocated eight-byte indexed-asset descriptor; field widths are unchanged. */
typedef struct GameAB760ValueRecord {
    s32 dataAddress;
    s32 sizeBytes;
} GameAB760ValueRecord;

/* Descriptive role: actor_get_expression_record.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
ModelExpression *actor_get_expression_record(Actor *actor, s32 expressionIndex) {
    s32 expressionAddress;
    GameAB760ValueRecord *descriptor;

    descriptor = (GameAB760ValueRecord *)gModelDescriptors[actor_get_override_or_base_representation_model(actor)];
    if (descriptor != 0) {
        expressionAddress = (--descriptor)->dataAddress;
        if (expressionAddress != 0) {
            return (ModelExpression *)((expressionIndex * 0xA) + expressionAddress);
        }
    }
    return 0;
}
/* Descriptive role: actor_get_expression_count.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 actor_get_expression_count(Actor *actor) {
    GameAB760ValueRecord *descriptor;
    s32 modelIndex;
    s32 defaultsModelIndex;

    modelIndex = actor->id;
    if (modelIndex != 0x96) {
        defaultsModelIndex = actor_get_override_or_base_representation_model(actor);
    } else {
        defaultsModelIndex = modelIndex;
    }
    if (defaultsModelIndex == 0xFF) {
        return 0;
    }
    descriptor = (GameAB760ValueRecord *)gModelDescriptors[defaultsModelIndex];
    if (descriptor != 0) {
        return (u32)(--descriptor)->sizeBytes / 10U;
    }
    return 0;
}
/* Both calls in actor_look_select_target pass &gActors[ownerIndex] and a zero-based
 * index. The US stub saves the two words but never reads them back. */
void actor_look_target_index_noop(Actor *owner, s32 index) {
}

/* Descriptive role: actor_get_expression_action_table.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
u8 *actor_get_expression_action_table(Actor *actor, s32 *countOut) {
    if (actor_get_override_or_base_representation_model(actor) == 0) {
        if (countOut != 0) {
            *countOut = 5;
        }
        return (u8 *)gExpressionAttachmentSetIds;
    }
    if (countOut != 0) {
        *countOut = 0;
    }
    return 0;
}
u8 *actor_get_expression_action_table(Actor *, s32 *);
s32 actor_add_attachment_set(void *, s32, f32, s32);

/* Descriptive role: actor_dispatch_expression_action.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actor_dispatch_expression_action(Actor *actor, s32 actionSelector, s32 actionParameterRaw) {
    u8 *actionIds;

    if (actionSelector != 0) {
        actionIds = actor_get_expression_action_table(actor, 0);
        if (actionIds != 0) {
            actor_add_attachment_set(actor, actionIds[actionSelector - 1], (f32)actionParameterRaw * 0.001f, 0);
        }
    }
}
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);

/* Descriptive role: actor_restore_default_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actor_restore_default_expression(Actor *actor) {
    actor_set_timed_expression(actor, actor->defaultExpression, 3, 0xFFFF, 0xA);
    actor->expressionPriority = 0;
    actor->expressionTimer = 0;
    if (actor->blinkCode[0] >= 0xA) {
        actor->blinkCode[0] = 0;
        actor->blinkControl[0] = 0;
    }
    if (actor->blinkCode[1] >= 0xA) {
        actor->blinkCode[1] = 0;
        actor->blinkControl[1] = 0;
    }
}
void actor_set_default_expression(Actor *arg0, s32 arg1);

/* Descriptive role: actor_set_default_expression_zero.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void actor_set_default_expression_zero(Actor *actor) {
    actor_set_default_expression(actor, 0);
}

void actor_set_default_expression(Actor *actor, s32 defaultExpression) {
    if (defaultExpression != actor->defaultExpression) {
        actor->defaultExpression = (u8)defaultExpression;
        actor_restore_default_expression(actor);
    }
}

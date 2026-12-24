#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_AB760.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

void func_1507E2B0(struct127 *actor) {
    s32 timer;
    s32 timestep;

    if ((actor->id != 0x2B) && (D_800C35EA[0] != 1)) {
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
        timestep = D_800BE9E4;
        if (timer >= timestep) {
            actor->blinkTimer = timer - timestep;
            return;
        }
        actor->blinkTimer = 0;
        if (actor->blinkCode[0] != 1) {
            actor->blinkControl[0] ^= 1;
            actor->blinkControl[1] ^= 1;
            if (actor->blinkControl[0] == 0) {
                actor->blinkTimer = (func_150ADA20() % 140U) + 0xA;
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
void func_1507E3C0(struct127 *actor) {
    s32 i;
    s32 eyePartStates[2];
    u8 modelIndex;
    struct127 *actorBytes;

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
void func_150302F0(void *, s32);
void func_1507E5C8(struct127 *, s32);
/* One expression of a model. */
typedef struct GameAB760Expression {
    u8 blinkCode[2];
    u8 morph;               // to struct127.unk_134
    u8 morphDuration;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
    u8 texture[2];          // 0 for the model's own
} GameAB760Expression;

u8 *func_1507E908(struct127 *, s32);
void func_1507EA44(struct127 *, s32, s32);
s32 func_1507E968(struct127 *);
u8 *func_1507E9F8(struct127 *, s32 *);

/* Descriptive role: actor_set_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507E500(struct127 *actor, s32 expressionIndex, s32 morphDurationOverride) {
    u8 *previousExpression;
    u8 *actionIds;

    if (expressionIndex < func_1507E968(actor)) {
        previousExpression = func_1507E908(actor, actor->expression);
        if (previousExpression[4] != 0) {
            actionIds = func_1507E9F8(actor, 0);
            if (actionIds != 0) {
                func_150302F0(actor, actionIds[previousExpression[4] - 1]);
            }
        }
        actor->expression = expressionIndex;
        func_1507E5C8(actor, morphDurationOverride);
        if (morphDurationOverride != 0) {
            actor->unk_135 = morphDurationOverride;
            return;
        }
        actor->unk_135 = func_1507E908(actor, expressionIndex)[3];
    }
}
/* Semantic role: actor_apply_current_expression, including its action and selectors.
 * See docs/evidence/assets/naming/character_expression_semantics.md; keep the linked symbol stable.
 */
void func_1507E5C8(struct127 *actor, s32 morphDurationOverride) {
    u8 *expressionRecord;
    u8 value;

    expressionRecord = func_1507E908(actor, actor->expression);
    if (expressionRecord != 0) {
        func_1507EA44(actor, ((GameAB760Expression *)expressionRecord)->unk_04, ((GameAB760Expression *)expressionRecord)->unk_06);
        value = expressionRecord[2];
        if (actor->unk_134 != value) {
            actor->unk_134 = value;
            if (morphDurationOverride == 0) {
                actor->unk_135 = expressionRecord[3];
            } else {
                actor->unk_135 = morphDurationOverride;
            }
        }
        actor->blinkCode[0] = expressionRecord[0] + 0xA;
        actor->blinkCode[1] = expressionRecord[1] + 0xA;
        value = expressionRecord[8];
        if (value != 0) {
            actor->textureIndex[0] = value;
        } else {
            actor->textureIndex[0] = D_800D1C90[actor->id]->texture0;
        }
        value = expressionRecord[9];
        if (value != 0) {
            actor->textureIndex[1] = value;
            return;
        }
        actor->textureIndex[1] = D_800D1C90[actor->id]->texture1;
    }
}

/* Descriptive role: actor_can_update_blink.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 func_1507E6B8(struct127 *actor) {
    s32 representationModelIndex;
    u8 expressionIndex;

    if (actor->health == 0) {
        return 0;
    }
    if (actor->expression == actor->defaultExpression) {
        return 1;
    }
    representationModelIndex = func_150849A0(actor);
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
void func_1507E73C(struct127 *arg0) {
    s32 t;

    if (arg0->unk5 != 2) {
        if (arg0->expressionTimer != 0) {
            t = arg0->expressionTimer;
            if (t == 0xFFFE) {
                return;
            }
            if (t != 0xFFFF) {
                if (D_800BE9E4 < t) {
                    arg0->expressionTimer = t - D_800BE9E4;
                } else {
                    arg0->expressionTimer = 0;
                }
            }
        }
        if (func_1507E6B8(arg0) != 0) {
            func_1507E2B0(arg0);
        }
        if ((arg0->expressionTimer == 0) && (arg0->expression != arg0->defaultExpression)) {
            func_1507EABC(arg0);
        }
    }
}
void func_1507E7E4(struct127 *actor, u8 expression, u8 priority, u16 timer, s32 morphDuration) {
    u8 *previous;

    if ((expression == actor->expression) && (priority == actor->expressionPriority) &&
        (timer == actor->expressionTimer)) {
        return;
    }
    if ((priority == 3) || (actor->expression == actor->defaultExpression) || (actor->expression == expression) ||
        (actor->expressionTimer == 0) || (actor->expressionPriority < priority)) {
        if (expression < func_1507E968(actor)) {
            previous = func_1507E908(actor, actor->expression);
            if (previous[4] != 0) {
                u8 *actionIds = func_1507E9F8(actor, 0);
                if (actionIds != NULL) {
                    func_150302F0(actor, actionIds[previous[4] - 1]);
                }
            }
            actor->expression = expression;
            actor->expressionTimer = timer;
            actor->expressionPriority = priority;
            func_1507E5C8(actor, morphDuration);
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
u8 *func_1507E908(struct127 *actor, s32 expressionIndex) {
    s32 expressionAddress;
    GameAB760ValueRecord *descriptor;

    descriptor = (GameAB760ValueRecord *)D_800D1C90[func_150849A0(actor)];
    if (descriptor != 0) {
        expressionAddress = (--descriptor)->dataAddress;
        if (expressionAddress != 0) {
            return (u8 *)((expressionIndex * 0xA) + expressionAddress);
        }
    }
    return 0;
}
/* Descriptive role: actor_get_expression_count.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 func_1507E968(struct127 *actor) {
    GameAB760ValueRecord *descriptor;
    s32 modelIndex;
    s32 defaultsModelIndex;

    modelIndex = actor->id;
    if (modelIndex != 0x96) {
        defaultsModelIndex = func_150849A0(actor);
    } else {
        defaultsModelIndex = modelIndex;
    }
    if (defaultsModelIndex == 0xFF) {
        return 0;
    }
    descriptor = (GameAB760ValueRecord *)D_800D1C90[defaultsModelIndex];
    if (descriptor != 0) {
        return (u32)(--descriptor)->sizeBytes / 10U;
    }
    return 0;
}
void func_1507E9E8(s32 arg0, s32 arg1) {
}

/* Descriptive role: actor_get_expression_action_table.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
u8 *func_1507E9F8(struct127 *actor, s32 *countOut) {
    if (func_150849A0(actor) == 0) {
        if (countOut != 0) {
            *countOut = 5;
        }
        return (u8 *)D_8009D910;
    }
    if (countOut != 0) {
        *countOut = 0;
    }
    return 0;
}
u8 *func_1507E9F8(struct127 *, s32 *);
s32 func_15083568(void *, s32, f32, s32);

/* Descriptive role: actor_dispatch_expression_action.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507EA44(struct127 *actor, s32 actionSelector, s32 actionParameterRaw) {
    u8 *actionIds;

    if (actionSelector != 0) {
        actionIds = func_1507E9F8(actor, 0);
        if (actionIds != 0) {
            func_15083568(actor, actionIds[actionSelector - 1], (f32)actionParameterRaw * 0.001f, 0);
        }
    }
}
void func_1507E7E4(struct127 *, u8, u8, u16, s32);

/* Descriptive role: actor_restore_default_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507EABC(struct127 *actor) {
    func_1507E7E4(actor, actor->defaultExpression, 3, 0xFFFF, 0xA);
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
void func_1507EB4C(struct127 *arg0, s32 arg1);

/* Descriptive role: actor_set_default_expression_zero.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507EB2C(struct127 *actor) {
    func_1507EB4C(actor, 0);
}

void func_1507EB4C(struct127 *arg0, s32 arg1) {
    if (arg1 != arg0->defaultExpression) {
        arg0->defaultExpression = (u8)arg1;
        func_1507EABC(arg0);
    }
}

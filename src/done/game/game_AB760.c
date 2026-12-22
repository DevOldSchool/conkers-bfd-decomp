#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_AB760.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

/* Attached object at actor +0x31C; only the tested byte is named. */
typedef struct GameAB760Attachment {
    u8 pad0[0x120];
    u8 unk_120;
} GameAB760Attachment;

/* Source-local actor byte view; channel order is numeric, not left/right.
 * The expression timer retains its 0xFFFE/0xFFFF sentinel meanings.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
typedef struct GameAB760State {
    u8 pad0[0x4];
    u8 modelIndex;
    u8 unk_5;
    u8 pad6[0x64];
    u8 blinkControl0;
    u8 blinkControl1;
    u8 blinkCode0;
    u8 blinkCode1;
    u8 unk_6E;
    u8 expression;
    u8 field_70;
    u8 expressionPriority;
    u16 expressionTimer;
    u8 pad74[0xB3];
    u8 unk_127;
    u8 pad128[0x1F4];
    GameAB760Attachment *unk_31C;
} GameAB760State;
extern u8 D_800C35EA;
extern s32 D_800BE9E4;

void func_1507E2B0(GameAB760State *actor) {
    s32 timer;
    s32 timestep;

    if ((actor->modelIndex != 0x2B) && (D_800C35EA != 1)) {
        if ((actor->unk_127 != 0xFF) && (actor->unk_31C->unk_120 != 0)) {
            actor->blinkControl0 = 1;
            actor->blinkControl1 = 1;
            return;
        }
        if (actor->blinkControl0 >= 3) {
            actor->blinkControl0 = 0;
        }
        if (actor->blinkControl1 >= 3) {
            actor->blinkControl1 = 0;
        }
        timer = actor->unk_6E;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
        // only the 1 loaded at 0x1507E340 (addiu $a1,$zero,1); without it the 1 is in $v0 (score 235). Other deleted
        // tests of the timer against an unsigned 1 also score 0, so the original statement is not determined
        if (timer == 1U) {
        }
        timestep = D_800BE9E4;
        if (timer >= timestep) {
            actor->unk_6E = timer - timestep;
            return;
        }
        actor->unk_6E = 0;
        if (actor->blinkCode0 != 1) {
            actor->blinkControl0 ^= 1;
            actor->blinkControl1 ^= 1;
            if (actor->blinkControl0 == 0) {
                actor->unk_6E = (func_150ADA20() % 140U) + 0xA;
                return;
            }
            actor->unk_6E = 1;
        }
    }
}
/* Descriptive role: actor_update_lady_cog_eye_parts.
 * Models 15/70/76 select paired eye parts from actor +0x6C/+0x6D; set bits
 * in actor +0x94 hide parts. Channel order does not establish left/right.
 * Evidence: docs/evidence/assets/naming/lady_cog_eye_part_semantics.md.
 * Naming only: the excluded candidate remains unmatched.
 */
void func_1507E3C0(void *actor) {
    s32 i;
    s32 eyePartStates[2];
    u8 modelIndex;
    u8 *actorBytes;

    actorBytes = actor;
    modelIndex = actorBytes[4];
    if ((modelIndex == 0xF) || (modelIndex == 0x46) || (modelIndex == 0x4C)) {
        for (i = 0; i < 2; i++) {
            eyePartStates[i] = actorBytes[0x6C + i];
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
        *(s32 *)(actorBytes + 0x94) |= 0x7E;
        if (eyePartStates[0] == 0) {
            *(s32 *)(actorBytes + 0x94) &= ~8;
        } else if (eyePartStates[0] == 1) {
            *(s32 *)(actorBytes + 0x94) &= ~0x10;
        } else {
            *(s32 *)(actorBytes + 0x94) &= ~4;
        }
        if (eyePartStates[1] == 0) {
            *(s32 *)(actorBytes + 0x94) &= ~0x20;
        } else if (eyePartStates[1] == 1) {
            *(s32 *)(actorBytes + 0x94) &= ~0x40;
        } else {
            *(s32 *)(actorBytes + 0x94) &= ~2;
        }
    }
}
void func_150302F0(void *, s32);
void func_1507E5C8(u8 *, s32);
u8 *func_1507E908(void *, s32);
void func_1507EA44(void *, s32, s32);
s32 func_1507E968(void *);
u8 *func_1507E9F8(void *, s32 *);
extern void *D_800D1C90[];

/* Descriptive role: actor_set_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507E500(u8 *actor, s32 expressionIndex, s32 morphDurationOverride) {
    u8 *previousExpression;
    u8 *actionIds;

    if (expressionIndex < func_1507E968(actor)) {
        previousExpression = func_1507E908(actor, actor[0x6F]);
        if (previousExpression[4] != 0) {
            actionIds = func_1507E9F8(actor, 0);
            if (actionIds != 0) {
                func_150302F0(actor, actionIds[previousExpression[4] - 1]);
            }
        }
        actor[0x6F] = expressionIndex;
        func_1507E5C8(actor, morphDurationOverride);
        if (morphDurationOverride != 0) {
            actor[0x135] = morphDurationOverride;
            return;
        }
        actor[0x135] = func_1507E908(actor, expressionIndex)[3];
    }
}
/* Semantic role: actor_apply_current_expression, including its action and selectors.
 * See docs/evidence/assets/naming/character_expression_semantics.md; keep the linked symbol stable.
 */
void func_1507E5C8(u8 *actor, s32 morphDurationOverride) {
    u8 *expressionRecord;
    u8 value;

    expressionRecord = func_1507E908(actor, actor[0x6F]);
    if (expressionRecord != 0) {
        func_1507EA44(actor, expressionRecord[4], *(u16 *)(expressionRecord + 6));
        value = expressionRecord[2];
        if (value != actor[0x134]) {
            actor[0x134] = value;
            if (morphDurationOverride == 0) {
                actor[0x135] = expressionRecord[3];
            } else {
                actor[0x135] = morphDurationOverride;
            }
        }
        actor[0x6C] = expressionRecord[0] + 0xA;
        actor[0x6D] = expressionRecord[1] + 0xA;
        value = expressionRecord[8];
        if (value != 0) {
            actor[0x68] = value;
        } else {
            actor[0x68] = *((u8 *)D_800D1C90[actor[4]] + 0x3B);
        }
        value = expressionRecord[9];
        if (value != 0) {
            actor[0x69] = value;
            return;
        }
        actor[0x69] = *((u8 *)D_800D1C90[actor[4]] + 0x3C);
    }
}

/* Descriptive role: actor_can_update_blink.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
s32 func_1507E6B8(void *actor) {
    s32 representationModelIndex;
    u8 expressionIndex;

    if (*(u8 *)((u8 *)actor + 0x1CA) == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)actor + 0x70) == *(u8 *)((u8 *)actor + 0x6F)) {
        return 1;
    }
    representationModelIndex = func_150849A0(actor);
    expressionIndex = *(u8 *)((u8 *)actor + 0x6F);
    if (representationModelIndex == 0) {
        if (expressionIndex == 0x15) {
            return 1;
        }
    } else if (representationModelIndex == 0x52) {
        return 1;
    }
    return 0;
}

void func_1507E73C(GameAB760State *arg0) {
    s32 t;

    if (arg0->unk_5 != 2) {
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
        if ((arg0->expressionTimer == 0) && (arg0->expression != arg0->field_70)) {
            func_1507EABC(arg0);
        }
    }
}
void func_1507E7E4(GameAB760State *actor, u8 expression, u8 priority, u16 timer, s32 morphDuration) {
    u8 *previous;

    if ((expression == actor->expression) && (priority == actor->expressionPriority) &&
        (timer == actor->expressionTimer)) {
        return;
    }
    if ((priority == 3) || (actor->expression == actor->field_70) || (actor->expression == expression) ||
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
            func_1507E5C8((u8 *)actor, morphDuration);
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
u8 *func_1507E908(void *actor, s32 expressionIndex) {
    s32 expressionAddress;
    GameAB760ValueRecord *descriptor;

    descriptor = D_800D1C90[func_150849A0(actor)];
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
s32 func_1507E968(void *actor) {
    GameAB760ValueRecord *descriptor;
    s32 modelIndex;
    s32 defaultsModelIndex;

    modelIndex = *(u8 *)((u8 *)actor + 4);
    if (modelIndex != 0x96) {
        defaultsModelIndex = func_150849A0(actor);
    } else {
        defaultsModelIndex = modelIndex;
    }
    if (defaultsModelIndex == 0xFF) {
        return 0;
    }
    descriptor = D_800D1C90[defaultsModelIndex];
    if (descriptor != 0) {
        return (u32)(--descriptor)->sizeBytes / 10U;
    }
    return 0;
}
void func_1507E9E8(s32 arg0, s32 arg1) {
}
extern u8 D_8009D910[];

/* Descriptive role: actor_get_expression_action_table.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
u8 *func_1507E9F8(void *actor, s32 *countOut) {
    if (func_150849A0(actor) == 0) {
        if (countOut != 0) {
            *countOut = 5;
        }
        return D_8009D910;
    }
    if (countOut != 0) {
        *countOut = 0;
    }
    return 0;
}
u8 *func_1507E9F8(void *, s32 *);
s32 func_15083568(void *, s32, f32, s32);
extern f32 D_8009B8A0;

/* Descriptive role: actor_dispatch_expression_action.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507EA44(void *actor, s32 actionSelector, s32 actionParameterRaw) {
    u8 *actionIds;

    if (actionSelector != 0) {
        actionIds = func_1507E9F8(actor, 0);
        if (actionIds != 0) {
            func_15083568(actor, actionIds[actionSelector - 1], (f32)actionParameterRaw * D_8009B8A0, 0);
        }
    }
}
void func_1507E7E4(GameAB760State *, u8, u8, u16, s32);

/* Descriptive role: actor_restore_default_expression.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507EABC(GameAB760State *actor) {
    func_1507E7E4(actor, actor->field_70, 3, 0xFFFF, 0xA);
    actor->expressionPriority = 0;
    actor->expressionTimer = 0;
    if (actor->blinkCode0 >= 0xA) {
        actor->blinkCode0 = 0;
        actor->blinkControl0 = 0;
    }
    if (actor->blinkCode1 >= 0xA) {
        actor->blinkCode1 = 0;
        actor->blinkControl1 = 0;
    }
}
void func_1507EB4C(GameAB760State *arg0, s32 arg1);

/* Descriptive role: actor_set_default_expression_zero.
 * Evidence: docs/evidence/assets/naming/character_expression_semantics.md.
 */
void func_1507EB2C(GameAB760State *actor) {
    func_1507EB4C(actor, 0);
}

void func_1507EB4C(GameAB760State *arg0, s32 arg1) {
    if (arg1 != arg0->field_70) {
        arg0->field_70 = (u8)arg1;
        func_1507EABC(arg0);
    }
}

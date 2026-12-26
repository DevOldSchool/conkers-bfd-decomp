#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_command.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_58F80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

typedef struct Game58F80Command { u32 first, second; } Game58F80Command;
void *actor_draw_sprite(void *, s32);
s32 actor_draw(s32, s32, s32, s32, s32);
void *func_150368C4(s32, s32, s32);
s32 attachment_draw_all(s32, s32, s32);

Game58F80Command *actor_draw_all(Game58F80Command *commands, s32 mode, s16 viewport) {
    Actor *actor;
    s32 index;
    s32 active;

    { Game58F80Command *opening = commands++; opening->first = 0xDE000000; opening->second = (u32)D_80084160; }
    actor = gActors;
    for (index = 0; index != 25; index++, actor++) {
        gLastActivity = (index & 0xFFFFFF) | 0x01000000;
        active = actor->interaction_state;
        if (active == 0 || actor->drawType == 3 || actor->drawType == 5) continue;
        if (actor->drawType == 2) {
            if (mode != 2) continue;
        } else if (actor->id == 0xFF) continue;
        if (mode == 6) {
            if (actor->drawType != 7) continue;
        } else if (mode == 0) {
            if (!((actor->groundMaterial >> 9) & 1)) continue;
        } else if (mode == 1) {
            if (actor->drawType == 7 || actor->drawType == 1) continue;
            if (actor->drawType == 0 && actor_get_view_opacity(actor, viewport) < 0xFF) continue;
        } else if (mode == 2 && actor->drawType != 2) {
            if (actor->drawType == 7 || (actor->drawType != 0 && actor->drawType != 1)) continue;
            if (actor->drawType == 0 && actor_get_view_opacity(actor, viewport) == 0xFF) continue;
        }
        if (actor->drawType == 2) {
            commands = actor_draw_sprite(commands, index);
        } else {
            commands = (Game58F80Command *)actor_draw((s32)commands, index, viewport, mode, 0);
            if (index == 0) commands = func_150368C4((s32)commands, index, viewport);
        }
    }
    gLastActivity = 0x01FFFFFF;
    if (mode == 1) commands = (Game58F80Command *)attachment_draw_all((s32)commands, viewport, 0);
    else if (mode == 2) commands = (Game58F80Command *)attachment_draw_all((s32)commands, viewport, 1);
    else if (mode == 6) commands = (Game58F80Command *)attachment_draw_all((s32)commands, viewport, 2);
    { Game58F80Command *closing = commands++; closing->first = 0xDE000000; closing->second = (u32)D_80084190; }
    gLastActivity = 0;
    return commands;
}
void func_150345E4(s32);
void func_1502DF38(s32, s32);
void func_1502C608(s32);
void actor_update_visibility(s32);
void func_1502F264(s32);
void actor_apply_representation_override(Actor *);
void func_1503A08C(void *);
void func_1503A830(void *);
void func_1503DF48(s32);
void actor_build_vertices(void *);
s32 func_1517AD00(s32, s32, s32);
void func_1502EEF4(s32);
void func_1502EAFC(Actor *);

void func_1502BD84(Actor *actor, s32 arg1) {
    s32 type;

    type = actor->drawType;
    actor->jointMatrices = 0;
    if (type == 5) {
        func_1502DF38(arg1, 1);
        return;
    }
    if (actor->id == 0xFF || type == 3) {
        return;
    }
    if (type == 2) {
        func_1502C608(arg1);
        return;
    }
    if (actor->representationOverride != 0) {
        actor_apply_representation_override(actor);
    }
    actor_update_visibility(arg1);
    func_1502DF38(arg1, 0);
    func_1503A08C(actor);
    if (actor->jointMatrices == 0) {
        actor->motionFlags = 2;
    } else {
        func_150345E4(arg1);
        func_1503A830(actor);
    }
    if (D_800C666F[arg1 * 0x10] != 0) {
        func_1503DF48(arg1);
    }
    if (actor->interaction_state == 0) {
        return;
    }
    func_1502EEF4(arg1);
    func_1502F264(arg1);
    if (actor->unk_A4 != 0) {
        func_1502EAFC(actor);
    }
    if (actor->noShoveFlags & 0x4000) {
        actor_build_vertices(actor);
    }
    if (actor->morphBlend == 0) {
        return;
    }
    func_1517AD00(actor->unk_134, actor->unk_135, arg1);
}
void bzero(void *, s32);
void func_1503F964(void);
void func_1502BD84(Actor *, s32);
void func_1502F3C8(void);
void func_1502F948(Actor *);
void func_15030468(void);
void func_1507C22C(s32);

void func_1502BEE4(void) {
    s32 i;
    s32 j;
    s32 active;
    Actor *actor;
    Actor *owner;
    s16 flag;
    u8 ordered[25];
    u8 depth[25];
    s32 count;
    s32 maximum;

    func_1503F964();
    gActorMatricesFixed = 0;
    maximum = 0;
    D_800C3E74 = 0;
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        flag = actor->platformIndexPlusOne;
        if (flag != 0) {
            D_800C3E74 |= 1 << (flag + 31);
        }
    }
    bzero(depth, 25);
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        active = actor->interaction_state;
        if (active != 0) {
            if (actor->parentIndexPlusOne != 0) {
                owner = actor;
                depth[i] = 0;
                while (owner->parentIndexPlusOne != 0) {
                    owner = &gActors[owner->parentIndexPlusOne - 1];
                    depth[i]++;
                }
                if (maximum < depth[i]) {
                    maximum = depth[i];
                }
            } else {
                func_1502BD84(actor, i);
            }
        }
    }
    count = 0;
    if (maximum != 0) {
        for (i = 1; i <= maximum; i++) {
            for (j = 0; j < 25; j++) {
                if (i == depth[j]) {
                    ordered[count++] = j;
                }
            }
        }
        for (i = 0; i < count; i++) {
            func_1502BD84(&gActors[ordered[i]], ordered[i]);
        }
    }
    func_1502F3C8();
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        if (actor->interaction_state != 0) {
            func_1502F948(actor);
        }
    }
    func_15030468();
    if (gPaused == 0) {
        func_1507C22C(0);
    }
    D_800C3E70 = 0;
}



s32 cutscene_controls_actor(void *);
void *func_1510D970(s32, s32, s32, s32, s32);

void func_1502C1A4(void) {
    s32 index;
    s32 needed;
    s32 flag;
    u8 *effect;
    Actor *actor;

    actor = gActors; do {
        flag = actor->interaction_state;
        if (flag != 0) {
            flag = actor->id;
            needed = 0;
            if (actor->drawType != 3 && flag != 0xFF &&
                actor->unk123 == 0 && (actor->drawFlags & 0x10) != 0x10 &&
                actor->shadowSize != 0 && actor->parentIndexPlusOne == 0 &&
                (gCutsceneActorsOnly == 0 || D_800C3656[0] != 0 || cutscene_controls_actor(actor) != 0) &&
                (actor->unk88 == 0 || actor->rootOffsetY >= -150)) {
                index = 0;
                if (gViewLastIndex >= 0) {
                    do {
                        if (actor_get_view_opacity(actor, index) != 0) {
                            needed = 1;
                        }
                        index++;
                    } while (gViewLastIndex >= index);
                }
            }
            if (needed != 0) {
                if (actor->groundShadow == 0) {
                    s32 kind;
                    if (actor->id == 0x4D) {
                        kind = 2;
                        flag = 1;
                    } else {
                        kind = 0;
                        flag = 0;
                    }
                    effect = func_1510D970(0, (s32)actor, kind, 0, flag);
                    actor->groundShadow = effect;
                }
            } else {
                effect = actor->groundShadow;
                if (effect != 0) {
                    effect_destroy(effect);
                    actor->groundShadow = 0;
                }
            }
        }
        actor++;
    } while (actor != &D_800D121C);
}
void matrix_array_to_fixed(void *, u16);

void func_1502C380(void) {
    f32 (**destination)[4][4];

    destination = &D_800C3E88;
    *destination = D_800C3E80[gFrameBufferIndex];
    D_800C3E8C = (s32)*destination;
    D_800C3E7A = 0;
}

u8 func_1502C3BC(s32 arg0) {
    u8 var_v1;

    var_v1 = D_800CC406[arg0 * 0x32C];
    if ((s32)var_v1 >= 0x46) {
        var_v1 = 0xB;
    }
    return var_v1;
}
typedef struct Game58F80Sprite {
    s16 x, y, z;
    s16 width, height;
    u8 alpha, green, blue, mode;
    void *output;
} Game58F80Sprite;
s32 texture_source_load();
void *func_15095760(void *, s16 *);

void *actor_draw_sprite(void *arg0, s32 arg1) {
    Game58F80Sprite sprite;
    s32 width;
    s32 height;
    s32 texture;
    u8 scale;
    s16 angle;
    s32 alpha;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x54(sp) that no instruction touches; without this local the frame is 0x78 not 0x80 (score 220)
    s32 half;

    if (gPaused != 0) {
        return arg0;
    }
    alpha = gActors[arg1].opacity;
    scale = gActors[arg1].spriteSize;
    angle = gActors[arg1].spriteFrame;
    if (alpha == 0) {
        return arg0;
    }
    height = width = scale * 19;
    if (gActors[arg1].interaction_state == 3) {
        height = width = scale * 15;
    }
    texture = func_1502C3BC(arg1);
    // RULE-EXCEPTION: layout, these two command blocks stay on one line each; the multi-line form scores 180
    { Game58F80Command *opening = arg0; arg0 = opening + 1; opening->first = 0xDE000000; opening->second = (u32)D_800873D0; }
    { Game58F80Command *sync = arg0; arg0 = sync + 1; sync->first = 0xE7000000; sync->second = 0; }
    // RULE-EXCEPTION: empty test, compiler-deleted block boundary before the call: without it the actor base lands in $t1 not $t0 from 0x1502C458 (score 2902); `arg0 != NULL` also scores 0
    if (arg0 == NULL) {
    }
    arg0 = (void *)texture_source_load(arg0, D_8008CA4C[texture], angle, &sprite, 0, 0, 0, 2, 3);
    sprite.x = gActors[arg1].x_position;
    half = scale / 2;
    sprite.y = gActors[arg1].y_position + half;
    sprite.mode = 0;
    sprite.alpha = alpha;
    sprite.width = width;
    sprite.height = height;
    sprite.z = gActors[arg1].z_position;
    arg0 = func_15095760(arg0, &sprite.x);
    // RULE-EXCEPTION: layout, the multi-line form of this block scores 60
    { Game58F80Command *closing = arg0; arg0 = closing + 1; closing->first = 0xDE000000; closing->second = (u32)D_80087408; }
    return arg0;
}

void func_1502C608(s32 arg0) {
    s32 limit;
    s16 pos;
    s16 delta;

    if (gPaused == 0) {
        pos = gActors[arg0].spriteFrame;
        delta = gActors[arg0].spriteFrameStep;
        if (gActors[arg0].opacity != 0) {
            limit = D_8008CA4C[func_1502C3BC(arg0)]->frames << 8;
            pos += delta;
            if (pos >= limit) {
                pos -= limit;
            } else if (pos < 0) {
                pos += limit;
            }
            gActors[arg0].spriteFrame = pos;
        }
    }
}

void actor_assign_model(s32, s32, s32);

/* Semantic role: actor_update_distance_representation.
 * With override +1C9 zero, choose from the automatic prefix by view distance,
 * subject to kind, state, actor +3C and count checks; record applied ordinal +1C8.
 * These conditions do not establish unconditional distance bands.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_update_distance_representation(s32 arg0, s16 arg1, s32 arg2) {
    Camera *view;
    f32 delta;
    f32 distance;
    s32 selected;
    s32 maximum;
    s32 model;
    f32 ranges[4];
    u8 modelId;
    Actor *actor;

    actor = (Actor *)((u32)gActors + arg0 * 0x32C);
    view = gCameras + arg1;
    if (actor->representationOverride == 0 && actor->drawType != 7) {
        ranges[0] = 500.0f;
        ranges[1] = 730.0f;
        ranges[2] = 1500.0f;
        ranges[3] = 2000.0f;
        maximum = actor->automaticRepresentationCount - 1;
        if (maximum != -1) {
            model = actor_get_override_or_base_representation_model(actor);
            delta = view->position.x - actor->x_position;
            distance = delta * delta;
            delta = view->position.y - actor->y_position;
            delta *= delta;
            distance += delta;
            delta = view->position.z - actor->z_position;
            delta *= delta;
            distance += delta;
            if (distance < ranges[0] * ranges[0]) {
                selected = 0;
            } else if (distance < ranges[1] * ranges[1]) {
                selected = 1;
            } else if (distance < ranges[2] * ranges[2]) {
                selected = 2;
            } else if (distance < ranges[3] * ranges[3]) {
                selected = 3;
            } else {
                selected = 4;
            }
            if (selected >= 2 && actor->xz_velocity < 3.0f) {
                selected--;
            }
            if (model != 0) {
                if (model == 0x5A && selected == 0) {
                    selected = 1;
                }
            } else if (gMultiplayer != 0) {
                selected = 1;
            }
            if (gCutsceneState[0] == 1) {
                selected = 0;
            }
            if (maximum < selected) {
                selected = maximum;
                if (maximum < 0) {
                    selected = 0;
                }
            }
            if (selected != -1 && selected != actor->representationIndex) {
                modelId = actor->representationModels[selected];
                actor_assign_model(arg0, modelId, 0);
                actor->representationIndex = selected;
            }
        }
    }
}

void actor_update_distance_representation(s32, s16, s32);
void func_1502D54C(s32, void *);
void func_1502D630(Actor *, s32 *, s32);
void *actor_draw_model(Game58F80Command *, s32, void *, s32, s32, s32 *, s32, s32);
u8 actor_get_override_or_last_automatic_model(void *, s32 *);

s32 actor_draw(s32 gdl, s32 arg1, s32 viewport, s32 arg3, s32 arg4) {
    s32 selected;
    s32 opacity;
    s32 color[4];
    s32 mask;
    s32 model;
    s32 original;
    s32 exceeded;

    original = gdl;
    if (gCutsceneActorsOnly != 0 && D_800C3656[0] == 0 &&
        cutscene_controls_actor((&gActors[arg1])) == 0) {
        return gdl;
    }
    mask = 1 << viewport;
    if (mask == (gActors[arg1].hiddenViews & mask)) {
        return gdl;
    }
    if (actor_get_view_opacity((&gActors[arg1]), viewport) == 0) {
        return gdl;
    }
    if (gActors[arg1].jointMatrices == 0) {
        return gdl;
    }
    if (arg3 != 4 && arg3 != 5 && arg3 != 3) {
        actor_update_distance_representation(arg1, viewport, arg3);
        selected = gActors[arg1].representationIndex;
    } else {
        actor_get_override_or_last_automatic_model((&gActors[arg1]), &selected);
    }
    func_1502D54C(arg1, color);
    if (gSceneHeader->fogEnd != 0) {
        func_1502D630((&gActors[arg1]), color, viewport);
    } else {
        color[3] = 0xFF;
    }
    opacity = actor_get_view_opacity((&gActors[arg1]), viewport);
    if (opacity < 0xFF && gActors[arg1].camera != NULL && gActors[arg1].camera->movementMode == 0x100 &&
        viewport != gActors[arg1].playerIndex) {
        opacity = 0xFF;
    }
    if (arg3 == 4) {
        opacity = (opacity * D_800DF7C4) >> 8;
        model = D_800DF7C0;
    } else {
        model = (s32)gActors[arg1].jointMatrices;
    }
    gdl = (s32)actor_draw_model((void *)gdl, arg1, (void *)viewport, model, opacity, color, arg3, arg4);
    exceeded = (gDisplayListLimit < (Gfx *)gdl - gDisplayLists[gFrameBufferIndex]) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return gdl;
}

void func_1502EC34(Actor *, s32 *, s32 *, s32 *, s32 *);

void func_1502CC34(Actor *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 *arg6, s32 *arg7, s32 *arg8, s32 *arg9, s32 *arg10, s32 *arg11, s32 *arg12, s32 *arg13) {
    u8 *first;
    u8 *second;

    first = D_800D9B68[arg1];
    *arg4 = first[0];
    second = D_800D9B78[arg1];
    *arg5 = first[1];
    *arg6 = first[2];
    *arg7 = second[0];
    *arg8 = second[1];
    *arg9 = second[2];
    *arg10 = 0;
    *arg11 = 0;
    *arg12 = 0;
    *arg13 = arg3[3];
    if (arg0->unk_A4 != 0) {
        func_1502EC34(arg0, arg10, arg11, arg12, arg13);
    }
}
/* Semantic role: actor_emit_model_display_lists.
 * Prepares the selected actor model and emits parts not suppressed by +0x94.
 * Mode 3 uses the secondary table; other modes use the primary table.
 * Also performs render-state setup and actor/model usage updates.
 * See docs/evidence/assets/naming/actor_model_display_list_semantics.md.
 */
#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
s32 func_1503DA9C(void *, s32, s32, s32);
void *func_1502F01C(Game58F80Command *, s32);
void *func_1502F9FC(Game58F80Command *, s32);
void func_1502FD70(void *);
s32 attachment_draw_for_actor(s32, void *, s32, s32);
s32 func_1515D914(s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32, s32, s32);
void guMtxIdent(void *);

void *actor_draw_model(Game58F80Command *dl, s32 arg1, void *viewport, s32 arg3, s32 arg4, s32 *arg5, s32 arg6, s32 arg7) {
    Actor *actor;
    s32 i;
    s32 lod;
    s32 model;
    s32 mode;
    s32 enabled;
    s32 flags;
    s32 fogMode;
    s32 kind;
    s32 primR, primG, primB;
    s32 envR, envG, envB;
    s32 fogR, fogG, fogB, fogA;
    s32 view;

    actor = &gActors[arg1];
    model = actor->id;
    if ((arg6 == 3) || (arg6 == 4) || (arg6 == 5)) {
        model = actor_get_override_or_last_automatic_model(actor, &lod);
    } else {
        lod = actor->representationIndex;
    }
    if (func_1503DA9C(actor, model, lod, (arg6 == 3) ? 0 : 1) != 0) {
        return dl;
    }
    view = gFrameBufferIndex;
    if (actor->unk_28C[lod][view] == NULL) {
        return dl;
    }
    if (arg7 != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)D_80084160; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
    }
    dl = func_1502F9FC(func_1502F01C(dl, arg1), arg1);
    { Game58F80Command *g = dl++; g->first = 0xDB06000C; g->second = arg3; }
    { Game58F80Command *g = dl++; g->first = 0xDB060004; g->second = (s32)actor->unk_28C[lod][view] - 0x38; }
    func_1502CC34(actor, (s32)viewport, arg4, arg5, &primR, &primG, &primB, &envR, &envG, &envB, &fogR, &fogG, &fogB, &fogA);
    if (arg6 == 5) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_800832C0; }
    } else if (arg6 == 3) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_800832C0; }
    } else if (arg4 < 0xFF) {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_80082FC0; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xDB060020; g->second = (u32)D_80083140; }
    }
    { Game58F80Command *g = dl++; g->first = 0xD9FFF9FF; g->second = 0; }
    if (arg6 == 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x200; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x400; }
    }
    enabled = 1;
    fogMode = gSceneHeader->fogEnd;
    kind = actor->drawFlags & 0xC;
    if (kind == 0xC) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x20000; }
        { Game58F80Command *g = dl++; g->first = 0xD9BFFFFF; g->second = 0; }
    } else if (kind != 8) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    } else if (gAmbientLightChanged != 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x420000; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    }
    if (arg6 == 3) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    }
    if (enabled) {
        flags = (actor->unk_2FE == 0) ? 0xA : 2;
        if (D_800D9900 != 0) {
            flags |= 8;
        }
        dl = (Game58F80Command *)func_1515D914((s32)dl, (s32)viewport, (s32)actor->x_position, (s32)actor->y_position, (s32)actor->z_position, actor->groundMaterial, (s32)actor->viewLights[(s32)viewport], actor->lightCounts[0], (s32)actor->ambientLight + gFrameBufferIndex * 8, &actor->lightCounts[1], 2, (s32)actor->ambientColor, flags, (s32)D_800D9E28);
    }
    mode = -1;
    for (i = 0; i < gModelDisplayListCounts[model]; i++) {
        if (!(actor->hiddenParts & (1 << i))) {
            if (!(actor->pad98 & (1 << i))) {
                if (mode != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
                    mode = 0;
                    if (fogMode == 0) {
                        { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
                    } else {
                        { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = (SHL(D_800DD2E4[0], 24, 8) | SHL(D_800DD2E4[1], 16, 8) | SHL(D_800DD2E4[2], 8, 8) | SHL(fogA, 0, 8)); }
                    }
                    { Game58F80Command *g = dl++; g->first = 0xFA00F200; g->second = (SHL(primR, 24, 8) | SHL(primG, 16, 8) | SHL(primB, 8, 8) | SHL(0, 0, 8)); }
                    { Game58F80Command *g = dl++; g->first = 0xFB000000; g->second = (SHL(envR, 24, 8) | SHL(envG, 16, 8) | SHL(envB, 8, 8) | SHL(arg4, 0, 8)); }
                }
            } else if (mode != 1) {
                { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
                { Game58F80Command *g = dl++; g->first = 0xF8000000; g->second = 0xFF; }
                { Game58F80Command *g = dl++; g->first = 0xFA00F200; g->second = 0; }
                { Game58F80Command *g = dl++; g->first = 0xFB000000; g->second = 0xFF; }
                mode = 1;
            }
            if (arg6 == 3) {
                if (gModelAltDisplayLists[model] != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)gModelAltDisplayLists[model][i]; }
                    continue;
                }
            } else {
                guMtxIdent(D_800C3E98);
                { Game58F80Command *g = dl++; g->first = 0xDA380003; g->second = (u32)D_C3E98; }
                { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)gModelDisplayLists[model][i]; }
            }
        }
    }
    func_1502FD70(actor);
    actor->unk_2FE = 1;
    if (arg6 == 0) {
        dl = (Game58F80Command *)attachment_draw_for_actor((s32)dl, actor, (s32)viewport, 1);
    }
    if (arg7 != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)D_80084190; }
    }
    if (arg6 == 0) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFDFF; g->second = 0x400; }
    }
    return dl;
}
void func_1502D54C(s32 arg0, void *arg1) {
    s32 *c = arg1;
    u8 *p = (u8 *)&gActors[arg0];

    if ((p[0x66] & 0xC) == 4) {
        c[0] = (p[0x1E0] + p[0x1DD]) / 2;
        c[1] = (p[0x1E1] + p[0x1DE]) / 2;
        c[2] = (p[0x1E2] + p[0x1DF]) / 2;
        c[0] = 0xFF - c[0];
        c[1] = 0xFF - c[1];
        c[2] = 0xFF - c[2];
        return;
    }
    c[2] = 0xFF;
    c[1] = 0xFF;
    c[0] = 0xFF;
}
void matrix_transform_point_w(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

void func_1502D630(Actor *arg0, s32 *arg1, s32 arg2) {
    f32 far;
    f32 near;
    f32 step;
    f32 first;
    f32 last;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    f32 amount;

    if (gFarPlane != 0.0f) {
        first = 1.0f / gFarPlane;
    } else {
        first = 0.001f;
    }
    if (gNearPlane != 0.0f) {
        last = 1.0f / gNearPlane;
    } else {
        last = 0.001f;
    }
    step = (first - last) * 0.001f;
    near = (f32)(u32)D_800DD2E8 * step + last;
    far = (f32)(u32)D_800DD2EC * step + last;
    matrix_transform_point_w(D_800D2CA8 + (arg2 << 6), arg0->x_position,
                 arg0->y_position, arg0->z_position, &x, &y, &z, &w);
    w = (w != 0.0f) ? 1.0f / w : 0.001f;
    if (w < 0) {
        amount = 0;
    } else if (w >= far) {
        amount = 0;
    } else if (w <= near) {
        amount = 1.0f;
    } else {
        amount = (w - far) / (near - far);
    }
    arg1[3] = (1.0f - amount) * 255.0f;
}

void rom_read(s32, s32, s32, s32);
void func_1000480C(s32, s32, s32);

typedef struct Game58F80AnimTrack {
    u8 unk_00[5];
    u8 unk_05;
    u8 unk_06[2];
    u8 unk_08;
    u8 unk_09[0x1C7];
} Game58F80AnimTrack;

typedef struct Game58F80Anim {
    u8 unk_00[8];
    f32 unk_08[2];
    f32 unk_10[2];
    f32 unk_18[2];
    u8 unk_20[8];
    s32 unk_28[2];
    s32 unk_30[2];
    u8 unk_38[2];
    u8 unk_3A[2];
    s16 unk_3C;
    u8 unk_3E[2];
    Game58F80AnimTrack unk_40[2];
} Game58F80Anim;

void func_1502D824(Game58F80Anim *model, Actor *actor, s32 output) {
    s32 index;
    s32 wrap;
    u32 width;
    u32 length;
    s32 frame;
    s32 source;
    u8 offset;
    s32 passes;

    passes = 1;
    if (actor != NULL) {
        if (actor->animationId.uh == 0xFFFF) {
            func_1505DFDC(actor);
        }
        model = (struct Game58F80Anim *)actor->animation;
    }
    if (model == NULL) {
        return;
    }
    if (model->unk_3C > 0) {
        passes = 2;
    }
    for (index = 0; index < passes; index++) {
        width = model->unk_40[index].unk_05;
        wrap = 0;
        if (width == 0) {
            model->unk_38[index] = 0;
            continue;
        }
        if (model->unk_28[index] != 0) {
            f32 position;
            f32 limit;
            s32 divisor;

            position = model->unk_08[index];
            limit = model->unk_18[index];
            frame = position;
            if (limit <= (f32)frame) {
                frame = limit - 1.0f;
            }
            divisor = model->unk_40[index].unk_08 + 1;
            if (divisor >= 2) {
                if (limit - 1.0f <= (f32)frame) {
                    frame = (limit - 1.0f + (f32)(divisor - 1)) / (f32)divisor;
                } else {
                    frame /= divisor;
                }
            }
            source = model->unk_28[index] + width * frame;
            offset = source & 3;
            source -= offset;
            if (limit <= position + 1) {
                wrap = 1;
                length = width;
            } else {
                length = width * 2;
                model->unk_38[index] = width;
            }
            length += offset;
            output += 15;
            output = (u32)output >> 4;
            output <<= 4;
            model->unk_30[index] = offset + output;
            if (length < 200) {
                func_1000480C(source, output, length);
            } else {
                rom_read(source, output, (length + 15) & ~15, 1);
            }
            output += length;
            if (wrap) {
                source = model->unk_28[index];
                output += 15;
                output = (u32)output >> 4;
                output <<= 4;
                offset = source & 1;
                source -= offset;
                length = offset + width;
                if (length < 200) {
                    func_1000480C(source, output, length);
                } else {
                    rom_read(source, output, (length + 15) & ~15, 1);
                }
                model->unk_38[index] = output + offset - model->unk_30[index];
                output += length;
            }
        }
    }
}

s32 func_1502DB20(s32 arg0) {
    switch (arg0) {
        case 0x3B:
        case 0x75:
        case 0x82:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            return D_800C4ED0[arg0] - 4;
        default:
            return D_800C4ED0[arg0];
    }
}

s32 model_load_bank01_resources(s32, s32, void *, s32, s32);
s32 func_150838EC(u8 *, s32, s32, f32);
void func_15033FE0(GameCommand *, s32);
void animation_build_matrices(s32 *, s32, void *, s32, s32, s16 *, s32, s32);

void func_1502DB84(f32 *arg0, s32 arg1) {
    GameCommand commands[21];
    s32 model;
    u8 *remap;
    s16 height;
    s32 size;

    model = gActors[arg1].id;
    remap = NULL;
    if (gModelVertices[model] == 0) {
        // RULE-EXCEPTION: once-used copy, this block-scoped local is the scheduling boundary before 0x1502DBF4..0x1502DBFC (lbu $t4, lw $a2, or $a0); passing the field directly scores 739
        void *node;

        node = gActors[arg1].spawnRecord;
        if (model_load_bank01_resources(model, 0, node, 1, gActors[arg1].unk_AC) != 0) {
            gActors[arg1].jointMatrices = 0;
            return;
        }
        if (gModelVertices[model] == 0) {
            gActors[arg1].jointMatrices = 0;
            return;
        }
    }
    if (gActors[arg1].animation == NULL && func_150838EC((u8 *)&gActors[arg1], 0, 0, 1.0f) != 0) {
        return;
    }
    if (D_800C4ED0[model] >= 2 && gActors[arg1].animation == NULL) {
        return;
    }
    size = func_1502DB20(model);
    if ((u32)(D_800C3E7C << 6) < (s32)(D_800C3E88 + size) - D_800C3E8C) {
        gActors[arg1].jointMatrices = 0;
        return;
    }
    func_1502FD70(&gActors[arg1]);
    gActors[arg1].jointMatrices = D_800C3E88;
    // RULE-EXCEPTION: block, the boundary keeps the jointMatrices store at 0x1502DCF4 before the reload at 0x1502DCF8; both buffers at function scope score 1260. The ROM does not fix where the block ends: closing it at the end of the function also scores 0
    {
        u8 output[0x320];
        u8 table[0x44];

        if (gModelDescriptors[model]->jointTable != 0) {
            const u8 *entry;
            s32 index;

            D_800C3FFA = 0;
            bzero(table, D_800C4ED0[model]);
            entry = D_80084230[gModelDescriptors[model]->jointTable - 1];
            while (*entry != 0xFF) {
                index = *entry++;
                table[index] = *entry++;
            }
            remap = table;
        }
        func_15033FE0(commands, arg1);
        func_1502D824(NULL, &gActors[arg1], (s32)output);
        if (gCutsceneState[0] != 1) {
            height = gActors[arg1].rootOffsetY * gActors[arg1].y_scale;
        } else {
            height = 0;
        }
        animation_build_matrices((s32 *)&D_800C3E88, (s32)arg0, (struct Game58F80Anim *)gActors[arg1].animation, D_800C4BE0[model], size,
                      &commands[0].opcode, (s32)remap, height);
    }
    gActors[arg1].modAngle = D_8008857C;
    if (D_80088558 != 0) {
        f32 phase;

        phase = D_80088554 / 32768.0f;
        if (gActors[arg1].motionFlags & 4) {
            gActors[arg1].unk_1F8 -= D_80088558 * 0.03125f;
        }
        gActors[arg1].unk1F4 = phase - gActors[arg1].unk_1F8;
        gActors[arg1].unk_1F8 = phase;
        if (gActors[arg1].motionFlags & 2) {
            gActors[arg1].motionFlags &= ~3;
            gActors[arg1].unk1F4 = gActors[arg1].xz_velocity;
        } else {
            gActors[arg1].motionFlags |= 1;
        }
        if (gActors[arg1].animationRateControl & 0x40) {
            f32 speed;
            Game58F80Anim *anim;

            anim = (struct Game58F80Anim *)gActors[arg1].animation;
            // RULE-EXCEPTION: reuse, every step sums into $fv0 (0x1502DEF0..0x1502DF00) and the frame has no home for a second f32; a separate ratio local gives frame 0x428 and scores 214
            speed = D_80088558 * 0.03125f;
            speed = gActors[arg1].xz_scale * speed;
            speed /= anim->unk_18[0];
            speed = gActors[arg1].xz_velocity / speed;
            anim->unk_10[0] = speed * 0.5f;
        }
    }
    D_800C3E7A += size;
}


f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void *actor_find_child(void *, s32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);
void bcopy(void *, void *, s32);
void func_1502DB84(f32 *, s32);

void func_1502DF38(s32 arg0, s32 arg1) {
    f32 mtx[4][4];
    f32 (*pose)[4][4];
    f32 scale;
    f32 len;
    s32 i;
    s32 j;
    s32 max;
    s32 visible;
    Actor *owner;
    Actor *child;
    Actor *actor;

    actor = (&gActors[arg0]);
    if (actor->xz_scale == 0.0f) {
        actor->xz_scale = 0.1f;
        actor->targetXzScale = 0.1f;
    }
    if (actor->y_scale == 0.0f) {
        actor->y_scale = 0.1f;
        actor->targetYScale = 0.1f;
    }
    visible = ((actor->drawFlags & 0x20) == 0x20) ? 0 : 1;
    if (actor->extension != NULL && actor->extension->firstPersonView != 0) {
        visible = 0;
    }
    if ((1 << arg0) & D_800C3E74) {
        visible = 0;
    }
    if (actor->id == 0x8A) {
        child = actor_find_child(actor, 0);
        if (child != NULL && child->extension != NULL && child->extension->firstPersonView != 0) {
            visible = 0;
        }
    }
    if (visible != 0) {
        if ((actor->hiddenViews & 0xF) == 0xF) {
            return;
        }
        max = 0;
        for (i = 0; i <= gViewCurrent; i++) {
            s32 level = actor_get_view_opacity(actor, i);
            if (max < level) {
                max = level;
            }
        }
        if (max == 0) {
            return;
        }
    }
    gDebugActorIndex = arg0;
    if (actor->parentIndexPlusOne != 0 && !(actor->unk101 & 0x10)) {
        s32 index;
        index = actor->parentIndexPlusOne - 1;
        pose = gActors[index].jointMatrices;
        if (pose == NULL) {
            return;
        }
        pose += actor->parentJoint;
        if (!(actor->unk101 & 4)) {
            for (i = 0; i < 3; i++) {
                if (i == 1) {
                    scale = actor->y_scale;
                } else {
                    scale = actor->xz_scale;
                }
                for (j = 0; j < 3; j++) {
                    mtx[i][j] = (*pose)[i][j] * scale;
                }
                mtx[i][3] = 0.0f;
                mtx[3][i] = (*pose)[3][i];
            }
            mtx[3][3] = 1.0f;
        } else {
            for (i = 0; i < 3; i++) {
                len = sqrtf((*pose)[i][0] * (*pose)[i][0] + (*pose)[i][1] * (*pose)[i][1] + (*pose)[i][2] * (*pose)[i][2]);
                if (i == 1) {
                    scale = actor->y_scale / len;
                } else {
                    scale = actor->xz_scale / len;
                }
                for (j = 0; j < 3; j++) {
                    mtx[i][j] = (*pose)[i][j] * scale;
                }
                mtx[i][3] = 0.0f;
                mtx[3][i] = (*pose)[3][i];
            }
            mtx[3][3] = 1.0f;
        }
    } else {
        func_150A9B0C(mtx[0], actor->pitch, actor->yaw, actor->roll,
                      actor->xz_scale, actor->y_scale, actor->xz_scale);
        if (actor->unk101 & 0x10) {
            pose = gActors[actor->parentIndexPlusOne - 1].jointMatrices;
            owner = (&gActors[actor->parentIndexPlusOne - 1]);
            if (pose == NULL) {
                mtx[3][0] = 0;
                mtx[3][1] = 0;
                mtx[3][2] = 0;
            } else {
                pose += actor->parentJoint;
                mtx[3][0] = (*pose)[3][0];
                mtx[3][1] = (*pose)[3][1];
                mtx[3][2] = (*pose)[3][2];
            }
        } else {
            owner = actor;
            mtx[3][0] = actor->x_position;
            mtx[3][1] = actor->y_position + actor->y_scale * actor->modelOffsetY;
            mtx[3][2] = actor->z_position;
        }
        if (owner->animation != NULL && ((Game58F80Anim *)owner->animation)->unk_28[0] == 0) {
            mtx[3][1] += owner->rootOffsetY;
        }
    }
    if (arg1 != 0) {
        gActors[arg0].jointMatrices = D_800C3E88;
        bcopy(mtx, gActors[arg0].jointMatrices, 0x40);
        D_800C3E88++;
        D_800C3E7A++;
    } else {
        func_1502DB84(mtx[0], arg0);
    }
}

void func_1502E474(void) {
    if ((u16)D_800C3E7A != 0) {
        matrix_array_to_fixed(D_800C3E80[gFrameBufferIndex], (u16)D_800C3E7A);
    }
    gActorMatricesFixed = 1;
}

void func_1502E9FC(s32, s32);
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);
s32 func_1503F904(void *, s32, s32);
void actor_fade(Actor *, u8, u8, u8, u8);

void actor_update_visibility(s32 arg0) {
    Actor *actor;
    s32 i;
    s32 bit;
    s32 max;
    f32 width;
    f32 offset;
    f32 limit;
    f32 base;
    ModelDescriptor **slot;
    u16 minDrawDistance;
    s32 failed;
    s32 dist;
    s32 range;
    s32 state;
    s32 prev;
    s32 type;
    u8 *viewport;

    bit = 1;
    actor = &gActors[arg0];
    type = actor->id;
    if (actor->drawType == 7) {
        actor->hiddenViews &= ~0xF;
        return;
    }
    prev = actor->hiddenViews;
    actor->hiddenViews |= 0xF;
    if (gCutsceneActorsOnly != 0 && D_800C3656[0] == 0 && cutscene_controls_actor(actor) == 0) {
        return;
    }
    if (actor->playerIndex != 0xFF && !(gPlayerMask & (1 << actor->playerIndex))) {
        return;
    }
    if ((actor->unk101 & 1) == 1) {
        return;
    }
    if (actor->opacity == 0) {
        return;
    }
    if (actor->parentIndexPlusOne != 0) {
        actor->hiddenViews = gActors[actor->parentIndexPlusOne - 1].hiddenViews;
        return;
    }
    slot = &gModelDescriptors[type];
    width = (f32)(*slot)->radius * actor->xz_scale;
    offset = (f32)(*slot)->radius * actor->y_scale;
    limit = (f32)((*slot)->height + actor->rootOffsetY) * actor->y_scale;
    actor->scaledRadius = width;
    range = actor->drawDistance;
    if (gCutsceneState[0] == 1 && D_800C3660[0] == 0) {
        range = 0;
    }
    max = 0;
    if (actor->unk101 & 0x80) {
        base = 0.0f;
    } else {
        minDrawDistance = (*slot)->minDrawDistance;
        if (minDrawDistance == 0) {
            base = actor->collisionRadius;
        } else if (minDrawDistance == 1) {
            base = 0.0f;
        } else {
            base = minDrawDistance * actor->xz_scale;
        }
    }
    for (i = 0; i <= gViewLastIndex; i++) {
        GameRenderView *view;
        s32 reach;
        view = &gViews[i];
        viewport = &gViewMatricesFloat[i * 0x40];
        failed = 0;
        if (gCameras[i].actorExtension->firstPersonView != 0) {
            reach = 100000;
        } else {
            reach = range;
        }
        dist = view_test_box(view, viewport, actor->x_position, actor->y_position + limit, actor->z_position, width, offset, 20000.0f);
        if (dist == 0) {
            failed = 1;
        } else {
            if (dist < 0) {
                dist = -dist;
            }
            if (max < dist) {
                max = dist;
            }
            if ((actor->drawFlags & 0x80) != 0x80 && dist <= base && gCutsceneState[0] != 1) {
                failed = 1;
            }
        }
        if (failed == 0) {
            if (reach != 0 && i != arg0) {
                if (reach < dist) {
                    state = 8;
                } else {
                    state = 9;
                }
                actor_fade(actor, state, 0, 0, i);
            } else {
                actor->unkF |= (1 << i) << 4;
                actor_fade(actor, 9, 0, 0, i);
                state = -1;
            }
            if ((actor->noShoveFlags & 0x800000) && state != 8 && gCutsceneState[0] != 1) {
                if (func_1503F904(actor, i, prev) != 0) {
                    failed = 1;
                }
            }
        } else {
            state = 10;
        }
        if (state != -1) {
            actor_fade(actor, state, 1, 0, i);
        }
        if (failed == 0) {
            actor->hiddenViews &= ~bit;
        }
        if (actor_get_view_opacity(actor, i) == 0) {
            actor->hiddenViews |= bit;
        }
        bit <<= 1;
    }
    func_1502E9FC((s32)actor, max);
    if (actor->camera != NULL && (actor->camera->movementMode == 0x10000 || actor->extension->firstPersonView != 0)) {
        actor->hiddenViews |= 1 << arg0;
    }
    if (gCutsceneState[0] != 1) {
        if (actor->forcedHiddenViews != 0) {
            actor->hiddenViews |= actor->forcedHiddenViews;
        }
    }
}
void func_1502E9FC(s32 arg0, s32 arg1) {
}
void func_1502EA0C(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    arg0->unk_A4 = 4;
    arg0->unk_A5 = 0;
    arg0->unk_A6 = arg5;
    arg0->unk_A0.w = (arg4 << 0x18) | (arg1 << 0x10) | (arg2 << 8) | arg3;
    arg0->unk_A7 = 0xFF;
}
void func_1502EA50(Actor *arg0) {
    arg0->unk_A4 = 5;
}
void func_1502EA60(Actor *arg0, s32 arg1) {
    arg0->unk_A4 = 2;
    arg0->unk_A5 = 0xFF;
    arg0->unk_A6 = arg1;
}
void func_1502EA7C(Actor *arg0, s32 arg1) {
    arg0->unk_A4 = 3;
    arg0->unk_A5 = 0xFF;
    arg0->unk_A6 = arg1;
}
void func_1502EA98(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 temp_v0;

    temp_v0 = arg0->unk_A4;
    if ((temp_v0 != 6) && (temp_v0 != 7)) {
        if (arg5 != 0) {
            arg0->unk_A5 = 0xFF;
        } else {
            arg0->unk_A5 = 0;
        }
        arg0->unk_A0.w = (s32) ((arg4 << 0x18) | (arg1 << 0x10) | (arg2 << 8) | arg3);
        arg0->unk_A6 = (s8) arg6;
    }
    arg0->unk_A4 = 6U;
}

void func_1502EAFC(Actor *arg0) {
    switch (arg0->unk_A4) {
    case 2:
    case 3: {
        s32 lo = arg0->unk_A6 * gFrameTicks;
        u8 v1 = arg0->unk_A5;

        if (lo < (s32) v1) {
            arg0->unk_A5 = (u8) (v1 - lo);
        } else {
            arg0->unk_A5 = 0U;
        }
    }
        break;
    case 5: {
        s32 t1 = gFrameTicks * 0xA;
        u8 v1 = arg0->unk_A7;

        if (t1 < (s32) v1) {
            arg0->unk_A7 = (u8) (v1 - t1);
        } else {
            arg0->unk_A4 = 0U;
        }
    }
        /* fallthrough */
    case 4:
        arg0->unk_A5 += arg0->unk_A6 * gFrameTicks;
        break;
    case 6: {
        s32 lo = arg0->unk_A6 * gFrameTicks;
        u8 v1 = arg0->unk_A5;

        if ((s32) v1 < (0xFF - lo)) {
            arg0->unk_A5 = (u8) (v1 + lo);
        } else {
            arg0->unk_A5 = 0xFFU;
        }
        arg0->unk_A4 = 7U;
    }
        break;
    case 7: {
        s32 lo = arg0->unk_A6 * gFrameTicks;
        u8 v1 = arg0->unk_A5;

        if (lo < (s32) v1) {
            arg0->unk_A5 = (u8) (v1 - lo);
        } else {
            arg0->unk_A4 = 0U;
        }
    }
        break;
    }
}
f32 cosf(f32);

void func_1502EC34(Actor *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    f32 value;
    u32 packed;

    switch (arg0->unk_A4) {
    case 1:
        *arg1 = arg0->unk_A5;
        *arg2 = arg0->unk_A6;
        *arg3 = arg0->unk_A7;
        packed = arg0->unk_A0.w;
        if (packed >= 0x100U) {
            value = *(f32 *)packed;
            value = value < 0.0f ? 0.0f : (value > 255.0f ? 255.0f : value);
            *arg4 = (s32)(value * 2.55f);
            return;
        }
        *arg4 = packed;
        return;
    case 2:
    case 3:
        *arg1 = 0;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = arg0->unk_A5;
        if (arg0->unk_A4 == 3) {
            *arg4 = 0xFF - *arg4;
        }
        return;
    case 4:
    case 5: {
        s32 alpha;

        alpha = (arg0->unk_A0.w >> 24) & 0xFF;
        *arg1 = (arg0->unk_A0.w >> 16) & 0xFF;
        *arg2 = (arg0->unk_A0.w >> 8) & 0xFF;
        *arg3 = arg0->unk_A0.w & 0xFF;
        value = cosf((f32)(u32)arg0->unk_A5 * 0.024543693f);
        *arg4 = (s32)((f32)alpha + (64.0f * ((value + 1.0f) * 0.5f)));
        *arg4 += ((0xFF - *arg4) * (0xFF - arg0->unk_A7)) >> 8;
    } break;
    case 6:
    case 7: {
        s32 alpha;

        alpha = (arg0->unk_A0.w >> 24) & 0xFF;
        *arg1 = (arg0->unk_A0.w >> 16) & 0xFF;
        *arg2 = (arg0->unk_A0.w >> 8) & 0xFF;
        *arg3 = arg0->unk_A0.w & 0xFF;
        *arg4 = 0xFF - ((arg0->unk_A5 * alpha) >> 8);
    } break;
    }
}

s32 func_1502EE8C(s32 arg0, s32 arg1) {
    s32 v = D_800CC33A[(arg0 * 0x32C) + arg1];
    s32 r;
    if (v >= 2) {
        if (v >= 4) {
            r = 2;
        } else {
            r = v - 2;
        }
    } else {
        r = v;
    }
    return r;
}
void actor_update_lady_cog_eye_parts(Actor *);

void func_1502EEF4(s32 arg0) {
    u8 state;
    s32 i;

    for (i = 0; i != 2; i++) {
        if (gActors[arg0].blinkCode[i] >= 10) {
            continue;
        }
        state = func_1502EE8C(arg0, i);
        if (state == 0) {
            if (gActors[arg0].blinkCode[i] > 0) {
                gActors[arg0].blinkCode[i]--;
            }
        } else if (state == 1) {
            if (gActors[arg0].blinkCode[i] < 2) {
                gActors[arg0].blinkCode[i]++;
            }
        } else {
            gActors[arg0].blinkCode[i] = 1;
        }
    }
    actor_update_lady_cog_eye_parts(&gActors[arg0]);
}
typedef struct Game58F80TileCommand {
    u32 word0;
    u32 word1;
} Game58F80TileCommand;

ModelExpression *actor_get_expression_record(Actor *, s32);

void *func_1502F01C(Game58F80Command *arg0, s32 arg1) {
    ModelTexture *tiles;
    u8 selected[2];
    Actor *actor;
    ModelExpression *record;
    u8 kind;
    s32 index;

    actor = &gActors[arg1];
    kind = actor->id;
    record = NULL;
    for (index = 0; index != 2; index++) {
        s32 values[2];
        u8 selection = actor->blinkCode[index];

        if (selection >= 10) {
            selected[index] = selection - 10;
        } else {
            selected[index] = gModelDescriptors[kind]->choices[index][selection];
            if (actor->expression && !record) {
                record = actor_get_expression_record(actor, actor->expression);
            }
            if (record) {
                values[0] = record->blinkCode[0];
                values[1] = record->blinkCode[1];
                if (record) {
                    if (values[index] != gModelDescriptors[kind]->choices[index][2]) {
                        if (!actor->blinkCode[index]) {
                            selected[index] = values[index];
                        }
                    } else {
                        selected[index] = values[index];
                    }
                }
            }
        }
    }
    tiles = D_800C5338[actor->id];
    if (tiles) {
        { Game58F80Command *g = arg0++; g->first = 0xDB060018; g->second = tiles[selected[0]].address; }
        { Game58F80Command *g = arg0++; g->first = 0xDB06001C; g->second = tiles[selected[1]].address; }
        { Game58F80Command *g = arg0++; g->first = 0xDB060028; g->second = tiles[actor->textureIndex[0]].address; }
        { Game58F80Command *g = arg0++; g->first = 0xDB06002C; g->second = tiles[actor->textureIndex[1]].address; }
    }
    return arg0;
}

void func_1502F264(s32 arg0) {
    Actor *actor = (Actor *)((u32)gActors + arg0 * 0x32C);
    Actor *parent;
    f32 (*transform)[4][4];
    u8 *src;
    u8 *dst;
    s32 i;

    if (actor->parentIndexPlusOne != 0) {
        parent = &gActors[actor->parentIndexPlusOne - 1];
        if ((actor->unk101 & 2) != 2) {
            transform = parent->jointMatrices;
            if (transform == NULL) {
                actor->x_position = parent->x_position;
                actor->y_position = parent->y_position;
                actor->z_position = parent->z_position;
            } else {
                transform += actor->parentJoint;
                actor->x_position = (*transform)[3][0];
                actor->y_position = (*transform)[3][1];
                actor->z_position = (*transform)[3][2];
            }
            actor->groundY = parent->groundY;
            actor->y_velocity = -4.0f;
            if (!(actor->unk101 & 0x20)) {
                actor->moveAngle = parent->moveAngle;
                actor->xz_velocity = parent->xz_velocity;
                actor->yaw = parent->yaw;
                actor->moveAngle = parent->moveAngle;
                actor->facingAngle = parent->facingAngle;
                actor->targetAngle = parent->targetAngle;
            }
            if (!(actor->unk101 & 0x40)) {
                actor->opacity = parent->opacity;
                actor->targetOpacity = parent->targetOpacity;
                actor->opacityStep = parent->opacityStep;
                actor->fadeMode = parent->fadeMode;
                actor->unkF = parent->unkF;
                for (i = 0, src = (u8 *)parent, dst = (u8 *)actor; i <= gViewLastIndex; i++, src++, dst++) {
                    dst[0xB] = src[0xB];
                }
            }
        }
    }
}

void func_1502F490(Actor *, f32 *, f32 *, f32 *, s32);

void func_1502F3C8(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (gActors[i].interaction_state == 0) {
            continue;
        }
        if (gActors[i].platformIndexPlusOne == 0) {
            continue;
        }
        gActors[i].y_position = gActors[i].groundY;
        func_1502F490(&gActors[gActors[i].platformIndexPlusOne - 1], &gActors[i].x_position, &gActors[i].y_position, &gActors[i].z_position, gActors[i].groundTriangleIndex);
        if (gActors[i].y_position < gActors[i].groundY) {
            gActors[i].y_position = gActors[i].groundY;
        } else {
            gActors[i].groundY = gActors[i].y_position;
        }
    }
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void func_1502F490(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4) {
    f32 delta[3];
    f32 hit[3];
    s32 idx[3];
    s32 j;
    s32 k;
    s32 found;
    s32 model;
    f32 (*mtx)[4][4];
    Vtx *verts[3];
    f32 tri[2][3][3];
    f32 e1[2][3];
    f32 e2[2][3];
    s32 i;
    f32 u;
    f32 v;

    model = arg0->id;
    if (D_800C6070[model] == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        verts[i] = (Vtx *)(D_800C6070[model][arg4][i] + (u8 *)gModelVertices[model]);
    }
    j = 0;
    found = 0;
    do {
        if (j == D_800C5EF8[model]) {
            return;
        }
        for (i = 0; i < 3; i++) {
            if (!((1 << i) & found)) {
                if (verts[i] >= gModelVertexBatches[model][j].vertices &&
                    verts[i] < gModelVertexBatches[model][j].vertices + gModelVertexBatches[model][j].count) {
                    found = (1 << i) | found;
                    idx[i] = gModelVertexBatches[model][j].matrix;
                }
            }
        }
        j++;
    } while (found != 7);
    if (arg0->unk_1D8 == NULL || arg0->jointMatrices == NULL) {
        return;
    }
    mtx = arg0->unk_1D8;
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            mtx = arg0->jointMatrices;
        }
        for (k = 0; k < 3; k++) {
            matrix_transform_point(&mtx[idx[k]], verts[k]->v.ob[0], verts[k]->v.ob[1], verts[k]->v.ob[2],
                          &tri[i][k][0], &tri[i][k][1], &tri[i][k][2]);
        }
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 3; k++) {
            e1[i][k] = tri[i][1][k] - tri[i][0][k];
            e2[i][k] = tri[i][2][k] - tri[i][0][k];
        }
    }
    delta[0] = *arg1 - tri[0][0][0];
    delta[1] = *arg2 - tri[0][0][1];
    delta[2] = *arg3 - tri[0][0][2];
    u = e1[0][0] * e2[0][2] - e1[0][2] * e2[0][0];
    if (u != 0.0f) {
        u = (delta[0] * e2[0][2] - delta[2] * e2[0][0]) / u;
    } else {
        u = -100.0f;
    }
    if (u < 0.0f || u > 1.0f) {
        return;
    }
    if (e2[0][2] != 0.0f) {
        v = (delta[2] - u * e1[0][2]) / e2[0][2];
    } else {
        v = -100.0f;
    }
    if (v < 0.0f || v > 1.0f) {
        return;
    }
    for (i = 0; i < 3; i++) {
        hit[i] = u * e1[1][i] + e2[1][i] * v;
    }
    delta[1] = u * e1[0][1] + e2[0][1] * v;
    *arg1 += hit[0] + tri[1][0][0] - delta[0] - tri[0][0][0];
    *arg2 += hit[1] + tri[1][0][1] - delta[1] - tri[0][0][1];
    *arg3 += hit[2] + tri[1][0][2] - delta[2] - tri[0][0][2];
}
extern void *memory_alloc(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void bcopy(void *arg0, void *arg1, s32 arg2);

void func_1502F948(Actor *arg0) {
    s32 temp_v1;
    f32 (*temp_v0)[4][4];

    if ((arg0->noShoveFlags & 0x4000) == 0 ||
        arg0->hitVertices == NULL ||
        arg0->jointMatrices == NULL) {
        return;
    }
    temp_v1 = arg0->id;
    if (arg0->unk_1D8 == NULL) {
        temp_v0 = memory_alloc(D_800C4ED0[temp_v1] << 6, 1, 1, 2);
        arg0->unk_1D8 = temp_v0;
        if (temp_v0 == NULL) {
            return;
        }
    }
    bcopy(arg0->jointMatrices, arg0->unk_1D8, D_800C4ED0[temp_v1] << 6);
}
void *func_150C3160(void *, void *);

void *func_1502F9FC(Game58F80Command *dl, s32 arg1) {
    Actor *actor;
    ModelTexture **table;
    ModelTexture *extent;
    s32 kind;
    s32 tile;
    s32 i;
    s32 uls;
    s32 ult;
    s32 lrs;
    s32 lrt;

    actor = &gActors[arg1];
    kind = actor->id;
    if (kind == 0x89 || kind == 0xBA) {
        return func_150C3160(dl, actor);
    }
    if (kind == 0) {
        tile = 14;
    } else if (kind == 0x96) {
        tile = 7;
    } else if (kind == 0x28) {
        tile = 4;
    } else if (kind == 1 || kind == 2 || kind == 3 || kind == 4) {
        tile = 5;
    } else {
        tile = 0;
    }
    table = &D_800C5338[kind];
    if (*table != NULL) {
        for (i = 0; i != 2; i++) {
            extent = &(*table)[tile];
            uls = (u16)(gActors[arg1].tileOffsets[i] + 2);
            ult = (u16)((&gActors[arg1].tileOffsets[2])[i] + 2);
            lrs = (u16)(extent->width * 4 - 2);
            lrt = (u16)(extent->height * 4 - 2);
            { Game58F80Command *g = dl++; g->first = (((u16)uls & 0xFFF) << 12) | 0xF2000000 | ((u16)ult & 0xFFF); g->second = (((5 - i) & 7) << 24) | (((u16)lrs & 0xFFF) << 12) | ((u16)lrt & 0xFFF); }
        }
    }
    return dl;
}
void actor_assign_model(s32, s32, s32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);

/* Semantic role: actor_apply_representation_override.
 * Zero returns; 0xFF clears the override and applies entry zero. Other selectors
 * apply a changed, in-range one-based entry, then check routes and expression.
 * Rejected nonzero selectors remain stored and still inhibit automatic choice.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_apply_representation_override(Actor *actor) {
    s32 next;
    AnimationRoute *old;
    s32 selection;

    if (actor->representationOverride == 0) {
        return;
    }
    old = gModelAnimationRoutes[actor->id];
    if (actor->representationOverride == 0xFF) {
        actor->representationOverride = 0;
        next = 0;
    } else {
        next = actor->representationOverride - 1;
        if (next >= actor->representationCount || next == actor->representationIndex) {
            return;
        }
    }
    selection = actor->representationModels[next];
    actor_assign_model(actor - gActors, selection, 0);
    actor->representationIndex = next;
    if (gCutsceneState[0] == 1) {
        gCutsceneActorsOnly = 0;
    }
    if (old != gModelAnimationRoutes[selection]) {
        if (actor->animationId.uh >= D_800C5A90[selection]) {
            actor->animationId.uh = 0xFFFF;
            actor_play_animation(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        } else {
            s32 anim = actor->animationId.uh;

            actor->animationId.uh = 0xFFFF;
            actor_play_animation(actor, anim, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (gCutsceneState[0] == 1) {
        gCutsceneActorsOnly = 1;
    }
    actor_restore_default_expression(actor);
}

typedef struct {
    u8 pad0[0x2E];
    u8 timer;
} Sub_1502FD70;

typedef struct {
    u8 pad0[4];
    u8 id;
    u8 pad5[0x144 - 5];
    Sub_1502FD70 *sub;
} Actor_1502FD70;

void func_1502FD70(void *arg0) {
    Actor_1502FD70 *actor = arg0;
    u8 id = actor->id;
    u8 *slot;

    if ((D_80038080 == 0) && (gLevel == LEVEL_FRONTEND)) {
        D_800D2040[id] = 2;
        return;
    }
    slot = &D_800D2040[id];
    if (*slot != 0xFF) {
        if (actor->sub != NULL) {
            if (actor->sub->timer != 0xFF) {
                if (actor->sub->timer != 0) {
                    if (*slot < actor->sub->timer * 30) {
                        *slot = actor->sub->timer * 30;
                    }
                } else {
                    goto set3;
                }
            }
        } else {
set3:
            *slot = 3;
        }
    }
}

/*
 * This unit's .data section, 0x80084160-0x800841B8 plus end-of-object padding to 0x800841C0:
 * the display lists actor_draw_all and actor_draw_model open and close their command
 * lists with (game_BC510 calls them too). 0x00400000 has no name in this GBI.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80084160[] = {
    gsDPPipeSync(),
    gsSPMatrix(&D_89470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPSetGeometryMode(G_SHADE | G_LIGHTING | G_SHADING_SMOOTH | 0x00400000),
    gsSPClearGeometryMode(G_FOG | G_LOD),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};
Gfx D_80084190[] = {
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_LOD | 0x00400000),
    gsDPSetEnvColor(0, 0, 0, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

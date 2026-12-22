#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_command.h"

/*
 * Reviewed source unit: src/game/game_58F80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

typedef struct { u32 first, second; } Game58F80Command;
typedef struct {
    s32 active;
    u8 model, kind;
    u8 pad6[0x17E];
    u32 flags;
    u8 pad188[0x1A4];
} Game58F80DrawActor;
extern u8 D_800CC2D0;
extern s32 D_8003C8E0;
extern Gfx D_80084160[], D_80084190[];
void *func_1502C408(void *, s32);
s32 func_1502C974(s32, s32, s32, s32, s32);
void *func_150368C4(s32, s32, s32);
s32 func_15030E08(s32, s32, s32);

Game58F80Command *func_1502BAD0(Game58F80Command *commands, s32 mode, s16 arg2) {
    Game58F80DrawActor *actor;
    s32 index;
    s32 active;

    { Game58F80Command *opening = commands++; opening->first = 0xDE000000; opening->second = (u32)D_80084160; }
    actor = (Game58F80DrawActor *)&D_800CC2D0;
    for (index = 0; index != 25; index++, actor++) {
        D_8003C8E0 = (index & 0xFFFFFF) | 0x01000000;
        active = actor->active;
        if (active == 0 || actor->kind == 3 || actor->kind == 5) continue;
        if (actor->kind == 2) {
            if (mode != 2) continue;
        } else if (actor->model == 0xFF) continue;
        if (mode == 6) {
            if (actor->kind != 7) continue;
        } else if (mode == 0) {
            if (!((actor->flags >> 9) & 1)) continue;
        } else if (mode == 1) {
            if (actor->kind == 7 || actor->kind == 1) continue;
            if (actor->kind == 0 && func_1506196C((u8 *)actor, arg2) < 0xFF) continue;
        } else if (mode == 2 && actor->kind != 2) {
            if (actor->kind == 7 || (actor->kind != 0 && actor->kind != 1)) continue;
            if (actor->kind == 0 && func_1506196C((u8 *)actor, arg2) == 0xFF) continue;
        }
        if (actor->kind == 2) {
            commands = func_1502C408(commands, index);
        } else {
            commands = (Game58F80Command *)func_1502C974((s32)commands, index, arg2, mode, 0);
            if (index == 0) commands = func_150368C4((s32)commands, index, arg2);
        }
    }
    D_8003C8E0 = 0x01FFFFFF;
    if (mode == 1) commands = (Game58F80Command *)func_15030E08((s32)commands, arg2, 0);
    else if (mode == 2) commands = (Game58F80Command *)func_15030E08((s32)commands, arg2, 1);
    else if (mode == 6) commands = (Game58F80Command *)func_15030E08((s32)commands, arg2, 2);
    { Game58F80Command *closing = commands++; closing->first = 0xDE000000; closing->second = (u32)D_80084190; }
    D_8003C8E0 = 0;
    return commands;
}
typedef struct Game58F80BD84Actor {
    s32 field0;
    u8 field4;
    u8 field5;
    u8 pad6[0x9E];
    u8 fieldA4;
    u8 padA5[0x53];
    s32 fieldF8;
    u8 padFC[0x38];
    u8 field134;
    u8 field135;
    u8 pad136[0x93];
    u8 field1C9;
    u8 pad1CA[0xA];
    s32 field1D4;
    u8 pad1D8[0x24];
    s8 field1FC;
    u8 pad1FD[0x63];
    s32 field260;
} Game58F80BD84Actor;

void func_150345E4(s32);
void func_1502DF38(s32, s32);
void func_1502C608(s32);
void func_1502E4C4(s32);
void func_1502F264(s32);
void func_1502FBE8(u8 *);
void func_1503A08C(void *);
void func_1503A830(void *);
void func_1503DF48(s32);
void func_150A4B04(void *);
s32 func_1517AD00(s32, s32, s32);
void func_1502EEF4(s32);
void func_1502EAFC(void *);
extern u8 D_800C666F[];

void func_1502BD84(Game58F80BD84Actor *arg0, s32 arg1) {
    s32 type;

    type = arg0->field5;
    arg0->field1D4 = 0;
    if (type == 5) {
        func_1502DF38(arg1, 1);
        return;
    }
    if (arg0->field4 == 0xFF || type == 3) {
        return;
    }
    if (type == 2) {
        func_1502C608(arg1);
        return;
    }
    if (arg0->field1C9 != 0) {
        func_1502FBE8(arg0);
    }
    func_1502E4C4(arg1);
    func_1502DF38(arg1, 0);
    func_1503A08C(arg0);
    if (arg0->field1D4 == 0) {
        arg0->field1FC = 2;
    } else {
        func_150345E4(arg1);
        func_1503A830(arg0);
    }
    if (D_800C666F[arg1 * 0x10] != 0) {
        func_1503DF48(arg1);
    }
    if (arg0->field0 == 0) {
        return;
    }
    func_1502EEF4(arg1);
    func_1502F264(arg1);
    if (arg0->fieldA4 != 0) {
        func_1502EAFC(arg0);
    }
    if (arg0->fieldF8 & 0x4000) {
        func_150A4B04(arg0);
    }
    if (arg0->field260 == 0) {
        return;
    }
    func_1517AD00(arg0->field134, arg0->field135, arg1);
}
typedef struct Game58F80Actor {
    s32 active;
    u8 model;
    u8 kind;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8[0xC];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    u8 unk_20[0x1C];
    f32 unk_3C;
    u8 unk_40[0x20];
    s16 unk_60;
    u8 unk_62[3];
    u8 owner65;
    u8 flags66;
    u8 pad67;
    u8 unk_68;
    u8 unk_69;
    u8 pad6A[2];
    u8 field6C[2];
    u8 unk_6E;
    u8 unk_6F;
    u8 unk_70[0xC];
    s16 unk_7C;
    u8 unk_7E[6];
    u16 unk_84;
    u8 unk_86[2];
    u8 field88;
    u8 unk_89[0x23];
    u8 unk_AC;
    u8 unk_AD[0x1F];
    s16 fieldCC;
    u8 padCE[0x54];
    u8 unk_122;
    u8 field123;
    u8 unk_124[0x20];
    void *unk_144;
    u8 unk_148[4];
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0xC];
    u16 field160;
    u8 pad162[0x1E];
    f32 field_180;
    u8 pad184[0x1A];
    u16 field_19E;
    u8 unk_1A0[0x34];
    s32 unk_1D4;
    u8 unk_1D8[0x1C];
    f32 unk_1F4;
    f32 unk_1F8;
    u8 unk_1FC;
    u8 unk_1FD[0x49];
    u8 unk_246;
    u8 unk_247[0x2D];
    u8 field_274;
    u8 pad275[5];
    s16 tileOrigin[2][2];
    u8 pad282[0x4E];
    struct Game58F80Anim *unk_2D0;
    u8 *effect2D4;
    u8 pad2D8[0x54];
} Game58F80Actor;

extern u8 D_800CC2D0;
extern u8 D_800D121C;
extern u8 D_800BEAC0;
extern u8 D_800C3E90;
extern s8 D_800C3E70;
extern s32 D_800C3E74;
void func_100226F0(void *, s32);
void func_1503F964(void);
void func_1502BD84(Game58F80BD84Actor *, s32);
void func_1502F3C8(void);
void func_1502F948(void *);
void func_15030468(void);
void func_1507C22C(s32);

#define GAME58F80_ACTORS (*(Game58F80Actor (*)[25])&D_800CC2D0)
void func_1502BEE4(void) {
    s32 i;
    s32 j;
    s32 active;
    Game58F80Actor *actor;
    Game58F80Actor *owner;
    s16 flag;
    u8 ordered[25];
    u8 depth[25];
    s32 count;
    s32 maximum;

    func_1503F964();
    D_800C3E90 = 0;
    maximum = 0;
    D_800C3E74 = 0;
    for (i = 0; i < 25; i++) {
        actor = &GAME58F80_ACTORS[i];
        flag = actor->field_274;
        if (flag != 0) {
            D_800C3E74 |= 1 << (flag + 31);
        }
    }
    func_100226F0(depth, 25);
    for (i = 0; i < 25; i++) {
        actor = &GAME58F80_ACTORS[i];
        active = actor->active;
        if (active != 0) {
            if (actor->owner65 != 0) {
                owner = actor;
                depth[i] = 0;
                while (owner->owner65 != 0) {
                    owner = &GAME58F80_ACTORS[owner->owner65 - 1];
                    depth[i]++;
                }
                if (maximum < depth[i]) {
                    maximum = depth[i];
                }
            } else {
                func_1502BD84((Game58F80BD84Actor *)actor, i);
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
            func_1502BD84((Game58F80BD84Actor *)&GAME58F80_ACTORS[ordered[i]], ordered[i]);
        }
    }
    func_1502F3C8();
    for (i = 0; i < 25; i++) {
        actor = &GAME58F80_ACTORS[i];
        if (actor->active != 0) {
            func_1502F948(actor);
        }
    }
    func_15030468();
    if (D_800BEAC0 == 0) {
        func_1507C22C(0);
    }
    D_800C3E70 = 0;
}



extern u8 D_800CC2D0;
extern u8 D_800D121C;
extern u8 D_800C3638;
extern u8 D_800C3656;
extern s32 D_80082FA0;
s32 func_150229E4(void *);
void *func_1510D970(s32, s32, s32, s32, s32);

void func_1502C1A4(void) {
    s32 index;
    s32 needed;
    s32 flag;
    u8 *effect;
    Game58F80Actor *actor;

    actor = (Game58F80Actor *)&D_800CC2D0; do {
        flag = actor->active;
        if (flag != 0) {
            flag = actor->model;
            needed = 0;
            if (actor->kind != 3 && flag != 0xFF &&
                actor->field123 == 0 && (actor->flags66 & 0x10) != 0x10 &&
                actor->field160 != 0 && actor->owner65 == 0 &&
                (D_800C3638 == 0 || D_800C3656 != 0 || func_150229E4(actor) != 0) &&
                (actor->field88 == 0 || actor->fieldCC >= -150)) {
                index = 0;
                if (D_80082FA0 >= 0) {
                    do {
                        if (func_1506196C((u8 *)actor, index) != 0) {
                            needed = 1;
                        }
                        index++;
                    } while (D_80082FA0 >= index);
                }
            }
            if (needed != 0) {
                if (actor->effect2D4 == 0) {
                    s32 kind;
                    if (actor->model == 0x4D) {
                        kind = 2;
                        flag = 1;
                    } else {
                        kind = 0;
                        flag = 0;
                    }
                    effect = func_1510D970(0, (s32)actor, kind, 0, flag);
                    actor->effect2D4 = effect;
                }
            } else {
                effect = actor->effect2D4;
                if (effect != 0) {
                    func_1516972C(effect);
                    actor->effect2D4 = 0;
                }
            }
        }
        actor++;
    } while (actor != (Game58F80Actor *)&D_800D121C);
}
extern u8 D_800BE9C0;
extern u16 D_800C3E7A;
extern void *D_800C3E80[];
void func_150A9984(void *, u16);
typedef struct {
    s32 field_0;
} Game58F80Word;
extern Game58F80Word D_800C3E88;
extern s32 D_800C3E8C;

void func_1502C380(void) {
    Game58F80Word *destination;

    destination = &D_800C3E88;
    destination->field_0 = (s32)D_800C3E80[D_800BE9C0];
    D_800C3E8C = destination->field_0;
    D_800C3E7A = 0;
}
extern u8 D_800CC406[];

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
s32 func_15094F70();
void *func_15095760(void *, s16 *);
extern u8 D_800873D0[];
extern u8 D_80087408[];
extern u8 *D_8008CA4C[];

void *func_1502C408(void *arg0, s32 arg1) {
    Game58F80Sprite sprite;
    s32 width;
    s32 height;
    s32 texture;
    u8 scale;
    s16 angle;
    s32 alpha;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x54(sp) that no instruction touches; without this local the frame is 0x78 not 0x80 (score 220)
    s32 half;

    if (D_800BEAC0 != 0) {
        return arg0;
    }
    alpha = GAME58F80_ACTORS[arg1].unk_7;
    scale = GAME58F80_ACTORS[arg1].unk_122;
    angle = GAME58F80_ACTORS[arg1].unk_60;
    if (alpha == 0) {
        return arg0;
    }
    height = width = scale * 19;
    if (GAME58F80_ACTORS[arg1].active == 3) {
        height = width = scale * 15;
    }
    texture = func_1502C3BC(arg1);
    // RULE-EXCEPTION: layout, these two command blocks stay on one line each; the multi-line form scores 180
    { Game58F80Command *opening = arg0; arg0 = opening + 1; opening->first = 0xDE000000; opening->second = (u32)D_800873D0; }
    { Game58F80Command *sync = arg0; arg0 = sync + 1; sync->first = 0xE7000000; sync->second = 0; }
    // RULE-EXCEPTION: empty test, compiler-deleted block boundary before the call: without it the actor base lands in $t1 not $t0 from 0x1502C458 (score 2902); `arg0 != NULL` also scores 0
    if (arg0 == NULL) {
    }
    arg0 = (void *)func_15094F70(arg0, D_8008CA4C[texture], angle, &sprite, 0, 0, 0, 2, 3);
    sprite.x = GAME58F80_ACTORS[arg1].field_14;
    half = scale / 2;
    sprite.y = GAME58F80_ACTORS[arg1].field_18 + half;
    sprite.mode = 0;
    sprite.alpha = alpha;
    sprite.width = width;
    sprite.height = height;
    sprite.z = GAME58F80_ACTORS[arg1].field_1C;
    arg0 = func_15095760(arg0, &sprite.x);
    // RULE-EXCEPTION: layout, the multi-line form of this block scores 60
    { Game58F80Command *closing = arg0; arg0 = closing + 1; closing->first = 0xDE000000; closing->second = (u32)D_80087408; }
    return arg0;
}
typedef struct Game58F80ActorC608 {
    u8 pad0[7];
    u8 field_7;
    u8 pad8[0x58];
    s16 field_60;
    s16 field_62;
} Game58F80ActorC608;

extern u8 D_800BEAC0;
extern u8 D_800CC2D0;
extern u8 *D_8008CA4C[];

void func_1502C608(s32 arg0) {
    s32 limit;
    s16 pos;
    s16 delta;

    if (D_800BEAC0 == 0) {
        pos = ((Game58F80ActorC608 *)((u8 *)&D_800CC2D0 + arg0 * 0x32C))->field_60;
        delta = ((Game58F80ActorC608 *)((u8 *)&D_800CC2D0 + arg0 * 0x32C))->field_62;
        if (((Game58F80ActorC608 *)((u8 *)&D_800CC2D0 + arg0 * 0x32C))->field_7 != 0) {
            limit = D_8008CA4C[func_1502C3BC(arg0)][4] << 8;
            pos += delta;
            if (pos >= limit) {
                pos -= limit;
            } else if (pos < 0) {
                pos += limit;
            }
            ((Game58F80ActorC608 *)((u8 *)&D_800CC2D0 + arg0 * 0x32C))->field_60 = pos;
        }
    }
}
typedef struct Game58F80LodActor {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xE];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x1C];
    f32 scale;
    u8 pad40[0x188];
    u8 lod;
    u8 locked;
    u8 pad1CA[0xFA];
    u8 *models;
    u8 modelCount;
} Game58F80LodActor;

typedef struct Game58F80LodView {
    u8 pad0[0x2F8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad304[0xD0];
    struct Game58F80Rider *rider;
    u8 pad3D8[0x5C8];
} Game58F80LodView;

extern Game58F80LodView *D_800DBFF0;
extern f32 D_80096DE0;
extern f32 D_80096DE4;
extern u8 D_800BE616;
extern u8 D_800C35EA;
void func_150837D4(s32, s32, s32);

/* Semantic role: actor_update_distance_representation.
 * With override +1C9 zero, choose from the automatic prefix by view distance,
 * subject to kind, state, actor +3C and count checks; record applied ordinal +1C8.
 * These conditions do not establish unconditional distance bands.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void func_1502C6E8(s32 arg0, s16 arg1, s32 arg2) {
    Game58F80LodView *view;
    f32 delta;
    f32 distance;
    s32 selected;
    s32 maximum;
    s32 model;
    f32 ranges[4];
    u8 modelId;
    Game58F80LodActor *actor;

    actor = (Game58F80LodActor *)((u32)&D_800CC2D0 + arg0 * 0x32C);
    view = D_800DBFF0 + arg1;
    if (actor->locked == 0 && actor->kind != 7) {
        ranges[0] = 500.0f;
        ranges[1] = D_80096DE0;
        ranges[2] = D_80096DE4;
        ranges[3] = 2000.0f;
        maximum = actor->modelCount - 1;
        if (maximum != -1) {
            model = func_150849A0(actor);
            delta = view->x - actor->x;
            distance = delta * delta;
            delta = view->y - actor->y;
            delta *= delta;
            distance += delta;
            delta = view->z - actor->z;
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
            if (selected >= 2 && actor->scale < 3.0f) {
                selected--;
            }
            if (model != 0) {
                if (model == 0x5A && selected == 0) {
                    selected = 1;
                }
            } else if (D_800BE616 != 0) {
                selected = 1;
            }
            if (D_800C35EA == 1) {
                selected = 0;
            }
            if (maximum < selected) {
                selected = maximum;
                if (maximum < 0) {
                    selected = 0;
                }
            }
            if (selected != -1 && selected != actor->lod) {
                modelId = actor->models[selected];
                func_150837D4(arg0, modelId, 0);
                actor->lod = selected;
            }
        }
    }
}

typedef struct Game58F80RenderChild {
    u8 pad0[0x2C];
    s32 kind;
} Game58F80RenderChild;
typedef struct Game58F80RenderActor {
    u8 pad0[0x74], hiddenViews, pad75[0xB2], view127, pad128[0xA0];
    u8 lod, pad1C9[0xB];
    s32 model;
    u8 pad1D8[0x140];
    Game58F80RenderChild *child;
} Game58F80RenderActor;

void func_1502C6E8(s32, s16, s32);
void func_1502D54C(s32, void *);
void func_1502D630(Game58F80Actor *, s32 *, s32);
void *func_1502CCFC(Game58F80Command *, s32, void *, s32, s32, s32 *, s32, s32);
u8 func_150849CC(void *, s32 *);
extern void *D_800B0DF0;
extern s32 D_800BE9C8[], D_800BEBA4, D_800DF7C0;
extern u8 D_800DF7C4;

#define RENDER_ACTOR(index) ((Game58F80RenderActor *)(&D_800CC2D0 + (index) * 0x32C))
s32 func_1502C974(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 selected;
    s32 opacity;
    s32 color[4];
    s32 mask;
    s32 model;
    s32 original;
    s32 exceeded;

    original = arg0;
    if (D_800C3638 != 0 && D_800C3656 == 0 &&
        func_150229E4(RENDER_ACTOR(arg1)) == 0) {
        return arg0;
    }
    mask = 1 << arg2;
    if (mask == (RENDER_ACTOR(arg1)->hiddenViews & mask)) {
        return arg0;
    }
    if (func_1506196C((u8 *)RENDER_ACTOR(arg1), arg2) == 0) {
        return arg0;
    }
    if (RENDER_ACTOR(arg1)->model == 0) {
        return arg0;
    }
    if (arg3 != 4 && arg3 != 5 && arg3 != 3) {
        func_1502C6E8(arg1, arg2, arg3);
        selected = RENDER_ACTOR(arg1)->lod;
    } else {
        func_150849CC(RENDER_ACTOR(arg1), &selected);
    }
    func_1502D54C(arg1, color);
    if (*(s16 *)((u8 *)D_800B0DF0 + 0x3E) != 0) {
        func_1502D630((Game58F80Actor *)RENDER_ACTOR(arg1), color, arg2);
    } else {
        color[3] = 0xFF;
    }
    opacity = func_1506196C((u8 *)RENDER_ACTOR(arg1), arg2);
    if (opacity < 0xFF && RENDER_ACTOR(arg1)->child != NULL && RENDER_ACTOR(arg1)->child->kind == 0x100 &&
        arg2 != RENDER_ACTOR(arg1)->view127) {
        opacity = 0xFF;
    }
    if (arg3 == 4) {
        opacity = (opacity * D_800DF7C4) >> 8;
        model = D_800DF7C0;
    } else {
        model = RENDER_ACTOR(arg1)->model;
    }
    arg0 = (s32)func_1502CCFC((void *)arg0, arg1, (void *)arg2, model, opacity, color, arg3, arg4);
    exceeded = (D_800BEBA4 < ((arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return arg0;
}

void func_1502EC34(u8 *, s32 *, s32 *, s32 *, s32 *);
extern u8 D_800D9B68[];
extern u8 D_800D9B78[];

void func_1502CC34(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4, s32 *arg5, s32 *arg6, s32 *arg7, s32 *arg8, s32 *arg9, s32 *arg10, s32 *arg11, s32 *arg12, s32 *arg13) {
    s32 offset;
    u8 *first;
    u8 *second;

    offset = arg1 * 3;
    first = D_800D9B68 + offset;
    *arg4 = first[0];
    second = D_800D9B78 + offset;
    *arg5 = first[1];
    *arg6 = first[2];
    *arg7 = second[0];
    *arg8 = second[1];
    *arg9 = second[2];
    *arg10 = 0;
    *arg11 = 0;
    *arg12 = 0;
    *arg13 = arg3[3];
    if (arg0[0xA4] != 0) {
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
s32 func_15030F94(s32, void *, s32, s32);
s32 func_1515D914(s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32, s32, s32);
void func_151EFE88(void *);
extern u8 D_80082FC0[];
extern u8 D_80083140[];
extern u8 D_800832C0[];
extern u8 D_800C3E98[];
extern u8 D_C3E98[];
extern u32 *D_800C4488[];
extern u16 D_800C4778[];
extern u32 **D_800C48F0[];
extern u8 D_800D9900;
extern u8 D_800D9E28[];
extern s32 D_800DCD7C;
extern u8 D_800DD2E4[];

void *func_1502CCFC(Game58F80Command *dl, s32 arg1, void *arg2, s32 arg3, s32 arg4, s32 *arg5, s32 arg6, s32 arg7) {
    u8 *actor;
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

    actor = &D_800CC2D0 + arg1 * 0x32C;
    model = actor[4];
    if ((arg6 == 3) || (arg6 == 4) || (arg6 == 5)) {
        model = func_150849CC(actor, &lod);
    } else {
        lod = actor[0x1C8];
    }
    if (func_1503DA9C(actor, model, lod, (arg6 == 3) ? 0 : 1) != 0) {
        return dl;
    }
    view = D_800BE9C0;
    if (((s32 (*)[2])(actor + 0x28C))[lod][view] == 0) {
        return dl;
    }
    if (arg7 != 0) {
        { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)D_80084160; }
    } else {
        { Game58F80Command *g = dl++; g->first = 0xE7000000; g->second = 0; }
    }
    dl = func_1502F9FC(func_1502F01C(dl, arg1), arg1);
    { Game58F80Command *g = dl++; g->first = 0xDB06000C; g->second = arg3; }
    { Game58F80Command *g = dl++; g->first = 0xDB060004; g->second = ((s32 (*)[2])(actor + 0x28C))[lod][view] - 0x38; }
    func_1502CC34(actor, (s32)arg2, arg4, arg5, &primR, &primG, &primB, &envR, &envG, &envB, &fogR, &fogG, &fogB, &fogA);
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
    fogMode = *(s16 *)((u8 *)D_800B0DF0 + 0x3E);
    kind = actor[0x66] & 0xC;
    if (kind == 0xC) {
        { Game58F80Command *g = dl++; g->first = 0xD9FFFFFF; g->second = 0x20000; }
        { Game58F80Command *g = dl++; g->first = 0xD9BFFFFF; g->second = 0; }
    } else if (kind != 8) {
        { Game58F80Command *g = dl++; g->first = 0xD9BDFFFF; g->second = 0; }
        enabled = 0;
    } else if (D_800DCD7C != 0) {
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
        flags = (actor[0x2FE] == 0) ? 0xA : 2;
        if (D_800D9900 != 0) {
            flags |= 8;
        }
        dl = (Game58F80Command *)func_1515D914((s32)dl, (s32)arg2, (s32)*(f32 *)(actor + 0x14), (s32)*(f32 *)(actor + 0x18), (s32)*(f32 *)(actor + 0x1C), *(s32 *)(actor + 0x184), ((s32 *)(actor + 0x304))[(s32)arg2], actor[0x301], *(s32 *)(actor + 0x314) + D_800BE9C0 * 8, actor + 0x302, 2, (s32)(actor + 0x1DD), flags, (s32)D_800D9E28);
    }
    mode = -1;
    for (i = 0; i < D_800C4778[model]; i++) {
        if (!(*(s32 *)(actor + 0x94) & (1 << i))) {
            if (!(*(s32 *)(actor + 0x98) & (1 << i))) {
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
                if (D_800C48F0[model] != 0) {
                    { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = (u32)D_800C48F0[model][i]; }
                    continue;
                }
            } else {
                func_151EFE88(D_800C3E98);
                { Game58F80Command *g = dl++; g->first = 0xDA380003; g->second = (u32)D_C3E98; }
                { Game58F80Command *g = dl++; g->first = 0xDE000000; g->second = D_800C4488[model][i]; }
            }
        }
    }
    func_1502FD70(actor);
    actor[0x2FE] = 1;
    if (arg6 == 0) {
        dl = (Game58F80Command *)func_15030F94((s32)dl, actor, (s32)arg2, 1);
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
    u8 *p = &D_800CC2D0 + arg0 * 0x32C;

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
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern f32 D_80096DE8;
extern f32 D_80096DEC;
extern f32 D_80096DF0;
extern f32 D_80096DF4;
extern u8 D_800D2CA8[];
extern f32 D_800D9B1C;
extern f32 D_800D9B20;
extern u16 D_800DD2E8;
extern u16 D_800DD2EC;

void func_1502D630(Game58F80Actor *arg0, s32 *arg1, s32 arg2) {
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

    if (D_800D9B1C != 0.0f) {
        first = 1.0f / D_800D9B1C;
    } else {
        first = D_80096DE8;
    }
    if (D_800D9B20 != 0.0f) {
        last = 1.0f / D_800D9B20;
    } else {
        last = D_80096DEC;
    }
    step = (first - last) * D_80096DF0;
    near = (f32)(u32)D_800DD2E8 * step + last;
    far = (f32)(u32)D_800DD2EC * step + last;
    func_150A7A00(D_800D2CA8 + (arg2 << 6), arg0->field_14,
                 arg0->field_18, arg0->field_1C, &x, &y, &z, &w);
    w = (w != 0.0f) ? 1.0f / w : D_80096DF4;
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

void func_10004514(s32, s32, s32, s32);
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

void func_1502D824(Game58F80Anim *model, Game58F80Actor *actor, s32 output) {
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
        if (actor->unk_84 == 0xFFFF) {
            func_1505DFDC((struct Game83300Actor *)actor);
        }
        model = actor->unk_2D0;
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
                func_10004514(source, output, (length + 15) & ~15, 1);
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
                    func_10004514(source, output, (length + 15) & ~15, 1);
                }
                model->unk_38[index] = output + offset - model->unk_30[index];
                output += length;
            }
        }
    }
}

extern u16 D_800C4ED0[];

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
typedef struct Game58F80SkinTable {
    u8 pad0[8];
    u8 choices[2][3];
    u16 unk_E;
    s16 unk_10;
    u8 unk_12[0x17];
    u8 unk_29;
    u8 unk_2A[0x14];
    u16 unk_3E;
} Game58F80SkinTable;

extern Game58F80SkinTable *D_800D1C90[];
s32 func_1503CF20(s32, s32, void *, s32, s32);
s32 func_150838EC(u8 *, s32, s32, f32);
void func_15033FE0(GameCommand *, s32);
void func_150A81D0(s32 *, s32, void *, s32, s32, s16 *, s32, s32);
extern s32 D_800D19A0[];
extern s32 D_800C4BE0[];
extern u8 *D_8008422C[];
extern s32 D_80088554;
extern s32 D_80088558;
extern s32 D_8008857C;
extern u8 D_800C3FFA;
extern u16 D_800C3E7C;

void func_1502DB84(f32 *arg0, s32 arg1) {
    GameCommand commands[21];
    s32 model;
    u8 *remap;
    s16 height;
    s32 size;

    model = GAME58F80_ACTORS[arg1].model;
    remap = NULL;
    if (D_800D19A0[model] == 0) {
        // RULE-EXCEPTION: once-used copy, this block-scoped local is the scheduling boundary before 0x1502DBF4..0x1502DBFC (lbu $t4, lw $a2, or $a0); passing the field directly scores 739
        void *node;

        node = GAME58F80_ACTORS[arg1].unk_144;
        if (func_1503CF20(model, 0, node, 1, GAME58F80_ACTORS[arg1].unk_AC) != 0) {
            GAME58F80_ACTORS[arg1].unk_1D4 = 0;
            return;
        }
        if (D_800D19A0[model] == 0) {
            GAME58F80_ACTORS[arg1].unk_1D4 = 0;
            return;
        }
    }
    if (GAME58F80_ACTORS[arg1].unk_2D0 == NULL && func_150838EC((u8 *)&GAME58F80_ACTORS[arg1], 0, 0, 1.0f) != 0) {
        return;
    }
    if (D_800C4ED0[model] >= 2 && GAME58F80_ACTORS[arg1].unk_2D0 == NULL) {
        return;
    }
    size = func_1502DB20(model);
    if ((u32)(D_800C3E7C << 6) < D_800C3E88.field_0 + (size << 6) - D_800C3E8C) {
        GAME58F80_ACTORS[arg1].unk_1D4 = 0;
        return;
    }
    func_1502FD70(&GAME58F80_ACTORS[arg1]);
    GAME58F80_ACTORS[arg1].unk_1D4 = D_800C3E88.field_0;
    // RULE-EXCEPTION: block, the boundary keeps the unk_1D4 store at 0x1502DCF4 before the reload at 0x1502DCF8; both buffers at function scope score 1260. The ROM does not fix where the block ends: closing it at the end of the function also scores 0
    {
        u8 output[0x320];
        u8 table[0x44];

        if (D_800D1C90[model]->unk_29 != 0) {
            u8 *entry;
            s32 index;

            D_800C3FFA = 0;
            func_100226F0(table, D_800C4ED0[model]);
            entry = D_8008422C[D_800D1C90[model]->unk_29];
            while (*entry != 0xFF) {
                index = *entry++;
                table[index] = *entry++;
            }
            remap = table;
        }
        func_15033FE0(commands, arg1);
        func_1502D824(NULL, &GAME58F80_ACTORS[arg1], (s32)output);
        if (D_800C35EA != 1) {
            height = GAME58F80_ACTORS[arg1].fieldCC * GAME58F80_ACTORS[arg1].unk_150;
        } else {
            height = 0;
        }
        func_150A81D0(&D_800C3E88.field_0, (s32)arg0, GAME58F80_ACTORS[arg1].unk_2D0, D_800C4BE0[model], size,
                      &commands[0].opcode, (s32)remap, height);
    }
    GAME58F80_ACTORS[arg1].unk_7C = D_8008857C;
    if (D_80088558 != 0) {
        f32 phase;

        phase = D_80088554 / 32768.0f;
        if (GAME58F80_ACTORS[arg1].unk_1FC & 4) {
            GAME58F80_ACTORS[arg1].unk_1F8 -= D_80088558 * 0.03125f;
        }
        GAME58F80_ACTORS[arg1].unk_1F4 = phase - GAME58F80_ACTORS[arg1].unk_1F8;
        GAME58F80_ACTORS[arg1].unk_1F8 = phase;
        if (GAME58F80_ACTORS[arg1].unk_1FC & 2) {
            GAME58F80_ACTORS[arg1].unk_1FC &= ~3;
            GAME58F80_ACTORS[arg1].unk_1F4 = GAME58F80_ACTORS[arg1].unk_3C;
        } else {
            GAME58F80_ACTORS[arg1].unk_1FC |= 1;
        }
        if (GAME58F80_ACTORS[arg1].unk_246 & 0x40) {
            f32 speed;
            Game58F80Anim *anim;

            anim = GAME58F80_ACTORS[arg1].unk_2D0;
            // RULE-EXCEPTION: reuse, every step sums into $fv0 (0x1502DEF0..0x1502DF00) and the frame has no home for a second f32; a separate ratio local gives frame 0x428 and scores 214
            speed = D_80088558 * 0.03125f;
            speed = GAME58F80_ACTORS[arg1].unk_14C * speed;
            speed /= anim->unk_18[0];
            speed = GAME58F80_ACTORS[arg1].unk_3C / speed;
            anim->unk_10[0] = speed * 0.5f;
        }
    }
    D_800C3E7A += size;
}
typedef struct Game58F80Rider {
    u8 unk_0[0x197];
    u8 unk_197;
} Game58F80Rider;

typedef struct Game58F80PoseActor {
    u8 unk_0[4];
    u8 model;
    u8 kind;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8[7];
    u8 unk_F;
    u16 unk_10;
    u8 unk_12[2];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x20];
    f32 unk_40;
    u8 unk_44[0x18];
    s32 bone;
    u8 unk_60[5];
    u8 owner;
    u8 flags66;
    u8 unk_67[0xD];
    u8 hiddenViews;
    u8 unk_75[0x43];
    f32 unk_B8;
    u8 unk_BC[8];
    f32 unk_C4;
    f32 unk_C8;
    s16 unk_CC;
    u8 unk_CE[0x16];
    s16 unk_E4;
    u8 unk_E6[0x12];
    s32 unk_F8;
    u8 unk_FC[5];
    u8 flags101;
    u8 unk_102[0x25];
    u8 unk_127;
    u8 unk_128[0x24];
    f32 scaleXZ;
    f32 scaleY;
    f32 unk_154;
    f32 unk_158;
    u8 unk_15C[0x78];
    f32 (*matrices)[4][4];
    u8 unk_1D8[0x98];
    f32 unk_270;
    u8 unk_274[0x5C];
    Game58F80Anim *anim;
    u8 unk_2D4[0x28];
    u8 unk_2FC;
    u8 unk_2FD[0x1B];
    Game58F80RenderChild *child;
    Game58F80Rider *rider;
    u8 unk_320[0xC];
} Game58F80PoseActor;

#define POSE_ACTORS ((Game58F80PoseActor *)&D_800CC2D0)

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 D_80082FA4;
extern u8 D_800C3E78;
void *func_15072208(void *, s32);
void func_150A9B0C(f32 *, f32, f32, f32, f32, f32, f32);
void func_10023A10(void *, void *, s32);
void func_1502DB84(f32 *, s32);
#define POSE_ACTOR(index) (&(*(Game58F80PoseActor (*)[25])&D_800CC2D0)[index])

void func_1502DF38(s32 arg0, s32 arg1) {
    f32 mtx[4][4];
    f32 (*pose)[4][4];
    f32 scale;
    f32 len;
    s32 i;
    s32 j;
    s32 max;
    s32 visible;
    Game58F80PoseActor *owner;
    Game58F80PoseActor *child;
    Game58F80PoseActor *actor;

    actor = POSE_ACTOR(arg0);
    if (actor->scaleXZ == 0.0f) {
        actor->scaleXZ = 0.1f;
        actor->unk_154 = 0.1f;
    }
    if (actor->scaleY == 0.0f) {
        actor->scaleY = 0.1f;
        actor->unk_158 = 0.1f;
    }
    visible = ((actor->flags66 & 0x20) == 0x20) ? 0 : 1;
    if (actor->rider != NULL && actor->rider->unk_197 != 0) {
        visible = 0;
    }
    if ((1 << arg0) & D_800C3E74) {
        visible = 0;
    }
    if (actor->model == 0x8A) {
        child = func_15072208(actor, 0);
        if (child != NULL && child->rider != NULL && child->rider->unk_197 != 0) {
            visible = 0;
        }
    }
    if (visible != 0) {
        if ((actor->hiddenViews & 0xF) == 0xF) {
            return;
        }
        max = 0;
        for (i = 0; i <= D_80082FA4; i++) {
            s32 level = func_1506196C((u8 *)actor, i);
            if (max < level) {
                max = level;
            }
        }
        if (max == 0) {
            return;
        }
    }
    D_800C3E78 = arg0;
    if (actor->owner != 0 && !(actor->flags101 & 0x10)) {
        s32 index;
        index = actor->owner - 1;
        pose = POSE_ACTOR(index)->matrices;
        if (pose == NULL) {
            return;
        }
        pose += actor->bone;
        if (!(actor->flags101 & 4)) {
            for (i = 0; i < 3; i++) {
                if (i == 1) {
                    scale = actor->scaleY;
                } else {
                    scale = actor->scaleXZ;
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
                    scale = actor->scaleY / len;
                } else {
                    scale = actor->scaleXZ / len;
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
        func_150A9B0C(mtx[0], actor->unk_B8, actor->unk_40, actor->unk_C4,
                      actor->scaleXZ, actor->scaleY, actor->scaleXZ);
        if (actor->flags101 & 0x10) {
            pose = POSE_ACTOR(actor->owner - 1)->matrices;
            owner = POSE_ACTOR(actor->owner - 1);
            if (pose == NULL) {
                mtx[3][0] = 0;
                mtx[3][1] = 0;
                mtx[3][2] = 0;
            } else {
                pose += actor->bone;
                mtx[3][0] = (*pose)[3][0];
                mtx[3][1] = (*pose)[3][1];
                mtx[3][2] = (*pose)[3][2];
            }
        } else {
            owner = actor;
            mtx[3][0] = actor->x;
            mtx[3][1] = actor->y + actor->scaleY * actor->unk_C8;
            mtx[3][2] = actor->z;
        }
        if (owner->anim != NULL && owner->anim->unk_28[0] == 0) {
            mtx[3][1] += owner->unk_CC;
        }
    }
    if (arg1 != 0) {
        POSE_ACTOR(arg0)->matrices = (void *)D_800C3E88.field_0;
        func_10023A10(mtx, POSE_ACTOR(arg0)->matrices, 0x40);
        D_800C3E88.field_0 += 0x40;
        D_800C3E7A++;
    } else {
        func_1502DB84(mtx[0], arg0);
    }
}
extern u8 D_800C3E90;

void func_1502E474(void) {
    if ((u16)D_800C3E7A != 0) {
        func_150A9984(D_800C3E80[D_800BE9C0], (u16)D_800C3E7A);
    }
    D_800C3E90 = 1;
}

void func_1502E9FC(s32, s32);
extern u16 D_800D2340;
extern u8 D_800C3660;
extern s32 D_800BE628;
extern u8 D_800D9C10[];
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
s32 func_1503F904(void *, s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);

void func_1502E4C4(s32 arg0) {
    Game58F80PoseActor *actor;
    s32 i;
    s32 bit;
    s32 max;
    f32 width;
    f32 offset;
    f32 limit;
    f32 base;
    Game58F80SkinTable **slot;
    u16 value;
    s32 failed;
    s32 dist;
    s32 range;
    s32 state;
    s32 prev;
    s32 type;
    u8 *viewport;

    bit = 1;
    actor = &POSE_ACTORS[arg0];
    type = actor->model;
    if (actor->kind == 7) {
        actor->hiddenViews &= ~0xF;
        return;
    }
    prev = actor->hiddenViews;
    actor->hiddenViews |= 0xF;
    if (D_800C3638 != 0 && D_800C3656 == 0 && func_150229E4(actor) == 0) {
        return;
    }
    if (actor->unk_127 != 0xFF && !(D_800D2340 & (1 << actor->unk_127))) {
        return;
    }
    if ((actor->flags101 & 1) == 1) {
        return;
    }
    if (actor->unk_7 == 0) {
        return;
    }
    if (actor->owner != 0) {
        actor->hiddenViews = POSE_ACTORS[actor->owner - 1].hiddenViews;
        return;
    }
    slot = &D_800D1C90[type];
    width = (f32)(*slot)->unk_E * actor->scaleXZ;
    offset = (f32)(*slot)->unk_E * actor->scaleY;
    limit = (f32)((*slot)->unk_10 + actor->unk_CC) * actor->scaleY;
    actor->unk_270 = width;
    range = actor->unk_10;
    if (D_800C35EA == 1 && D_800C3660 == 0) {
        range = 0;
    }
    max = 0;
    if (actor->flags101 & 0x80) {
        base = 0.0f;
    } else {
        value = (*slot)->unk_3E;
        if (value == 0) {
            base = actor->unk_E4;
        } else if (value == 1) {
            base = 0.0f;
        } else {
            base = value * actor->scaleXZ;
        }
    }
    for (i = 0; i <= D_80082FA0; i++) {
        void *view;
        s32 reach;
        view = (void *)(i * 0x180 + D_800BE628);
        viewport = &D_800D9C10[i * 0x40];
        failed = 0;
        if (D_800DBFF0[i].rider->unk_197 != 0) {
            reach = 100000;
        } else {
            reach = range;
        }
        dist = func_150A6360(view, viewport, actor->x, actor->y + limit, actor->z, width, offset, 20000.0f);
        if (dist == 0) {
            failed = 1;
        } else {
            if (dist < 0) {
                dist = -dist;
            }
            if (max < dist) {
                max = dist;
            }
            if ((actor->flags66 & 0x80) != 0x80 && dist <= base && D_800C35EA != 1) {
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
                func_1506160C((u8 *)actor, state, 0, 0, i);
            } else {
                actor->unk_F |= (1 << i) << 4;
                func_1506160C((u8 *)actor, 9, 0, 0, i);
                state = -1;
            }
            if ((actor->unk_F8 & 0x800000) && state != 8 && D_800C35EA != 1) {
                if (func_1503F904(actor, i, prev) != 0) {
                    failed = 1;
                }
            }
        } else {
            state = 10;
        }
        if (state != -1) {
            func_1506160C((u8 *)actor, state, 1, 0, i);
        }
        if (failed == 0) {
            actor->hiddenViews &= ~bit;
        }
        if (func_1506196C((u8 *)actor, i) == 0) {
            actor->hiddenViews |= bit;
        }
        bit <<= 1;
    }
    func_1502E9FC((s32)actor, max);
    if (actor->child != NULL && (actor->child->kind == 0x10000 || actor->rider->unk_197 != 0)) {
        actor->hiddenViews |= 1 << arg0;
    }
    if (D_800C35EA != 1) {
        if (actor->unk_2FC != 0) {
            actor->hiddenViews |= actor->unk_2FC;
        }
    }
}
void func_1502E9FC(s32 arg0, s32 arg1) {
}
void func_1502EA0C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    arg0[0xA4] = 4;
    arg0[0xA5] = 0;
    arg0[0xA6] = arg5;
    *(s32 *)(arg0 + 0xA0) = (arg4 << 0x18) | (arg1 << 0x10) | (arg2 << 8) | arg3;
    arg0[0xA7] = 0xFF;
}
void func_1502EA50(u8 *arg0) {
    arg0[0xA4] = 5;
}
void func_1502EA60(u8 *arg0, s32 arg1) {
    arg0[0xA4] = 2;
    arg0[0xA5] = 0xFF;
    arg0[0xA6] = arg1;
}
void func_1502EA7C(u8 *arg0, s32 arg1) {
    arg0[0xA4] = 3;
    arg0[0xA5] = 0xFF;
    arg0[0xA6] = arg1;
}
void func_1502EA98(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0xA4);
    if ((temp_v0 != 6) && (temp_v0 != 7)) {
        if (arg5 != 0) {
            *(u8 *)((u8 *)arg0 + 0xA5) = 0xFF;
        } else {
            *(s8 *)((u8 *)arg0 + 0xA5) = 0;
        }
        *(s32 *)((u8 *)arg0 + 0xA0) = (s32) ((arg4 << 0x18) | (arg1 << 0x10) | (arg2 << 8) | arg3);
        *(s8 *)((u8 *)arg0 + 0xA6) = (s8) arg6;
    }
    *(u8 *)((u8 *)arg0 + 0xA4) = 6U;
}
extern s32 D_800BE9E4;

void func_1502EAFC(void *arg0) {
    switch (*(u8 *)((u8 *)arg0 + 0xA4)) {
    case 2:
    case 3: {
        s32 lo = *(u8 *)((u8 *)arg0 + 0xA6) * D_800BE9E4;
        u8 v1 = *(u8 *)((u8 *)arg0 + 0xA5);

        if (lo < (s32) v1) {
            *(u8 *)((u8 *)arg0 + 0xA5) = (u8) (v1 - lo);
        } else {
            *(u8 *)((u8 *)arg0 + 0xA5) = 0U;
        }
    }
        break;
    case 5: {
        s32 t1 = D_800BE9E4 * 0xA;
        u8 v1 = *(u8 *)((u8 *)arg0 + 0xA7);

        if (t1 < (s32) v1) {
            *(u8 *)((u8 *)arg0 + 0xA7) = (u8) (v1 - t1);
        } else {
            *(u8 *)((u8 *)arg0 + 0xA4) = 0U;
        }
    }
        /* fallthrough */
    case 4:
        *(u8 *)((u8 *)arg0 + 0xA5) += *(u8 *)((u8 *)arg0 + 0xA6) * D_800BE9E4;
        break;
    case 6: {
        s32 lo = *(u8 *)((u8 *)arg0 + 0xA6) * D_800BE9E4;
        u8 v1 = *(u8 *)((u8 *)arg0 + 0xA5);

        if ((s32) v1 < (0xFF - lo)) {
            *(u8 *)((u8 *)arg0 + 0xA5) = (u8) (v1 + lo);
        } else {
            *(u8 *)((u8 *)arg0 + 0xA5) = 0xFFU;
        }
        *(u8 *)((u8 *)arg0 + 0xA4) = 7U;
    }
        break;
    case 7: {
        s32 lo = *(u8 *)((u8 *)arg0 + 0xA6) * D_800BE9E4;
        u8 v1 = *(u8 *)((u8 *)arg0 + 0xA5);

        if (lo < (s32) v1) {
            *(u8 *)((u8 *)arg0 + 0xA5) = (u8) (v1 - lo);
        } else {
            *(u8 *)((u8 *)arg0 + 0xA4) = 0U;
        }
    }
        break;
    }
}
f32 func_15047C00(f32);

void func_1502EC34(u8 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4) {
    f32 value;
    u32 packed;

    switch (arg0[0xA4]) {
    case 1:
        *arg1 = arg0[0xA5];
        *arg2 = arg0[0xA6];
        *arg3 = arg0[0xA7];
        packed = *(u32 *)(arg0 + 0xA0);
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
        *arg4 = arg0[0xA5];
        if (arg0[0xA4] == 3) {
            *arg4 = 0xFF - *arg4;
        }
        return;
    case 4:
    case 5: {
        s32 alpha;

        alpha = (*(s32 *)(arg0 + 0xA0) >> 24) & 0xFF;
        *arg1 = (*(s32 *)(arg0 + 0xA0) >> 16) & 0xFF;
        *arg2 = (*(s32 *)(arg0 + 0xA0) >> 8) & 0xFF;
        *arg3 = *(u32 *)(arg0 + 0xA0) & 0xFF;
        value = func_15047C00((f32)(u32)arg0[0xA5] * 0.024543693f);
        *arg4 = (s32)((f32)alpha + (64.0f * ((value + 1.0f) * 0.5f)));
        *arg4 += ((0xFF - *arg4) * (0xFF - arg0[0xA7])) >> 8;
    } break;
    case 6:
    case 7: {
        s32 alpha;

        alpha = (*(s32 *)(arg0 + 0xA0) >> 24) & 0xFF;
        *arg1 = (*(s32 *)(arg0 + 0xA0) >> 16) & 0xFF;
        *arg2 = (*(s32 *)(arg0 + 0xA0) >> 8) & 0xFF;
        *arg3 = *(u32 *)(arg0 + 0xA0) & 0xFF;
        *arg4 = 0xFF - ((arg0[0xA5] * alpha) >> 8);
    } break;
    }
}
extern u8 D_800CC33A[];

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
void func_1507E3C0(void *);

void func_1502EEF4(s32 arg0) {
    u8 state;
    s32 i;

    for (i = 0; i != 2; i++) {
        if (((Game58F80Actor *)&D_800CC2D0)[arg0].field6C[i] >= 10) {
            continue;
        }
        state = func_1502EE8C(arg0, i);
        if (state == 0) {
            if (((Game58F80Actor *)&D_800CC2D0)[arg0].field6C[i] > 0) {
                ((Game58F80Actor *)&D_800CC2D0)[arg0].field6C[i]--;
            }
        } else if (state == 1) {
            if (((Game58F80Actor *)&D_800CC2D0)[arg0].field6C[i] < 2) {
                ((Game58F80Actor *)&D_800CC2D0)[arg0].field6C[i]++;
            }
        } else {
            ((Game58F80Actor *)&D_800CC2D0)[arg0].field6C[i] = 1;
        }
    }
    func_1507E3C0(&((Game58F80Actor *)&D_800CC2D0)[arg0]);
}
typedef struct Game58F80TileExtent {
    u32 words[2];
    u16 width;
    u16 height;
} Game58F80TileExtent;

typedef struct Game58F80TileCommand {
    u32 word0;
    u32 word1;
} Game58F80TileCommand;

extern Game58F80TileExtent *D_800C5338[];

u8 *func_1507E908(void *, s32);

void *func_1502F01C(Game58F80Command *arg0, s32 arg1) {
    Game58F80TileExtent *tiles;
    u8 selected[2];
    Game58F80Actor *actor;
    u8 *record;
    u8 kind;
    s32 index;

    actor = &GAME58F80_ACTORS[arg1];
    kind = actor->model;
    record = NULL;
    for (index = 0; index != 2; index++) {
        s32 values[2];
        u8 selection = actor->field6C[index];

        if (selection >= 10) {
            selected[index] = selection - 10;
        } else {
            selected[index] = D_800D1C90[kind]->choices[index][selection];
            if (actor->unk_6F && !record) {
                record = func_1507E908(actor, actor->unk_6F);
            }
            if (record) {
                values[0] = record[0];
                values[1] = record[1];
                if (record) {
                    if (values[index] != D_800D1C90[kind]->choices[index][2]) {
                        if (!actor->field6C[index]) {
                            selected[index] = values[index];
                        }
                    } else {
                        selected[index] = values[index];
                    }
                }
            }
        }
    }
    tiles = D_800C5338[actor->model];
    if (tiles) {
        { Game58F80Command *g = arg0++; g->first = 0xDB060018; g->second = tiles[selected[0]].words[0]; }
        { Game58F80Command *g = arg0++; g->first = 0xDB06001C; g->second = tiles[selected[1]].words[0]; }
        { Game58F80Command *g = arg0++; g->first = 0xDB060028; g->second = tiles[actor->unk_68].words[0]; }
        { Game58F80Command *g = arg0++; g->first = 0xDB06002C; g->second = tiles[actor->unk_69].words[0]; }
    }
    return arg0;
}

extern s32 D_80082FA0;

typedef struct Game58F80LinkActor {
    s32 active;
    u8 pad4[3];
    u8 field7;
    u8 field8;
    u8 field9;
    u8 fieldA;
    u8 fieldB[4];
    u8 fieldF;
    u8 pad10[4];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 pad24[0x18];
    f32 field3C;
    f32 field40;
    u8 pad44[0x18];
    s32 field5C;
    u8 pad60[5];
    u8 owner65;
    u8 pad66[0x10];
    u16 field76;
    u16 field78;
    u16 field7A;
    u8 pad7C[0x85];
    u8 flags101;
    u8 pad102[0x7E];
    f32 field180;
    u8 pad184[0x50];
    f32 (*transforms)[4][4];
    u8 pad1D8[0x154];
} Game58F80LinkActor;

void func_1502F264(s32 arg0) {
    Game58F80LinkActor *actor = (Game58F80LinkActor *)((u32)&D_800CC2D0 + arg0 * 0x32C);
    Game58F80LinkActor *parent;
    f32 (*transform)[4][4];
    u8 *src;
    u8 *dst;
    s32 i;

    if (actor->owner65 != 0) {
        parent = &((Game58F80LinkActor *)&D_800CC2D0)[actor->owner65 - 1];
        if ((actor->flags101 & 2) != 2) {
            transform = parent->transforms;
            if (transform == NULL) {
                actor->field14 = parent->field14;
                actor->field18 = parent->field18;
                actor->field1C = parent->field1C;
            } else {
                transform += actor->field5C;
                actor->field14 = (*transform)[3][0];
                actor->field18 = (*transform)[3][1];
                actor->field1C = (*transform)[3][2];
            }
            actor->field180 = parent->field180;
            actor->field20 = -4.0f;
            if (!(actor->flags101 & 0x20)) {
                actor->field76 = parent->field76;
                actor->field3C = parent->field3C;
                actor->field40 = parent->field40;
                actor->field76 = parent->field76;
                actor->field7A = parent->field7A;
                actor->field78 = parent->field78;
            }
            if (!(actor->flags101 & 0x40)) {
                actor->field7 = parent->field7;
                actor->field8 = parent->field8;
                actor->field9 = parent->field9;
                actor->fieldA = parent->fieldA;
                actor->fieldF = parent->fieldF;
                for (i = 0, src = (u8 *)parent, dst = (u8 *)actor; i <= D_80082FA0; i++, src++, dst++) {
                    dst[0xB] = src[0xB];
                }
            }
        }
    }
}

void func_1502F490(Game58F80Actor *, f32 *, f32 *, f32 *, s32);
extern u8 D_800CC2D0;
extern u8 D_800D121C;

void func_1502F3C8(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (GAME58F80_ACTORS[i].active == 0) {
            continue;
        }
        if (GAME58F80_ACTORS[i].field_274 == 0) {
            continue;
        }
        GAME58F80_ACTORS[i].field_18 = GAME58F80_ACTORS[i].field_180;
        func_1502F490(&GAME58F80_ACTORS[GAME58F80_ACTORS[i].field_274 - 1], &GAME58F80_ACTORS[i].field_14, &GAME58F80_ACTORS[i].field_18, &GAME58F80_ACTORS[i].field_1C, GAME58F80_ACTORS[i].field_19E);
        if (GAME58F80_ACTORS[i].field_18 < GAME58F80_ACTORS[i].field_180) {
            GAME58F80_ACTORS[i].field_18 = GAME58F80_ACTORS[i].field_180;
        } else {
            GAME58F80_ACTORS[i].field_180 = GAME58F80_ACTORS[i].field_18;
        }
    }
}
typedef struct {
    u32 start;
    s32 count;
    s32 index;
} Game58F80Seg;

typedef struct {
    s32 offset[3];
} Game58F80Tri;

extern Game58F80Tri *D_800C6070[];
extern s32 D_800D19A0[];
extern u16 D_800C5EF8[];
extern Game58F80Seg *D_800C5C08[];
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void func_1502F490(Game58F80Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4) {
    f32 delta[3];
    f32 hit[3];
    s32 idx[3];
    s32 j;
    s32 k;
    s32 found;
    s32 model;
    u8 *mtx;
    s16 *verts[3];
    f32 tri[2][3][3];
    f32 e1[2][3];
    f32 e2[2][3];
    s32 i;
    f32 u;
    f32 v;

    model = arg0->model;
    if (D_800C6070[model] == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        verts[i] = (s16 *)(D_800C6070[model][arg4].offset[i] + D_800D19A0[model]);
    }
    j = 0;
    found = 0;
    do {
        if (j == D_800C5EF8[model]) {
            return;
        }
        for (i = 0; i < 3; i++) {
            if (!((1 << i) & found)) {
                if ((u32)verts[i] >= D_800C5C08[model][j].start &&
                    (u32)verts[i] < D_800C5C08[model][j].start + D_800C5C08[model][j].count * 16) {
                    found = (1 << i) | found;
                    idx[i] = D_800C5C08[model][j].index;
                }
            }
        }
        j++;
    } while (found != 7);
    if (*(u8 **)((u8 *)arg0 + 0x1D8) == NULL || *(u8 **)((u8 *)arg0 + 0x1D4) == NULL) {
        return;
    }
    mtx = *(u8 **)((u8 *)arg0 + 0x1D8);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            mtx = *(u8 **)((u8 *)arg0 + 0x1D4);
        }
        for (k = 0; k < 3; k++) {
            func_150A7960(mtx + (idx[k] << 6), verts[k][0], verts[k][1], verts[k][2],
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
extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_10023A10(void *arg0, void *arg1, s32 arg2);

void func_1502F948(void *arg0) {
    s32 temp_v1;
    void *temp_v0;

    if ((*(s32 *)((u8 *)arg0 + 0xF8) & 0x4000) == 0 ||
        *(s32 *)((u8 *)arg0 + 0x264) == 0 ||
        *(void **)((u8 *)arg0 + 0x1D4) == 0) {
        return;
    }
    temp_v1 = *(u8 *)((u8 *)arg0 + 4);
    if (*(void **)((u8 *)arg0 + 0x1D8) == 0) {
        temp_v0 = func_10003C40(D_800C4ED0[temp_v1] << 6, 1, 1, 2);
        *(void **)((u8 *)arg0 + 0x1D8) = temp_v0;
        if (temp_v0 == 0) {
            return;
        }
    }
    func_10023A10(*(void **)((u8 *)arg0 + 0x1D4), *(void **)((u8 *)arg0 + 0x1D8), D_800C4ED0[temp_v1] << 6);
}
void *func_150C3160(void *, void *);

void *func_1502F9FC(Game58F80Command *dl, s32 arg1) {
    Game58F80Actor *actor;
    Game58F80TileExtent **table;
    Game58F80TileExtent *extent;
    s32 kind;
    s32 tile;
    s32 i;
    s32 uls;
    s32 ult;
    s32 lrs;
    s32 lrt;

    actor = &GAME58F80_ACTORS[arg1];
    kind = actor->model;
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
            uls = (u16)(GAME58F80_ACTORS[arg1].tileOrigin[0][i] + 2);
            ult = (u16)(GAME58F80_ACTORS[arg1].tileOrigin[1][i] + 2);
            lrs = (u16)(extent->width * 4 - 2);
            lrt = (u16)(extent->height * 4 - 2);
            { Game58F80Command *g = dl++; g->first = (((u16)uls & 0xFFF) << 12) | 0xF2000000 | ((u16)ult & 0xFFF); g->second = (((5 - i) & 7) << 24) | (((u16)lrs & 0xFFF) << 12) | ((u16)lrt & 0xFFF); }
        }
    }
    return dl;
}
extern u8 D_800C35EA;
extern u8 D_800C3638;
extern u16 D_800C5A90[];
extern void *D_800D1588[];
void func_150837D4(s32, s32, s32);
void func_1505E650(void *, u16, f32, f32, f32, f32, s32);

/* Semantic role: actor_apply_representation_override.
 * Zero returns; 0xFF clears the override and applies entry zero. Other selectors
 * apply a changed, in-range one-based entry, then check routes and expression.
 * Rejected nonzero selectors remain stored and still inhibit automatic choice.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void func_1502FBE8(u8 *actor) {
    s32 next;
    void *old;
    s32 selection;

    if (actor[0x1C9] == 0) {
        return;
    }
    old = D_800D1588[actor[4]];
    if (actor[0x1C9] == 0xFF) {
        actor[0x1C9] = 0;
        next = 0;
    } else {
        next = actor[0x1C9] - 1;
        if (next >= actor[0x2C9] || next == actor[0x1C8]) {
            return;
        }
    }
    selection = (*(u8 **)(actor + 0x2C4))[next];
    func_150837D4((actor - &D_800CC2D0) / 0x32C, selection, 0);
    actor[0x1C8] = next;
    if (D_800C35EA == 1) {
        D_800C3638 = 0;
    }
    if (old != D_800D1588[selection]) {
        if (*(u16 *)(actor + 0x84) >= D_800C5A90[selection]) {
            *(u16 *)(actor + 0x84) = 0xFFFF;
            func_1505E650(actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        } else {
            s32 anim = *(u16 *)(actor + 0x84);

            *(u16 *)(actor + 0x84) = 0xFFFF;
            func_1505E650(actor, anim, 1.0f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (D_800C35EA == 1) {
        D_800C3638 = 1;
    }
    func_1507EABC(actor);
}extern u8 D_80038080;
extern s32 D_800BE9F0;
extern u8 D_800D2040;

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

    if ((D_80038080 == 0) && (D_800BE9F0 == 0x1D)) {
        (&D_800D2040)[id] = 2;
        return;
    }
    slot = &(&D_800D2040)[id];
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
 * the display lists func_1502BAD0 and func_1502CCFC open and close their command
 * lists with (game_BC510 calls them too). 0x00400000 has no name in this GBI.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern Mtx D_89470;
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

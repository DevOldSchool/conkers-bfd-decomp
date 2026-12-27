#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B8F40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

typedef struct Game1B8F40Node {
    EffectLink link;
    u8 padC[0x18];
    void *owner;
    u8 type;
} Game1B8F40Node;

typedef struct Game1B8F40Effect {
    u8 pad0[0x10];
    u8 field10[0x1C];
    s32 field2C;
    s32 field30;
} Game1B8F40Effect;

Game1B8F40Effect *func_1518BCD0(void *, u8, s32);

typedef struct Game1B8F40Spawn {
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    s16 field10;
    s16 field12;
    void *owner;
    u8 type;
    s8 field19;
    s8 field1A;
} Game1B8F40Spawn;

Game1B8F40Effect *func_1518BA90(Actor *owner, u8 arg1, s32 group) {
    EffectLink *(*block)[104];
    Game1B8F40Spawn spawn;
    Game1B8F40Node *node;
    s32 i;

    if (owner == 0) {
        return 0;
    }
    i = 0;
    do {
        block = &gEffectLists[i];
        for (node = (Game1B8F40Node *)(*block)[31]; node != 0; node = (Game1B8F40Node *)node->link.next) {
            if (node->owner == owner ||
                node->type == owner->unique_id) {
                return (Game1B8F40Effect *)node;
            }
        }
        i++;
    } while ((EffectLink *(*)[104])&gEffectWalkDepth != &gEffectLists[i]);

    switch (owner->id + 1) {
    case 0:
        return 0;
    case 8:
        spawn.field12 = 0x37;
        spawn.field10 = 4;
        spawn.field19 = 5;
        spawn.field1A = 0x13;
        spawn.x = 2.76f;
        spawn.y = 5.96f;
        spawn.z = 3.21f;
        spawn.scale = 5.0f;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        spawn.field12 = 0;
        spawn.field10 = 5;
        spawn.field19 = 5;
        spawn.field1A = 0x13;
        spawn.x = 10.0f;
        spawn.y = 10.0f;
        spawn.z = 10.0f;
        spawn.scale = 10.0f;
        break;
    default:
        return 0;
    }
    spawn.owner = owner;
    spawn.type = owner->unique_id;
    return func_1518BCD0(&spawn, arg1, group);
}

void func_1518BBF4(Actor *owner) {
    EffectLink *(*block)[104];
    EffectLink *(*end)[104];

    if (owner != 0) {
        for (block = gEffectLists, end = gEffectLists + 2; block != end; block++) {
            Game1B8F40Node *node;

            node = (Game1B8F40Node *)(*block)[31];
            gEffectWalkDepth += 1;
            if (node != 0) {
                EffectLink **link;

                link = &gEffectWalkNext[gEffectWalkDepth];
                do {
                    *link = node->link.next;
                    node->owner = owner;
                    if ((owner != 0) || (node->type == owner->unique_id)) {
                        effect_destroy((u8 *)node);
                    }
                    link = &gEffectWalkNext[gEffectWalkDepth];
                    node = (Game1B8F40Node *)*link;
                } while (node != 0);
            }
            gEffectWalkDepth -= 1;
        }
    }
}
void *memcpy(void *, const void *, u32);

Game1B8F40Effect *func_1518BCD0(void *arg0, u8 arg1, s32 group) {
    Game1B8F40Effect *temp_v0;

    temp_v0 = effect_create(0x1F, group, 0x44, 1, (s32) arg1, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    memcpy(temp_v0->field10, arg0, 0x1C);
    temp_v0->field2C = random_u32() & 0x1F;
    temp_v0->field30 = random_u32() & 0x1F;
    return temp_v0;
}

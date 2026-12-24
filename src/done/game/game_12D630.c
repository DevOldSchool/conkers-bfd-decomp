#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12D630.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

void func_15100180(struct127 *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = arg0->unique_id;
    func_151494E0(&sp, 0x48);
}
typedef struct Game12D630Actor {
    u8 pad0[0x3B];
    u8 field3B;
} Game12D630Actor;

typedef struct {
    Game12D630Actor *actor;
    u8 field4;
    u8 pad5;
    s16 field6;
} Game12D630EffectPacket;

void *func_10022EC0(void *, const void *, u32);

void func_151001B4(Game12D630Actor *arg0) {
    Game12D630EffectPacket packet;
    u8 *effect;

    packet.actor = arg0;
    packet.field4 = arg0->field3B;
    packet.field6 = 0;
    effect = func_15149130(0x12C, -1, 0x4E, -1, 0, 0x3B, 8, 0xFF, 1);
    if (effect != 0) {
        func_10022EC0(effect + 0x28, &packet, sizeof(packet));
    }
}
void func_15149514(s32, u8, s32, s32, s32);
void func_15100230(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *owner;

    owner = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x48) {
        if (arg1->subject.address == (s32)owner->actor) {
            goto hit;
        }
        if (arg1->unk_04.key == owner->actorKey) {
        hit:
            func_1516972C(arg0);
        }
    } else {
        func_15149514((s32) arg1, arg2, (s32) &owner->actor, (s32) &owner->actorKey, (s32) arg0);
    }
}

typedef struct Game12D630Payload {
    struct127 *actor;
    u8 actorKey;            // the actor's unique_id
    s16 timer;              // goes down while the actor has unk_318
} Game12D630Payload;

void func_151002BC(TimedEffect *arg0) {
    u8 *temp_v1;
    u8 *temp_v0;

    temp_v0 = (u8 *)(arg0 + 1);
    temp_v1 = (void *)(*(void **)temp_v0);
    if ((*(s32 *)((u8 *)temp_v1 + 0) == 0) || ((*(u8 *)((u8 *)temp_v1 + 4) == 0xFF)) || (*(u8 *)((u8 *)temp_v0 + 4) != *(u8 *)((u8 *)temp_v1 + 0x3B))) {
        arg0->timer = -1;
        return;
    }
    if (*(s32 *)((u8 *)temp_v1 + 0x318) != 0) {
        *(s16 *)((u8 *)temp_v0 + 6) = (s16) (*(s16 *)((u8 *)temp_v0 + 6) - D_800BE9E4);
    }
}

#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_174BF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_effect_dispatch_engine.md
 */

void func_15147740(TrailEffect *arg0) {
    s8 light;
    u8 type;
    u8 effect;
    u8 behaviour;
    s8 done;

    done = 0;
    if (arg0->flags & 1) {
        arg0->timer -= gFrameTicks;
        if (arg0->timer < 0) {
            done = 1;
        }
    }
    type = arg0->updateCallback;
    if (type >= 0xF) {
        effect_destroy(arg0);
        return;
    }
    behaviour = type;
    if (behaviour != 0 && done == 0) {
        if (D_8008A200[type](arg0, done) == 0) {
            done = 1;
        }
    }
    effect = arg0->updateCallback2;
    if (effect >= 0x12) {
        effect_destroy(arg0);
        return;
    }
    if (effect != 0 && done == 0) {
        if (D_8008A23C[effect](arg0, done) == 0) {
            done = 1;
        }
    }
    if (arg0->flags & 0x10) {
        light = arg0->updateCallback3;
        if (light < -1 || light >= 8) {
            effect_destroy(arg0);
            return;
        }
        if (light != -1 && done == 0) {
            if (D_8008A284[light](arg0, done) == 0) {
                done = 1;
            }
        }
    }
    if (done != 0) {
        effect_destroy(arg0);
    }
}
void trail_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x84, arg0);
}
void trail_effect_release_lights(TrailEffect *arg0);

void trail_effect_free_later(void *arg0) {
    trail_effect_release_slots(arg0);
    trail_effect_release_lights(arg0);
    effect_free_later(arg0);
}
void trail_effect_free(void *arg0) {
    trail_effect_release_slots(arg0);
    trail_effect_release_lights(arg0);
    effect_free(arg0);
}
void memory_set_tag(void *, s32);

void trail_effect_release_lights(TrailEffect *arg0) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)arg0->lights.lights[i] != 0) {
            memory_set_tag((void *)(s32)arg0->lights.lights[i], 4);
        }
    }
    if ((s32)arg0->lights.ambient != 0) {
        memory_set_tag((void *)(s32)arg0->lights.ambient, 4);
    }
}
typedef struct Game174BF0State {
    u8 pad_0[0x20];
    s32 field_20;
} Game174BF0State;

void func_151479E0(Game174BF0State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field_20;
    if (temp_v0 < 0) {
        temp_v0 = 0;
    } else if (temp_v0 >= 0x14) {
        temp_v0 = 0;
    }
    D_8008A2F0[temp_v0]();
}

void func_15147A30(Game174BF0State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field_20;
    if (temp_v0 < 0) {
        temp_v0 = 0;
    } else if (temp_v0 >= 0x14) {
        temp_v0 = 0;
    }
    D_8008A340[temp_v0]();
}
void *memcpy(void *, const void *, u32);
void bzero(void *, s32);
void *light_alloc_array(s32);

typedef struct Game174BF0Packet {
    u32 words[9];
} Game174BF0Packet;

typedef struct Game174BF0Allocation {
    u8 pad0[0x10];
    u8 header[0x1C];
    u8 state2C;
    u8 state2D;
    u8 state2E;
    u8 selector2F;
    u8 selector30;
    u8 selector31;
    u8 pad32[2];
    s32 parameter34;
    u8 state38;
    u8 pad39[3];
    void *slots[4];
    void *list;
    s32 parameter50;
    f32 position[3];
    Game174BF0Packet packet;
    u8 storage[0x10];
    void *end;
    void *start;
    u8 pad9C[4];
} Game174BF0Allocation;

void *trail_effect_create(TrailEffectParams *arg0, s32 arg1, s32 arg2, s32 arg3,
                   s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   Game174BF0Packet *arg8, u8 arg9, s32 group) {
    Game174BF0Allocation *allocation;
    s32 i;
    s32 size;
    u8 type;

    size = arg0->capacity * arg2;
    type = (arg0->flags & 0x40) ? 0x4D : 0x22;
    allocation = effect_create(type, group, arg1 + size + 0xA0, 1, arg9, 1);
    if (allocation == NULL) {
        return NULL;
    }
    allocation->start = (TrailEffect *)allocation + 1;
    allocation->end = (u8 *)allocation->start + arg1;
    memcpy(allocation->header, arg0, 0x1C);
    allocation->state2C = 0;
    allocation->state2D = 0;
    allocation->state2E = 0;
    allocation->selector2F = arg3;
    allocation->selector30 = arg4;
    allocation->selector31 = arg5;
    if (arg8 != NULL) {
        allocation->packet = *arg8;
    } else {
        ((Game71820Hit *)&allocation->packet)->flags = 0;
    }
    allocation->parameter34 = arg6;
    allocation->parameter50 = arg7;
    allocation->state38 = 0;
    for (i = 0; i < 4; i++) {
        allocation->slots[i] = NULL;
    }
    allocation->list = NULL;
    if (arg6 != 0) {
        for (i = 0; i <= gViewLastIndex; i++) {
            allocation->slots[i] = light_alloc_array(arg6);
        }
        allocation->list = light_alloc_ambient();
    }
    allocation->position[0] = 0.0f;
    allocation->position[1] = 0.0f;
    allocation->position[2] = 0.0f;
    bzero(allocation->storage, 0x10);
    return allocation;
}
s32 func_151462C8(s32, void *, u8, s32, u8, s16, void *, u8, s32);

s32 func_15147C4C(s32 gdl, TrailEffect *arg1, s16 viewport) {
    u8 index;

    gdl = func_151462C8(gdl, &arg1->lights.maxLights, 0, 0, 0, viewport, &arg1->unk_54, 2, (arg1->flags & 0x20) ? arg1->unk_28 : 0);
    index = arg1->drawCallback;
    if (index >= 0x13) {
        effect_destroy(arg1);
        return gdl;
    }
    if (index != 0) {
        return D_8008A2A4[index](arg1, gdl, viewport);
    }
    return gdl;
}

void func_15147D1C(TrailEffect *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(TrailEffect *, s32, u8);

    temp_v0 = D_8008A390[arg0->callbackSet];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}
void effect_send_event(void *, s32, s32, u8);

void func_15147D64(s32 arg0, u8 arg1) {
    effect_send_event(&D_800A5760, 2, arg0, arg1);
}

typedef s32 (*Game174BF0Update)(TrailEffect *, s32);
typedef s32 (*Game174BF0Spawn)(TrailEffect *, s32, s16);
typedef void (*Game174BF0Hook)(void);
typedef void (*Game174BF0Event)(TrailEffect *, s32, u8);

s8 func_15147EB8(TrailEffect *);
s32 func_15196748(void *);
s32 func_1519D240(void *);
s32 func_1519F4F0(TrailEffect *);
s32 func_151A361C(void *);
s32 func_150B40E8(void *);
s32 func_1515C388(TrailEffect *);
s32 func_151CD674(TrailEffect *);
s32 func_151BC64C(u8 *);
s32 func_151B6420(TrailEffect *);
s32 func_15199A10(void *);
s32 func_151D792C(TrailEffect *);
s32 func_150D8E4C(void *);
s32 func_150D8FAC(void *);
s32 func_15196B4C(void *, s32);
s32 func_1519D454(void *);
s32 func_150DCEA0(void *);
s32 func_1519F7F0(void *);
s32 func_151A37C0(void *);
s32 func_150B4294(void *);
s32 func_1515C534(TrailEffect *);
s32 func_151CD7BC(void *);
s32 func_151BC794(void *);
s32 func_151B65D4(TrailEffect *);
s32 func_15199C34(void *);
s32 func_150D3A68(void *);
s32 func_151B77F4(TrailEffect *);
s32 func_151CEC54(void *);
s32 func_151D7A38(void *);
s32 func_151D15D0(u8 *);
s32 func_1519A9A4(void *);
s32 func_150D3FD4(void *);
s32 func_151B7998(TrailEffect *);
s32 func_151CF120(void *);
s32 func_151D7CD0(void *);
s32 func_150D942C(void *);
s32 func_151D197C(void *);
s32 func_151CDB94(TrailEffect *);
Gfx * func_1514803C(TrailEffect *, Gfx *, s16);
Gfx * func_15197148(u8 *, Gfx *, s16);
Gfx * func_1519D9F4(void *, Gfx *, s16);
Gfx * func_150DD640(void *, Gfx *, s16);
Gfx * func_151A3BE4(TrailEffect *, Gfx *, s16);
Gfx * func_150B4710(void *, Gfx *, s16);
Gfx * func_1515C6F4(TrailEffect *, Gfx *, s16);
Gfx * func_151BCA90(u8 *, Gfx *, s16);
Gfx *func_151B6928(TrailEffect *, Gfx *, s16);
Gfx * func_1519B4B8(void *, Gfx *, s16);
Gfx * func_150D4300(void *, Gfx *, s16);
Gfx *func_151B7C38(TrailEffect *, Gfx *, s16);
Gfx * func_151CF380(void *, Gfx *, s16);
Gfx * func_151D80C4(void *, Gfx *, s16);
Gfx * func_150D9C7C(u8 *, Gfx *, s16);
Gfx * func_151D1C98(u8 *, Gfx *, s16);
void func_15149104(void *);
void func_150DA4B4(void *);
void func_15196330(void *);
void func_1519CFD0(void *);
void func_1519F108(void *);
void func_150B3E74(void *);
void func_151CE49C(void *);
void func_15199928(void *);
void func_150D4BD4(void *);
void func_151B83A0(void *);
void func_151D8780(void *);
void func_151D2258(void *);
void func_150DA4E0(void *);
void func_151963B4(void *);
void func_1519D000(void *);
void func_1519F168(void *);
void func_150B3EE8(void *);
void func_151CE4DC(void *);
void func_15199954(void *);
void func_150D4C00(void *);
void func_151B83CC(void *);
void func_151D87AC(void *);
void func_151D2284(void *);
void func_150DA50C(TrailEffect *, EffectEvent *, u8);
void func_15198054(void *, void *, u8);
void func_1519E1F4(void *, void *, u8);
void func_151A0950(void *, void *, u8);
void func_151A4CE0(TrailEffect *, EffectEvent *, u8);
void func_150B538C(TrailEffect *, s32, u8);
void func_151BD21C(void *, void *, u8);
void func_151B70B4(TrailEffect *, EffectEvent *, u8);
void func_1519986C(void *, void *, u8);
void func_150D49C0(TrailEffect *, EffectEvent *, u8);
void func_151B82CC(TrailEffect *, s32, u8);
void func_151CF844(TrailEffect *, s32, u8);
s32 func_150DC558(u8 *, s32);
s32 func_1519FE6C(u8 *, s32, s16);
s32 func_151CDE20(u8 *, s32, s16);

/*
 * This unit's complete .data section, 0x8008A1D0-0x8008A3D8 plus end-of-object
 * padding to 0x8008A3E0: two display lists that native code does not reference
 * (the records at 0x8008BB8C and 0x8008C448, which carry this unit's callbacks,
 * point at them) and the effect callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008A1D0[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_8008A1F0[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*D_8008A200[])(TrailEffect *, s32) = {
    NULL,
    (Game174BF0Update)func_15147EB8,
    (Game174BF0Update)func_15196748,
    (Game174BF0Update)func_1519D240,
    (Game174BF0Update)func_150DC558,
    (Game174BF0Update)func_1519F4F0,
    (Game174BF0Update)func_151A361C,
    (Game174BF0Update)func_150B40E8,
    (Game174BF0Update)func_1515C388,
    (Game174BF0Update)func_151CD674,
    (Game174BF0Update)func_151BC64C,
    (Game174BF0Update)func_151B6420,
    (Game174BF0Update)func_15199A10,
    (Game174BF0Update)func_151D792C,
    (Game174BF0Update)func_150D8E4C,
};
s32 (*D_8008A23C[])(TrailEffect *, s32) = {
    NULL,
    (Game174BF0Update)func_150D8FAC,
    (Game174BF0Update)func_15196B4C,
    (Game174BF0Update)func_1519D454,
    (Game174BF0Update)func_150DCEA0,
    (Game174BF0Update)func_1519F7F0,
    (Game174BF0Update)func_151A37C0,
    (Game174BF0Update)func_150B4294,
    (Game174BF0Update)func_1515C534,
    (Game174BF0Update)func_151CD7BC,
    (Game174BF0Update)func_151BC794,
    (Game174BF0Update)func_151B65D4,
    (Game174BF0Update)func_15199C34,
    (Game174BF0Update)func_150D3A68,
    (Game174BF0Update)func_151B77F4,
    (Game174BF0Update)func_151CEC54,
    (Game174BF0Update)func_151D7A38,
    (Game174BF0Update)func_151D15D0,
};
s32 (*D_8008A284[])(TrailEffect *, s32) = {
    (Game174BF0Update)func_1519A9A4,
    (Game174BF0Update)func_150D3FD4,
    (Game174BF0Update)func_151B7998,
    (Game174BF0Update)func_151CF120,
    (Game174BF0Update)func_151D7CD0,
    (Game174BF0Update)func_150D942C,
    (Game174BF0Update)func_151D197C,
    (Game174BF0Update)func_151CDB94,
};
s32 (*D_8008A2A4[])(TrailEffect *, s32, s16) = {
    NULL,
    (Game174BF0Spawn)func_1514803C,
    (Game174BF0Spawn)func_15197148,
    (Game174BF0Spawn)func_1519D9F4,
    (Game174BF0Spawn)func_150DD640,
    (Game174BF0Spawn)func_1519FE6C,
    (Game174BF0Spawn)func_151A3BE4,
    (Game174BF0Spawn)func_150B4710,
    (Game174BF0Spawn)func_1515C6F4,
    (Game174BF0Spawn)func_151CDE20,
    (Game174BF0Spawn)func_151BCA90,
    (Game174BF0Spawn)func_151B6928,
    (Game174BF0Spawn)func_1519B4B8,
    (Game174BF0Spawn)func_150D4300,
    (Game174BF0Spawn)func_151B7C38,
    (Game174BF0Spawn)func_151CF380,
    (Game174BF0Spawn)func_151D80C4,
    (Game174BF0Spawn)func_150D9C7C,
    (Game174BF0Spawn)func_151D1C98,
};
void (*D_8008A2F0[])(void) = {
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)func_15149104,
    (Game174BF0Hook)func_150DA4B4,
    (Game174BF0Hook)func_15196330,
    (Game174BF0Hook)func_1519CFD0,
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)func_1519F108,
    (Game174BF0Hook)func_1519F108,
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)func_150B3E74,
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)func_151CE49C,
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)func_15199928,
    (Game174BF0Hook)func_150D4BD4,
    (Game174BF0Hook)func_151B83A0,
    (Game174BF0Hook)trail_effect_free_later,
    (Game174BF0Hook)func_151D8780,
    (Game174BF0Hook)func_151D2258,
};
void (*D_8008A340[])(void) = {
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)func_15149104,
    (Game174BF0Hook)func_150DA4E0,
    (Game174BF0Hook)func_151963B4,
    (Game174BF0Hook)func_1519D000,
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)func_1519F168,
    (Game174BF0Hook)func_1519F168,
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)func_150B3EE8,
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)func_151CE4DC,
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)func_15199954,
    (Game174BF0Hook)func_150D4C00,
    (Game174BF0Hook)func_151B83CC,
    (Game174BF0Hook)trail_effect_free,
    (Game174BF0Hook)func_151D87AC,
    (Game174BF0Hook)func_151D2284,
};
void (*D_8008A390[])(TrailEffect *, s32, u8) = {
    NULL,
    NULL,
    (Game174BF0Event)func_150DA50C,
    (Game174BF0Event)func_15198054,
    (Game174BF0Event)func_1519E1F4,
    NULL,
    (Game174BF0Event)func_151A0950,
    (Game174BF0Event)func_151A0950,
    (Game174BF0Event)func_151A4CE0,
    func_150B538C,
    NULL,
    NULL,
    (Game174BF0Event)func_151BD21C,
    (Game174BF0Event)func_151B70B4,
    (Game174BF0Event)func_1519986C,
    (Game174BF0Event)func_150D49C0,
    (Game174BF0Event)func_151B82CC,
    func_151CF844,
};

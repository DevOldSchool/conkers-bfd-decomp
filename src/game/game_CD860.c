#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_CD860.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

void func_150A3444(s32, s16, s16, s16);
void tripwire_beam_send_command(s32, void *);
void func_150A2864(u32, s32);
void func_150A2940(s32, s32, s32);
void func_150A3398(s32, u16, s32, s32, s32, s32);

typedef struct GameCD860Query {
    u8 pad0[8];
    s32 value;
    s32 flag;
} GameCD860Query;

Actor *actor_find_by_spawn_index(s32);
s32 zone_test_actor_by_index(u32, u32);
s32 func_150A2D84(s32, s32);
s32 func_150A2EE4(s32, s32);
s32 func_150A2FA4(s32, s32);
s32 func_150A2CA4(s32);
void func_150A3330(s32, s32 *, s32 *, s32 *, s32 *);

s32 func_150A03B0(s32 arg0, s32 arg1, s32 *arg2) {
    s32 temp_v0;
    s32 var_a0;
    s32 var_v0;

    switch (arg1) {
    case 0:
        func_150A2864(arg0, 0);
        return 1;
    case 1:
        func_150A2864(arg0, 1);
        return 1;
    case 2:
        func_150A2940(arg0, arg2[2], arg2[3]);
        return 1;
    case 3:
        func_150A3444(arg0, arg2[2], arg2[3], arg2[4]);
        break;
    case 4:
        func_150A3398(arg0, arg2[2], arg2[3], arg2[4], arg2[5], arg2[6]);
        break;
    case 5:
        temp_v0 = arg2[2];
        if (temp_v0 == 0x3E7) {
            var_a0 = 2;
        } else {
            if (temp_v0 != 0) {
                var_v0 = 0;
            } else {
                var_v0 = 1;
            }
            var_a0 = var_v0;
        }
        tripwire_beam_send_command(var_a0, &gZones[arg0]);
        break;
    }
    return 0;
}
s32 func_150A04D8(s32 arg0, u32 arg1, GameCD860Query *arg2) {
    switch (arg1) {
    case 6: {
        s32 ret;
        s32 id;
        s32 result;
        s32 type;

        id = arg2->value & 0xFFFF0FFF;
        type = arg2->value & 0xF000;
        switch (type) {
        case 0x2000: {
            Actor *actor;

            actor = actor_find_by_spawn_index(id);
            if (actor == 0) {
                return 0;
            }
            result = zone_test_actor_by_index(actor - gActors, arg0);
        }
            break;
        case 0x9000:
            result = func_150A2D84(id, arg0);
            break;
        }
        if (result == 0) {
            ret = 1;
        } else {
            ret = 0;
        }
        return ret;
    }
    case 8: {
        s32 a, b, c, d;

        func_150A3330(arg0, &a, &b, &c, &d);
        if (c != 0 && gCutsceneState[0] == 0) {
            return 1;
        }
        break;
    }
    case 9: {
        s32 a, b, c, d;

        func_150A3330(arg0, &a, &b, &c, &d);
        if (c != 0 && gCutsceneState[0] == 1) {
            return 1;
        }
        break;
    }
    case 10: {
        s32 x;
        s32 z;

        x = gZones[arg0].x;
        z = gZones[arg0].z;
        return (x << 16) | (z & 0xFFFF);
    }
    case 11:
    case 12: {
        Actor *actor;
        s32 index;

        actor = gActors;
        for (index = 0; index < 25; index++, actor++) {
            if (arg2->value == actor->interaction_state && zone_test_actor_by_index(index, arg0) == 0) {
                if (arg1 == 11) {
                    return actor->spawnIndex | 0x2000;
                }
                return actor->unique_id;
            }
        }
        return 0;
    }
    case 7:
        return gZones[arg0].disabled;
    case 13: {
        s32 value;
        s32 id;
        s32 result;
        s32 type;
        Actor *actor;

        id = arg2->value & 0xFFFF0FFF;
        type = arg2->value & 0xF000;
        switch (type) {
        case 0x2000:
            actor = actor_find_by_spawn_index(id);
            result = func_150A2EE4(actor - gActors, arg0);
            break;
        case 0x9000:
            result = func_150A2FA4(id, arg0);
            break;
        }
        return result;
    }
    case 14:
        return gZones[arg0].y;
    case 15:
        if (func_150A2CA4(arg0) == -1) {
            return 0;
        }
        return 1;
    case 16:
        if (func_150A2CA4(arg0) == -1) {
            s32 index;

            for (index = 0; index < gPlayerCount; index++) {
                if (func_150A2D84(index, arg0) == 0) {
                    if (gEventArgumentCount == 2) {
                        return 1;
                    }
                    if (arg2->flag != 0) {
                        if (gActors[index].extension->currentAction != 3 &&
                            func_150A2D84(index, arg2->value & 0xFFFF0FFF) == 0) {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            }
            return 0;
        }
        return 1;
    case 17:
        if (arg2->value == 0) {
            return gZones[arg0].subType;
        }
        if (arg2->value == 1) {
            return gZones[arg0].unk_18.w;
        }
        if (arg2->value == 2) {
            return gZones[arg0].unk_1C.w;
        }
        if (arg2->value == 3) {
            return gZones[arg0].unk_20;
        }
        break;
    case 18:
        return gZones[arg0].yaw;
    }
    return 0;
}

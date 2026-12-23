#include "types.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1AB530.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_indexed_controller_view_worklist.md
 */

/* Sprite sizes of the two lens flare kinds, one row each. func_1517E4A8 reads the first arg3 of a row: 7 for
 * row 0, 3 for row 1 (D_8008D008), so the last four of row 1 are not read.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800A7250[2][7] = { { 128, 64, 128, 255, 128, 64, 128 }, { 32, 64, 32, 32, 32, 32, 32 } };

void *func_10003C40(s32, s32, s32, s32);

FlareNode *func_1517E080(s32 arg0, s32 arg1) {
    FlareNode *node;
    FlareNode **link;
    FlareNode *result;

    node = D_800DDD64;
    if (node != 0) {
        while (node->next != 0) {
            node = node->next;
        }
        link = &node->next;
    } else {
        link = &D_800DDD64;
    }
    result = func_10003C40(sizeof(FlareNode), 1, 0, 1);
    if (result == 0) {
        return 0;
    }
    *link = result;
    result->next = 0;
    result->level = 0;
    result->flags = 0;
    result->screenY = 0.0f;
    result->screenX = 0.0f;
    result->kind = arg0;
    result->intensity = arg1;
    return result;
}
/* Call context: func_10004074: unique active project prototype */
void func_10004074(s32);

void func_1517E134(FlareNode *arg0) {
    FlareNode *prev;

    if (arg0 == D_800DDD64) {
        D_800DDD64 = arg0->next;
    } else {
        prev = D_800DDD64;
        while (prev != 0 && prev->next != arg0) {
            prev = prev->next;
        }
        if (prev == 0) {
            return;
        }
        prev->next = arg0->next;
    }
    func_10004074((s32)arg0);
}

void func_1517E1AC(void) {
    f32 temp_fv0;
    f32 temp_fv1;
    FlareNode *var_v0;

    var_v0 = D_800DDD64;
    if (var_v0 != 0) {
        do {
            temp_fv0 = var_v0->screenX;
            if ((temp_fv0 >= 0.0f) && (temp_fv0 < (f32)D_800BE620)) {
                temp_fv1 = var_v0->screenY;
                if ((temp_fv1 >= 0.0f) && (temp_fv1 < (f32)D_800BE624)) {
                    var_v0->encodedDepth = D_800BE9C4[
                        (s32)temp_fv0 + ((s32)temp_fv1 * D_800BE620)];
                }
            }
            var_v0 = var_v0->next;
        } while (var_v0 != 0);
    }
}
typedef union Game1AB530BytePair {
    u16 word;
    u8 bytes[2];
} Game1AB530BytePair;

s32 func_1517E4A8(s32, FlareNode *, s32, s32, s32, s32, u8 *);
s32 func_1517EAAC(f32, f32, f32, f32 *, f32 *);
s32 func_1517EC1C(FlareNode *, s32 *);
extern Game1AB530BytePair D_8008D004, D_8008D008, D_8008D00C;

s32 func_1517E28C(s32 arg0, s32 arg1) {
    s32 depth;
    s32 skip;
    s32 distance;
    u8 *flag;
    f32 *position;
    Game1AB530BytePair first;
    Game1AB530BytePair second;
    Game1AB530BytePair third;
    FlareNode *node;

    first = D_8008D004;
    second = D_8008D008;
    third = D_8008D00C;
    D_800DDD60 = 0;
    for (node = D_800DDD64; node != 0; node = node->next) {
        if (node->intensity != 0) {
            skip = 0;
            if (node->flags & 1) {
                if (D_800DCDD0 == 0) {
                    skip = 1;
                } else {
                    position = D_8008CFFC[D_800B0DF0->flarePosition];
                    if (func_1517EAAC(position[0], position[1], position[2], &node->screenX, &node->screenY) != 1) {
                        skip = 1;
                    }
                    if (node->encodedDepth != 0xFFFC) {
                        depth = -1;
                    } else {
                        depth = 0xFF;
                    }
                }
            } else {
                if (func_1517EC1C(node, &distance) != 1) {
                    skip = 1;
                }
                if ((node->depth - distance) < 0x1E) {
                    depth = 0x100;
                } else {
                    depth = -1;
                }
            }
            if (node->flags & 2) {
                flag = &D_800DD2D0;
            } else {
                flag = 0;
            }
            if (skip == 0) {
                arg0 = func_1517E4A8(arg0, node, first.bytes[node->kind], second.bytes[node->kind],
                                     third.bytes[node->kind], depth, flag);
            } else if (flag != 0) {
                *flag = 0;
            }
        }
    }
    return arg0;
}

typedef struct Game1AB530Sprite {
    u8 pad0[6];
    s16 width;
    s16 height;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 padE[2];
    void *texture;
} Game1AB530Sprite;

union Game1AB530DisplayCommand *func_1517EA4C(union Game1AB530DisplayCommand *);
s32 func_150950D4(s32, void *, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_15095A48(s32, void *, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_1517E4A8(s32 arg0, FlareNode *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 *arg6) {
    // RULE-EXCEPTION: once-used copy, the reference has sprite at 0x7C($sp) (0x1517E96C); without the copy it moves to 0x80($sp)
    FlareNode *glow = arg1;
    s32 i;
    f32 dx;
    f32 dy;
    s32 dist;
    s32 target;
    s32 step;
    s32 val;
    f32 fx;
    f32 fy;
    Game1AB530Sprite sprite;
    dx = glow->screenX - (f32)D_800BE620 * 0.5f;
    dy = glow->screenY - (f32)D_800BE624 * 0.5f;
    if (arg6 != NULL) {
        if (arg5 == -1) {
            target = 0;
        } else {
            dist = (((s32)dx * (s32)dx) + ((s32)dy * (s32)dy)) * arg4 / 10;
            if (dist < 120) {
                target = (120 - dist) * 176 / 120;
            } else {
                target = 0;
            }
        }
        val = (u8)*arg6;
        step = D_800BE9E4 * 5;
        if (((target - val) < 0 ? -(target - val) : (target - val)) < step) {
            val = target;
        } else if (val < target) {
            val += step;
        } else {
            val -= step;
        }
        *arg6 = val;
    }
    dist = (((s32)dx * (s32)dx) + ((s32)dy * (s32)dy)) * arg4 / 10;
    if (glow->screenX < 2.0f || (f32)(D_800BE620 - 2) <= glow->screenX || glow->screenY < 0.0f || (f32)D_800BE624 <= glow->screenY) {
        val = 0;
    } else if (arg5 == -1) {
        val = 0;
    } else {
        val = (0x1ADB00 / (dist + 10000)) * arg5 / 256;
    }
    step = D_800BE9E4 * 10;
    if (((val - glow->level) < 0 ? -(val - glow->level) : (val - glow->level)) < step) {
        glow->level = val;
    } else if (val < glow->level) {
        glow->level = glow->level - step;
    } else {
        glow->level = glow->level + step;
    }
    if (dist < 200000 && glow->level > 0 && fabsf(glow->screenX) < 2000.0f && fabsf(glow->screenY) < 2000.0f) {
        D_800D2DA8 = 0xFF;
        D_800D2DA9 = 0xFF;
        D_800D2DAA = 0xFF;
        sprite.texture = &D_800903AC;
        sprite.red = 0;
        sprite.green = 0;
        sprite.blue = 0;
        if (D_800DDD60 == 0) {
            arg0 = func_150950D4((s32)func_1517EA4C((union Game1AB530DisplayCommand *)arg0), &D_800903AC, 0, 0, 0, 0, 2, 0x100, 0x100, 3);
            D_800DDD60 = 1;
        }
        val = glow->intensity;
        val = (glow->level * val) >> 8;
        for (i = 0; i < arg3; i++) {
            fx = glow->screenX - (dx * (i * 2 + 2)) / 5.0f;
            target = D_800A7250[arg2][i];
            fy = glow->screenY - (dy * (i * 2 + 2)) / 5.0f;
            fy += (f32)target * 0.015625f;
            sprite.alpha = val;
            sprite.width = ((f32)(target << 12) * D_800380A0) / 255.0f;
            sprite.height = ((f32)(target << 12) * D_800380A4) / 255.0f;
            D_800D2DAB = 0;
            arg0 = func_15095A48(arg0, &sprite, fx, fy);
            {
                u32 *cmd = (u32 *)arg0;
                cmd[0] = 0xE7000000;
                arg0 += 8;
                cmd[1] = 0;
            }
        }
    }
    return arg0;
}
typedef union Game1AB530DisplayCommand {
    struct {
        u32 word0;
        u32 word1;
    } words;
    u64 alignment;
} Game1AB530DisplayCommand;

#define GAME1AB530_COMMAND(pkt, first, second)                  \
{                                                              \
    Game1AB530DisplayCommand *command = (pkt);                  \
    command->words.word0 = (u32)(first);                        \
    command->words.word1 = (u32)(second);                       \
}

Game1AB530DisplayCommand *func_1517EA4C(Game1AB530DisplayCommand *arg0) {
    GAME1AB530_COMMAND(arg0++, 0xE7000000, 0);
    GAME1AB530_COMMAND(arg0++, 0xFCFFB3FF, 0xFF65FEFF);
    GAME1AB530_COMMAND(arg0++, 0xEF002C0F, 0x00504344);
    return arg0;
}

#undef GAME1AB530_COMMAND

void func_15110360(s32, void *, f32, f32, f32);
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

s32 func_1517EAAC(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4) {
    f32 scale;
    f32 pitch;
    f32 yaw;
    f32 roll;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    u8 transform[0x40];
    f32 cameraX;
    f32 cameraY;

    pitch = -D_800DBFF0[D_80082FA4].pitch;
    yaw = -D_800DBFF0[D_80082FA4].viewYaw;
    roll = D_800DBFF0[D_80082FA4].roll;
    func_15110360(D_80082FA4, transform, pitch, yaw, roll);
    cameraX = D_800BE628[D_80082FA4].field0C;
    cameraY = D_800BE628[D_80082FA4].field10;
    func_150A7A00(transform, arg0, arg1, arg2, &x, &y, &z, &w);
    if (w > 10.0f) {
        scale = 1.0f / w;
        x = x * cameraX * scale;
        y = y * cameraY * scale;
        *arg3 = cameraX + x;
        *arg4 = cameraY - y;
        return 1;
    }
    *arg3 = 0.0f;
    *arg4 = 0.0f;
    return 0;
}
s32 func_1509563C(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

s32 func_1517EC1C(FlareNode *arg0, s32 *arg1) {
    f32 dx;
    f32 dy;
    f32 dz;
    u16 encoded;
    DepthEncoding *encoding;
    f32 ratio;
    f32 projected;
    f32 distance;
    if (func_1509563C(arg0->position[0], arg0->position[1], arg0->position[2],
                      &arg0->screenX, &arg0->screenY, &projected, &distance, 4000.0f) == 1) {
        if (arg0->flags & 4) {
            dx = arg0->position[0] - D_800DBFF0->position.x;
            dy = arg0->position[1] - D_800DBFF0->position.y;
            dz = arg0->position[2] - D_800DBFF0->position.z;
            dx = ((dx * arg0->direction[0] + dy * arg0->direction[1] + dz * arg0->direction[2]) /
                 sqrtf(dx * dx + dy * dy + dz * dz));
            if (dx < arg0->threshold) {
                return 1;
            }
        }
        encoded = arg0->encodedDepth;
        encoding = &D_80089630[(s32)encoded >> 13];
        *arg1 = (u32)(encoding->base + ((((s32)encoded >> 2) & 0x7FF) << encoding->shift)) >> 3;
        ratio = projected / distance;
        arg0->depth = (u32)((ratio * D_800BE628->viewports[D_800BE9C0].vp.vscale[2] + D_800BE628->viewports[D_800BE9C0].vp.vtrans[2]) * 32.0f);
        return 1;
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x8008CFF0-0x8008D00E plus end-of-object padding to 0x8008D010.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * game_36600 reads D_8008CFFC and keeps its extern.
 */
f32 D_8008CFF0[] = { -73.0f, 80.0f, -95.0f };
f32 *D_8008CFFC[] = { NULL, D_8008CFF0 };
Game1AB530BytePair D_8008D004 = { 0x0001 };
Game1AB530BytePair D_8008D008 = { 0x0703 };
Game1AB530BytePair D_8008D00C = { 0x011E };

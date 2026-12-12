#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1483E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern f32 D_800A3188;
extern f32 D_800A318C;
extern f32 D_800A3190;
extern f32 D_800A3194;

void func_1511AF30(void *arg0) {
    f32 scale = (f32) *(s32 *)((u8 *)arg0 + 0x3C);
    u32 roll;
    f32 diff;

    if (75.0f * scale * D_800A3188 != *(f32 *)((u8 *)arg0 + 0x7C)) {
        diff = 75.0f * scale * D_800A3188 - *(f32 *)((u8 *)arg0 + 0x7C);
        if (fabsf(diff) < 1.0f) {
            *(f32 *)((u8 *)arg0 + 0x7C) = 75.0f * scale * D_800A3188;
        } else {
            *(f32 *)((u8 *)arg0 + 0x7C) += (diff < 0.0f) ? -1 : 1;
        }
        *(f32 *)((u8 *)arg0 + 0x80) = 0.0f;
    } else {
        roll = func_150ADA20() % 1000U;
        if ((s32)roll < 0x1F4) {
            *(f32 *)((u8 *)arg0 + 0x84) = (s32)roll * 5.0f * scale * D_800A318C * D_800A3190;
        }
        diff = *(f32 *)((u8 *)arg0 + 0x84) - *(f32 *)((u8 *)arg0 + 0x80);
        *(f32 *)((u8 *)arg0 + 0x80) += diff * D_800A3194;
    }
    *(f32 *)((u8 *)arg0 + 0) = *(f32 *)((u8 *)arg0 + 0x80) + *(f32 *)((u8 *)arg0 + 0x7C);
}

typedef struct Game1483E0Hatch {
    u8 unk_00[0x10];
    s16 x;
    u8 unk_12[2];
    s16 y;
    u8 unk_16[0x26];
    s32 mode;
    u8 unk_40[0x33];
    u8 state;
    u16 sound;
    u8 unk_76[6];
    s32 targetX;
    s32 targetY;
    f32 speed;
} Game1483E0Hatch;

extern u8 D_800C35EA;
extern s32 D_800DBEF4;
s32 func_15022B08(s32, s32);
void func_1511F990(void *, s32);
void func_15114D24(void *, s32, s32, s16, s32, s32);
void func_100111C8(u16);

void func_1511B07C(Game1483E0Hatch *arg0) {
    f32 speed;
    f32 limit;
    s32 state;
    s32 mode;
    s32 targetX;
    s32 targetY;
    s32 delta;
    s32 moveX;
    s32 strict;
    s32 sound;

    limit = 7.0f;
    moveX = 0;
    strict = 0;
    sound = 0;
    if (D_800C35EA == 1) {
        if (func_15022B08(((s32)arg0 - D_800DBEF4) / 160, 0) != 0) {
            return;
        }
    }
    if (arg0->targetX == 0) {
        arg0->targetX = arg0->x | 0x80000000;
        arg0->targetY = arg0->y;
    }
    targetX = (s16)arg0->targetX;
    targetY = arg0->targetY;
    mode = arg0->mode & 0x3FF;
    if (mode >= 4 && mode < 7) {
        func_1511F990(arg0, 1);
    }
    state = arg0->state & 3;
    if (state == 3 || state == 2) {
        switch (mode) {
        case 0:
            targetX = -0x45;
            targetY = -0x78;
            if (state == 2) {
                sound = 0x4E;
            }
            moveX = 1;
            break;
        case 1:
            targetX = -0x45;
            targetY = 0x78;
            moveX = 1;
            break;
        case 2:
            targetX = 0x64;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        case 3:
            targetX = 0;
            break;
        case 4:
            limit = 15.0f;
            targetX = 0x10E;
            targetY = -0x756;
            strict = 1;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        case 5:
            targetY = 0x8C;
            if (state == 2) {
                sound = 0x4C1;
            }
            break;
        case 6:
            targetY = -0x8C;
            break;
        case 7:
            limit = 15.0f;
            targetX = -0x1004;
            targetY = 0x1A6;
            moveX = 1;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        }
    } else {
        switch (mode) {
        case 4:
            limit = 15.0f;
            moveX = 1;
            if (state == 1) {
                sound = 0x4E;
            }
            break;
        case 7:
            limit = 15.0f;
            strict = 1;
            if (state == 1) {
                sound = 0x4E;
            }
            break;
        }
    }
    if (sound != 0) {
        func_15114D24(arg0, sound, 0x7D00, 100, 0x9C4, 1);
    }
    speed = arg0->speed;
    if (state == 0 || state == 3) {
        speed = 0.0f;
        arg0->x = targetX;
        arg0->y = targetY;
    }
    if (speed < limit) {
        speed += (limit - speed) * 0.03f;
    }
    if ((moveX != 0 || targetY == arg0->y) && targetX != arg0->x &&
        (strict == 0 || targetY == arg0->y)) {
        delta = targetX - arg0->x;
        if (delta < -speed) {
            delta = -speed;
        } else if (speed < delta) {
            delta = speed;
        }
        arg0->x += delta;
        if (targetX == arg0->x) {
            speed = 0.0f;
            if (mode == 0) {
                func_15114D24(arg0, 0x4E, 0x7D00, 100, 0x9C4, 1);
            }
        }
    } else if (targetY != arg0->y) {
        delta = targetY - arg0->y;
        if (delta < -speed) {
            delta = -speed;
        } else if (speed < delta) {
            delta = speed;
        }
        arg0->y += delta;
    } else if (state == 2 || state == 1) {
        s32 next = (state == 2) ? 3 : 0;

        arg0->state &= ~3;
        arg0->state |= next;
        if (arg0->sound != 0) {
            func_100111C8(arg0->sound);
            arg0->sound = 0;
            func_15114D24(arg0, 0x4C8, 0x7D00, 100, 0x9C4, 1);
        }
    }
    arg0->speed = speed;
}

typedef struct Game1483E0Rotation {
    u8 pad0[8];
    f32 angle;
    u8 padC[0x30];
    s32 flags;
    u8 pad40[0x33];
    u8 mode;
    u8 pad74[8];
    f32 restitution, acceleration, velocity;
} Game1483E0Rotation;

f32 func_15048A70(f32, f32);
void func_15173C60(s32, s32);
void func_1518804C(s32, f32);
extern f32 D_800A31BC, D_800A31C0, D_800A31C4, D_800A31C8;
extern u8 D_800BE9B4;

void func_1511B51C(Game1483E0Rotation *arg0) {
    f32 velocity;
    f32 desired;
    f32 angle;
    f32 difference;
    f32 restitution;
    f32 acceleration;
    s32 mode;
    s32 sound;
    s32 target;
    f32 fraction;

    target = ((s16 *)&arg0->flags)[1];
    mode = arg0->mode & 3;
    desired = target;
    angle = arg0->angle;
    velocity = arg0->velocity;
    if (mode == 0 || mode == 1) {
        desired = 0.0f;
    }
    if (mode == 0 || mode == 3) {
        angle = desired;
        velocity = 0.0f;
    }
    if (angle != desired || velocity != 0.0f) {
        restitution = arg0->restitution;
        if (restitution == 0.0f) {
            restitution = D_800A31BC;
        }
        acceleration = arg0->acceleration;
        if (acceleration == 0.0f) {
            acceleration = 0.5f;
        }
        // RULE-EXCEPTION: compiler-deleted test, emits no compare but keeps the add.s duplicated in the delay slot of the default-acceleration bc1fl at 0x1511B5CC and the frame at 0x50; without it $f20 is saved and the frame is 0x58 (score 1231); an empty velocity == 0.0f test also scores 0, volatile acceleration scores 3197
        if (acceleration == 0.0f) {}
        angle += velocity;
        difference = func_15048A70(angle, desired);
        if (fabsf(difference) < fabsf(velocity)) {
            velocity = -velocity * restitution;
            if (fabsf(velocity) < acceleration * D_800A31C0) {
                velocity = 0.0f;
                angle = desired;
                if (desired == 0.0f) {
                    mode = 0;
                } else {
                    mode = 3;
                }
            }
        } else if (difference > 0.0f) {
            velocity += (acceleration - velocity) * D_800A31C4;
        } else {
            velocity -= (acceleration + velocity) * D_800A31C8;
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        arg0->mode &= ~3;
        arg0->mode |= mode;
    }
    arg0->velocity = velocity;
    if (D_800BE9B4 != 0 || angle != arg0->angle) {
        arg0->angle = angle;
        sound = (arg0->flags >> 24) & 0xFF;
        if (sound != 0 && target != 0) {
            fraction = fabsf((angle - (f32)target) / (f32)target);
            func_1518804C(sound - 1, fraction);
            func_15173C60((1.0f - fraction) * 255.0f, sound - 1);
        }
    }
}

f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern u8 D_800A2F70;
extern u8 D_800A2F71[];
extern u8 D_800BE9C0;

typedef struct Game1483E0RotateVertex {
    s16 x, y, z;
    u8 pad06[0xA];
} Game1483E0RotateVertex;

typedef struct Game1483E0RotateMesh {
    u8 pad00[8];
    f32 angle;
    u8 pad0C[4];
    s16 x, y, z;
    u8 pad16[0xA];
    Game1483E0RotateVertex *buffers[2];
    Game1483E0RotateVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    s32 updates;
    f32 previous[2];
    u8 unk_88[0x18];
} Game1483E0RotateMesh;

void func_1511B7D4(Game1483E0RotateMesh *mesh) {
    u8 *pairs;
    s32 count;
    s32 dx, dy;
    f32 angle, sine, cosine;
    s32 x, y;
    s32 rotated_y;
    s32 z;
    Game1483E0RotateMesh *neighbors[2];

    count = 0;
    // RULE-EXCEPTION: uninitialised read, pairs and neighbors are set only when flags == 0 and the reference reloads their homes on both paths (0x1511B838 lw $t9,0x5C($sp); 0x1511B840 lw $s4,0x8C($sp); 0x1511B848 lw $t0,0x60($sp)); setting them unconditionally scores 1259
    if (mesh->flags == 0) {
        pairs = D_800A2F71;
        count = D_800A2F70;
        neighbors[0] = mesh - 1;
        neighbors[1] = mesh - 2;
    }
    if (mesh->previous[0] != neighbors[0]->angle ||
        mesh->previous[1] != neighbors[1]->angle) {
        mesh->previous[0] = neighbors[0]->angle;
        mesh->previous[1] = neighbors[1]->angle;
        mesh->updates = 2;
    }
    if (mesh->updates != 0) {
        mesh->updates--;
        while (count--) {
            dx = neighbors[pairs[1]]->x - mesh->x;
            angle = -neighbors[pairs[1]]->angle * 0.017453292f;
            dy = neighbors[pairs[1]]->y - mesh->y;
            sine = func_15047D60(angle);
            cosine = func_15047C00(angle);
            // RULE-EXCEPTION: reuse, x, y and z hold the vertex while it is moved to the pivot, rotated and moved back (0x1511B924 subu $v1,$v1,$s2; 0x1511B92C subu $v0,$v0,$s1; 0x1511B964 addu $a1,$a1,$t7; 0x1511B99C addu $v0,$v0,$s1 update in place); one expression per coordinate scores 845 (x), 835 (y), 1511 (z), 590 (rotated x), 695 (rotated y)
            x = mesh->source[pairs[0]].x;
            y = mesh->source[pairs[0]].y;
            z = mesh->source[pairs[0]].z;
            x -= dx;
            y -= dy;
            rotated_y = (f32)y * cosine - (f32)x * sine;
            x = (f32)y * sine + (f32)x * cosine;
            y = rotated_y;
            x += dx;
            y += dy;
            x += mesh->x;
            y += mesh->y;
            z += mesh->z;
            mesh->buffers[D_800BE9C0][pairs[0]].x = x;
            mesh->buffers[D_800BE9C0][pairs[0]].y = y;
            mesh->buffers[D_800BE9C0][pairs[0]].z = z;
            pairs += 2;
        }
    }
}

/* Call context: func_15188010: unique active project prototype */
void func_15188010(s32, f32 *);

void func_1511BA24(void *arg0) {
    f32 sp1C;

    sp1C = 0.0f;
    func_15188010(*(s32 *)((u8 *)arg0 + 0x3C), &sp1C);
    *(u8 *)((u8 *)arg0 + 0x8A) = (u32) (sp1C * 255.0f);
    if (*(u8 *)((u8 *)arg0 + 0x8A) == 0) {
        *(s8 *)((u8 *)arg0 + 0x8A) = 1;
    }
}
typedef struct Game1483E0Reference {
    u8 pad0[0x14];
    f32 x;
    u8 pad18[4];
    f32 z;
} Game1483E0Reference;

typedef struct Game1483E0UvVertex {
    s16 x, y, z;
    u8 unknown06[2];
    s16 s, t;
    u32 unknown0C;
} Game1483E0UvVertex;

typedef struct Game1483E0UvPair {
    s16 s, t;
} Game1483E0UvPair;

typedef struct Game1483E0State {
    u8 unknown00[0x10];
    s16 x, y, z;
    u16 count;
    u8 unknown18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 unknown2C[0x13];
    u8 reference_id;
    u8 unknown40[0x3C];
    Game1483E0UvPair *coords;
    Game1483E0Reference *reference;
} Game1483E0State;

void *func_10003C40(s32, s32, s32, s32);
extern u8 D_800BE9C0;
extern f32 D_800A31D0;
extern f32 D_800A31D4;
extern f32 D_800A31D8;
extern f32 D_800A31DC;

void func_1511BB04(Game1483E0State *arg0, f32 arg1, f32 arg2,
                   f32 arg3, f32 arg4) {
    Game1483E0UvPair *coords;
    s32 i;
    f32 s_offset;
    f32 t_offset;
    f32 s_scale;
    f32 t_scale;

    if (arg0->coords == 0) {
        coords = func_10003C40(arg0->count * 4, 1, 0, 0);
        arg0->coords = coords;
        for (i = 0; i < arg0->count; i++) {
            coords[i].s = arg0->source[i].s;
            coords[i].t = arg0->source[i].t;
            arg0->buffers[0][i] = arg0->source[i];
            arg0->buffers[1][i] = arg0->source[i];
            arg0->buffers[0][i].x += arg0->x;
            arg0->buffers[0][i].y += arg0->y;
            arg0->buffers[0][i].z += arg0->z;
            arg0->buffers[1][i].x += arg0->x;
            arg0->buffers[1][i].y += arg0->y;
            arg0->buffers[1][i].z += arg0->z;
        }
    }

    coords = arg0->coords;
    s_offset = arg1 - ((f32)arg0->x + D_800A31D0);
    t_offset = arg2 - ((f32)arg0->z + D_800A31D4);
    s_offset = -s_offset;
    s_offset *= D_800A31D8;
    t_offset *= D_800A31DC;
    s_offset -= 1024.0f;
    t_offset -= 1024.0f;
    s_scale = 1.0f;
    t_scale = 1.0f;
    if (arg3 != 1.0f) {
        s_scale = 1.0f / arg3;
    }
    if (arg4 != 1.0f) {
        t_scale = 1.0f / arg4;
    }
    for (i = 0; i < arg0->count; i++) {
        arg0->buffers[D_800BE9C0][i].s =
            (s16)(((f32)coords[i].s + s_offset) * s_scale + 1024.0f);
        arg0->buffers[D_800BE9C0][i].t =
            (s16)(((f32)coords[i].t + t_offset) * t_scale + 1024.0f);
    }
}


Game1483E0Reference *func_15083E90(u8);
void func_1511BB04(Game1483E0State *, f32, f32, f32, f32);

void func_1511BDF4(Game1483E0State *arg0) {
    Game1483E0Reference *reference;

    if (arg0->reference != 0) {
        reference = arg0->reference;
    } else {
        reference = func_15083E90(arg0->reference_id);
    }
    if (reference != 0) {
        func_1511BB04(arg0, reference->x, reference->z, 1.0f, 1.0f);
    }
}
f32 func_150484A0(f32, f32);                        /* extern */
extern f32 D_800A31E0;
extern void *D_800DBFF0;

void func_1511BE5C(void *arg0) {
    *(f32 *)((u8 *)arg0 + 4) = (f32) (func_150484A0((f32) *(s16 *)((u8 *)arg0 + 0x10) - *(f32 *)((u8 *)D_800DBFF0 + 0x2F8), (f32) *(s16 *)((u8 *)arg0 + 0x14) - *(f32 *)((u8 *)D_800DBFF0 + 0x300)) * D_800A31E0);
}
typedef struct Game1483E0SwayRider {
    u8 unk_000[0x6B];
    u8 unk_06B;
    s16 unk_06C;
    s16 unk_06E;
    s16 unk_070;
    u8 unk_072[0x12];
    u8 unk_084;
    u8 unk_085[0x12A];
    s8 unk_1AF;
} Game1483E0SwayRider;

typedef struct Game1483E0SwayPlayer {
    s32 unk_000;
    u8 unk_004[0x10];
    f32 unk_014;
    f32 unk_018;
    f32 unk_01C;
    u8 unk_020[0x1B];
    u8 unk_03B;
    u8 unk_03C[0xAA];
    s16 unk_0E6;
    u8 unk_0E8[0x3F];
    u8 unk_127;
    u8 unk_128;
    u8 unk_129[0x53];
    f32 unk_17C;
    u8 unk_180[0x4A];
    u8 unk_1CA;
    u8 unk_1CB[0x135];
    u8 unk_300;
    u8 unk_301[0x1B];
    Game1483E0SwayRider *unk_31C;
    u8 unk_320[0xC];
} Game1483E0SwayPlayer;

extern s8 D_8008FD8C;
extern Game1483E0SwayPlayer D_800CC2D0[];

typedef struct Game1483E0LiftPlayer {
    u8 unk_000[0x3D0];
    Game1483E0SwayPlayer *actor;
    Game1483E0SwayRider *link;
    u8 unk_3D8[0x5C8];
} Game1483E0LiftPlayer;

typedef struct Game1483E0Lift {
    u8 unk_00[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x1E];
    f32 scale;
    u8 unk_38[0x3B];
    u8 flags;
    u8 unk_74[8];
    s32 state;
    s32 count;
    f32 speed;
} Game1483E0Lift;

extern s32 D_800BE9F0;
extern s32 D_800BE9E4;
extern f32 D_800A31E4;
extern f32 D_800A31E8;
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15060A30(s32, void *);
void func_150DDED0(void *);

#define SQ(x) ((x) * (x))

void func_1511BEBC(Game1483E0Lift *arg0) {
    f32 pos[3];
    s16 target;
    s32 i;
    Game1483E0LiftPlayer *player;
    Game1483E0SwayPlayer *obj;
    Game1483E0SwayPlayer *actor;
    s32 mode;
    f32 dy;
    f32 dz;
    s32 flag8;
    f32 distSq;
    s32 timer;
    f32 radiusSq;
    s32 flag4;
    s32 count;
    f32 speed;

    func_1511BE5C(arg0);
    count = arg0->count;
    mode = arg0->flags & 3;
    flag4 = arg0->flags & 4;
    flag8 = arg0->flags & 8;
    speed = arg0->speed;
    if (D_800BE9F0 == 10) {
        radiusSq = SQ(arg0->scale * 100.0f);
        if (arg0->state == 0) {
            if (arg0->y == 0) {
                arg0->y = 1;
            }
            arg0->state = (u16)arg0->y;
            target = arg0->y;
            // RULE-EXCEPTION: same-value store, the reference writes (s16)y back under mode 3 (0x1511BF5C sh $t9,0x12($s0)); arg0->y = arg0->state scores 605, no store 2490
            if (mode == 3) {
                arg0->y = target;
            }
        }
        target = arg0->state & 0xFFFF;
        timer = arg0->state >> 16;
        actor = NULL;
        pos[0] = arg0->x;
        pos[1] = arg0->y + D_800A31E4;
        pos[2] = arg0->z;
        if (mode != 3 && mode != 1) {
            for (i = 0; i < D_8008FD8C; i++) {
                player = &((Game1483E0LiftPlayer *)D_800DBFF0)[i];
                if (player->link->unk_06B >= 4) {
                    continue;
                }
                obj = player->actor;
                if (obj->unk_018 + 40.0f < pos[1]) {
                    dy = obj->unk_018 + obj->unk_0E6 - pos[1];
                    dz = obj->unk_01C - pos[2];
                    // RULE-EXCEPTION: in-place update, the reference squares dz, then adds the x and y squares to it (0x1511C084 mul.s $ft1,$fv1,$fv1; 0x1511C08C add.s $fa1,$ft1,$ft0); one expression scores 190, the x and y squares first 545 (float registers only)
                    distSq = dz * dz;
                    distSq += SQ(obj->unk_014 - pos[0]) + dy * dy;
                    if (distSq < radiusSq) {
                        actor = obj;
                        break;
                    }
                }
            }
        }
        if (actor == NULL && (mode == 2 || mode == 1)) {
            for (i = 0; i < D_8008FD8C; i++) {
                if (D_800CC2D0[i].unk_31C->unk_06B != 0) {
                    actor = &D_800CC2D0[i];
                    break;
                }
            }
        }
        if (actor != NULL || mode == 2) {
            if (actor != NULL && count == 0) {
                func_15060A30(0x16B, actor);
            }
            if (flag4 == 0) {
                mode = 2;
                if (count == 0) {
                    timer = 50;
                    count++;
                    // RULE-EXCEPTION: always-true test, the reference tests the function address (0x1511C190 beqz $v0); a direct call scores 1177
                    if (func_150DDED0 != NULL) {
                        (*func_150DDED0)(arg0);
                    }
                }
                if (actor != NULL) {
                    if (timer != 0) {
                        actor->unk_31C->unk_06B = 1;
                    } else {
                        actor->unk_31C->unk_06B = 2;
                    }
                }
                if (timer != 0) {
                    if (D_800BE9E4 < timer) {
                        timer -= D_800BE9E4;
                    } else {
                        timer = 0;
                        func_10010F88(0x1A4, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 0x5DC, 0xDAC);
                    }
                } else {
                    speed += 1.0f;
                    arg0->y -= speed;
                    if (arg0->y <= target - 300.0f) {
                        arg0->y = target - 300.0f;
                        speed = 0.0f;
                        mode = 3;
                        count = 0;
                        if (actor != NULL) {
                            actor->unk_31C->unk_06B = 0;
                        }
                        func_10010F88(0x1A5, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 0x5DC, 0xDAC);
                    }
                }
                // RULE-EXCEPTION: repeated stores, the reference writes the link position here (0x1511C36C) and again after the branch (0x1511C430); without these 8053
                if (actor != NULL) {
                    actor->unk_31C->unk_06C = pos[0];
                    actor->unk_31C->unk_06E = pos[1];
                    actor->unk_31C->unk_070 = pos[2];
                }
            } else if (actor != NULL) {
                if (count == 0 && actor->unk_31C->unk_06B == 0) {
                    timer = 50;
                    count++;
                }
                if (timer != 0) {
                    actor->unk_31C->unk_06B = 3;
                } else if (actor->unk_31C->unk_06B == 3) {
                    actor->unk_31C->unk_06B = 4;
                    count = 0;
                }
                if (timer != 0) {
                    if (D_800BE9E4 < timer) {
                        timer -= D_800BE9E4;
                    } else {
                        timer = 0;
                    }
                }
            }
            if (actor != NULL) {
                actor->unk_31C->unk_06C = pos[0];
                actor->unk_31C->unk_06E = pos[1];
                actor->unk_31C->unk_070 = pos[2];
            }
        } else if (flag8 == 0 || mode == 1) {
            if (arg0->y < target) {
                if (count == 0) {
                    count++;
                }
                mode = 1;
                speed += D_800A31E8;
                arg0->y = arg0->y + speed;
                if (arg0->y >= target) {
                    arg0->y = target;
                    count = 0;
                    mode = 0;
                    speed = 0.0f;
                }
            }
            if (actor != NULL) {
                actor->unk_31C->unk_06B = 0;
            }
        }
        arg0->count = count;
        arg0->flags &= ~3;
        arg0->flags |= mode;
        arg0->state &= 0xFFFF;
        arg0->state |= timer << 16;
        arg0->speed = speed;
    }
}
void func_1511C540(void) {

}
f32 func_15047D60(f32);                             /* extern */
f32 func_15144B68(f32);                             /* extern */
extern f32 D_800A31EC;
extern f32 D_800A31F0;
extern f32 D_800BE9A4;

void func_1511C548(void *arg0) {
    {
        f32 cosY;
        f32 sinX;

        sinX = func_15047D60(*(f32 *)((u8 *)arg0 + 0x80));
        cosY = func_15047D60(*(f32 *)((u8 *)arg0 + 0x84)) * 16.0f;
        *(f32 *)((u8 *)arg0 + 0) = sinX * 16.0f;
        *(f32 *)((u8 *)arg0 + 8) = cosY;
        *(f32 *)((u8 *)arg0 + 0x80) = *(f32 *)((u8 *)arg0 + 0x80) + D_800A31EC * D_800BE9A4;
        *(f32 *)((u8 *)arg0 + 0x84) = *(f32 *)((u8 *)arg0 + 0x84) + D_800A31F0 * D_800BE9A4;
        *(f32 *)((u8 *)arg0 + 0x80) = func_15144B68(*(f32 *)((u8 *)arg0 + 0x80));
        *(f32 *)((u8 *)arg0 + 0x84) = func_15144B68(*(f32 *)((u8 *)arg0 + 0x84));
    }
    if ((*(f32 *)((u8 *)arg0 + 8) == 0.0f) && (*(f32 *)((u8 *)arg0 + 0x84) == 0.0f)) {
        *(f32 *)((u8 *)arg0 + 0) = 7.5f;
        *(f32 *)((u8 *)arg0 + 8) = 8.0f;
    }
}
typedef struct Game1483E0SoundSet {
    u16 id[3];
} Game1483E0SoundSet;

void func_10010F30(s32, s32, s32, s32, s32);
void func_150B2740(s32, s32);
void func_15170F4C(u8 *, u8, s32);
void D_1000EC24(void);
extern Game1483E0SoundSet D_800A2F84;
extern s32 D_800BE9E4;
extern s32 D_800BE9F0;

void func_1511C638(void *arg0) {
    s32 state;
    u8 *child;
    u8 *other;
    u16 first;
    u16 second;
    Game1483E0SoundSet sounds;

    state = *((u8 *)arg0 + 0x73) & 3;
    child = (u8 *)arg0 + 0xA0;
    if (D_800BE9F0 == 4) {
        other = (u8 *)arg0 + 0x140;
    } else {
        other = NULL;
    }
    if (state == 1) {
        state = 0;
        *((u8 *)arg0 + 0x8A) = 0;
        child[0x6E] = 0;
        if (other != NULL) {
            other[0x6E] = 0;
        }
        if (*(s32 *)((u8 *)arg0 + 0x3C) != 0xFF) {
            func_15173C60(0, *(s32 *)((u8 *)arg0 + 0x3C));
        }
    }
    if (D_800BE9B4 != 0) {
        if (state == 3) {
            *((u8 *)arg0 + 0x8A) = 0xFF;
            child[0x6E] = 1;
            if (other != NULL) {
                other[0x6E] = 1;
            }
        } else {
            *((u8 *)arg0 + 0x8A) = 0;
            child[0x6E] = 0;
            if (other != NULL) {
                other[0x6E] = 0;
            }
        }
    }
    if (state == 2) {
        if (*(s32 *)((u8 *)arg0 + 0x7C) < 0) {
            *(s32 *)((u8 *)arg0 + 0x7C) += D_800BE9E4;
        } else {
            if (*(s32 *)((u8 *)arg0 + 0x80) == 0) {
                switch (*(s32 *)(child + 0x3C) & 0xFF) {
                case 1:
                    func_15170F4C(child, 0xFF, 0);
                    func_10010F30(0x2BE, 0x7FFF, 0x40, 0, 0);
                    break;
                case 0:
                    first = func_150ADA20() % 3;
                    sounds = D_800A2F84;
                    second = ((func_150ADA20() & 1) + first + 1) % 3;
                    first = sounds.id[first];
                    second = sounds.id[second];
                    func_10010F30(0x2B7, 0x7FFF, 0x40, 0, 0);
                    func_10010F30(first, 0x7FFF, 0xA, 0, 0);
                    func_10010F30(second, 0x7FFF, 0x36, 0, 0);
                    first = func_150ADA20() % 5;
                    second = ((func_150ADA20() & 3) + first + 1) % 5;
                    func_1000FA64((u16)(first + 0x2B1), *(s16 *)((u8 *)arg0 + 0x10), *(s16 *)((u8 *)arg0 + 0x12),
                                  *(s16 *)((u8 *)arg0 + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x1001E, 0, 0x200, 0);
                    func_1000FA64((u16)(second + 0x2B1), *(s16 *)((u8 *)arg0 + 0x10), *(s16 *)((u8 *)arg0 + 0x12),
                                  *(s16 *)((u8 *)arg0 + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x1001E, 0, 0, 0);
                    first = func_150ADA20() % 5;
                    second = ((func_150ADA20() & 3) + first + 1) % 5;
                    func_1000FA64((u16)(first + 0x2B1), *(s16 *)((u8 *)arg0 + 0x10), *(s16 *)((u8 *)arg0 + 0x12),
                                  *(s16 *)((u8 *)arg0 + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x3C, 0, 0x300, 0);
                    func_1000FA64((u16)(second + 0x2B1), *(s16 *)((u8 *)arg0 + 0x10), *(s16 *)((u8 *)arg0 + 0x12),
                                  *(s16 *)((u8 *)arg0 + 0x14), 0x4000, 0x2711, 0x2710, (void *)D_1000EC24, 0x3C, 0, 0x100, 0);
                    break;
                case 3:
                    func_150B2740((*(s32 *)(child + 0x3C) >> 8) & 0xFF, 0xFF);
                    break;
                case 2:
                    break;
                }
            }
            *((u8 *)arg0 + 0x8A) = 0xFF;
            child[0x6E] = 1;
            if (other != NULL) {
                other[0x6E] = 1;
            }
            *(s32 *)((u8 *)arg0 + 0x80) += D_800BE9E4 * 30;
            if (*(s32 *)((u8 *)arg0 + 0x80) >= 0xFF) {
                *(s32 *)((u8 *)arg0 + 0x80) = 0xFF;
                state = 3;
            }
            if (*(s32 *)((u8 *)arg0 + 0x3C) != 0xFF) {
                func_15173C60(*(s32 *)((u8 *)arg0 + 0x80), *(s32 *)((u8 *)arg0 + 0x3C));
            }
            if (state == 3) {
                *(s32 *)((u8 *)arg0 + 0x7C) = 0;
                *(s32 *)((u8 *)arg0 + 0x80) = 0;
            }
        }
    }
    *((u8 *)arg0 + 0x73) &= 0xFFFC;
    *((u8 *)arg0 + 0x73) |= state;
}
extern f32 D_800A31F4;

void func_1511CB2C(s32 arg0, f32 *arg1) {
    *arg1 = D_800A31F4;
}
typedef struct Game1483E0Vertex {
    s16 x, y, z, flag, s, t;
    u8 color[4];
} Game1483E0Vertex;

typedef struct Game1483E0FlameState {
    u8 *offsets;
    u16 phase;
    u16 speed;
    f32 amplitude;
    struct CharacterFlamethrowerPanel *panel;
    u8 pulse;
    u8 pulse_offset;
    u8 pulsing;
    u8 speed_offset;
    f32 angle;
    Game1483E0UvPair *coords;
} Game1483E0FlameState;

typedef struct Game1483E0Flame {
    u8 pad0[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Game1483E0Vertex *buffers[2];
    Game1483E0Vertex *source;
    u8 pad2C[0x46];
    u8 kind;
    u8 pad73[9];
    Game1483E0FlameState *state;
    u8 pad80[0xA];
    u8 alpha;
} Game1483E0Flame;

void *func_10003C40(s32, s32, s32, s32);
void func_15094AB8(void *, void *, s32, f32, s32, s32);
extern s32 D_800902D8;
extern u8 D_800BE9C0;

void func_1511CB44(Game1483E0Flame *arg0) {
    Game1483E0Vertex *dst;
    Game1483E0Vertex *src;
    Game1483E0FlameState *state;
    s32 i;
    f32 scale;
    f32 base;
    f32 sine;
    s32 created;
    f32 weight;
    f32 z;
    u32 speed;
    u16 half;
    u32 shade;
    f32 height;
    f32 floor;
    f32 limit;
    u8 phase;
    s32 mode;
    s32 offset;
    f32 rate;
    s32 wave_s;
    s32 wave_t;

    rate = 0.0f;
    if (D_800BE9F0 == 4) {
        mode = 0;
    } else if (D_800BE9F0 == 0x13) {
        mode = 1;
        if (arg0->kind == 0xFE) {
            rate = 0.453f;
            wave_s = 0x20;
            wave_t = 0x20;
        }
    } else {
        return;
    }
    func_1511CB2C((s32)arg0, &base);
    base -= arg0->z;
    if (arg0->state == NULL) {
        created = 1;
        arg0->state = func_10003C40(0x1C, 1, 0, 0);
        state = arg0->state;
        state->offsets = func_10003C40(arg0->count, 1, 0, 0);
        if (rate != 0.0f) {
            state->coords = func_10003C40(arg0->count * 4, 1, 0, 0);
            i = 0;
            while (i < arg0->count) {
                state->coords[i].s = arg0->source[i].s - 0x2000;
                state->coords[i].t = arg0->source[i].t - 0x2000;
                i++;
            }
            state->angle = 0.0f;
        }
    } else {
        created = 0;
    }
    state = arg0->state;
    if (created) {
        if (mode == 0) {
            state->speed = 0x1DA;
            state->speed_offset = 0x6D;
            state->amplitude = 100.0f;
            scale = 0.1f;
        } else {
            scale = 1.0f;
            state->speed = 0x259;
            state->speed_offset = 0x6D;
            state->amplitude = 36.0f;
        }
        state->phase = 0;
        src = arg0->source;
        dst = arg0->buffers[D_800BE9C0];
        for (i = 0; i < arg0->count; i++) {
            weight = base - arg0->source[i].z;
            state->offsets[i] = weight * scale;
            dst->x = src->x + arg0->x;
            dst->z = src->z + arg0->z;
            dst++;
            src++;
        }
        state->pulsing = 0;
        state->pulse = 0;
        if (D_800BE9F0 == 4) {
            if (arg0->kind != 0xF2) {
                if (arg0->kind == 0xF1) {
                    state->pulse_offset = 0;
                } else {
                    state->pulse_offset = 0x80;
                }
                state->pulsing = 1;
            }
        }
        if (mode == 1) {
            state->panel = func_15195FB0((struct CharacterFlamethrowerDispatch *)arg0, D_800902D8, 0, 0, 0, 0, 8);
        }
    }
    dst = arg0->buffers[D_800BE9C0];
    src = arg0->source;
    phase = state->phase >> 8;
    floor = 0.81f;
    limit = 12000.0f;
    for (i = 0; i < arg0->count; i++) {
        sine = func_150489B0(state->offsets[i] + phase);
        height = (f32)(src->y + arg0->y) + sine * state->amplitude;
        if (mode == 0) {
            z = src->z + arg0->z;
            if (z < limit) {
                sine = sine + 1.0f;
                sine *= 0.5f;
                weight = (z - limit) * ((1.0f - floor) * sine + floor);
                z = limit + weight;
                dst->z = z;
            }
        }
        dst->y = height;
        if (state->pulsing == 0) {
            sine += 1.0f;
            shade = 32.5f * sine + 190.0f;
            dst->color[0] = shade;
            dst->color[1] = shade;
            dst->color[2] = shade;
        }
        dst++;
        src++;
    }
    speed = state->speed;
    if (mode == 0) {
        offset = state->speed_offset;
        half = state->speed >> 1;
        sine = (func_150489B0((state->phase >> 8) + offset) + 1.0f) * 0.5f * half;
        speed = (u16)(half + sine);
    }
    state->phase -= speed * D_800BE9E4;
    if (state->pulsing != 0) {
        state->pulse += D_800BE9E4 * 2;
        arg0->alpha = ((func_150489B0(state->pulse + state->pulse_offset) + 1.0f) * 0.5f * 205.0f + 50.0f);
    }
    if (rate != 0.0f) {
        func_15094AB8(arg0->buffers[D_800BE9C0], state->coords, arg0->count, state->angle, wave_s, wave_t);
        state->angle += rate;
        if (state->angle >= 360.0f) {
            state->angle -= 360.0f;
        } else if (state->angle < 0.0f) {
            state->angle += 360.0f;
        }
    }
}

typedef struct Game1483E0ScrollEntry {
    f32 rate;
    f32 step;
    u16 base;
    u16 scale;
    u8 phase;
    u8 unk_D;
    u16 amplitude;
    u8 speed;
    u8 counter;
    u8 unk_12[2];
} Game1483E0ScrollEntry;

typedef struct Game1483E0ScrollMesh {
    u8 unk_00[0x16];
    u16 count;
    u8 unk_18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 unk_2C[0x10];
    s32 flags;
    u8 unk_40[0x3C];
    s16 *coords;
    f32 velocity;
    f32 position;
    u8 unk_88[2];
    u8 alpha;
} Game1483E0ScrollMesh;

typedef struct Game1483E0ScrollTarget {
    u8 unk_0[4];
    u16 angle;
} Game1483E0ScrollTarget;

typedef struct Game1483E0ScrollOwner {
    u8 unk_0[0x7C];
    Game1483E0ScrollTarget *target;
} Game1483E0ScrollOwner;

extern Game1483E0ScrollEntry D_80089444[];

void func_1511D394(Game1483E0ScrollMesh *arg0) {
    Game1483E0ScrollTarget *target;
    Game1483E0ScrollOwner *owner;
    s32 id;
    u8 phase;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x64 that no instruction touches; without this local the frame is 0x70 not 0x78 (score 150); an alpha temp or walking cursor pointer there also scores 0
    f32 sine;
    f32 wave;
    f32 delta;
    s32 shift;
    s32 scale;
    s32 base;
    s32 amplitude;
    s32 i;
    s16 *coords;
    Game1483E0ScrollEntry *entry;
    f32 rate;
    s32 reset;
    f32 diff;
    f32 step;
    u8 angle;

    id = arg0->flags & 0xFF;
    owner = func_151149AC(id);
    if (owner == NULL) {
        return;
    }
    target = owner->target;
    if (target == NULL) {
        return;
    }
    entry = &D_80089444[(arg0->flags >> 8) & 0xFF];
    scale = entry->scale;
    base = entry->base;
    phase = entry->phase;
    rate = entry->rate;
    step = entry->step;
    amplitude = entry->amplitude;
    if (arg0->coords == NULL) {
        arg0->coords = coords = func_10003C40(arg0->count * 2, 1, 0, 0);
        for (i = 0; i < arg0->count; i++) {
            coords[i] = arg0->source[i].s;
        }
        entry->counter = 0;
        reset = 1;
    } else {
        coords = arg0->coords;
        reset = 0;
    }
    angle = target->angle >> 8;
    sine = func_150489B0(angle + phase);
    wave = (sine + 1.0f) * 0.5f;
    delta = (func_15048A40(angle + phase) + 0.5f) * 0.5f;
    if (reset) {
        arg0->position = wave;
        arg0->velocity = 0.0f;
    } else {
        diff = (wave - arg0->position) * rate;
        if (diff > 0.0f) {
            arg0->velocity += step;
            if (diff < arg0->velocity) {
                arg0->velocity = diff;
            }
        } else {
            arg0->velocity -= step;
            if (arg0->velocity < diff) {
                arg0->velocity = diff;
            }
        }
        arg0->position += arg0->velocity;
    }
    shift = arg0->position * scale;
    // RULE-EXCEPTION: in-place update, the reference reloads base after the conversion (0x25C lbu t7 before lw t5); (s32)(position * scale) + base scores 1245
    shift += base;
    // RULE-EXCEPTION: reuse, amplitude holds the scaled value in its own home 0x4C (sw/lw twice); a separate scaled local scores 3636
    amplitude *= delta;
    if (arg0->buffers[D_800BE9C0]->t > 0x800) {
        amplitude -= 0x800;
    }
    for (i = 0; i < arg0->count; i++) {
        arg0->buffers[D_800BE9C0][i].s = coords[i] - shift;
        arg0->buffers[D_800BE9C0][i].t = arg0->buffers[!D_800BE9C0][i].t + amplitude;
    }
    entry->counter += D_800BE9E4 * 2;
    arg0->alpha = (func_150489B0(entry->counter + entry->speed) + 1.0f) * 0.5f * 205.0f + 50.0f;
}

typedef struct Game1483E0WaveState {
    Game1483E0UvPair *coords;
    s32 field4;
    s32 field8;
} Game1483E0WaveState;

typedef struct Game1483E0WaveMesh {
    u8 pad0[0x16];
    u16 count;
    u8 pad18[8];
    Game1483E0UvVertex *buffers[2];
    Game1483E0UvVertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    Game1483E0WaveState *wave;
    s32 phase;
} Game1483E0WaveMesh;

void func_1511A494(void *, void *, void *);
extern s32 D_800BE9E4;

void func_1511D7BC(Game1483E0WaveMesh *arg0) {
    f32 sine;
    s32 index;
    Game1483E0UvPair *coords;
    struct {
        s32 speed;
        s32 amplitude_t;
        s32 amplitude_s;
    } parameters;
    s16 s_delta;
    s16 t_delta;
    f32 cosine;
    u8 angle;
    Game1483E0WaveState *state;

    state = arg0->wave;
    if (state == NULL) {
        state = func_10003C40(0xC, 1, 0, 0);
        arg0->wave = state;
        state->field4 = 0;
        state->field8 = 0;
        coords = func_10003C40(arg0->count * 4, 1, 0, 0);
        state->coords = coords;
        for (index = 0; index < arg0->count; index++) {
            coords[index].s = arg0->source[index].s;
            coords[index].t = arg0->source[index].t;
        }
    } else {
        coords = arg0->wave->coords;
    }
    parameters.amplitude_s = arg0->flags & 0xFFF;
    parameters.amplitude_t = (arg0->flags >> 12) & 0xFFF;
    parameters.speed = (arg0->flags >> 24) & 0xFF;
    angle = arg0->phase >> 4;
    cosine = func_15048A40(angle);
    sine = func_150489B0(angle);
    arg0->phase += parameters.speed * D_800BE9E4;
    s_delta = (f32)parameters.amplitude_s * sine;
    t_delta = (f32)parameters.amplitude_t * cosine;
    for (index = 0; index < arg0->count; index++) {
        arg0->buffers[D_800BE9C0][index].s = coords[index].s + s_delta;
        arg0->buffers[D_800BE9C0][index].t = coords[index].t + t_delta;
    }
    func_1511A494(arg0, &state->field4, &state->field8);
}
typedef struct Game1483E0Texcoord {
    s16 s, t;
} Game1483E0Texcoord;
typedef struct Game1483E0Mesh {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 count;
    u8 pad18[8];
    Game1483E0Vertex *buffers[2];
    Game1483E0Vertex *source;
    u8 pad2C[0x10];
    s32 flags;
    u8 pad40[0x3C];
    Game1483E0Texcoord *coords;
    f32 phase;
} Game1483E0Mesh;
void *func_10003C40(s32, s32, s32, s32);
void func_15094AB8(void *, void *, s32, f32, s32, s32);
extern f64 D_800A3208;
extern u8 D_800BE9C0;
extern s32 D_800BE9E4;

void func_1511D9E4(Game1483E0Mesh *arg0) {
    Game1483E0Texcoord *coords;
    s32 index;
    s32 hi;
    u8 mid;
    f32 delta;

    if (arg0->coords == NULL) {
        arg0->coords = func_10003C40(arg0->count * 4, 1, 0, 0);
        coords = arg0->coords;
        for (index = 0; index < arg0->count; index++) {
            coords[index].s = arg0->source[index].s - 0x2000;
            coords[index].t = arg0->source[index].t - 0x2000;
        }
        for (index = 0; index < arg0->count; index++) {
            arg0->buffers[0][index].x = arg0->buffers[1][index].x = arg0->source[index].x + arg0->x;
            arg0->buffers[0][index].y = arg0->buffers[1][index].y = arg0->source[index].y + arg0->y;
            arg0->buffers[0][index].z = arg0->buffers[1][index].z = arg0->source[index].z + arg0->z;
        }
    } else {
        coords = arg0->coords;
    }
    hi = arg0->flags >> 24;
    mid = arg0->flags >> 16;
    delta = (f32)(s16)(arg0->flags & 0xFFFF) * D_800A3208;
    arg0->phase += delta * D_800BE9E4;
    func_15094AB8(arg0->buffers[D_800BE9C0], coords, arg0->count, arg0->phase, hi, mid);
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);
f32 func_15047C00(f32);                             /* extern */
extern f32 D_800A3210;
extern f32 D_800A3214;
extern s32 D_800BE9E4;

void func_1511DBC4(void *arg0) {
    s32 mode;
    f32 *state;

    if (*(f32 **)((u8 *)arg0 + 0x7C) == NULL) {
        state = func_10003C40(0x10, 1, 0, 0);
        *(f32 **)((u8 *)arg0 + 0x7C) = state;
        state[0] = 0.0f;
        state[1] = 0.0f;
        state[2] = 0.0f;
        state[3] = D_800A3210;
    } else {
        state = *(f32 **)((u8 *)arg0 + 0x7C);
    }
    mode = *(u8 *)((u8 *)arg0 + 0x73) & 3;
    if (mode == 0) {
        *(f32 *)((u8 *)arg0 + 8) = 0.0f;
    } else if (mode == 3) {
        *(f32 *)((u8 *)arg0 + 8) = 90.0f;
        *(f32 *)((u8 *)arg0 + 8) += func_15047C00(state[0] * D_800A3214) * 0.5f;
        state[0] += 3.0f * D_800BE9E4;
    } else if (mode == 2) {
        if (*(f32 *)((u8 *)arg0 + 8) == 0.0f) {
            state[1] = 0.0f;
            state[2] = 0.0f;
        }
        state[2] += state[3];
        state[1] += state[2];
        *(f32 *)((u8 *)arg0 + 8) += state[1];
        if (*(f32 *)((u8 *)arg0 + 8) >= 90.0f) {
            mode = 3;
            *(f32 *)((u8 *)arg0 + 8) = 90.0f;
        }
    } else if (D_800BE9E4 < *(f32 *)((u8 *)arg0 + 8)) {
        *(f32 *)((u8 *)arg0 + 8) -= D_800BE9E4;
    } else {
        *(f32 *)((u8 *)arg0 + 8) = 0.0f;
        mode = 0;
    }
    *(u8 *)((u8 *)arg0 + 0x73) &= ~3;
    *(u8 *)((u8 *)arg0 + 0x73) |= mode;
}
void func_10010630(u16, void *, s32, s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);

void func_1511DD98(u8 *arg0, u8 *arg1) {
    s32 sound;
    s32 volume;
    s32 type_3B;
    s32 type_80;

    volume = 0x6590;
    type_3B = arg1[4] == 0x3B;
    type_80 = arg1[4] == 0x80;
    sound = 0;
    switch (*(u16 *)(arg0 + 0x54)) {
    case 0x39:
    case 0x5C:
    case 0x5D:
    case 0x5E:
        if (type_3B) {
            func_10010630(0x542, arg1, 0x6590, 100, 1000);
        } else if (type_80) {
            func_10010630(0x567, arg1, 0x6590, 100, 1000);
        }
        sound = 0x2B0;
        break;
    case 0x3A:
        if (type_3B) {
            sound = (func_150ADA20() & 1) + 0x53E;
        } else if (type_80) {
            sound = 0x567;
        } else {
            sound = 0x60A;
        }
        break;
    case 0x3B:
    case 0x51:
        sound = 0x181;
        break;
    case 0x3C:
    case 0x6A:
        sound = 0xB1;
        break;
    case 0x3D:
    case 0x6B:
        sound = 0x442;
        break;
    case 0x3E:
        sound = 0x444;
        break;
    case 0x46:
        sound = 0x2F0;
        break;
    case 0x47:
        sound = 0x4A3;
        break;
    case 0x50:
    case 0x55:
        sound = (func_150ADA20() & 1) + 0xB;
        break;
    case 0x52:
    case 0x58:
        sound = 0x510;
        break;
    case 0x53:
        sound = 0x2AF;
        if (type_80) {
            func_10010558(0x567, arg1, 0x7D00, 100, 1000, 30);
        }
        break;
    case 0x56:
        if (type_80) {
            func_10010630(0x567, arg1, 0x6590, 100, 1000);
        }
        sound = 0x5AE;
        break;
    case 0x57:
    case 0x6D:
    case 0x6E:
        sound = 0x51;
        volume = 0x2328;
        break;
    case 0x64:
    case 0x65:
        sound = 0x629;
        volume = 0x7FFF;
        break;
    }
    if (sound != 0) {
        func_10010630(sound, arg1, volume, 100, 1000);
    }
}
typedef struct Game1483E0SwayState {
    u16 angleX;
    u16 angleZ;
    u16 mode;
    u16 phase;
    f32 amplitude;
    f32 scale;
} Game1483E0SwayState;

typedef struct Game1483E0SwayBoss {
    u8 unk_0000[0x1FE4];
    s32 health;
} Game1483E0SwayBoss;

typedef struct Game1483E0Sway {
    f32 unk_00;
    f32 unk_04;
    u8 unk_08[8];
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 unk_16[2];
    f32 unk_18;
    u8 unk_1C[0x10];
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    u8 unk_38[0x1C];
    u16 unk_54;
    u8 unk_56[0x18];
    u8 unk_6E;
    u8 unk_6F[0xD];
    Game1483E0SwayState *state;
    s32 unk_80;
    s32 unk_84;
} Game1483E0Sway;

void func_100226F0(void *, s32);
void *func_1509B570(s32);
void *func_1503195C(void *, s32, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_151D6970(s32, s32);

void func_1511DF6C(Game1483E0Sway *arg0) {
    Game1483E0SwayState *state;
    s32 i;
    f32 radius;
    f32 dist;
    s16 height;
    s16 width;
    s16 depth;
    u8 blocked;
    s32 attack;
    Game1483E0SwayPlayer *player;
    f32 size;
    f32 waveX;
    f32 waveZ;

    if (arg0->state == NULL) {
        state = arg0->state = func_10003C40(0x10, 1, 0, 0);
        func_100226F0(state, 0x10);
        state->scale = arg0->unk_2C;
        arg0->unk_34 = 0.0f;
        arg0->unk_30 = 0.0f;
        arg0->unk_2C = 0.0f;
    } else {
        state = arg0->state;
    }
    blocked = 0;
    attack = -1;
    switch (arg0->unk_54) {
    case 0x59:
    case 0x5A:
        break;
    case 0x54:
        attack = 0x17;
        if (D_800BE9F0 == 0x2D) {
            Game1483E0SwayBoss *boss = func_1509B570(0xBA);

            if (boss != NULL) {
                // RULE-EXCEPTION: once-used copy, health lives in $v1 (0x1511E03C lw $v1,0x1FE4($v0); 0x1511E040 bgtz $v1); testing boss->health directly scores 1320
                s32 health = boss->health;

                if (health <= 0) {
                    blocked = 1;
                }
            }
        }
        /* fallthrough */
    default:
        arg0->unk_04 += D_800BE9E4 * 1.52f;
        waveX = func_15047C00(state->angleX * 0.0000958738f);
        arg0->unk_00 = 8.0f * waveX;
        waveZ = func_15047C00(state->angleZ * 0.0000958738f);
        arg0->unk_18 = 12.0f * waveZ;
        state->angleX += D_800BE9E4 * 507.0f;
        state->angleZ += D_800BE9E4 * 419.0f;
        break;
    }
    if (state->mode < 3 && !blocked) {
        for (i = 0; i < D_8008FD8C; i++) {
            player = &D_800CC2D0[i];
            if (player->unk_000 == 0 || player->unk_1CA <= 0 || player->unk_127 == 0xFF) {
                continue;
            }
            if (player->unk_300 == 0) {
                continue;
            }
            if ((arg0->unk_84 == 1 && player->unk_128 != 0) || (arg0->unk_84 == 2 && player->unk_128 == 0) ||
                (arg0->unk_84 == 3 && (player->unk_128 & 1))) {
                continue;
            }
            if (attack != -1 && func_1503195C(player, attack, 0) != NULL) {
                continue;
            }
            radius = 100.0f;
            dist = (arg0->unk_10 - player->unk_014) * (arg0->unk_10 - player->unk_014) + (arg0->unk_14 - player->unk_01C) * (arg0->unk_14 - player->unk_01C);
            size = (player->unk_31C->unk_1AF & 0xFF) * 0.015625f;
            if (player->unk_31C->unk_084 != 0) {
                size *= 1.4f;
            }
            radius *= size;
            if (dist < radius * radius) {
                func_1507C3E0(player, &height, &width, &depth);
                if (arg0->unk_12 < player->unk_17C && player->unk_018 < arg0->unk_12 + radius &&
                    arg0->unk_12 - radius < player->unk_018 + height) {
                    arg0->unk_80 = player->unk_03B;
                    state->mode = 3;
                    func_1511DD98((u8 *)arg0, (u8 *)player);
                    func_151D6970((s32)player, (s32)arg0);
                    break;
                }
            }
        }
    }
    if (state->mode == 0) {
        arg0->unk_34 += 0.26f * state->scale;
        if (state->scale <= arg0->unk_34) {
            arg0->unk_34 = state->scale;
            state->phase = 0;
            state->mode++;
            state->amplitude = 0.3f;
        }
        arg0->unk_2C = arg0->unk_30 = arg0->unk_34;
    } else if (state->mode == 1) {
        state->amplitude -= 0.02f * state->scale;
        if (state->amplitude <= 0.0f) {
            state->mode++;
            state->amplitude = 0.0f;
        }
        arg0->unk_34 = func_15047C00(state->phase * 0.0000958738f) * state->amplitude + state->scale;
        arg0->unk_2C = arg0->unk_30 = arg0->unk_34;
        state->phase += D_800BE9E4 * 0x1613;
    } else if (state->mode != 2 && state->mode == 3) { // RULE-EXCEPTION: redundant test, the reference compares mode with 2 before 3 (0x1511E6FC li $at,2; 0x1511E700 beq $v0,$at); the alternative is an empty mode-2 branch (also 0); mode == 3 alone scores 405
        arg0->unk_34 -= 0.26f * state->scale;
        if (arg0->unk_34 <= 0.0f) {
            state->mode = 0;
            arg0->unk_6E = 1;
            arg0->unk_34 = 0.0f;
        }
        arg0->unk_2C = arg0->unk_30 = arg0->unk_34;
    }
}

#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BA1D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct Game1BA1D0Spawn {
    s32 flags, word04;
    s16 type, life;
    s32 word0C, word10;
    u8 color[4], color2[4];
    u8 byte1C, byte1D;
    s16 short1E, short20, short22;
    f32 value24, scaleX, scaleY;
    Vec3f position, offset, velocity;
    f32 acceleration;
    s32 motionFlags;
    u8 unused5C[4];
    s8 byte60, byte61, byte62, byte63, byte64, byte65;
    u8 unused66[0xA];
} Game1BA1D0Spawn;

void *func_10003C6C(s32, s32, s32, s32, s32);
void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15145DB4(void *, Vec3f *, Vec3f *, s32);

void func_1518CD20(void *arg0, u8 arg1, s32 arg2) {
    u8 *result;
    Game1BA1D0Spawn spawn;
    Vec3f *points;
    Vec3f *transformed;
    s32 flags;
    f32 extra;
    s16 count;
    s16 remaining;
    s16 i;
    s32 flag;
    s32 flag2;

    count = remaining = func_150ADA20() % 11U + 25;
    if (count > 0) {
        points = func_10003C6C((count + 1) * sizeof(Vec3f), 3, 1, 0, 1);
        transformed = func_10003C6C((count + 1) * sizeof(Vec3f), 3, 1, 0, 1);
        if (points == NULL || transformed == NULL) {
            return;
        }
        i = 0;
        if (count > 0) {
            do {
                func_1514373C(func_150ADA68() * 3.1415927f + 3.1415927f, 114.0f, &points[i].x, &points[i].z);
                points[i].x += 111.0f;
                points[i].y = -90.0f;
                i++;
            } while (i < count);
            i = 0;
        }
        points[count].x = 111.0f;
        points[count].y = -90.0f;
        points[count].z = 0.0f;
        func_15145DB4(arg0, points, transformed, count + 1);
        spawn.byte1D = 0x6C;
        spawn.type = 0x5103;
        spawn.flags = 0x200005;
        spawn.color[0] = 0xE7;
        spawn.color[1] = 0xE7;
        spawn.color[2] = 0xB6;
        spawn.color2[0] = 0x9E;
        spawn.color2[1] = 0x9E;
        spawn.color2[2] = 0x62;
        spawn.word04 = 0;
        spawn.word0C = 0;
        spawn.word10 = 0;
        spawn.color[3] = 0xFF;
        spawn.byte1C = 0xFF;
        spawn.offset.x = 0.0f;
        spawn.offset.y = 0.0f;
        spawn.offset.z = 0.0f;
        spawn.short1E = 25;
        spawn.short20 = 10;
        spawn.motionFlags = 0x80CE07;
        spawn.byte60 = 8;
        spawn.byte61 = 6;
        spawn.byte62 = 16;
        spawn.byte63 = -1;
        spawn.byte64 = -1;
        spawn.byte65 = 0;
        spawn.value24 = 1.040569f;
        extra = 0.853381f;
        do {
            f32 speed;

            spawn.motionFlags &= ~0xC0;
            if (func_150ADA20() & 1) {
                flag = 0x80;
            } else {
                flag = 0;
            }
            if (func_150ADA20() & 1) {
                flag2 = 0x40;
            } else {
                flag2 = 0;
            }
            // RULE-EXCEPTION: once-used local, flags is or'ed separately before the motionFlags update (0x1518D020 or $t5,$v0,$s0); inline 29, unused declaration 20
            flags = flag2 | flag;
            spawn.motionFlags |= flags;
            speed = (func_150ADA68() * 202.0f + 250.0f) * 0.001f;
            spawn.short22 = spawn.life = func_150ADA20() % 26U + 25;
            spawn.scaleY = func_150ADA68() * 105.0f + 150.0f;
            spawn.scaleX = spawn.scaleY;
            spawn.position = transformed[i];
            spawn.velocity.x = (transformed[i].x - transformed[count].x) * speed;
            spawn.velocity.y = (transformed[i].y - transformed[count].y) * speed;
            spawn.velocity.z = (transformed[i].z - transformed[count].z) * speed;
            spawn.acceleration = (func_150ADA68() * 880.0f + 13.0f) * 0.001f;
            spawn.color2[3] = func_150ADA20() % 176U + 80;
            result = func_15130280(&spawn, 1, 0, 4, arg1, arg2);
            if (result != NULL) {
                func_10022EC0(result + 0xA8, &extra, 4);
            }
            remaining--;
            i++;
        } while (remaining > 0);
    }
}

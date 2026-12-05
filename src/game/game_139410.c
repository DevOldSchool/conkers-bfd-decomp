#include "types.h"

/*
 * Reviewed source unit: src/game/game_139410.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1510BF60
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

#pragma GLOBAL_ASM("asm/nonmatchings/game_139410/func_1510BF60.s")
typedef struct { s16 x, y; } Game139410Point;
typedef struct {
    u8 pad0[8];
    s16 x, y;
    u8 padC[4];
} Game139410Vertex;
typedef struct {
    Game139410Point *primary, *secondary;
    u8 primaryCount, secondaryCount, primaryIndex, secondaryIndex;
    u8 disabled, padD;
    u16 phase, rate, amplitude;
} Game139410Record;
typedef struct {
    Game139410Vertex *primary, *secondary;
} Game139410Buffers;

extern Game139410Record *D_800D9E60[];
extern u8 D_800D9E64;
extern Game139410Buffers D_800B0E10;
extern s32 D_800BE9E4;
void *func_10003C40(s32, s32, s32, s32);
u8 func_1510BF60(s32, s32, Game139410Vertex **, s32);
extern s32 D_800B0E00;
extern s32 D_800B0E04;
extern s32 D_800917B8;

Game139410Record *func_1510C4AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Game139410Vertex *vertices;
    s32 count;
    s32 i;
    Game139410Record *record;

    if ((s32)D_800D9E64 > 0) {
        return NULL;
    }
    record = func_10003C40(0x14, 1, 0, 0);
    if (record == NULL) {
        return NULL;
    }
    D_800D9E60[D_800D9E64++] = record;
    record->disabled = arg1;
    record->primary = NULL;
    record->secondary = NULL;
    record->phase = 0;
    record->rate = arg2;
    record->amplitude = arg3;
    count = func_1510BF60(D_800B0E00, arg0, &vertices, 0);
    if (count != 0) {
        record->primaryCount = count;
        record->primaryIndex = vertices - D_800B0E10.primary;
        record->primary = func_10003C40(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->primary[i].x = vertices[i].x;
            record->primary[i].y = vertices[i].y;
        }
    }
    count = func_1510BF60(D_800B0E04, D_800917B8, &vertices, 0);
    if (count != 0) {
        record->secondaryCount = count;
        record->secondaryIndex = vertices - D_800B0E10.secondary;
        record->secondary = func_10003C40(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->secondary[i].x = vertices[i].x;
            record->secondary[i].y = vertices[i].y;
        }
    }
    return record;
}
f32 func_15047D60(f32);
f32 func_15047C00(f32);

void func_1510C8A8(void) {
    s32 entry;
    s32 index;
    Game139410Record *record;
    Game139410Vertex *buffer;
    f32 angle;
    s16 offsetX;
    s16 offsetY;
    f32 cosine;
    f32 sine;

    for (entry = 0; entry < D_800D9E64; entry++) {
        record = D_800D9E60[entry];
        if (record->disabled == 0) {
            if (record->primary != NULL) {
                record->phase += record->rate * D_800BE9E4;
                // RULE-EXCEPTION: in-place update, the reference loads the base then adds the index into the same register (0x1510C960 lw $s2,0x0($s5); 0x1510C968 addu $s2,$s2,$t5; secondary 0x1510CA50/0x1510CA5C); the one-expression form scores 340
                buffer = D_800B0E10.primary;
                buffer += record->primaryIndex;
                angle = record->phase * 0.0000958738f;
                cosine = func_15047D60(angle);
                sine = func_15047C00(angle);
                offsetX = record->amplitude * cosine;
                offsetY = record->amplitude * sine;
                for (index = 0; index < record->primaryCount; index++) {
                    buffer[index].x = record->primary[index].x + offsetX;
                    buffer[index].y = record->primary[index].y + offsetY;
                }
            }
            // RULE-EXCEPTION: uninitialised read, a record without primary points reuses offsetX/offsetY, which the reference loads from slots never stored on entry (0x1510C910 lh $a1,0x50($sp), 0x1510C914 lh $a0,0x52($sp)); initialising them scores 1195 (frame 0x50)
            if (record->secondary != NULL) {
                buffer = D_800B0E10.secondary;
                buffer += record->secondaryIndex;
                for (index = 0; index < record->secondaryCount; index++) {
                    buffer[index].x = record->secondary[index].x + offsetX;
                    buffer[index].y = record->secondary[index].y + offsetY;
                }
            }
        }
    }
}

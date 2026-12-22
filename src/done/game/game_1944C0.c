#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1944C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */


struct Game1944C0Node;
struct Game15D730ColorState;
struct Game197F20Camera;

Gfx *func_15130A9C(Gfx *, struct Game15D730ColorState *, s16);
Gfx *func_1516B6BC(Gfx *, struct Game197F20Camera *, s16);

typedef void (*Game1944C0NodeCallback)(struct Game1944C0Node *);
typedef s32 (*Game1944C0DrawCallback)(s32, struct Game1944C0Node *, s16);
typedef s32 (*Game1944C0PreCallback)(s32, s32, s32, s16);
typedef void (*Game1944C0InitCallback)(void);
typedef void (*Game1944C0EventCallback)(void *, void *, u8);
typedef s32 (*Game1944C0PostCallback)(s32, s32, s16);
typedef void (*Game1944C0DestroyCallback)(u8 *);

/* One object type: the class table D_8008B4A8 has one record per type. */
typedef struct Game1944C0Class {
    Game1944C0NodeCallback callback0;   /* 0x00 */
    Game1944C0NodeCallback callback1;   /* 0x04 */
    Game1944C0DrawCallback draw;        /* 0x08 */
    Game1944C0NodeCallback update;      /* 0x0C */
    Gfx *startList;                     /* 0x10 */
    Game1944C0PreCallback pre;          /* 0x14 */
    Game1944C0InitCallback init;        /* 0x18 */
    Game1944C0EventCallback event;      /* 0x1C */
    Game1944C0PostCallback post;        /* 0x20 */
    Gfx *endList;                       /* 0x24 */
    Game1944C0DestroyCallback destroy;  /* 0x28 */
    Game1944C0DestroyCallback release;  /* 0x2C */
    s8 mode;                            /* 0x30 */
} Game1944C0Class;

extern Game1944C0Class D_8008B4A8[];

typedef struct Game1944C0Struct115 { void (*unk0)(void *); u8 pad4[0x14]; void (*unk18)(void); u8 pad1C[0x18]; } struct115;

void func_15167010(void) {
    struct115 *var_s0;
    struct115 *end;
    void (*func)(void);
    s32 pad;

    var_s0 = (struct115 *)&D_8008B4A8;
    end = (struct115 *)((u32)var_s0 + 0x1484);
    pad = 0;
loop:
    func = (void (*)(void))var_s0->unk18;
    if (func != 0) {
        func();
    }
    var_s0++;
    pad ^= 0;
    if ((u32)var_s0 < (u32)end) {
        goto loop;
    }
}
extern void (*D_8008CB64[])(void);

void func_1516706C(void) {
    void (**var_s0)(void);
    void (**var_s1)(void);
    void (*temp_v0)(void);

    var_s1 = (var_s0 = D_8008CB64, &D_8008CB64[3]);
    do {
        temp_v0 = *var_s0;
        if (temp_v0 != 0) {
            temp_v0();
        }
        var_s0++;
    } while (var_s0 != var_s1);
}
struct Game1944C0Node;

typedef struct Game1944C0ProcessNode {
    u8 pad0[8];
    struct Game1944C0Node *next;
} Game1944C0ProcessNode;

typedef struct Game1944C0CallbackEntry {
    void (*callback)(struct Game1944C0Node *);
    u8 pad4[0x30];
} Game1944C0CallbackEntry;

extern struct Game1944C0Node *D_800DCE50[][104];
extern s8 D_800DD190;
extern struct Game1944C0Node *D_800DD198[];

void func_151670C0(void) {
    struct Game1944C0Node *node;
    s32 column;
    s32 row;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x65; column++) {
            if (((Game1944C0CallbackEntry *)&D_8008B4A8)[column].callback != 0) {
                node = D_800DCE50[row][column];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    ((Game1944C0CallbackEntry *)&D_8008B4A8)[column].callback(node);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            }
        }
    }
}
typedef struct Game1944C0CallbackEntry2 {
    void (*callback0)(struct Game1944C0Node *);
    void (*callback1)(struct Game1944C0Node *);
    u8 pad8[0x2C];
} Game1944C0CallbackEntry2;

void func_151671E8(void) {
    struct Game1944C0Node *node;
    s32 column;
    s32 row;

    for (row = 0; row < 2; row++) {
        for (column = 0; column < 0x65; column++) {
            if (((Game1944C0CallbackEntry2 *)&D_8008B4A8)[column].callback1 != 0) {
                node = D_800DCE50[row][column];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    ((Game1944C0CallbackEntry2 *)&D_8008B4A8)[column].callback1(node);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            }
        }
    }
}
typedef struct Game1944C0UpdateEntry {
    u8 pad0[0xC];
    void (*update)(struct Game1944C0Node *);
    u8 pad10[0x24];
} Game1944C0UpdateEntry;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern s32 D_80082FA0;
extern void *D_800DBFF0;
extern f32 D_800DD1D0[2];
extern f32 D_800DD1D8[];
extern f32 D_800DD1E8[];

void func_15167310(void) {
    struct Game1944C0Node *node;
    s32 column;
    s32 row;

    {
        s32 i;
        f32 angle;

        for (i = 0; i < D_80082FA0 + 1; i++) {
            angle = *(f32 *)((u8 *)D_800DBFF0 + i * 0x9A0 + 0x3A0);
            D_800DD1D8[i] = func_15047D60(angle);
            D_800DD1E8[i] = func_15047C00(angle);
        }
        angle = *(f32 *)((u8 *)D_800DBFF0 + 0x3A0);
        D_800DD1D0[0] = func_15047D60(angle);
        D_800DD1D0[1] = func_15047C00(angle);
    }
    for (column = 0; column < 0x68; column++) {
        for (row = 0; row < 2; row++) {
            if (D_800DCE50[row][column] != 0 && ((Game1944C0UpdateEntry *)&D_8008B4A8)[column].update != 0) {
                node = D_800DCE50[row][column];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    ((Game1944C0UpdateEntry *)&D_8008B4A8)[column].update(node);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            }
        }
    }
}
typedef struct Game74F8Command {
    u32 w0, w1;
} Game74F8Command;
typedef struct Game74F8Entry {
    u8 pad0[8];
    s32 (*draw)(s32, struct Game1944C0Node *, s16);
    u8 padC[4];
    s32 startList;
    s32 (*pre)(s32, s32, s32, s16);
    u8 pad18[8];
    s32 (*post)(s32, s32, s16);
    s32 endList;
    u8 pad28[8];
    s8 mode;
    u8 pad31[3];
} Game74F8Entry;
void func_15168F84(s32, s32 *, s32 *);
extern s32 D_8003C8E0;
extern u8 D_80089470[];
extern u8 D_800BE9C0;
extern s32 D_800BE9C8[];
extern s32 D_800BEBA4;
extern u8 D_800D2DAB;
extern u32 D_800DD1B0;
extern s32 D_800DD1B4, D_800DD1B8;
extern s16 D_800DD1BC, D_800DD1BE;
extern s16 D_800DD1C0, D_800DD1C2, D_800DD1C4, D_800DD1C6;
extern s16 D_800DD1C8, D_800DD1CA, D_800DD1CC, D_800DD1CE;
extern s16 D_800DD1F8;
extern s32 D_800DD1FC, D_800DD200;
extern s16 D_800DD204, D_800DD206;
extern s32 D_800DD208, D_800DD20C, D_800DD210, D_800DD214, D_800DD218, D_800DD21C;
extern s32 D_800DD220, D_800DD224, D_800DD228;

s32 func_151674F8(s32 arg0, s32 arg1, s16 arg2, s32 arg3) {
    s32 column;
    s32 start;
    s32 end;
    struct Game1944C0Node **head;
    struct Game1944C0Node *node;
    Game74F8Command *command;
    s32 mark0;
    s32 prev;
    s32 mark1;
    s32 overflowed;
    s32 overflow;

    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDA380003; command->w1 = (u32)D_80089470; }
    func_15168F84(arg1, &start, &end);
    for (column = start; column < end; column++) {
        if (((Game74F8Entry *)&D_8008B4A8)[column].draw != NULL) {
            head = &D_800DCE50[arg3][column];
            if (*head != NULL) {
                D_8003C8E0 = (column & 0xFFFFFF) | 0x07000000;
                overflowed = 0;
                if (((Game74F8Entry *)&D_8008B4A8)[column].mode == 0) {
                    mark0 = arg0;
                }
                if (((Game74F8Entry *)&D_8008B4A8)[column].mode == 1) {
                    mark1 = arg0;
                }
                D_800D2DAB = 0;
                D_800DD228 = 0;
                D_800DD220 = 0;
                D_800DD224 = 2;
                D_800DD1B0 = -1;
                D_800DD1B4 = -1;
                D_800DD1B8 = -1;
                D_800DD1BC = 0;
                D_800DD1BE = 0;
                D_800DD1C0 = D_800DD1C2 = D_800DD1C4 = D_800DD1C6 = -1;
                D_800DD1C8 = D_800DD1CA = D_800DD1CC = D_800DD1CE = -1;
                D_800DD1F8 = 0;
                D_800DD1FC = 0;
                D_800DD200 = 0;
                D_800DD204 = -1;
                D_800DD206 = -1;
                D_800DD208 = -1;
                D_800DD20C = -1;
                D_800DD210 = -1;
                D_800DD214 = 0;
                D_800DD218 = 0;
                D_800DD21C = 0;
                if (((Game74F8Entry *)&D_8008B4A8)[column].startList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDE000000; command->w1 = ((Game74F8Entry *)&D_8008B4A8)[column].startList; }
                }
                if (((Game74F8Entry *)&D_8008B4A8)[column].pre != NULL) {
                    arg0 = ((Game74F8Entry *)&D_8008B4A8)[column].pre(arg0, column, arg3, arg2);
                }
                { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
                node = *head;
                if (((Game74F8Entry *)&D_8008B4A8)[column].mode == 1) {
                    D_800DD190++;
                    while (node != NULL) {
                        D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                        prev = arg0;
                        arg0 = ((Game74F8Entry *)&D_8008B4A8)[column].draw(arg0, node, arg2);
                        overflow = (D_800BEBA4 < ((arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
                        if (overflow != 0) {
                            overflowed = 1;
                            arg0 = prev;
                        }
                        node = D_800DD198[D_800DD190];
                    }
                    D_800DD190--;
                } else {
                    D_800DD190++;
                    while (node != NULL) {
                        D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                        arg0 = ((Game74F8Entry *)&D_8008B4A8)[column].draw(arg0, node, arg2);
                        node = D_800DD198[D_800DD190];
                    }
                    D_800DD190--;
                }
                if (((Game74F8Entry *)&D_8008B4A8)[column].endList != 0) {
                    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xDE000000; command->w1 = ((Game74F8Entry *)&D_8008B4A8)[column].endList; }
                }
                if (((Game74F8Entry *)&D_8008B4A8)[column].post != NULL) {
                    arg0 = ((Game74F8Entry *)&D_8008B4A8)[column].post(arg0, column, arg2);
                }
                if (overflowed != 0) {
                    overflow = (D_800BEBA4 < ((arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
                    if (overflow != 0) {
                        command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1;
                        return mark1;
                    }
                }
                if (((Game74F8Entry *)&D_8008B4A8)[column].mode == 0) {
                    overflow = (D_800BEBA4 < ((arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) ? 1 : 0;
                    if (overflow != 0) {
                        command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1;
                        return mark0;
                    }
                }
                D_8003C8E0 = 0;
            }
        }
    }
    { Game74F8Command *command = (Game74F8Command *)arg0; arg0 += 8; command->w0 = 0xD9FFFFFF; command->w1 = 1; }
    return arg0;
}
typedef struct Game1944C0AllocatedEffect {
    s8 field_0;
    s8 field_1;
    u8 pad2[0xA];
    u8 field_C;
} Game1944C0AllocatedEffect;

Game1944C0AllocatedEffect *func_10003C6C(s32, s32, s32, s32, u8);
void func_15168A4C(void *, s32);

void *func_15167A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5) {
    Game1944C0AllocatedEffect *effect;
    Game1944C0AllocatedEffect *sp24;
    Game1944C0AllocatedEffect *result;

    effect = func_10003C6C(arg2, 1, arg3, 0, arg5);
    result = effect;
    if (effect != 0) {
        effect->field_1 = arg1;
        sp24 = effect;
        func_15168A4C(result, arg0);
        result = sp24;
        result->field_C = arg4;
    }
    return result;
}

typedef struct Game1944C0Effect28 {
    u8 pad0[0x10];
    u8 payload[0x18];
} Game1944C0Effect28;

void func_10023A10(void *, void *, s32);

void func_15167AD8(void *arg0, u8 arg1, s32 arg2) {
    Game1944C0Effect28 *effect;

    effect = func_15167A68(3, arg2, sizeof(*effect), 0, arg1, 1);
    if (effect != 0) {
        func_10023A10(arg0, effect->payload, sizeof(effect->payload));
        effect->payload[0x13] = 0xFF;
    }
}
typedef void (*Game1944C0EffectCallback)(void);
extern Game1944C0EffectCallback D_8008CA20[];

typedef struct Game1944C0AnimatedEffect {
    u8 pad0[0x10];
    u8 *data;
    s16 frame;
    s16 step;
    u8 pad18[0xA];
    s8 fade;
    u8 alpha;
    u8 callback;
} Game1944C0AnimatedEffect;
void func_15167B44(void *arg0)
{
  typedef struct
  {
    u8 pad[4];
    u8 unk4;
  } Inner;
  typedef struct
  {
    u8 pad0[0x10];
    Inner *unk10;
    s16 unk14;
    s16 unk16;
    u8 pad18[0xA];
    s8 unk22;
    u8 unk23;
    u8 unk24;
  } Local;
  Local *a = arg0;
  s8 v1;
  u32 v0;
  s16 a2;
  if (a->unk24 != 0)
  {
    ((void (*)(void *))D_8008CA20[a->unk24])(a);
  }
  v1 = a->unk22;
  if (v1 > 0)
  {
    v0 = a->unk23;
    if (v1 < ((s32) v0))
    {
      a->unk23 = v0 - v1;
    }
    else
    {
      a->unk14 = a->unk10->unk4 << 8;
    }
  }
  else
    if (v1 < 0)
  {
    a2 = a->unk14;
    if ((a2 / 256) >= (a->unk10->unk4 - 1))
    {
      if ((v1 && v1) && v1)
      {
      }
      v0 = a->unk23;
      if ((-v1) < ((s32) v0))
      {
        a->unk23 = v0 - (-v1);
        a->unk14 = a2 - a->unk16;
      }
    }
  }
  a->unk14 = a->unk14 + a->unk16;
  if ((a->unk14 / 256) >= ((s32) a->unk10->unk4))
  {
    func_1516972C((struct102 *) a);
  }
}
typedef struct {
    u8 pad0[0x10];
    s32 **table;
    s16 frame;
    u8 pad16[2];
    s16 values[5];
    s8 field22;
    u8 field23;
} Game1944C0RenderInput;

typedef struct {
    s32 word0;
    s32 word1;
} Game1944C0Flags;

typedef struct {
    s16 values[5];
    u8 field1E;
    u8 pad0B[2];
    s8 field21;
    u8 pad0E[2];
} Game1944C0RenderVals;

typedef struct Game1944C0EffectData {
    u32 texture;
    u8 pad04[6];
    u8 type;
} Game1944C0EffectData;

/* The definition in game_16EE20.c takes the texture record as s32. A pointer here matches the 0x10 field that func_15168118
 * passes; with an s32 parameter and a cast at the call that function scores 2184. */
s32 func_15142E24(s32, Game1944C0EffectData *, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void *func_15142FBC(void *, s32, s32, u8 *);
void *func_15095760(void *, s16 *);
extern Game1944C0Flags D_800A4AC8[];

void func_15167C58(s32 arg0, Game1944C0RenderInput *arg1, s32 arg2) {
    void *object;
    Game1944C0RenderVals vals;
    s32 **table;
    s16 frame;
    s32 value;
    Game1944C0Flags *flags;
    s32 mode;

    // RULE-EXCEPTION: empty test, compiler-deleted; uopt drops both branches but keeps the shared index
    // computation, whose shift costs one ugen temp that as1 then deletes as dead: the reference's first
    // temp is $t7 (0x15167C6C addiu $t7,$zero,1) and every later temp is one further on; without the
    // test the score is 270; any upper bound, and an empty two-case switch on the index, also score 0
    if ((arg1->frame >> 8) < 0 || (arg1->frame >> 8) > 1) {
    }
    value = 1;
    frame = arg1->frame;
    table = arg1->table;
    object = (void *) func_15142E24(arg0, (Game1944C0EffectData *) table, frame << 8, 2, 0x100, 0x100,
                          (*table)[frame >> 8], 5, (s32) vals.values,
                          (u8 *) &value, 3);
    vals.values[0] = arg1->values[0];
    vals.values[1] = arg1->values[1];
    vals.values[2] = arg1->values[2];
    vals.values[3] = arg1->values[3];
    vals.values[4] = arg1->values[4];
    vals.field1E = arg1->field23;
    vals.field21 = 0;
    if (arg1->field22 != 0xFF) {
        mode = 3;
    } else if (arg1->field22 == 0xFF) {
        mode = 9;
    }
    flags = &D_800A4AC8[mode];
    object = func_15142FBC(object, 0x2C00, flags->word1 | flags->word0 | 4, (u8 *) &value);
    func_15095760(object, vals.values);
}
/* Call context: func_10023A10: unique active project prototype */

void *func_15167D84(void *arg0, s32 arg1, s32 arg2, s8 arg3, u8 arg4, s32 arg5) {
    void *v0 = func_15167A68(arg1 == 0 ? 5 : 0x42, arg5, arg2 + 0x50, 0, arg4, 1);

    if (v0 == 0) {
        return v0;
    }
    func_10023A10(arg0, (u8 *)v0 + 0x10, 0x38);
    ((s8 *)v0)[0x48] = arg3;
    return v0;
}
extern Game1944C0EffectCallback D_8008C9C8[];
extern s32 D_800BE9E4;

typedef struct Game1944C0MovingEffect {
    u8 pad00[0x10];
    u8 *data;
    u8 pad14[8];
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz;
    u8 pad2A[2];
    u8 fx, fz, fy;
    s8 callback;
    s16 vy, gravity;
    u8 pad34[4];
    s16 lifetime;
    s8 fade;
    u8 pad3B[4];
    u8 alpha;
    u8 pad40[4];
    u16 flags;
    u8 pad46[2];
    s8 endCallback;
} Game1944C0MovingEffect;

void func_15167E0C(Game1944C0MovingEffect *arg0) {
    s32 y;
    u8 expired;
    s32 x;
    s32 z;
    s32 maximum;
    s32 speed;
    s32 flags;
    Game1944C0EffectCallback callback;
    s32 delta;

    expired = 0;
    if (arg0->lifetime != 0x7FFF) {
        arg0->lifetime -= D_800BE9E4;
        if (arg0->lifetime < 0) {
            arg0->lifetime = 0;
            expired = 1;
        }
    }
    if (arg0->fade > 0) {
        if (arg0->fade < arg0->alpha) {
            arg0->alpha -= arg0->fade;
        } else {
            arg0->lifetime = 0;
            expired = 1;
        }
    }
    if (arg0->callback != -1) {
        callback = D_8008C9C8[arg0->callback];
        if (callback != 0) callback();
    }
    if (arg0->lifetime != 0) {
        arg0->vy += arg0->gravity;
        y = arg0->y;
        y <<= 8;
        y |= arg0->fy;
        delta = arg0->vy * D_800BE9E4;
        y += delta;
        arg0->y = y >> 8;
        // RULE-EXCEPTION: in-place truncation (all three axes), as in the matched func_1516D678/func_1516F864; storing the sums directly scores 810 (the y sum accumulates into $v0, addu $v0,$v0,$a1, instead of the temp of 0x15167F14 addu $t2,$v0,$a1)
        y = (u8)y;
        arg0->fy = y;
        x = arg0->x;
        x <<= 8;
        x |= arg0->fx;
        delta = arg0->vx * D_800BE9E4;
        x += delta;
        arg0->x = x >> 8;
        x = (u8)x;
        arg0->fx = x;
        z = arg0->z;
        z <<= 8;
        z |= arg0->fz;
        delta = arg0->vz * D_800BE9E4;
        z += delta;
        arg0->z = z >> 8;
        z = (u8)z;
        arg0->fz = z;
        speed = arg0->step;
        if (speed != 0) {
            maximum = (arg0->data[4] << 8) - 1;
            arg0->frame += speed * D_800BE9E4;
            if (maximum < arg0->frame) {
                flags = arg0->flags;
                if (flags & 0x20) {
                    arg0->lifetime = 0;
                    expired = 1;
                } else {
                    arg0->flags = flags | 0x80;
                    if (arg0->flags & 2) {
                        arg0->frame = maximum - arg0->frame % maximum;
                        arg0->step = -arg0->step;
                    } else {
                        do {
                            arg0->frame -= maximum;
                        } while (maximum < arg0->frame);
                    }
                }
            } else if (arg0->frame < 0) {
                flags = arg0->flags;
                if (flags & 0x40) {
                    arg0->lifetime = 0;
                    expired = 1;
                } else if (flags & 2) {
                    arg0->frame = -arg0->frame % maximum;
                    arg0->step = -speed;
                } else {
                    do {
                        arg0->frame += maximum;
                    } while (arg0->frame < 0);
                }
            }
        }
    } else {
        expired = 1;
    }
    if (expired != 0) {
        if (arg0->endCallback != -1) D_8008CA20[arg0->endCallback]();
        func_1516972C(arg0);
    }
}
extern void *D_800DBFF0;
extern s32 D_800D2C9C;
extern u8 D_800907FC[];
extern u8 D_8009053C[];
void *func_1513F4E4(void *, u8, u8 *);
void *func_15142B7C(void *, s32, s32);
void *func_15142C10(void *, s32, s32, s32, s32, u8 *);
void *func_15142CF0(void *, s32, s32, s32, s32, s32, s32, u8 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct Game1944C0MovingEffectR42 {
    u8 pad00[0x10];
    Game1944C0EffectData *data;
    s32 unk14;
    s32 unk18;
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz;
    u8 pad2A[2];
    u8 fx, fz, fy;
    s8 callback;
    s16 vy, gravity;
    s16 scaleX, scaleY;
    s16 lifetime;
    s8 fade;
    u8 pad3B;
    u8 red, green, blue;
    u8 alpha;
    u8 env0, env1, env2;
    u8 pad43;
    u16 flags;
    u8 pad46[2];
    s8 endCallback;
} Game1944C0MovingEffectR42;
typedef struct Game1944C0DrawParams {
    s16 x, y, z;
    s16 scaleX, scaleY;
    u8 padA[3];
    u8 flags;
} Game1944C0DrawParams;
typedef struct Game1944C0View {
    u8 pad000[0x380];
    f32 yaw;
    u8 pad384[4];
    f32 pitch;
    u8 pad38C[0x614];
} Game1944C0View;
void *func_15168118(void *gdl, Game1944C0MovingEffectR42 *arg1, s16 arg2) {
    u32 texture;
    Game1944C0DrawParams params;
    s32 scale;
    f32 angle;
    u8 changed;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 envRed;
    s32 envGreen;
    s32 envBlue;
    s32 cycle;
    s32 base;
    Game1944C0View *view;

    params.flags = 0;
    // RULE-EXCEPTION: compiler-deleted tests (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here, so
    // their wording and position are a guess; other second tests against 0x10000000 (on gdl, arg1 or data) also score 0.
    // Without the first, gdl loses $s1 at 0x1516811C sw $s1,0x38($sp) (score 2553); without the second, 0x1516813C
    // lui $v1,0x1000 leaves the entry block for the compare it feeds at 0x15168190 (score 535)
    if (gdl != NULL) {
    }
    if (arg1->data->texture < 0x10000000U) {
    }
    if (arg1->flags & 4) {
        params.flags = 1;
    }
    if (arg1->flags & 8) {
        params.flags |= 2;
    }
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here, so its
    // wording and position are a guess; without it 0x15168140 addiu $t3,$zero,1 takes $t2 and the later temporaries are
    // numbered one lower (score 745), as with the empty test in func_15167C58
    if (arg1->data->type == 5 || arg1->data->type == 3) {
    }
    {
        u32 table;

        changed = 1;
        table = arg1->data->texture;
        if (table < 0x10000000U) {
            texture = table;
        } else {
            texture = ((u32 *)table)[arg1->frame >> 8];
        }
        gdl = (void *)func_15142E24((s32)gdl, arg1->data, arg1->frame << 8, 2, 0x100, 0x100, texture, 5, (s32)&params, &changed, 3);
    }
    params.x = arg1->x;
    params.y = arg1->y;
    params.z = arg1->z;
    scale = arg1->scaleX;
    if (scale < 0) {
        angle = fabsf(((Game1944C0View *)D_800DBFF0)[arg2].yaw + (arg1->unk18 & 0xFF) * 1.40625f);
        while (angle >= 360.0f) {
            angle -= 360.0f;
        }
        if (angle >= 180.0f) {
            angle -= 180.0f;
        }
        if (angle >= 90.0f) {
            angle = 180.0f - angle;
        }
        scale = scale * angle * -0.011111111f;
        if (scale < 0x400) {
            scale = 0x400;
        }
    }
    params.scaleX = scale;
    scale = arg1->scaleY;
    if (scale < 0) {
        // RULE-EXCEPTION: compiler-deleted initialiser; it numbers `clamped` before `base`, so clamped takes $v0 and base $a0
        // (0x15168328 bgez $a0; 0x15168338 or $v0,$a0,$zero) and arg2 takes $a2 (0x151681E4); without it the score is 75
        s32 clamped = 0;

        view = &((Game1944C0View *)D_800DBFF0)[arg2];
        base = arg1->scaleX;
        clamped = (base < 0) ? 0 : base;
        scale = fabsf(view->pitch) * (clamped + scale) * 0.011111111f - scale;
    }
    params.scaleY = scale;
    if (arg1->flags & 0x100) {
        u8 mode;
        u8 kind;

        // Low half of unk14, paired with the high half below. The store to a u8 makes the mask redundant and the compiler
        // deletes it, but it takes a temporary: without it 0x151683A4 and $t1,$v0,$at takes $t9 (score 385)
        mode = arg1->unk14 & 0xFFFF;
        kind = (arg1->unk14 & 0xFFFF0000) >> 16;
        gdl = func_15142B7C(gdl, G_ZBUFFER | G_SHADE, 0);
        gdl = func_1513F4E4(gdl, kind, &changed);
        cycle = (arg1->flags & 0x200) ? G_CYC_2CYCLE : 0;
        gdl = func_15142FBC(gdl, cycle | D_800D2C9C | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE, D_800A4AC8[mode].word0 | D_800A4AC8[mode].word1 | 4, &changed);
    } else {
        s32 type;

        type = arg1->data->type;
        if (type != 5) {
            gdl = func_1513F4E4(gdl, 13, &changed);
            gdl = func_15142FBC(gdl, D_800D2C9C | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                D_800A4AC8[3].word0 | D_800A4AC8[3].word1 | 4, &changed);
        } else if (type == 3) {
            gdl = func_1513F4E4(gdl, 14, &changed);
            gdl = func_15142FBC(gdl, D_800D2C9C | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                D_800A4AC8[3].word0 | D_800A4AC8[3].word1 | 4, &changed);
        } else if (arg1->flags & 0x10) {
            gdl = func_1513F4E4(gdl, 13, &changed);
            gdl = func_15142FBC(gdl, D_800D2C9C | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                D_800A4AC8[18].word0 | D_800A4AC8[18].word1 | 4, &changed);
        } else {
            gdl = func_1513F4E4(gdl, 15, &changed);
            gdl = func_15142FBC(gdl, G_CYC_2CYCLE | D_800D2C9C | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_NOISE,
                                D_800A4AC8[17].word0 | D_800A4AC8[17].word1 | 4, &changed);
        }
    }
    red = arg1->red;
    green = arg1->green;
    blue = arg1->blue;
    alpha = arg1->alpha;
    gdl = func_15142CF0(gdl, 1, 0, red, green, blue, alpha, &changed);
    if (arg1->flags & 1) {
        envRed = arg1->env0;
        envGreen = arg1->env1;
        envBlue = arg1->env2;
    } else if ((u8 *)arg1->data == D_800907FC) {
        envRed = 0x80;
        envGreen = 0x80;
        envBlue = 0xFF;
    } else if ((u8 *)arg1->data == D_8009053C) {
        envRed = 0xFF;
        envGreen = 0xFF;
        envBlue = 0xFF;
    } else {
        envRed = 0;
        envGreen = 0;
        envBlue = 0;
    }
    return func_15095760(func_15142C10(gdl, envRed, envGreen, envBlue, 0, &changed), &params.x);
}
extern u8 *D_8008CA4C[];

void func_1516865C(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    u8 *cursor;
    u8 **table;
    s32 index;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
    s16 temp;

    table = D_8008CA4C;
    value0 = 0x2000;
    value2 = (s16)((*(u16 *)(table[arg0[0xA0]] + 8) + 0x100) << 5);
    value1 = 0x2000;
    value3 = (s16)((*(u16 *)(table[arg0[0xA0]] + 6) + 0x100) << 5);
    index = 0;
    cursor = arg0;
    do {
        index++;
        cursor += 0x40;
        *(s16 *)(cursor - 0x2A) = 0;
        cursor[-0x24] = arg1;
        cursor[-0x23] = arg2;
        cursor[-0x22] = arg3;
        cursor[-0x21] = arg4;
        *(s16 *)(cursor - 0x1A) = 0;
        cursor[-0x14] = arg1;
        cursor[-0x13] = arg2;
        cursor[-0x12] = arg3;
        cursor[-0x11] = arg4;
        *(s16 *)(cursor - 0xA) = 0;
        cursor[-4] = arg1;
        cursor[-3] = arg2;
        cursor[-2] = arg3;
        cursor[-1] = arg4;
        *(s16 *)(cursor - 0x3A) = 0;
        cursor[-0x34] = arg1;
        cursor[-0x33] = arg2;
        cursor[-0x32] = arg3;
        cursor[-0x31] = arg4;
    } while (index != 2);
    if (*(u16 *)(arg0 + 0x98) & 0x80) {
        value2 = 0x2000;
        value0 = (s16)((*(u16 *)(table[arg0[0xA0]] + 8) + 0x100) << 5);
    }
    if (*(u16 *)(arg0 + 0x98) & 0x100) {
        value3 = 0x2000;
        value1 = (s16)((*(u16 *)(table[arg0[0xA0]] + 6) + 0x100) << 5);
    }
    *(s16 *)(arg0 + 0x68) = value1;
    *(s16 *)(arg0 + 0x7A) = value0;
    *(s16 *)(arg0 + 0x78) = value3;
    temp = *(s16 *)(arg0 + 0x68);
    *(s16 *)(arg0 + 0x28) = temp;
    *(s16 *)(arg0 + 0x58) = temp;
    *(s16 *)(arg0 + 0x18) = temp;
    *(s16 *)(arg0 + 0x5A) = value2;
    *(s16 *)(arg0 + 0x88) = 0;
    temp = *(s16 *)(arg0 + 0x7A);
    *(s16 *)(arg0 + 0x3A) = temp;
    *(s16 *)(arg0 + 0x6A) = temp;
    *(s16 *)(arg0 + 0x2A) = temp;
    *(s16 *)(arg0 + 0x9C) = 0;
    *(s16 *)(arg0 + 0x9E) = 0;
    temp = *(s16 *)(arg0 + 0x78);
    *(s16 *)(arg0 + 0x38) = temp;
    *(s16 *)(arg0 + 0x48) = temp;
    *(s16 *)(arg0 + 8) = temp;
    temp = *(s16 *)(arg0 + 0x5A);
    *(s16 *)(arg0 + 0x1A) = temp;
    *(s16 *)(arg0 + 0x4A) = temp;
    *(s16 *)(arg0 + 0xA) = temp;
}
typedef struct Game1944C0EffectB8 {
    u8 pad0[0x10];
    u8 payload[0xA8];
} Game1944C0EffectB8;

Game1944C0EffectB8 *func_15168800(void *arg0, u8 arg1, s32 arg2) {
    Game1944C0EffectB8 *effect;
    Game1944C0EffectB8 *sp24;

    effect = func_15167A68(0xE, arg2, sizeof(*effect), 1, arg1, 1);
    if (effect == 0) {
        return 0;
    }
    sp24 = effect;
    func_10023A10(arg0, effect->payload, sizeof(effect->payload));
    return sp24;
}
typedef struct Game168870State {
    u8 pad00[0x98];
    s16 progress;
    s16 speed;
    u8 pad9C[0xC];
    u16 flags;
    u8 padAA[6];
    u8 descriptor;
    u8 padB1;
    s8 callback;
} Game168870State;

typedef void (*Game168870Callback)(void);
extern Game168870Callback D_8008C9C8[];
extern u8 *D_8008CA4C[];
extern s32 D_800BE9E4;

void func_15168870(Game168870State *arg0) {
    s32 speed;
    s32 maximum;
    s32 flags;
    Game168870Callback callback;

    speed = arg0->speed;
    if (speed != 0) {
        flags = D_8008CA4C[arg0->descriptor][4];
        maximum = (flags << 8) - 1;
        arg0->progress = arg0->progress + speed * D_800BE9E4;
        if (maximum < arg0->progress) {
            if (arg0->flags & 0x40) {
                arg0->progress = maximum - (arg0->progress % maximum);
                arg0->speed = -speed;
            } else if (arg0->flags & 4) {
                arg0->progress = -1;
            } else {
                do {
                    arg0->progress = arg0->progress - maximum;
                } while (maximum < arg0->progress);
            }
        } else if (arg0->progress < 0) {
            if (arg0->flags & 0x40) {
                arg0->progress = -arg0->progress % maximum;
                arg0->speed = -speed;
            } else if (arg0->flags & 4) {
                arg0->progress = -1;
            } else {
                do {
                    arg0->progress = arg0->progress + maximum;
                } while (arg0->progress < 0);
            }
        }
    }
    if (arg0->callback != -1) {
        callback = D_8008C9C8[arg0->callback];
        if (callback != 0) {
            callback();
        }
    }
    if (arg0->progress == -1) {
        func_1516972C((u8 *)arg0);
    }
}
void func_15168A2C(void *arg0) {
    func_15168B10(arg0, 0);
}
void func_15168A9C(void *arg0);

typedef struct Game1944C0Node {
    u8 field_0;
    u8 field_1;
    u8 pad_2[2];
    struct Game1944C0Node *field_4;
    struct Game1944C0Node *field_8;
} Game1944C0Node;

extern Game1944C0Node *D_800DCE50[][104];

void func_15168A4C(void *arg0, s32 arg1) {
    Game1944C0Node **temp_v1;
    Game1944C0Node *node;
    s32 group;

    node = arg0;
    group = node->field_1;
    temp_v1 = &D_800DCE50[group][arg1];
    node->field_8 = *temp_v1;
    if (node->field_8 != 0) {
        node->field_8->field_4 = node;
    }
    node->field_0 = arg1;
    node->field_4 = 0;
    *temp_v1 = node;
}
void func_15168A9C(void *arg0) {
    u8 row;
    u8 column;
    Game1944C0Node **head;
    Game1944C0Node *next;
    Game1944C0Node *node;

    node = arg0;
    row = node->field_1;
    column = node->field_0;
    head = &D_800DCE50[row][column];
    if (node == *head) {
        *head = node->field_8;
    }
    next = node->field_8;
    if (next != 0) {
        next->field_4 = node->field_4;
    }
    next = node->field_4;
    if (next != 0) {
        next->field_8 = node->field_8;
    }
}
void func_15168B10(void *arg0, s32 arg1) {
    func_15168A9C(arg0);
    func_15168A4C(arg0, arg1);
}
typedef struct Local15168B44 { u8 pad0[0x14]; s32 unk14; u8 pad18[0x20]; s16 unk38; u8 pad3A[5]; u8 unk3F; } Local15168B44;

void func_15168B44(void *arg0)
{
  Local15168B44 *a;
  s32 v1;
  s32 new_var2;
  u16 t6;
  u16 hi;
  u8 a2;
  s32 new_var;
  s32 c0;
  s32 z0;
  s32 z1;
  s32 z2;
  s32 t9;
  s32 z3;
  s32 z4;
  s32 z5;
  s32 keep;
  a = arg0;
  hi = 0x1E;
  v1 = a->unk14;
  new_var2 = v1;
  t6 = ((u16) new_var2) ^ 0;
  new_var = t6 - (1 & 0xFFFFFFFFu);
  if (t6 != 0)
  {
    c0 = v1;
    z0 = 0;
    z1 = 0;
    z2 = 0;
    z3 = 0;
    z4 = 0;
    z5 = 0;
    keep = new_var & 0xFFFF;
    new_var = keep * 0;
    if (a)
    {
    }
    hi++;
    hi--;
    t9 = (v1 & 0xFFFF0000) | new_var;
    v1 = 0;
    a->unk14 = t9;
    a->unk38 = hi;
    if (keep)
    {
      ;
    }
    *((s32 *) (((s8 *) arg0) + 0x14)) = ((t9 | keep) | (((((((c0 * 0) | (z0 * 0)) | (z1 * 0)) | (z2 * 0)) | (z3 * 0)) | (z4 * 0)) | (z4 = z5 * 0))) & 0xFFFFFFFFu;
    return;
  }
  hi = (u16) (v1 >> 16);
  v1 = a->unk3F;
  if (0)
  {
  }
  a2 = v1;
  if (hi < a2)
  {
    a->unk3F = a2 - hi;
    if (1)
    {
    }
    a->unk38 = 0x1E;
  }
  else
  {
    a2 = 0;
    a->unk38 = (a2, 0);
  }
}
typedef void (*Game1944C0Callback)(void);
extern Game1944C0Callback D_8008CA20[];

void func_15168BAC(void *arg0) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0xE4);
    if (temp_v0 != 0) {
        D_8008CA20[temp_v0]();
    }
}
typedef struct Game1944C0State {
    u8 pad0[0x40];
    void *active_effect;
} Game1944C0State;

typedef struct Game1944C0Effect {
    u8 pad0[0x90];
    u8 payload[0x60];
} Game1944C0Effect;

void func_10023A10(void *, void *, s32);

void func_15168BE4(Game1944C0State *arg0, u8 arg1, s32 arg2) {
    Game1944C0Effect *effect;

    if (arg0->active_effect != 0) {
        effect = func_15167A68(0x10, arg2, 0xF0, 1, arg1, 1);
        if (effect != 0) {
            func_10023A10(arg0, effect->payload, sizeof(effect->payload));
        }
    }
}
typedef struct Game1944C0Command {
    u32 w0, w1;
} Game1944C0Command;
typedef struct Game1944C0RenderState {
    u8 pad00[0x10];
    u8 matrices[2][0x40];
    f32 values90[3];
    f32 field9C, fieldA0, fieldA4;
    u8 padA8[0x18];
    f32 valuesC0[3];
    u8 padCC[4];
    s32 displayList;
    u8 padD4[0x11];
    u8 alpha, tile;
    u8 padE7[5];
    u8 kind, mode;
} Game1944C0RenderState;
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern s16 D_800DD1C0, D_800DD1C2, D_800DD1C4, D_800DD1C6;
extern u8 D_800BE9C0;

void *func_15168C4C(Game1944C0Command *arg0, Game1944C0RenderState *arg1, s32 arg2) {
    Game1944C0Command *result;
    s32 texture;
    u8 loaded;

    func_15043D90((s32)arg1->matrices[D_800BE9C0], arg1->field9C, arg1->fieldA0, arg1->fieldA4,
                   arg1->valuesC0[0], arg1->valuesC0[1], arg1->valuesC0[2],
                   arg1->values90[0], arg1->values90[1], arg1->values90[2]);
    { Game1944C0Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1944C0Command *command = arg0++; command->w0 = 0xFA000000; command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(arg1->alpha, 0, 8); }
    D_800DD1C6 = arg1->alpha;
    D_800DD1C4 = 0;
    D_800DD1C2 = D_800DD1C4;
    D_800DD1C0 = D_800DD1C2;
    { Game1944C0Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = 0; }
    { Game1944C0Command *command = arg0++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(2, 12, 12) | _SHIFTL(arg1->tile, 0, 12); command->w1 = 0x7E0FE; }
    switch (arg1->kind) {
    case 1: texture = 0x552230; break;
    case 2: texture = 0x504A50; break;
    }
    loaded = 0;
    result = func_15142FBC(arg0, 0x8ACA0, texture, &loaded);
    arg0 = result;
    if (arg1->mode == 1) {
        { Game1944C0Command *command = arg0++; command->w0 = 0xFC123824; command->w1 = 0xFF73FFFF; }
    }
    { Game1944C0Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)arg1->matrices[D_800BE9C0]; }
    { Game1944C0Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = arg1->displayList; }
    return arg0;
}
void func_15168E34(s32 *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = *arg0;
    if (!(temp_v0 & 0x0F000000)) {
        *arg0 = temp_v0 + arg1;
    }
}
void func_15168E54(s8 *arg0, s32 arg1) {
    s32 i;
    s8 *p;

    for (i = 0; arg0[i << 3] != -0x21; i++) {
        p = arg0 + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && (*(u8 *)(p + 3) == 0xE))) {
            func_15168E34((s32 *)(p + 4), arg1);
        }
    }
}
void func_15168F08(s8 *arg0, s32 arg1) {
    s32 i;
    s8 *p;

    for (i = 0; arg0[i << 3] != -0x21; i++) {
        p = arg0 + (i << 3);
        if ((*p == 1) || ((*p == -0x24) && (*(u8 *)(p + 3) == 0xE))) {
            *(s32 *)(p + 4) &= 0xFFFFFF;
            *(s32 *)(p + 4) += arg1;
        }
    }
}
void func_15168F84(s32 arg0, s32 *arg1, s32 *arg2) {
    if (arg0 == 0) {
        *arg1 = 1;
        *arg2 = 0x41;
        return;
    }
    if (arg0 == 1) {
        *arg1 = 0x42;
        *arg2 = 0x4F;
        return;
    }
    if (arg0 == 2) {
        *arg1 = 0x50;
        *arg2 = 0x58;
        return;
    }
    if (arg0 == 3) {
        *arg1 = 0x59;
        *arg2 = 0x5C;
        return;
    }
    if (arg0 == 5) {
        *arg1 = 0x61;
        *arg2 = 0x63;
        return;
    }
    if (arg0 == 6) {
        *arg1 = 0x64;
        *arg2 = 0x65;
        return;
    }
    *arg1 = 0x5D;
    *arg2 = 0x60;
}
void func_15169070(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

void func_15169040(s32 arg0, u8 arg1) {
    func_15169070(0, 0x68, arg0, arg1);
}
typedef struct Game1944C0TraversalEntry {
    u8 pad0[0x1C];
    void (*callback)(Game1944C0Node *, s8 *, u8);
    u8 pad20[0x14];
} Game1944C0TraversalEntry;

void func_1516968C(void *, u8 *, u8);
void func_15143D18(s32 *, s32 *, s32, s32);

void func_15169070(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    s32 row;
    s32 column;

    func_15143D18(&arg0, &arg1, 2, 104);
    for (column = arg0; column < arg1; column++) {
        Game1944C0Node *node;

        for (row = 0; row < 2; row++) {
            if (((Game1944C0TraversalEntry *)&D_8008B4A8)[column].callback != 0) {
                node = D_800DCE50[row][column];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, (u8 *)arg2, arg3);
                    ((Game1944C0TraversalEntry *)&D_8008B4A8)[column].callback(node, (s8 *)arg2, arg3);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            } else {
                node = D_800DCE50[row][column];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, (u8 *)arg2, arg3);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            }
        }
    }
}

void func_1516968C(void *, u8 *, u8);


void func_15169260(s32 *arg0, s32 arg1, u8 *arg2, u8 arg3) {
    s32 row;
    s32 i;
    Game1944C0Node *node;

    for (i = 0; i < arg1; i++) {
        for (row = 0; row < 2; row++) {
            if (((Game1944C0TraversalEntry *)&D_8008B4A8)[arg0[i]].callback != 0) {
                node = D_800DCE50[row][arg0[i]];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, arg2, arg3);
                    ((Game1944C0TraversalEntry *)&D_8008B4A8)[arg0[i]].callback(node, (s8 *)arg2, arg3);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            } else {
                node = D_800DCE50[row][arg0[i]];
                D_800DD190++;
                while (node != 0) {
                    D_800DD198[D_800DD190] = ((Game1944C0ProcessNode *)node)->next;
                    func_1516968C(node, arg2, arg3);
                    node = D_800DD198[D_800DD190];
                }
                D_800DD190--;
            }
        }
    }
}

void func_1516944C(s32 arg0, s8 *arg1, u8 arg2) {
    Game1944C0Node *node;
    s32 row;

    if (arg0 >= 0x68) {
        arg0 = 0x67;
    }
    for (row = 0; row < 2; row++) {
        if (((Game1944C0TraversalEntry *)&D_8008B4A8)[arg0].callback != 0) {
            node = D_800DCE50[row][arg0];
            D_800DD190++;
            while (node != 0) {
                D_800DD198[D_800DD190] = node->field_8;
                func_1516968C(node, (u8 *)arg1, arg2);
                ((Game1944C0TraversalEntry *)&D_8008B4A8)[arg0].callback(node, arg1, arg2);
                node = D_800DD198[D_800DD190];
            }
            D_800DD190--;
        } else {
            node = D_800DCE50[row][arg0];
            D_800DD190++;
            while (node != 0) {
                D_800DD198[D_800DD190] = node->field_8;
                func_1516968C(node, (u8 *)arg1, arg2);
                node = D_800DD198[D_800DD190];
            }
            D_800DD190--;
        }
    }
}
void func_151695F0(void *arg0, u8 arg1) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = arg0;
    descriptor.kind = *(u8 *)((u8 *)arg0 + 0x3B);
    func_15169040((s32) &descriptor, arg1);
}
/* Call context: func_1516944C: unique active project prototype */
void func_1516944C(s32, s8 *, u8);

void func_1516962C(s32 arg0, void *arg1, u8 arg2) {
    struct { void *object; u8 kind; } descriptor;

    descriptor.object = arg1;
    descriptor.kind = *(u8 *)((u8 *)arg1 + 0x3B);
    func_1516944C(arg0, (s8 *) &descriptor, arg2);
}
extern u8 D_800D2DAB;

s32 func_15169668(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800D2DAB = 1;
    return arg0;
}
void func_1516968C(void *arg0, u8 *arg1, u8 arg2) {
    if (((arg2 == 0xF) || (arg2 == 0x10)) &&
        (*arg1 == *(u8 *)((u8 *)arg0 + 0xC))) {
        func_1516972C(arg0);
    }
}
extern s8 D_800DD190;
extern Game1944C0Node *D_800DD198[];
void func_151696DC(struct102 *arg0) {
    s32 i;

    for (i = 0; i < D_800DD190; i = (s8)(i + 1)) {
        if (arg0 == ((void **)D_800DD198)[i]) {
            ((void **)D_800DD198)[i] = (void *)arg0->unk8;
        }
    }
}
typedef struct Game1944C0DestroyRecord {
    Game1944C0DestroyCallback callback;
    u8 pad4[0x30];
} Game1944C0DestroyRecord;

extern Game1944C0DestroyRecord D_8008B4D0[];
extern Game1944C0DestroyRecord D_8008B4D4[];
void func_151696DC(struct102 *);

void func_1516972C(void *arg0) {
    Game1944C0DestroyCallback callback;
    u8 type;

    func_151696DC(arg0);
    type = *(u8 *)arg0;
    if (type >= 2) {
        callback = D_8008B4D0[type].callback;
        if (callback != 0) {
            callback(arg0);
            return;
        }
        func_15169804(arg0);
    }
}

void func_1516979C(void *arg0) {
    Game1944C0DestroyCallback callback;

    func_151696DC(arg0);
    callback = D_8008B4D4[*(u8 *)arg0].callback;
    if (callback != 0) {
        callback(arg0);
        return;
    }
    func_15169824(arg0);
}
void func_15169804(void *arg0) {
    func_15168B10(arg0, 1);
}
void func_15168A9C(void *arg0);
void func_10004074(void *arg0);

void func_15169824(void *arg0) {
    func_15168A9C(arg0);
    func_10004074(arg0);
}
/* Call context: func_1516972C: unique active declaration in the allowed source */

void func_15169850(void *arg0, u8 arg1, s32 *arg2, u8 *arg3, u8 *arg4) {
    if (arg1 == 0) {
        if ((*(s32 *)((u8 *)arg0 + 0) == *arg2) || (*(u8 *)((u8 *)arg0 + 4) == *arg3)) {
            func_1516972C(arg4);
        }
    } else if (arg1 == 0x2D) {
        s32 temp_v1 = *(s32 *)((u8 *)arg0 + 0);

        if (temp_v1 == *arg2) {
            *arg2 = *(s32 *)((u8 *)arg0 + 4);
            *arg3 = *(u8 *)((u8 *)arg0 + 9);
        } else if (*(s32 *)((u8 *)arg0 + 4) == *arg2) {
            *arg2 = temp_v1;
            *arg3 = *(u8 *)((u8 *)arg0 + 8);
        }
    }
}

/*
 * This unit's complete .data section, 0x8008B480-0x8008CB70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * The class table holds one 0x34-byte record per object type, with the callbacks and
 * display lists of many units. Other units read D_8008CA20, D_8008CA4C and words
 * inside D_8008CA4C and keep their extern.
 */
void func_15167C58(s32, Game1944C0RenderInput *, s32);
struct Game1944C0MovingEffectR42;
struct Game182140Sprite;
void *func_15168118(void *, struct Game1944C0MovingEffectR42 *, s16);
/* Draw callbacks of other units: game_functions.h has no Gfx type. */
Gfx *func_150C56A4(Gfx *, void *, s16);
Gfx *func_150C8DB8(Gfx *, void *, s16);
Gfx *func_150E28DC(Gfx *, struct Game10EF60Effect *, s16);
Gfx *func_151067B8(Gfx *, u8 *, s16);
Gfx *func_1513CBF0(Gfx *, struct Game169510DrawOwner *, s16);
Gfx *func_1513DB00(Gfx *, struct Game169510Effect *, s16);
Gfx *func_15154D80(Gfx *, struct Game182140Sprite *, s16);
Gfx *func_15155CFC(Gfx *, struct Game182C30Effect *, s16);
Gfx *func_15157420(Gfx *, struct Game1844C0RenderActor *, s16);
Gfx *func_15166268(Gfx *, u8 *, s32);
Gfx *func_15169A48(Gfx *, struct Game196DB0RenderEffect *, s32);
Gfx *func_151720C4(Gfx *, struct Game19F150Object *, s32);
Gfx *func_151A7D6C(Gfx *, struct Game1D4E00Bolt *, s16);
Gfx *func_151AD92C(Gfx *, struct Game1D9F10Line *, s32);
Gfx *func_151B32C8(Gfx *, struct HoltenRopeEffect *, s16);
extern Gfx D_800873D0[], D_80087408[], D_80088768[], D_80088790[], D_80088828[], D_80088848[],
       D_800889E0[], D_80088BE0[], D_80088C00[], D_800890C0[], D_80089700[], D_80089730[],
       D_80089BC0[], D_80089C08[], D_80089EB8[], D_80089ED8[], D_8008A1D0[], D_8008A1F0[],
       D_8008A470[], D_8008A498[], D_8008AC70[], D_8008AC98[], D_8008AD30[], D_8008AD40[],
       D_8008AD60[], D_8008AD80[], D_8008ADD0[], D_8008ADF0[], D_8008B050[], D_8008B068[],
       D_8008B3A0[], D_8008B440[], D_8008CB70[], D_8008CB90[], D_8008CC30[], D_8008CC58[],
       D_8008CE20[], D_8008CE40[], D_8008D4F0[], D_8008D520[], D_8008F910[], D_8008F930[],
       D_8008FB18[], D_8008FB40[];
extern u8 D_80090388[], D_800903C8[], D_800903D4[], D_80090420[], D_8009042C[], D_80090438[],
       D_80090444[], D_80090450[], D_8009045C[], D_80090468[], D_80090474[], D_80090494[],
       D_800904B4[], D_800904C0[], D_800904CC[], D_800904D8[], D_800904E4[], D_800904F0[],
       D_800904FC[], D_80090508[], D_80090514[], D_80090520[], D_8009052C[], D_8009053C[],
       D_800905A8[], D_800905B4[], D_800905C0[], D_800905CC[], D_800905D8[], D_800905E4[],
       D_800905F0[], D_80090600[], D_80090634[], D_80090660[], D_8009066C[], D_80090678[],
       D_80090684[], D_80090690[], D_800906C4[], D_800906F8[], D_80090704[], D_80090710[],
       D_80090730[], D_8009075C[], D_8009077C[], D_8009078C[], D_80090798[], D_800907EC[],
       D_800907FC[], D_8009080C[], D_80091834[], D_8009184C[], D_80091858[], D_80091864[],
       D_80091870[], D_8009187C[], D_80091888[], D_80091894[], D_800918A0[], D_800918AC[],
       D_800918B8[], D_800918C4[], D_800918D0[];

Gfx D_8008B480[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LIGHTING | G_LOD),
    gsSPEndDisplayList(),
};

Gfx D_8008B498[] = {
    gsSPMatrix(D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPEndDisplayList(),
};

Game1944C0Class D_8008B4A8[104] = {
    /* 0 */ {
        (Game1944C0NodeCallback)func_15169824, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 1 */ {
        (Game1944C0NodeCallback)func_15168A2C, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 2 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 3 */ {
        (Game1944C0NodeCallback)func_15167B44, NULL, (Game1944C0DrawCallback)func_15167C58, NULL,
        D_800873D0, NULL, NULL, NULL, NULL, D_80087408, NULL, NULL, 1,
    },
    /* 4 */ {
        (Game1944C0NodeCallback)func_15166204, NULL, (Game1944C0DrawCallback)func_15166268, NULL,
        D_8008B3A0, (Game1944C0PreCallback)func_151668B8, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 5 */ {
        (Game1944C0NodeCallback)func_15167E0C, NULL, (Game1944C0DrawCallback)func_15168118, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, D_80087408, NULL, NULL,
        1,
    },
    /* 6 */ {
        (Game1944C0NodeCallback)func_15187978, NULL, (Game1944C0DrawCallback)func_15187A98, NULL,
        D_8008D4F0, NULL, NULL, NULL, NULL, D_8008D520, NULL, NULL, 1,
    },
    /* 7 */ {
        (Game1944C0NodeCallback)func_151B9CB0, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, 0,
    },
    /* 8 */ {
        (Game1944C0NodeCallback)func_1517A1EC, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE20, (Game1944C0PreCallback)func_1517A958, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 9 */ {
        (Game1944C0NodeCallback)func_1517A84C, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE20, (Game1944C0PreCallback)func_1517A958, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 10 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 11 */ {
        (Game1944C0NodeCallback)func_150E1D14, NULL, (Game1944C0DrawCallback)func_150E28DC, NULL,
        D_800889E0, NULL, NULL, func_150E2FC0, (Game1944C0PostCallback)func_150E2F90, NULL, NULL,
        NULL, 1,
    },
    /* 12 */ {
        (Game1944C0NodeCallback)func_1517A1EC, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE40, (Game1944C0PreCallback)func_1517A958, NULL, NULL,
        (Game1944C0PostCallback)func_1517AB7C, D_80087408, NULL, NULL, 1,
    },
    /* 13 */ {
        (Game1944C0NodeCallback)func_15166B50, NULL, (Game1944C0DrawCallback)func_15166D68, NULL,
        D_8008B440, (Game1944C0PreCallback)func_15166F6C, NULL, NULL,
        (Game1944C0PostCallback)func_15166FD8, NULL, NULL, NULL, 1,
    },
    /* 14 */ {
        (Game1944C0NodeCallback)func_15168870, NULL, (Game1944C0DrawCallback)func_150A6860, NULL,
        D_8008B480, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 15 */ {
        (Game1944C0NodeCallback)func_15171FC0, NULL, (Game1944C0DrawCallback)func_151720C4, NULL,
        D_8008CC30, NULL, NULL, NULL, NULL, D_8008CC58, NULL, NULL, 0,
    },
    /* 16 */ {
        (Game1944C0NodeCallback)func_15168BAC, NULL, (Game1944C0DrawCallback)func_15168C4C, NULL,
        NULL, NULL, NULL, NULL, NULL, D_8008B498, NULL, NULL, 0,
    },
    /* 17 */ {
        (Game1944C0NodeCallback)func_1516DB90, NULL, NULL, NULL, NULL, NULL, func_1516D400, NULL,
        NULL, NULL, NULL, NULL, 0,
    },
    /* 18 */ {
        (Game1944C0NodeCallback)func_1516D678, NULL, (Game1944C0DrawCallback)func_1516D738, NULL,
        D_8008CB70, NULL, NULL, NULL, NULL, D_8008CB90, NULL, NULL, 1,
    },
    /* 19 */ {
        (Game1944C0NodeCallback)func_1517685C, NULL, (Game1944C0DrawCallback)func_151770C8, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 20 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 21 */ {
        (Game1944C0NodeCallback)func_15176B84, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 22 */ {
        (Game1944C0NodeCallback)func_15176B84, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 23 */ {
        (Game1944C0NodeCallback)func_15176B84, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 0,
    },
    /* 24 */ {
        (Game1944C0NodeCallback)func_15176B84, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 25 */ {
        (Game1944C0NodeCallback)func_151321D0, NULL, (Game1944C0DrawCallback)func_15132B80,
        (Game1944C0NodeCallback)func_15132A88, NULL, NULL, NULL, func_15133588, NULL, NULL,
        (Game1944C0DestroyCallback)func_151323AC, (Game1944C0DestroyCallback)func_151323F8, 1,
    },
    /* 26 */ {
        (Game1944C0NodeCallback)func_15189A00, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 27 */ {
        (Game1944C0NodeCallback)func_1513C060, NULL, (Game1944C0DrawCallback)func_1513CBF0, NULL,
        D_80089EB8, NULL, NULL, (Game1944C0EventCallback)func_1513CF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513C9B0, (Game1944C0DestroyCallback)func_1513C9FC, 1,
    },
    /* 28 */ {
        (Game1944C0NodeCallback)func_1513CFE4, NULL, (Game1944C0DrawCallback)func_1513DB00, NULL,
        D_80089EB8, func_151406AC, NULL, (Game1944C0EventCallback)func_1513DF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513CB58, (Game1944C0DestroyCallback)func_1513CBA4, 1,
    },
    /* 29 */ {
        (Game1944C0NodeCallback)func_1518AA10, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 30 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 31 */ {
        (Game1944C0NodeCallback)func_1518BD60, NULL, NULL, NULL, NULL, NULL, NULL, func_1518C850,
        NULL, NULL, NULL, NULL, -1,
    },
    /* 32 */ {
        (Game1944C0NodeCallback)func_15190898, NULL, NULL, NULL, NULL, NULL, NULL, func_15191980,
        NULL, NULL, (Game1944C0DestroyCallback)func_15190840,
        (Game1944C0DestroyCallback)func_1519086C, -1,
    },
    /* 33 */ {
        (Game1944C0NodeCallback)func_1518D6E0, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_1518F49C, NULL, NULL,
        (Game1944C0DestroyCallback)func_1518E4CC, (Game1944C0DestroyCallback)func_1518E4F8, 0,
    },
    /* 34 */ {
        (Game1944C0NodeCallback)func_15147740, NULL, (Game1944C0DrawCallback)func_15147C4C, NULL,
        D_8008A1D0, NULL, NULL, (Game1944C0EventCallback)func_15147D1C, NULL, D_8008A1F0,
        (Game1944C0DestroyCallback)func_151479E0, (Game1944C0DestroyCallback)func_15147A30, 1,
    },
    /* 35 */ {
        (Game1944C0NodeCallback)func_15149264, NULL, (Game1944C0DrawCallback)func_15149490, NULL,
        D_8008A470, NULL, NULL, func_15149434, NULL, D_8008A498,
        (Game1944C0DestroyCallback)func_15149394, (Game1944C0DestroyCallback)func_151493E4, 1,
    },
    /* 36 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 37 */ {
        (Game1944C0NodeCallback)func_150C0C38, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_150C09B0, NULL, NULL,
        (Game1944C0DestroyCallback)func_150C09F0, (Game1944C0DestroyCallback)func_150C0A1C, -1,
    },
    /* 38 */ {
        (Game1944C0NodeCallback)func_1519EA04, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 39 */ {
        (Game1944C0NodeCallback)func_150E3738, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 40 */ {
        (Game1944C0NodeCallback)func_151342BC, NULL, (Game1944C0DrawCallback)func_151346D0, NULL,
        NULL, NULL, NULL, (Game1944C0EventCallback)func_151347CC, NULL, NULL,
        (Game1944C0DestroyCallback)func_1513472C, (Game1944C0DestroyCallback)func_1513477C, 0,
    },
    /* 41 */ {
        (Game1944C0NodeCallback)func_15134E48, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15135480, NULL, NULL,
        (Game1944C0DestroyCallback)func_1513532C, (Game1944C0DestroyCallback)func_151353A8, -1,
    },
    /* 42 */ {
        (Game1944C0NodeCallback)func_151349D0, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15134C98, NULL, NULL, NULL, NULL, -1,
    },
    /* 43 */ {
        (Game1944C0NodeCallback)func_151303EC, NULL, (Game1944C0DrawCallback)func_15130A9C, NULL,
        D_80089700, NULL, NULL, (Game1944C0EventCallback)func_15131C2C, NULL, D_80089730,
        (Game1944C0DestroyCallback)func_1513177C, (Game1944C0DestroyCallback)func_151317C8, 1,
    },
    /* 44 */ {
        (Game1944C0NodeCallback)func_151563B8, NULL, (Game1944C0DrawCallback)func_151564F8, NULL,
        D_8008AD40, NULL, NULL, NULL, NULL, NULL, (Game1944C0DestroyCallback)func_15156FB8,
        (Game1944C0DestroyCallback)func_15156FE4, 1,
    },
    /* 45 */ {
        (Game1944C0NodeCallback)func_151A7A90, NULL, (Game1944C0DrawCallback)func_151A7D6C, NULL,
        D_8008F910, NULL, NULL, (Game1944C0EventCallback)func_151A8A20, NULL, D_8008F930,
        (Game1944C0DestroyCallback)func_151A8584, (Game1944C0DestroyCallback)func_151A85D4, 1,
    },
    /* 46 */ {
        (Game1944C0NodeCallback)func_15158D2C, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15158FA4, NULL, NULL,
        (Game1944C0DestroyCallback)func_15158CD4, (Game1944C0DestroyCallback)func_15158D00, -1,
    },
    /* 47 */ {
        NULL, (Game1944C0NodeCallback)func_151AD174, (Game1944C0DrawCallback)func_151AD92C, NULL,
        NULL, NULL, NULL, func_151AE640, NULL, NULL, NULL, NULL, 1,
    },
    /* 48 */ {
        NULL, (Game1944C0NodeCallback)func_151ACB60, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_151ACB94, NULL, NULL, NULL, NULL, -1,
    },
    /* 49 */ {
        (Game1944C0NodeCallback)func_150C8A68, NULL, (Game1944C0DrawCallback)func_150C8DB8, NULL,
        D_80088828, NULL, NULL, NULL, NULL, D_80088848, NULL, NULL, 1,
    },
    /* 50 */ {
        (Game1944C0NodeCallback)func_1515BFA8, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_1515C0B8, NULL, NULL,
        (Game1944C0DestroyCallback)func_1515BF50, (Game1944C0DestroyCallback)func_1515BF7C, -1,
    },
    /* 51 */ {
        (Game1944C0NodeCallback)func_151B3184, NULL, (Game1944C0DrawCallback)func_151B32C8, NULL,
        D_8008FB18, NULL, NULL, (Game1944C0EventCallback)func_151B3A34, NULL, D_8008FB40,
        (Game1944C0DestroyCallback)func_151B4C6C, (Game1944C0DestroyCallback)func_151B4C98, 1,
    },
    /* 52 */ {
        (Game1944C0NodeCallback)func_1515FFEC, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_15160090, NULL, NULL, NULL, NULL, -1,
    },
    /* 53 */ {
        (Game1944C0NodeCallback)func_151603FC, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_151604A0, NULL, NULL,
        (Game1944C0DestroyCallback)func_15161804, (Game1944C0DestroyCallback)func_15161860, -1,
    },
    /* 54 */ {
        (Game1944C0NodeCallback)func_151572D0, NULL, (Game1944C0DrawCallback)func_15157420, NULL,
        D_8008AD60, NULL, NULL, (Game1944C0EventCallback)func_15157D88, NULL, D_8008AD80,
        (Game1944C0DestroyCallback)func_15157248, (Game1944C0DestroyCallback)func_1515728C, 1,
    },
    /* 55 */ {
        (Game1944C0NodeCallback)func_15158224, NULL, (Game1944C0DrawCallback)func_151582C8, NULL,
        D_8008ADD0, NULL, NULL, func_15158B3C, NULL, D_8008ADF0,
        (Game1944C0DestroyCallback)func_15158AA4, (Game1944C0DestroyCallback)func_15158AD0, 1,
    },
    /* 56 */ {
        (Game1944C0NodeCallback)func_1513B798, NULL, (Game1944C0DrawCallback)func_1513B83C, NULL,
        D_80089BC0, NULL, NULL, func_1513BA78, NULL, D_80089C08,
        (Game1944C0DestroyCallback)func_1513BA10, (Game1944C0DestroyCallback)func_1513BA44, 1,
    },
    /* 57 */ {
        (Game1944C0NodeCallback)func_1516489C, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        NULL, NULL, -1,
    },
    /* 58 */ {
        (Game1944C0NodeCallback)func_151787AC, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0DestroyCallback)func_15178DA4, (Game1944C0DestroyCallback)func_15178DA4, 0,
    },
    /* 59 */ {
        (Game1944C0NodeCallback)func_15167E0C, NULL, (Game1944C0DrawCallback)func_15178750, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 60 */ {
        (Game1944C0NodeCallback)func_151D275C, NULL, (Game1944C0DrawCallback)func_151D2830, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 0,
    },
    /* 61 */ {
        (Game1944C0NodeCallback)func_151D2C40, NULL, NULL, NULL, NULL, NULL, NULL, func_151D2E5C,
        NULL, NULL, (Game1944C0DestroyCallback)func_151D2DCC,
        (Game1944C0DestroyCallback)func_151D2E14, -1,
    },
    /* 62 */ {
        (Game1944C0NodeCallback)func_151D2F90, NULL, NULL, NULL, NULL, NULL, NULL, func_151D324C,
        NULL, NULL, (Game1944C0DestroyCallback)func_151D31F4,
        (Game1944C0DestroyCallback)func_151D3220, -1,
    },
    /* 63 */ {
        (Game1944C0NodeCallback)func_151D8A24, NULL, NULL, NULL, NULL, NULL, NULL,
        (Game1944C0EventCallback)func_151D8D5C, NULL, NULL,
        (Game1944C0DestroyCallback)func_151D8B88, (Game1944C0DestroyCallback)func_151D8BB4, -1,
    },
    /* 64 */ {
        (Game1944C0NodeCallback)func_1510608C, NULL, (Game1944C0DrawCallback)func_151067B8, NULL,
        D_80088BE0, NULL, NULL, (Game1944C0EventCallback)func_15106F50, NULL, D_80088C00,
        (Game1944C0DestroyCallback)func_15106EF8, (Game1944C0DestroyCallback)func_15106F24, 1,
    },
    /* 65 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 66 */ {
        (Game1944C0NodeCallback)func_15167E0C, NULL, (Game1944C0DrawCallback)func_15168118, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, D_80087408, NULL, NULL,
        1,
    },
    /* 67 */ {
        (Game1944C0NodeCallback)func_15171FC0, NULL, (Game1944C0DrawCallback)func_151720C4, NULL,
        D_8008CC30, NULL, NULL, NULL, NULL, D_8008CC58, NULL, NULL, 0,
    },
    /* 68 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 69 */ {
        (Game1944C0NodeCallback)func_15175958, NULL, (Game1944C0DrawCallback)func_15176DF0, NULL,
        NULL, (Game1944C0PreCallback)func_15183BA4, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 70 */ {
        (Game1944C0NodeCallback)func_150C5568, NULL, (Game1944C0DrawCallback)func_150C56A4, NULL,
        D_80088768, NULL, NULL, func_150C5CC4, NULL, D_80088790,
        (Game1944C0DestroyCallback)func_150C5470, (Game1944C0DestroyCallback)func_150C54C0, 1,
    },
    /* 71 */ {
        (Game1944C0NodeCallback)func_151303EC, NULL, (Game1944C0DrawCallback)func_15130A9C, NULL,
        D_80089700, NULL, NULL, (Game1944C0EventCallback)func_15131C2C, NULL, D_80089730,
        (Game1944C0DestroyCallback)func_1513177C, (Game1944C0DestroyCallback)func_151317C8, 1,
    },
    /* 72 */ {
        (Game1944C0NodeCallback)func_151321D0, NULL, (Game1944C0DrawCallback)func_15132B80,
        (Game1944C0NodeCallback)func_15132A88, NULL, NULL, NULL, func_15133588, NULL, NULL,
        (Game1944C0DestroyCallback)func_151323AC, (Game1944C0DestroyCallback)func_151323F8, 1,
    },
    /* 73 */ {
        (Game1944C0NodeCallback)func_1513CFE4, NULL, (Game1944C0DrawCallback)func_1513DB00, NULL,
        D_80089EB8, NULL, NULL, (Game1944C0EventCallback)func_1513DF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513CB58, (Game1944C0DestroyCallback)func_1513CBA4, 1,
    },
    /* 74 */ {
        (Game1944C0NodeCallback)func_1513C060, NULL, (Game1944C0DrawCallback)func_1513CBF0, NULL,
        D_80089EB8, NULL, NULL, (Game1944C0EventCallback)func_1513CF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513C9B0, (Game1944C0DestroyCallback)func_1513C9FC, 1,
    },
    /* 75 */ {
        (Game1944C0NodeCallback)func_1510DA84, NULL, (Game1944C0DrawCallback)func_1510E120, NULL,
        D_800890C0, NULL, NULL, NULL, (Game1944C0PostCallback)func_1510E634, NULL, NULL, NULL, 1,
    },
    /* 76 */ {
        (Game1944C0NodeCallback)func_151572D0, NULL, (Game1944C0DrawCallback)func_15157420, NULL,
        D_8008AD60, NULL, NULL, (Game1944C0EventCallback)func_15157D88, NULL, D_8008AD80,
        (Game1944C0DestroyCallback)func_15157248, (Game1944C0DestroyCallback)func_1515728C, 1,
    },
    /* 77 */ {
        (Game1944C0NodeCallback)func_15147740, NULL, (Game1944C0DrawCallback)func_15147C4C, NULL,
        D_8008A1D0, NULL, NULL, (Game1944C0EventCallback)func_15147D1C, NULL, D_8008A1F0,
        (Game1944C0DestroyCallback)func_151479E0, (Game1944C0DestroyCallback)func_15147A30, 1,
    },
    /* 78 */ {
        NULL, (Game1944C0NodeCallback)func_151AD174, (Game1944C0DrawCallback)func_151AD92C, NULL,
        NULL, NULL, NULL, func_151AE640, NULL, NULL, NULL, NULL, 1,
    },
    /* 79 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 80 */ {
        (Game1944C0NodeCallback)func_1515589C, NULL, (Game1944C0DrawCallback)func_15155CFC, NULL,
        NULL, NULL, NULL, (Game1944C0EventCallback)func_15156028, NULL, D_8008AD30,
        (Game1944C0DestroyCallback)func_15155EF8, (Game1944C0DestroyCallback)func_15155EF8, 0,
    },
    /* 81 */ {
        (Game1944C0NodeCallback)func_1516AA70, NULL, (Game1944C0DrawCallback)func_1516B6BC, NULL,
        D_800873D0, NULL, NULL, NULL, NULL, D_80087408, NULL, NULL, -1,
    },
    /* 82 */ {
        (Game1944C0NodeCallback)func_151303EC, NULL, (Game1944C0DrawCallback)func_15130A9C, NULL,
        D_80089700, NULL, NULL, (Game1944C0EventCallback)func_15131C2C, NULL, D_80089730,
        (Game1944C0DestroyCallback)func_1513177C, (Game1944C0DestroyCallback)func_151317C8, 1,
    },
    /* 83 */ {
        (Game1944C0NodeCallback)func_151563B8, NULL, (Game1944C0DrawCallback)func_151564F8, NULL,
        D_8008AD40, NULL, NULL, NULL, NULL, NULL, (Game1944C0DestroyCallback)func_15156FB8,
        (Game1944C0DestroyCallback)func_15156FE4, 1,
    },
    /* 84 */ {
        (Game1944C0NodeCallback)func_1513B798, NULL, (Game1944C0DrawCallback)func_1513B83C, NULL,
        D_80089BC0, NULL, NULL, func_1513BA78, NULL, D_80089C08,
        (Game1944C0DestroyCallback)func_1513BA10, (Game1944C0DestroyCallback)func_1513BA44, 1,
    },
    /* 85 */ {
        (Game1944C0NodeCallback)func_15158224, NULL, (Game1944C0DrawCallback)func_151582C8, NULL,
        D_8008ADD0, NULL, NULL, func_15158B3C, NULL, D_8008ADF0,
        (Game1944C0DestroyCallback)func_15158AA4, (Game1944C0DestroyCallback)func_15158AD0, 1,
    },
    /* 86 */ {
        (Game1944C0NodeCallback)func_1513CFE4, NULL, (Game1944C0DrawCallback)func_1513DB00, NULL,
        D_80089EB8, func_151406AC, NULL, (Game1944C0EventCallback)func_1513DF9C, NULL, D_80089ED8,
        (Game1944C0DestroyCallback)func_1513CB58, (Game1944C0DestroyCallback)func_1513CBA4, 1,
    },
    /* 87 */ {
        (Game1944C0NodeCallback)func_15154C90, NULL, (Game1944C0DrawCallback)func_15154D80, NULL,
        D_8008AC70, NULL, NULL, (Game1944C0EventCallback)func_15155564, NULL, D_8008AC98, NULL,
        NULL, 1,
    },
    /* 88 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 89 */ {
        (Game1944C0NodeCallback)func_1517A1EC, NULL, (Game1944C0DrawCallback)func_1517A3A0, NULL,
        D_8008CE40, (Game1944C0PreCallback)func_1517A958, NULL, NULL,
        (Game1944C0PostCallback)func_1517AB7C, NULL, NULL, NULL, 1,
    },
    /* 90 */ {
        (Game1944C0NodeCallback)func_151A5070, NULL, (Game1944C0DrawCallback)func_151A5130, NULL,
        D_800873D0, NULL, NULL, (Game1944C0EventCallback)func_151A55D4, NULL, D_80087408, NULL,
        NULL, 1,
    },
    /* 91 */ {
        (Game1944C0NodeCallback)func_151572D0, NULL, (Game1944C0DrawCallback)func_15157420, NULL,
        D_8008AD60, NULL, NULL, (Game1944C0EventCallback)func_15157D88, NULL, D_8008AD80,
        (Game1944C0DestroyCallback)func_15157248, (Game1944C0DestroyCallback)func_1515728C, 1,
    },
    /* 92 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 93 */ {
        (Game1944C0NodeCallback)func_15154C90, NULL, (Game1944C0DrawCallback)func_15154D80, NULL,
        D_8008AC70, NULL, NULL, (Game1944C0EventCallback)func_15155564, NULL, D_8008AC98, NULL,
        NULL, 1,
    },
    /* 94 */ {
        (Game1944C0NodeCallback)func_15169988, NULL, (Game1944C0DrawCallback)func_15169A48, NULL,
        D_800873D0, (Game1944C0PreCallback)func_15169668, NULL, NULL, NULL, D_80087408, NULL, NULL,
        1,
    },
    /* 95 */ {
        (Game1944C0NodeCallback)func_15149264, NULL, (Game1944C0DrawCallback)func_15149490, NULL,
        D_8008A470, NULL, NULL, func_15149434, NULL, D_8008A498,
        (Game1944C0DestroyCallback)func_15149394, (Game1944C0DestroyCallback)func_151493E4, 1,
    },
    /* 96 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 97 */ {
        (Game1944C0NodeCallback)func_1515BAE0, NULL, (Game1944C0DrawCallback)func_1515BBF0, NULL,
        D_8008B050, NULL, NULL, NULL, NULL, D_8008B068, NULL, NULL, 1,
    },
    /* 98 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 99 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 100 */ {
        NULL, (Game1944C0NodeCallback)func_151041E4, (Game1944C0DrawCallback)func_1510448C, NULL,
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, 1,
    },
    /* 101 */ {
        NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, -1,
    },
    /* 102 */ {
        (Game1944C0NodeCallback)func_1516DB90, NULL, NULL, NULL, NULL, NULL, func_1516D400, NULL,
        NULL, NULL, NULL, NULL, 0,
    },
    /* 103 */ {
        (Game1944C0NodeCallback)func_1516D678, NULL, (Game1944C0DrawCallback)func_1516D738, NULL,
        D_8008CB70, NULL, NULL, NULL, NULL, D_8008CB90, NULL, NULL, 1,
    },
};
Game1944C0EffectCallback D_8008C9C8[] = {
    (Game1944C0EffectCallback)func_151B9964,
    (Game1944C0EffectCallback)func_151797B0,
    (Game1944C0EffectCallback)func_15168B44,
    NULL, NULL,
    (Game1944C0EffectCallback)func_15174920,
    (Game1944C0EffectCallback)func_15178268,
    (Game1944C0EffectCallback)func_1516A3F4,
    NULL,
    (Game1944C0EffectCallback)func_1518CCA8,
    (Game1944C0EffectCallback)func_150AECCC,
    (Game1944C0EffectCallback)func_150AED4C,
    (Game1944C0EffectCallback)func_150DE2C4,
    (Game1944C0EffectCallback)func_150E4CBC,
    (Game1944C0EffectCallback)func_15179CB0,
    (Game1944C0EffectCallback)func_151934B4,
    (Game1944C0EffectCallback)func_151A175C,
    (Game1944C0EffectCallback)func_151A1E34,
    (Game1944C0EffectCallback)func_151A24A8,
    (Game1944C0EffectCallback)func_151A25E0,
    (Game1944C0EffectCallback)func_151A77C0,
    (Game1944C0EffectCallback)func_151A787C,
};
Game1944C0EffectCallback D_8008CA20[] = {
    NULL, NULL,
    (Game1944C0EffectCallback)func_15169C70,
    (Game1944C0EffectCallback)func_1516A538,
    (Game1944C0EffectCallback)func_150B6DFC,
    (Game1944C0EffectCallback)func_150B6E3C,
    (Game1944C0EffectCallback)func_150B71A8,
    (Game1944C0EffectCallback)func_150B73F0,
    (Game1944C0EffectCallback)func_150B709C,
    (Game1944C0EffectCallback)func_150F5590,
    (Game1944C0EffectCallback)func_150F55C8,
};

u8 *D_8008CA4C[] = {
    D_8009053C, D_80090388, D_800904FC, D_8009052C, D_800903C8, D_800903D4, D_8009066C, D_80090660,
    D_80090678, D_80090684, D_8009053C, D_80090600, D_80090634, D_8009053C, NULL, D_8009080C,
    D_800907FC, D_80090690, D_800906C4, D_800906F8, D_800905C0, D_800905A8, D_800905B4, D_800905CC,
    D_800905D8, D_800905E4, D_800905F0, D_80090420, NULL, NULL, NULL, NULL, D_8009042C, D_80090438,
    D_80090444, D_80090450, D_80090494, D_800904C0, D_800904B4, D_800904CC, D_80090730, D_8009075C,
    D_800904D8, D_800904E4, D_800904F0, D_80090508, D_8009077C, D_80090514, D_8009078C, D_80090798,
    D_80090704, D_80090710, D_80090520, D_800907EC, D_80091834, D_80091864, D_80091870, D_8009187C,
    D_80091888, D_80091894, D_800918A0, D_800918AC, D_800918B8, D_800918C4, D_800918D0, D_8009184C,
    D_80091858, D_8009045C, D_80090468, D_80090474,
};
void (*D_8008CB64[])(void) = {
    func_15164EE4,
    func_1515C158,
    func_151787A4,
};

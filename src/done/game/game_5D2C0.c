#include "types.h"
#include "game_functions.h"
#define F3DEX_GBI_2
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_5D2C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void func_1510CE60(s32, s32, s32, s32, void *);
void func_15168E54(s32, s32 *);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
extern u8 D_800DF7D0[483];
extern s32 D_800DF9B8[];
extern s32 *D_800E0148[];

s32 func_1502FE10(s32 arg0, void *arg1, void *arg2, void **arg3, void *arg4, s32 arg5, s32 arg6) {
    s32 *header;
    s32 index;

    if (D_800DF7D0[arg0] == 0) {
        header = (s32 *)func_1502B6BC(0, 0, 0, 2, 9, arg0);
        if (header == 0) {
            return 1;
        }
        *(s32 *)arg1 = header[0];
        *(u8 *)arg2 = (u32)header[1] >> 2;
        for (index = 0; index < *(u8 *)arg2; index++) {
            (*(s32 **)arg1)[index] += (s32)header;
            func_1510CE60((*(s32 **)arg1)[index], 0, 1, 0x3E, &D_800DF9B8[arg0]);
            func_15168E54((*(s32 **)arg1)[index], header);
        }
        D_800E0148[arg0] = header;
    } else {
        header = D_800E0148[arg0];
        *(s32 *)arg1 = header[0];
        *(u8 *)arg2 = (u32)header[1] >> 2;
    }
    D_800DF7D0[arg0] += 1;
    *arg3 = (u8 *)header + 0x18;
    if (arg4 != 0) {
        *(s32 *)arg4 = header[4];
    }
    if (arg5 != 0) {
        *(s32 *)arg5 = header[2];
        if (arg6 != 0) {
            *(u32 *)arg6 = (u32)header[3] >> 4;
        }
    }
    return 0;
}

void *func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
void func_10023A10(void *, void *, s32);
s32 func_1502FE10(s32, void *, void *, void **, void *, s32, s32);
s32 func_1503F62C(s32, s32, void *, void *, void **, void *, void *);

s32 func_1502FFD8(u8 *arg0, u8 *arg1) {
    void *sp3C;
    s32 kind;
    s32 size;

    if (*(s32 *)(arg0 + 0x24) == 0) {
        if (*(s8 *)(arg0 + 0x17) == -1) {
            if (func_1502FE10(arg0[1], arg0 + 0x24, arg0 + 0x14,
                              &sp3C, arg0 + 0x30, 0, 0) != 0) {
                return 1;
            }
        } else {
            if (func_1503F62C(arg0[1], *(s8 *)(arg0 + 0x17), arg0 + 0x24, arg0 + 0x14,
                              &sp3C, arg0 + 0x30, arg0 + 0x48) != 0) {
                return 1;
            }
        }
        kind = arg1[0x66] & 0xC;
        size = (s32)(*(u32 *)(arg0 + 0x24) - (u32)sp3C);
        if (!(arg0[4] & 0x10) && kind == 8 && *(s32 *)(arg0 + 0x30) != 0) {
            *(void **)(arg0 + 0x28) = func_10003C40(size, 1, 2, 2);
            if (*(void **)(arg0 + 0x28) == 0) {
                return 1;
            }
            *(void **)(arg0 + 0x2C) = func_10003C40(size, 1, 2, 2);
            if (*(void **)(arg0 + 0x2C) == 0) {
                func_10004074((s32)*(void **)(arg0 + 0x28));
                *(void **)(arg0 + 0x28) = 0;
                return 1;
            }
            func_10023A10(sp3C, *(void **)(arg0 + 0x28), size);
            func_10023A10(sp3C, *(void **)(arg0 + 0x2C), size);
            arg0[8] = 1;
        } else {
            *(void **)(arg0 + 0x28) = sp3C;
            *(void **)(arg0 + 0x2C) = sp3C;
        }
        arg0[9] = 1;
    }
    return 0;
}
void func_15031C14(void *);
void func_100043B4(s32, s32);
void func_1518CA04(s32);
extern struct GameCoreNode *D_800C3EE0;

void func_15030158(u8 *arg0, s32 arg1) {
    if (arg1 == 0) {
        func_15031C14(arg0);
    }
    if (arg0[9] != 0) {
        if (arg0[8] != 0) {
            if (arg1 != 0) {
                func_10004074(*(s32 *)(arg0 + 0x28));
                func_10004074(*(s32 *)(arg0 + 0x2C));
            } else {
                func_100043B4(*(s32 *)(arg0 + 0x28), 4);
                func_100043B4(*(s32 *)(arg0 + 0x2C), 4);
            }
        }
        if (*(void **)(arg0 + 0x48) != NULL) {
            func_1503F7B8(*(void **)(arg0 + 0x48));
        }
        func_1518CA04(arg0[1]);
    }
    if (*(s32 *)(arg0 + 0x34) != 0) {
        if (arg1 != 0) {
            func_10004074(*(s32 *)(arg0 + 0x34));
        } else {
            func_100043B4(*(s32 *)(arg0 + 0x34), 4);
        }
    }
    if (*(void **)(arg0 + 0x44) != NULL) {
        func_10004074((s32)*(void **)(arg0 + 0x44));
    }
    if (*(s32 *)(arg0 + 0x4C) != 0) {
        if (arg1 != 0) {
            func_10004074(*(s32 *)(arg0 + 0x4C));
        } else {
            func_100043B4(*(s32 *)(arg0 + 0x4C), 4);
        }
    }
    if (*(s32 *)(arg0 + 0x50) != 0) {
        if (arg1 != 0) {
            func_10004074(*(s32 *)(arg0 + 0x50));
        } else {
            func_100043B4(*(s32 *)(arg0 + 0x50), 4);
        }
    }
    if (arg0 == (u8 *)D_800C3EE0) {
        D_800C3EE0 = *(void **)(arg0 + 0x54);
    }
    if (*(void **)(arg0 + 0x58) != NULL) {
        *(void **)(*(u8 **)(arg0 + 0x58) + 0x54) = *(void **)(arg0 + 0x54);
    }
    if (*(void **)(arg0 + 0x54) != NULL) {
        *(void **)(*(u8 **)(arg0 + 0x54) + 0x58) = *(void **)(arg0 + 0x58);
    }
    func_10004074((s32)arg0);
}
s32 func_15030310(void *arg0, s32 arg1, s32 arg2);

void func_150302F0(void *arg0, s32 arg1) {
    func_15030310(arg0, arg1, 0xFF);
}
/* Call context: func_15030158: unique active declaration in the allowed source */
void func_15030158(u8 *, s32);
extern struct GameCoreNode *D_800C3EE0;

s32 func_15030310(void *arg0, s32 arg1, s32 arg2) {
    u8 *ptr;
    u8 *next;
    s32 found;

    if (((u8 *)arg0)[0x3B] == 0) {
        return 0;
    }
    ptr = (u8 *)D_800C3EE0;
    found = 0;
    while (ptr != NULL) {
        next = *(u8 **)(ptr + 0x54);
        if (((u8 *)arg0)[0x3B] == ptr[0] && arg1 == ptr[6]) {
            if (arg2 != 0xFF && arg2 != 0) {
                arg2--;
                ptr = next;
                continue;
            }
            found = 1;
            func_15030158(ptr, 0);
            if (arg2 == 0) {
                break;
            }
        }
        ptr = next;
    }
    return found;
}
extern struct GameCoreNode *D_800C3EE0;
void func_15030158(u8 *, s32);

s32 func_150303E4(void *arg0) {
    s32 var_s1;
    void *temp_s0;
    void *var_a0;

    if (*(u8 *)((u8 *)arg0 + 0x3B) == 0) {
        return 0;
    }
    var_a0 = D_800C3EE0;
    var_s1 = 0;
    if (var_a0 != 0) {
        do {
            temp_s0 = *(void **)((u8 *)var_a0 + 0x54);
            if (*(u8 *)((u8 *)arg0 + 0x3B) == *(u8 *)var_a0) {
                var_s1 = 1;
                func_15030158(var_a0, 0);
            }
            var_a0 = temp_s0;
        } while (temp_s0 != 0);
    }
    return var_s1;
}
typedef struct GameCoreNodeOffset {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    s32 unk_14;
} GameCoreNodeOffset;

typedef struct GameCoreNode {
    u8 owner;
    u8 type;
    u8 index;
    u8 visible;
    u8 flags;
    u8 field_5;
    u8 tag;
    u8 callback;
    u8 allocated;
    u8 loaded;
    u16 keys[3];
    u8 pad_10[3];
    u8 field_13;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    s8 mode;
    s16 field_18;
    s16 field_1A;
    u16 field_1C;
    u16 child;
    u16 childOffset;
    s16 field_22;
    void *field_24;
    void *field_28;
    void *field_2C;
    void *field_30;
    void *field_34;
    s32 field_38;
    s32 field_3C;
    f32 scale;
    struct GameCoreNodeOffset *field_44;
    struct GameCoreNodeLink *field_48;
    void *field_4C;
    void *field_50;
    struct GameCoreNode *next;
    struct GameCoreNode *previous;
} GameCoreNode;

typedef struct GameCoreNodeLink {
    u8 unk_0[4];
    u16 unk_4;
    u8 unk_6[2];
    f32 unk_8;
    u8 unk_C[0xC];
    f32 unk_18;
    u8 unk_1C[0x1D];
    s8 unk_39;
    s16 unk_3A;
    s16 unk_3C;
    u8 unk_3E[0x1D7];
    u8 unk_215;
    u8 unk_216[0x1CA];
    s32 unk_3E0[2];
} GameCoreNodeLink;

typedef struct GameCoreNodeObject {
    u8 unk_0[4];
    u8 unk_4;
    u8 unk_5;
    u8 unk_6[0x1E];
    f32 unk_24;
    u8 unk_28[0x14];
    f32 unk_3C;
    u8 unk_40[0x44];
    u16 unk_84;
    u8 unk_86[0x14E];
    f32 (*unk_1D4)[16];
    u8 unk_1D8[0xF8];
    GameCoreNodeLink *unk_2D0;
    u8 unk_2D4[0x14];
    s32 unk_2E8;
} GameCoreNodeObject;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void *func_15083E90(u8);
void *func_1503195C(void *, s32, s32);
s32 func_15031070(void *, void *, s32 *, s32 *);
void func_151EFEB8(void *, s32);
void func_150A9B0C(void *, f32, f32, s32, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);
void func_1503F4B0(void *);
extern s32 (*D_800841C0[])(GameCoreNode *, GameCoreNodeObject *);
extern u8 D_800BE9C0;
extern s32 D_800BE9E4;

void func_15030468(void) {
    GameCoreNode *node;
    GameCoreNode *next;
    GameCoreNodeObject *object;
    GameCoreNode *parent;
    s32 result;
    s32 i;
    s32 j;
    f32 scaled[4][4];
    f32 transform[4][4];
    f32 combined[4][4];
    f32 *matrix;
    s32 dest;
    f32 inv;
    f32 local[4][4];
    s32 pass;
    s32 found;
    u16 timer;
    u8 keep;
    s32 offset;
    s32 parentMatrix;
    f32 rotA[4][4];
    f32 outA[4][4];
    f32 rotB[4][4];
    f32 outB[4][4];

    found = 0;
    for (pass = 0; pass < 2; pass++) {
        if (pass == 1 && found == 0) {
            break;
        }
        node = D_800C3EE0;
        while (node != NULL) {
            next = node->next;
            result = 0;
            if (pass == 0) {
                if (node->child != 0) {
                    found = 1;
                    node = next;
                    continue;
                }
            } else if (node->child == 0) {
                node = next;
                continue;
            }
            object = func_15083E90(node->owner);
            node->field_5 = 1;
            if (object == NULL) {
                func_15030158((u8 *)node, 0);
                node = next;
                continue;
            }
            if (node->callback != 0) {
                result = D_800841C0[node->callback](node, object);
            }
            if (result != 0) {
                func_15030158((u8 *)node, 0);
                node = next;
                continue;
            }
            if (node->field_34 != NULL || node->field_48 != NULL) {
                if (object->unk_1D4 != NULL) {
                    if (node->child) {
                        parent = func_1503195C(object, node->child, 0);
                        if (parent == NULL) {
                            func_15030158((u8 *)node, 0);
                            node = next;
                            continue;
                        }
                        if (func_15031070(parent, object, &offset, &parentMatrix) == 0) {
                            func_15030158((u8 *)node, 0);
                            node = next;
                            continue;
                        }
                        matrix = local[0];
                        if (parent->field_48 != NULL) {
                            offset += node->childOffset << 6;
                            func_151EFEB8(local, offset);
                            // RULE-EXCEPTION: dead store, the reference copies local into dest here (0x15030670 or $s5,$t7,$zero) although dest is rewritten or unused below
                            dest = (s32)local;
                        } else {
                            func_151EFEB8(local, offset);
                        }
                    } else {
                        matrix = object->unk_1D4[node->index];
                    }
                    if (node->field_34 != NULL) {
                        // RULE-EXCEPTION: in-place update, dest takes field_34 and then adds the buffer offset (0x150306B4 addu $s5,$v1,$t3); one expression scores 4593 and moves dest out of $s5
                        dest = (s32)node->field_34;
                        dest += D_800BE9C0 << 6;
                        if (node->field_44 != NULL) {
                            for (i = 0; i < 3; i++) {
                                inv = 1.0f / sqrtf(matrix[i * 4 + 0] * matrix[i * 4 + 0] + matrix[i * 4 + 1] * matrix[i * 4 + 1] + matrix[i * 4 + 2] * matrix[i * 4 + 2]);
                                for (j = 0; j < 3; j++) {
                                    scaled[i][j] = matrix[i * 4 + j] * inv;
                                }
                                scaled[i][3] = 0.0f;
                                scaled[3][i] = matrix[12 + i];
                            }
                            scaled[3][3] = 1.0f;
                            func_150A9B0C(transform, node->field_44->unk_C, node->field_44->unk_10, node->field_44->unk_14, node->scale, node->scale, node->scale);
                            transform[3][0] = node->field_44->unk_0;
                            transform[3][1] = node->field_44->unk_4;
                            transform[3][2] = node->field_44->unk_8;
                            transform[0][3] = 0.0f;
                            transform[1][3] = 0.0f;
                            transform[2][3] = 0.0f;
                            transform[3][3] = 1.0f;
                            func_150A7A48(transform, scaled, combined);
                            func_150A7790(combined, dest);
                        } else if (node->field_16 == 4) {
                            for (i = 0; i < 3; i++) {
                                // RULE-EXCEPTION: reuse, inv holds the row length before the scale (0x1503083C sqrt.s $fv0 feeds div.s $fv1); a separate len local scores 358 with a 0x2d8 frame
                                inv = sqrtf(matrix[i * 4 + 0] * matrix[i * 4 + 0] + matrix[i * 4 + 1] * matrix[i * 4 + 1] + matrix[i * 4 + 2] * matrix[i * 4 + 2]);
                                // RULE-EXCEPTION: redundant test, the reference compares the row against 1 (0x15030838 bne $a2,$fp) and both arms divide scale by the length
                                if (i == 1) {
                                    inv = node->scale / inv;
                                } else {
                                    inv = node->scale / inv;
                                }
                                for (j = 0; j < 3; j++) {
                                    scaled[i][j] = matrix[i * 4 + j] * inv;
                                }
                                scaled[i][3] = 0.0f;
                                scaled[3][i] = matrix[12 + i];
                            }
                            scaled[3][3] = 1.0f;
                            if (node->field_22 != 0) {
                                func_150A8050(rotA, 0.0f, 0.0f, node->field_22 * 0.0054931640625f);
                                func_150A7A48(rotA, scaled, outA);
                                func_150A7790(outA, dest);
                            } else {
                                func_150A7790(scaled, dest);
                            }
                        } else {
                            matrix[3] = 0.0f;
                            matrix[7] = 0.0f;
                            matrix[11] = 0.0f;
                            matrix[15] = 1.0f;
                            if (node->field_22 != 0) {
                                func_150A8050(rotB, 0.0f, 0.0f, node->field_22 * 0.0054931640625f);
                                func_150A7A48(rotB, matrix, outB);
                                func_150A7790(outB, dest);
                            } else {
                                func_150A7790(matrix, dest);
                            }
                        }
                    }
                } else {
                    matrix = NULL;
                    dest = 0;
                }
            }
            if (node->field_48 != NULL) {
                if (node->field_34 != NULL) {
                    node->field_48->unk_3E0[D_800BE9C0] = dest;
                } else {
                    node->field_48->unk_3E0[D_800BE9C0] = (s32)matrix;
                }
                func_1503F4B0(node->field_48);
            }
            if (node->keys[0] != 0) {
                keep = 1;
                for (i = 0; i < 3; i++) {
                    if (node->keys[i] != 0 && object->unk_84 == node->keys[i]) {
                        keep = 0;
                        break;
                    }
                }
                if (keep) {
                    func_15030158((u8 *)node, 0);
                    node = next;
                    continue;
                }
            }
            timer = node->field_1C;
            if (timer != 0xFFFF) {
                if (timer != 0) {
                    if (timer > D_800BE9E4) {
                        node->field_1C = timer - D_800BE9E4;
                    } else {
                        node->field_1C = 0;
                    }
                } else {
                    func_15030158((u8 *)node, 0);
                }
            }
            node = next;
        }
    }
}

s32 func_1502FFD8(u8 *, u8 *);
void func_15031A50(u8 *, u8 *);

GameCoreNode *func_15030AF4(u8 *arg0, s32 arg1, s32 arg2, s32 arg3,
                           s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                           s32 arg8, u16 *arg9, s32 arg10, s32 arg11,
                           s32 arg12) {
    GameCoreNode *node;
    GameCoreNode *next;
    s32 failed;
    s32 owner;

    owner = arg0[0x3B];
    if (owner == 0) {
        return 0;
    }
    if (!(arg3 & 8)) {
        node = D_800C3EE0;
        while (node != 0) {
            next = node->next;
            if ((owner == node->owner) && (arg7 == node->tag) &&
                (arg1 == node->type)) {
                return 0;
            }
            node = next;
        }
    }
    node = func_10003C40(0x5C, 1, 0, 2);
    if (node == 0) {
        return 0;
    }
    failed = 0;
    if (D_800C3EE0 != 0) {
        D_800C3EE0->previous = node;
    }
    node->next = D_800C3EE0;
    node->previous = 0;
    D_800C3EE0 = node;
    node->owner = arg0[0x3B];
    node->type = arg1;
    node->index = arg2;
    node->field_24 = 0;
    node->field_28 = 0;
    node->field_2C = 0;
    node->field_30 = 0;
    node->visible = 0xFF;
    node->field_44 = 0;
    node->flags = arg3;
    node->tag = arg7;
    node->scale = 1.0f;
    node->callback = arg8;
    node->field_38 = 0;
    node->field_3C = 0;
    node->allocated = 0;
    node->loaded = 0;
    node->field_18 = 0;
    node->field_1A = 0;
    node->keys[0] = arg9[0];
    node->keys[1] = arg9[1];
    node->keys[2] = arg9[2];
    node->mode = arg10;
    node->field_48 = 0;
    node->field_15 = arg4;
    node->field_16 = arg5;
    node->child = arg11;
    node->childOffset = arg12;
    node->field_13 = 0;
    node->field_4C = 0;
    node->field_50 = 0;
    node->field_5 = 0;
    node->field_22 = 0;
    if ((arg5 == 4) || (arg3 & 4)) {
        node->field_34 = func_10003C40(0x80, 1, 2, 2);
        if (node->field_34 == 0) {
            failed = 1;
        }
    } else {
        node->field_34 = 0;
    }
    if (arg6 == 0) {
        node->field_1C = 0xFFFF;
    } else {
        node->field_1C = arg6;
    }
    if (failed == 0) {
        failed |= func_1502FFD8((u8 *)node, arg0);
    }
    if (failed != 0) {
        func_15030158((u8 *)node, 1);
        return 0;
    }
    func_15031A50((u8 *)node, arg0);
    return node;
}
extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_15030D54(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 *temp_v0;

    temp_v0 = (f32 *)func_10003C40(0x18, 1, 0, 2);
    *(f32 **)((u8 *)arg0 + 0x44) = temp_v0;
    if (temp_v0 != 0) {
        (*(f32 **)((u8 *)arg0 + 0x44))[0] = arg1;
        (*(f32 **)((u8 *)arg0 + 0x44))[1] = arg2;
        (*(f32 **)((u8 *)arg0 + 0x44))[2] = arg3;
        (*(f32 **)((u8 *)arg0 + 0x44))[3] = arg4;
        (*(f32 **)((u8 *)arg0 + 0x44))[4] = arg5;
        (*(f32 **)((u8 *)arg0 + 0x44))[5] = arg6;
        if (*(void **)((u8 *)arg0 + 0x34) == 0) {
            *(void **)((u8 *)arg0 + 0x34) = func_10003C40(0x80, 1, 2, 2);
        }
    }
}
/* Call context: func_15083E90: unique active project prototype */
void * func_15083E90(u8);
typedef struct Game5D2C0Command {
    u32 w0;
    u32 w1;
} Game5D2C0Command;
s32 func_150311C4(Game5D2C0Command *, u8 *, u8 *, s32, s32);
extern struct GameCoreNode *D_800C3EE0;

s32 func_15030E08(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0_2;
    s32 temp_v1;
    void *temp_s2;
    void *temp_v0;
    void *var_s0;

    var_s0 = D_800C3EE0;
    while (var_s0 != 0) {
        temp_s2 = *(void **)((u8 *)var_s0 + 0x54);
        if (*(u8 *)((u8 *)var_s0 + 3) == 0) {
            var_s0 = temp_s2;
            continue;
        }
        temp_v0 = func_15083E90(*(u8 *)var_s0);
        if ((temp_v0 == 0) || (*(s32 *)((u8 *)temp_v0 + 0x1D4) == 0) || (temp_v1 = 1 << arg1, (temp_v1 == (*(u8 *)((u8 *)temp_v0 + 0x74) & temp_v1)))) {
            var_s0 = temp_s2;
            continue;
        }
        if (arg2 == 2) {
            if (*(u8 *)((u8 *)temp_v0 + 5) != 7) {
                var_s0 = temp_s2;
                continue;
            }
        } else {
            temp_v0_2 = func_1506196C(temp_v0, arg1);
            if (arg2 == 1) {
                if (!(*(u8 *)((u8 *)var_s0 + 4) & 2) && (temp_v0_2 == 0xFF) && (*(u8 *)((u8 *)temp_v0 + 5) != 1)) {
                    var_s0 = temp_s2;
                    continue;
                }
            } else if ((*(u8 *)((u8 *)var_s0 + 4) & 2) || (temp_v0_2 < 0xFF) || (*(u8 *)((u8 *)temp_v0 + 5) == 1)) {
                var_s0 = temp_s2;
                continue;
            }
        }
        arg0 = func_150311C4((Game5D2C0Command *)arg0, var_s0, temp_v0, arg1, 0);
        var_s0 = temp_s2;
    }
    return arg0;
}
/* Call context: func_150311C4: unique active project prototype */

s32 func_15030F94(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    void *temp_s1;
    void *var_s0;

    if ((arg1 == 0) || (*(s32 *)((u8 *)arg1 + 0x1D4) == 0) || (*(u8 *)((u8 *)arg1 + 0x3B) == 0)) {
        return arg0;
    }
    var_s0 = D_800C3EE0;
    while (var_s0 != 0) {
        temp_s1 = *(void **)((u8 *)var_s0 + 0x54);
        if ((*(u8 *)((u8 *)arg1 + 0x3B) != *(u8 *)var_s0) || (*(u8 *)((u8 *)var_s0 + 3) == 0)) {
            var_s0 = temp_s1;
            continue;
        }
        arg0 = func_150311C4((Game5D2C0Command *)arg0, var_s0, arg1, arg2, arg3);
        var_s0 = temp_s1;
    }
    return arg0;
}
void *func_1503195C(void *, s32, s32);
extern u8 D_800BE9C0;

s32 func_15031070(void *arg0, void *arg1, s32 *arg2, s32 *arg3) {
    if (*(u8 **)((u8 *)arg0 + 0x48) != 0) {
        if ((*(u8 **)((u8 *)arg0 + 0x48))[0x3F6] == 0) {
            return 0;
        }
        *arg2 = ((s32 *)(*(u8 **)((u8 *)arg0 + 0x48) + 0x3E8))[D_800BE9C0];
        *arg3 = ((s32 *)(*(u8 **)((u8 *)arg0 + 0x48) + 0x3E0))[D_800BE9C0];
    } else if (*(s32 *)((u8 *)arg0 + 0x34) != 0) {
        *arg2 = *(s32 *)((u8 *)arg0 + 0x34) + (D_800BE9C0 << 6);
        *arg3 = (((u8 *)arg0)[2] << 6) + *(s32 *)((u8 *)arg1 + 0x1D4);
    } else if (*(u16 *)((u8 *)arg0 + 0x1E)) {
        void *object = func_1503195C(arg1, *(u16 *)((u8 *)arg0 + 0x1E), 0);

        if (object == 0) {
            return 0;
        }
        if (func_15031070(object, arg1, arg2, arg3) == 0) {
            return 0;
        }
        *arg2 += *(u16 *)((u8 *)arg0 + 0x20) << 6;
    } else {
        *arg2 = *(s32 *)((u8 *)arg1 + 0x1D4);
        *arg2 += ((u8 *)arg0)[2] << 6;
        *arg3 = *arg2;
    }
    return 1;
}
#define SHL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
void func_1502CC34(u8 *, s32, s32, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
void func_1502D54C(s32, void *);
void func_1502D630(void *, s32 *, s32);
void func_150832AC(u8 *);
s32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_1515D914(s32, s32, s32, s32, s32, s32, s32, s32, s32, void *, s32, s32, s32, s32);
u32 *func_1515E544(u32 *, s32, u8, u8, s32);
Game5D2C0Command *func_15035D6C(Game5D2C0Command *, u8 *, s32, s32, s32);
extern u8 D_80082FC0[];
extern u8 D_80083140[];
extern u8 *D_800B0DF0;
extern Gfx *D_800BE9C8[2];
extern s32 D_800BEBA4;
extern struct127 D_800CC2D0[26];
extern struct Game18A8F0Light *D_800D9E28[14];
extern s32 D_800DCD7C;
extern u8 D_800DD2E4[];

s32 func_150311C4(Game5D2C0Command *dl, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    s32 matrix;
    s32 parent;
    s32 scale;
    s32 enabled;
    s32 status;
    s32 fogMode;
    s32 kind;
    s32 primR, primG, primB;
    s32 envR, envG, envB;
    s32 fogR, fogG, fogB, fogA;
    s32 alpha;
    s32 exceeded;
    s32 color[4];
    s32 created;
    s32 original;
    s32 flags;
    s32 i;
    s32 segment;

    original = (s32)dl;
    if (arg1[5] == 0) {
        return (s32)dl;
    }
    { Game5D2C0Command *g = dl++; g->w0 = 0xE7000000; g->w1 = 0; }
    alpha = arg1[3];
    scale = func_1506196C(arg2, arg3);
    if (scale != 0xFF) {
        alpha = (scale * alpha) >> 8;
    }
    if (alpha < 0xFF) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060020; g->w1 = (u32)D_80082FC0; }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060020; g->w1 = (u32)D_80083140; }
    }
    if (func_15031070(arg1, arg2, &matrix, &parent) == 0) {
        return (s32)dl;
    }
    func_1502D54C((struct127 *)arg2 - D_800CC2D0, color);
    if (*(s16 *)(D_800B0DF0 + 0x3E) != 0) {
        func_1502D630((u8 *)&D_800CC2D0[(struct127 *)arg2 - D_800CC2D0], color, arg3);
    } else {
        color[3] = 0xFF;
    }
    func_1502CC34(arg2, arg3, alpha, color, &primR, &primG, &primB, &envR, &envG, &envB, &fogR, &fogG, &fogB, &fogA);
    enabled = 1;
    fogMode = *(s16 *)(D_800B0DF0 + 0x3E);
    kind = arg2[0x66] & 0xC;
    if (kind == 0xC) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x20000; }
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BFFFFF; g->w1 = 0; }
    } else if (kind != 8 && !(arg1[4] & 1)) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BDFFFF; g->w1 = 0; }
        enabled = 0;
    } else if (D_800DCD7C != 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x420000; }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9BDFFFF; g->w1 = 0; }
        enabled = 0;
    }
    if (enabled) {
        if (((s32 *)(arg2 + 0x304))[arg3] == 0) {
            func_150832AC(arg2);
            created = 1;
        } else {
            created = 0;
        }
        if (((s32 *)(arg2 + 0x304))[arg3] != 0) {
            flags = (arg2[0x2FD] != 0 || created) ? 0xA : 2;
            if (arg2[5] != 5 && arg2[0x302] != 0 && (arg2[0x66] & 0xC) && !created) {
                dl = (Game5D2C0Command *)func_1515E544((u32 *)dl, ((s32 *)(arg2 + 0x304))[arg3], arg2[0x301], arg2[0x302], *(s32 *)(arg2 + 0x314) + D_800BE9C0 * 8);
            } else {
                dl = (Game5D2C0Command *)func_1515D914((s32)dl, arg3, (s32)*(f32 *)(arg2 + 0x14), (s32)*(f32 *)(arg2 + 0x18), (s32)*(f32 *)(arg2 + 0x1C), *(s32 *)(arg2 + 0x184), ((s32 *)(arg2 + 0x304))[arg3], arg2[0x301], *(s32 *)(arg2 + 0x314) + D_800BE9C0 * 8, arg2 + 0x302, 2, (s32)(arg2 + 0x1DD), flags, (s32)D_800D9E28);
            }
        }
    }
    if (fogMode == 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(D_800DD2E4[0], 24, 8) | SHL(D_800DD2E4[1], 16, 8) | SHL(D_800DD2E4[2], 8, 8) | SHL(fogA, 0, 8)); }
    }
    { Game5D2C0Command *g = dl++; g->w0 = 0xF8000000; g->w1 = (SHL(fogR, 24, 8) | SHL(fogG, 16, 8) | SHL(fogB, 8, 8) | SHL(fogA, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xFA00F200; g->w1 = (SHL(primR, 24, 8) | SHL(primG, 16, 8) | SHL(primB, 8, 8) | SHL(0, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xFB000000; g->w1 = (SHL(envR, 24, 8) | SHL(envG, 16, 8) | SHL(envB, 8, 8) | SHL(alpha, 0, 8)); }
    { Game5D2C0Command *g = dl++; g->w0 = 0xDB06000C; g->w1 = matrix; }
    { Game5D2C0Command *g = dl++; g->w0 = 0xDB060004; g->w1 = ((s32 *)(arg1 + 0x28))[D_800BE9C0]; }
    if (*(u16 *)(arg1 + 0x18)) {
        segment = func_1510D0EC(*(u16 *)(arg1 + 0x18), &status, 0x3E, 0);
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB060018; g->w1 = segment; }
    }
    if (*(u16 *)(arg1 + 0x1A)) {
        segment = func_1510D0EC(*(u16 *)(arg1 + 0x1A), &status, 0x3E, 0);
        { Game5D2C0Command *g = dl++; g->w0 = 0xDB06001C; g->w1 = segment; }
    }
    if (arg4 == 0) {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x400; }
        for (i = 0; i < arg1[0x14]; i++) {
            if (!(arg1[0x13] & (1 << i))) {
                { Game5D2C0Command *g = dl++; g->w0 = 0xDE000000; g->w1 = (*(s32 **)(arg1 + 0x24))[i]; }
            }
        }
    } else {
        { Game5D2C0Command *g = dl++; g->w0 = 0xD9FFFFFF; g->w1 = 0x200; }
        dl = func_15035D6C(dl, arg1, envR, envG, envB);
    }
    exceeded = (D_800BEBA4 < (Gfx *)dl - D_800BE9C8[D_800BE9C0]) ? 1 : 0;
    if (exceeded) {
        return original;
    }
    return (s32)dl;
}
void *func_1503195C(void *arg0, s32 arg1, s32 arg2);

void func_1503192C(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v0;

    temp_v0 = func_1503195C(arg0, arg1, arg3);
    if (temp_v0 != 0) {
        *(u8 *)((u8 *)temp_v0 + 3) = (u8) arg2;
    }
}
extern struct GameCoreNode *D_800C3EE0;

void *func_1503195C(void *arg0, s32 arg1, s32 arg2) {
    s32 key;
    void *var_v1;
    void *next;

    key = *(u8 *)((u8 *)arg0 + 0x3B);
    if (key == 0) {
        return 0;
    }
    var_v1 = D_800C3EE0;
    while (var_v1 != 0) {
        next = *(void **)((u8 *)var_v1 + 0x54);
        if ((key == *(u8 *)var_v1) && (arg1 == *(u8 *)((u8 *)var_v1 + 6))) {
            if (arg2 != 0) {
                arg2--;
                var_v1 = next;
                continue;
            }
            return var_v1;
        }
        var_v1 = next;
    }
    return 0;
}
void *func_150319CC(s32 arg0, void *arg1) {
    u8 key;
    void *next;
    void *cursor;

    if (arg1 != 0) {
        cursor = D_800C3EE0;
        if (cursor != 0) {
            key = *(u8 *)((u8 *)arg1 + 0x3B);
            do {
                next = *(void **)((u8 *)cursor + 0x54);
                if ((key == *(u8 *)cursor) && (arg0 == *(u8 *)((u8 *)cursor + 6))) {
                    return cursor;
                }
                cursor = next;
            } while (next != 0);
        }
    }
    cursor = D_800C3EE0;
    if (cursor != 0) {
        do {
            next = *(void **)((u8 *)cursor + 0x54);
            if (arg0 == *(u8 *)((u8 *)cursor + 6)) {
                return cursor;
            }
            cursor = next;
        } while (next != 0);
    }
    return 0;
}
s32 func_150859AC(s16, s16);
void func_150D5440(void *, u8, s32);
void func_150D3360(void *, u8, s32);
void func_151001B4();
s32 func_15163BE8(void *, u8, s32);
void func_151BD828(void *, u8, s32);
extern s32 D_80090228;
extern s32 D_8009022C;

void func_15031A50(u8 *arg0, u8 *arg1) {
    s32 type = arg0[1];
    u8 *node;

    switch (type) {
    case 0x37:
        func_151001B4(arg1);
        break;
    case 0x5A:
        node = *(u8 **)(arg1 + 0x31C);
        if (node != 0) {
            *(u16 *)(node + 0x1A6) += 0xAA;
        }
        break;
    case 0x90:
        *(u32 *)(arg1 + 0x9C) |= 0x70;
        break;
    case 0x8F:
        *(u32 *)(arg1 + 0x9C) |= 0xE00;
        break;
    case 0x49:
        func_15163BE8(arg1, 0xFF, 1);
        break;
    case 0x5D:
        func_150D3360(arg1, 0xFF, 1);
        func_150D5440(arg1, 0xFF, 1);
        break;
    case 0x3D:
        func_151BD828(arg1, 0xFF, 1);
        break;
    case 0x1D:
        func_151D74B0(arg1, 0, 2, 0xFF, 1);
        break;
    case 0x5E:
    case 0x85:
        *(u32 *)(arg1 + 0x9C) |= 0x6000;
        break;
    case 0x8D:
        if (func_150859AC(0, 6) < 0x64) {
            *(s16 *)(arg0 + 0x18) = D_80090228;
        } else {
            *(s16 *)(arg0 + 0x18) = D_8009022C;
        }
        break;
    case 0x82:
        func_151D74B0(arg1, 6, -1, 0xFF, 1);
        break;
    }
}
typedef struct {
    void *object;
    u8 id;
} GameCoreMessage;

void func_1000FD38(void *, void *, s32);
s32 func_15033BDC();
void func_15100180(void *);
void func_151027E8(void *);
void func_15147D64(void *, u8);
void func_151BD7F4(void *);
void func_151D4668(void *);
void func_151D747C(void *);

void func_15031C14(void *arg0) {
    u8 *object;
    GameCoreMessage first;
    GameCoreMessage second;

    object = func_15083E90(*(u8 *)arg0);
    if (object != 0) {
        switch (((u8 *)arg0)[1]) {
        case 0x5A:
            if (*(u8 **)(object + 0x31C) != 0) {
                *(u16 *)(*(u8 **)(object + 0x31C) + 0x1A6) -= 0xAA;
            }
            break;
        case 0x90:
            *(u32 *)(object + 0x9C) &= ~0x70;
            break;
        case 0x8F:
            *(u32 *)(object + 0x9C) &= ~0xE00;
            break;
        case 0x37:
        case 0x4B:
        case 0x4C:
            func_1000FD38((void *)&func_15033BDC, arg0, (s32)object);
            if (((u8 *)arg0)[1] == 0x37) {
                func_15100180(object);
            }
            break;
        case 0x49:
            first.object = object;
            first.id = object[0x3B];
            func_151616D0(0x10, 0x29, (s32)&first);
            break;
        case 0x5D:
            second.object = object;
            second.id = object[0x3B];
            func_15147D64((s32 *)(s32)&second, 0x2E);
            func_151494E0((s32 *)(s32)&second, 0x2F);
            break;
        case 0x3D:
            func_151BD7F4(object);
            break;
        case 0x1A:
        case 0x1B:
        case 0x5F:
        case 0x65:
        case 0x66:
            func_151D4668(object);
            break;
        case 0x1D:
        case 0x82:
            func_151D747C(object);
            break;
        case 0x5E:
        case 0x85:
            *(u32 *)(object + 0x9C) &= ~0x6000;
            break;
        }
        switch (((u8 *)arg0)[6]) {
        case 0x16:
        case 0x63:
        case 0x89:
            func_151027E8(object);
            func_151D4668(object);
            break;
        }
    }
}
typedef struct {
    u8 pad_0[0x18];
    s16 field_18;
    u8 pad_1A[0x1E];
    s32 field_38;
    s32 field_3C;
} Game5D2C0State;

extern s32 D_800902BC[];

s32 func_15031E2C(Game5D2C0State *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = arg0->field_38;
    if (var_v0 >= 3) {
        var_v0 = 5 - var_v0;
    }
    arg0->field_18 = (s16)D_800902BC[var_v0];
    arg0->field_38 = arg0->field_38 + 1;
    if (arg0->field_38 >= 6) {
        arg0->field_38 = 0;
    }
    return 0;
}
extern f32 D_800970DC;

s32 func_15031E7C(u8 *arg0, u8 *arg1) {
    u8 *object;
    Game5D2C0Command *commands;
    f32 factor;
    f32 progress;
    u32 index;
    s32 count;

    object = *(u8 **)(arg1 + 0x2D0);
    if (object == 0) {
        return 0;
    }
    commands = **(Game5D2C0Command ***)(arg0 + 0x24);
    if (commands == 0) {
        return 0;
    }
    if (*(u16 *)(arg1 + 0x84) == 0x55) {
        factor = 1.0f;
    } else if (*(u16 *)(arg1 + 0x84) == 0x56) {
        factor = 0.0f;
    } else {
        progress = *(f32 *)(object + 8);
        if ((progress >= 0.0f) && (progress <= 120.0f)) {
            factor = progress * D_800970DC;
            factor = 1.0f - factor;
        } else {
            factor = 0.0f;
        }
    }
    index = 0;
    count = 4;
    do {
        count--;
        while (*(s8 *)&commands[index].w0 != -14) {
            index++;
        }
        if (count != 0) {
            index++;
        }
    } while (count != 0);
    commands[index].w0 = (((s32)(25.0f * factor + 2.0f)) & 0xFFF) | 0xF2002000;
    return 0;
}

extern s32 D_800902D0;
extern s32 D_800902D4;
void func_1505E060(u8 *);

s32 func_15031FC8(GameCoreNode *arg0, GameCoreNodeObject *arg1) {
    GameCoreNodeLink *linked;
    s32 id;
    s32 kind;
    s32 anim;
    GameCoreNodeLink *head;
    s32 current;
    GameCoreNodeLink *link;
    f32 end;
    s32 copy;

    linked = arg1->unk_2D0;
    id = -1;
    head = arg0->field_48;
    if (head == NULL) {
        return 0;
    }
    current = head->unk_4 & ~0x8000;
    copy = 1;
    anim = arg1->unk_84;
    switch (arg1->unk_4) {
    case 0x58:
        if (arg0->type == 0x9B) {
            arg0->index = 0x12;
        }
        switch (anim) {
        case 0x27:
            id = 3;
            break;
        case 0x28:
            id = 4;
            break;
        case 2:
            id = 1;
            break;
        case 3:
            id = 0;
            break;
        default:
            id = 0;
            if (arg0->type == 0x9B) {
                id = 3;
            }
            break;
        }
        break;
    case 0x5B:
        id = 0;
        break;
    case 0x5A:
    case 0x74:
    case 0x7A:
        if (arg1->unk_2E8 != 0) {
            arg0->field_18 = D_800902D4;
        } else {
            arg0->field_18 = D_800902D0;
        }
        switch (anim) {
        case 6:
            id = 7;
            break;
        case 38:
        case 39:
            id = 0xF;
            break;
        case 1:
        case 42:
            id = 3;
            break;
        case 0:
            id = 5;
            break;
        case 3:
            id = 6;
            break;
        case 7:
            id = 2;
            break;
        case 10:
            id = 4;
            break;
        case 15:
        case 30:
            id = 8;
            break;
        case 19:
            id = 0xD;
            break;
        case 4:
            id = 9;
            break;
        case 5:
            id = 0xA;
            break;
        case 16:
            id = 0xB;
            break;
        case 8:
            id = 0x10;
            break;
        case 20:
            id = 0xE;
            break;
        case 21:
            id = 0xE;
            break;
        case 0x50:
            id = 0x13;
            break;
        case 0x51:
            id = 0x14;
            break;
        default:
            id = 6;
            break;
        }
        break;
    default:
        switch (arg0->type) {
        case 0x9E:
            arg0->index = 9;
            arg0->child = 0x41;
            arg0->childOffset = 1;
            switch (anim) {
            case 0x1D6:
                id = 1;
                break;
            case 0x1D7:
                id = 2;
                arg0->index = 0x13;
                break;
            case 0x257:
                id = 4;
                arg0->index = 0x13;
                break;
            case 0x275:
                id = 5;
                arg0->index = 0x13;
                break;
            case 0x1D8:
                id = 3;
                break;
            }
            copy = 0;
            if (arg0->index == 0x13) {
                arg0->child = 0;
            }
            break;
        case 0x9B:
            id = 0;
            if (arg1->unk_5 == 5) {
                arg0->index = 0;
            } else if (arg1->unk_4 == 0x8B) {
                arg0->index = 6;
                switch (anim) {
                case 12:
                    id = 6;
                    break;
                case 19:
                    id = 7;
                    break;
                }
            } else {
                arg0->index = 9;
                switch (anim) {
                case 0x22E:
                    id = 5;
                    break;
                case 0x1B7:
                    id = 1;
                    break;
                case 0x1B8:
                    id = 2;
                    break;
                }
            }
            break;
        case 0x9F:
            id = 0;
            if (arg1->unk_5 == 5) {
                arg0->index = 0;
            } else if (arg1->unk_4 == 0xB5) {
                arg0->index = 0x12;
                switch (anim) {
                case 0x34:
                    id = 1;
                    break;
                case 0x35:
                    id = 2;
                    break;
                case 0x36:
                    id = 3;
                    break;
                case 0x37:
                    id = 4;
                    break;
                }
            } else {
                arg0->index = 9;
            }
            break;
        case 0x9C:
            id = 8;
            break;
        case 0x9D:
            id = 0;
            if (arg1->unk_5 == 5) {
                arg0->index = 0;
            } else if (arg1->unk_4 == 0x8B) {
                arg0->index = 6;
                switch (anim) {
                case 0x13:
                case 0x20:
                    id = 4;
                    break;
                case 0x22:
                    id = 3;
                    break;
                }
            } else {
                arg0->index = 9;
                switch (anim) {
                case 0x21C:
                    id = 1;
                    break;
                case 0x241:
                    id = 2;
                    break;
                }
            }
            break;
        case 0x9A:
            kind = arg1->unk_4;
            switch (kind) {
            case 0x87:
                arg0->index = 0x12;
                switch (anim) {
                default:
                    id = 0;
                    break;
                case 1:
                    id = 1;
                    break;
                case 5:
                    id = 2;
                    break;
                }
                break;
            case 0x99:
                arg0->index = 0x15;
                switch (anim) {
                case 20:
                    id = 3;
                    break;
                case 21:
                    id = 4;
                    break;
                case 22:
                    id = 5;
                    break;
                case 23:
                    id = 6;
                    break;
                case 24:
                    id = 7;
                    break;
                case 26:
                    id = 8;
                    break;
                case 27:
                    id = 9;
                    break;
                case 28:
                    id = 0xA;
                    break;
                case 29:
                    id = 0xB;
                    break;
                case 30:
                    id = 0xC;
                    break;
                case 31:
                    id = 0xD;
                    break;
                case 32:
                    id = 0xE;
                    break;
                case 33:
                    id = 0xF;
                    break;
                case 34:
                    id = 0x10;
                    break;
                case 35:
                    id = 0x11;
                    break;
                default:
                    id = 0;
                    break;
                }
                break;
            }
            break;
        case 0x8D:
            switch (anim) {
            default:
                id = 0;
                break;
            case 0x323:
                id = 1;
                break;
            case 0x324:
                id = 2;
                break;
            }
            break;
        case 0x8E:
            switch (anim) {
            case 0xB4:
                id = 0;
                break;
            case 0xB6:
                id = 1;
                break;
            case 0xB5:
                id = 2;
                break;
            case 0xDD:
                id = 3;
                break;
            case 0xDE:
                id = 3;
                break;
            default:
                return 1;
            }
            break;
        case 0x8F:
        case 0x90:
            switch (anim) {
            case 0xB9:
                id = 1;
                break;
            case 0xAE:
                id = 2;
                break;
            case 0xDA:
                id = 3;
                break;
            case 0x104:
                id = 4;
                break;
            case 0x107:
                id = 5;
                break;
            case 0x10B:
                id = 6;
                break;
            case 0x11E:
                id = 7;
                break;
            case 0x11F:
                id = 8;
                break;
            case 0x134:
                id = 9;
                break;
            case 0x135:
                id = 0xA;
                break;
            case 0x136:
                id = 0xB;
                break;
            case 0x13B:
                id = 0xD;
                break;
            case 0x13C:
                id = 0xE;
                break;
            case 0x145:
                id = 0xF;
                break;
            case 0x146:
                id = 0x10;
                break;
            case 0x141:
                id = 0x11;
                break;
            case 0x147:
                id = 0x12;
                break;
            case 0x14B:
                id = 0x16;
                break;
            case 0x14A:
                id = 0x15;
                break;
            case 0x149:
                id = 0x14;
                break;
            case 0x148:
                id = 0x13;
                break;
            case 0x151:
                id = 0x18;
                break;
            case 0x17F:
                id = 0x1A;
                break;
            case 0x180:
                id = 0x1B;
                break;
            case 0x181:
                id = 0x1C;
                break;
            case 0x182:
                id = 0x1D;
                break;
            case 0x186:
                id = 0x1E;
                break;
            case 0x187:
                id = 0x1F;
                break;
            case 0x189:
                id = 0x20;
                break;
            case 0x18C:
                id = 0x21;
                break;
            case 0x18D:
                id = 0x22;
                break;
            case 0x18E:
                id = 0x23;
                break;
            case 0x1A0:
                id = 0x24;
                break;
            case 0x1A3:
                id = 0x25;
                break;
            case 0x1B3:
                id = 0x26;
                break;
            case 0x1B4:
                id = 0x27;
                break;
            case 0x1B5:
                id = 0x28;
                break;
            case 0x1B6:
                id = 0x29;
                break;
            case 0x1B7:
                id = 0x2A;
                break;
            case 0x1B8:
                id = 0x2B;
                break;
            case 0x1BD:
                id = 0x2C;
                break;
            case 0x1BE:
                id = 0x2D;
                break;
            case 0x1BF:
                id = 0x2E;
                break;
            case 0x1C0:
                id = 0x2F;
                break;
            case 0x1C1:
                id = 0x30;
                break;
            case 0x1C2:
                id = 0x31;
                break;
            case 0x1C3:
                id = 0x32;
                break;
            case 0x1C4:
                id = 0x33;
                break;
            case 0x1C5:
                id = 0x34;
                break;
            case 0x1C6:
                id = 0x35;
                break;
            case 0x1C7:
                id = 0x36;
                break;
            case 0x1C8:
                id = 0x37;
                break;
            case 0x1C9:
                id = 0x38;
                break;
            case 0x1CA:
                id = 0x39;
                break;
            case 0x1D1:
                id = 0x3A;
                break;
            case 0x1D2:
                id = 0x3B;
                break;
            case 0x1D3:
                id = 0x3C;
                break;
            case 0x1D5:
                id = 0x3D;
                break;
            case 0x1D9:
                id = 0x3E;
                break;
            case 0x1DA:
                id = 0x3F;
                break;
            case 0x1DB:
                id = 0x40;
                break;
            case 0x1E3:
                id = 0x41;
                break;
            case 0x1E4:
                id = 0x42;
                break;
            case 0x1E5:
                id = 0x43;
                break;
            case 0x1E6:
                id = 0x44;
                break;
            case 0x1E7:
                id = 0x45;
                break;
            case 0x1E8:
                id = 0x47;
                break;
            case 0x1E9:
                id = 0x44;
                break;
            case 0x1F0:
                id = 0x48;
                break;
            case 0x1F1:
                id = 0x49;
                break;
            case 0x1F2:
                id = 0x4A;
                break;
            case 0x201:
                id = 0x4B;
                break;
            case 0x202:
                id = 0x4D;
                break;
            case 0x203:
                id = 0x4E;
                break;
            case 0x204:
                id = 0x4F;
                break;
            case 0x200:
                id = 0x50;
                break;
            case 0x205:
                id = 0x51;
                break;
            case 0x208:
                id = 0x52;
                break;
            case 0x209:
                id = 0x53;
                break;
            case 0x20A:
                id = 0x54;
                break;
            case 0x20B:
                id = 0x55;
                break;
            case 0x20C:
                id = 0x56;
                break;
            case 0x211:
                id = 0x57;
                break;
            case 0x212:
                id = 0x58;
                break;
            case 0x216:
                id = 0x59;
                break;
            case 0x217:
                id = 0x5A;
                break;
            case 0x218:
                id = 0x5B;
                break;
            case 0x219:
                id = 0x5C;
                break;
            case 0x21A:
                id = 0x5D;
                break;
            case 0x21B:
                id = 0x5E;
                break;
            case 0xA8:
                id = 0x5F;
                break;
            case 0x1FD:
                id = 0x4C;
                break;
            case 0x228:
                id = 0x62;
                break;
            case 0x22E:
                id = 0x63;
                break;
            case 0x22F:
                id = 0x64;
                break;
            case 0x232:
                id = 0x61;
                break;
            case 0x220:
                id = 0x60;
                break;
            case 0x23A:
                id = 0x65;
                break;
            case 0x23B:
                id = 0x66;
                break;
            case 0x24D:
                id = 0x6E;
                break;
            case 0x21C:
                id = 0x6F;
                break;
            case 0x241:
                id = 0x70;
                break;
            case 0x23C:
                id = 0x67;
                break;
            case 0x24B:
                id = 0x6D;
                break;
            case 0x24A:
                id = 0x6C;
                break;
            case 0x249:
                id = 0x6B;
                break;
            case 0x248:
                id = 0x6A;
                break;
            case 0x246:
                id = 0x69;
                break;
            case 0x245:
                id = 0x68;
                break;
            case 0x25C:
                id = 0x71;
                break;
            case 0x25D:
                id = 0x72;
                break;
            case 0x25E:
                id = 0x73;
                break;
            case 0x260:
                id = 0x74;
                break;
            case 0x266:
                id = 0x77;
                break;
            case 0x267:
                id = 0x78;
                break;
            case 0x268:
                id = 0x79;
                break;
            case 0x26A:
                id = 0x7A;
                break;
            case 0x26B:
                id = 0x7B;
                break;
            case 0x26C:
                id = 0x7C;
                break;
            case 0x26D:
                id = 0x7D;
                break;
            case 0x275:
                id = 0x7E;
                break;
            case 0x1D6:
                id = 0x7F;
                break;
            case 0x1D7:
                id = 0x86;
                break;
            case 0x1D8:
                id = 0x85;
                break;
            case 0x276:
                id = 0x80;
                break;
            case 0x277:
                id = 0x81;
                break;
            case 0x278:
                id = 0x82;
                break;
            case 0x265:
                id = 0x76;
                break;
            case 0x27F:
                id = 0x83;
                break;
            case 0x280:
                id = 0x84;
                break;
            case 0x281:
                id = 0x87;
                break;
            case 0x282:
                id = 0x88;
                break;
            case 0x290:
                id = 0x89;
                break;
            case 0x291:
                id = 0x8A;
                break;
            case 0x292:
                id = 0x8B;
                break;
            case 0x293:
                id = 0x8C;
                break;
            case 0x294:
                id = 0x8D;
                break;
            case 0x295:
                id = 0x8E;
                break;
            case 0x298:
                id = 0x8F;
                break;
            case 0x29A:
                id = 0x90;
                break;
            case 0x29B:
                id = 0x91;
                break;
            case 0x29C:
                id = 0x92;
                break;
            case 0x29D:
                id = 0x93;
                break;
            case 0x2A9:
                id = 0x94;
                break;
            case 0x2AA:
                id = 0x95;
                break;
            case 0x2AC:
                id = 0x96;
                break;
            case 0x2AD:
                id = 0x97;
                break;
            case 0x2AE:
                id = 0x98;
                break;
            case 0x2AF:
                id = 0x99;
                break;
            case 0x2B0:
                id = 0x9A;
                break;
            case 0x2B2:
                id = 0x9B;
                break;
            case 0x2B3:
                id = 0x9C;
                break;
            case 0x2B4:
                id = 0x9D;
                break;
            case 0x2B5:
                id = 0x9E;
                break;
            case 0x2B6:
                id = 0x9F;
                break;
            case 0x2B8:
                id = 0xA0;
                break;
            case 0x2B9:
                id = 0xA1;
                break;
            case 0x2BA:
                id = 0xA2;
                break;
            case 0x2BB:
                id = 0xA3;
                break;
            case 0x2BC:
                id = 0xA4;
                break;
            case 0x2BD:
                id = 0xA5;
                break;
            case 0x2BE:
                id = 0xA6;
                break;
            case 0x2BF:
                id = 0xA7;
                break;
            case 0x2C0:
                id = 0xA8;
                break;
            case 0x2C1:
                id = 0xA9;
                break;
            case 0x2C4:
                id = 0xAA;
                break;
            case 0x2CF:
                id = 0xAB;
                break;
            case 0x2DA:
                id = 0xAC;
                break;
            case 0x2DB:
                id = 0xAD;
                break;
            case 0x2DD:
                id = 0xAE;
                break;
            case 0x2DC:
                id = 0xAF;
                break;
            case 0x2D9:
                id = 0xB0;
                break;
            case 0x2DF:
                id = 0xB1;
                break;
            case 0x2E0:
                id = 0xB2;
                break;
            case 0x2E1:
                id = 0xB3;
                break;
            case 0x2E2:
                id = 0xB4;
                break;
            case 0x2E3:
                id = 0xB5;
                break;
            case 0x2EC:
                id = 0xB6;
                break;
            case 0x2ED:
                id = 0xB7;
                break;
            case 0x2EE:
                id = 0xB8;
                break;
            case 0x2EF:
                id = 0xB9;
                break;
            case 0x2F0:
                id = 0xBA;
                break;
            case 0x2F1:
                id = 0xBB;
                break;
            case 0x2F8:
                id = 0xBC;
                break;
            case 0x2F9:
                id = 0xBD;
                break;
            case 0x301:
                id = 0xBE;
                break;
            case 0x304:
                id = 0xBF;
                break;
            case 0x305:
                id = 0xC0;
                break;
            case 0x306:
                id = 0xC1;
                break;
            case 0x307:
                id = 0xC2;
                break;
            case 0x308:
                id = 0xC3;
                break;
            case 0x309:
                id = 0xC4;
                break;
            case 0x30A:
                id = 0xC5;
                break;
            case 0x30B:
                id = 0xC6;
                break;
            case 0x30C:
                id = 0xC7;
                break;
            case 0x30D:
                id = 0xC8;
                break;
            case 0x30E:
                id = 0xC9;
                break;
            case 0x30F:
                id = 0xCA;
                break;
            case 0x314:
                id = 0xCB;
                break;
            case 0x315:
                id = 0xCC;
                break;
            case 0x316:
                id = 0xCD;
                break;
            case 0x317:
                id = 0xCE;
                break;
            case 0x318:
                id = 0xCF;
                break;
            case 0x319:
                id = 0xD0;
                break;
            case 0x31C:
                id = 0xD1;
                break;
            case 0x31D:
                id = 0xD2;
                break;
            case 0x31E:
                id = 0xD3;
                break;
            case 0x320:
                id = 0xD4;
                break;
            case 0x31F:
                id = 0xD5;
                break;
            case 0x321:
                id = 0xD6;
                break;
            case 0x322:
                id = 0xD7;
                break;
            case 0x323:
                id = 0xD8;
                break;
            case 0x324:
                id = 0xD9;
                break;
            case 0x326:
                id = 0xDA;
                break;
            case 0x327:
                id = 0xDB;
                break;
            case 0x328:
                id = 0xDC;
                break;
            case 0x32B:
                id = 0xDD;
                break;
            case 0x32C:
                id = 0xDE;
                break;
            case 0x32D:
                id = 0xDF;
                break;
            case 0x32E:
                id = 0xE0;
                break;
            case 0x32F:
                id = 0xE1;
                break;
            case 0x330:
                id = 0xE2;
                break;
            case 0x331:
                id = 0xE3;
                break;
            case 0x332:
                id = 0xE4;
                break;
            case 0x333:
                id = 0xE5;
                break;
            case 0x334:
                id = 0xE6;
                break;
            case 0x335:
                id = 0xE7;
                break;
            case 0x345:
                id = 0xE8;
                break;
            case 0x347:
                id = 0xEA;
                break;
            case 0x348:
                id = 0xEB;
                break;
            case 0x349:
                id = 0xEC;
                break;
            case 0x34A:
                id = 0xED;
                break;
            case 0x34B:
                id = 0xEE;
                break;
            case 0x34C:
                id = 0xEF;
                break;
            case 0x34D:
                id = 0xF0;
                break;
            case 0x240:
                id = 0xE9;
                break;
            default:
                id = 0;
                break;
            }
            break;
        case 0x83:
            switch (anim) {
            case 0x5E:
                id = 0;
                break;
            case 0x5F:
            case 0xFA:
                id = 1;
                break;
            case 0x60:
                id = 2;
                break;
            case 0xB3:
                id = 3;
                break;
            default:
                return 1;
            }
            break;
        case 0x85:
            if (anim == 0x13E) {
                id = 5;
            } else if (anim == 0x13F) {
                id = 4;
            } else if (anim == 0x7C) {
                id = 2;
            } else if (arg1->unk_3C > 0.0f) {
                id = 1;
            } else {
                id = 0;
            }
            break;
        case 0x88:
            switch (anim) {
            default:
                id = 2;
                break;
            case 0x11:
                id = 0;
                break;
            case 0x26:
                id = 1;
                break;
            }
            break;
        case 0x98:
            if (arg1->unk_4 == 0x8B) {
                arg0->index = 6;
                id = 5;
                break;
            }
            switch (anim) {
            case 0x12C:
                id = 0;
                break;
            case 0x12D:
                id = 3;
                break;
            case 0x142:
                id = 4;
                break;
            case 0x12E:
            case 0x358:
                id = 2;
                break;
            case 0x2AA:
                id = 6;
                break;
            default:
                return 1;
            }
            break;
        case 0x87:
            switch (anim) {
            case 0x172:
                id = 0;
                break;
            case 0x174:
                id = 2;
                break;
            case 0x17A:
                id = 3;
                break;
            case 0x171:
            case 0x173:
                id = 1;
                break;
            default:
                return 1;
            }
            break;
        case 0x89:
            if (arg1->unk_5 == 5) {
                id = 3;
                arg0->index = 0;
                break;
            }
            switch (anim) {
            case 0x49:
                id = 0;
                arg0->index = 9;
                break;
            case 0x47:
                id = 1;
                arg0->index = 9;
                break;
            case 0x81:
                id = 2;
                arg0->index = 0x13;
                break;
            default:
                return 1;
            }
            break;
        case 0x91:
            if (arg1->unk_5 == 5) {
                arg0->index = 0;
                if (arg1->unk_24 == 0.0f) {
                    id = 3;
                } else {
                    id = 0;
                }
            } else {
                arg0->index = 0xE;
                switch (anim) {
                default:
                    id = 4;
                    break;
                case 0x12:
                    id = 2;
                    break;
                case 0x10:
                    id = 1;
                    break;
                }
            }
            break;
        }
        break;
    }
    if (id != -1) {
        link = arg0->field_48;
        func_1503F5B8((struct Game6C960Actor *)link, 0, id, 0.0f, 0.0f, 1);
    }
    if (linked != NULL) {
        head = arg0->field_48;
        if (id == current && linked->unk_3C == 0x3FF) {
            func_1505E060((u8 *)head);
            head = arg0->field_48;
        }
        head->unk_8 = linked->unk_8;
        head = arg0->field_48;
        // rom-evidence: beqz t1 at 0x15033144 tests copy before the unk_39/unk_215 tests
        if (!copy) { // RULE-EXCEPTION: empty test, the ROM keeps id in a2 and head in a3; 2903 with `copy && (...)`
        } else if (head->unk_39 != 0 || head->unk_215 == 0) {
            head->unk_3A = linked->unk_3A;
            arg0->field_48->unk_3C = linked->unk_3C;
            head = arg0->field_48;
        }
        end = head->unk_18 - 1.0f;
        if (end <= head->unk_8) {
            head->unk_8 = end;
        }
    }
    return 0;
}

s32 func_150331B8(void *arg0, void *arg1) {
    void *temp_v0;
    u8 *state;
    s32 temp_t7;
    f32 temp_fv0;

    temp_v0 = *(void **)((u8 *)arg1 + 0x2D0);
    state = *(u8 **)((u8 *)arg0 + 0x48);
    if (state == NULL) {
        return 0;
    }
    temp_t7 = *(s32 *)((u8 *)arg1 + 0x2E4) & 0xFF;
    if (temp_t7 != 0xFF) {
        func_1503F5B8(state, 0, temp_t7, 1.0f, 0.0f, 1);
    }
    if (temp_v0 != NULL) {
        *(f32 *)(*(u8 **)((u8 *)arg0 + 0x48) + 8) = *(f32 *)((u8 *)temp_v0 + 8);
        state = *(u8 **)((u8 *)arg0 + 0x48);
        temp_fv0 = *(f32 *)(state + 0x18);
        if (temp_fv0 <= *(f32 *)(state + 8)) {
            *(f32 *)(state + 8) = temp_fv0 - 1.0f;
        }
    }
    return 0;
}

s32 func_1503327C(void *arg0, s32 arg1) {
    void *var_s0;

    var_s0 = *(void **)((u8 *)arg0 + 0x48);
    if (var_s0 == 0) {
        return 0;
    }
    if ((*(u16 *)((u8 *)var_s0 + 4) & 0x8000) != 0x8000) {
        func_1503F5B8(var_s0, 0, 0, 1.0f, 0.0f, 1);
        var_s0 = *(void **)((u8 *)arg0 + 0x48);
    }
    if ((*(f32 *)((u8 *)var_s0 + 0x18) - 1.0f) <= *(f32 *)((u8 *)var_s0 + 8)) {
        return 1;
    }
    return 0;
}
extern s32 D_800BE9E4;
extern u8 D_800C35EA[2];

s32 func_15033328(void *arg0, void *arg1) {
    if (D_800C35EA[0] == 1) {
        return 0;
    }
    if ((*(u8 *)((u8 *)arg1 + 0xAD) == 0) && (*(f32 *)((u8 *)arg1 + 0x118) < *(f32 *)((u8 *)arg1 + 0x180))) {
        if (*(s32 *)((u8 *)arg0 + 0x38) > D_800BE9E4) {
            *(s32 *)((u8 *)arg0 + 0x38) = (s32) (*(s32 *)((u8 *)arg0 + 0x38) - D_800BE9E4);
            return 0;
        }
        return 1;
    }
    *(s32 *)((u8 *)arg0 + 0x38) = 0x1E;
    return 0;
}
extern f32 D_80097B68;

s32 func_150333A8(void *arg0, void *arg1) {
    void *temp_v0;

    if (D_800C35EA[0] == 1) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg1 + 0xAD) != 0) {
        temp_v0 = *(void **)((u8 *)arg1 + 0x31C);
        if (temp_v0 != 0) {
            *(s8 *)((u8 *)temp_v0 + 0x11A) = 0;
        }
        return 1;
    }
    if ((D_80097B68 != *(f32 *)((u8 *)arg1 + 0x118)) && (*(f32 *)((u8 *)arg1 + 0x18) < (*(f32 *)((u8 *)arg1 + 0x118) + 300.0f))) {
        *(s8 *)((u8 *)arg0 + 3) = 0;
    } else {
        *(u8 *)((u8 *)arg0 + 3) = 0xFF;
    }
    return 0;
}
extern s32 D_800BE9E4;

s32 func_15033440(void *arg0, void *arg1) {
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 1);
    switch (temp_v0) {
    case 0x27:
    case 0x35:
        if (*(u8 *)((u8 *)arg1 + 5) == 5) {
            *(s8 *)((u8 *)arg0 + 2) = 0;
            *(s16 *)((u8 *)arg0 + 0x22) = (s16) (*(s16 *)((u8 *)arg0 + 0x22) + (D_800BE9E4 * 0xAAA));
        }
        break;
    case 0x29:
        if (*(u8 *)((u8 *)arg1 + 5) == 5) {
            *(s8 *)((u8 *)arg0 + 2) = 0;
        }
        break;
    }
    return 0;
}
s32 func_150334B8(u8 *arg0, void *arg1) {
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_t2;
    s32 temp_t4;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a1;
    s32 var_t1;
    s32 var_t3;
    u8 *var_v0;
    s32 var_v1;
    u8 *temp_a2;

    var_v0 = 0;
    var_v1 = 0;
    var_a1 = 0;
    if (*(u8 *)((u8 *)arg0 + 1) == 0x37) {
        var_v1 = 4;
        var_a1 = -0x64;
        var_v0 = (void *)(**(s32 **)((u8 *)arg0 + 0x24));
    }
    if (var_v0 != 0) {
        var_a0 = 0;
        if (var_v1 != 0) {
            do {
                var_v1 -= 1;
                if (*(s8 *)((var_a0 << 3) + (s32)var_v0) != -0xE) {
                    do {
                        var_a0 += 1;
                    } while (*(s8 *)((var_a0 << 3) + (s32)var_v0) != -0xE);
                }
                if (var_v1 != 0) {
                    var_a0 += 1;
                }
            } while (var_v1 != 0);
        }
        temp_a2 = var_v0;
        temp_a2 += var_a0 << 3;
        var_v1 = *(s32 *)((u8 *)temp_a2 + 0);
        temp_a3 = *(s32 *)((u8 *)temp_a2 + 4);
        temp_t0 = ((temp_a3 >> 0xC) & 0xFFF) + 2;
        temp_t2 = var_t1 = ((var_v1 >> 0xC) & 0xFFF) + var_a1;
        temp_t4 = var_t3 = var_v1 & 0xFFF;
        if (temp_t2 >= temp_t0) {
            var_t1 = temp_t2 - temp_t0;
        }
        if (var_t1 < 0) {
            var_t1 += temp_t0;
        }
        temp_v0 = (temp_a3 & 0xFFF) + 2;
        if (temp_t4 >= temp_v0) {
            var_t3 = temp_t4 - temp_v0;
        }
        if (var_t3 < 0) {
            var_t3 += temp_v0;
        }
        *(s32 *)((u8 *)temp_a2 + 0) = (s32) (((var_t1 & 0xFFF) << 0xC) | 0xF2000000 | (var_t3 & 0xFFF));
    }
    return 0;
}
void func_1503E5F8(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15048B10(u8 *, void *);
void func_150A7A48(void *, void *, void *);
void func_150A9B0C(void *, f32, f32, s32, f32, f32, f32);
void func_151EFEB8(void *, s32);
s32 func_15083568(s32, s32, f32, s32);

void *func_150335C8(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    void *sp164;
    u8 sp124[0x40];
    f32 spE4[16];
    f32 spA4[16];
    u8 sp64[0x40];
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    u32 sp54;
    u32 sp50;
    u32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 temp_fv0;
    void *temp_v0;

    if (*(s32 *)((u8 *)arg1 + 0x1D4) == 0) {
        return 0;
    }
    temp_v0 = (void *)func_15083568((s32)arg1, arg2, 1.0f, 0);
    sp164 = temp_v0;
    if (temp_v0 != 0) {
        *(s8 *)((u8 *)temp_v0 + 2) = (s8) arg3;
        *(f32 *)((u8 *)temp_v0 + 0x40) = (f32) *(f32 *)((u8 *)arg0 + 0x14C);
        if (arg4 != 0) {
            *(u8 *)((u8 *)temp_v0 + 0x16) = (u8) (*(u8 *)((u8 *)temp_v0 + 0x16) & 0xFFFB);
        } else {
            *(u8 *)((u8 *)temp_v0 + 0x16) = (u8) (*(u8 *)((u8 *)temp_v0 + 0x16) | 4);
        }
        func_151EFEB8(sp124, *(s32 *)((u8 *)arg1 + 0x1D4) + (arg3 << 6));
        func_15048B10(sp124, spE4);
        temp_fv0 = *(f32 *)((u8 *)arg0 + 0x14C);
        func_150A9B0C(spA4, *(f32 *)((u8 *)arg0 + 0xB8), *(f32 *)((u8 *)arg0 + 0x40), *(s32 *)((u8 *)arg0 + 0xC4), temp_fv0, *(f32 *)((u8 *)arg0 + 0x150), temp_fv0);
        spA4[12] = *(f32 *)((u8 *)arg0 + 0x14);
        spA4[13] = *(f32 *)((u8 *)arg0 + 0x18);
        spA4[14] = *(f32 *)((u8 *)arg0 + 0x1C);
        spA4[3] = 0.0f;
        spA4[7] = 0.0f;
        spA4[11] = 0.0f;
        spA4[15] = 1.0f;
        func_150A7A48(spA4, spE4, sp64);
        func_1503E5F8(sp64, (s32) &sp60, (s32) &sp5C, (s32) &sp58, (s32) &sp48, (s32) &sp44, (s32) &sp40, (s32) &sp54, (s32) &sp50, (s32) &sp4C);
        if (arg5 != 0) {
            sp58 = 0.0f;
            sp5C = 0.0f;
            sp60 = 0.0f;
        }
        func_15030D54(sp164, sp60, sp5C, sp58, sp48, sp44, sp40);
        return sp164;
    }
    return 0;
}
s32 func_1503378C(void *arg0, void *arg1) {
    u16 temp_v0;

    temp_v0 = *(u16 *)((u8 *)arg1 + 0x84);
    if ((*(u8 *)((u8 *)arg0 + 1) == 0x11) && ((temp_v0 == 0x3E) || (temp_v0 == 0x3D) || (temp_v0 == 0x41) || (temp_v0 == 0xD9) || (temp_v0 == 0x138) || (temp_v0 == 0x139))) {
        return 0;
    }
    return 1;
}
extern s32 D_800BE9E4;
extern s32 D_800902FC[];

s32 func_150337E4(Game5D2C0State *arg0, s32 arg1) {
    arg0->field_38 += D_800BE9E4;
    if (arg0->field_38 >= 0x10) {
        arg0->field_38 = 0;
        arg0->field_3C ^= 1;
    }
    arg0->field_18 = D_800902FC[arg0->field_3C];
    return 0;
}
void func_151027E8(void *);
s32 func_151026BC(void *, s16, s32, u8, u8, s32);

s32 func_15033838(u8 *arg0, u8 *arg1) {
    s32 mode;
    s32 valid;
    u8 *object;
    u8 *object2;

    valid = 0;
    if (arg0[6] == 0x16) {
        mode = 4;
        if (*(u16 *)(arg1 + 0x84) == 0x165) {
            valid = 1;
        }
    } else if (arg0[6] == 0x89) {
        mode = 6;
        if ((*(u16 *)(arg1 + 0x84) == 0x221 || *(u16 *)(arg1 + 0x84) == 0x223 ||
             *(u16 *)(arg1 + 0x84) == 0x31B) &&
            (*(u8 **)(arg1 + 0x31C))[0x198] == 2) {
            valid = 1;
        }
    } else {
        mode = 5;
        if (*(u16 *)(arg1 + 0x84) == 0x157) {
            valid = 1;
        }
    }
    if (*(s32 *)(arg0 + 0x38) == 0) {
        if ((valid != 0) &&
            ((object = *(u8 **)(arg1 + 0x31C), object[0x197] != 0) || (mode == 6)) &&
            ((*(u16 *)(object + 0x8A) & 0x2000) == 0x2000) &&
            (*(u16 *)(object + 0x19E) == 0)) {
            *(s32 *)(arg0 + 0x38) = 1;
            func_151026BC(arg1, -1, mode, 1, 0xFF, 1);
        }
    } else if ((valid == 0) ||
               (object2 = *(u8 **)(arg1 + 0x31C),
                ((*(u16 *)(object2 + 0x8A) & 0x2000) == 0)) ||
               ((object2[0x197] == 0) && (mode != 6))) {
        *(s32 *)(arg0 + 0x38) = 0;
        func_151027E8(arg1);
    }
    return 0;
}
s32 func_150334B8(u8 *, void *);
void func_1000FD38(void *, void *, s32);
s32 func_15033BDC();
extern u8 D_800BEA0C;

s32 func_150339C8(u8 *arg0, void *arg1) {
    func_150334B8(arg0, arg1);
    if (D_800C35EA[0] != 1) {
        if (D_800BEA0C != 0) {
            if (*(s32 *)(arg0 + 0x3C) != 0) {
                func_1000FD38((void *)&func_15033BDC, arg0, (s32)arg1);
            }
            *(s32 *)(arg0 + 0x3C) = 0;
        } else if (*(s32 *)(arg0 + 0x3C) == 0) {
            *(s32 *)(arg0 + 0x3C) = func_1000FA64(
                0x448, (s16)(s32)*(f32 *)((u8 *)arg1 + 0x14),
                (s16)(s32)*(f32 *)((u8 *)arg1 + 0x18),
                (s16)(s32)*(f32 *)((u8 *)arg1 + 0x1C),
                0x7D00, 0x3E8, 0x1F4, (void *)&func_15033BDC,
                arg0, arg1, 0, 0) | 0x80000000;
        }
    }
    return 0;
}
void func_1508B20C(f32, f32, f32, s32);
s32 func_15033BDC();
extern u8 D_800BE616;

s32 func_15033AD8(void *arg0, void *arg1) {
    s32 temp_v0;

    if (D_800BE616 != 0) {
        func_1508B20C(*(f32 *)((u8 *)arg1 + 0x14),
                      *(f32 *)((u8 *)arg1 + 0x18),
                      *(f32 *)((u8 *)arg1 + 0x1C), 0x44610000);
    }
    if (*(s32 *)((u8 *)arg0 + 0x38) == 0) {
        temp_v0 = *(s32 *)((u8 *)arg0 + 0x3C);
        if (temp_v0 < 0x1E) {
            *(s32 *)((u8 *)arg0 + 0x3C) = temp_v0 + D_800BE9E4;
        } else {
            *(s32 *)((u8 *)arg0 + 0x3C) = func_1000FA64(
                0x513, (s16)(s32)*(f32 *)((u8 *)arg1 + 0x14),
                (s16)(s32)*(f32 *)((u8 *)arg1 + 0x18),
                (s16)(s32)*(f32 *)((u8 *)arg1 + 0x1C),
                0x7D00, 0x3E8, 0x1F4, &func_15033BDC,
                arg0, arg1, 0, 0);
            *(s32 *)((u8 *)arg0 + 0x38) = 0x513;
        }
    }
    return 0;
}
typedef struct {
    u8 pad_0;
    u8 type;
    u8 pad_2[0x36];
    s32 sound;
    s32 handle;
} GameCoreSoundOwner;

typedef struct {
    u8 pad_0[0x19C];
    u16 timer;
} GameCoreSoundChild;

typedef struct {
    s32 active;
    u8 pad_4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad_20[0x64];
    u16 kind;
    u8 pad_86[0x296];
    GameCoreSoundChild *child;
} GameCoreSoundActor;

typedef struct {
    u8 pad_0[2];
    s16 x;
    s16 y;
    s16 z;
    u8 pad_8[0x10];
    GameCoreSoundOwner *owner;
    GameCoreSoundActor *actor;
    u8 pad_20[4];
    u16 sound;
} GameCoreSoundHandle;

void func_10010FFC(s32, s32, s32, s32, s32, void *);
void func_100111C8(s32, void *);

s32 func_15033BDC(GameCoreSoundHandle *arg0, s32 arg1, s32 *arg2,
                  s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    GameCoreSoundOwner *owner;
    GameCoreSoundActor *actor;
    GameCoreSoundChild *child;
    s32 sound;
    s32 previousSound;
    u16 handle;

    owner = arg0->owner;
    actor = arg0->actor;
    if ((owner != 0) && (actor != 0) && (actor->active != 0)) {
        arg0->x = (s16)(s32)actor->x;
        arg0->y = (s16)(s32)actor->y;
        arg0->z = (s16)(s32)actor->z;
        if (*arg2 != 0) {
            if (owner->type == 0x37) {
                u16 kind;

                previousSound = owner->sound;
                kind = actor->kind;
                sound = -1;
                if ((kind != (previousSound & 0xFFFF)) && (kind == 0x15F)) {
                    sound = (func_150ADA20() & 3) + 0x444;
                }
                if (sound != -1) {
                    func_10010FFC(0, sound, 0x5DC0, 0, 0, actor);
                }
                owner->sound = actor->kind;
            } else {
                child = actor->child;
                if ((child != 0) && (child->timer < 0x78) && (owner->sound == 0x513)) {
                    owner->sound = 0x3A1;
                    owner->handle = func_1000FA64(
                        0x3A1, (s16)(s32)actor->x, (s16)(s32)actor->y,
                        (s16)(s32)actor->z, 0x7D00, 0x3E8, 0x1F4,
                        (void *)&func_15033BDC, owner, actor, 0, 0);
                    return 1;
                }
            }
            return 0;
        }
        if (owner->type == 0x37) {
            handle = arg0->sound;
            if (handle != 0) {
                func_100111C8(handle, arg0);
                arg0->sound = 0;
            }
            *arg6 = 0;
            return 0;
        }
    }
    return 1;
}
s32 func_15033E00(s32 arg0, void *arg1) {
    if (*(u8 *)((u8 *)arg1 + 5) == 3) {
        return 1;
    }
    return 0;
}
extern struct GameCoreNode *D_800C3EE0;

s32 func_15033E28(void *arg0, void **arg1) {
    s32 var_v1;
    void *temp_v0;
    void *var_a0;

    var_v1 = 0;
    if (D_800C3EE0 == 0) {
        return 0;
    }
    var_a0 = D_800C3EE0;
    if (D_800C3EE0 != 0) {
        do {
            temp_v0 = *(void **)((u8 *)var_a0 + 0x54);
            if (*(u8 *)((u8 *)arg0 + 0x3B) == *(u8 *)var_a0) {
                arg1[var_v1] = var_a0;
                var_v1 += 1;
            }
            var_a0 = temp_v0;
        } while (temp_v0 != 0);
    }
    return var_v1;
}

void *func_15033E84(void *arg0) {
    void *temp_v0;
    void *var_v1;

    var_v1 = D_800C3EE0;
    while (var_v1 != 0) {
        temp_v0 = *(void **)((u8 *)var_v1 + 0x54);
        if (*(u8 *)((u8 *)arg0 + 0x3B) == *(u8 *)((u8 *)var_v1 + 0)) {
            return var_v1;
        }
        var_v1 = temp_v0;
    }
    return 0;
}
void func_15033EC4(s32 arg0, s32 arg1) {
    GameCoreNode *next;
    GameCoreNode *node;

    node = D_800C3EE0;
    if (node != NULL) {
        do {
            next = node->next;
            if (arg0 == node->owner) {
                node->owner = arg1;
            } else if (arg1 == node->owner) {
                node->owner = arg0;
            }
            node = next;
        } while (next != NULL);
    }
}
extern u8 D_800C35EA[2];

s32 func_15033F0C(s32 arg0, void *arg1) {
    void *temp_v1;

    if (D_800C35EA[0] == 1) {
        return 0;
    }
    temp_v1 = *(void **)((u8 *)arg1 + 0x31C);
    if ((temp_v1 != 0) && (*(u8 *)((u8 *)temp_v1 + 0x78) != 9) && (*(u8 *)((u8 *)temp_v1 + 0x11A) != 3)) {
        *(u8 *)((u8 *)temp_v1 + 0x11A) = 0U;
        return 1;
    }
    return 0;
}
s32 func_15033F70(s32 arg0, void *arg1) {
    u8 temp_v0;
    void *temp_v1;

    if (D_800C35EA[0] == 1) {
        return 0;
    }
    temp_v1 = *(void **)((u8 *)arg1 + 0x31C);
    if (temp_v1 != 0) {
        temp_v0 = *(u8 *)((u8 *)temp_v1 + 0x78);
        if ((temp_v0 != 0xC) && (temp_v0 != 0x16) && (*(u8 *)((u8 *)temp_v1 + 0x11A) != 3)) {
            *(u8 *)((u8 *)temp_v1 + 0x11A) = 0U;
            return 1;
        }
    }
    return 0;
}

/*
 * This unit's .data section from 0x800841C0 to 0x80084224 plus end-of-object padding to
 * 0x80084230 (one end fixed): the node callbacks func_15030468 calls by a node's
 * non-zero callback byte (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef s32 (*Game5D2C0NodeCallback)(GameCoreNode *, GameCoreNodeObject *);
Game5D2C0NodeCallback D_800841C0[] = {
    NULL, (Game5D2C0NodeCallback)func_150D82BC, (Game5D2C0NodeCallback)func_15031E2C,
    (Game5D2C0NodeCallback)func_15031E7C, (Game5D2C0NodeCallback)func_150F56B0,
    (Game5D2C0NodeCallback)func_15031FC8, (Game5D2C0NodeCallback)func_1503327C,
    (Game5D2C0NodeCallback)func_15033328, (Game5D2C0NodeCallback)func_150C73E0,
    (Game5D2C0NodeCallback)func_150331B8, (Game5D2C0NodeCallback)func_150C8730,
    (Game5D2C0NodeCallback)func_15033440, (Game5D2C0NodeCallback)func_150DFDD0,
    (Game5D2C0NodeCallback)func_150334B8, (Game5D2C0NodeCallback)func_1503378C,
    (Game5D2C0NodeCallback)func_150337E4, (Game5D2C0NodeCallback)func_15033838,
    (Game5D2C0NodeCallback)func_150339C8, (Game5D2C0NodeCallback)func_15033AD8,
    (Game5D2C0NodeCallback)func_150D83D8, (Game5D2C0NodeCallback)func_15033E00,
    (Game5D2C0NodeCallback)func_150F5A54, (Game5D2C0NodeCallback)func_150333A8,
    (Game5D2C0NodeCallback)func_15033F0C, (Game5D2C0NodeCallback)func_15033F70,
};

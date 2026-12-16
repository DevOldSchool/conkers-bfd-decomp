#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/characterflamethrower.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_characterflamethrower.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15195AA8
 * - func_15196B4C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

extern f32 D_800A8AA4;
extern struct CharacterFlamethrowerListNode *D_800E08E0;
extern struct CharacterFlamethrowerListNode *D_800E08E4;
extern struct CharacterFlamethrowerListNode *D_800E08E8;
extern struct CharacterFlamethrowerListNode *D_800E08EC;
extern s32 D_800E08F0;

struct CharacterFlamethrowerActor;
void func_1519CDB0(struct CharacterFlamethrowerActor *arg0, f32 arg1, s32 arg2);
void func_10010F30(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void (*D_8008F88C[])(void *);
extern void (*D_8008F898[])(void *);
extern void (*D_8008F8B4[])(void *);
extern void (*D_8008F8C0[])(void);
void func_15199980(void *arg0);
void func_100111C8(u16 arg0);
struct CharacterFlamethrowerPanel;
struct CharacterFlamethrowerPanel *func_15195DD4(s32, s32, s32, s32, s32, s32, s32);

typedef struct CharacterFlamethrowerDispatch {
    char pad0[0x18];
    struct CharacterFlamethrowerBinding *bindings;
    s32 unk1C;
} CharacterFlamethrowerDispatch;

typedef struct CharacterFlamethrowerIdentityLink {
    char unk_0[0x23D];
    u8 unk_23D;
} CharacterFlamethrowerIdentityLink;

typedef struct CharacterFlamethrowerIdentityCounter {
    char unk_0[0x58];
    u8 unk_58;
    char unk_59[0x151];
    s16 unk_1AA;
} CharacterFlamethrowerIdentityCounter;

typedef struct CharacterFlamethrowerIdentity {
    s32 unk_0;
    char unk_4[0x10];
    Vec3f position;
    char pad20[0x1B];
    u8 unk3B;
    char unk_3C[0x38];
    u8 unk_74;
    char unk_75;
    u16 unk76;
    char pad78[0xC];
    u16 unk84;
    char unk_86[0x14E];
    s32 unk_1D4;
    char unk_1D8[0x120];
    u16 unk_2F8;
    char unk_2FA[0x1E];
    CharacterFlamethrowerIdentityLink *unk_318;
    CharacterFlamethrowerIdentityCounter *unk_31C;
} CharacterFlamethrowerIdentity;

typedef struct CharacterFlamethrowerSlot {
    char pad0[0x14];
    u8 active;
} CharacterFlamethrowerSlot;

typedef struct CharacterFlamethrowerEmitter {
    f32 rate;
    f32 rate_range;
    s16 life;
    s16 life_range;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    s16 unk80;
    s16 unk82;
    f32 unk84;
    u8 unk88;
    u8 unk89;
    char pad8A[2];
    f32 unk8C;
} CharacterFlamethrowerEmitter;

typedef struct CharacterFlamethrowerSmokeEmitter {
    Vec3f offset;
    f32 rate;
    f32 rate_range;
    s32 fade;
    s32 fade_range;
    s16 life;
    s16 life_range;
    f32 size;
    f32 size_range;
    f32 speed;
    f32 speed_range;
    f32 spread;
    f32 growth;
    f32 growth_range;
    s16 alpha;
    s16 alpha_range;
    s16 unk_40;
    s16 unk_42;
} CharacterFlamethrowerSmokeEmitter;

typedef struct CharacterFlamethrowerParticleEmitter {
    Vec3f offset;
    f32 rate;
    f32 rate_range;
    s16 life;
    s16 life_range;
    s16 alpha;
    s16 alpha_range;
    f32 size;
    f32 size_range;
    f32 speed;
    f32 speed_range;
    f32 spread;
    f32 unk_30;
    f32 unk_34;
    s16 unk_38;
    s16 unk_3A;
} CharacterFlamethrowerParticleEmitter;

typedef struct CharacterFlamethrowerState {
    CharacterFlamethrowerIdentity *identity;
    u8 generation;
    u8 joint;
    u8 flags6;
    char unk_7;
    Vec3f first;
    Vec3f second;
    f32 gravity;
    f32 unk_24;
    f32 unk28;
    f32 width;
    f32 size_rate;
    char pad34;
    s8 unk35;
    s8 unk36;
    char pad37;
    s8 callback38;
    s8 unk39;
    u8 alpha3A;
    char pad3B;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    s8 callback48;
    char pad49[3];
    union {
        CharacterFlamethrowerEmitter emitter;
        struct {
            char pad4C[0x1A];
            u16 unk66;
        } jet;
    } kind;
    CharacterFlamethrowerSmokeEmitter smoke;
    CharacterFlamethrowerParticleEmitter particle;
    Vec3f unk_110;
    Vec3f unk_11C;
    f32 unk_128;
    f32 unk_12C;
    u16 unk130;
    char pad132[2];
    f32 unk134;
    f32 unk_138;
    f32 unk_13C;
    f32 unk140;
    f32 texture144;
    void *unk148;
    f32 spacing;
    u8 flags150;
    s8 unk_151;
    s16 unk_152;
    char unk_154[4];
    s32 unk158;
    s32 unk15C;
} CharacterFlamethrowerState;

typedef struct CharacterFlamethrowerActor {
    char pad0;
    u8 unk1;
    char pad2[0xA];
    u8 unkC;
    char padD[3];
    f32 position[3];
    char pad1C[0x2];
    u16 flags1E;
    char pad20[0x5];
    u8 point_capacity;
    char pad26[0x6];
    s8 unk2C;
    s8 point_index;
    s8 point_end;
    char pad2F[0x1];
    s8 unk30;
    char pad31[0xA];
    u8 unk3B;
    char pad3C[0x18];
    Vec3f last_position;
    char pad60[0x34];
    void *points;
    CharacterFlamethrowerState *state;
} CharacterFlamethrowerActor;

typedef struct CharacterFlamethrowerContext {
    char pad0[0x38];
    CharacterFlamethrowerActor *actor;
} CharacterFlamethrowerContext;

typedef struct CharacterFlamethrowerControl {
    char pad0[0x12];
    char unk12;
    char unk13;
} CharacterFlamethrowerControl;

typedef struct CharacterFlamethrowerLocal {
    CharacterFlamethrowerActor *actor;
    u8 unk4;
} CharacterFlamethrowerLocal;

void func_15147D64(void *arg0, u8 arg1, CharacterFlamethrowerActor *arg2);

void func_1519C258(CharacterFlamethrowerContext *arg0);

typedef struct CharacterFlamethrowerListNode {
    struct CharacterFlamethrowerListNode *next;
    struct CharacterFlamethrowerListNode *previous;
} CharacterFlamethrowerListNode;

void *func_10003C40(s32, s32, s32, s32); /* extern */

CharacterFlamethrowerListNode *func_151957B0(
    s32 arg0,
    CharacterFlamethrowerListNode **arg1,
    CharacterFlamethrowerListNode **arg2
) {
    CharacterFlamethrowerListNode *node;
    CharacterFlamethrowerListNode *head;

    node = func_10003C40(arg0, 1, 0, 0);
    if (node != 0) {
        node->previous = 0;
        head = *arg2;
        if (head != 0) {
            node->next = head;
            (*arg2)->previous = node;
            *arg2 = node;
        } else {
            node->next = 0;
            *arg2 = node;
            *arg1 = node;
        }
    }
    return node;
}

void func_15195824(void) {
}
CharacterFlamethrowerListNode *func_151957B0(s32, CharacterFlamethrowerListNode **, CharacterFlamethrowerListNode **);
void func_1519582C(void) {
    D_800E08E0 = D_800E08E4 = 0;
    D_800E08E8 = D_800E08EC = 0;
    D_800E08F0 = -2;
}
extern u32 D_800B0E58[];

s32 func_15195868(Gfx *commands, s32 texture, s32 occurrence, s32 *count) {
    s32 index;
    s32 scan;
    s8 opcode;
    s8 tile;
    s8 next;

    *count = 0;
    index = -1;
    for (;;) {
        index++;
        while (*(s8 *)&commands[index] != -3 && *(s8 *)&commands[index] != -0x21) {
            index++;
        }
        if (*(s8 *)&commands[index] == -0x21) {
            return -1;
        }
        if (commands[index].words.w1 == D_800B0E58[texture] || texture == 0) {
            if (occurrence-- < 1) {
                break;
            }
        }
    }
    opcode = *(s8 *)&commands[index];
    while (opcode != -0xE) {
        index++;
        opcode = *(s8 *)&commands[index];
    }
    scan = index;
    do {
        (*count)++;
        scan++;
        tile = *(s8 *)&commands[scan];
        scan++;
        next = *(s8 *)&commands[scan];
    } while (tile == -0xB && next == -0xE);
    return index;
}
typedef struct CharacterFlamethrowerPanel {
    CharacterFlamethrowerListNode links;
    s16 identity;
    s16 width;
    s16 height;
    u16 position[2];
    u8 control12;
    u8 control13;
    u8 active;
    u8 pad15[3];
    struct CharacterFlamethrowerBinding *bindings;
    s16 first[5];
    s16 second[5];
    u8 unk_30[5];
    u8 unk_35[5];
    u8 unk_3A[2];
} CharacterFlamethrowerPanel;

CharacterFlamethrowerPanel *func_15195984(s32 identity, s32 dimensions, s32 position, s32 doubled) {
    CharacterFlamethrowerPanel *node;
    CharacterFlamethrowerPanel *result;
    register s32 scaled_width;
    register s32 width;
    register s32 scaled_height;
    register s32 height;
    s32 index;

    node = (CharacterFlamethrowerPanel *)func_151957B0(sizeof(CharacterFlamethrowerPanel), &D_800E08E8, &D_800E08EC);
    result = node;
    if (node != 0) {
        node->bindings = 0;
        for (index = 0; index < 5; index++) {
            node->first[index] = -1;
        }
        for (index = 0; index < 5; index++) {
            node->second[index] = -1;
        }
        node->identity = identity;
        scaled_width = ((dimensions >> 12) & 0xFFF) + 2;
        scaled_height = (dimensions & 0xFFF) + 2;
        width = scaled_width;
        height = scaled_height;
        if (doubled != 0) {
            scaled_width = width * 2;
            scaled_height = height * 2;
        }
        node->position[0] = (position >> 12) & 0xFFF;
        node->position[1] = position & 0xFFF;
        node->width = scaled_width;
        node->height = scaled_height;
        node->position[0] *= 8;
        node->position[1] *= 8;
        node->active = 1;
    }
    return result;
}
s16 func_15195A84(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return arg0;
}
s32 func_15195868(Gfx *, s32, s32, s32 *);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15195AA8 CURRENT (1786) */
s32 func_15195AA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
                  volatile s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 count;
    CharacterFlamethrowerPanel *created;
    register CharacterFlamethrowerPanel *panel;
    register s32 dimensions;
    register s32 index;
    register s32 identity;
    register s32 occurrence;
    register s32 status;
    register s32 selection;
    s32 first_slot;
    s32 second_slot;
    s32 position;

    identity = arg1;
    selection = arg3;
    occurrence = selection;
    panel = 0;
    if (arg0 == 0) {
        return 0;
    }
    status = arg4;
    if (selection == -1) {
        occurrence = 0;
    }
    do {
        index = func_15195868(arg0, identity, occurrence, &count);
        if (index == -1) {
            selection = 0;
        } else {
            if (identity == 0) {
                identity = D_800E08F0;
            }
            panel = (CharacterFlamethrowerPanel *)D_800E08E8;
            dimensions = *(s32 *)(arg0 + index * 8 + 4);
            position = *(s32 *)(arg0 + index * 8);
            while (panel != 0 && panel->identity != 0) {
                panel = (CharacterFlamethrowerPanel *)panel->links.previous;
            }
            if (panel == 0) {
                created = func_15195984(identity, dimensions, position, arg2);
                panel = created;
                if (created == 0) {
                    return 0;
                }
                status = 0;
                created->control12 = arg6;
                created->control13 = arg7;
            } else {
                status = 0;
                index = func_15195A84((s16)index, (s32)panel, dimensions, arg2);
            }
            occurrence++;
            if (panel->active < count) {
                panel->active = count;
            }
            if (arg5 == 0) {
                first_slot = 0;
                while (first_slot < 5 && panel->first[first_slot] != -1) {
                    first_slot++;
                }
                if (first_slot < 5) {
                    panel->first[first_slot] = index;
                    panel->unk_30[first_slot] = count;
                }
            } else {
                second_slot = 0;
                while (second_slot < 5 && panel->second[second_slot] != -1) {
                    second_slot++;
                }
                if (second_slot < 5) {
                    panel->second[second_slot] = index;
                    panel->unk_35[second_slot] = count;
                }
            }
        }
    } while (selection == -1);
    arg4 = status;
    if (identity == D_800E08F0) {
        D_800E08F0--;
    }
    return (s32)panel;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15195AA8 */
#pragma GLOBAL_ASM("asm/nonmatchings/effects/characterflamethrower/func_15195AA8.s")
typedef struct CharacterFlamethrowerBinding {
    CharacterFlamethrowerListNode links;
    s32 identity;
    u16 kind;
    u8 flags;
    u8 padF;
    struct CharacterFlamethrowerBinding *next;
} CharacterFlamethrowerBinding;

void func_15195D00(CharacterFlamethrowerDispatch *owner, s32 identity, s32 kind, s32 flags) {
    CharacterFlamethrowerBinding *tail;
    CharacterFlamethrowerBinding *node;

    node = owner->bindings;
    if (node != 0) {
        tail = node;
        do {
            if (identity == tail->identity && kind == tail->kind) {
                return;
            }
            node = tail->next;
            if (node != 0) {
                tail = node;
                node = node->next;
            }
        } while (node != 0);
        node = (CharacterFlamethrowerBinding *)func_151957B0(sizeof(CharacterFlamethrowerBinding), &D_800E08E0, &D_800E08E4);
        tail->next = node;
    } else {
        node = (CharacterFlamethrowerBinding *)func_151957B0(sizeof(CharacterFlamethrowerBinding), &D_800E08E0, &D_800E08E4);
        owner->bindings = node;
    }
    node->identity = identity;
    node->kind = kind;
    node->flags = flags;
    node->next = 0;
}
extern u8 D_800BEAC0;
s32 func_15195868(Gfx *, s32, s32, s32 *);

CharacterFlamethrowerPanel *func_15195DD4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 occurrence;
    s32 index;
    s32 dimensions;
    s32 count;
    s32 key;
    s32 position;
    // RULE-EXCEPTION: uninitialised read, panel is returned unset when the first lookup fails; the reference loads its never-stored home (lw $s0,0x44($sp) at 0x15195E34), panel = 0 adds move $s0,$zero (scores 400)
    CharacterFlamethrowerPanel *panel;

    occurrence = arg3;
    if (arg0 == 0) {
        return 0;
    }
    if (D_800BEAC0 != 0) {
        return 0;
    }
    if (arg3 == -1) {
        occurrence = 0;
    }
    do {
        index = func_15195868((Gfx *)arg0, arg1, occurrence, &count);
        if (index == -1) {
            arg3 = 0;
            continue;
        }
        if (arg1 == 0) {
            arg1 = D_800E08F0;
        }
        if (arg4 != 0) {
            key = -1;
        } else {
            key = arg1;
        }
        panel = (CharacterFlamethrowerPanel *)D_800E08E8;
        while (panel != 0 && key != panel->identity) {
            panel = (CharacterFlamethrowerPanel *)panel->links.previous;
        }
        dimensions = ((Gfx *)arg0)[index].words.w1;
        position = ((Gfx *)arg0)[index].words.w0;
        if (panel == 0) {
            panel = func_15195984(arg1, dimensions, position, arg2);
            if (panel != 0) {
                arg4 = 0;
                panel->control12 = arg5;
                panel->control13 = arg6;
            } else {
                return 0;
            }
        } else {
            index = func_15195A84(index, (s32)panel, dimensions, arg2);
            arg4 = 0;
        }
        if (panel->active < count) {
            panel->active = count;
        }
        func_15195D00((CharacterFlamethrowerDispatch *)panel, arg0, index, count);
        occurrence++;
    } while (arg3 == -1);
    if (arg1 == D_800E08F0) {
        D_800E08F0--;
    }
    return panel;
}


CharacterFlamethrowerPanel *func_15195FB0(
    CharacterFlamethrowerDispatch *arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    s32 arg6
) {
    return func_15195DD4(arg0->unk1C, arg1, arg2, arg3, arg4, arg5, arg6);
}

extern s32 D_800BE9E4;

void func_15195FF0(s32 arg0, s32 arg1) {
    s32 index;
    u32 commands[8];
    CharacterFlamethrowerPanel *panel;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 tileX;
    s32 tileY;
    s32 count;
    s32 slot;
    CharacterFlamethrowerBinding *binding;

    panel = (CharacterFlamethrowerPanel *)D_800E08E8;
    while (panel != 0) {
        width = panel->width;
        height = panel->height;
        x = panel->position[0];
        y = panel->position[1];
        tileX = x / 8 + 2;
        tileY = y / 8 + 2;
        if (tileX >= width) {
            tileX -= width;
        }
        if (tileY >= height) {
            tileY -= height;
        }
        for (count = 0; count < 8 && count < panel->active; count++) {
            commands[count] = ((tileX & 0xFFF) << 12) | 0xF2000000 | (tileY & 0xFFF);
            tileX /= 2;
            tileY /= 2;
        }
        width *= 8;
        height *= 8;
        if (D_800BEAC0 == 0) {
            x += (s8)panel->control12 * D_800BE9E4;
            y += (s8)panel->control13 * D_800BE9E4;
        }
        if (x < 0) {
            x += width;
        } else if (x >= width) {
            x -= width;
        }
        if (y < 0) {
            y += height;
        } else if (y >= height) {
            y -= height;
        }
        panel->position[0] = x;
        panel->position[1] = y;
        for (slot = 0; slot < 5 && panel->first[slot] != -1; slot++) {
            index = panel->first[slot];
            for (count = 0; count < panel->unk_30[slot]; count++) {
                *(u32 *)(arg0 + (index + count * 2) * 8) = commands[count];
            }
        }
        for (slot = 0; slot < 5 && panel->second[slot] != -1; slot++) {
            index = panel->second[slot];
            for (count = 0; count < panel->unk_35[slot]; count++) {
                *(u32 *)(arg1 + (index + count * 2) * 8) = commands[count];
            }
        }
        binding = panel->bindings;
        while (binding != 0) {
            index = binding->kind;
            for (count = 0; count < binding->flags; count++) {
                *(u32 *)(binding->identity + (index + count * 2) * 8) = commands[count];
            }
            // RULE-EXCEPTION: redundant test, the reference tests next before copying it (0x151962D8 beqz $v0, or $t3,$zero,$zero then or $t3,$v0,$zero); binding = binding->next scores 920
            if (binding->next != 0) {
                binding = binding->next;
            } else {
                binding = 0;
            }
        }
        panel = (CharacterFlamethrowerPanel *)panel->links.previous;
    }
}

void func_15196318(CharacterFlamethrowerControl *arg0, s32 arg1, s32 arg2) {
    if (arg0 != 0) {
        arg0->unk12 = arg1;
        arg0->unk13 = arg2;
    }
}
void func_15196330(void *arg0) {
    void *temp_v0;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    temp_v1 = *(s8 *)((u8 *)temp_v0 + 0x65);
    if (temp_v1 != -1) {
        D_8008F898[temp_v1](arg0);
    }
    temp_v1_2 = *(s8 *)((u8 *)temp_v0 + 0x62);
    if (temp_v1_2 != -1) {
        D_8008F88C[temp_v1_2](arg0);
    }
    func_151478F4(arg0);
}
void func_151963B4(void *arg0) {
    void *temp_v0;
    s8 temp_v1;
    s8 temp_v1_2;

    temp_v0 = *(void **)((u8 *)arg0 + 0x98);
    temp_v1 = *(s8 *)((u8 *)temp_v0 + 0x65);
    if (temp_v1 != -1) {
        D_8008F898[temp_v1](arg0);
    }
    temp_v1_2 = *(s8 *)((u8 *)temp_v0 + 0x62);
    if (temp_v1_2 != -1) {
        D_8008F88C[temp_v1_2](arg0);
    }
    func_15147928(arg0);
}
typedef struct CharacterFlamethrowerJetTemplate {
    s16 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    s32 unk10;
    u8 unk14;
    Vec3f unk18;
    Vec3f unk24;
    s8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    f32 unk34;
    f32 unk38;
    s8 unk3C;
    s8 unk3D;
    s8 unk3E;
    s8 unk3F;
    s8 unk40;
    s8 unk41;
    s8 unk42;
    u16 unk44;
    u8 unk46;
    u8 unk47;
    f32 unk48;
    u8 unk4C;
    f32 unk50;
    u8 unk54;
    f32 unk58;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F;
} CharacterFlamethrowerJetTemplate;

typedef struct CharacterFlamethrowerJet {
    CharacterFlamethrowerIdentity *owner;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    s8 unk7;
    Vec3f unk8;
    Vec3f unk14;
    Vec3f unk20;
    Vec3f unk2C;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
    u8 unk54;
    f32 unk58;
    f32 unk5C;
    s8 unk60;
    s8 unk61;
    s8 unk62;
    s8 unk63;
    s8 unk64;
    s8 unk65;
    s16 unk66;
    s8 unk68;
    u8 unk69;
    u8 unk6A;
    f32 unk6C;
    f32 unk70;
    u8 unk74;
    f32 unk78;
    f32 unk7C;
    u8 unk80;
    f32 unk84;
    f32 unk88;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
} CharacterFlamethrowerJet;

typedef struct CharacterFlamethrowerJetSpawn {
    f32 position[3];
    s16 unkC;
    u16 unkE;
    s32 unk10;
    u8 unk14;
    u8 unk15;
} CharacterFlamethrowerJetSpawn;

extern CharacterFlamethrowerJetTemplate D_800A87A0[];
extern f32 (*D_8008F870[])(void *, s32);
extern void (*D_8008F87C[])(void *);
extern s16 (*D_8008F890[])(void);
void func_15143134(f32 *, f32 *, s32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);

void *func_15196438(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    s8 kind;
    CharacterFlamethrowerJetSpawn spawn;
    CharacterFlamethrowerJet local;
    void *result;
    s32 matrix;
    CharacterFlamethrowerJetTemplate *entry;
    CharacterFlamethrowerJet *jet;

    if (arg0 == NULL) {
        return NULL;
    }
    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        return NULL;
    }
    local.owner = arg0;
    entry = &D_800A87A0[arg1];
    local.unk4 = *(u8 *)((u8 *)arg0 + 0x3B);
    local.unk6 = 2;
    local.unk50 = 0;
    local.unk4C = 0.0f;
    local.unk70 = 0.0f;
    local.unk7C = 0.0f;
    local.unk88 = 0.0f;
    local.unk60 = entry->unk3C;
    local.unk61 = entry->unk3D;
    local.unk62 = entry->unk3E;
    spawn.unkC = entry->unk0;
    local.unk40 = entry->unk4;
    local.unk48 = entry->unk8;
    local.unk51 = entry->unkC;
    spawn.unk15 = entry->unk10;
    local.unk5 = entry->unk14;
    local.unk8 = entry->unk18;
    local.unk14 = entry->unk24;
    local.unk7 = entry->unk30;
    local.unk52 = entry->unk31;
    local.unk53 = entry->unk32;
    local.unk54 = entry->unk33;
    spawn.unkE = entry->unk44;
    local.unk6A = entry->unk47;
    local.unk74 = entry->unk4C;
    local.unk80 = entry->unk54;
    local.unk63 = entry->unk3F;
    local.unk58 = entry->unk34;
    local.unk5C = entry->unk38;
    local.unk6C = entry->unk48;
    local.unk78 = entry->unk50;
    local.unk84 = entry->unk58;
    local.unk64 = entry->unk40;
    local.unk65 = entry->unk41;
    local.unk68 = entry->unk42;
    local.unk69 = entry->unk46;
    local.unk8C = entry->unk5C;
    local.unk8D = entry->unk5D;
    local.unk8E = entry->unk5E;
    local.unk8F = entry->unk5F;
    if (local.unk63 != -1) {
        local.unk66 = D_8008F890[local.unk63]();
    } else {
        local.unk66 = 0;
    }
    matrix = *(s32 *)((u8 *)local.owner + 0x1D4) + (local.unk5 << 6);
    func_15143134(&local.unk8.x, &local.unk20.x, matrix);
    func_15143134(&local.unk14.x, &local.unk2C.x, matrix);
    spawn.unk10 = 3;
    spawn.position[0] = local.unk20.x;
    spawn.position[1] = local.unk20.y;
    spawn.position[2] = local.unk20.z;
    local.unk3C = 0.0f;
    result = func_15147A80(&spawn, (void *)0x90, 0x24, 2, 2, 2, 0, 0, 0,
                           arg2, arg3);
    if (result != NULL) {
        jet = *(CharacterFlamethrowerJet **)((u8 *)result + 0x98);
        func_10022EC0(*(CharacterFlamethrowerJet **)((u8 *)result + 0x98),
                      &local, 0x90);
        kind = jet->unk7;
        if (kind != -1) {
            jet->unk38 = D_8008F870[kind](result, kind);
        } else {
            jet->unk38 = 0.0f;
        }
        if (local.unk60 != -1) {
            D_8008F87C[local.unk60](result);
        }
    }
    return result;
}
typedef struct CharacterFlamethrowerRibbonNode {
    Vec3f position;
    Vec3f velocity;
    f32 width;
    s16 intensity;
    s8 delay;
    u8 alpha;
    u8 texture;
    u8 emitted;
    u8 pad22[2];
} CharacterFlamethrowerRibbonNode;

// RULE-EXCEPTION: layout, func_15196748 needs each ring advance on one source line (120 when expanded over lines).
#define CHARACTER_FLAMETHROWER_NEXT_POINT(index, capacity) (index)++; if ((index) == (capacity)) (index) = 0
#define CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, capacity) (index)--; if ((index) < 0) (index) = (capacity) - 1

extern f32 D_800BE9A4;
void func_15198110(CharacterFlamethrowerActor *, s32);
extern void (*D_8008F894[])(CharacterFlamethrowerActor *);
extern void (*D_8008F89C[])(CharacterFlamethrowerActor *);
extern s32 (*D_8008F880[])(CharacterFlamethrowerActor *);

s32 func_15196748(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerJet *state;
    CharacterFlamethrowerRibbonNode *points;
    s32 index;

    state = (CharacterFlamethrowerJet *)arg0->state;
    points = arg0->points;
    if (arg0->unk2C < 2 && (state->unk6 & 1)) {
        return 0;
    }
    index = arg0->point_end;
    while (index != arg0->point_index) {
        CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, arg0->point_capacity);
        points[index].velocity.y += state->unk40 * D_800BE9A4;
        points[index].position.x += points[index].velocity.x * D_800BE9A4;
        points[index].position.y += points[index].velocity.y * D_800BE9A4;
        points[index].position.z += points[index].velocity.z * D_800BE9A4;
        points[index].alpha = 0xFF;
        if (points[index].delay > 0) {
            points[index].delay -= D_800BE9E4;
        } else {
            points[index].intensity -= state->unk52 * D_800BE9E4;
        }
        if (points[index].intensity < state->unk6A && points[index].emitted == 0) {
            func_15198110(arg0, index);
        }
        points[index].width += state->unk58 * D_800BE9A4;
        if (points[index].intensity < 0) {
            state->unk6 &= ~2;
            while (index != arg0->point_index) {
                CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_index, arg0->point_capacity);
                arg0->unk2C--;
            }
            points[arg0->point_index].intensity = 0;
        }
    }
    if (state->unk6 & 2) {
        u8 alpha = 0;
        s16 count;

        index = arg0->point_index;
        count = state->unk8C;
        do {
            points[index].alpha = alpha;
            alpha += state->unk8D;
            CHARACTER_FLAMETHROWER_NEXT_POINT(index, arg0->point_capacity);
        } while (--count != 0 && index != arg0->point_end);
    }
    if (state->unk6 & 4) {
        u8 fade = 0;
        s16 count;

        count = state->unk8E;
        index = arg0->point_end;
        CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, arg0->point_capacity);
        do {
            points[index].alpha = (points[index].alpha * fade) >> 8;
            fade += state->unk8F;
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, arg0->point_capacity);
        } while (--count != 0 && index != arg0->point_end);
    }
    if (state->unk64 != -1) {
        D_8008F894[state->unk64](arg0);
    }
    if (state->unk68 != -1) {
        D_8008F89C[state->unk68](arg0);
    }
    if (state->unk61 != -1 && D_8008F880[state->unk61](arg0) == 0) {
        return 0;
    }
    if (arg0->unk2C > 0) {
        arg0->last_position = points[arg0->point_index].position;
    } else {
        arg0->last_position.x = 0.0f;
        arg0->last_position.y = 0.0f;
        arg0->last_position.z = 0.0f;
    }
    return 1;
}
void func_15198D88(CharacterFlamethrowerActor *arg0, Vec3f *arg1);
void func_151990AC(CharacterFlamethrowerActor *arg0, Vec3f *arg1);

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15196B4C CURRENT (2565) */
s32 func_15196B4C(CharacterFlamethrowerActor *arg0, s32 arg1) {
    CharacterFlamethrowerJet *state;
    CharacterFlamethrowerRibbonNode *points;
    Vec3f tip;
    s32 matrix;
    f32 inv;
    f32 t;
    f32 tStep;
    Vec3f delta1;
    Vec3f delta2;
    f32 dw;
    f32 dv;
    Vec3f start;
    Vec3f end;
    f32 v;
    f32 width;
    f32 step1x;
    f32 step1y;
    f32 step1z;
    f32 step2x;
    f32 step2y;
    f32 step2z;
    f32 stepWidth;
    f32 stepV;

    state = (CharacterFlamethrowerJet *)arg0->state;
    points = arg0->points;
    if (state->owner->unk_1D4 == 0) {
        return 0;
    }
    if (state->unk7 != -1) {
        state->unk44 = D_8008F870[state->unk7](arg0, arg1);
    }
    matrix = state->owner->unk_1D4 + (state->unk5 << 6);
    func_15143134(&state->unk8.x, arg0->position, matrix);
    func_15143134(&state->unk14.x, &tip.x, matrix);
    state->unk4C += state->unk48 * D_800BE9A4;
    if (state->unk4C > 1.0f) {
        inv = 1.0f / state->unk4C;
        start = state->unk20;
        t = state->unk3C + D_800BE9A4;
        end = state->unk2C;
        tStep = t * inv;
        width = state->unk5C + state->unk58 * t;
        v = state->unk38;
        delta1.x = arg0->position[0] - state->unk20.x;
        delta1.y = arg0->position[1] - state->unk20.y;
        delta1.z = arg0->position[2] - state->unk20.z;
        delta2.x = tip.x - state->unk2C.x;
        delta2.y = tip.y - state->unk2C.y;
        delta2.z = tip.z - state->unk2C.z;
        dw = state->unk5C - width;
        dv = state->unk44 - v;
        step1x = delta1.x * inv;
        step1y = delta1.y * inv;
        step1z = delta1.z * inv;
        step2x = delta2.x * inv;
        step2y = delta2.y * inv;
        step2z = delta2.z * inv;
        stepWidth = dw * inv;
        stepV = dv * inv;
        for (;;) {
            state->unk7C += state->unk78;
            if (state->unk7C > 1.0f) {
                func_15198D88(arg0, &tip);
            }
            state->unk88 += state->unk84;
            if (state->unk88 > 1.0f) {
                func_151990AC(arg0, &tip);
            }
            points[arg0->point_end].emitted = 0;
            points[arg0->point_end].position.x = start.x;
            points[arg0->point_end].position.y = start.y;
            points[arg0->point_end].position.z = start.z;
            points[arg0->point_end].velocity.x = (end.x - start.x) * v;
            points[arg0->point_end].velocity.y = (end.y - start.y) * v;
            points[arg0->point_end].velocity.z = (end.z - start.z) * v;
            points[arg0->point_end].width = width;
            points[arg0->point_end].intensity = state->unk53;
            points[arg0->point_end].delay = state->unk54;
            points[arg0->point_end].alpha = 0xFF;
            points[arg0->point_end].texture = state->unk50;
            state->unk50 += func_150ADA20() % 6U + 3;
            points[arg0->point_end].velocity.y += state->unk40 * t;
            points[arg0->point_end].position.x += points[arg0->point_end].velocity.x * t;
            points[arg0->point_end].position.y += points[arg0->point_end].velocity.y * t;
            points[arg0->point_end].position.z += points[arg0->point_end].velocity.z * t;
            t -= tStep;
            CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_end, arg0->point_capacity);
            arg0->unk2C++;
            if (arg0->point_index == arg0->point_end) {
                CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_index, arg0->point_capacity);
                arg0->unk2C--;
            }
            start.x += step1x;
            start.y += step1y;
            start.z += step1z;
            end.x += step2x;
            end.y += step2y;
            end.z += step2z;
            v += stepV;
            width += stepWidth;
            state->unk4C -= 1.0f;
            if (!(state->unk4C > 1.0f)) {
                break;
            }
        }
        state->unk20 = start;
        state->unk2C = end;
        state->unk38 = v;
        state->unk3C = t;
    }
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15196B4C */
#pragma GLOBAL_ASM("asm/nonmatchings/effects/characterflamethrower/func_15196B4C.s")
typedef struct CharacterFlamethrowerBeamCamera {
    u8 unknown0[0x2F8];
    Vec3f position;
    u8 unknown304[0x69C];
} CharacterFlamethrowerBeamCamera;
extern CharacterFlamethrowerBeamCamera *D_800DBFF0;
typedef struct CharacterFlamethrowerRibbonStyle {
    u8 pad0[0x51];
    u8 shade;
    u8 pad52[0xA];
    f32 width;
} CharacterFlamethrowerRibbonStyle;

typedef struct CharacterFlamethrowerTexel {
    s32 texel;
    u16 width;
    u16 height;
    u8 field8;
    u8 field9;
    u8 format;
} CharacterFlamethrowerTexel;

typedef struct CharacterFlamethrowerTexture {
    s32 *image;
    u8 format;
    u16 width;
    u16 height;
    u8 field8;
    u8 field9;
} CharacterFlamethrowerTexture;

void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern CharacterFlamethrowerTexel D_800915B0;
extern s32 D_800D2C9C;

Gfx *func_15197148(u8 *arg0, Gfx *arg1, s16 arg2) {
    Vtx_t *vtx;
    CharacterFlamethrowerRibbonNode *records;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    CharacterFlamethrowerRibbonStyle *settings;
    Vec3f *camera;
    f32 length;
    s32 tc;
    Vec3f normal;
    s32 index;
    u8 curTexture;
    u8 nextTexture;
    u8 flag;
    u8 alpha;
    f32 width;
    s32 previous;

    if (*(s8 *)(arg0 + 0x2C) >= 2) {
        func_151D5D60(arg0 + 0x84, arg2, (arg0[0x25] * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = &D_800DBFF0[arg2].position;
            settings = *(CharacterFlamethrowerRibbonStyle **)(arg0 + 0x98);
            records = *(CharacterFlamethrowerRibbonNode **)(arg0 + 0x94);
            flag = 1;
            {
                CharacterFlamethrowerTexture texture;
                s32 texel;

                texel = D_800915B0.texel;
                texture.image = &texel;
                texture.format = D_800915B0.format;
                texture.width = D_800915B0.width;
                texture.height = D_800915B0.height;
                texture.field8 = D_800915B0.field8;
                texture.field9 = D_800915B0.field9;
                arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)&texture, 0, 0, 0x100, 0x100, 0, 4, 0, &flag, 3);
            }
            arg1 = func_15142C10(arg1, settings->shade, settings->shade, settings->shade, 0xFF, &flag);
            arg1 = func_15142B7C(arg1, 1, 0x160600);
            arg1 = func_1513F4E4(arg1, 0xB, &flag);
            arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (*(u16 *)(arg0 + 0x1E) & 2) {
                index = *(s8 *)(arg0 + 0x2E) - 1;
                if (index < 0) {
                    index = arg0[0x25] - 1;
                }
                cur = *(Vec3f *)(arg0 + 0x10);
                next = records[index].position;
                curTexture = nextTexture = records[index].texture;
                width = settings->width;
            } else {
                previous = *(s8 *)(arg0 + 0x2E) - 1;
                if (previous < 0) {
                    previous = arg0[0x25] - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0[0x25] - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                curTexture = records[previous].texture;
                nextTexture = records[index].texture;
                width = records[index].width;
            }
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
            if (length == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = width / length;

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            tc = (curTexture + 0x100) << 6;
            alpha = (records[index].intensity * records[index].alpha) >> 8;
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = tc;
            vtx->tc[1] = 0x47C0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = tc;
            vtx->tc[1] = 0x4000;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = alpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                if (length == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    f32 scale = records[index].width / length;

                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                tc = (nextTexture + 0x100) << 6;
                alpha = (records[index].intensity * records[index].alpha) >> 8;
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = tc;
                vtx->tc[1] = 0x47C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = tc;
                vtx->tc[1] = 0x4000;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 4, 4, 0);
                gSP1Triangle(arg1++, 0, 1, 2, 0);
                gSP1Triangle(arg1++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    func_10022EC0(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                }
                curTexture = nextTexture;
                previous = index;
                index--;
                if (index < 0) {
                    index = arg0[0x25] - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                nextTexture = records[index].texture;
            } while (previous != *(s8 *)(arg0 + 0x2D));
        }
    }
    return arg1;
}
f32 func_151979F8(s32 arg0) {
    return D_800A8AA4;
}
extern s32 D_800A8A40;
extern s32 D_800A8A48;
extern f32 D_800A8AA8;

f32 func_15197A0C(s32 arg0) {
    return (f32)func_151422C0(0xA, &D_800A8A40, 1, 0x1F4, &D_800A8A48, 0x8CC) * D_800A8AA8;
}

extern f32 D_800A8AAC;

f32 func_15197A68(s32 arg0) {
    return D_800A8AAC;
}

void func_15197A7C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerLocal sp18;

    if (arg0 != 0) {
        sp18.actor = arg0;
        sp18.unk4 = arg0->unk3B;
        func_15147D64(&sp18, 8, arg0);
    }
}

s32 func_15197AB4(void *arg0) {
    f32 damp1;
    f32 grav;
    f32 damp2;

    damp1 = *(f32 *)((u8 *)arg0 + 0x15C);
    grav = *(f32 *)((u8 *)arg0 + 0x158);
    damp2 = *(f32 *)((u8 *)arg0 + 0x160);
    *(f32 *)((u8 *)arg0 + 0x140) *= damp1;
    *(f32 *)((u8 *)arg0 + 0x144) += grav * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x148) *= damp1;
    *(f32 *)((u8 *)arg0 + 0x14C) *= damp2;
    *(f32 *)((u8 *)arg0 + 0x150) += grav * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x154) *= damp2;
    *(f32 *)((u8 *)arg0 + 0x34) += *(f32 *)((u8 *)arg0 + 0x140) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x38) += *(f32 *)((u8 *)arg0 + 0x144) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x3C) += *(f32 *)((u8 *)arg0 + 0x148) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x40) += *(f32 *)((u8 *)arg0 + 0x14C) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x44) += *(f32 *)((u8 *)arg0 + 0x150) * D_800BE9A4;
    *(f32 *)((u8 *)arg0 + 0x48) += *(f32 *)((u8 *)arg0 + 0x154) * D_800BE9A4;
    return 1;
}
s32 func_15197BBC(void *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = *(f32 *)((u8 *)arg0 + 0x30);
    temp_fv1 = *(f32 *)((u8 *)arg0 + 0x164);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x2C);
    *(f32 *)((u8 *)arg0 + 0x30) = (f32) (temp_fv0 - (temp_fv0 * temp_fv1));
    *(f32 *)((u8 *)arg0 + 0x2C) = (f32) (temp_fa0 - (temp_fa0 * temp_fv1));
    if (*(s16 *)((u8 *)arg0 + 0x1C) < *(s16 *)((u8 *)arg0 + 0x168)) {
        *(s8 *)((u8 *)arg0 + 0x5C) = (s8) (*(s16 *)((u8 *)arg0 + 0x16A) * *(s16 *)((u8 *)arg0 + 0x1C));
    }
    return 1;
}
typedef struct CharacterFlamethrowerBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} CharacterFlamethrowerBeamVertex;

typedef struct CharacterFlamethrowerBeam {
    u8 unknown0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} CharacterFlamethrowerBeam;



void *func_15197C10(CharacterFlamethrowerBeam *arg0, s16 arg1) {
    CharacterFlamethrowerBeamVertex *vertices;
    void *result;
    f32 progress;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    u8 fresh;
    Vec3f *eye;
    f32 scale;

    func_151D5D60(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    progress = arg0->progress;
    dx = arg0->end.x - arg0->start.x;
    dy = arg0->end.y - arg0->start.y;
    dz = arg0->end.z - arg0->start.z;
    tip.x = arg0->start.x + dx * progress;
    tip.y = arg0->start.y + dy * progress;
    tip.z = arg0->start.z + dz * progress;
    eye = &D_800DBFF0[arg1].position;
    dx = tip.x - arg0->start.x;
    dy = tip.y - arg0->start.y;
    dz = tip.z - arg0->start.z;
    vx = arg0->start.x - eye->x;
    vy = arg0->start.y - eye->y;
    vz = arg0->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = arg0->start.x + nx;
    vertices->y = arg0->start.y + ny;
    vertices->z = arg0->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = arg0->start.x - nx;
    vertices->y = arg0->start.y - ny;
    vertices->z = arg0->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}
typedef union CharacterFlamethrowerEvent {
    struct {
        CharacterFlamethrowerIdentity *identity;
        u8 generation;
    } removed;
    struct {
        CharacterFlamethrowerIdentity *first;
        CharacterFlamethrowerIdentity *second;
        u8 first_generation;
        u8 second_generation;
    } replaced;
} CharacterFlamethrowerEvent;

void func_151993B4(CharacterFlamethrowerActor *);

void func_15198054(CharacterFlamethrowerActor *actor, CharacterFlamethrowerEvent *event, u8 kind) {
    s32 key;
    CharacterFlamethrowerState *state = actor->state;

    if (kind == 0 || kind == 2 || kind == 8) {
        if (event->removed.identity == state->identity || event->removed.generation == state->generation) {
            func_151993B4(actor);
        }
    } else if (kind == 0x2D) {
        actor = (CharacterFlamethrowerActor *)event->replaced.first;
        key = (s32)state->identity;
        if ((s32)actor == key) {
            state->identity = event->replaced.second;
            state->generation = event->replaced.second_generation;
            return;
        }
        key = (s32)event->replaced.second ^ key;
        if (key == 0) {
            state->identity = (CharacterFlamethrowerIdentity *)actor;
            state->generation = event->replaced.first_generation;
        }
    }
}
typedef struct CharacterFlamethrowerFlamePoint {
    Vec3f position;
    Vec3f origin;
    f32 radius;
    u8 pad1C[5];
    u8 emitted;
    u8 pad22[2];
} CharacterFlamethrowerFlamePoint;

typedef struct CharacterFlamethrowerFlameStyle {
    f32 width;
    f32 height;
    s16 life;
    s16 lifeRange;
} CharacterFlamethrowerFlameStyle;

typedef struct CharacterFlamethrowerFlamePacket {
    s8 kind;
    u8 pad1;
    s16 flags;
    s16 life;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 color[4];
    f32 field14;
    f32 field18;
    Vec3f start;
    Vec3f end;
    Vec3f scale;
    s32 mode;
    u8 field44;
    u8 field45;
    u8 pad46[0x12];
} CharacterFlamethrowerFlamePacket;

typedef struct CharacterFlamethrowerFlameMotion {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    s16 field1C;
    s16 field1E;
    f32 field20;
    f32 field24;
    u8 pad28[4];
    s16 field2C;
    u8 pad2E[2];
    Vec3f end;
    Vec3f start;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    s16 field58;
    s16 field5A;
} CharacterFlamethrowerFlameMotion;

void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);
extern CharacterFlamethrowerFlameStyle D_800A8710[];

typedef struct CharacterFlamethrowerFlameObject {
    u8 unk_000[0x110];
    CharacterFlamethrowerFlameMotion motion;
} CharacterFlamethrowerFlameObject;

void func_15198110(CharacterFlamethrowerActor *arg0, s32 arg1) {
    CharacterFlamethrowerJet *state;
    CharacterFlamethrowerFlamePoint *points;
    CharacterFlamethrowerFlamePoint *current;
    CharacterFlamethrowerFlameStyle *style;
    CharacterFlamethrowerFlamePacket packet;
    CharacterFlamethrowerFlameMotion motion;
    s32 nextIndex;
    u16 angleA;
    u16 angleB;
    f32 cosA;
    f32 sinA;
    f32 cosB;
    f32 sinB;
    f32 radius;
    CharacterFlamethrowerFlameObject *result;
    Vec3f offset;

    state = (CharacterFlamethrowerJet *)arg0->state;
    points = arg0->points;
    state->unk70 += state->unk6C;
    style = &D_800A8710[state->unk69];
    // RULE-EXCEPTION: byte stride, the reference adds points first (0x15198180 addu $s4,$s1,$t9); &points[arg1] scores 10
    current = (CharacterFlamethrowerFlamePoint *)((u8 *)points + arg1 * sizeof(*points));
    current->emitted = 1;
    if ((nextIndex = arg1 + 1) == arg0->point_capacity) {
        nextIndex = 0;
    }
    if (state->unk70 > 1.0f && nextIndex != arg0->point_end) {
        CharacterFlamethrowerFlamePoint *next;
        packet.field8 = 0;
        motion.field20 = 25137.0f;
        motion.field24 = 6733.0f;
        packet.fieldC = (motion.field20 + motion.field24) * 0.5f;
        motion.field2C = 0;
        motion.field48 = state->unk40;
        motion.field4C = 0.828f;
        motion.field50 = 0.753f;
        motion.field54 = -0.012f;
        motion.field58 = 8;
        motion.field5A = 0x20;
        motion.field0 = style->width * 30.090544f;
        motion.field4 = style->width * 18.355232f;
        motion.field1C = 0;
        packet.field14 = (motion.field0 + motion.field4) * 0.5f;
        motion.field8 = packet.field14;
        motion.fieldC = style->height * 3.96174f;
        motion.field10 = style->height * 2.919177f;
        motion.field14 = style->height * 8.116549f;
        motion.field1E = 0;
        packet.scale.x = 1.0f;
        packet.scale.z = 1.0f;
        packet.mode = 0x40000001;
        packet.field44 = 0xFF;
        packet.field45 = 0xFF;
        packet.field18 = (motion.fieldC + motion.field10) * 0.5f;
        motion.field18 = packet.field18;
        packet.scale.y = 0.0f;
        if (func_150ADA20() & 1) {
            packet.kind = 0x13;
        } else {
            packet.kind = 0x14;
        }
        packet.color[0] = 0;
        packet.color[1] = 0;
        packet.color[2] = 0;
        packet.color[3] = 0x68;
        packet.flags = 0x301;
        // RULE-EXCEPTION: byte stride, the reference adds points first (0x1519836C addu $s2,$s1,$t6); &points[nextIndex] scores 10
        next = (CharacterFlamethrowerFlamePoint *)((u8 *)points + nextIndex * sizeof(*points));
        motion.end = next->origin;
        motion.start = current->origin;
        do {
            angleA = func_150ADA20() & 0xFF;
            angleB = func_150ADA20() & 0xFF;
            cosA = func_151423D8(angleA - 0x40);
            sinA = func_151423D8(angleA);
            cosB = func_151423D8(angleB - 0x40);
            sinB = func_151423D8(angleB);
            radius = next->radius * 0.8f;
            packet.life = func_150ADA20() % (style->lifeRange + 1) + style->life;
            offset.x = radius * sinB * cosA;
            offset.y = -radius * cosB;
            offset.z = radius * sinB * sinA;
            packet.start.x = next->position.x + offset.x;
            packet.start.y = next->position.y + offset.y;
            packet.start.z = next->position.z + offset.z;
            packet.end.x = current->position.x + offset.x;
            packet.end.y = current->position.y + offset.y;
            packet.end.z = current->position.z + offset.z;
            result = func_1513D524(&packet, 0xA, 0xB, 0, 9, ((func_150ADA20() & 1) ? 1 : 0) | 2, 0x5C, 0xFF, 0);
            if (result != NULL) {
                func_10022EC0(&result->motion, &motion, sizeof(motion));
            }
            state->unk70 -= 1.0f;
        } while (state->unk70 > 1.0f);
    }
}

typedef struct CharacterFlamethrowerPoint {
    Vec3f position;
    u8 padC[0x18];
} CharacterFlamethrowerPoint;

typedef struct CharacterFlamethrowerCollisionActor {
    s32 active;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x1B];
    u8 generation;
    u8 pad3C[0x29];
    u8 disabled;
    u8 pad66[0x14];
    u16 unk7A;
    u8 pad7C[0x68];
    s16 radius;
    s16 height;
    s16 y_offset;
    u8 padEA[0x242];
} CharacterFlamethrowerCollisionActor;

extern CharacterFlamethrowerCollisionActor D_800CC2D0[];

s32 func_1505D024(void *, s32, u16, s32);
s32 func_1518D1C0(void *, s16, s16, u8, u8, s32, void *);
extern u8 D_800A8A84;
extern f32 D_800CC2E4;
extern f32 D_800CC2E8;
extern f32 D_800CC2EC;
extern u16 D_800CC34A;
extern s16 D_800CC3B4;
extern s16 D_800CC3B6;
extern s16 D_800CC3B8;

s32 func_15198570(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerPoint *points;
    s32 index;
    CharacterFlamethrowerCollisionActor *actor;
    Vec3f position;
    f32 radius;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ratio;
    f32 scale;
    f32 distance;

    state = arg0->state;
    points = arg0->points;
    actor = D_800CC2D0;
    index = arg0->point_end;
    while (index != arg0->point_index) {
        index--;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        position = points[index].position;
        radius = actor->radius;
        height = actor->height;
        dx = position.x - actor->x;
        dz = position.z - actor->z;
        ratio = radius / height;
        scale = (1.0f + ratio) * 0.5f;
        dy = position.y - (actor->y + (f32)actor->y_offset);
        dy *= scale;
        distance = dx * dx + dy * dy + dz * dz;
        if (distance < radius * radius) {
            func_1505D024(D_800CC2D0, 0x60006, actor->unk7A, ((s32)state->identity - (s32)D_800CC2D0) / 0x32C);
            func_1518D1C0(D_800CC2D0, 0xB, 0, 1, ((u8 *)arg0)[0xC], ((u8 *)arg0)[1], &D_800A8A84);
            while (index != arg0->point_index) {
                arg0->point_index++;
                if (arg0->point_index == arg0->point_capacity) {
                    arg0->point_index = 0;
                }
                arg0->unk2C--;
            }
        }
    }
    return 1;
}

s32 func_151987CC(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerPoint *points;
    CharacterFlamethrowerCollisionActor *actor;
    s32 index;
    s32 i;
    Vec3f position;
    f32 radius;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ratio;
    f32 scale;
    f32 distance;

    state = arg0->state;
    points = arg0->points;
    for (i = 0; i < 25; i++) {
        actor = &D_800CC2D0[i];
        if (actor->active == 0 || actor->disabled != 0 || state->identity->unk3B == actor->generation) {
            continue;
        }
        index = arg0->point_end;
        while (index != arg0->point_index) {
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            position = points[index].position;
            radius = actor->radius;
            height = actor->height;
            dx = position.x - actor->x;
            dz = position.z - actor->z;
            ratio = radius / height;
            scale = (1.0f + ratio) * 0.5f;
            dy = position.y - (actor->y + (f32)actor->y_offset);
            dy *= scale;
            distance = dx * dx + dy * dy + dz * dz;
            if (distance < radius * radius + 2500.0f) {
                while (index != arg0->point_index) {
                    arg0->point_index++;
                    if (arg0->point_index == arg0->point_capacity) {
                        arg0->point_index = 0;
                    }
                    arg0->unk2C--;
                }
            }
        }
    }
    return 1;
}

typedef struct CharacterFlamethrowerGroups {
    u8 ids[3];
} CharacterFlamethrowerGroups;

typedef struct CharacterFlamethrowerFlame {
    u8 unk_00[0x8];
    struct CharacterFlamethrowerFlame *next;
    u8 unk_0C[0x85];
    s8 unk_91;
    s16 unk_92;
    s32 unk_94;
    Vec3f position;
    u8 unk_A4[0x4];
    f32 unk_A8;
    u8 unk_AC[0x8];
    f32 unk_B4;
    f32 unk_B8;
    u8 unk_BC[0xC];
    f32 unk_C8;
    u8 unk_CC[0x21];
    u8 unk_ED;
} CharacterFlamethrowerFlame;

typedef struct CharacterFlamethrowerModelSlot {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    void *unk_10;
} CharacterFlamethrowerModelSlot;

extern CharacterFlamethrowerGroups D_8008F8A0;
extern CharacterFlamethrowerFlame *D_800DCE50[];
extern s8 D_800DD190;
extern CharacterFlamethrowerFlame *D_800DD198[];
extern CharacterFlamethrowerModelSlot D_800DDE80[];
void func_15183ACC(s32);
s32 func_1510F8D8(s32, s32, s32, s32 *);

s32 func_1519897C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerRibbonNode *points;
    CharacterFlamethrowerIdentity *identity;
    CharacterFlamethrowerIdentityCounter *control;
    CharacterFlamethrowerFlame *node;
    s32 index;
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x8C that no instruction touches; without this local the frame is 0xC0 not 0xC8 (score 74)
    f32 distSq;
    CharacterFlamethrowerGroups groups;
    Vec3f position;

    state = arg0->state;
    points = arg0->points;
    groups = D_8008F8A0;
    identity = state->identity;
    control = identity->unk_31C;
    if (control == NULL) {
        return 0;
    }
    if (control->unk_58 != 1) {
        identity->unk_2F8 &= 0xFEFF;
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (D_800DCE50[groups.ids[i]] != NULL) {
            node = D_800DCE50[groups.ids[i]];
            index = arg0->point_end;
            D_800DD190++;
            while (node != NULL) {
                D_800DD198[D_800DD190] = node->next;
                x = node->position.x;
                y = node->position.y;
                z = node->position.z;
                while (index != arg0->point_index) {
                    index--;
                    if (index < 0) {
                        index = arg0->point_capacity - 1;
                    }
                    position = points[index].position;
                    radius = points[index].width;
                    dx = position.x - x;
                    dy = position.y - y;
                    dz = position.z - z;
                    distSq = dx * dx + dy * dy + dz * dz;
                    // RULE-EXCEPTION: loop form, the continue guard adds the loop block that keeps points memory-resident at sp+0xC0 (sw $t6/lw) like the reference; an if-body scores 1500
                    if (!(distSq < radius * radius + 900.0f)) {
                        continue;
                    }
                    func_15183ACC(5);
                    func_15168B10(node, 0x18);
                    node->unk_ED = 5;
                    node->unk_94 = D_800DDE80[5].unk_08;
                    node->unk_92 = 9;
                    node->unk_B8 = 40.0f;
                    node->unk_A8 = 40.0f;
                    node->unk_B4 = 0.0f;
                    node->unk_C8 = func_1510F8D8(node->position.x, node->position.y, node->position.z, NULL);
                    node->unk_91 = 4;
                }
                node = D_800DD198[D_800DD190];
            }
            D_800DD190--;
        }
    }
    return 1;
}
void func_15198C60(void) {
    func_10010F30(0x1AA, 0x7FFF, 0x40, 0, 0);
}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);

void func_15198C90(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    f32 (*points)[9] = actor->points;
    u16 sound;

    if (actor->unk2C != 0) {
        sound = state->kind.jet.unk66;
        if (sound != 0) {
            func_1000F91C(sound, 0x7FFF, 0, 0, 0,
                         (s32)points[actor->point_index][0], (s32)points[actor->point_index][1], (s32)points[actor->point_index][2],
                         500, 5000);
        }
    }
}
void func_15198D40(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *temp_v0 = arg0->state;
    u16 temp_a0;

    if (arg0->unk2C != 0) {
        temp_a0 = temp_v0->kind.jet.unk66;
        if (temp_a0 != 0) {
            func_100111C8(temp_a0);
        }
    }
}

void func_15198D7C(s32 arg0) {

}

typedef struct {
    f32 radius, speed, speedRange, size, sizeRange, growth, growthRange;
    s16 life, lifeRange, fade, fadeRange;
} CharacterFlamethrowerBurstPreset;
typedef struct {
    s32 words[7];
    s8 callback, endCallback;
    u8 pad1E[2];
} CharacterFlamethrowerBurstFlags;
typedef struct {
    f32 size;
    Vec3f velocity;
    f32 growth;
    f32 unk_14;
    u8 red, green, blue, alpha;
    s16 unk_1C, unk_1E;
} CharacterFlamethrowerBurstMotion;
extern CharacterFlamethrowerBurstPreset D_800A8728[];
f32 func_150ADA68(void);

void func_15198D88(CharacterFlamethrowerActor *arg0, Vec3f *arg1) {
    CharacterFlamethrowerBurstFlags flags;
    f32 speed;
    f32 cosine1;
    CharacterFlamethrowerJetSpawn spawn;
    CharacterFlamethrowerBurstMotion motion;
    f32 sine1;
    f32 cosine2;
    f32 z;
    f32 sine2;
    f32 x;
    f32 y;
    u8 angle1;
    u8 angle2;
    u32 rnd;
    CharacterFlamethrowerBurstPreset *preset;
    CharacterFlamethrowerJet *state;

    state = (CharacterFlamethrowerJet *)arg0->state;
    preset = &D_800A8728[state->unk74];
    spawn.unkE = 1;
    motion.green = 10;
    motion.blue = 255;
    motion.red = 40;
    motion.alpha = 130;
    *(Vec3f *)spawn.position = *(Vec3f *)arg0->position;
    flags.words[0] = 0;
    flags.words[1] = 1;
    flags.words[2] = 0x160600;
    flags.words[3] = 3;
    flags.words[4] = 16;
    flags.words[5] = 128;
    flags.words[6] = 32;
    flags.callback = 0;
    flags.endCallback = 9;
    do {
        speed = func_150ADA68() * preset->speedRange + preset->speed;
        rnd = func_150ADA20();
        angle1 = rnd & 255;
        rnd = func_150ADA20();
        angle2 = rnd & 255;
        cosine1 = func_151423D8(angle1 - 64);
        sine1 = func_151423D8(angle1);
        cosine2 = func_151423D8(angle2 - 64);
        sine2 = func_151423D8(angle2);
        x = arg1->x + preset->radius * sine2 * cosine1;
        y = arg1->y - preset->radius * cosine2;
        z = arg1->z + preset->radius * sine2 * sine1;
        spawn.unk15 = func_150ADA20() % (u32)(preset->fadeRange + 1) + preset->fade;
        spawn.unkC = func_150ADA20() % (u32)(preset->lifeRange + 1) + preset->life;
        motion.size = func_150ADA68() * preset->sizeRange + preset->size;
        motion.growth = func_150ADA68() * preset->growthRange + preset->growth;
        motion.velocity.x = (x - arg0->position[0]) * speed;
        motion.velocity.y = (y - arg0->position[1]) * speed;
        motion.velocity.z = (z - arg0->position[2]) * speed;
        func_15147DA0(&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0,
                     *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
        state->unk7C -= 1.0f;
    } while (state->unk7C > 1.0f);
}
typedef struct CharacterFlamethrowerEmissionPreset {
    f32 radius;
    f32 speed;
    f32 speed_range;
    s16 acceleration;
    s16 acceleration_range;
    s16 fade;
    s16 fade_range;
    s16 size;
    s16 size_range;
} CharacterFlamethrowerEmissionPreset;

typedef struct CharacterFlamethrowerEmission {
    void *texture;
    char pad4[8]; /* Read only with flags 0x100 or negative size; absent here. */
    s16 frame;
    s16 frame_rate;
    s16 position[3];
    s16 velocity_x;
    s16 velocity_z;
    char pad1A[2];
    u8 fraction_x;
    u8 fraction_y;
    u8 fraction_z;
    s8 callback;
    s16 velocity_y;
    s16 acceleration;
    s16 width;
    s16 height;
    s16 lifetime;
    s8 fade;
    char pad2B;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 environment[3];
    char pad33;
    u16 flags;
    char pad36[2];
} CharacterFlamethrowerEmission;

f32 func_150ADA68(void);
extern u8 D_80090514[];
extern CharacterFlamethrowerEmissionPreset D_800A8770[];

void func_151990AC(CharacterFlamethrowerActor *arg0, Vec3f *arg1) {
    f32 speed;
    CharacterFlamethrowerEmission packet;
    f32 cosine1;
    f32 sine1;
    f32 cosine2;
    f32 sine2;
    f32 x;
    f32 y;
    f32 z;
    u8 angle1;
    u8 angle2;
    u32 rnd;
    CharacterFlamethrowerEmissionPreset *preset;
    CharacterFlamethrowerJet *state;

    state = (CharacterFlamethrowerJet *)arg0->state;
    preset = &D_800A8770[state->unk80];
    packet.position[0] = arg0->position[0];
    packet.position[1] = arg0->position[1];
    packet.position[2] = arg0->position[2];
    packet.fraction_x = 0;
    packet.fraction_z = 0;
    packet.fraction_y = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.environment[0] = 0;
    packet.environment[1] = 0;
    packet.environment[2] = 0;
    packet.alpha = 0xFF;
    packet.callback = -1;
    packet.flags = 0x12;
    packet.frame = 0;
    packet.frame_rate = 0;
    packet.texture = D_80090514;
    packet.lifetime = 300;
    do {
        speed = func_150ADA68() * preset->speed_range + preset->speed;
        rnd = func_150ADA20();
        angle1 = rnd & 255;
        rnd = func_150ADA20();
        angle2 = rnd & 255;
        cosine1 = func_151423D8(angle1 - 64);
        sine1 = func_151423D8(angle1);
        cosine2 = func_151423D8(angle2 - 64);
        sine2 = func_151423D8(angle2);
        x = arg1->x + preset->radius * sine2 * cosine1;
        y = arg1->y - preset->radius * cosine2;
        z = arg1->z + preset->radius * sine2 * sine1;
        packet.velocity_x = (x - arg0->position[0]) * speed;
        packet.velocity_y = (y - arg0->position[1]) * speed;
        packet.velocity_z = (z - arg0->position[2]) * speed;
        packet.acceleration = func_150ADA20() % (u32)(preset->acceleration_range + 1) + preset->acceleration;
        packet.fade = func_150ADA20() % (u32)(preset->fade_range + 1) + preset->fade;
        packet.width = packet.height = func_150ADA20() % (u32)(preset->size_range + 1) + preset->size;
        func_15167D84(&packet, 0, 0, -1, *((u8 *)arg0 + 0xC), *((u8 *)arg0 + 1));
        state->unk88 -= 1.0f;
    } while (state->unk88 > 1.0f);
}
void func_151993B4(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state = arg0->state;

    arg0->unk30 = 0;
    arg0->flags1E &= 0xFFFD;
    state->flags6 |= 1;
    state->flags6 |= 4;
}
extern u8 D_800A8A9C;
extern CharacterFlamethrowerSlot *D_800E0900[];

void func_151993E4(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *temp_v0;
    CharacterFlamethrowerIdentity *temp_v1;
    s32 var_a1;
    s32 var_a2;
    u8 *var_t0;
    s32 temp_a3;

    temp_v0 = arg0->state;
    temp_v1 = temp_v0->identity;
    var_a1 = 0;
    var_a2 = 0;
    temp_a3 = temp_v1->unk3B;
    var_t0 = &D_800A8A9C;
    do {
        if (temp_a3 == *var_t0) {
            var_a2 = 1;
        } else {
            var_a1++;
            var_t0++;
        }
    } while ((var_a2 == 0) && (var_a1 < 6));
    if (var_a2 != 0) {
        D_800E0900[var_a1]->active = 0;
    }
}
void func_1519944C(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *temp_v0;
    CharacterFlamethrowerIdentity *temp_v1;
    s32 var_a1;
    s32 var_a2;
    u8 *var_t0;
    s32 temp_a3;

    temp_v0 = arg0->state;
    temp_v1 = temp_v0->identity;
    var_a1 = 0;
    var_a2 = 0;
    temp_a3 = temp_v1->unk3B;
    var_t0 = &D_800A8A9C;
    do {
        if (temp_a3 == *var_t0) {
            var_a2 = 1;
        } else {
            var_a1++;
            var_t0++;
        }
    } while ((var_a2 == 0) && (var_a1 < 6));
    if (var_a2 != 0) {
        D_800E0900[var_a1]->active = 1;
    }
}
typedef struct {
    CharacterFlamethrowerIdentity *owner;
    u8 generation, joint, flags, pad07;
    Vec3f first, second;
    u8 pad20[0x14];
    s8 initialize, field35, field36, sound;
    u8 field38, field39, size;
    u8 pad3B[0x11];
} CharacterFlamethrowerSeed;
typedef struct { s32 words[17]; } CharacterFlamethrowerRecord44;
typedef struct { s32 words[15]; } CharacterFlamethrowerRecord3C;
typedef struct {
    s32 kind;
    CharacterFlamethrowerSeed seed;
    u8 red, green, blue, alpha, flags;
    u8 pad55[3];
    CharacterFlamethrowerRecord44 first, second;
    CharacterFlamethrowerRecord3C third;
} CharacterFlamethrowerSetup;
typedef struct {
    CharacterFlamethrowerSeed seed;
    CharacterFlamethrowerRecord44 first, second;
    CharacterFlamethrowerRecord3C third;
    Vec3f firstPosition, secondPosition;
    f32 field128, field12C;
    u8 pad130[4];
    f32 field134, field138, field13C, size, minimum;
    void *light;
    f32 field14C;
    u8 flags, field151;
    s16 field152;
} CharacterFlamethrowerInitialState;
typedef struct {
    union {
        Vec3f vector;
        f32 values[3];
    } position;
    s16 lifetime;
    u16 kind;
    s32 flags;
    u8 mode, id;
    u8 pad16[6];
} CharacterFlamethrowerFullSpawn;

void func_15145EA4(s32 *, s32 *, s32, s32);
s32 func_1519C09C(s32, f32 *, u8, u8, u8, u8, u8, s32);
extern void (*D_8008F8A4[])(void *);
extern s16 (*D_8008F8B8[])(void);

void *func_151994B8(s32 arg0, CharacterFlamethrowerSetup *arg1, u8 arg2, s32 arg3) {
    CharacterFlamethrowerActor *result;
    CharacterFlamethrowerFullSpawn spawn;
    CharacterFlamethrowerInitialState initial;
    CharacterFlamethrowerIdentity *owner;
    Vec3f *inputs[2];
    Vec3f *outputs[2];
    CharacterFlamethrowerState *state;

    owner = arg1->seed.owner;
    if (*(s32 *)((u8 *)owner + 0x1D4) == 0) {
        return NULL;
    }
    spawn.id = arg1->kind;
    spawn.lifetime = 0x12C;
    spawn.kind = 0x12;
    spawn.flags = 0xE;
    spawn.mode = 0;
    initial.seed = arg1->seed;
    inputs[0] = &initial.seed.first;
    inputs[1] = &initial.seed.second;
    outputs[0] = &initial.firstPosition;
    outputs[1] = &initial.secondPosition;
    func_15145EA4((s32 *)inputs, (s32 *)outputs,
                   *(s32 *)((u8 *)owner + 0x1D4) + (initial.seed.joint << 6), 2);
    {
        s32 flag8;
        s32 flag4;
        s32 flag2;
        s32 flag32;
        s32 flags;

        spawn.position.vector = initial.firstPosition;
        initial.field128 = 0.0f;
        initial.field12C = 0.0f;
        initial.size = (f32)(u32)initial.seed.size;
        initial.minimum = -16384.0f;
        initial.first = arg1->first;
        initial.field134 = 0.0f;
        initial.second = arg1->second;
        initial.field138 = 0.0f;
        initial.third = arg1->third;
        initial.field13C = 0.0f;
        initial.field14C = 0.0f;
        flags = arg1->flags;
        flag8 = (flags & 8) ? 8 : 0;
        flag4 = (flags & 4) ? 4 : 0;
        flag2 = (flags & 2) ? 2 : 0;
        flag32 = (flags & 0x10) ? 0x20 : 0;
        initial.flags = flag32 | flag2 | flag4 | flag8;
        initial.field152 = 0;
        initial.field151 = 0;
        result = func_15147A80(&spawn, (void *)(arg0 + 0x158), 0x28,
                               0xC, 0xC, 0xC, 0, 0, 0, arg2, arg3);
        if (result != NULL) {
            state = result->state;
            func_10022EC0(state, &initial, 0x154);
            if (initial.seed.sound != -1) {
                state->unk130 = D_8008F8B8[initial.seed.sound]();
            } else {
                state->unk130 = 0;
            }
            if (initial.seed.initialize != -1) {
                D_8008F8A4[initial.seed.initialize](result);
            }
            if (arg1->flags & 1) {
                state->unk148 = (void *)func_1519C09C((s32)result, spawn.position.values,
                                   arg1->red, arg1->green, arg1->blue, arg1->alpha,
                                   arg2, arg3);
            } else {
                state->unk148 = NULL;
            }
        }
    }
    return result;
}
void func_15199834(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerLocal sp18;

    if (arg0 != 0) {
        sp18.actor = arg0;
        sp18.unk4 = arg0->unk3B;
        func_15147D64(&sp18, 0x26, arg0);
    }
}
void func_1519986C(CharacterFlamethrowerActor *actor, CharacterFlamethrowerEvent *event, u8 kind) {
    s32 key;
    CharacterFlamethrowerState *state = actor->state;

    if (kind == 0 || kind == 2 || kind == 0x26) {
        if (event->removed.identity == state->identity || event->removed.generation == state->generation) {
            func_1516972C(actor);
        }
    } else if (kind == 0x2D) {
        actor = (CharacterFlamethrowerActor *)event->replaced.first;
        key = (s32)state->identity;
        if ((s32)actor == key) {
            state->identity = event->replaced.second;
            state->generation = event->replaced.second_generation;
            return;
        }
        key = (s32)event->replaced.second ^ key;
        if (key == 0) {
            state->identity = (CharacterFlamethrowerIdentity *)actor;
            state->generation = event->replaced.first_generation;
        }
    }
}
void func_15199928(void *arg0) {
    func_15199980(arg0);
    func_151478F4(arg0);
}
void func_15199954(void *arg0) {
    func_15199980(arg0);
    func_15147928(arg0);
}
void func_15199980(void *arg0) {
    CharacterFlamethrowerState *var_v1;
    s8 temp_v0;
    s8 temp_v0_2;
    void *temp_a0;

    var_v1 = ((CharacterFlamethrowerActor *)arg0)->state;
    temp_v0 = var_v1->unk39;
    if (temp_v0 != -1) {
        D_8008F8C0[temp_v0]();
    }
    temp_v0_2 = var_v1->unk36;
    if (temp_v0_2 != -1) {
        D_8008F8B4[temp_v0_2](arg0);
    }
    temp_a0 = var_v1->unk148;
    if (temp_a0 != 0) {
        func_1516972C(temp_a0);
    }
    return;
}
typedef struct CharacterFlamethrowerMovingPoint {
    Vec3f position;
    Vec3f velocity;
    f32 size;
    f32 length;
    u8 alpha;
    u8 pad21[3];
    f32 texture;
} CharacterFlamethrowerMovingPoint;

typedef struct CharacterFlamethrowerShortPosition {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
} CharacterFlamethrowerShortPosition;

typedef struct CharacterFlamethrowerAttachment {
    u8 pad0[0x14];
    CharacterFlamethrowerShortPosition *position;
} CharacterFlamethrowerAttachment;

extern s32 (*D_8008F8C4[])(CharacterFlamethrowerActor *);
extern void (*D_8008F8BC[])(CharacterFlamethrowerActor *);
void func_1519BE1C(Vec3f *, Vec3f *, f32, f32);

s32 func_15199A10(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerMovingPoint *point;
    s32 index;
    CharacterFlamethrowerState *state;
    u8 *points;
    CharacterFlamethrowerShortPosition *position;
    CharacterFlamethrowerMovingPoint *head;

    state = arg0->state;
    points = arg0->points;
    state->flags150 &= ~0x10;
    if ((arg0->unk2C < 2) && (arg0->flags1E & 8)) {
        return 0;
    }
    if ((state->callback48 != -1) && (D_8008F8C4[state->callback48](arg0) == 0)) {
        return 0;
    }
    index = arg0->point_end;
    if (index != arg0->point_index) {
        do {
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            point = (CharacterFlamethrowerMovingPoint *)(index * 0x28 + points);
            func_1519BE1C(&point->position, &point->velocity, state->gravity, D_800BE9A4);
            point->size += state->size_rate * D_800BE9A4;
        } while (index != arg0->point_index);
    }
    {
        CharacterFlamethrowerAttachment *attachment = (CharacterFlamethrowerAttachment *)state->unk148;
        if ((attachment != 0) && (arg0->unk2C >= 2)) {
            s32 idx = arg0->point_index;
            position = attachment->position;
            head = (CharacterFlamethrowerMovingPoint *)(idx * 0x28 + points);
            position->x = (s16)(s32)head->position.x;
            position->y = (s16)(s32)head->position.y;
            position->z = (s16)(s32)head->position.z;
        }
    }
    if (state->callback38 != -1) {
        D_8008F8BC[state->callback38](arg0);
    }
    state->flags150 &= ~1;
    if (arg0->unk2C > 0) {
        arg0->last_position = ((CharacterFlamethrowerMovingPoint *)points)[arg0->point_index].position;
    } else {
        arg0->last_position.x = 0.0f;
        arg0->last_position.y = 0.0f;
        arg0->last_position.z = 0.0f;
    }
    return 1;
}
typedef struct CharacterFlamethrowerSmokeParticle {
    s32 config;
    s32 mode;
    s16 kind;
    s16 lifetime;
    s32 unk_C;
    s32 unk_10;
    u8 colors[10];
    s16 unk_1E;
    s16 unk_20;
    s16 unk_22;
    f32 scale;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f vector1;
    Vec3f velocity;
    f32 unk_54;
    u32 flags;
    s32 unk_5C;
    s8 bytes[6];
    u8 unk_66;
    u8 unk_67;
    s16 unk_68;
    u8 unk_6A[2];
    f32 unk_6C;
} CharacterFlamethrowerSmokeParticle;

typedef struct CharacterFlamethrowerSmokeSpawn {
    Vec3f position;
    s16 life;
    s16 enabled;
    s32 active;
    s8 unk_14;
    u8 fade;
    u8 unk_16[2];
    s32 unk_18;
} CharacterFlamethrowerSmokeSpawn;

typedef struct CharacterFlamethrowerFlashEvent {
    u8 type;
    u8 unk_1;
    s16 duration;
    u8 field4;
    u8 field5;
    s8 field6;
    u8 unk_7;
} CharacterFlamethrowerFlashEvent;

void func_15145740(void *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 func_15146078(f32 *, Vec3f *, Vec3f *);
void *func_151D8868(u8 *, s32, u8, s32);

s32 func_15199C34(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerMovingPoint *points;
    CharacterFlamethrowerIdentity *identity;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f fourth;

    state = arg0->state;
    points = arg0->points;
    identity = state->identity;
    if (identity->unk_0 == 0 || identity->unk3B != state->generation) {
        return 0;
    }
    if ((identity->unk_74 & 0xF) == 0xF) {
        state->flags150 |= 0x10;
    } else {
        state->flags150 &= ~0x10;
    }
    if (identity->unk_1D4) {
        Vec3f *inputs[4];
        Vec3f *outputs[4];

        inputs[0] = &state->first;
        inputs[1] = &state->second;
        inputs[2] = &state->smoke.offset;
        inputs[3] = &state->particle.offset;
        outputs[0] = &first;
        outputs[1] = &second;
        outputs[2] = &third;
        outputs[3] = &fourth;
        func_15145EA4((s32 *)inputs, (s32 *)outputs, identity->unk_1D4 + (state->joint << 6), 4);
        state->flags150 &= ~1;
    } else {
        Vec3f forward;
        Vec3f up;

        func_15145740(identity, &forward, &up, NULL, 0.0f);
        first.x = identity->position.x;
        first.y = identity->position.y + 33.0f;
        first.z = identity->position.z;
        second.x = forward.x * 0.032f + first.x;
        second.y = forward.y * 0.032f + first.y;
        second.z = forward.z * 0.032f + first.z;
        state->flags150 |= 1;
    }
    *(Vec3f *)arg0->position = first;
    state->unk_12C += state->unk_24 * D_800BE9A4;
    if (state->unk_12C > 1.0f) {
        f32 inverse;
        f32 size;
        f32 sizeStep;
        Vec3f delta1;
        Vec3f delta2;
        Vec3f current1;
        Vec3f current2;
        f32 step1x;
        f32 step1y;
        f32 step1z;
        f32 step2x;
        f32 step2y;
        f32 step2z;

        inverse = 1.0f / state->unk_12C;
        size = state->unk_128 + D_800BE9A4;
        sizeStep = size * inverse;
        current1 = state->unk_110;
        current2 = state->unk_11C;
        delta1.x = first.x - state->unk_110.x;
        delta1.y = first.y - state->unk_110.y;
        delta1.z = first.z - state->unk_110.z;
        delta2.x = second.x - state->unk_11C.x;
        delta2.y = second.y - state->unk_11C.y;
        delta2.z = second.z - state->unk_11C.z;
        step1x = delta1.x * inverse;
        step1y = delta1.y * inverse;
        step1z = delta1.z * inverse;
        step2x = delta2.x * inverse;
        step2y = delta2.y * inverse;
        step2z = delta2.z * inverse;
        do {
            CharacterFlamethrowerMovingPoint *point;

            point = &points[arg0->point_end];
            point->position = current1;
            point->velocity.x = current2.x - current1.x;
            point->velocity.y = current2.y - current1.y;
            point->velocity.z = current2.z - current1.z;
            point->size = state->width;
            point->length = 0.0f;
            point->alpha = state->alpha3A;
            point->texture = state->texture144;
            func_1519BE1C(&point->position, &point->velocity, state->gravity, size);
            point->size += state->size_rate * size;
            CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_end, arg0->point_capacity);
            arg0->unk2C++;
            if (arg0->point_end == arg0->point_index) {
                CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_index, arg0->point_capacity);
                arg0->unk2C--;
            }
            current1.x += step1x;
            current1.y += step1y;
            current1.z += step1z;
            current2.x += step2x;
            current2.y += step2y;
            current2.z += step2z;
            size -= sizeStep;
            state->unk_12C -= 1.0f;
        } while (state->unk_12C > 1.0f);
        state->unk_110 = current1;
        state->unk_11C = current2;
        state->unk_128 = size;
    }
    if (identity->unk_1D4 && (identity->unk_74 & 0xF) != 0xF) {
        state->unk_138 += (state->smoke.rate + func_150ADA68() * state->smoke.rate_range) * D_800BE9A4;
        if (state->unk_138 > 1.0f) {
            CharacterFlamethrowerSmokeSpawn spawn;
            CharacterFlamethrowerBurstMotion motion;
            CharacterFlamethrowerBurstFlags flags;

            flags.words[1] = 0x200005;
            flags.words[2] = 0x1F0600;
            flags.words[3] = 3;
            flags.words[4] = 0x22;
            flags.words[0] = 0;
            flags.words[5] = 0x80;
            flags.words[6] = 0x20;
            flags.callback = 0;
            flags.endCallback = 7;
            spawn.enabled = 0x15;
            spawn.active = 1;
            spawn.unk_14 = -1;
            motion.red = 0x68;
            motion.green = 0xA;
            motion.blue = 0xFF;
            motion.unk_14 = -10000.0f;
            motion.unk_1C = state->smoke.unk_40;
            motion.unk_1E = state->smoke.unk_42;
            do {
                spawn.fade = func_150ADA20() % (state->smoke.fade_range + 1) + state->smoke.fade;
                spawn.life = func_150ADA20() % (state->smoke.life_range + 1) + state->smoke.life;
                motion.size = func_150ADA68() * state->smoke.size_range + state->smoke.size;
                {
                    Vec3f direction;
                    Vec3f basis1;
                    Vec3f basis2;
                    f32 cone2;
                    f32 cone1;
                    f32 speed;

                    spawn.position = first;
                    direction = third;
                    direction.x -= spawn.position.x;
                    direction.y -= spawn.position.y;
                    direction.z -= spawn.position.z;
                    if (func_15146078(&direction.x, &basis1, &basis2) != 0) {
                        speed = func_150ADA68() * state->smoke.speed_range + state->smoke.speed;
                        func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * state->smoke.spread, &cone1, &cone2);
                        motion.velocity.x = (basis1.x * cone1 + basis2.x * cone2 + direction.x) * speed;
                        motion.velocity.y = (basis1.y * cone1 + basis2.y * cone2 + direction.y) * speed;
                        motion.velocity.z = (basis1.z * cone1 + basis2.z * cone2 + direction.z) * speed;
                        motion.growth = func_150ADA68() * state->smoke.growth_range + state->smoke.growth;
                        motion.alpha = func_150ADA68() * state->smoke.alpha_range + state->smoke.alpha;
                        func_15147DA0(&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0, arg0->unkC, arg0->unk1);
                    }
                    state->unk_138 -= 1.0f;
                }
            } while (state->unk_138 > 1.0f);
        }
    }
    if (identity->unk_1D4 && (identity->unk_74 & 0xF) != 0xF) {
        state->unk_13C += (state->particle.rate + func_150ADA68() * state->particle.rate_range) * D_800BE9A4;
        if (state->unk_13C > 1.0f) {
            CharacterFlamethrowerSmokeParticle particle;

            particle.colors[9] = 0x28;
            particle.kind = 0x2203;
            particle.config = 0x200005;
            particle.mode = 0x1F0600;
            particle.unk_C = 0;
            particle.unk_10 = 0;
            particle.colors[0] = 0xFF;
            particle.colors[1] = 0xFF;
            particle.colors[2] = 0xFF;
            particle.colors[3] = 0xFF;
            particle.colors[4] = 0xFF;
            particle.colors[5] = 0xFF;
            particle.colors[6] = 0xFF;
            particle.position = first;
            particle.vector1.x = 0.0f;
            particle.vector1.y = 0.0f;
            particle.vector1.z = 0.0f;
            particle.unk_1E = state->particle.unk_38;
            particle.unk_20 = state->particle.unk_3A;
            particle.unk_22 = 1;
            particle.scale = 1.0f;
            particle.flags = 0xC207;
            particle.bytes[0] = 6;
            particle.bytes[1] = 8;
            particle.bytes[2] = -1;
            particle.bytes[3] = -1;
            particle.bytes[4] = -1;
            particle.bytes[5] = 0;
            do {
                particle.lifetime = func_150ADA20() % (state->particle.life_range + 1) + state->particle.life;
                particle.colors[7] = func_150ADA20() % (state->particle.alpha_range + 1) + state->particle.alpha;
                particle.width = particle.height = func_150ADA68() * state->particle.size_range + state->particle.size;
                {
                    Vec3f direction2;
                    Vec3f basis3;
                    Vec3f basis4;
                    f32 cone4;
                    f32 cone3;
                    f32 speed;

                    direction2 = fourth;
                    direction2.x -= particle.position.x;
                    direction2.y -= particle.position.y;
                    direction2.z -= particle.position.z;
                    if (func_15146078(&direction2.x, &basis3, &basis4) != 0) {
                        speed = func_150ADA68() * state->particle.speed_range + state->particle.speed;
                        func_15143874(func_150ADA20() & 0xFF, func_150ADA68() * state->particle.spread, &cone3, &cone4);
                        particle.velocity.x = (basis3.x * cone3 + basis4.x * cone4 + direction2.x) * speed;
                        particle.velocity.y = (basis3.y * cone3 + basis4.y * cone4 + direction2.y) * speed;
                        particle.velocity.z = (basis3.z * cone3 + basis4.z * cone4 + direction2.z) * speed;
                        particle.unk_54 = func_150ADA68() * state->particle.unk_34 + state->particle.unk_30;
                        func_15130280(&particle, 1, NULL, 0, arg0->unkC, arg0->unk1);
                    }
                    state->unk_13C -= 1.0f;
                }
            } while (state->unk_13C > 1.0f);
        }
    }
    state->unk_151 += D_800BE9E4;
    if (state->unk_151 >= 0x3D) {
        CharacterFlamethrowerIdentity *owner;

        owner = state->identity;
        if (owner != NULL && owner->unk_31C != NULL) {
            owner->unk_31C->unk_1AA++;
        }
        state->unk_151 = 0;
    }
    if ((state->flags150 & 8) && identity->unk_318 != NULL) {
        state->unk_152 -= D_800BE9E4;
        if (state->unk_152 < 0) {
            CharacterFlamethrowerFlashEvent event;

            event.type = 1;
            event.duration = func_150ADA20() % 21U + 20;
            event.field5 = 1 << identity->unk_318->unk_23D;
            event.field4 = func_150ADA20() % 7U + 2;
            event.field6 = -1;
            func_151D8868((u8 *)&event, 0, arg0->unkC, arg0->unk1);
            state->unk_152 = func_150ADA20() % 21U + 120;
        }
    }
    return 1;
}
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 func_15144528(f32, f32, f32);
void func_15143794(s16, s16, f32, void *);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_1508B20C(f32, f32, f32, f32);
extern s32 (*D_8008F8A8[])(CharacterFlamethrowerActor *);
extern u8 D_800A4AA0[];

typedef struct CharacterFlamethrowerSparkMotion {
    Vec3f velocity;
    Vec3f origin_velocity;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
} CharacterFlamethrowerSparkMotion;

typedef struct CharacterFlamethrowerSpark {
    u8 pad0[0x110];
    CharacterFlamethrowerSparkMotion motion;
} CharacterFlamethrowerSpark;

typedef struct CharacterFlamethrowerSparkPacket {
    u8 kind;
    u8 mode;
    s16 flags;
    s16 lifetime;
    u8 pad06[2];
    s32 unk08;
    s32 unk0C;
    u8 color[4];
    f32 unk14;
    f32 unk18;
    Vec3f start;
    Vec3f end;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    s32 unk40;
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47;
    s32 unk48;
} CharacterFlamethrowerSparkPacket;

s32 func_1519A9A4(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerMovingPoint *points;
    f32 limit;
    CharacterFlamethrowerIdentity *identity;
    Vec3f *end;
    s32 last;
    Vec3f hit;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 distance;
    f32 dz;
    Vec3f *previous;
    s32 index;
    Vec3f delta;
    s32 tailIndex;
    f32 t;
    f32 fade;
    f32 range;
    f32 inverse;
    f32 total;
    s32 i;
    CharacterFlamethrowerMovingPoint *record;
    s32 hitFound;
    s32 textureIndex;
    f32 textureSum;
    u8 mode;
    CharacterFlamethrowerMovingPoint *texturePoint;
    s32 head;
    s32 next;
    CharacterFlamethrowerSparkPacket packet;
    CharacterFlamethrowerSparkMotion motion;
    f32 size;
    f32 sum;
    s32 found;
    CharacterFlamethrowerMovingPoint *prior;
    Vec3f position;
    s32 j;
    Vec3f direction;
    Vec3f *first;
    f32 threshold;
    f32 fraction;
    CharacterFlamethrowerMovingPoint *headPoint;
    CharacterFlamethrowerMovingPoint *nextPoint;
    f32 a;
    f32 speed;
    f32 b;
    CharacterFlamethrowerSpark *spark;
    Vec3f *tail;
    Vec3f offset;

    state = arg0->state;
    points = arg0->points;
    limit = state->unk28;
    if ((state->flags150 & 4) && (arg0->unk2C >= 2)) {
        identity = state->identity;
        if (arg0->flags1E & 2) {
            end = (Vec3f *)arg0->position;
        } else {
            last = arg0->point_end;
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(last, arg0->point_capacity);
            end = &points[last].position;
        }
        x = identity->position.x;
        y = identity->position.y + 48.0f;
        z = identity->position.z;
        dx = end->x - x;
        dy = end->y - y;
        dz = end->z - z;
        hitFound = func_150AC9C0(x, y, z, dx, dy, dz, NULL, NULL, &hit.x, &hit.y, &hit.z, &distance, NULL, NULL, 0.0f);
        if (hitFound != 0 && distance < limit) {
            limit = distance;
        }
    }
    if (arg0->unk2C >= 2) {
        index = arg0->point_end;
        state->spacing = 0.0f;
        if (arg0->flags1E & 2) {
            previous = (Vec3f *)arg0->position;
        } else {
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, arg0->point_capacity);
            previous = &points[index].position;
        }
        do {
            CharacterFlamethrowerMovingPoint *point;

            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, arg0->point_capacity);
            point = &points[index];
            delta.x = point->position.x - previous->x;
            delta.y = point->position.y - previous->y;
            delta.z = point->position.z - previous->z;
            point->length = func_15143E64(&delta);
            state->spacing += point->length;
            if (limit < state->spacing) {
                if (point->length != 0) {
                    t = (state->spacing - limit) / point->length;
                    point->position.x -= delta.x * t;
                    point->position.y -= delta.y * t;
                    point->position.z -= delta.z * t;
                    point->length *= 1.0f - t;
                }
                while (index != arg0->point_index) {
                    CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_index, arg0->point_capacity);
                    arg0->unk2C--;
                }
                state->spacing = limit;
            }
            previous = &point->position;
        } while (index != arg0->point_index);
    }
    if (arg0->unk2C >= 2) {
        fade = state->spacing * state->unk3C;
        range = state->spacing - fade;
        inverse = 1.0f / range;
        total = 0.0f;
        i = arg0->point_end;
        do {
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(i, arg0->point_capacity);
            record = &points[i];
            total += record->length;
            if (fade < total) {
                f32 excess = total - fade;

                record->alpha = state->unk140 * ((range - excess) * inverse);
            } else {
                record->alpha = state->alpha3A;
            }
        } while (i != arg0->point_index);
    }
    if (arg0->unk2C >= 2) {
        f32 coordinate;

        state->texture144 += state->unk40 * D_800BE9A4;
        state->texture144 = func_15144528(state->texture144, 16383.0f, -16384.0f);
        textureIndex = arg0->point_end;
        textureSum = 0.0f;
        do {
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(textureIndex, arg0->point_capacity);
            texturePoint = &points[textureIndex];
            textureSum += texturePoint->length;
            coordinate = state->texture144 + textureSum * state->unk44;
            texturePoint->texture = func_15144528(coordinate, 16383.0f, -16384.0f);
        } while (textureIndex != arg0->point_index);
    }
    if ((arg0->unk2C >= 3) && (!(state->flags150 & 0x20) || !(state->flags150 & 0x10)) && (limit <= state->spacing)) {
        state->unk134 += (state->kind.emitter.rate + func_150ADA68() * state->kind.emitter.rate_range) *
                         points[arg0->point_index].size * D_800BE9A4;
        if (state->unk134 > 1.0f) {
            head = arg0->point_index;
            size = 0.0f;
            next = head + 1;
            if (next == arg0->point_capacity) {
                next = 0;
            }
            sum = 0.0f;
            found = 0;
            prior = NULL;
            threshold = state->spacing * state->kind.emitter.unk84;
            j = arg0->point_end;
            do {
                CharacterFlamethrowerMovingPoint *current;

                CHARACTER_FLAMETHROWER_PREVIOUS_POINT(j, arg0->point_capacity);
                current = &points[j];
                sum += current->length;
                if (threshold <= sum) {
                    found = 1;
                    if ((prior != NULL) && (current->length != 0)) {
                        fraction = (sum - threshold) / current->length;
                        position.x = current->position.x + (prior->position.x - current->position.x) * fraction;
                        position.y = current->position.y + (prior->position.y - current->position.y) * fraction;
                        position.z = current->position.z + (prior->position.z - current->position.z) * fraction;
                        size = current->size + (prior->size - current->size) * fraction;
                        direction.x = current->position.x - prior->position.x;
                        direction.y = current->position.y - prior->position.y;
                        direction.z = current->position.z - prior->position.z;
                    } else {
                        position = current->position;
                        size = current->size;
                        direction.x = 0.0f;
                        direction.y = 0.0f;
                        direction.z = 0.0f;
                    }
                }
                prior = current;
            } while ((j != arg0->point_index) && (found == 0));
            packet.unk08 = 0;
            packet.unk0C = 0;
            motion.unk1C = state->kind.emitter.unk78;
            motion.unk20 = state->kind.emitter.unk7C;
            motion.unk24 = state->kind.emitter.unk8C;
            motion.unk28 = state->kind.emitter.unk80;
            motion.unk2A = state->kind.emitter.unk82;
            packet.flags = 0x2203;
            packet.color[0] = 0xFF;
            packet.unk38 = 0.0f;
            packet.mode = 0;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.unk34 = 1.0f;
            packet.unk3C = 1.0f;
            packet.unk40 = 0x40CC05E1;
            packet.unk45 = 0xFF;
            packet.unk46 = 0;
            packet.unk47 = 7;
            packet.unk48 = 0;
            headPoint = &points[head];
            nextPoint = &points[next];
            do {
                a = func_150ADA68() * state->kind.emitter.unk60 + state->kind.emitter.unk58;
                b = func_150ADA68() * state->kind.emitter.unk64 + state->kind.emitter.unk5C;
                speed = func_150ADA68() * state->kind.emitter.unk6C + state->kind.emitter.unk68;
                packet.unk14 = 24.222889f * a;
                packet.unk18 = 3.4404585f * b;
                motion.velocity.x = nextPoint->velocity.x * speed;
                motion.velocity.y = nextPoint->velocity.y * speed;
                motion.velocity.z = nextPoint->velocity.z * speed;
                motion.origin_velocity.x = headPoint->velocity.x * speed;
                motion.origin_velocity.y = headPoint->velocity.y * speed;
                motion.origin_velocity.z = headPoint->velocity.z * speed;
                motion.unk18 = func_150ADA68() * state->kind.emitter.unk74 + state->kind.emitter.unk70;
                if (func_150ADA20() & 1) {
                    packet.kind = 0x13;
                } else {
                    packet.kind = 0x14;
                }
                packet.lifetime = func_150ADA20() % (state->kind.emitter.life_range + 1) + state->kind.emitter.life;
                func_15143794(func_150ADA20() & 0xFF, (func_150ADA20() & 0x7F) - 0x3F, size, &offset);
                packet.start.x = position.x + offset.x;
                packet.start.y = position.y + offset.y;
                packet.start.z = position.z + offset.z;
                packet.end.x = packet.start.x + direction.x;
                packet.end.y = packet.start.y + direction.y;
                packet.end.z = packet.start.z + direction.z;
                packet.unk44 = func_150ADA20() % (state->kind.emitter.unk89 + 1) + state->kind.emitter.unk88;
                mode = ((func_150ADA20() & 1) ? 1 : 0) | 2;
                spark = func_1513D2F0(&packet, D_800A4AA0, 0x1F, 0x22, 0, 0x1A, mode, 0, 0, 0x2C, arg0->unkC, arg0->unk1);
                if (spark != NULL) {
                    func_10022EC0(&spark->motion, &motion, sizeof(motion));
                }
                state->unk134 -= 1.0f;
            } while (state->unk134 > 1.0f);
        }
    }
    if (state->unk35 != -1) {
        D_8008F8A8[state->unk35](arg0);
    }
    if ((state->flags150 & 2) && (arg0->unk2C >= 2)) {
        if (arg0->flags1E & 2) {
            tail = (Vec3f *)arg0->position;
        } else {
            tailIndex = arg0->point_end - 1;
            if (tailIndex < 0) {
                tailIndex = arg0->point_capacity - 1;
            }
            tail = &points[tailIndex].position;
        }
        first = &points[arg0->point_index].position;
        func_1508B20C((first->x + tail->x) * 0.5f, (first->y + tail->y) * 0.5f, (first->z + tail->z) * 0.5f,
                      state->spacing * 0.5f);
    }
    return 1;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)
s32 func_15144B34(s32);
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_800BE616;
extern u8 D_800D9C10[];
extern u8 D_80091064[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;

Gfx *func_1519B4B8(CharacterFlamethrowerActor *arg0, Gfx *arg1, s16 arg2) {
    CharacterFlamethrowerState *state;
    Vec3f next;
    Vec3f cur;
    s32 index;
    CharacterFlamethrowerMovingPoint *records;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 previous;
    f32 lengthSquared;
    u8 flag;
    f32 nextWidth;
    f32 curWidth;
    u8 nextAlpha;
    f32 nextTexture;
    f32 curTexture;
    Vtx_t *vtx;
    u8 curAlpha;

    if (arg0->unk2C < 2) {
        return arg1;
    }
    state = arg0->state;
    records = arg0->points;
    if ((state->flags150 & 0x20) && (D_800BE616 == 0) && (state->flags150 & 0x10)) {
        return arg1;
    }
    if (state->flags150 & 1) {
        s32 tail;
        CharacterFlamethrowerMovingPoint *first;
        CharacterFlamethrowerMovingPoint *last;
        f32 dx;
        f32 dy;
        f32 dz;

        tail = arg0->point_end - 1;
        index = arg0->point_index;
        if (tail < 0) {
            tail = arg0->point_capacity - 1;
        }
        last = &records[index];
        first = &records[tail];
        dx = first->position.x - last->position.x;
        dy = first->position.y - last->position.y;
        dz = first->position.z - last->position.z;
        if (func_150A6360(&D_800BE628[arg2], D_800D9C10 + arg2 * 0x40,
                          (last->position.x + first->position.x) * 0.5f,
                          (last->position.y + first->position.y) * 0.5f,
                          (last->position.z + first->position.z) * 0.5f,
                          sqrtf(dx * dx + dz * dz), fabsf(dy) + (state->width + state->width), 20000.0f) == 0) {
            return arg1;
        }
    }
    func_151D5D60((u8 *)arg0 + 0x84, arg2, (arg0->point_capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return arg1;
    }
    camera = (Vec3f *)func_15144B34(arg2);
    flag = 1;
    arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)D_80091064, 0, 0, 0, 0, 0x6B, 0, 0, &flag, 3);
    arg1 = func_15142B7C(arg1, 0x200005, 0x1F0600);
    arg1 = func_1513F4E4(arg1, 0x4C, &flag);
    arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &flag);
    if (arg0->flags1E & 2) {
        index = arg0->point_end - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        cur = *(Vec3f *)arg0->position;
        curWidth = state->width;
        curAlpha = state->alpha3A;
        curTexture = state->texture144;
    } else {
        previous = arg0->point_end - 1;
        if (previous < 0) {
            previous = arg0->point_capacity - 1;
        }
        index = previous - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        cur = records[previous].position;
        curWidth = records[previous].size;
        curAlpha = records[previous].alpha;
        curTexture = records[previous].texture;
    }
    next = records[index].position;
    nextWidth = records[index].size;
    nextAlpha = records[index].alpha;
    nextTexture = records[index].texture;
    delta.x = cur.x - next.x;
    delta.y = cur.y - next.y;
    delta.z = cur.z - next.z;
    toCamera.x = cur.x - camera->x;
    toCamera.y = cur.y - camera->y;
    toCamera.z = cur.z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared != 0.0f) {
        f32 scale = curWidth / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = cur.x + normal.x;
    vtx->ob[1] = cur.y + normal.y;
    vtx->ob[2] = cur.z + normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x47C0;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x4000;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        delta.x = cur.x - next.x;
        delta.y = cur.y - next.y;
        delta.z = cur.z - next.z;
        toCamera.x = next.x - camera->x;
        toCamera.y = next.y - camera->y;
        toCamera.z = next.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared != 0.0f) {
            f32 scale = nextWidth / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x47C0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x4000;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(arg1++, vtx - 4, 4, 0);
        gSP1Triangle(arg1++, 0, 1, 2, 0);
        gSP1Triangle(arg1++, 1, 3, 2, 0);
        if (nextTexture < curTexture) {
            func_10022EC0(vtx, vtx - 2, 0x20);
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        cur = records[previous].position;
        next = records[index].position;
        nextWidth = records[index].size;
        nextAlpha = records[index].alpha;
        curTexture = records[previous].texture;
        nextTexture = records[index].texture;
    } while (previous != arg0->point_index);
    return arg1;
}
void func_1519BE1C(Vec3f *arg0, Vec3f *arg1, f32 arg2, f32 arg3) {
    Vec3f temp;

    temp = *arg1;
    arg1->y = (f32) (arg1->y + (arg2 * arg3));
    arg0->x = (f32) (arg0->x + (temp.x * arg3));
    arg0->y = (f32) (arg0->y + ((temp.y * arg3) + (0.5f * arg2 * arg3 * arg3)));
    arg0->z = (f32) (arg0->z + (temp.z * arg3));
}
void func_1519BEB8(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *temp_v0;
    CharacterFlamethrowerIdentity *temp_v1;
    s32 var_a1;
    s32 var_a2;
    u8 *var_t0;
    s32 temp_a3;

    temp_v0 = arg0->state;
    temp_v1 = temp_v0->identity;
    var_a1 = 0;
    var_a2 = 0;
    temp_a3 = temp_v1->unk3B;
    var_t0 = &D_800A8A9C;
    do {
        if (temp_a3 == *var_t0) {
            var_a2 = 1;
        } else {
            var_a1++;
            var_t0++;
        }
    } while ((var_a2 == 0) && (var_a1 < 6));
    if (var_a2 != 0) {
        D_800E0900[var_a1]->active = 0;
    }
}
void func_1519BF20(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *temp_v0;
    CharacterFlamethrowerIdentity *temp_v1;
    s32 var_a1;
    s32 var_a2;
    u8 *var_t0;
    s32 temp_a3;

    temp_v0 = arg0->state;
    temp_v1 = temp_v0->identity;
    var_a1 = 0;
    var_a2 = 0;
    temp_a3 = temp_v1->unk3B;
    var_t0 = &D_800A8A9C;
    do {
        if (temp_a3 == *var_t0) {
            var_a2 = 1;
        } else {
            var_a1++;
            var_t0++;
        }
    } while ((var_a2 == 0) && (var_a1 < 6));
    if (var_a2 != 0) {
        D_800E0900[var_a1]->active = 1;
    }
}
void func_1519BF8C(void) {
    func_10010F30(0x1AA, 0x7FFF, 0x40, 0, 0);
}
void func_1519BFBC(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    f32 (*points)[10] = actor->points;
    u16 sound;

    if (actor->unk2C != 0) {
        sound = state->unk130;
        if (sound != 0) {
            func_1000F91C(sound, 0x7FFF, 0, 0, 0,
                         (s32)points[actor->point_index][0], (s32)points[actor->point_index][1], (s32)points[actor->point_index][2],
                         500, 5000);
        }
    }
}
void func_1519C06C(CharacterFlamethrowerActor *arg0) {
    register CharacterFlamethrowerState *temp_v0 = arg0->state;
    register u16 temp_a1 = temp_v0->unk130;

    if (temp_a1 != 0) {
        func_100111C8(temp_a1);
    }
}
typedef struct CharacterFlamethrowerLightDescriptor {
    u8 field0;
    s8 field1;
    s16 field2;
    s8 field4;
} CharacterFlamethrowerLightDescriptor;

void *func_10022EC0(void *, const void *, u32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A8AF8;

s32 func_1519C09C(s32 arg0, f32 *arg1, u8 arg2, u8 arg3, u8 arg4,
                 u8 arg5, u8 arg6, s32 arg7) {
    s32 result;
    CharacterFlamethrowerLightDescriptor descriptor;
    s32 position[3];
    s32 owner;
    f32 values[8];

    values[0] = 35.0f;
    values[1] = 5.0f;
    owner = arg0;
    descriptor.field0 = 2;
    descriptor.field1 = 2;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 0x22;
    values[2] = 110.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 7.0f;
    values[6] = D_800A8AF8;
    values[7] = 127.0f;
    position[0] = (s32)arg1[0];
    position[1] = (s32)arg1[1];
    position[2] = (s32)arg1[2];
    result = func_151602C0((u8 *)&descriptor, position, arg2, arg3, arg4,
                          arg5, 0xFF, 0, 0x24, arg6, arg7);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x18, values, 0x20);
        func_10022EC0((u8 *)result + 0x38, &owner, 4);
    }
    return result;
}
void func_1519C200(CharacterFlamethrowerContext *arg0) {
    func_1519C258(arg0);
    func_151617C4(arg0);
}
void func_1519C22C(CharacterFlamethrowerContext *arg0) {
    func_1519C258(arg0);
    func_151617E4(arg0);
}
void func_1519C258(CharacterFlamethrowerContext *arg0) {
    void *state = arg0->actor->state;

    ((CharacterFlamethrowerState *)state)->unk148 = 0;
}
typedef struct CharacterFlamethrowerVelocity {
    Vec3f first;
    Vec3f second;
    f32 gravity;
    f32 damping;
    f32 second_damping;
} CharacterFlamethrowerVelocity;

typedef struct CharacterFlamethrowerMotion {
    u8 pad0[0x34];
    Vec3f position;
    Vec3f second_position;
    u8 pad4C[0xC4];
    CharacterFlamethrowerVelocity motion;
} CharacterFlamethrowerMotion;

extern f32 D_800BE9A8;
extern s32 D_800BE9E4;

s32 func_1519C26C(CharacterFlamethrowerMotion *arg0) {
    f32 time_squared;
    Vec3f first;
    Vec3f second;
    Vec3f first_acceleration;
    Vec3f second_acceleration;
    CharacterFlamethrowerVelocity *velocity;

    velocity = &arg0->motion;
    time_squared = D_800BE9A4 * D_800BE9A4;
    first = velocity->first;
    second = arg0->motion.second;
    arg0->motion.first.y += arg0->motion.gravity * D_800BE9A4;
    arg0->motion.second.y += arg0->motion.gravity * D_800BE9A4;
    {
        s32 steps;

        for (steps = D_800BE9E4; steps > 0; steps--) {
            velocity->first.x *= velocity->damping;
            velocity->first.y *= velocity->damping;
            velocity->first.z *= velocity->damping;
            velocity->second.x *= velocity->second_damping;
            velocity->second.y *= velocity->second_damping;
            velocity->second.z *= velocity->second_damping;
        }
    }
    first_acceleration.x = (velocity->first.x - first.x) * D_800BE9A8;
    first_acceleration.y = (velocity->first.y - first.y) * D_800BE9A8;
    first_acceleration.z = (velocity->first.z - first.z) * D_800BE9A8;
    second_acceleration.x = (velocity->second.x - second.x) * D_800BE9A8;
    second_acceleration.y = (velocity->second.y - second.y) * D_800BE9A8;
    second_acceleration.z = (velocity->second.z - second.z) * D_800BE9A8;
    arg0->position.x += first.x * D_800BE9A4 + 0.5f * first_acceleration.x * time_squared;
    arg0->position.y += first.y * D_800BE9A4 + 0.5f * first_acceleration.y * time_squared;
    arg0->position.z += first.z * D_800BE9A4 + 0.5f * first_acceleration.z * time_squared;
    arg0->second_position.x += second.x * D_800BE9A4 + 0.5f * second_acceleration.x * time_squared;
    arg0->second_position.y += second.y * D_800BE9A4 + 0.5f * second_acceleration.y * time_squared;
    arg0->second_position.z += second.z * D_800BE9A4 + 0.5f * second_acceleration.z * time_squared;
    return 1;
}
extern s32 D_800BE9E4;

s32 func_1519C4E4(u8 *arg0) {
    typedef struct Damping { u8 pad0[0x24]; f32 factor; s16 threshold, multiplier; } Damping;
    Damping *damping = (Damping *)(arg0 + 0x110);
    s32 i;

    for (i = D_800BE9E4; i > 0; i--) {
        *(f32 *)(arg0 + 0x2C) -= *(f32 *)(arg0 + 0x2C) * damping->factor;
        *(f32 *)(arg0 + 0x30) -= *(f32 *)(arg0 + 0x30) * damping->factor;
    }
    if (*(s16 *)(arg0 + 0x1C) < damping->threshold) {
        s32 limit = *(s16 *)(arg0 + 0x1C) * damping->multiplier;

        if (limit < arg0[0x5C]) {
            arg0[0x5C] = limit;
        }
    }
    return 1;
}
typedef struct CharacterFlamethrowerRibbon {
    u8 pad00[0x2C];
    f32 width;
    f32 fraction;
    Vec3f start;
    Vec3f end;
} CharacterFlamethrowerRibbon;

typedef struct CharacterFlamethrowerVertex {
    s16 x, y, z;
    u16 flags;
    u8 attributes[8];
} CharacterFlamethrowerVertex;

void func_15145548(void *, void *, void *, void *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);

void *func_1519C56C(CharacterFlamethrowerRibbon *arg0, s16 arg1) {
    CharacterFlamethrowerVertex *output;
    void *result;
    s32 camera;
    Vec3f direction;
    Vec3f endpoint;
    f32 x, y, z;
    f32 crossX, crossY, crossZ;
    Vec3f closest;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;

    func_151D5D60((u8 *)arg0 + 0x100, arg1, 0x40, (void **)&output, &fresh);
    result = output;
    if (output != NULL) {
        if (fresh != 0) {
            func_10022EC0(*(void **)((u8 *)arg0 + arg1 * 4 + 0x100), (u8 *)arg0 + 0xC0, 0x40);
            func_10022EC0(*(u8 **)((u8 *)arg0 + arg1 * 4 + 0x100) + 0x40, (u8 *)arg0 + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }
    camera = func_15144B34(arg1);
    direction.x = arg0->end.x - arg0->start.x;
    direction.y = arg0->end.y - arg0->start.y;
    direction.z = arg0->end.z - arg0->start.z;
    endpoint.x = arg0->start.x + direction.x * arg0->fraction;
    endpoint.y = arg0->start.y + direction.y * arg0->fraction;
    endpoint.z = arg0->start.z + direction.z * arg0->fraction;
    direction.x = endpoint.x - arg0->start.x;
    direction.y = endpoint.y - arg0->start.y;
    direction.z = endpoint.z - arg0->start.z;
    func_15145548(&arg0->start, &direction, (void *)camera, &closest, &parameter);
    x = closest.x - ((f32 *)camera)[0];
    y = closest.y - ((f32 *)camera)[1];
    z = closest.z - ((f32 *)camera)[2];
    crossX = direction.y * z - y * direction.z;
    crossY = direction.z * x - z * direction.x;
    crossZ = direction.x * y - x * direction.y;
    lengthSquared = crossX * crossX + crossY * crossY + crossZ * crossZ;
    if (lengthSquared != 0.0f) {
        f32 scale;

        scale = arg0->width / sqrtf(lengthSquared);
        crossX *= scale;
        crossY *= scale;
        crossZ *= scale;
    } else {
        crossX = 0.0f;
        crossY = 0.0f;
        crossZ = 0.0f;
    }
    output->x = (s32)(arg0->start.x + crossX);
    output->y = (s32)(arg0->start.y + crossY);
    output->z = (s32)(arg0->start.z + crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(arg0->start.x - crossX);
    output->y = (s32)(arg0->start.y - crossY);
    output->z = (s32)(arg0->start.z - crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(endpoint.x - crossX);
    output->y = (s32)(endpoint.y - crossY);
    output->z = (s32)(endpoint.z - crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(endpoint.x + crossX);
    output->y = (s32)(endpoint.y + crossY);
    output->z = (s32)(endpoint.z + crossZ);
    output->flags = 0;
    return result;
}
s32 func_1519C910(CharacterFlamethrowerActor *arg0) {
    register CharacterFlamethrowerState *temp_v0 = arg0->state;
    register CharacterFlamethrowerIdentity *temp_v1 = temp_v0->identity;
    u16 temp_a1 = temp_v1->unk84;

    if ((temp_a1 != temp_v0->unk158) && (temp_a1 != temp_v0->unk15C)) {
        return 0;
    }
    return 1;
}
s32 func_1519C948(CharacterFlamethrowerActor *arg0) {
    func_1519CDB0(arg0, 0.25f, 0x1C);
    return 0;
}
s32 func_1519C970(CharacterFlamethrowerActor *arg0) {
    func_1519CDB0(arg0, 0.5f, 0x1D);
    return 0;
}
s32 func_1519C998(CharacterFlamethrowerActor *arg0) {
    func_1519CDB0(arg0, 0.2f, 0x1D);
    return 0;
}
typedef union {
    CharacterFlamethrowerSetup setup;
    struct {
        s32 field000;
        CharacterFlamethrowerIdentity * field004;
        u8 field008;
        s8 field009;
        u8 pad00A[0x2];
        f32 field00C;
        f32 field010;
        f32 field014;
        f32 field018;
        f32 field01C;
        f32 field020;
        f32 field024;
        f32 field028;
        f32 field02C;
        f32 field030;
        f32 field034;
        s8 field038;
        s8 field039;
        s8 field03A;
        s8 field03B;
        s8 field03C;
        s8 field03D;
        u8 field03E;
        u8 pad03F[0x1];
        f32 field040;
        f32 field044;
        f32 field048;
        s8 field04C;
        u8 pad04D[0x3];
        s8 field050;
        u8 field051;
        u8 field052;
        s8 field053;
        s8 field054;
        u8 pad055[0x3];
        f32 field058;
        f32 field05C;
        s16 field060;
        s16 field062;
        f32 field064;
        f32 field068;
        f32 field06C;
        f32 field070;
        f32 field074;
        f32 field078;
        f32 field07C;
        f32 field080;
        f32 field084;
        f32 field088;
        s16 field08C;
        s16 field08E;
        f32 field090;
        s8 field094;
        s8 field095;
        u8 pad096[0x2];
        f32 field098;
        f32 field09C;
        f32 field0A0;
        f32 field0A4;
        f32 field0A8;
        f32 field0AC;
        s32 field0B0;
        s32 field0B4;
        s16 field0B8;
        s16 field0BA;
        f32 field0BC;
        f32 field0C0;
        f32 field0C4;
        f32 field0C8;
        f32 field0CC;
        f32 field0D0;
        f32 field0D4;
        s16 field0D8;
        s16 field0DA;
        s16 field0DC;
        s16 field0DE;
        f32 field0E0;
        f32 field0E4;
        f32 field0E8;
        f32 field0EC;
        f32 field0F0;
        s16 field0F4;
        s16 field0F6;
        s16 field0F8;
        s16 field0FA;
        f32 field0FC;
        f32 field100;
        f32 field104;
        f32 field108;
        f32 field10C;
        f32 field110;
        f32 field114;
        s16 field118;
        s16 field11A;
    } values;
} CharacterFlamethrowerPreset;

void *func_151994B8(s32, CharacterFlamethrowerSetup *, u8, s32);
extern f32 D_800A8B04;
extern f32 D_800A8B08;
extern f32 D_800A8B0C;
extern f32 D_800A8B10;
extern f32 D_800A8B14;
extern f32 D_800A8B18;
extern f32 D_800A8B1C;
extern f32 D_800A8B20;
extern f32 D_800A8B24;
extern f32 D_800A8B28;
extern f32 D_800A8B2C;
extern f32 D_800A8B30;
extern f32 D_800A8B34;
extern f32 D_800A8B38;
extern f32 D_800A8B3C;
extern f32 D_800A8B40;
extern f32 D_800A8B44;
extern f32 D_800A8B48;
extern f32 D_800A8B4C;
extern f32 D_800A8B50;
extern f32 D_800A8B54;
extern f32 D_800A8B58;
extern f32 D_800A8B5C;
extern f32 D_800A8B60;
extern f32 D_800A8B64;
extern f32 D_800A8B68;
extern f32 D_800A8B6C;
extern f32 D_800A8B70;

void func_1519C9C4(void *arg0) {
    void *result;
    CharacterFlamethrowerPreset preset;
    CharacterFlamethrowerIdentity *owner;
    CharacterFlamethrowerState *state;
    f32 firstScale;
    f32 secondScale;

    firstScale = 0.1f;
    secondScale = 0.05f;
    owner = *(CharacterFlamethrowerIdentity **)((u8 *)arg0 + 0x28);
    preset.values.field004 = owner;
    preset.values.field008 = owner->unk3B;
    preset.values.field010 = -147.0f;
    preset.values.field014 = 54.0f;
    preset.values.field01C = -228.0f;
    preset.values.field020 = 80.0f;
    preset.values.field024 = D_800A8B04;
    preset.values.field028 = D_800A8B08;
    preset.values.field02C = D_800A8B0C;
    preset.values.field040 = D_800A8B10;
    preset.values.field030 = D_800A8B14;
    preset.values.field034 = D_800A8B18;
    preset.values.field044 = -234.0f;
    preset.values.field048 = D_800A8B1C;
    preset.values.field058 = D_800A8B20;
    preset.values.field05C = D_800A8B24;
    preset.values.field064 = D_800A8B28;
    preset.values.field06C = D_800A8B2C;
    preset.values.field068 = D_800A8B30;
    preset.values.field070 = D_800A8B34;
    preset.values.field074 = D_800A8B38;
    preset.values.field078 = D_800A8B3C;
    preset.values.field07C = D_800A8B40;
    preset.values.field080 = D_800A8B44;
    preset.values.field084 = D_800A8B48;
    preset.values.field088 = D_800A8B4C;
    preset.values.field090 = D_800A8B50;
    preset.values.field098 = D_800A8B54;
    preset.values.field0A8 = D_800A8B58;
    preset.values.field0AC = D_800A8B5C;
    preset.values.field0BC = 4.0f;
    preset.values.field0C0 = 6.0f;
    preset.values.field0CC = 50.0f;
    preset.values.field0D0 = D_800A8B60;
    preset.values.field0D4 = D_800A8B64;
    preset.values.field009 = 9;
    preset.values.field0F0 = D_800A8B68;
    preset.values.field03E = 0xC8;
    preset.values.field038 = -1;
    preset.values.field03A = -1;
    preset.values.field000 = 0xF;
    preset.values.field054 = 0xF;
    preset.values.field050 = 0x3C;
    preset.values.field051 = 0xFF;
    preset.values.field052 = 0xEB;
    preset.values.field053 = 0x52;
    preset.values.field060 = 0x14;
    preset.values.field0FC = 134.0f;
    preset.values.field062 = 0xD;
    preset.values.field08C = 0xC;
    preset.values.field08E = 0x15;
    preset.values.field094 = 0x64;
    preset.values.field095 = 0x50;
    preset.values.field0B0 = 4;
    preset.values.field0B4 = 3;
    preset.values.field0B8 = 0x32;
    preset.values.field0BA = 0x15;
    preset.values.field0D8 = 0x50;
    preset.values.field00C = 7.0f;
    preset.values.field018 = 7.0f;
    preset.values.field039 = 0;
    preset.values.field03B = 0;
    preset.values.field03C = 0;
    preset.values.field03D = 0;
    preset.values.field04C = 0;
    preset.values.field09C = 7.0f;
    preset.values.field0A0 = -218.0f;
    preset.values.field0A4 = 150.0f;
    preset.values.field0C4 = firstScale;
    preset.values.field0C8 = firstScale;
    preset.values.field0DA = 0xAF;
    preset.values.field0DC = 0x16;
    preset.values.field0DE = 0xB;
    preset.values.field0E0 = 7.0f;
    preset.values.field0E4 = -218.0f;
    preset.values.field0E8 = 150.0f;
    preset.values.field0EC = secondScale;
    preset.values.field0F4 = 0x3C;
    preset.values.field0F6 = 0x14;
    preset.values.field0F8 = 0x9B;
    preset.values.field0FA = 0x64;
    preset.values.field104 = secondScale;
    preset.values.field118 = 0x17;
    preset.values.field11A = 0xB;
    preset.values.field100 = 120.0f;
    preset.values.field108 = D_800A8B6C;
    preset.values.field10C = 43.0f;
    preset.values.field110 = -0.25f;
    preset.values.field114 = D_800A8B70;
    result = func_151994B8(8, &preset.setup, ((u8 *)arg0)[0xC], ((u8 *)arg0)[1]);
    if (result != NULL) {
        state = ((CharacterFlamethrowerActor *)result)->state;
        func_10022EC0((u8 *)state + 0x158, (u8 *) arg0 + 0x30, 8U);
    }
}
void func_1519CD64(void *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x28);
    if ((*(s32 *)((u8 *)temp_v0 + 0) == 0) || (*(u8 *)((u8 *)temp_v0 + 4) == 0xFF) || (*(u8 *)((u8 *)arg0 + 0x2C) != *(u8 *)((u8 *)temp_v0 + 0x3B))) {
        *(s16 *)((u8 *)arg0 + 0xE) = -1;
        ((u8 *)arg0)[0xD] |= 1;
    }
}
typedef struct CharacterFlamethrowerTrailPoint {
    f32 position[3];
    u8 padC[0x10];
    f32 distance;
    u8 pad20[0x8];
} CharacterFlamethrowerTrailPoint;

void func_1505D1C4(f32, f32, f32, s32, s32, u16, s32, s32);

void func_1519CDB0(CharacterFlamethrowerActor *arg0, f32 arg1, s32 arg2) {
    f32 spacing;
    f32 factor;
    f32 total;
    f32 next;
    u8 *points;
    s32 index;
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerTrailPoint *point;
    CharacterFlamethrowerIdentity *identity;
    f32 *previous;

    state = arg0->state;
    points = arg0->points;
    previous = arg0->position;
    if (arg0->unk2C >= 2) {
        f32 interpolated_z;
        total = 0.0f;
        spacing = state->spacing * arg1;
        index = arg0->point_end;
        next = 0.0f;
        do {
            f32 distance;
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            point = (CharacterFlamethrowerTrailPoint *)(index * 0x28 + points);
            distance = point->distance;
            total += distance;
            if (next <= total) {
                identity = state->identity;
                factor = (total - next) / distance;
                func_1505D1C4(((previous[0] - point->position[0]) * factor) + point->position[0],
                    ((previous[1] - point->position[1]) * factor) + point->position[1],
                    (interpolated_z = ((previous[2] - point->position[2]) * factor) + point->position[2]), arg2,
                    ((s32)identity - (s32)D_800CC2D0) / 0x32C,
                    identity->unk76, 0, 0);
                next += spacing;
            }
            previous = point->position;
        } while (index != arg0->point_index);
    }
}

/*
 * This unit's complete .data section, 0x8008F870-0x8008F8C8 plus end-of-object padding to 0x8008F8D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 func_1519897C(CharacterFlamethrowerActor *);

f32 (*D_8008F870[])(void *, s32) = {
    (f32 (*)(void *, s32))func_151979F8,
    (f32 (*)(void *, s32))func_15197A0C,
    (f32 (*)(void *, s32))func_15197A68,
};
void (*D_8008F87C[])(void *) = { (void (*)(void *))func_151993E4 };
s32 (*D_8008F880[])(CharacterFlamethrowerActor *) = { func_15198570, func_1519897C, func_151987CC };
void (*D_8008F88C[])(void *) = { (void (*)(void *))func_1519944C };
s16 (*D_8008F890[])(void) = { (s16 (*)(void))func_15198C60 };
void (*D_8008F894[])(CharacterFlamethrowerActor *) = { func_15198C90 };
void (*D_8008F898[])(void *) = { (void (*)(void *))func_15198D40 };
void (*D_8008F89C[])(CharacterFlamethrowerActor *) = { (void (*)(CharacterFlamethrowerActor *))func_15198D7C };
CharacterFlamethrowerGroups D_8008F8A0 = { { 21, 22, 23 } };
void (*D_8008F8A4[])(void *) = { (void (*)(void *))func_1519BEB8 };
s32 (*D_8008F8A8[])(CharacterFlamethrowerActor *) = { func_1519C948, func_1519C970, func_1519C998 };
void (*D_8008F8B4[])(void *) = { (void (*)(void *))func_1519BF20 };
s16 (*D_8008F8B8[])(void) = { (s16 (*)(void))func_1519BF8C };
void (*D_8008F8BC[])(CharacterFlamethrowerActor *) = { func_1519BFBC };
void (*D_8008F8C0[])(void) = { (void (*)(void))func_1519C06C };
s32 (*D_8008F8C4[])(CharacterFlamethrowerActor *) = { func_1519C910 };

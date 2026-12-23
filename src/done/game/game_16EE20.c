#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
/* Keep the initial shared headers visible to declaration discovery.
 * The encoding check below rejects an incompatible earlier GBI include. */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "PR/mbi.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_16EE20.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

/* The six ids that func_151420F8 looks for on a character.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800A5200[6] = { 0x402E, 0x402F, 0x4030, 0x4031, 0x4032, 0x4033 };

/* A second run, after the unit's first switch tables in the ROM: the zero vector that 39 other units
 * copy or pass (this unit does not read it; it stands in one object with the table after it), and
 * the height of a quarter circle, sqrt(1 - (i / 100)^2) for i from 0 to 100 and a last 0, which
 * func_15145A0C reads.
 */
const Vec3f D_800A5480 = { 0.0f, 0.0f, 0.0f };
const f32 D_800A548C[102] = {
    1.0f, 0.99995f, 0.9998f, 0.99955f, 0.9992f, 0.998749f, 0.998198f, 0.997547f,
    0.996795f, 0.995942f, 0.994987f, 0.993932f, 0.992774f, 0.991514f, 0.990152f, 0.988686f,
    0.987117f, 0.985444f, 0.983667f, 0.981784f, 0.979796f, 0.977701f, 0.9755f, 0.973191f,
    0.970773f, 0.968246f, 0.965609f, 0.96286f, 0.96f, 0.957027f, 0.953939f, 0.950737f,
    0.947418f, 0.943981f, 0.940425f, 0.93675f, 0.932952f, 0.929032f, 0.924987f, 0.920815f,
    0.916515f, 0.912086f, 0.907524f, 0.902829f, 0.897998f, 0.893029f, 0.887919f, 0.882667f,
    0.877269f, 0.871723f, 0.866026f, 0.860175f, 0.854166f, 0.847998f, 0.841665f, 0.835165f,
    0.828493f, 0.821645f, 0.814617f, 0.807403f, 0.8f, 0.792402f, 0.784602f, 0.776595f,
    0.768375f, 0.759934f, 0.751266f, 0.742361f, 0.733212f, 0.72381f, 0.714143f, 0.704202f,
    0.693974f, 0.683448f, 0.672607f, 0.661438f, 0.649924f, 0.638044f, 0.62578f, 0.613107f,
    0.600001f, 0.58643f, 0.572364f, 0.557764f, 0.542587f, 0.526784f, 0.510295f, 0.493053f,
    0.474975f, 0.455962f, 0.435891f, 0.41461f, 0.39192f, 0.367561f, 0.341176f, 0.312252f,
    0.280002f, 0.243107f, 0.199001f, 0.141072f, 0.001145f, 0.0f,
};

typedef struct Game118400Record Game118400Record;
typedef struct GameEEE70State GameEEE70State;

s32 func_15146970(u32 arg0, void *arg1);
s32 func_150C1A2C(s32 arg0, s32 arg1);
s32 func_150D8A20(s32 arg0, s32 arg1);
s32 func_150BAA00(s32 arg0, s32 arg1);
s32 func_150B2480(s32 arg0, s32 arg1);
s32 func_150CB1E0(s32 arg0, s32 arg1);
s32 func_151AF6C0(s32 arg0, s32 arg1);
s32 func_150EB030(s32 arg0, Game118400Record *arg1);
s32 func_150F237C(s32 arg0, s32 arg1);
s32 func_150BEAA8(s32 arg0, s32 arg1);
s32 func_150BED28(s32 arg0, s32 arg1);
void func_15146BB8(s32 arg0, s32 arg1, s32 arg2);
void func_15146BD8(s32 arg0, s32 arg1, s32 arg2);
void func_15146A98(struct127 *arg0, s32 arg1, s32 arg2);
void func_15146D60(struct127 *arg0, s32 arg1, s32 arg2);
void func_15146E84(void *arg0, s32 arg1, s32 arg2);
void func_15147040(struct127 *arg0, s32 arg1, s32 arg2);
void func_15147318(struct127 *arg0, s32 arg1, s32 arg2);
void func_150C1A40(GameEEE70State *arg0, s32 arg1, s32 arg2);
void func_150D8A34(struct127 *arg0, s32 arg1, s32 arg2);
void func_150BAA14(struct127 *arg0, u8 arg1, s32 arg2);
void func_150B2494(struct127 *arg0, s32 arg1, s32 arg2);
void func_150CB1F4(struct127 *arg0, s32 arg1, s32 arg2);
void func_151AF6D4(struct127 *arg0, s32 arg1, s32 arg2);
void func_150EB090(struct127 *arg0, s32 arg1, s32 arg2);
void func_150F2390(void *arg0, s32 arg1, void *arg2);
void func_15147478(struct127 *arg0, s32 arg1, s32 arg2);
void func_151475D8(struct127 *arg0, s32 arg1, s32 arg2);
void func_150BEACC(struct127 *arg0, s32 arg1, s32 arg2);
void func_150BED4C(struct127 *arg0, s32 arg1, s32 arg2);

/*
 * This unit's .data, 0x8008A080-0x8008A1CB, plus four zero bytes to 0x8008A1D0.
 * game_16DC80's last object ends at 0x8008A07B and this unit reads 0x8008A084, so one boundary lies between;
 * the word at 0x8008A080, which only game_1A11B0 names, is given to this unit by position. The colour table
 * ends at 0x8008A1CB. The lists at 0x8008A1D0 are taken as the start of game_174BF0's data (data words of
 * game_1944C0 name them; game_174BF0's own code first reads 0x8008A200), and game_173D40, which links between,
 * has no .data. If the lists were this unit's, the section would be longer; the bytes defined here are this
 * unit's in every reading.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

/* One zero word. This unit does not read it. func_151742EC of game_1A11B0 indexes it as a table of colour
 * callbacks, in a call that never runs: the GAME code has no call to func_151745F0, the only function that sets
 * the index, and the GAME data no pointer to it. Whether the word is an object of its own or entry 0 of one
 * 13-entry table with D_8008A084 the ROM does not show; the callbacks from D_8008A084 on take other arguments
 * than that call passes. */
void (*D_8008A080[1])(void *, s32, s32, s32) = { NULL };

/* The effect selector of each kind of actor model: func_15141C0C gives the index, 0 to 11, and entry 11 is null.
 * func_15141A7C calls an entry with the value of func_15141CC0 and the actor; the result is an index into
 * D_8008A0B4, or -1 for no effect. The table has no parameter list: the caller passes the actor as the second
 * argument, the one selector that reads it (func_150EB030) takes a pointer, func_15146970 takes void *, and the
 * nine that do not read it are defined with an s32. */
s32 (*D_8008A084[12])() = {
    func_15146970,
    func_150C1A2C,
    func_150D8A20,
    func_150BAA00,
    func_150B2480,
    func_150CB1E0,
    func_151AF6C0,
    func_150EB030,
    func_150F237C,
    func_150BEAA8,
    func_150BED28,
    NULL,
};

/* The 20 effects a selector can return; func_15141DA4 tests the index against 20, and entry 19 is null. The
 * member has no parameter list, because the ROM calls it with three arguments in one place and four in
 * another (func_15141A7C), and six handlers are defined with other parameter types than the rest. */
ActorEffectHandler D_8008A0B4[20] = {
    { func_15146BB8, 130 },
    { func_15146BD8, 130 },
    { func_15146A98, 85 },
    { func_15146D60, 85 },
    { func_15146E84, 80 },
    { func_15147040, -1 },
    { func_15147318, 130 },
    { func_150C1A40, -1 },
    { func_150D8A34, -1 },
    { (void (*)())func_150BAA14, -1 }, /* its second parameter is a u8, which an unprototyped pointer does not take without the cast */
    { func_150B2494, -1 },
    { func_150CB1F4, -1 },
    { func_151AF6D4, -1 },
    { func_150EB090, 85 },
    { func_150F2390, -1 },
    { func_15147478, 130 },
    { func_151475D8, 130 },
    { func_150BEACC, 85 },
    { func_150BED4C, 85 },
    { NULL, -1 },
};

/* Twelve zero bytes that no code reads and no data word points to. Three words is one way to write them: a
 * 21st record of D_8008A0B4 and one word fit the bytes as well. */
s32 D_8008A154[3] = { 0, 0, 0 };

/* Four shades of each of nine colours, read by func_151429E0, which picks one of the four at random. The callers
 * pass rows 0, 1, 3, 4 and 8; nothing bounds the row, and nine is what stands before the end of the section. */
ColorRgb D_8008A160[9][4] = {
    { { 0x83, 0x94, 0xAA }, { 0x50, 0x5E, 0x76 }, { 0x28, 0x34, 0x40 }, { 0x1A, 0x24, 0x30 } },
    { { 0xFF, 0xFF, 0xDE }, { 0xCA, 0xAA, 0x7A }, { 0xE9, 0xD4, 0x9F }, { 0xD5, 0xBC, 0x8A } },
    { { 0xFF, 0xFF, 0x00 }, { 0xF0, 0xDC, 0x00 }, { 0xFF, 0xDC, 0x14 }, { 0xF5, 0xEB, 0x0A } },
    { { 0xDC, 0xDC, 0xDC }, { 0xBE, 0xBE, 0xBE }, { 0xA0, 0xA0, 0xA0 }, { 0x82, 0x82, 0x82 } },
    { { 0x6E, 0x6E, 0x6E }, { 0x50, 0x50, 0x50 }, { 0x3C, 0x3C, 0x3C }, { 0x28, 0x28, 0x28 } },
    { { 0x96, 0x96, 0xFF }, { 0x64, 0x64, 0xFF }, { 0x32, 0x32, 0xFF }, { 0x00, 0x00, 0xFF } },
    { { 0xFF, 0x96, 0x96 }, { 0xFF, 0x64, 0x64 }, { 0xFF, 0x32, 0x32 }, { 0xFF, 0x00, 0x00 } },
    { { 0x96, 0xFF, 0x96 }, { 0x64, 0xFF, 0x64 }, { 0x32, 0xFF, 0x32 }, { 0x00, 0xFF, 0x00 } },
    { { 0xFF, 0xFF, 0xFF }, { 0xFA, 0xFA, 0xFA }, { 0xE6, 0xE6, 0xE6 }, { 0xC8, 0xC8, 0xC8 } },
};

#if !defined(G_GEOMETRYMODE) || G_GEOMETRYMODE != 0xD9
/* IDO treats #error and negative array bounds as warnings. */
struct ConkerRequiresRetailGbi { int geometry_command_must_be_0xd9 : -1; };
#endif

/* Reviewed bank-01 model records; descriptive labels, not original symbols.
 * See config/model-semantic-names.json.
 */
enum {
    MODEL_CONKER = 0,
    MODEL_CONKER_VARIANT_1 = 1,
    MODEL_CONKER_VARIANT_2 = 2,
    MODEL_CONKER_VARIANT_3 = 3,
    MODEL_CONKER_VARIANT_4 = 4,
    MODEL_ROCKMAN = 16,
    MODEL_BUGGER_LUGS = 33,
    MODEL_BIG_BIG_GUY = 43,
    MODEL_DINO_BABY = 54,
    MODEL_HAYBOT_HAY_COVERED = 69,
    MODEL_HAYBOT = 75,
    MODEL_FANGY = 83,
    MODEL_BUGA_THE_KNUT = 84,
    MODEL_SHC_SOLDIER = 88,
    MODEL_COW = 121,
    MODEL_THE_EXPERIMENT = 123,
    MODEL_ROCKWOMAN = 145,
    MODEL_CONKER_BLACK_OUTFIT = 150,
    MODEL_RED_DINOSAUR = 165
};

void func_15141970(void **arg0) {
    func_1514EDF0(arg0, arg0[0xB]);
}
void func_15141990(void **arg0) {
    func_15141970(arg0);
}
void func_151419B0(void **arg0) {
    func_15141970(arg0);
}

void func_151419D0(void *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0;
    s32 first;

    temp_v0 = (u8 *)arg0 + 0x28;
    if (arg2 == 0) {
        first = *(s32 *)arg1;
        if ((first == *(s32 *)(temp_v0 + 4)) || (temp_v0[8] == arg1[4])) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)(temp_v0 + 4)) {
            *(s32 *)(temp_v0 + 4) = *(s32 *)(arg1 + 4);
            temp_v0[8] = arg1[9];
        } else if (*(s32 *)(arg1 + 4) == *(s32 *)(temp_v0 + 4)) {
            *(s32 *)(temp_v0 + 4) = *(s32 *)arg1;
            temp_v0[8] = arg1[8];
        }
    }
}
s32 func_1510F8CC(s32);
s32 func_15141C0C(void *);
s32 func_15141CC0(u32);
void func_15141E38(void *, s32);
s32 func_1514ECE0(void *, s16, void **);

typedef struct Game15141A7CActor {
    u8 unk_000[0x184];
    s32 unk_184;
    u8 unk_188[0x16C];
    void *unk_2F4;
} Game15141A7CActor;
typedef struct Game15141A7CObject {
    u8 unk_00[0xE];
    s16 unk_0E;
    u8 unk_10[0x18];
    s32 unk_28;
} Game15141A7CObject;
typedef struct Game15141A7CLink {
    u8 unk_00[0x10];
    Game15141A7CObject *unk_10;
    struct Game15141A7CLink *unk_14;
} Game15141A7CLink;
void func_15141A7C(Game15141A7CActor *arg0, s32 arg1) {
    s32 result;
    ActorEffectHandler *entry;
    Game15141A7CLink *current;

    if (D_800BE616 != 0) {
        return;
    }
    // RULE-EXCEPTION: block, a block-scoped local keeps lw $a0,0x2F4($s2) out of the delay slots the reference leaves as nop (0x15141AD0, 0x15141B24, 0x15141B48); function-scope index scores 1179 (which local the block declares is not determined: result or entry there also score 0)
    {
        s32 index = func_15141C0C(arg0);

        if (D_8008A084[index] != NULL) {
            result = D_8008A084[index](func_15141CC0(func_1510F8CC(arg0->unk_184)), arg0);

            if (result != -1) {
                entry = &D_8008A0B4[result];
                if (entry->handler != NULL) {
                    if (entry->timer > 0) {
                        func_15141E38(arg0, result);
                    } else {
                        // The ROM passes a fourth argument here, the effect index (or $a3,$v0,$zero at 0x15141B08, kept to the jalr at 0x15141B58); the loop below passes three.
                        entry->handler(arg0, arg1, 0, result);
                    }
                }
            }
        }
    }
    current = arg0->unk_2F4;
    while (func_1514ECE0(current, 0x1A, (void **)&current) != 0) {
        Game15141A7CObject *obj = current->unk_10;

        // RULE-EXCEPTION: two names, the test reads current->unk_10 directly so the call reloads obj->unk_28 at 0x15141BA8 (lw $t4,0x28($v0)); testing obj->unk_28 scores 1643; direct read at the call index instead (test through obj) scores 20, an unused obj 1706; obj->unk_0E may equally be read directly
        if (D_8008A0B4[current->unk_10->unk_28].handler != NULL) {
            D_8008A0B4[obj->unk_28].handler(arg0, arg1, obj->unk_0E);
        }
        current = current->unk_14;
    }
}
/*
 * Descriptive role: actor_get_effect_selector_callback_index.
 * Actor model byte +0x04 selects one of 12 callbacks in D_8008A084;
 * default 11 is the null slot. A selected callback returns a separate
 * D_8008A0B4 effect-handler index, or -1 when no handler is selected.
 */
s32 func_15141C0C(void *actor) {
    switch (*(u8 *)((u8 *)actor + 4)) {
    case MODEL_COW:
        return 0xA;
    case MODEL_BUGGER_LUGS:
        return 9;
    case MODEL_THE_EXPERIMENT:
        return 8;
    case MODEL_CONKER:
    case MODEL_CONKER_VARIANT_1:
    case MODEL_CONKER_VARIANT_2:
    case MODEL_CONKER_VARIANT_3:
    case MODEL_CONKER_VARIANT_4:
    case MODEL_CONKER_BLACK_OUTFIT:
        return 0;
    case MODEL_ROCKMAN:
    case MODEL_ROCKWOMAN:
        return 1;
    case MODEL_BIG_BIG_GUY:
        return 2;
    case MODEL_BUGA_THE_KNUT:
        return 5;
    case MODEL_DINO_BABY:
    case MODEL_FANGY:
    case MODEL_RED_DINOSAUR:
        return 6;
    case MODEL_SHC_SOLDIER:
        return 7;
    case MODEL_HAYBOT_HAY_COVERED:
        return 3;
    case MODEL_HAYBOT:
        return 4;
    default:
        return 0xB;
    }
}

s32 func_15141CC0(u32 arg0) {
    if (D_800BE9F0 == 0x2F) {
        return 6;
    }
    if (D_800BE9F0 == 0x42) {
        return 7;
    }
    if (D_800BE9F0 == 0x27) {
        return 8;
    }
    if (D_800BE9F0 == 0x19) {
        return 5;
    }
    switch (arg0) {
    case 10:
        return 0;
    case 7:
        return 2;
    case 11:
        return 1;
    case 15:
        return 3;
    case 2:
    case 8:
    case 12:
        if (D_800BE9F0 == 2) {
            return 7;
        }
        return 4;
    case 5:
        if (D_800BE9F0 == 0x14) {
            return 5;
        }
        return 9;
    case 0:
        return 9;
    default:
        return 9;
    }
}
void func_15141E38(void *, s32);

/*
 * Descriptive role: actor_request_timed_effect_handler.
 * Checks the separate 12-callback and 20-handler index domains, their null
 * slots and the global gate; requests a handler only for a positive duration.
 * actorAddress retains the existing integer ABI.
 */
void func_15141DA4(s32 actorAddress, s32 selectorCallbackIndex, s32 effectHandlerIndex) {
    ActorEffectHandler *handlerRecord;

    if ((selectorCallbackIndex < 0xC) && (selectorCallbackIndex >= 0) && (effectHandlerIndex < 0x14) && (effectHandlerIndex >= 0) &&
        (D_800BE616 == 0) && (D_8008A084[selectorCallbackIndex] != NULL) && (effectHandlerIndex != -1)) {
        handlerRecord = &D_8008A0B4[effectHandlerIndex];
        if ((handlerRecord->handler != NULL) && (handlerRecord->timer > 0)) {
            func_15141E38((void *)actorAddress, effectHandlerIndex);
        }
    }
}
s32 func_1514ECE0(void *, s16, void **);
void *func_10022EC0(void *, const void *, u32);

void func_15141E38(void *arg0, s32 arg1) {
    void *found;
    void *current;

    current = *(void **)((u8 *)arg0 + 0x2F4);
    found = 0;
    if (func_1514ECE0(current, 0x1A, &current) != 0) {
        do {
            u8 *obj;
            ActorEffectHandler *entry;

            obj = *(u8 **)((u8 *)current + 0x10);
            if (arg1 == *(s32 *)(obj + 0x28)) {
                entry = &D_8008A0B4[arg1];
                found = current;
                *(s16 *)(obj + 0xE) = entry->timer;
            }
            current = *(void **)((u8 *)current + 0x14);
        } while (func_1514ECE0(current, 0x1A, &current) != 0);
    }
    if (found == 0) {
        u8 *created;
        struct {
            s32 id;
            void *owner;
            u8 flag;
        } packet;

        packet.id = arg1;
        packet.owner = arg0;
        packet.flag = *(u8 *)((u8 *)arg0 + 0x3B);
        created = func_15149130((s16)D_8008A0B4[arg1].timer, -1, -1, -1,
                               1, 0x32, 0xC, 0xFF, 1);
        if (created != 0) {
            func_10022EC0(created + 0x28, &packet, 0xC);
            func_1514EC1C((s32)created, (s32)arg0, 0x1A);
        }
    }
}
typedef struct Game141F78Packet {
    s32 code;
    s16 value;
    u8 kind;
    u8 zero7;
    s32 zero8;
    s32 zeroC;
    u8 color[6];
    u8 zero16;
    u8 seven;
    s32 type;
    s32 owner;
    u8 ff;
    u8 pad21;
    s16 size;
    s16 count;
} Game141F78Packet;

void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32,
                     u8, u8, s32, s32, s32, u8, s32);
f32 func_150ADA68();

void func_15141F78(u8 arg0, Game71820Hit *arg1, f32 arg2, u8 arg3,
                   void *arg4, u8 arg5) {
    Game141F78Packet packet;
    f32 scale;

    packet.kind = arg0;
    packet.zero7 = 0;
    packet.code = 0x6F701;
    packet.value = (func_150ADA20() % 61U) + 0x64;
    packet.zero8 = 0;
    packet.zeroC = 0;
    packet.color[0] = (func_150ADA20() & 0x7F) + 0x80;
    packet.color[1] = 0xFF;
    packet.color[2] = 0xFF;
    packet.color[3] = 0xFF;
    packet.color[4] = 0xFF;
    packet.color[5] = 0xFF;
    packet.type = 0x3B0002;
    packet.zero16 = 0;
    packet.seven = 7;
    packet.ff = 0xFF;
    packet.owner = arg1->object;
    packet.size = 0x28;
    packet.count = 6;
    scale = ((func_150ADA68() * 5.0f) + 10.0f) * arg2;
    func_1513C650((s32)&packet, 0, 0, (s32)arg1->points,
                   *(f32 *)arg4, arg1->height, *(f32 *)((u8 *)arg4 + 8),
                   scale, scale, arg3, arg5 == 2 ? 1 : 0, 3, 1, 0, 0xFF, 1);
}
u32 func_150A2AEC(u32, s32, s32 *, s32);

s32 func_151420F8(s32 arg0) {
    typedef struct { s32 words[6]; } Copy6;
    Copy6 sp18;

    sp18 = *(Copy6 *)D_800A5200;
    if (func_150A2AEC((arg0 - (s32)D_800CC2D0) / 0x32C, 6, sp18.words, arg0) == -1) {
        return 0;
    }
    return 1;
}
void func_15153F18(s16 *, void *, s32, u8, s32);

typedef struct Game16EE20EffectPacket {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    Vec3i position;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    s16 field38;
    s16 field3A;
    u8 field3C;
    u8 pad3D[3];
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
} Game16EE20EffectPacket;

void func_15142180(u8 arg0, s32 *arg1, s32 arg2, f32 arg3, f32 arg4) {
    Game16EE20EffectPacket packet;

    packet.position = *(Vec3i *)arg1;
    packet.field14 = 2.5f * arg3;
    packet.field18 = 2 * arg3;
    packet.field1C = D_800A5470;
    packet.field20 = D_800A5474;
    packet.field2C = 3;
    packet.field2E = 3;
    packet.field02 = 0xFF;
    packet.field04 = -0x19;
    packet.field06 = 0xA;
    packet.field30 = 3;
    packet.field24 = 3.0f * arg4;
    packet.field28 = 3.5f * arg4;
    packet.field00 = 0;
    packet.field32 = 1;
    packet.field34 = 9;
    packet.field36 = 0xF;
    packet.field38 = 0xB4;
    packet.field3A = 0x4B;
    packet.field44 = 0xC;
    packet.field46 = 0x15;
    packet.field40 = 0.0f;
    packet.field48 = arg2;
    packet.field3C = arg0;
    func_15153F18(&packet.field00, &packet.position, 0, 0xFF, 1);
}
s32 func_151422C0(s32 arg0, void *arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5) {
    return (arg3 + arg2) >> 1;
}
s32 func_151422DC(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6) {
    return arg4;
}
s32 func_151422F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return arg4;
}

/* One joint matrix, in the RSP's fixed-point layout (integer halves, then fractions) or as floats. */
typedef struct Game16EE20FixedMatrix {
    s16 whole[4][4];
    s16 fraction[4][4];
} Game16EE20FixedMatrix;

typedef struct Game16EE20FloatMatrix {
    f32 m[4][4];
} Game16EE20FloatMatrix;

void func_15142314(void *arg0, s32 arg1, f32 *arg2) {
    if (D_800C3E90 != 0) {
        Game16EE20FixedMatrix *matrix = &((Game16EE20FixedMatrix *)arg0)[arg1];

        arg2[0] = ((f32)(matrix->whole[3][0] << 16) + (f32)matrix->fraction[3][0]) * 0.000015258789f;
        arg2[1] = ((f32)(matrix->whole[3][1] << 16) + (f32)matrix->fraction[3][1]) * 0.000015258789f;
        arg2[2] = ((f32)(matrix->whole[3][2] << 16) + (f32)matrix->fraction[3][2]) * 0.000015258789f;
    } else {
        Game16EE20FloatMatrix *matrix = &((Game16EE20FloatMatrix *)arg0)[arg1];

        arg2[0] = matrix->m[3][0];
        arg2[1] = matrix->m[3][1];
        arg2[2] = matrix->m[3][2];
    }
}

f32 func_151423D8(u8 arg0) {
    u8 temp_t0;
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = arg0;
    if (temp_v0 & 0x40) {
        var_v1 = 0x40 - (temp_v0 & 0x3F);
    } else {
        var_v1 = temp_v0 & 0x3F;
    }
    temp_t0 = temp_v0 & 0xC0;
    if ((temp_t0 == 0) || (temp_t0 == 0xC0)) {
        return D_8009A220[var_v1];
    }
    return -D_8009A220[var_v1];
}
/* Call context: func_15083E90: unique active project prototype */
void * func_15083E90(u8);

void *func_15142444(u8 arg0, void *arg1) {
    void *temp_v0;

    if (arg0 == 0xFF) {
        if (*(s32 *)((u8 *)arg1 + 0x1D4) != 0) {
            return arg1;
        }
        return 0;
    }
    if ((arg1 != 0) && (*(s32 *)((u8 *)arg1 + 0) != 0) && (arg0 == *(u8 *)((u8 *)arg1 + 0x3B))) {
        if (*(s32 *)((u8 *)arg1 + 0x1D4) != 0) {
            return arg1;
        }
        return 0;
    }
    temp_v0 = func_15083E90(arg0);
    if ((temp_v0 != 0) && (*(s32 *)((u8 *)temp_v0 + 0x1D4) != 0)) {
        return temp_v0;
    }
    return 0;
}
/* Call context: func_150A7790: unique active project prototype */
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

void func_151424F4(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11) {
    f32 mtx[4][4];

    func_150A8050(mtx, arg3, arg4, arg5);
    mtx[3][0] = arg9;
    mtx[3][1] = arg10;
    mtx[3][2] = arg11;
    mtx[0][0] *= arg6 * arg1;
    mtx[0][1] *= arg7 * arg1;
    mtx[0][2] *= arg8 * arg1;
    mtx[1][0] *= arg6 * arg2;
    mtx[1][1] *= arg7 * arg2;
    mtx[1][2] *= arg8 * arg2;
    mtx[2][0] *= arg6 * arg1;
    mtx[2][1] *= arg7 * arg1;
    mtx[2][2] *= arg8 * arg1;
    func_150A7790(mtx, (s32)arg0);
}
/* Call context: func_150A7790: unique active declaration in the allowed source */
f32 sqrtf(f32);

#pragma intrinsic(sqrtf)
void func_15142600(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11) {
    f32 mtx[4][4];
    f32 inv;
    f32 fx;
    f32 fy;
    f32 fz;
    f32 rx;
    f32 rz;
    f32 ux;
    f32 uy;
    f32 uz;

    fx = arg9 - arg6;
    fy = arg10 - arg7;
    fz = arg11 - arg8;
    inv = 1.0f / sqrtf((fx * fx) + (fy * fy) + (fz * fz));
    fx *= inv;
    fy *= inv;
    fz *= inv;
    rx = fz;
    rz = -fx;
    inv = 1.0f / sqrtf((rx * rx) + (rz * rz));
    rx *= inv;
    rz *= inv;
    ux = fy * rz;
    uy = (fz * rx) - (fx * rz);
    uz = -fy * rx;
    inv = 1.0f / sqrtf((ux * ux) + (uy * uy) + (uz * uz));
    mtx[0][0] = rx * arg3 * arg1;
    mtx[1][0] = ux * inv * arg3 * arg2;
    mtx[2][0] = fx * arg3 * arg1;
    mtx[3][0] = arg6;
    mtx[0][1] = 0.0f;
    mtx[1][1] = uy * inv * arg4 * arg2;
    mtx[2][1] = fy * arg4 * arg1;
    mtx[3][1] = arg7;
    mtx[0][2] = rz * arg5 * arg1;
    mtx[1][2] = uz * inv * arg5 * arg2;
    mtx[2][2] = fz * arg5 * arg1;
    mtx[3][2] = arg8;
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    mtx[3][3] = 1.0f;
    func_150A7790(mtx, arg0);
}
/* Call context: func_150A7790: unique active project prototype */
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

void func_15142838(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    f32 transform[4][4];

    func_150A8050(transform, arg3, arg4, arg5);
    transform[3][0] = arg6;
    transform[3][1] = arg7;
    transform[3][2] = arg8;
    transform[0][0] *= arg1;
    transform[0][1] *= arg1;
    transform[0][2] *= arg1;
    transform[1][0] *= arg2;
    transform[1][1] *= arg2;
    transform[1][2] *= arg2;
    transform[2][0] *= arg1;
    transform[2][1] *= arg1;
    transform[2][2] *= arg1;
    func_150A7790(transform, arg0);
}
/* Call context: func_150A8050: unique active project prototype */
void func_150A8050(void *, f32, f32, f32);

void func_15142914(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8) {
    func_150A8050(arg0, arg3, arg4, arg5);
    *(f32 *)((u8 *)arg0 + 0x30) = arg6;
    *(f32 *)((u8 *)arg0 + 0x34) = arg7;
    *(f32 *)((u8 *)arg0 + 0x38) = arg8;
    *(f32 *)((u8 *)arg0 + 0) = (f32) (*(f32 *)((u8 *)arg0 + 0) * arg1);
    *(f32 *)((u8 *)arg0 + 4) = (f32) (*(f32 *)((u8 *)arg0 + 4) * arg1);
    *(f32 *)((u8 *)arg0 + 8) = (f32) (*(f32 *)((u8 *)arg0 + 8) * arg1);
    *(f32 *)((u8 *)arg0 + 0x10) = (f32) (*(f32 *)((u8 *)arg0 + 0x10) * arg2);
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) (*(f32 *)((u8 *)arg0 + 0x14) * arg2);
    *(f32 *)((u8 *)arg0 + 0x18) = (f32) (*(f32 *)((u8 *)arg0 + 0x18) * arg2);
    *(f32 *)((u8 *)arg0 + 0x20) = (f32) (*(f32 *)((u8 *)arg0 + 0x20) * arg1);
    *(f32 *)((u8 *)arg0 + 0x24) = (f32) (*(f32 *)((u8 *)arg0 + 0x24) * arg1);
    *(f32 *)((u8 *)arg0 + 0x28) = (f32) (*(f32 *)((u8 *)arg0 + 0x28) * arg1);
}

void func_151429E0(u8 arg0, u8 *arg1, u8 *arg2, u8 *arg3) {
    ColorRgb *entry;

    entry = D_8008A160[arg0] + (func_150ADA20() & 3);
    *arg1 = entry->red;
    *arg2 = entry->green;
    *arg3 = entry->blue;
}
s32 func_15142A5C(struct127 *arg0) {
    s16 *state = (s16 *)arg0->animation;

    if (state[0x1E] > 0) {
        return 1;
    }
    return 0;
}

f32 func_15142A80(f32 arg0) {
    return (1.0f - arg0) * (arg0 - 2.0f) * arg0 * D_800A5624;
}
f32 func_15142AC0(f32 arg0) {
    return (arg0 + 1.0f) * (arg0 - 1.0f) * (arg0 - 2.0f) * 0.5f;
}
f32 func_15142B04(f32 arg0) {
    return (2.0f - arg0) * (arg0 + 1.0f) * arg0 * 0.5f;
}

f32 func_15142B44(f32 arg0) {
    return (arg0 + 1.0f) * (arg0 - 1.0f) * arg0 * D_800A5628;
}

Gfx *func_15142B7C(Gfx *gdl, s32 arg1, s32 arg2) {
    extern s32 D_800DD200;
    extern s32 D_800DD1FC;

    if ((~D_800DD200) & arg2) {
        gSPClearGeometryMode(gdl++, arg2);
        D_800DD200 |= arg2;
    }
    if ((~D_800DD1FC) & arg1) {
        gSPSetGeometryMode(gdl++, arg1);
        D_800DD1FC |= arg1;
    }
    return gdl;
}

Gfx *func_15142C10(Gfx *gdl, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5) {
    extern s16 D_800DD1C8;
    extern s16 D_800DD1CA;
    extern s16 D_800DD1CC;
    extern s16 D_800DD1CE;

    if ((arg1 != D_800DD1C8) || (arg2 != D_800DD1CA) || (arg3 != D_800DD1CC) || (arg4 != D_800DD1CE)) {
        if (*arg5 == 1) {
            gDPPipeSync(gdl++);
            *arg5 = 0;
        }
        gDPSetEnvColor(gdl++, arg1, arg2, arg3, arg4);
        D_800DD1C8 = arg1;
        D_800DD1CA = arg2;
        D_800DD1CC = arg3;
        D_800DD1CE = arg4;
    }
    return gdl;
}

Gfx *func_15142CF0(Gfx *gdl, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 *arg7) {
    extern s16 D_800DD204;
    extern s16 D_800DD206;
    extern s16 D_800DD1C0;
    extern s16 D_800DD1C2;
    extern s16 D_800DD1C4;
    extern s16 D_800DD1C6;

    if ((arg1 != D_800DD204) || (arg2 != D_800DD206) || (arg3 != D_800DD1C0) || (arg4 != D_800DD1C2) || (arg5 != D_800DD1C4) || (arg6 != D_800DD1C6)) {
        if (*arg7 == 1) {
            gDPPipeSync(gdl++);
            *arg7 = 0;
        }
        gDPSetPrimColor(gdl++, arg1, arg2, arg3, arg4, arg5, arg6);
        D_800DD204 = arg1;
        D_800DD206 = arg2;
        D_800DD1C0 = arg3;
        D_800DD1C2 = arg4;
        D_800DD1C4 = arg5;
        D_800DD1C6 = arg6;
    }
    return gdl;
}
s32 func_15094FE8();
u32 func_1514306C(s32, s32, s32, u8);               /* extern */

s32 func_15142E24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 arg7, s32 arg8, u8 *arg9, s32 arg10) {
    u32 texture;

    texture = func_1514306C(arg1, arg6, arg2 >> 16, arg7);
    if ((texture != D_800DD1B0) || (arg3 != D_800DD208) || (arg4 != D_800DD20C) || (arg5 != D_800DD210) || (arg8 != D_800DD214)) {
        if (*arg9 == 1) {
            *arg9 = 0;
        }
        if ((D_800BE9F0 == 0x18) || (D_800BE9F0 == 0x13) || (D_800BE9F0 == 6) || (D_800BE9F0 == 0x3B) || (D_800BE9F0 == 2) || (D_800BE616 != 0)) {
            arg10 = 3;
        }
        arg0 = func_15094FE8(arg0, arg1, arg2 >> 8, arg8, 0, 0, 0, arg3, arg4, arg5, arg10);
        D_800DD1B0 = texture;
        D_800DD208 = arg3;
        D_800DD20C = arg4;
        D_800DD210 = arg5;
        // rom-evidence: lw $t7,0x0($a0) at 0x15142F9C and sw $t7,0x0($a0) at 0x15142FA4 load and store D_800DD214 itself; arg8 scores 610
        D_800DD214 = D_800DD214;
    }
    return arg0;
}

Gfx *func_15142FBC(Gfx *gdl, s32 arg1, s32 arg2, u8 *arg3) {
    extern s32 D_800DD218;
    extern s32 D_800DD21C;

    if ((arg1 != D_800DD218) || (arg2 != D_800DD21C)) {
        if (*arg3 == 1) {
            gDPPipeSync(gdl++);
            *arg3 = 0;
        }
        gDPSetOtherMode(gdl++, arg1 | 0xF, arg2);
        D_800DD218 = arg1;
        D_800DD21C = arg2;
    }
    return gdl;
}
s16 func_15143044(u8 arg0, s32 arg1) {
    return (s16) (0x7FFF - arg0);
}

u32 func_1514306C(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    u32 value;
    u32 *table;

    switch (arg3) {
    case 4:
        value = D_800915B0.image;
        break;
    case 3:
        value = D_80091514.image;
        break;
    case 1:
        value = 0;
        break;
    case 2:
        value = D_80091564[arg1];
        break;
    case 5:
        value = arg1;
        break;
    case 6:
        // RULE-EXCEPTION: once-used copy, the reference copies the slot word (0x151430DC lw $v0,0($a0); 0x151430F0 or $a1,$v0,$zero); image.table[arg2] directly scores 565
        table = ((TextureSource *)arg0)->image.table;
        if (((TextureSource *)arg0)->image.id >= 0x10000000U) {
            value = table[arg2];
        } else {
            value = ((TextureSource *)arg0)->image.id;
        }
        break;
    default:
        value = D_80090B60[arg1].image.table[arg2];
        break;
    }
    return value;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

void func_15143134(const f32 *arg0, f32 *arg1, s32 arg2) {
    D_800DCA00 = 1;
    if (arg0 != 0 && (arg0[0] != 0.0f || arg0[1] != 0.0f || arg0[2] != 0.0f)) {
        D_800DCA00 = 2;
        D_800DCA08 = arg0[0];
        D_800DCA0C = arg0[1];
        D_800DCA10 = arg0[2];
        if (D_800C3E90 != 0) {
            u8 transform[0x40];

            D_800DCA00 = 3;
            D_800DCA04 = arg2;
            func_151EFEB8(transform, arg2);
            func_150A7960(transform, arg0[0], arg0[1], arg0[2],
                          &arg1[0], &arg1[1], &arg1[2]);
            D_800DCA00 = 4;
        } else {
            D_800DCA00 = 5;
            D_800DCA04 = arg2;
            func_150A7960((void *)arg2, arg0[0], arg0[1], arg0[2],
                          &arg1[0], &arg1[1], &arg1[2]);
            D_800DCA00 = 6;
        }
    } else {
        D_800DCA00 = 7;
        func_15142314(arg2, 0, arg1);
        D_800DCA00 = 8;
    }
    D_800DCA00 = 0;
}
typedef struct Game16EE20Emitter {
    s16 x;
    s16 y;
    s16 z;
    s16 radiusX;
    s16 height;
    s16 radiusZ;
    u8 padC[4];
    f32 rotation;
    u8 pad14;
    u8 flags;
} Game16EE20Emitter;

void func_151432BC(Game16EE20Emitter *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    switch (arg0->flags & 3) {
    default:
        *arg1 = arg0->x;
        *arg2 = arg0->z;
        *arg3 = arg0->y + arg0->height;
        *arg4 = arg0->y - arg0->height;
        return;
    case 2:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 offsetX;
            f32 offsetZ;

            angle = arg0->rotation * D_800A5644;
            cosine = func_151423D8(angle - 0x40);
            sine = func_151423D8(angle);
            offsetX = func_150ADA68() * (2.0f * arg0->radiusX) + -arg0->radiusX;
            offsetZ = func_150ADA68() * (2.0f * arg0->radiusZ) + -arg0->radiusZ;
            *arg1 = arg0->x + (offsetX * sine + offsetZ * cosine);
            *arg2 = arg0->z + (offsetZ * sine - offsetX * cosine);
            *arg3 = arg0->y + arg0->height;
            *arg4 = arg0->y;
        }
        return;
    case 0:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 radius;

            angle = func_150ADA20() & 0xFF;
            cosine = func_151423D8(angle - 0x40);
            sine = func_151423D8(angle);
            radius = func_150ADA68() * arg0->radiusX;
            *arg1 = arg0->x + radius * sine;
            *arg2 = arg0->z - radius * cosine;
            *arg3 = arg0->y + arg0->height;
            *arg4 = arg0->y;
        }
        return;
    case 1:
        {
            u8 angle;
            f32 cosine;
            f32 sine;
            f32 radius;

            angle = func_150ADA20() & 0xFF;
            cosine = func_151423D8(angle - 0x40);
            sine = func_151423D8(angle);
            radius = func_150ADA68() * arg0->radiusX;
            *arg1 = arg0->x + radius * sine;
            *arg2 = arg0->z - radius * cosine;
            *arg3 = arg0->y + arg0->height;
            *arg4 = arg0->y - arg0->height;
        }
        return;
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15047C00(f32);                             /* extern */

void func_151436B4(f32 arg0, f32 arg1, f32 arg2, f32 *arg3) {
    f32 c0 = func_15047C00(arg0);
    f32 s0 = func_15047D60(arg0);
    f32 c1 = func_15047C00(arg1);
    f32 s1 = func_15047D60(arg1);
    f32 t = arg2 * c1;

    arg3[0] = t * s0;
    arg3[1] = -arg2 * s1;
    arg3[2] = t * c0;
}
f32 func_15047C00(f32);                             /* extern */
f32 func_15047D60(f32);                             /* extern */

void func_1514373C(f32 arg0, f32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp1C;
    f32 temp_fv0;

    sp1C = func_15047C00(arg0);
    temp_fv0 = func_15047D60(arg0);
    *arg2 = arg1 * temp_fv0;
    *arg3 = arg1 * sp1C;
}
/* Call context: func_151423D8: unique active project prototype */

void func_15143794(s16 arg0, s16 arg1, f32 arg2, void *arg3) {
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 temp_fv1;
    f32 temp_ft4;
    f32 fourth;
    s32 angle0;
    s32 angle1;

    sp24 = func_151423D8(arg0);
    angle0 = arg0;
    angle0 -= 0x40;
    sp20 = func_151423D8(angle0);
    sp1C = func_151423D8(arg1);
    angle1 = arg1;
    angle1 -= 0x40;
    fourth = func_151423D8(angle1);
    temp_ft4 = -arg2 * fourth;
    temp_fv1 = arg2 * sp1C;
    *(f32 *)((u8 *)arg3 + 0) = (f32) (temp_fv1 * sp20);
    *(f32 *)((u8 *)arg3 + 4) = temp_ft4;
    *(f32 *)((u8 *)arg3 + 8) = (f32) (temp_fv1 * sp24);
}
extern void func_15143794(s16 arg0, s16 arg1, f32 arg2, void *arg3);

void func_15143834(s16 arg0, s16 arg1, f32 arg2, Vec3f *arg3) {
    func_15143794(arg0, arg1, arg2, arg3);
}

void func_15143874(s16 arg0, f32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp1C;
    f32 cosine;
    s32 angle;

    sp1C = func_151423D8(arg0);
    angle = arg0;
    angle -= 0x40;
    cosine = func_151423D8(angle);
    *arg2 = arg1 * cosine;
    *arg3 = arg1 * sp1C;
}

void func_15143D18(s32 *, s32 *, s32, s32);

struct178 *func_151438D8(s32 arg0, s32 arg1, u16 arg2, struct178 *arg3) {
    s32 i;
    struct178 *result;
    u16 flags;
    u16 matched;

    result = 0;
    if (arg3 == NULL) {
        return 0;
    }
    func_15143D18(&arg0, &arg1, 0, D_800D3094);
    for (i = arg0; i < arg1; i++) {
        flags = 0;
        matched = 0;
        if (arg2 & 1) {
            if (arg3->x == D_800D3098[i].x &&
                arg3->y == D_800D3098[i].y &&
                arg3->z == D_800D3098[i].z) {
                flags = 1;
                matched = 1;
            }
        } else {
            flags = 1;
        }
        if (arg2 & 2) {
            if (arg3->halfWidth == D_800D3098[i].halfWidth &&
                arg3->height == D_800D3098[i].height &&
                arg3->halfDepth == D_800D3098[i].halfDepth) {
                flags |= 2;
                matched |= 2;
            }
        } else {
            flags |= 2;
        }
        if (arg2 & 4) {
            if (arg3->pitch == D_800D3098[i].pitch) {
                flags |= 4;
                matched |= 4;
            }
        } else {
            flags |= 4;
        }
        if (arg2 & 8) {
            if (arg3->yaw == D_800D3098[i].yaw) {
                flags |= 8;
                matched |= 8;
            }
        } else {
            flags |= 8;
        }
        if (arg2 & 0x10) {
            if (arg3->disabled == D_800D3098[i].disabled) {
                flags |= 0x10;
                matched |= 0x10;
            }
        } else {
            flags |= 0x10;
        }
        if (arg2 & 0x20) {
            if (arg3->kindAndShape == D_800D3098[i].kindAndShape >> 2) {
                flags |= 0x20;
                matched |= 0x20;
            }
        } else {
            flags |= 0x20;
        }
        if (arg2 & 0x40) {
            if (arg3->flags == D_800D3098[i].flags) {
                flags |= 0x40;
                matched |= 0x40;
            }
        } else {
            flags |= 0x40;
        }
        if (arg2 & 0x80) {
            if (arg3->unk_17 == D_800D3098[i].unk_17) {
                flags |= 0x80;
                matched |= 0x80;
            }
        } else {
            flags |= 0x80;
        }
        if (arg2 & 0x100) {
            if (arg3->unk_18.w == D_800D3098[i].unk_18.w) {
                flags |= 0x100;
                matched |= 0x100;
            }
        } else {
            flags |= 0x100;
        }
        if (arg2 & 0x200) {
            if (arg3->unk_1C.w == D_800D3098[i].unk_1C.w) {
                flags |= 0x200;
                matched |= 0x200;
            }
        } else {
            flags |= 0x200;
        }
        if (arg2 & 0x400) {
            if (arg3->unk_20 == D_800D3098[i].unk_20) {
                flags |= 0x400;
                matched |= 0x400;
            }
        } else {
            flags |= 0x400;
        }
        if (arg2 & 0x1000) {
            if (flags == 0x7FF) {
                result = &D_800D3098[i];
            }
        } else if (matched != 0) {
            result = &D_800D3098[i];
        }
    }
    return result;
}

void func_15143D18(s32 *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 diff;
    s32 swapped;
    s32 hi;
    s32 lo;

    if (arg3 < arg2) {
        diff = arg2 ^ arg3;
        swapped = arg3 ^ diff;
        arg3 = swapped;
        arg2 = diff ^ swapped;
    }
    hi = *arg1;
    lo = *arg0;
    diff = lo ^ hi;
    if (hi < lo) {
        *arg0 = diff;
        swapped = *arg1 ^ diff;
        *arg1 = swapped;
        lo = (*arg0 ^= swapped);
    }
    if (lo < arg2) {
        *arg0 = arg2;
    }
    if (arg3 < *arg1) {
        *arg1 = arg3;
    }
}
s32 func_15143DA8(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a3;
    s32 temp_v0;

    if (arg2 < arg1) {
        s32 temp_v1 = arg1 ^ arg2;
        temp_a3 = arg2 ^ temp_v1;
        arg2 = temp_a3;
        arg1 = temp_v1 ^ temp_a3;
    }
    temp_v0 = *arg0;
    if (temp_v0 < arg1) {
        *arg0 = arg1;
        return 1;
    }
    if (arg2 < temp_v0) {
        *arg0 = arg2;
        return 2;
    }
    return 0;
}
s32 func_15143E08(u16 *arg0) {
    return (((s32)arg0[0x3D] >> 8) + 0x40) & 0xFF;
}
s16 func_15143E24(struct127 *arg0) {
    struct126 *temp_v1;

    temp_v1 = arg0->extension;
    if (temp_v1 != 0) {
        return (s16)((arg0->facingAngle - temp_v1->aimYawOffset) >> 8);
    }
    return (s16)((s32)arg0->facingAngle >> 8);
}
f32 func_15143E64(void *arg0) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;

    temp_fv1 = *(f32 *)((u8 *)arg0 + 0);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 4);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 8);
    return sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0) + (temp_fa1 * temp_fa1));
}
typedef struct Game143E94Packet {
    s8 type;
    u8 pad1;
    s16 lifetime;
    s8 size;
    s8 one;
    s8 negative;
} Game143E94Packet;

s32 func_150A29C8(u32, u32);
void func_1512D748(struct108 *, s32, s32);
void *func_151D8868(Game143E94Packet *, s32, u8, s32);


u8 func_15143E94(s32 arg0, s32 arg1) {
    u8 success = 0;

    {
        s8 limit = D_80082FA0 + 1;
        s8 index = 0;
        s8 found = 0;
        s8 effect_found;

        while (!found && index < limit) {
            if (D_800CC2D0[index].health != 0) {
                found = 1;
            } else {
                index++;
            }
        }
        if (found != 0) {
            index = 0;
            effect_found = 0;
            while (!effect_found && index < limit) {
                if (func_150A29C8(index, arg1) == 0) {
                    effect_found = 1;
                } else {
                    index++;
                }
            }
            if (effect_found != 0) {
                Game143E94Packet packet;

                func_1512D748(&D_800DBFF0[D_800BE9E8], arg0, 1);
                packet.type = 1;
                packet.lifetime = (func_150ADA20() & 0xF) + 0x14;
                packet.size = (func_150ADA20() & 3) + 4;
                packet.negative = -1;
                packet.one = 1;
                func_151D8868(&packet, 0, 0xFF, 0);
                success = 1;
            }
        }
    }
    return success;
}

s32 func_1514401C(u8 arg0, s32 *arg1, s32 *arg2, u8 arg3) {
    s32 boundary;
    s32 result = 0;
    u8 w;

    w = D_80090B60[arg0].frames;
    boundary = (w << 16) - 1;
    *arg2 += *arg1 * D_800BE9E4;
    if (boundary < *arg2) {
        if (arg3 & 1) {
            result = 1;
        } else if (arg3 & 2) {
            *arg1 = 0;
            *arg2 = boundary;
        } else if (arg3 & 4) {
            *arg2 = boundary - (*arg2 % boundary);
            *arg1 = -*arg1;
        } else {
            do {
                *arg2 -= boundary;
            } while (boundary < *arg2);
        }
    } else if (*arg2 < 0 && !(arg3 & 8)) {
        if (arg3 & 0x10) {
            *arg1 = 0;
            *arg2 = 0;
        } else if (arg3 & 4) {
            *arg2 = -*arg2 % boundary;
            *arg1 = -*arg1;
        } else {
            do {
                *arg2 += boundary;
            } while (*arg2 < 0);
        }
    }
    return result;
}
void func_151441A4(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, u8 arg4, u8 arg5, u8 arg6, s32 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13) {
    s16 temp_v0;
    s16 temp_v0_2;

    switch (arg13) {
    case 2:
        *arg0 = (s16) arg8;
        *arg1 = (s16) arg9;
        *arg2 = (s16) arg10;
        *arg3 = (s16) arg11;
        return;
    case 0:
        *arg3 = 0;
        temp_v0 = *arg3;
        *arg2 = temp_v0;
        *arg1 = temp_v0;
        *arg0 = temp_v0;
        return;
    case 1:
        *arg2 = 0;
        temp_v0_2 = *arg2;
        *arg1 = temp_v0_2;
        *arg0 = temp_v0_2;
        *arg3 = (s16) arg11;
        return;
    case 3:
        *arg0 = (s16) ((s32) (arg4 * arg12) >> 8);
        *arg1 = (s16) ((s32) (arg5 * arg12) >> 8);
        *arg2 = (s16) ((s32) (arg6 * arg12) >> 8);
        *arg3 = 0;
        return;
    case 4:
        *arg0 = (s16) ((s32) (arg4 * arg12) >> 8);
        *arg1 = (s16) ((s32) (arg5 * arg12) >> 8);
        *arg2 = (s16) ((s32) (arg6 * arg12) >> 8);
        *arg3 = 0;
        return;
    default:
        *arg0 = (s16) ((s32) (arg4 * arg12) >> 8);
        *arg1 = (s16) ((s32) (arg5 * arg12) >> 8);
        *arg2 = (s16) ((s32) (arg6 * arg12) >> 8);
        *arg3 = 0;
        return;
    }
}
void func_151442FC(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13) {
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v0_3;

    switch (arg13) {
    case 2:
    case 3:
        *arg0 = (s16) arg4;
        *arg1 = (s16) arg5;
        *arg2 = (s16) arg6;
        *arg3 = (s16) arg7;
        return;
    case 13:
        *arg0 = (s16) arg4;
        *arg1 = (s16) arg5;
        *arg2 = (s16) arg6;
        *arg3 = 0;
        return;
    case 0:
        *arg3 = 0;
        temp_v0 = *arg3;
        *arg2 = temp_v0;
        *arg1 = temp_v0;
        *arg0 = temp_v0;
        return;
    case 1:
        *arg2 = (s16) arg12;
        *arg1 = (s16) arg12;
        *arg0 = (s16) arg12;
        *arg3 = 0;
        return;
    case 7:
    case 12:
        *arg2 = 0;
        temp_v0_2 = *arg2;
        *arg1 = temp_v0_2;
        *arg0 = temp_v0_2;
        *arg3 = (s16) arg11;
        return;
    case 8:
        *arg2 = 0;
        temp_v0_3 = *arg2;
        *arg1 = temp_v0_3;
        *arg0 = temp_v0_3;
        *arg3 = (s16) arg7;
        return;
    case 4:
        *arg2 = (s16) arg12;
        *arg1 = (s16) arg12;
        *arg0 = (s16) arg12;
        *arg3 = (s16) ((s32) (arg7 * arg11) >> 8);
        return;
    case 5:
        *arg2 = (s16) arg12;
        *arg1 = (s16) arg12;
        *arg0 = (s16) arg12;
        *arg3 = (s16) ((s32) (arg7 * arg11) >> 8);
        return;
    case 6:
        *arg0 = (s16) arg4;
        *arg1 = (s16) arg5;
        *arg2 = (s16) arg6;
        *arg3 = (s16) arg11;
        return;
    case 10:
        *arg0 = (s16) arg8;
        *arg1 = (s16) arg9;
        *arg2 = (s16) arg10;
        *arg3 = (s16) arg11;
        return;
    case 11:
        *arg0 = (s16) arg8;
        *arg1 = (s16) arg9;
        *arg2 = (s16) arg10;
        *arg3 = (s16) arg7;
        return;
    case 9:
        *arg2 = (s16) arg12;
        *arg1 = (s16) arg12;
        *arg0 = (s16) arg12;
        *arg3 = (s16) arg11;
        return;
    default:
        *arg2 = (s16) arg12;
        *arg1 = (s16) arg12;
        *arg0 = (s16) arg12;
        *arg3 = (s16) ((s32) (arg7 * arg11) >> 8);
        return;
    }
}
s32 func_151444DC(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 < arg0) {
        s32 delta = (arg1 - arg2) + 1;
        do {
            arg0 -= delta;
        } while (arg1 < arg0);
    }
    if (arg0 < arg2) {
        s32 delta = (arg1 - arg2) + 1;
        do {
            arg0 += delta;
        } while (arg0 < arg2);
    }
    return arg0;
}
f32 func_15144528(f32 arg0, f32 arg1, f32 arg2) {
    if (arg1 < arg0) {
        do {
            arg0 -= arg1 - arg2;
        } while (arg1 < arg0);
    }
    if (arg0 < arg2) {
        do {
            arg0 += arg1 - arg2;
        } while (arg0 < arg2);
    }
    return arg0;
}

f32 func_15144598(struct178 *arg0) {
    f32 var_fv1;
    s16 temp_v0;
    s32 temp_t6;

    temp_t6 = arg0->kindAndShape & 3;
    switch (temp_t6) {                              /* irregular */
    default:
        var_fv1 = 1.0f;
        break;
    case 2:
        var_fv1 = (f32) (arg0->halfWidth * arg0->halfDepth) * 4.0f;
        break;
    case 0:
    case 1:
        temp_v0 = arg0->halfWidth;
        var_fv1 = (f32) (temp_v0 * temp_v0) * D_800A5694;
        break;
    }
    return var_fv1;
}

f32 func_1514462C(struct178 *arg0) {
    extern f32 D_800A5698;
    extern f32 D_800A569C;
    s16 v0;
    f32 f0;
    f32 f2;

    switch (arg0->kindAndShape & 3) {
    case 2:
        f2 = arg0->halfWidth * arg0->height * arg0->halfDepth;
        break;
    case 0:
        v0 = arg0->halfWidth;
        f2 = (v0 * v0) * D_800A5698 * arg0->height;
        break;
    case 1:
        f0 = arg0->halfWidth;
        f2 = ((f0 * D_800A569C) * f0) * f0;
        break;
    default:
        f2 = 1.0f;
        break;
    }
    return f2;
}
void func_1514470C(struct178 *arg0, f32 *arg1) {
    f32 halfDepth;
    f32 height;
    f32 halfWidth;
    f32 sinPitch;
    f32 cosPitch;
    f32 sinYaw;
    f32 cosYaw;
    s32 mode;

    halfWidth = arg0->halfWidth;
    height = arg0->height;
    halfDepth = arg0->halfDepth;
    sinPitch = arg0->sinPitch;
    cosPitch = arg0->cosPitch;
    sinYaw = arg0->sinYaw;
    cosYaw = arg0->cosYaw;
    mode = arg0->kindAndShape & 3;
    switch (mode) {
    default:
        arg1[0] = arg0->x;
        arg1[1] = arg0->y;
        arg1[2] = arg0->z;
        return;
    case 2:
        {
            f32 y;
            f32 x;
            f32 mixed;
            f32 z;
            f32 savedX;
            f32 rotatedZ;

            x = func_150ADA68() * (2.0f * halfWidth) - halfWidth;
            y = func_150ADA68() * height;
            z = func_150ADA68() * (2.0f * halfDepth) - halfDepth;
            savedX = x;
            mixed = y * sinPitch + z * cosPitch;
            x = x * cosYaw + mixed * sinYaw;
            y = y * cosPitch - z * sinPitch;
            arg1[0] = arg0->x + x;
            arg1[1] = arg0->y + y;
            rotatedZ = mixed * cosYaw - savedX * sinYaw;
            arg1[2] = arg0->z + rotatedZ;
        }
        return;
    case 0:
        {
            f32 y;
            f32 x;
            f32 mixed;
            f32 z;
            f32 savedX;
            f32 radius;
            u8 angle;

            radius = func_150ADA68() * halfWidth;
            angle = func_150ADA20() & 0xFF;
            x = func_151423D8(angle - 0x40) * radius;
            y = func_150ADA68() * height;
            z = func_151423D8(angle) * radius;
            savedX = x;
            mixed = y * sinPitch + z * cosPitch;
            x = x * cosYaw + mixed * sinYaw;
            y = y * cosPitch - z * sinPitch;
            arg1[0] = arg0->x + x;
            arg1[1] = arg0->y + y;
            arg1[2] = arg0->z + (mixed * cosYaw - savedX * sinYaw);
        }
        return;
    case 1:
        {
            Vec3f offset;

            func_151436B4(func_150ADA68() * 6.2831855f, func_150ADA68() * 6.2831855f,
                          func_150ADA68() * halfWidth, &offset.x);
            arg1[0] = arg0->x + offset.x;
            arg1[1] = arg0->y + offset.y;
            arg1[2] = arg0->z + offset.z;
        }
        return;
    }
}
f32 func_15144A74(Vec3f *arg0, Vec3f *arg1) {
    return arg0->x * arg1->x + arg0->y * arg1->y + arg0->z * arg1->z;
}

f32 func_15144AA8(s32 arg0) {
    f32 var_fv1;

    var_fv1 = D_800DBFF0[arg0].viewYaw;
    if (var_fv1 > 360.0f) {
        do {
            var_fv1 -= 360.0f;
        } while (var_fv1 > 360.0f);
    }
    if (var_fv1 < 0.0f) {
        do {
            var_fv1 += 360.0f;
        } while (var_fv1 < 0.0f);
    }
    return var_fv1;
}

Vec3f *func_15144B34(s32 arg0) {
    return &D_800DBFF0[arg0].position;
}

f32 func_15144B68(f32 arg0) {
    f32 hi = D_800A56A4;
    {
        f32 x = arg0;
        if (hi < arg0) {
            do {
                x -= hi;
            } while (hi < x);
        }
        if (x < 0.0f) {
            do {
                x += hi;
            } while (x < 0.0f);
        }
        return x;
    }
}
f32 func_15144BC8(f32 arg0) {
    f32 var_fv1;

    var_fv1 = arg0;
    if (arg0 > 360.0f) {
        do {
            var_fv1 -= 360.0f;
        } while (var_fv1 > 360.0f);
    }
    if (var_fv1 < 0.0f) {
        do {
            var_fv1 += 360.0f;
        } while (var_fv1 < 0.0f);
    }
    return var_fv1;
}
s16 func_15144C2C(s16 arg0) {
    s16 var_v1;

    var_v1 = arg0;
    if (arg0 >= 0x100) {
        do {
            var_v1 -= 0xFF;
        } while (var_v1 >= 0x100);
    }
    if (var_v1 < 0) {
        do {
            var_v1 += 0xFF;
        } while (var_v1 < 0);
    }
    return var_v1;
}
f32 func_15144B68(f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 func_15144C8C(f32 arg0, f32 arg1) {
    f32 var_fv1;

    arg0 = func_15144B68(arg0);
    {
        f32 temp_fv0 = fabsf(arg0 - func_15144B68(arg1));
    var_fv1 = temp_fv0;
    if (D_800A56A8 < temp_fv0) {
        var_fv1 = D_800A56AC - temp_fv0;
    }
    return var_fv1;
    }
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);

s32 func_15144CEC(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3,
                  f32 *arg4, u8 arg5) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sx;
    f32 sy;

    if (arg2 == NULL) {
        arg2 = &sp44;
    }
    if (arg3 == NULL) {
        arg3 = &sp40;
    }
    if (arg4 == NULL) {
        arg4 = &sp3C;
    }
    func_150A7A00(D_800D9D10[arg5], arg0[0], arg0[1], arg0[2],
                   arg1, arg1 + 1, arg2, arg3);
    if ((D_800A56B0 <= *arg3) || (*arg3 <= D_800D9B20)) {
        return 0;
    }
    if (*arg3 != 0.0f) {
        *arg4 = 1.0f / *arg3;
    } else {
        return 0;
    }
    sx = D_800BE628[arg5].field0C;
    sy = D_800BE628[arg5].field10;
    arg1[0] = D_800BE628[arg5].center_x + (arg1[0] * (sx + 5.0f) * *arg4);
    arg1[1] = D_800BE628[arg5].center_y - (arg1[1] * (sy + 5.0f) * *arg4);
    return 1;
}

void func_151450B4(void *, void *, void *);

s32 func_15144E80(void *arg0, void *arg1, void *arg2, void *arg3) {
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } TriangleVector;
    TriangleVector vertices[3];
    TriangleVector normal;
    TriangleVector first_edge;
    TriangleVector second_edge;

    if (arg3 == 0) {
        arg3 = &normal;
    }
    vertices[0].x = (f32)((s16 *)arg0)[0];
    vertices[0].y = (f32)((s16 *)arg0)[1];
    vertices[0].z = (f32)((s16 *)arg0)[2];
    vertices[1].x = (f32)((s16 *)arg0)[3];
    vertices[1].y = (f32)((s16 *)arg0)[4];
    vertices[1].z = (f32)((s16 *)arg0)[5];
    vertices[2].x = (f32)((s16 *)arg0)[6];
    vertices[2].y = (f32)((s16 *)arg0)[7];
    vertices[2].z = (f32)((s16 *)arg0)[8];
    if ((vertices[0].x == vertices[1].x) &&
        (vertices[0].y == vertices[1].y) &&
        (vertices[0].z == vertices[1].z)) {
        return 0;
    }
    if ((vertices[0].x == vertices[2].x) &&
        (vertices[0].y == vertices[2].y) &&
        (vertices[0].z == vertices[2].z)) {
        return 0;
    }
    if ((vertices[1].x == vertices[2].x) &&
        (vertices[1].y == vertices[2].y) &&
        (vertices[1].z == vertices[2].z)) {
        return 0;
    }
    first_edge.x = vertices[0].x - vertices[1].x;
    first_edge.y = vertices[0].y - vertices[1].y;
    first_edge.z = vertices[0].z - vertices[1].z;
    second_edge.x = vertices[2].x - vertices[1].x;
    second_edge.y = vertices[2].y - vertices[1].y;
    second_edge.z = vertices[2].z - vertices[1].z;
    func_151450B4(&first_edge, &second_edge, arg3);
    func_151450B4(&first_edge, arg3, arg1);
    *(TriangleVector *)arg2 = first_edge;
    return 1;
}
void func_151450B4(void *arg0, void *arg1, void *arg2) {
    *(f32 *)((u8 *)arg2 + 0) = (f32) ((*(f32 *)((u8 *)arg0 + 4) * *(f32 *)((u8 *)arg1 + 8)) - (*(f32 *)((u8 *)arg1 + 4) * *(f32 *)((u8 *)arg0 + 8)));
    *(f32 *)((u8 *)arg2 + 4) = (f32) ((*(f32 *)((u8 *)arg0 + 8) * *(f32 *)((u8 *)arg1 + 0)) - (*(f32 *)((u8 *)arg1 + 8) * *(f32 *)((u8 *)arg0 + 0)));
    *(f32 *)((u8 *)arg2 + 8) = (f32) ((*(f32 *)((u8 *)arg0 + 0) * *(f32 *)((u8 *)arg1 + 4)) - (*(f32 *)((u8 *)arg1 + 0) * *(f32 *)((u8 *)arg0 + 4)));
}
s32 func_15145128(Vec3f *arg0, Vec3f *arg1,
    f32 *arg2, f32 *arg3) {
    f32 magnitude_squared;
    f32 inverse;

    if (arg3 == 0) {
        arg3 = &inverse;
    }
    magnitude_squared = (arg0->x * arg0->x) + (arg0->y * arg0->y) +
                        (arg0->z * arg0->z);
    if (magnitude_squared == 0.0f) {
        return 0;
    }
    if (arg2 != 0) {
        *arg2 = sqrtf(magnitude_squared);
        *arg3 = 1.0f / *arg2;
    } else {
        *arg3 = 1.0f / sqrtf(magnitude_squared);
    }
    arg1->x = *arg3 * arg0->x;
    arg1->y = *arg3 * arg0->y;
    arg1->z = *arg3 * arg0->z;
    return 1;
}
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 func_151451F0(void *arg0, void *arg1, Vec3f *arg2, f32 arg3, f32 arg4,
                  Vec3f *arg5, Vec3f *arg6, f32 *arg7, f32 *arg8) {
    f32 value;

    if (func_151452C4(arg0, arg1, arg2, arg3, arg5, arg6, arg7, arg8) != 0) {
        value = *arg7;
        if ((value < 0.0f) && (*arg8 < 0.0f)) {
            return 0;
        }
        if ((value >= 0.0f) && (*arg8 < 0.0f)) {
            return 1;
        }
        if (value < arg4) {
            return 1;
        } else {
            return 0;
        }
    }
    return 0;
}
f32 func_15144A74(Vec3f *, Vec3f *);

s32 func_151452C4(void *arg0, void *arg1, Vec3f *arg2, f32 arg3,
                  Vec3f *arg4, Vec3f *arg5, f32 *arg6, f32 *arg7) {
    f32 dx;
    f32 dy;
    f32 dz;
    Vec3f direction;
    Vec3f origin;
    f32 lenSq;
    f32 projection;
    f32 root;
    f32 nearDistance;
    f32 farDistance;
    f32 dot;

    dx = arg2->x - ((Vec3f *)arg0)->x;
    dy = arg2->y - ((Vec3f *)arg0)->y;
    dz = arg2->z - ((Vec3f *)arg0)->z;
    direction = *(Vec3f *)arg1;
    origin = *(Vec3f *)arg0;
    projection = dx * direction.x + dy * direction.y + dz * direction.z;
    lenSq = dx * dx + dy * dy + dz * dz;
    if (arg3 * arg3 < lenSq - projection * projection) {
        return 0;
    }
    root = sqrtf(arg3 * arg3 - (lenSq - projection * projection));
    if (projection < root) {
        root = -root;
    }
    nearDistance = projection - root;
    farDistance = projection + root;
    arg4->x = nearDistance * direction.x + origin.x;
    arg4->y = nearDistance * direction.y + origin.y;
    arg4->z = nearDistance * direction.z + origin.z;
    *arg6 = nearDistance;
    arg5->x = farDistance * direction.x + origin.x;
    arg5->y = farDistance * direction.y + origin.y;
    arg5->z = farDistance * direction.z + origin.z;
    *arg7 = farDistance;
    {
        Vec3f delta;

        delta.x = arg4->x - ((Vec3f *)arg0)->x;
        delta.y = arg4->y - ((Vec3f *)arg0)->y;
        delta.z = arg4->z - ((Vec3f *)arg0)->z;
        dot = func_15144A74(&delta, arg1);
    }
    if (dot < 0.0f) {
        return 0;
    }
    return 1;
}

s32 func_151454BC(u8 arg0, f32 arg1, Vec3f *arg2) {
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv1;
    Vec3f *temp_v0;

    temp_v0 = func_15144B34((s32) arg0);
    temp_fv0 = arg2->x - temp_v0->x;
    temp_fv1 = arg2->y - temp_v0->y;
    temp_fa0 = arg2->z - temp_v0->z;
    if ((arg1 * arg1) < ((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0))) {
        return 0;
    }
    return 1;
}
s32 func_1514563C(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);

void func_15145548(void *arg0, void *arg1, void *arg2, void *arg3, f32 *arg4) {
    f32 sp24;
    f32 temp_fv0;

    if (arg4 == 0) {
        arg4 = &sp24;
    }
    if (func_1514563C(arg0, arg1, arg2, arg3, arg4) != 0) {
        temp_fv0 = *arg4;
        if (temp_fv0 < 0.0f) {
            *(Vec3f *)arg3 = *(Vec3f *)arg0;
        } else if (temp_fv0 > 1.0f) {
            *(f32 *)((u8 *)arg3 + 0) = (f32) (*(f32 *)((u8 *)arg1 + 0) + *(f32 *)((u8 *)arg0 + 0));
            *(f32 *)((u8 *)arg3 + 4) = (f32) (*(f32 *)((u8 *)arg1 + 4) + *(f32 *)((u8 *)arg0 + 4));
            *(f32 *)((u8 *)arg3 + 8) = (f32) (*(f32 *)((u8 *)arg1 + 8) + *(f32 *)((u8 *)arg0 + 8));
        }
    } else {
        *(Vec3f *)arg3 = *(Vec3f *)arg0;
    }
}
s32 func_1514563C(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, f32 *arg4) {
    f32 len;
    f32 d0;
    f32 d2;
    f32 dflt;

    if (arg4 == 0) {
        arg4 = &dflt;
    }
    len = arg1->x * arg1->x + arg1->y * arg1->y + arg1->z * arg1->z;
    if (len == 0.0f) {
        return 0;
    }
    d0 = arg1->x * arg0->x + arg1->y * arg0->y + arg1->z * arg0->z;
    d2 = arg1->x * arg2->x + arg1->y * arg2->y + arg1->z * arg2->z;
    *arg4 = (d2 - d0) / len;
    arg3->x = arg0->x + arg1->x * *arg4;
    arg3->y = arg0->y + arg1->y * *arg4;
    arg3->z = arg0->z + arg1->z * *arg4;
    return 1;
}

typedef struct {
    u8 pad0[0x12];
    s16 rotation;
    u8 pad14[0x69];
    u8 active;
    u8 pad7E[2];
    s16 yaw;
    s16 pitch;
} Game145740Node;

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x75];
    u16 yaw;
    u8 pad7C[0x155];
    s8 pitch;
    u8 pad1D2[0x14A];
    Game145740Node *node;
} Game145740Actor;

void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void func_15145740(Game145740Actor *arg0, Vec3f *arg1,
                   Vec3f *arg2, Vec3f *arg3, f32 arg4) {
    s16 yaw;
    s16 pitchScale = 200;
    f32 pitch;
    f32 pitchRadians;
    f32 radius;
    f32 yawRadians;

    if (arg0->kind == 0x96 && arg0->node->active != 0) {
        yaw = arg0->yaw + arg0->node->yaw;
    } else if (arg0->node != NULL) {
        yaw = arg0->yaw - arg0->node->rotation;
    } else {
        yaw = arg0->yaw;
    }
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
    // so its wording and position are a guess, as is the name pitchScale; other always-true tests give the same bytes.
    // Without it 0x15145740 addiu $sp,$sp,-0x40 becomes -0x48. What the ROM does show is pitch stored to sp+0x38 and
    // reloaded at once (0x1514581C, 0x15145820), as for a value set on only one of two paths. pitchUnits has to be
    // declared inside the block. Only this note makes the checker flag it; none of the flagged forms tried gives the ROM bytes.
    if (pitchScale != 0) {
        s16 pitchUnits;

        if (arg0->kind == 0x96 && arg0->node->active != 0) {
            pitchUnits = arg0->node->pitch + 0x400;
        } else {
            pitchUnits = arg0->pitch * pitchScale;
        }
        pitch = pitchUnits * 0.0054931640625f;
    }
    yawRadians = yaw * 0.0000958738f;
    pitchRadians = pitch * 0.017453292f;
    func_1505A184(yaw, 2000.0f, pitch, &arg1->x, &arg1->z, &arg1->y);
    if (arg2 != NULL) {
        arg2->y = func_15047C00(pitchRadians) * 1000.0f;
        radius = func_15047D60(pitchRadians) * 1000.0f;
        arg2->x = func_15047C00(yawRadians) * radius;
        arg2->z = func_15047D60(yawRadians) * -radius;
        if (arg3 != NULL) {
            pitchRadians += arg4;
            arg3->y = func_15047C00(pitchRadians) * 1000.0f;
            radius = func_15047D60(pitchRadians) * 1000.0f;
            arg3->x = func_15047C00(yawRadians) * radius;
            arg3->z = func_15047D60(yawRadians) * -radius;
        }
    }
}

/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);

void func_15145974(Vec3f *arg0, f32 *arg1, f32 *arg2) {
    f32 temp_ft4;
    f32 temp_fv1;

    *arg1 = func_150484A0(arg0->x, arg0->z) * D_800A56BC;
    if (arg2 != 0) {
        temp_fv1 = arg0->x;
        temp_ft4 = arg0->z;
        *arg2 = (func_150484A0(sqrtf((temp_fv1 * temp_fv1) + (temp_ft4 * temp_ft4)), arg0->y) * D_800A56C0) - 90.0f;
    }
}

f32 func_15145A0C(f32 arg0, f32 arg1, f32 arg2) {
    return D_800A548C[(s32) (arg0 * arg2 * 100.0f)] * arg1;
}
/* Call context: func_15053694: unique active project prototype */
void func_15053694(u8 *);

void func_15145A50(u8 *arg0) {
    s32 temp_v0;
    struct126 *temp_v0_2;

    *(s8 *)((u8 *)arg0 + 5) = 3;
    if (D_800BE9F0 != 0x33) {
        if ((D_800BE616 != 0) || (temp_v0 = *(s32 *)((u8 *)arg0 + 0), (temp_v0 == 5)) || (temp_v0 == 1) || (temp_v0 == 0x15)) {
            temp_v0_2 = *(void **)((u8 *)arg0 + 0x31C);
            *(s32 *)((u8 *)arg0 + 0) = 5;
            if (temp_v0_2 != 0) {
                temp_v0_2->currentAction = 0;
            }
        } else {
            func_15053694(arg0);
        }
    }
}

void func_1515C1A0(void *, void *, f32 *, f32 *);

typedef struct Game145AD8Actor {
    u8 unk_00[0xDC];
    f32 unk_DC;
    f32 unk_E0;
} Game145AD8Actor;

s32 func_15145AD8(Vec3f *arg0, Vec3f *arg1, Game145AD8Actor *arg2, Vec3f *arg3, Vec3f *arg4, f32 *arg5, f32 *arg6,
                  Vec3f *arg7) {
    Vec3f position;
    f32 radius;
    f32 height;

    // RULE-EXCEPTION: reuse, arg5 takes &radius in its own home (0x15145B04 sw $t7,0x9C($sp)); a separate pointer local scores 2675
    if (arg5 != NULL) {
        arg5 = &radius;
    }
    // RULE-EXCEPTION: reuse, arg6 takes &height in its own home (0x15145B34 sw $a3,0xA0($sp)); a separate pointer local scores 1609
    if (arg6 != NULL) {
        arg6 = &height;
    }
    // RULE-EXCEPTION: reuse, arg7 takes &position in $s0 loaded from its home (0x15145B28 addiu $s0,$sp,0x7C); a separate pointer local scores 587
    if (arg7 != NULL) {
        arg7 = &position;
    }
    func_1515C1A0(arg2, arg7, arg5, arg6);
    if (*arg6 == 0.0f) {
        return 0;
    }
    if (*arg5 == 0.0f) {
        return 0;
    }
    {
        Vec3f start;
        Vec3f direction;
        Vec3f center;
        f32 length;
        f32 nearHit;
        f32 farHit;
        f32 scale;
        f32 unscale;

        scale = arg2->unk_DC;
        unscale = arg2->unk_E0;
        start.x = arg0->x;
        start.y = arg0->y * scale;
        start.z = arg0->z;
        direction.x = arg1->x;
        direction.y = arg1->y * scale;
        direction.z = arg1->z;
        {
            f32 inverse;

            if (func_15145128(&direction, &direction, &length, &inverse) == 0) {
                return 0;
            }
            center.x = arg7->x;
            center.y = arg7->y * scale;
            center.z = arg7->z;
            if (func_151451F0(&start, &direction, &center, *arg5, length, arg3, arg4, &nearHit, &farHit) == 0) {
                return 0;
            }
            arg3->y *= unscale;
            arg4->y *= unscale;
            return 1;
        }
    }
}

s32 func_15145C90(s32 arg0) {
    if (arg0 < 0) {
        return 1;
    }
    return ((D_800DBEF4[arg0].viewMask & 0x80) == 0x80) & 0xFF;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct Game16EE20Transform {
    f32 values[12];
} Game16EE20Transform;

void func_15145CD0(u8 *arg0, f32 **arg1, f32 **arg2, s32 arg3) {
    f32 matrix[4][4];
    f32 **src;
    f32 **dst;
    f32 *in;
    f32 *out;

    func_150A8050(matrix, *(f32 *)(arg0 + 0), *(f32 *)(arg0 + 4), *(f32 *)(arg0 + 8));
    matrix[3][0] = *(s16 *)(arg0 + 0x10);
    matrix[3][1] = *(s16 *)(arg0 + 0x12);
    matrix[3][2] = *(s16 *)(arg0 + 0x14);
    if (arg3 <= 0) {
        return;
    }
    src = arg1;
    dst = arg2;
    do {
        in = *src;
        out = *dst;
        func_150A7960(matrix, in[0], in[1], in[2], out, out + 1, out + 2);
        arg3--;
        src++;
        dst++;
    } while (arg3 > 0);
}
void func_15145DB4(PlacedObject *arg0, Vec3f *arg1, Vec3f *arg2, s32 arg3) {
    f32 matrix[4][4];
    s32 i;

    func_150A8050(matrix, arg0->angleX, arg0->angleY, arg0->angleZ);
    matrix[3][0] = arg0->x;
    matrix[3][1] = arg0->y;
    matrix[3][2] = arg0->z;
    for (i = 0; arg3 > 0; i++) {
        func_150A7960(matrix, arg1[i].x, arg1[i].y, arg1[i].z, &arg2[i].x, &arg2[i].y, &arg2[i].z);
        arg3--;
    }
}
void func_15145EA4(const f32 **arg0, f32 **arg1, s32 arg2, s32 arg3) {
    const f32 *input;
    f32 transform[4][4];
    f32 *output;
    f32 **outputs;

    if (D_800C3E90 != 0) {
        func_151EFEB8(transform, arg2);
        if (arg3 > 0) {
            const f32 **inputs = arg0;

            outputs = arg1;
            do {
                input = *inputs;
                if (input != NULL && (input[0] != 0.0f || input[1] != 0.0f || input[2] != 0.0f)) {
                    output = *outputs;
                    func_150A7960(transform, input[0], input[1], input[2], output, output + 1, output + 2);
                } else {
                    func_15142314(arg2, 0, *outputs);
                }
                arg3--;
                inputs++;
                outputs++;
            } while (arg3 > 0);
        }
    } else {
        if (arg3 > 0) {
            const f32 **inputs = arg0;

            outputs = arg1;
            do {
                input = *inputs;
                if (input != NULL && (input[0] != 0.0f || input[1] != 0.0f || input[2] != 0.0f)) {
                    output = *outputs;
                    func_150A7960((void *)arg2, input[0], input[1], input[2], output, output + 1, output + 2);
                } else {
                    func_15142314(arg2, 0, *outputs);
                }
                arg3--;
                inputs++;
                outputs++;
            } while (arg3 > 0);
        }
    }
}
s32 func_15146078(f32 *direction, Vec3f *first,
                   Vec3f *second) {
    u8 zero_count;
    u8 nonzero_axis;
    u8 zero_axis;
    u32 second_axis;
    u32 first_axis;
    f32 zero;
    f32 magnitude;
    f32 inverse;

    zero = 0.0f;
    if (zero == direction[0] && zero == direction[1] && zero == direction[2]) {
        return 0;
    }
    zero_count = 0;
    if (zero == direction[0]) {
        zero_count++;
        zero_axis = 0;
    } else {
        nonzero_axis = 0;
    }
    if (zero == direction[1]) {
        zero_count++;
        zero_axis = 1;
    } else {
        nonzero_axis = 1;
    }
    if (zero == direction[2]) {
        zero_count++;
        zero_axis = 2;
    } else {
        nonzero_axis = 2;
    }
    if (zero_count == 2) {
        switch (nonzero_axis) {
        case 0:
            first->x = 0.0;
            first->z = 0.0;
            first->y = 1.0;
            second->x = 0.0;
            second->y = 0.0;
            second->z = 1.0;
            return 1;
        case 1:
            first->y = 0.0;
            first->z = 0.0;
            first->x = 1.0;
            second->x = 0.0;
            second->y = 0.0;
            second->z = 1.0;
            return 1;
        case 2:
            first->y = 0.0;
            first->z = 0.0;
            first->x = 1.0;
            second->x = 0.0;
            second->z = 0.0;
            second->y = 1.0;
            break;
        }
        return 1;
    } else {
        first_axis = 1;
        second_axis = 2;
        if (zero_count == 1 && zero_axis == 2) {
            first_axis = 2;
            second_axis = 1;
        }
        first->x = 1.0;
        ((f32 *)first)[first_axis] = 1.0;
        ((f32 *)first)[second_axis] = -direction[0] - direction[first_axis] / direction[second_axis];
        func_151450B4(first, direction, second);
        func_151450B4(second, direction, first);
        func_15145128(first, first, &magnitude, &inverse);
        func_15145128(second, second, &magnitude, &inverse);
    }
    return 1;
}
s32 func_1515D914(s32, s32, s32, s32, s32, s32, s32, s32,
                   s32, void *, s32, s32, s32, s32);
s32 func_1515E544(s32, s32, u8, u8, void *);

s32 func_151462C8(s32 arg0, u8 *arg1, u8 arg2, u8 *arg3,
                   u8 arg4, s16 arg5, f32 *arg6, u8 arg7, s32 arg8) {
    s32 model;
    s32 data;
    s32 index;

    index = arg5 * 4;
    model = *(s32 *)(arg1 + index + 8);
    if (model != 0) {
        data = *(s32 *)(arg1 + 0x18);
        if (data != 0) {
            if (arg2 == 1) {
                if (arg3 != NULL) {
                    if (*(s32 *)arg3 == 0 || arg4 != arg3[0x3B] ||
                        arg3[4] == 0xFF || arg3[0x302] == 0) {
                        arg2 = 2;
                    }
                } else {
                    arg2 = 0;
                }
            }
            switch (arg2) {
                case 1:
                    arg0 = func_1515E544(arg0, *(s32 *)(arg3 + index + 0x304),
                        arg3[0x301], arg3[0x302], *(void **)(arg3 + 0x314));
                    break;
                case 2:
                    arg0 = func_1515E544(arg0, *(s32 *)((u8 *)D_800D9E10 + index),
                        D_800D9E20, D_800D9E21,
                        &D_800D9BD0[arg5][D_800BE9C0]);
                    break;
                default:
                case 0:
                    arg0 = func_1515D914(arg0, arg5, (s32)arg6[0],
                        (s32)arg6[1], (s32)arg6[2], arg8, model,
                        *(s32 *)arg1, data, arg1 + 4, *(s32 *)(arg1 + 0x1C),
                        0, 8 | ((arg7 & 1) ? 2 : 0) | ((arg7 & 2) ? 0x10 : 0), 0);
                    break;
            }
        }
    }
    return arg0;
}

u8 func_151464B8(s16 *arg0) {
    s32 i = 0;
    s16 mask = 0;
    s32 bits;

    for (; i <= D_80082FA0; i++) {
        mask |= 1 << i;
    }
    bits = arg0[1] & mask;
    return (bits == 0) & 0xFF;
}
extern void func_15169040(s32 arg0, u8 arg1);

void func_15146508(struct127 *arg0, struct127 *arg1) {
    struct {
        void *field0;
        void *field4;
        u8 field8;
        u8 field9;
    } sp1C;

    sp1C.field0 = arg0;
    sp1C.field4 = arg1;
    sp1C.field8 = arg0->unique_id;
    sp1C.field9 = arg1->unique_id;
    func_15169040((s32) &sp1C, 0x2D);
}
s32 func_15031070(ActorAttachment *, struct127 *, s32 *, s32 *);
ActorAttachment *func_1503195C(struct127 *, s32, s32);
void func_15145EA4(const f32 **, f32 **, s32, s32);

s32 func_1514654C(struct127 *arg0, ActorAttachment *arg1, s32 arg2,
                   const f32 **arg3, f32 **arg4, s32 arg5) {
    f32 (*base)[4][4];
    s32 matrix;
    s32 i;
    s32 selected;
    s32 auxiliary;
    f32 transform[4][4];

    if ((arg0 == 0) || (arg1 == 0) ||
        ((base = (f32 (*)[4][4])arg0->jointMatrices) == 0)) {
        return 0;
    }
    if (arg1->model != 0) {
        if (arg1->model->matricesReady == 0) {
            return 0;
        }
        matrix = (s32)arg1->model->matrices[D_800BE9C0] + (arg2 << 6);
    } else if (arg1->parentId) {
        ActorAttachment *parent;

        parent = func_1503195C(arg0, arg1->parentId, 0);
        if (parent == 0) {
            return 0;
        }
        if (func_15031070(parent, arg0, &selected, &auxiliary) == 0) {
            return 0;
        }
        if (parent->model != 0) {
            matrix = (arg1->parentJoint << 6) + selected;
        } else {
            matrix = selected;
        }
    } else if (arg1->matrices != 0) {
        matrix = (s32)arg1->matrices + (D_800BE9C0 << 6);
    } else {
        func_15145EA4(arg3, arg4, (s32)base[arg1->joint], arg5);
        return 1;
    }
    if (matrix != 0) {
        func_151EFEB8(transform, matrix);
        for (i = 0; i < arg5; i++) {
            func_150A7960(transform, arg3[i][0], arg3[i][1], arg3[i][2],
                          arg4[i], arg4[i] + 1, arg4[i] + 2);
        }
    } else {
        return 0;
    }
    return 1;
}



s32 func_1514672C(struct17 *arg0) {
    f32 hi = D_800A56C4;
    {
        f32 x = fabsf(arg0->unk0);
        if ((hi < x) || (hi < fabsf(arg0->unk8)) || (hi < arg0->unk4) || (arg0->unk4 < D_800A56C8)) {
            return 0;
        }
        return 1;
    }
}
f32 func_150ADA68();                                /* extern */

void func_151467A4(f32 *arg0, f32 arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 *arg7) {

    *arg0 -= D_800BE9A4;
    if (*arg0 < 0.0f) {
        *arg0 = func_150ADA68() * arg1;
        if (func_150ADA20(arg0) & 3) {
            *arg2 = (func_150ADA68() * (arg4 - arg3)) + arg3;
        } else {
            *arg2 = (func_150ADA68() * (arg5 - arg4)) + arg4;
        }
    }
    *arg7 = (*arg2 - *arg7) * arg6 + *arg7;
}

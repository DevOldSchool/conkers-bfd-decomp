#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CBE20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game1CBE20TrackEntry {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Game1CBE20TrackEntry;

typedef struct Game1CBE20Owner {
    u8 pad0[0x30];
    s32 effect;
} Game1CBE20Owner;

typedef struct Game1CBE20Effect {
    u8 pad0[0x10];
    u32 flags;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s16 timer;
    u8 pad22[2];
    Game1CBE20Owner *owner;
    u8 field_28;
} Game1CBE20Effect;

void *func_1519E970(s16 timer, s32 owner, u8 arg2, s32 arg3, s32 arg4, u8 arg5, s32 group) {
    Game1CBE20Effect *temp_v0;

    temp_v0 = func_15167A68(0x26, group, 0x2C, 1, arg5, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->unk_18 = arg3;
    temp_v0->unk_1C = arg4;
    temp_v0->timer = timer;
    temp_v0->field_28 = arg2;
    temp_v0->owner = (Game1CBE20Owner *)owner;
    temp_v0->flags = 1;
    temp_v0->unk_14 = 0;
    return temp_v0;
}
void func_1519EA04(Game1CBE20Effect *arg0) {
    Game1CBE20Owner *owner;
    s32 expired;

    if (arg0->flags & 1) {
        expired = 0;
        arg0->timer = (s16)(arg0->timer - D_800BE9E4);
        if (arg0->timer < 0) {
            expired = 1;
        }
        if (expired != 0) {
            if (arg0->field_28 == 0) {
                owner = arg0->owner;
                owner->effect = 0;
            }
            func_1516972C(arg0);
        }
    }
}

typedef struct Game1CBE20ParticleConfig {
    s32 countBase;
    s32 countRange;
    Vec3i position;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
} Game1CBE20ParticleConfig;

void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);

void func_1519EA78(Vec3i *arg0, u16 arg1, f32 arg2, u8 arg3,
                   s32 group) {
    Game1CBE20ParticleConfig config;
    s32 local_arg1;
    f32 local_arg2;

    config.countBase = 0xA;
    config.countRange = 7;
    config.position = *arg0;
    config.speedBase = 10.0f;
    config.speedRange = 8.0f;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x35;
    config.pitchRange = 0x18;
    config.lifeBase = 0x32;
    config.lifeRange = 0x14;
    local_arg2 = arg2;
    config.gravityBase = -1.3240001f;
    config.gravityRange = 0.744f;
    config.sizeBase = 0.6f;
    config.sizeRange = 0.8f;
    config.spinRange = 26.182001f;
    local_arg1 = arg1;
    func_15152190(&config, &local_arg1, &local_arg2, 1, 0.0f, 0, arg3,
                  group);
}
void *func_10022EC0(void *, const void *, u32);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);

void func_1519EB8C(f32 *arg0, u16 arg1, s16 arg2, u8 arg3, s32 group) {
    struct {
        f32 *owner;
        f32 values[13];
        Vec3f copy38;
        Vec3f copy44;
        f32 field50;
        s32 field54;
        s16 field58;
        u16 field5A;
        u8 field5C;
        u8 pad5D[3];
        s32 field60;
        u8 bytes64[9];
        u8 pad6D;
        u8 field6E;
        u8 pad6F;
        s32 field70;
        u8 field74;
        u8 pad75;
        s16 field76;
        s16 field78;
        u8 pad7A[2];
        s32 field7C;
    } packet;
    ModelEffect *result;

    packet.owner = arg0;
    packet.values[0] = 1.0f;
    packet.values[1] = 1.0f;
    packet.values[2] = arg0[6] * 0.1f;
    packet.values[3] = arg0[7] * 0.1f;
    packet.values[4] = arg0[3];
    packet.values[5] = arg0[4];
    packet.values[6] = arg0[5];
    packet.values[7] = 1.0f;
    packet.values[8] = 1.0f;
    packet.values[9] = 1.0f;
    packet.values[10] = arg0[0];
    packet.values[11] = arg0[1];
    packet.values[12] = arg0[2];
    packet.copy38 = D_800A5480;
    packet.copy44 = D_800A5480;
    packet.field50 = 0.0f;
    packet.field54 = 0x980;
    packet.field58 = arg2;
    packet.field5A = arg1;
    packet.field5C = 0;
    packet.field60 = 0;
    packet.bytes64[0] = 0xFF;
    packet.bytes64[1] = 0x15;
    packet.bytes64[2] = 0;
    packet.bytes64[3] = 0;
    packet.bytes64[4] = 0;
    packet.bytes64[5] = 0;
    packet.bytes64[6] = 0;
    packet.bytes64[7] = 0;
    packet.bytes64[8] = 2;
    packet.field6E = 0;
    packet.field70 = 0;
    packet.field74 = 0;
    packet.field76 = 1;
    packet.field78 = 0xFF;
    packet.field7C = 0;
    result = func_1513264C(&packet.values[0], 3, 0xFF, 0, 4, arg3, group);
    if (result != 0) {
        func_10022EC0(result + 1, &packet.owner, 4);
    }
}

s32 func_1519ED24(void *arg0) {
    f32 scale;
    Game1CBE20TrackEntry *temp_v1;

    scale = 0.1f;
    temp_v1 = *(Game1CBE20TrackEntry **)((ModelEffect *)arg0 + 1);
    ((ModelEffect *)arg0)->unk_18 = (temp_v1->unk18 * scale);
    ((ModelEffect *)arg0)->unk_1C = (temp_v1->unk1C * scale);
    ((ModelEffect *)arg0)->rotation.x = temp_v1->unkC;
    ((ModelEffect *)arg0)->rotation.y = temp_v1->unk10;
    ((ModelEffect *)arg0)->rotation.z = temp_v1->unk14;
    ((ModelEffect *)arg0)->position.x = temp_v1->unk0;
    ((ModelEffect *)arg0)->position.y = temp_v1->unk4;
    ((ModelEffect *)arg0)->position.z = temp_v1->unk8;
    return 1;
}
typedef struct Game1CBE20SpawnPacket {
    s8 texture;
    s8 callbackSet;
    s16 modes;
    s16 timer;
    u8 pad6[2];
    s32 frame;
    s32 frameSpeed;
    u8 colour[4];
    f32 values[11];
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 field46;
    u8 field47;
    s32 visibility;
    u8 viewMask;
    u8 pad4D[3];
    s32 field50;
    s16 fadeTime;
    s16 fadeRate;
} Game1CBE20SpawnPacket;

void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void func_1519ED84(f32 *arg0, s32 texture, s16 timer, u8 arg3, s32 group) {
    Game1CBE20SpawnPacket packet;
    f32 *owner;
    BeamEffect *result;

    owner = arg0;
    packet.texture = texture;
    packet.callbackSet = 0;
    packet.modes = 0x3B03;
    packet.timer = timer;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.colour[0] = 0xFF;
    packet.colour[1] = 0xFF;
    packet.colour[2] = 0xFF;
    packet.colour[3] = 0xFF;
    packet.values[0] = arg0[6] * 10.0f;
    packet.values[1] = arg0[7] * 10.0f;
    packet.values[2] = arg0[0];
    packet.values[3] = arg0[1];
    packet.values[4] = arg0[2];
    packet.values[5] = arg0[3];
    packet.values[6] = arg0[4];
    packet.values[7] = arg0[5];
    packet.values[8] = 1.0f;
    packet.values[9] = 1.0f;
    packet.values[10] = 1.0f;
    packet.flags = 0x045C0081;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.field46 = 0;
    packet.field47 = 7;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.field50 = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    result = func_1513D2F0((s32)&packet, (s32)&D_800A4AA0, 0x27, 0, 0,
                          0x17, 0, 3, 0xFF, 4, arg3, group);
    if (result != 0) {
        func_10022EC0((u8 *)(result + 1), &owner, 4);
    }
}
s32 func_1519EF04(void *arg0) {
    Game1CBE20TrackEntry *temp_v1;

    temp_v1 = *(Game1CBE20TrackEntry **)((BeamEffect *)arg0 + 1);
    ((BeamEffect *)arg0)->width = (temp_v1->unk18 * 10.0f);
    ((BeamEffect *)arg0)->height = (temp_v1->unk1C * 10.0f);
    ((BeamEffect *)arg0)->unk_40.x = temp_v1->unkC;
    ((BeamEffect *)arg0)->unk_40.y = temp_v1->unk10;
    ((BeamEffect *)arg0)->unk_40.z = temp_v1->unk14;
    ((BeamEffect *)arg0)->position.x = temp_v1->unk0;
    ((BeamEffect *)arg0)->position.y = temp_v1->unk4;
    ((BeamEffect *)arg0)->position.z = temp_v1->unk8;
    return 1;
}

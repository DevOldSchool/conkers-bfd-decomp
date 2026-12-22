#ifndef CONKER_TYPES_H
#define CONKER_TYPES_H

/* Base types come from the pinned SDK (lib/ultralib), so SDK headers can be included. */
#include "../lib/ultralib/include/PR/ultratypes.h"
#include <PR/os_cont.h>
#include "game_vec.h"

/* PlacedObject holds display lists and vertices; IDO needs the F3DEX2 command set selected first. */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Shared structure layouts used by matched game C.
 * Keep private/partial structures in their owning source file; promote here
 * when cross-source use requires a common declaration (see
 * docs/decompilation-workflow.md).
 */

typedef struct struct108 struct108;
typedef struct struct127 struct127;
typedef struct struct216 struct216;
typedef struct struct255 struct255;

struct FLOAT {
    f32 unk0;
};

struct UBYTES4 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
};

typedef struct {
    u8  unk0;
    u8  unk1;   // used
    u8  unk2;
    u8  unk3;
    u8  unk4;
    u8  unk5;
    u8  unk6;
    u8  unk7;
    s32 unk8;
    s16 unkC;
    u8  unkE;
    u8  unkF;
    s16 unk10;
    u8  unk12;  // used
    u8  unk13;
    u8  unk14;
    u8  pad15[0x3];
    u8  unk18;  // used
    u8  unk19;  // used
    u8  pad1A[0x2];
    s16 unk1C;
    u8  pad1E[0xA];
    u8  unk28;
    u8  unk29[0x3];
    s32 unk2C;
    s32 unk30;
    u8  pad34[0x6];
    u8  unk3A;
    u8  pad3B[0x2];
    u8  unk3D;
} struct102;

typedef struct {
    u8  pad0[0x8];
    s16 unk8;
    u8  padA[0x2];
    u8  unkC;
    u8  padD;
    u16 unkE;
    u8  pad10[0x2];
    s16 unk12;
    u8  unk14;
    u8  pad15;
    u8  unk16;
    u8  pad17[0xD];
    s16 unk24;
    u8  unk26;
    u8  unk27;
    f32 unk28;  // x position
    f32 unk2C;  // z position
    s8  unk30;
    u8  unk31;
    u8  pad32[0x4];
    u8  unk36;
    u8  pad37;
    s32 unk38;
    u8  pad3C[0x8];
    s8  unk44;
    u8  pad45[0x5];
    /* 0x4A */ s8  chased; //unk4A;
    /* 0x4B */ s8  chasing; //unk4B;
    u16 unk4C;
    u8  unk4E;
    u8  pad4F[0x3];
    u8  unk52;
    u8  pad53;
    s8  unk54;
    s8  unk55;
    u8  pad56;
    u8  unk57;
    u8  unk58;   // used
    u8  unk59;   // used
    u8  pad5A[0xC];
    s16 unk66;
    u8  pad68[0x3];
    u8  unk6B;
    s16 unk_6C;
    s16 unk_6E;
    s16 unk_70;
    u8  pad72[0x2];
    u8  unk_74;
    u8  unk75;
    u8  pad76[0x2];
    u8  unk78;
    u8  pad79[0x4];
    /* 0x7D */  u8  matrix_physics; //unk7D;
    u8  pad7E[0x2];
    s16 unk80;
    s16 unk82;
    u8  unk84;
    s8  unk85;
    s8  unk86;
    u8  pad87;
    u16 unk88;
    u16 unk8A;  // used
    u16 unk8C;  // used
    s8  unk8E;  // used
    s8  unk8F;  // used
    s8  unk90;
    s8  unk91;
    s8  unk92;
    s8  unk93;
    u8  unk94;
    u8  unk95;  // used
    u8  pad96;
    u8  unk97;
    u8  pad98[0x10];
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ u8  unkAC;
    /* 0xAD */ u8  unkAD;
    u8  padAE[0x2E];
    f32 unk_DC[3];  // position
    f32 unk_E8[3];  // direction
    u8  padF4[0x20];
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8  unk11A;
    u8  unk_11B;  // group
    u8  pad11C[0x4];
    u8  unk120;
    u8  unk121;
    u8  unk122;
    u8  unk123;
    s16 unk124;
    u16 pad126;
    u8  unk128;
    s8  unk129;
    s8  unk12A;
    u8  unk_12B;
    u16 unk_12C;
    u8  pad12E[0x2];
    Vec3f unk_130;
    Vec3f unk_13C;
    Vec3f unk_148;
    u8  pad154[0xC];
    Vec3f unk_160;
    f32 unk_16C;
    f32 unk_170;
    f32 unk_174;
    f32 unk_178;
    f32 unk_17C;
    f32 unk_180;
    f32 unk_184;
    f32 unk_188;
    f32 unk_18C;
    s32 unk_190;
    u8  unk_194;
    u8  unk195;
    u8  pad196;
    u8  unk197;
    u8  unk198;
    u8  pad199;
    /* 0x19a */ u8  grenade_count;
    u8  unk19B;
    u16 unk_19C;
    u16 unk19E;
    u16 unk1A0;
    u8  pad1A2[0x4];
    u16 unk_1A6;
    u8  pad1A8;
    u8  unk1A9;
    s16 unk1AA;
    u8  unk_1AC;
    u8  pad1AD[0x2];
    s8  unk_1AF;
    s8  unk_1B0;
    u8  pad1B1[0x2];
    u8  unk_1B3;
    u8  pad1B4[0x4];
    f32 unk_1B8;
    f32 unk_1BC;
} struct126;

/*
 * One spawn record, 48 bytes. D_800D20FC holds D_800D2100 of them: five for the players, then bank 0E's list of
 * the current scene. func_15082A44 builds an actor from one and keeps its address in struct127.unk144.
 * Evidence: docs/evidence/data-layout/us_spawn_records.md
 */
typedef struct SpawnRecord {
    u16 spawnFlags;
    u8  inactive;
    u8  interactionState;
    u8  kind;  // the actor's id
    u8  unk_5;
    s16 x;
    s16 y;
    s16 z;
    u8  heading;
    u8  unk_D;
    u8  unk_E;
    u8  unk_F;
    u8  unk_10;
    u8  unk_11;
    u8  unk_12;
    u8  unk_13;
    s16 unk_14;
    u8  unk_16[0x2];
    s32 flags;  // the actor's unkF8
    u8  unk_1C;
    u8  unk_1D;
    u8  unk_1E[0x2];
    f32 xzScale;
    f32 yScale;
    u8  id;  // the actor's unique_id
    u8  unk_29;
    u16 unk_2A;  // radius
    u16 unk_2C;
    u8  unk_2E;
    u8  unk_2F;
} SpawnRecord;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} struct17;

typedef struct {
    u8  pad0[0x4];
    u16 unk4;
    u8  pad6[0x2];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8  pad14[0x4];
    f32 unk18;
    u8  pad1C[0x1D];
    s8  unk_39;
    s16 unk_3A;
    s16 unk_3C;
    u8  pad3E[0x7];
    u8  unk_45;
    u8  pad46[0x1CF];
    u8  unk_215;
    u8  pad216[0x1CA];
} struct197; // size: 0x3E0

struct struct216 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
};

typedef struct {
    u8  pad0[0x5];
    u8  unk5;
    u8  unk6;
    u8  unk7;
    u8  pad8;
    u8  unk9;
    u8  padA[0x4];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8  unk16[0x19];
    u8  unk2F;
} struct226;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    s16 unk10;
    u8  pad12[0x12];
    u8  unk24;
} struct227;

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
} struct254;

struct struct255 {
    u8 pad0[0x240];
    struct254 *unk240;
};

struct struct127 {
    /* 0x00 */  s32 interaction_state;
    /* 0x04 */  u8  id; // bank-01 model index; not an actor-instance ID
    u8  unk5;  // kind
    /* 0x6 */ u8  animationModel;  // bank 02 index of the model whose animations this actor uses
    /* 0x7 */ u8  opacity;  // 0 to 255; at 0 the actor is not drawn
    /* 0x8 */ u8  targetOpacity;  // value opacity moves to
    /* 0x9 */ u8  opacityStep;  // change of opacity per update
    /* 0xA */ u8  fadeMode;  // 0 when no fade runs; 5 and 6 remove the actor at the end; a lower request cannot replace a higher one
    u8  unkB;
    u8  unkC;
    u8  unkD;
    union {
      s16 h;
      u8  ub[2];
    } unkE;
    /* 0x10 */ u16 drawDistance;  // in a view farther away than this the actor fades out; 0 for no limit
    u16 unk12;
    /* 0x14 */  f32 x_position;
    /* 0x18 */  f32 y_position;
    /* 0x1C */  f32 z_position;
    /* 0x20 */  f32 y_velocity;
    /* 0x24 */  f32 gravity;
    /* 0x28 */ f32 heightAboveGround;  // y_position less the ground height, 0 on the ground; some code sets a fixed value
    /* 0x2C */  f32 old_x_position;
    /* 0x30 */  f32 old_y_position;
    /* 0x34 */  f32 old_z_position;
    /* 0x38 */ s16 removeBelowY;  // an actor at or below this height is removed; a player goes to func_1507D4F8 instead; -10000 by default
    /* 0x3A */ s8  hopVelocity;  // y_velocity given while the actor is on the ground, 0 for none; if bit 0 or 1 is set, only on updates whose count has the set bits clear
    /* 0x3B */  u8  unique_id;
    /* 0x3C */  f32 xz_velocity;
    /* 0x40 */ f32 yaw;  // degrees about y, for the model matrix; usually facingAngle plus a quarter turn, for thrown objects moveAngle plus a quarter turn
    f32 unk44;
    /* 0x48 */ f32 timeScale;  // factor on the actor's time step and animation speed, 1.0 by default
    /* 0x4C */  f32 animation_speed;
    u32 pad50;
    f32 unk_54;
    u32 pad58;
    /* 0x5C */ u32 parentJoint;  // joint matrix of the parent that this actor follows
    /* 0x60 */ s16 spriteFrame;  // texture frame of a sprite actor, 8.8 fixed point
    /* 0x62 */ s16 spriteFrameStep;  // added to spriteFrame each update
    /* 0x64 */ s8  animationLoopTicks;  // an animation event takes the ticks of the update off it and, while it is not negative, jumps back in the animation
    /* 0x65 */ u8  parentIndexPlusOne;  // index + 1 of the actor this one is attached to, 0 if none
    u8  unk_66;  // flags
    u8  pad67;
    /* 0x68 */ u8  textureIndex[2];  // entries of the model's texture table bound to segments 10 and 11
    u8  pad6A[0x2];
    /* 0x6C */ u8  blinkCode[2];  // per eye channel: below 10 a blink step, else a texture index + 10
    /* 0x6E */ s8  blinkTimer;  // counted down; the blink controls change at 0
    /* 0x6F */ u8  expression;  // index of the current expression record
    /* 0x70 */ u8  defaultExpression;  // expression restored when the timer of the current one ends
    u8  pad71[0x3];
    /* 0x74 */ u8  hiddenViews;  // bits 0 to 3: not drawn in that view; bit 7 is set while the actor's detached parts are in use
    s8  pad75;
    /* 0x76 */ u16 moveAngle;  // direction of xz_velocity, 65536 per turn: 0 is +x, 0x4000 is -z
    /* 0x78 */ u16 targetAngle;  // angle that moveAngle and facingAngle turn towards, same units
    /* 0x7A */ u16 facingAngle;  // direction the model faces, same units as moveAngle
    u16 unk7C;
    u8  unk7E;
    /* 0x7F */ u8  groundedUpdates;  // updates spent on the ground; for a player up to 250, 0 again above 20 units, and some landings set 10; a thrown object is removed at 31
    u8  unk80;  // counter
    u8  unk81;  // counter
    /* 0x82 */ u8  homingHalfAngle;  // a homing actor turns only while its target is within this angle of moveAngle, 256 per turn
    u8  unk83;  // used
    /* 0x84 */ union {
        u16 uh;
        u8  ub[2];
    }   animationId;  // index in the animation table of the model; 0xFFFF for none, or to force a restart
    u8  unk86;
    u8  unk87;
    u8  unk88;
    /* 0x89 */  u8  disable_run;   // slowdown?
    /* 0x8A */  u8  disable_jump; // unk8A;
    u16 unk8C;  // used
    u16 unk8E;  // used
    s16 unk90;
    u16 unk92;
    /* 0x94 */ s32 hiddenParts;  // one bit per primary part of the model
    u32 pad98;
    /* 0x9C */ s32 hiddenJoints;  // one bit per joint; the 3x3 part of its matrix is set to 0
    void *unk_A0;
    u8  unk_A4;
    u8  unk_A5;
    u8  unk_A6;
    u8  unk_A7;
    u8  unkA8;
    u8  unkA9;
    u8  unkAA;
    u8  unkAB;
    u8  unk_AC;
    /* 0xAD */  u8  in_water;
    u8  unkAE;
    u8  padAF;
    s8  unkB0;
    u8  padB1;
    u16 unkB2;  // (oxygen?)
    f32 unk_B4;  // animation time
    f32 unkB8;  // used; pitch
    f32 unk_BC;
    /* 0xC0 */  f32 target_speed;
    f32 unkC4;  // roll
    f32 unk_C8;
    s16 unkCC;
    s16 unkCE;
    u8  unkD0;
    s8  padD1;
    s16 unkD2;  // used; horizontal hit extent
    s16 unkD4;  // used; vertical hit extent
    s16 unkD6;  // used; hit centre above y_position
    s16 unkD8;
    s16 unkDA;
    f32 unkDC;    // used
    f32 unkE0;    // used
    s16 unkE4;  // used; collision radius
    s16 unkE6;  // used; collision height
    s16 unkE8;  // used; collision offset from y_position
    u16 unkEA;
    f32 unkEC;
    f32 unkF0;
    s32 unkF4;
    s32 unkF8;  // flags
    s32 unkFC;
    u8  unk100;  // used; flags
    u8  unk101;  // flags
    u8  unk102;
    u8  unk103;
    /* 0x104 */ u8  stunned; //unk104;
    u8  unk105;
    u8  unk106;
    u8  unk107;
    u8  unk_108;
    u8  unk109;
    u8  unk_10A;
    u8  unk10B;
    s16 unk10C;
    u8  unk10E;
    u8  unk10F;
    u8  unk_110;
    u8  pad111;
    u16 unk_112;
    f32 unk114;
    f32 unk118;  // surface height, -10000 if none
    f32 unk11C;
    s16 unk120;
    u8  unk122;
    u8  unk123;
    u8  unk124;  // owner
    /* 0x125 */ u8  immune; // used
    u8  unk_126;
    u8  unk127;  // player slot, 0xFF if none
    u8  unk_128;  // team
    u8  pad129[0x3];
    u32 pad12C;
    u32 pad130;
    s8  unk_134;
    s8  unk_135;
    u8  unk_136;
    u8  unk137;
    u8  unk138;
    u8  unk_139;
    u8  unk_13A;
    u8  unk_13B;
    u8  unk13C; // used
    u8  unk13D;
    u8  unk13E;
    u8  unk13F;  // used; own index in the actor table
    u8  unk140;
    u8  pad141[0x3];
    SpawnRecord *unk144; // used
    f32 unk148;
    /* 0x14C */ f32 xz_scale;
    /* 0x150 */ f32 y_scale;
    f32 unk154;
    f32 unk158;
    f32 unk15C;
    u16 unk_160;
    u8  unk_162;
    u8  pad163;
    f32 unk164;  // x tilt
    f32 unk168;  // z tilt
    f32 unk16C;
    f32 unk170;
    f32 unk_174;
    f32 unk_178;
    f32 unk_17C;  // ceiling height
    f32 unk180;  // ground height
    u32 unk184;
    void *unk_188;  // surface
    f32 unk18C; // used
    u32 pad190;
    u8  pad194;
    u8  unk195;
    u8  pad196;
    u8  unk197;
    u8  unk198;
    u8  pad199;
    u8  pad19A;
    u8  pad19B;
    u8  pad19C[0x2];
    u16 unk_19E;  // triangle index
    u16 unk_1A0;
    u16 unk_1A2;
    s16 unk_1A4;
    s16 unk1A6;
    s16 unk_1A8;
    s16 unk_1AA;
    s16 unk_1AC;
    s16 unk_1AE;
    s16 unk_1B0;
    s16 unk_1B2;
    s16 unk_1B4;
    s16 unk_1B6;
    s8  unk_1B8[3];
    u8  pad1BB;
    u32 pad1BC;
    u32 pad1C0;
    s32 unk_1C4;
    /* 0x1C8 */ u8  representationIndex;  // last applied entry of representationModels; 0 at spawn
    /* 0x1C9 */ u8  representationOverride;  // 0 for automatic, else entry + 1; 0xFF asks for a reset
    /* 0x1CA */ u8  health;
    u8  unk1CB;
    f32 unk1CC;
    s8  unk1D0;
    s8  unk1D1;
    u16 pad1D2;
    struct255 *unk1D4;  // joint matrices
    u32 pad1D8;
    u8  pad1DC;
    u8  unk_1DD[3];
    u8  unk_1E0[3];
    u8  pad1E3;
    u8  unk1E4;
    u8  unk1E5;
    u8  unk1E6;
    u8  unk1E7;
    u8  unk1E8;
    u8  pad1E9;
    u16 unk1EA;
    u16 unk1EC;
    u8  pad1EE[0x2];
    u32 pad1F0;
    f32 unk1F4;
    f32 unk_1F8;
    u8  unk1FC;  // animation flags
    u8  unk1FD;
    u8  pad1FE;
    u8  unk1FF;
    s8  unk200;
    s8  unk_201;
    u8  pad202[0x2];
    s16 unk204;
    u8  unk_206;
    u8  pad207;
    s8  unk_208;
    u8  pad209;
    u8  unk_20A;
    u8  unk_20B[4];
    u8  unk20F;
    u8  unk_210;
    u8  unk211;
    u8  unk212[0x2];
    s16 unk214;
    s16 unk_216;
    struct216 *unk218; // struct216 is 5 bytes long
    u16 unk21C;
    u8  unk21E;
    u8  unk21F;
    u8  unk220;
    s8  unk221;
    u8  unk222;
    u8  unk223;  // mode
    s16 unk224;
    u8  unk226;  // tilt scale; for path flyers the height-tracking width (0 off, 0xFF falls)
    u8  pad227;
    u8  unk228;
    u8  unk229;
    u8  unk_22A;
    s8  unk22B;
    u16 unk22C;  // flags
    u16 unk22E;
    u8  pad230;
    u8  unk231;
    u8  unk232; // used
    u8  unk233;
    u8  unk234;
    u8  unk235;
    u8  unk236;
    u8  unk237;
    u8  unk238;
    u8  unk239; // used
    u8  unk23A;
    u8  unk23B;
    u8  unk_23C;
    u8  unk23D;
    u8  unk23E;
    u8  unk23F;
    u8  unk240;
    u8  unk241;
    u8  unk242;
    u8  pad243;
    u16 unk244;  // animation id
    u8  unk246;  // animation rate: flags and high bits
    u8  unk247;
    u8  unk248;
    u8  unk249;  // animation rate: low byte
    u8  unk24A;
    u8  pad24B;
    u8  unk24C;
    u8  unk24D;
    u8  unk24E;
    u8  unk24F;
    u8  unk250;
    u8  unk251;
    u8  unk252;
    u8  unk253;
    u8  unk254;
    u8  unk255;
    u8  unk256;
    u8  unk257;
    u8  unk258;
    u8  pad259;
    u8  unk_25A;
    u8  unk_25B;
    s32 unk25C;
    void *unk_260;
    u8  pad264[0xC];
    f32 unk_270;
    u8  unk274;
    u8  unk_275;
    u8  unk276;  // look mode
    u8  pad277;
    u16 unk278;  // look state; kind of a spawned object
    s16 unk27A[4];  // look offsets, used as texture tile origins
    u16 unk282;  // look timer; countdown of a spawned object
    s8  unk284;  // 0x284-0x287: look offset steps
    s8  unk285;
    s8  unk286;
    s8  unk287;
    /* 0x288 */ u8  unk288;
    u8  pad289[0x3];
    /* 0x28C */ void *unk_28C[7][2]; // vertex buffers, one per frame, for each entry of representationModels
    /* 0x2C4 */ u8  *representationModels;  // model ids
    /* 0x2C8 */ u8  automaticRepresentationCount;  // entries the distance to the view can select
    /* 0x2C9 */ u8  representationCount;  // all entries
    s8  unk2CA;
    s8  unk2CB;
    s32 unk2CC;  // sound id
    struct197 *unk2D0;  // animation
    u8  *unk_2D4;  // effect
    f32 unk_2D8[3];
    union {
        s32 w;
        s16 h[2];
    }   unk2E4;
    s32 unk2E8;
    s32 unk2EC;
    u8  pad2F0[0x4];
    void *unk_2F4;      // attached effects (func_1514EC1C adds, func_1514ECE0 finds); game_83300.c reads the head's first floats as a position
    u16 unk2F8;  // animation flags; wait animation?
    u8  unk2FA;  // visible
    u8  unk2FB;
    u8  unk_2FC;
    u8  unk_2FD;
    u8  pad2FE;
    u8  unk2FF;
    u8  unk300;
    u8  unk301[0x3];  // [0] and [1]: lighting
    void *unk_304[4];  // lights
    void *unk_314;  // light data
    /* 0x318 */ struct108 *camera;
    struct126 *unk31C; // used (is this actually 127?)
    u8  pad320[0x4];
    void *unk_324;
    s8  unk_328;  // team + 1, 0 if none
    u8  pad329[0x3];
};

/* Blend of a view between two camera set-ups, part of struct108. */
typedef struct CameraBlend {
    u16 unk_0;  // 0 when no blend runs
    Vec3f unk_4;
    Vec3f unk_10;
    f32 unk_1C;
    f32 unk_20;
    u8  pad24[0x4];
    f32 unk_28;
    f32 unk_2C;
    u8  pad30[0x4];
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    u16 unk_40;
} CameraBlend;

/* Camera of one view; func_15005290 allocates one per view behind D_800DBFF0. */
struct struct108 {
    /* 0x000 */ u16 unk0;
    /* 0x002 */ u16 unk2[21];  // saved copies of unk0, one per slot; func_15123934 fills a slot and func_151239CC restores it
    /* 0x02C */ s32 unk2C;  // mode, one bit each
    /* 0x030 */ s32 unk30[21];
    /* 0x084 */ s32 unk84;  // flags
    /* 0x088 */ s32 unk88[21];
    /* 0x0DC */ s32 unkDC;
    /* 0x0E0 */ s32 unkE0[21];
    /* 0x134 */ s32 unk134;
    /* 0x138 */ s32 unk138[21];
    /* 0x18C */ f32 unk18C;
    /* 0x190 */ f32 unk190;
    /* 0x194 */ f32 unk194;
    /* 0x198 */ f32 unk198;
    /* 0x19C */ f32 unk19C;
    /* 0x1A0 */ f32 unk1A0;
    /* 0x1A4 */ f32 unk1A4;  // value unk19C moves towards
    /* 0x1A8 */ f32 unk1A8;  // value unk1A0 moves towards
    /* 0x1AC */ u8  pad1AC[0x8];
    /* 0x1B4 */ s16 unk1B4;
    /* 0x1B6 */ s16 unk1B6[21];
    /* 0x1E0 */ s16 unk1E0;
    /* 0x1E2 */ s16 unk1E2[21];
    /* 0x20C */ s16 unk20C[21];  // slot in use
    /* 0x236 */ u8  pad236[0x2];
    /* 0x238 */ s32 unk238;
    /* 0x23C */ u8  unk23C;  // no blending while set; counts down
    /* 0x23D */ u8  unk23D;  // index of this view
    /* 0x23E */ u8  unk23E;  // mode of the actor's extension, its unk78
    /* 0x23F */ u8  unk23F;
    /* 0x240 */ s32 unk240;
    /* 0x244 */ s16 unk244;  // index of a second actor, 0 if none
    /* 0x246 */ u8  pad246[0x2];
    /* 0x248 */ struct127 *unk248;  // that actor
    /* 0x24C */ f32 unk24C;
    /* 0x250 */ f32 unk250;
    /* 0x254 */ u8  pad254[0x4];
    /* 0x258 */ f32 unk_258;
    /* 0x25C */ f32 unk_25C;
    /* 0x260 */ u8  pad260[0x4];
    /* 0x264 */ f32 unk_264;
    /* 0x268 */ u8  pad268[0x4];
    /* 0x26C */ f32 unk26C;
    /* 0x270 */ u8  pad270[0x2];
    /* 0x272 */ s16 unk272;
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ u8  pad276[0x2];
    /* 0x278 */ f32 unk_278;
    /* 0x27C */ Vec3f unk_27C;
    /* 0x288 */ Vec3f unk_288;
    /* 0x294 */ u8  pad294[0x4];
    /* 0x298 */ s16 unk298;
    /* 0x29A */ u8  pad29A[0x2];
    /* 0x29C */ f32 unk_29C;
    /* 0x2A0 */ f32 unk_2A0;
    /* 0x2A4 */ Vec3f unk2A4;  // target
    /* 0x2B0 */ Vec3f unk2B0;  // position of the actor
    /* 0x2BC */ Vec3f unk2BC;  // point looked at
    /* 0x2C8 */ Vec3f unk2C8;  // previous unk2BC
    /* 0x2D4 */ u8  pad2D4[0xC];
    /* 0x2E0 */ Vec3f unk2E0;  // saved unk2BC
    /* 0x2EC */ Vec3f unk2EC;  // saved position
    /* 0x2F8 */ Vec3f position;
    /* 0x304 */ Vec3f unk304;  // previous position
    /* 0x310 */ u8  pad310[0x34];
    /* 0x344 */ f32 unk_344;
    /* 0x348 */ f32 unk348;
    /* 0x34C */ f32 unk34C;
    /* 0x350 */ u8  pad350[0x4];
    /* 0x354 */ f32 unk354;
    /* 0x358 */ f32 unk358;  // previous unk35C
    /* 0x35C */ f32 unk35C;  // floor
    /* 0x360 */ f32 unk_360;
    /* 0x364 */ f32 unk364;
    /* 0x368 */ s16 unk368;
    /* 0x36A */ u16 unk36A;  // buttons newly pressed
    /* 0x36C */ OSContPad *unk36C;  // controls
    /* 0x370 */ f32 unk_370;  // distance
    /* 0x374 */ f32 unk374;
    /* 0x378 */ u8  pad378[0x4];
    /* 0x37C */ f32 unk37C;  // yaw, degrees
    /* 0x380 */ f32 unk380;  // yaw less unk5E8
    /* 0x384 */ f32 unk384;
    /* 0x388 */ f32 unk388;  // pitch, degrees
    /* 0x38C */ f32 unk38C;
    /* 0x390 */ f32 unk390;
    /* 0x394 */ u8  pad394[0x4];
    /* 0x398 */ f32 unk398;  // unk388 in radians
    /* 0x39C */ f32 unk39C;  // unk37C in radians
    /* 0x3A0 */ f32 unk3A0;  // unk380 in radians
    /* 0x3A4 */ f32 unk_3A4;
    /* 0x3A8 */ f32 unk3A8;
    /* 0x3AC */ u8  pad3AC[0x8];
    /* 0x3B4 */ f32 unk_3B4;
    /* 0x3B8 */ f32 unk_3B8;
    /* 0x3BC */ u8  pad3BC[0x4];
    /* 0x3C0 */ Vec3f unk_3C0;
    /* 0x3CC */ s16 unk3CC;
    /* 0x3CE */ u8  pad3CE[0x2];
    /* 0x3D0 */ struct127 *unk3D0;  // actor followed
    /* 0x3D4 */ struct126 *unk3D4;  // extension of that actor
    /* 0x3D8 */ u8  pad3D8[0x4];
    /* 0x3DC */ f32 unk_3DC;
    /* 0x3E0 */ f32 unk3E0;
    /* 0x3E4 */ u8  pad3E4[0x4];
    /* 0x3E8 */ u8  unk3E8;
    /* 0x3E9 */ u8  pad3E9[0x3];
    /* 0x3EC */ f32 unk_3EC;
    /* 0x3F0 */ s16 unk_3F0;
    /* 0x3F2 */ u8  pad3F2[0x2];
    /* 0x3F4 */ f32 unk3F4;
    /* 0x3F8 */ f32 unk3F8;
    /* 0x3FC */ Vec3f unk_3FC;
    /* 0x408 */ u8  pad408[0x1C4];
    /* 0x5CC */ f32 unk5CC;
    /* 0x5D0 */ f32 unk_5D0;
    /* 0x5D4 */ f32 unk5D4;
    /* 0x5D8 */ f32 unk5D8;
    /* 0x5DC */ f32 unk_5DC;
    /* 0x5E0 */ u8  pad5E0[0x8];
    /* 0x5E8 */ f32 unk5E8;
    /* 0x5EC */ f32 unk_5EC;  // roll, degrees
    /* 0x5F0 */ s32 unk5F0;  // flags
    /* 0x5F4 */ u8  pad5F4[0x4];
    /* 0x5F8 */ s16 unk_5F8;
    /* 0x5FA */ s16 unk5FA;
    /* 0x5FC */ s16 unk5FC;
    /* 0x5FE */ s16 unk5FE;
    /* 0x600 */ u8  unk_600;
    /* 0x601 */ u8  pad601[0x3];
    /* 0x604 */ f32 unk_604;
    /* 0x608 */ u8  pad608[0x4];
    /* 0x60C */ f32 unk_60C;
    /* 0x610 */ f32 unk_610;
    /* 0x614 */ Vec3f *unk_614;
    /* 0x618 */ Vec3f unk618;
    /* 0x624 */ u8  pad624[0x4];
    /* 0x628 */ s32 unk_628;
    /* 0x62C */ f32 unk_62C;
    /* 0x630 */ u8  pad630[0x10];
    /* 0x640 */ s32 unk_640;
    /* 0x644 */ s32 unk_644;
    /* 0x648 */ s32 unk_648;
    /* 0x64C */ u8  pad64C[0x10];
    /* 0x65C */ f32 unk_65C;
    /* 0x660 */ f32 unk_660;
    /* 0x664 */ f32 unk664;
    /* 0x668 */ f32 unk668;
    /* 0x66C */ f32 unk66C;
    /* 0x670 */ f32 unk670;
    /* 0x674 */ f32 unk674;  // value unk670 moves towards
    /* 0x678 */ f32 unk_678;
    /* 0x67C */ f32 unk67C;
    /* 0x680 */ u8  pad680[0x18];
    /* 0x698 */ s32 unk698;
    /* 0x69C */ u8  pad69C[0x14];
    /* 0x6B0 */ s32 unk6B0;
    /* 0x6B4 */ u8  pad6B4[0x14];
    /* 0x6C8 */ s32 unk6C8;
    /* 0x6CC */ s16 unk_6CC;
    /* 0x6CE */ u8  pad6CE[0x22];
    /* 0x6F0 */ f32 unk_6F0;
    /* 0x6F4 */ f32 unk_6F4;
    /* 0x6F8 */ f32 unk_6F8;
    /* 0x6FC */ u32 unk6FC;
    /* 0x700 */ s16 unk_700;
    /* 0x702 */ u8  pad702[0x2];
    /* 0x704 */ u32 unk_704;
    /* 0x708 */ u8  pad708[0x4];
    /* 0x70C */ s16 unk70C;
    /* 0x70E */ s16 unk70E;
    /* 0x710 */ s16 unk710;
    /* 0x712 */ s16 unk712;
    /* 0x714 */ s16 unk_714;
    /* 0x716 */ s16 unk_716;
    /* 0x718 */ u32 unk_718;
    /* 0x71C */ u32 unk_71C;
    /* 0x720 */ f32 unk720;
    /* 0x724 */ f32 unk724;
    /* 0x728 */ f32 unk728;
    /* 0x72C */ f32 unk72C;
    /* 0x730 */ s16 unk_730;
    /* 0x732 */ u8  pad732[0x2];
    /* 0x734 */ s32 unk_734;
    /* 0x738 */ s32 unk_738;
    /* 0x73C */ s16 unk73C;
    /* 0x73E */ u8  pad73E[0xE];
    /* 0x74C */ f32 unk_74C;
    /* 0x750 */ u8  pad750[0x4];
    /* 0x754 */ f32 unk_754;
    /* 0x758 */ u8  pad758[0x8];
    /* 0x760 */ f32 unk_760;  // yaw while bit 0x100 of unk2C is set
    /* 0x764 */ u8  pad764[0x10];
    /* 0x774 */ f32 unk_774;
    /* 0x778 */ u8  pad778[0x4];
    /* 0x77C */ f32 unk_77C;
    /* 0x780 */ f32 unk780;
    /* 0x784 */ f32 unk_784;
    /* 0x788 */ u8  pad788[0x4];
    /* 0x78C */ u8  unk_78C;
    /* 0x78D */ u8  pad78D[0x3];
    /* 0x790 */ f32 unk_790;
    /* 0x794 */ f32 unk_794;
    /* 0x798 */ f32 unk_798;
    /* 0x79C */ f32 unk_79C;
    /* 0x7A0 */ f32 unk_7A0;
    /* 0x7A4 */ u8  pad7A4[0xC];
    /* 0x7B0 */ f32 unk_7B0;
    /* 0x7B4 */ f32 unk7B4;  // time step
    /* 0x7B8 */ s32 unk7B8;
    /* 0x7BC */ f32 unk7BC;
    /* 0x7C0 */ f32 unk_7C0;
    /* 0x7C4 */ u8  pad7C4[0x4];
    /* 0x7C8 */ f32 unk7C8;
    /* 0x7CC */ s32 unk7CC;  // timer
    /* 0x7D0 */ f32 unk_7D0;
    /* 0x7D4 */ f32 unk_7D4;
    /* 0x7D8 */ f32 unk_7D8;
    /* 0x7DC */ f32 unk_7DC;
    /* 0x7E0 */ f32 unk_7E0;
    /* 0x7E4 */ u8  unk7E4;
    /* 0x7E5 */ u8  pad7E5;
    /* 0x7E6 */ u16 unk7E6;
    /* 0x7E8 */ f32 unk7E8;
    /* 0x7EC */ u8  pad7EC[0x8];
    /* 0x7F4 */ CameraBlend unk7F4;
    /* 0x838 */ f32 unk_838;
    /* 0x83C */ f32 unk_83C;
    /* 0x840 */ s16 unk_840;
    /* 0x842 */ u8  pad842[0x2];
    /* 0x844 */ f32 unk_844;
    /* 0x848 */ u8  unk_848;
    /* 0x849 */ u8  pad849;
    /* 0x84A */ s16 unk_84A;
    /* 0x84C */ u8  unk_84C;
    /* 0x84D */ u8  unk_84D;
    /* 0x84E */ u8  unk_84E;
    /* 0x84F */ u8  unk_84F;
    /* 0x850 */ s32 unk_850;
    /* 0x854 */ f32 unk_854;
    /* 0x858 */ f32 unk_858;
    /* 0x85C */ f32 unk_85C;
    /* 0x860 */ f32 unk_860;
    /* 0x864 */ f32 unk_864;
    /* 0x868 */ f32 unk_868;
    /* 0x86C */ f32 unk86C;
    /* 0x870 */ u8  unk870;  // 0 to 3, switched on in func_1512DEA4
    /* 0x871 */ u8  pad871[0x3];
    /* 0x874 */ f32 unk874;
    /* 0x878 */ f32 unk878;
    /* 0x87C */ f32 unk87C;
    /* 0x880 */ u8  pad880[0x18];
    /* 0x898 */ f32 unk_898;
    /* 0x89C */ f32 unk_89C;
    /* 0x8A0 */ u8  pad8A0[0x14];
    /* 0x8B4 */ f32 unk_8B4;
    /* 0x8B8 */ u8  unk_8B8;
    /* 0x8B9 */ u8  unk_8B9;
    /* 0x8BA */ u16 unk_8BA;
    /* 0x8BC */ u16 *unk8BC;  // buffer of this view, D_800BE2B0
    /* 0x8C0 */ u8  pad8C0[0x4];
    /* 0x8C4 */ f32 unk_8C4;
    /* 0x8C8 */ f32 unk_8C8;
    /* 0x8CC */ f32 unk_8CC;
    /* 0x8D0 */ s32 unk_8D0;
    /* 0x8D4 */ f32 unk_8D4;
    /* 0x8D8 */ f32 unk_8D8;
    /* 0x8DC */ f32 unk_8DC;
    /* 0x8E0 */ f32 unk_8E0;
    /* 0x8E4 */ u8  unk_8E4;
    /* 0x8E5 */ u8  pad8E5[0x3];
    /* 0x8E8 */ s32 unk_8E8;
    /* 0x8EC */ u8  unk_8EC;
    /* 0x8ED */ u8  unk8ED;
    /* 0x8EE */ u8  pad8EE[0x2];
    /* 0x8F0 */ f32 unk_8F0;
    /* 0x8F4 */ f32 unk_8F4;
    /* 0x8F8 */ f32 unk_8F8;
    /* 0x8FC */ f32 unk_8FC;
    /* 0x900 */ f32 unk_900;
    /* 0x904 */ f32 unk_904;
    /* 0x908 */ f32 unk_908;
    /* 0x90C */ f32 unk_90C;
    /* 0x910 */ f32 unk_910;
    /* 0x914 */ f32 unk_914;
    /* 0x918 */ f32 unk_918;
    /* 0x91C */ f32 unk_91C;
    /* 0x920 */ u16 unk_920;
    /* 0x922 */ u8  pad922[0x2];
    /* 0x924 */ f32 unk_924;
    /* 0x928 */ f32 unk_928;
    /* 0x92C */ u8  unk_92C;
    /* 0x92D */ u8  pad92D[0xB];
    /* 0x938 */ f32 unk_938;
    /* 0x93C */ f32 unk_93C;
    /* 0x940 */ f32 unk_940;
    /* 0x944 */ f32 unk_944;
    /* 0x948 */ u8  unk_948;
    /* 0x949 */ s8  unk_949;
    /* 0x94A */ u8  pad94A[0x1A];
    /* 0x964 */ f32 unk_964;
    /* 0x968 */ f32 unk_968;
    /* 0x96C */ f32 unk_96C;
    /* 0x970 */ f32 unk_970;
    /* 0x974 */ f32 unk_974;
    /* 0x978 */ f32 unk_978;
    /* 0x97C */ f32 unk_97C;
    /* 0x980 */ f32 unk_980;
    /* 0x984 */ f32 unk_984;
    /* 0x988 */ f32 unk_988;
    /* 0x98C */ f32 unk_98C;
    /* 0x990 */ f32 unk_990;
    /* 0x994 */ f32 unk_994;
    /* 0x998 */ f32 unk_998;
    /* 0x99C */ f32 unk_99C;
};

typedef struct {
    struct127 *unk0; // struct127 pointer?
    u8  unk4;
    u8  pad5[0x9];
    u8  unkE; // 6 bytes?
    s8  unkF;
    s16 unk10;
    u8  unk12;
    u8  pad13;
    struct226 *unk14;
    struct227 *unk18; // struct227 pointer?
    f32 unk1C;
    s32 unk20; // struct17 pointer?
    s8  unk24;
    u8  unk25;
    u8  pad26[0x2];
    s16 unk28;
    u8  unk2A;
    u8  pad2B[0x2];
    u8  unk2D;
    u8  pad2E[0x2];
    s32 unk30;
} struct225;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} struct37;

/* One trigger zone of the current level's zone table. The shape (unk_15 & 3) is 0 cylinder, 1 sphere, 2 box, 3 plane. */
typedef struct struct178 {
    s16 unk0;  // x position
    s16 unk_2;  // y position
    s16 unk4;  // z position
    s16 unk_6;  // radius, or half width of a box
    s16 unk_8;  // height
    s16 unk_A;  // half depth of a box
    f32 unk_C;  // pitch in degrees
    f32 unk_10;  // yaw in degrees; strength or radius for some kinds
    u8  unk_14;  // disabled
    u8  unk_15;  // kind in bits 2-7, shape in bits 0-1
    u8  unk_16;  // conditions, flags
    u8  unk_17;  // mode, the sub-type within the kind
    union {
        u32 w;
        s16 h[2];
        u8  ub[4];
    }   unk_18;  // value; packed light colour for kinds 9, 10, 15 to 17 and 24
    union {
        u32 w;
        u8  ub[4];
    }   unk_1C;  // packed settings
    u32 unk_20;  // state, or action
    f32 unk_24;  // sine of the pitch
    f32 unk_28;  // cosine of the pitch
    f32 unk_2C;  // sine of the yaw
    f32 unk_30;  // cosine of the yaw
} struct178;

/* One exponent of the packed 16-bit z-buffer format: z = base + (mantissa << shift). */
typedef struct DepthEncoding {
    s32 shift;
    s32 base;
} DepthEncoding;

/* Camera placement of a cutscene, sent to a view as command 7, 8 or 10 (func_15128CB0). */
typedef struct CameraPacket {
    /* 0x00 */ s32 unk_0;  // 1: 0x20 to 0x28 are angles in degrees; 0 or 2: they are the target
    /* 0x04 */ s32 unk_4;  // entry of D_800C35EA
    /* 0x08 */ f32 unk_8;
    /* 0x0C */ f32 unk_C;  // yaw in commands 8 and 10
    /* 0x10 */ s32 unk_10;  // duration in command 10
    /* 0x14 */ Vec3f position;
    /* 0x20 */ f32 unk_20;  // target x, or roll
    /* 0x24 */ f32 unk_24;  // target y, or pitch
    /* 0x28 */ f32 unk_28;  // target z, or yaw
    /* 0x2C */ f32 unk_2C;  // with a target: roll
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} CameraPacket;

/* Fixed camera placement; the camera resource read by func_15005290 is an array of these. */
typedef struct CameraPoint {
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s16 z;
    /* 0x06 */ u8  pad6[0x6];
    /* 0x0C */ f32 pitch;
    /* 0x10 */ f32 yaw;
    /* 0x14 */ f32 roll;
} CameraPoint;

/* Camera shake of one view: four sine waves under one envelope. */
typedef struct CameraShake {
    /* 0x00 */ f32 frequency0;
    /* 0x04 */ f32 frequency1;
    /* 0x08 */ f32 frequency2;
    /* 0x0C */ f32 frequency3;
    /* 0x10 */ f32 rise_time;
    /* 0x14 */ f32 fall_time;
    /* 0x18 */ f32 hold_time;
    /* 0x1C */ f32 release_time;
    /* 0x20 */ f32 peak_level;
    /* 0x24 */ f32 sustain_level;
    /* 0x28 */ f32 elapsed;  // -1 after func_1512D6F0 resets the shake
    /* 0x2C */ f32 amplitude;
    /* 0x30 */ f32 threshold[4];
    /* 0x40 */ f32 rate[4];
    /* 0x50 */ s32 state;  // 5 when no shake runs; also reached as D_800DC310
    /* 0x54 */ Vec3f offset;  // waves 0 to 2, a translation along the view's axes
    /* 0x60 */ f32 roll;  // wave 3, half of it added to the roll
    /* 0x64 */ s32 mode;
} CameraShake;

/*
 * One placed object of the current level, 0xA0 bytes. func_150039E0 allocates D_800DBEF0 of them behind
 * D_800DBEF4, the level's own placements first and D_800DBF98 extra ones last.
 * unk_7C, unk_80 and unk_84 belong to the update callback, so their type depends on the object's kind.
 */
typedef struct PlacedObject {
    f32 angleX;  // degrees
    f32 angleY;
    f32 angleZ;
    void *model;  // NULL when a level model is shared
    s16 x;
    s16 y;
    s16 z;
    u16 vertexCount;
    f32 yOffset;
    Gfx *commands;
    Vtx *vertices[2];  // one buffer per frame
    Vtx *sourceVertices;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    void (*update)(struct PlacedObject *);
    union {
        s32 w;
        s16 h[2];
    }   settings;  // packed parameters of the update callback
    s32 material;  // surface flags of every triangle when materials is NULL
    s32 *materials;  // surface flags per triangle
    u8  unk_48[0x4];
    u8  unk_4C;  // 0 drops the object at unk_94
    u8  unk_4D;
    u8  unk_4E;  // 3 has no transform of its own, 0x64 plus an actor index follows that actor
    u8  flags;
    u16 width;
    u16 depth;
    u16 modelIndex;  // 0x8000 marks a shared level model
    u16 triangleCount;
    u16 firstTriangle;  // in D_800DBE3C
    s16 velocityX;
    s16 velocityY;
    s16 velocityZ;
    f32 spinX;  // degrees
    f32 spinY;
    f32 spinZ;
    u16 effectFlags;
    u8  disabled;
    u8  viewMask;  // one bit per view that shows the object; 0x40 calls update
    u8  flags70;  // 8 removes the object; the upper nibble counts the objects drawn with it
    u8  index;
    u8  objectId;
    u8  state;  // the lower two bits are the state, the others flags
    u16 sound;
    u8  unk_76[0x2];
    void (*contact)(struct PlacedObject *, struct127 *);
    union {
        s32 w;
        f32 f;
        void *p;
    }   unk_7C;
    union {
        s32 w;
        f32 f;
    }   unk_80;
    union {
        s32 w;
        f32 f;
    }   unk_84;
    u16 fadeRange;
    u8  alpha;
    u8  viewAlpha[4];
    u8  unk_8F;
    u16 range;  // draw distance, 0 for the default
    u8  unk_92;  // 0 ignores contacts by actors whose unk127 is 0xFF
    u8  unk_93;
    void *unk_94;  // made by func_1510D970
    s32 unk_98;
    s32 unk_9C;
} PlacedObject;

/* One music track of a scene. */
typedef struct SceneMusicTrack {
    s16 id;
    u16 volume;
    u16 fade;
} SceneMusicTrack;

/* The music settings of a scene, copied whole by func_150000B0. */
typedef struct SceneMusic {
    SceneMusicTrack tracks[2];
    u8  mode;
    u8  unk_D;
} SceneMusic;

/*
 * Header of the current scene, the 76-byte first child of its bank 15 record (D_800B0DF0, set by func_15002FB4).
 * Evidence: docs/evidence/data-layout/us_scene_headers.md
 */
typedef struct SceneHeader {
    u16 unk_0;  // D_800D9B1C, the default draw distance of placed objects
    u16 unk_2;  // D_800D9B20
    u8  unk_4;
    u8  color[3];
    u8  mode;  // index into D_800891D8
    u8  selection;  // index into D_800891BC
    u8  initializer;  // index into D_80082D90, 0 for none
    u8  updateCallback;  // index into D_8008CD04, 0 for none
    u8  firstDrawCallback;  // index into D_8008CD74, 0 for none
    u8  secondDrawCallback;  // index into D_8008CD7C, 0 for none
    u8  unk_E;  // index into D_80082B40, 0 for none
    u8  unk_F;  // index into D_80089670, 0 for none
    u8  unk_10;  // index into D_8008CFFC
    s8  unk_11;
    u8  lookupCount;  // number of IDs in the record's second child
    u8  unk_13;
    u8  unk_14;  // 1 compares heights with threshold
    u8  unk_15;
    s16 threshold;
    u16 unk_18;  // number of 14-byte records func_1500BEC0 allocates
    u16 matrixCount;
    u16 commandCount;  // display-list length, 0 for the default
    u16 shadowLevel;
    u8  unk_20;
    u8  flags;
    u8  unk_22[0x7];
    u8  unk_29;  // index into D_800A2CD0
    u8  unk_2A;
    u8  unk_2B;
    SceneMusic music;
    s16 unk_3A;
    s16 unk_3C;
    s16 fogMode;
    s16 unk_40;
    u8  unk_42[4];
    s8  unk_46;  // index into D_8008CC70, -1 for none
    u8  unk_47[0x2];
    u8  unk_49;  // index into D_80086004, 0 for none
    u8  unk_4A;  // index into D_8008600C, 0 for none
    u8  assetList;  // index into D_80082B20, 0 for none
} SceneHeader;

/* 0x10-byte node of the map's path network, D_800D2350[D_80087290].
 * func_15086D48 finds a node by its id; an unused link is 0xFF. */
typedef struct PathNode {
    /* 0x0 */ s16 pos[3];
    /* 0x6 */ u8 group; /* height band, see func_15085DA8 */
    /* 0x7 */ u8 id;
    /* 0x8 */ u8 radius;
    /* 0x9 */ u8 links[5];
    /* 0xE */ u8 type;
    /* 0xF */ u8 unk_F;
} PathNode;

/* Per-model defaults, D_800D1C90[model]: bank 0x11's first relocated pointer,
 * 0x10 bytes into its block (func_15084558 steps back to free it). */
typedef struct ModelDescriptor {
    /* 0x00 */ s16 unk_00; /* height of the box on matrix unk_26 */
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ u8 linkedCount; /* models listed in D_80086CAC[linkedList], 0 for the model alone */
    /* 0x05 */ u8 linkedList;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u8 choices[2][3];
    /* 0x0E */ u16 radius;
    /* 0x10 */ s16 height;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ s16 unk_14;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 cone;
    /* 0x18 */ u8 minSpeed;
    /* 0x19 */ u8 maxTurn;
    /* 0x1A */ s16 unk_1A;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ u8 unk_26; /* matrix index */
    /* 0x27 */ u8 unk_27; /* matrix index */
    /* 0x28 */ u8 flags;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u16 unk_2A;
    /* 0x2C */ s8 yawMin;
    /* 0x2D */ s8 yawMax;
    /* 0x2E */ s8 pitchMax;
    /* 0x2F */ s8 pitchMin;
    /* 0x30 */ s8 unk_30; /* depth of the box on matrix unk_26 */
    /* 0x31 */ u8 unk_31[2];
    /* 0x33 */ s8 unk_33;
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38; /* added to linkedCount */
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 unk_3A; /* half width of the box on matrix unk_26 */
    /* 0x3B */ u8 unk_3B;
    /* 0x3C */ u8 unk_3C;
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u16 unk_3E;
} ModelDescriptor;

/* 0xC-byte texture entry of a bank-01 model, D_800C5338[model][D_800C5628[model]].
 * func_1503DC3C loads each textureId and stores the result in address; values
 * below 0x10000000 have not been loaded yet. */
typedef struct ModelTexture {
    /* 0x0 */ u32 address;
    /* 0x4 */ s32 textureId;
    /* 0x8 */ u16 width;
    /* 0xA */ u16 height;
} ModelTexture;

/* 8-byte animation route, D_800D1588[model][D_800C5A90[model]]; a route whose
 * unk_0 is 0x3E7 ends the table (func_1503D484). A 0x10-byte header precedes
 * the table (func_1503D660): script entries, a second pointer, animation
 * records and the records' byte size. */
typedef struct AnimationRoute {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ u16 unk_2;
    /* 0x4 */ s32 events; /* relocated from an offset, 0 for none */
} AnimationRoute;

/* 8-byte spatial records: an origin/bounds prefix and indexed points.
 * The final halfword is metadata, not padding: func_150611E8 reads it with
 * lhu as a path node's speed (0 selects a default), and in the prefix record
 * it is a radius (func_1505693C). */
typedef struct GameSpatialPoint {
    s16 x, y, z;
    u16 unk_6;
} GameSpatialPoint;

/* One texture: where its image comes from, its size and its format. */
typedef struct TextureSource {
    union {
        u32 id;         // a texture id when below 0x10000000,
        u32 *table;     // otherwise a table of them, one per frame
    } image;
    u8  frames;
    u8  pad5;
    u16 width;
    u16 height;
    u8  format;         // G_IM_FMT_*; 5 is an RGBA image followed by a 4-bit intensity plane
    u8  size;           // G_IM_SIZ_*
} TextureSource;

/* One of the four wave surfaces: 40 samples across, pushed down by the actors on them. */
typedef struct WaveSurfacePreset {
    f32 force;
    f32 damping;
    f32 scale;          // 1 / minZ; local z times this times 40 is the sample index
    s16 minZ;           // the surface covers minZ to 0 by 0 to maxX
    s16 maxX;
    s16 yaw;
    s16 placement;      // index into the placements at D_800DBEF4
    s16 edgeHeight;     // initial height of the last sample
    s8  push;           // what one actor adds to the sample below it
    u8  timer;          // no new sound while nonzero; counts down in each of the three passes while the surface is calm
} WaveSurfacePreset;

/* One loose part of an actor's model, moving on its own. */
typedef struct DetachedPart {
    f32 startPos[3];
    f32 startRot[3];
    f32 startScale[3];
    f32 pos[3];
    f32 rot[3];         // degrees
    f32 scale[3];
    f32 velocity[3];
    f32 spin[3];
    f32 gravity;        // added to velocity[1]
    u8  active;
    u8  pad65[3];
} DetachedPart;

/* The loose parts of one actor. */
typedef struct DetachedPartSlot {
    DetachedPart *parts;
    u32 mask[2];        // the parts to detach, one bit per bone
    s16 timer;
    u8  kind;           // row of the part tables in game_6B320.c
    u8  state;          // 0 is off, 1 moving, 2 requested (stays 2 until the actor has its matrices)
} DetachedPartSlot;

/* The start of every effect object; the payload follows. func_15167A68 fills it in and puts the byte at 0x0C after it. */
typedef struct EffectLink {
    u8  type;           // index into the class table D_8008B4A8
    u8  group;          // 0 or 1
    u8  pad2[2];
    struct EffectLink *prev;
    struct EffectLink *next;
} EffectLink;

/* Match counters of one player, part of MenuState. */
typedef struct MenuPlayerStats {
    s16 unk_00;
    u8  pad02[0x2];
    s16 unk_04;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
} MenuPlayerStats;

/* State of the menu camera, the menu pages and the match being set up, D_8008FDD4 points to it. */
typedef struct MenuState {
    f32 turn;  // 0 to 1, progress between two stops
    f32 turnSpeed;
    f32 travel;  // 0 to 1, progress towards the page; the page fades in from 0.5
    f32 travelSpeed;
    f32 sway;
    f32 swayDir[3];
    u16 buttons;  // of the first player
    u16 playerButtons[4];
    s8  route;
    s8  stop;
    s8  page;  // page of the nearest stop
    s8  unk_2D;  // stop the page was taken from
    s8  stickX[4];
    s8  stickY[4];
    s8  holdX[4];  // time the stick has been held
    s8  holdY[4];
    s8  mode;  // 0 main menu, 1 match setup
    s8  unk_3F;  // screen of the match setup
    s8  unk_40;  // copy of unk_3F
    s8  cursor;
    s8  rules;  // index of the chosen rules in D_800AB68C
    s8  unk_43;
    s8  unk_44;
    u8  pad45;
    s16 scores[16];
    MenuPlayerStats players[4];
} MenuState;

/* One player's match values, written by func_15085710 and read by func_150859AC. */
typedef struct PlayerRecord {
    s32 unk_00;
    s32 unk_04;
    s8  unk_08;
    s8  unk_09;
    u8  unk_0A;
    u8  pad0B;
    s32 unk_0C;
    u8  pad10[0xC];
} PlayerRecord;
/* The player block at D_800D2138, cleared as one unit of 0x20C bytes. */
typedef struct PlayerState {
    s32 unk_00;  // 1 to 4, selects an entry of D_80087280
    PlayerRecord records[16];
    u8  pad1C4[0x44];
    u16 playerMask;  // one bit per player; code also reaches it as D_800D2340
} PlayerState;

struct Game13AAE0ValueList;
/*
 * Start of a loaded model, bank 9, entries 0xAD to 0xB7. The header is four pairs of offset and size in bytes, bit 31
 * marks the last size. func_1502B4A8 clears the top four bits of each size and turns the offsets into addresses, NULL for
 * a pair of size 0 or offset -1.
 */
typedef struct ModelResource {
    Vtx *upVertices;
    s32 upVerticesSize;
    Vtx *downVertices;
    s32 downVerticesSize;
    Gfx *unk_10;  // display list
    s32 unk_14;   // size of unk_10
    Gfx *displayList;
    s32 displayListSize;
} ModelResource;
/* One of the 11 model slots at D_800DDE80. */
typedef struct ModelSlot {
    ModelResource *resource;  // NULL when the slot is free
    Vtx *upVertices;
    Vtx *downVertices;
    Gfx *displayList;
    struct Game13AAE0ValueList *unk_10;  // list from func_1510CE60, freed by func_1510D630
} ModelSlot;

/* One surface found below or above a point, D_800D3300 holds the last search. */
typedef struct SurfaceCandidate {
    s32 height;  // in 1/256 units
    s16 *(*tri)[3];  // the triangle: an address or an offset from base for each vertex
    u8  *base;  // vertices of a placed object, NULL for the level
    s32 id;  // index of the object or actor
} SurfaceCandidate;

/* A circle added by func_1508B20C; it sends the computer players in it to a path node. */
typedef struct BotPoint {
    f32 radiusSq;
    s16 x;
    s16 y;
    s16 z;
    s16 pad0A;
} BotPoint;
/*
 * State of the computer players in a match, D_800D23B0 points to it. Most arrays of 16 have one element per
 * player and most of 32 one per item; unk_DDC is per team, unk_FF0 is also indexed by player, and unk_14F4
 * holds the path nodes of the unk_EA8 places where items appear.
 */
typedef struct BotTable {
    u8  pad00[4];
    s32 unk_04;
    u8  pad08[4];
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C[16];
    s32 unk_5C[16];
    s32 unk_9C[16];
    u8  padDC[0x40];
    s32 unk_11C[16];
    s32 unk_15C[16];
    s32 unk_19C[16];
    u8  pad1DC[0x40];
    s32 unk_21C[16];
    s32 unk_25C[16];
    s32 unk_29C[16];
    u8  pad2DC[0x40];
    s32 unk_31C[16];
    s32 unk_35C[16];
    s32 unk_39C[16];
    s32 unk_3DC[16];
    s32 unk_41C[16];
    s32 unk_45C[16];
    s32 unk_49C[16];
    s32 unk_4DC[16];
    s32 unk_51C[16];
    s32 unk_55C[16];
    s32 unk_59C[16];
    s32 unk_5DC[256];
    s32 unk_9DC[256];
    s32 unk_DDC[16];
    u8  padE1C[0x48];
    s32 unk_E64[16];
    s32 unk_EA4;
    s32 unk_EA8;
    s32 unk_EAC;
    s32 unk_EB0[16];
    s32 unk_EF0[32];
    s32 unk_F70[32];
    s32 unk_FF0[32];
    s32 unk_1070[32];
    s32 unk_10F0[32];
    s32 unk_1170;
    s32 unk_1174[32];
    s32 unk_11F4[32];
    s32 unk_1274[32];
    s32 unk_12F4[32];
    s32 unk_1374[32];
    s32 unk_13F4[32];
    s32 unk_1474[32];
    s32 unk_14F4[32];
    s32 unk_1574[16];
    u8  unk_15B4[0x100];
    f32 unk_16B4;
    f32 unk_16B8;
    s16 unk_16BC;
    u8  pad16BE[2];
    s32 unk_16C0[16];
    u8  unk_1700;
    u8  unk_1701;
    s8  unk_1702;
    s8  unk_1703;
    s8  unk_1704;
    s8  unk_1705[16];
    s8  unk_1715[16];
    s8  unk_1725[16];
    s8  unk_1735[16];
    s8  pointCount;
    u8  pad1746[2];
    BotPoint points[8];
    f32 unk_17A8[16];
    f32 unk_17E8[16];
    f32 unk_1828[16];
    f32 unk_1868[16];
} BotTable;

/* The newest save of one slot, D_800BE3F8 holds the three slots. */
typedef struct SlotRecord {
    u32 time;  // in seconds
    s32 score;
    s32 index;  // save counter, -1 when the slot is empty
    u8  status;
    u8  count;
    s8  unk_0E;  // which of the four EEPROM copies holds the save, -1 for none
    u8  pad0F;
} SlotRecord;

/*
 * One node of the level's area tree at D_800DBE48. The offsets are in bytes from the node itself, 0 for none; the
 * triangle list of a leaf follows the node.
 */
typedef struct SpatialNode {
    s16 unk_00;  // one bit per player, written by func_150A6760
    s16 flags;
    s16 siblingOffset;
    u16 size;  // half the side of the square around x, z
    s16 x;
    s16 z;
    s16 childOffset;
} SpatialNode;

/* Header in front of every main heap block; blocks are linked in address order. */
typedef struct AllocatorBlock {
    struct AllocatorBlock *next;
    struct AllocatorBlock *prev;
    u32 taggedSize;  // owner tag in the top byte (0 = free), payload size below
} AllocatorBlock;

/* A free block also keeps its free-list links at the start of its payload. */
typedef struct AllocatorFreeBlock {
    AllocatorBlock header;
    struct AllocatorFreeBlock *nextFree;
    struct AllocatorFreeBlock *prevFree;
} AllocatorFreeBlock;

#endif

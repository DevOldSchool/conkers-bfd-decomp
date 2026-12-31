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

typedef struct Camera Camera;
typedef struct Actor Actor;
typedef struct ActorScriptCommand ActorScriptCommand;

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

/* The debug ROM's inspector labels some of these members: docs/evidence/names/README.md. */
typedef struct {
    u8  pad0[0x4];
    s32 duckTilt;
    s16 drunkenness;
    u8  padA[0x2];
    u8  drunkStumble;
    u8  padD;
    u16 drunkWalk;
    u16 drunkAngle;  // angle, added to the heading while bitten is above 0; the writers store a signed swing
    /* 0x12 */ s16 aimYawOffset;  // the actor aims along facingAngle minus this; 65536 per turn, limited to +-0x2328
    u8  drunkWaistWobble;
    u8  pad15;
    u8  hangover;
    u8  environmentSuit;
    s16 unk_18;
    u8  injured;
    u8  pad1B;
    f32 waterRiseSpeed;  // rise per time step near the water surface, player_update_swimming
    u8  swimFlags;  // bit 0 resets air use and assists surfacing
    u8  unk_21;
    u8  pad22;
    s8  doorWalkTimer;
    s16 gunBeforeReload;
    u8  breakStun;
    u8  jumpOnActor;
    /* 0x28 */ f32 pullX;  // x position the actor is moved towards while pullTicks runs
    /* 0x2C */ f32 pullZ;  // z position the actor is moved towards while pullTicks runs
    /* 0x30 */ s8  pullTicks;  // 1/30 s. Move 1/5 toward pullX and pullZ each update unless liftMode is set
    /* 0x31 */ u8  jumpStage;  // 0 when no hover can start, 1 after a jump, 2 after a running jump, 3 to 62 the time of the hover from a second A press, in 1/30 s
    u16 walkAttributes;
    /* 0x34 */ u8  walkSnapHeadingBytes[0x2];  // snap to this heading or its opposite with walkAttributes & 2
    u8  overEdge;
    u8  dwalk;
    s32 unk38;
    u8  turn;
    u8  pad3D[0x7];
    s8  cameraJolt;
    u8  pad45;
    s16 bitten;
    u8  pad48[0x2];
    /* 0x4A */ s8  chased; //unk4A;
    /* 0x4B */ s8  chasing; //unk4B;
    /* 0x4C */ u16 wantedHeading;  // direction the actor is asked to move in (stick, C buttons or computer), facingAngle without input; 65536 per turn
    u8  transport;
    u8  transportSurface;
    s8  unk_50;
    u8  pad51;
    /* 0x52 */ u8  strafeUpdates;  // set to 2 while C buttons are held, halved each update
    u8  pad53;
    /* 0x54 */ s8  noCollisionTicks;  // while above 0 the map collision check actor_collide_with_triangles is skipped; in 1/30 s
    /* 0x55 */ s8  jumpGraceUpdates;  // set to 4 on the ground, 1 less each update; a jump can still start until it reaches 0
    u8  unk_56;
    /* 0x57 */ u8  slamLanded;  // set on a player slam landing, cleared before the next actor update
    u8  idleMode;
    u8  idlePlaybackDelay;
    s16 idleTicks;
    u8  pad5C[0xA];
    s16 bodyDripTicks;
    u8  pad68[0x3];
    u8  liftMode;
    s16 liftTargetX;
    s16 liftTargetY;
    s16 liftTargetZ;
    u16 contextExcludeTime;  // counted down by player_update_context_action
    u8  contextA;
    /* 0x75 */ u8  availableAction;  // action the actor can start: number in the low 7 bits; with 0x80 zones neither replace nor clear it
    u8  pad76[0x2];
    /* 0x78 */ u8  currentAction;  // number of the action in progress, 0 for none; numbered as availableAction without 0x80, already 0 while the end animation plays
    u8  pad79;
    u8  contextZoneIndex;
    u8  instantContext;
    u8  unk_7C;  // action used when availableAction is 0
    /* 0x7D */  u8  matrix_physics; //unk7D;
    u8  pad7E[0x2];
    s16 unk80;
    s16 unk82;
    /* 0x84 */ u8  computerControlled;  // 1 when the game writes the stick and button values instead of reading a controller
    s8  unk85;
    s8  unk86;
    u8  pad87;
    /* 0x88 */ u16 previousButtons;  // buttons held in the last update
    /* 0x8A */ u16 heldButtons;
    /* 0x8C */ u16 pressedButtons;  // buttons newly pressed
    /* 0x8E */ s8  heldButtonsTicks;  // when this runs out, heldButtons is cleared; for stored input only; in 1/30 s
    /* 0x8F */ s8  pressedButtonsTicks;  // when this runs out, pressedButtons is cleared; for stored input only; in 1/30 s
    s8  unk90;
    s8  unk91;
    s8  unk92;
    s8  unk93;
    u8  unk94;
    /* 0x95 */ u8  climbZone;  // 0 for none, else index + 1 in gZones; 0x80 when the climb stops at the top
    u8  pad96;
    /* 0x97 */ u8  climbFromTop;  // 1 while the actor gets onto climbZone from its top end
    u8  unk_98[0x4];  // first byte is the climb rope ID, zero when detached
    void *climbRope;  // rope held by the actor, set by rope_rider_try_grab
    u8  unk_A0[0x8];  // starts with the rope progress float
    /* 0xA8 */ f32 ropeSwingSpeed;
    /* 0xAC */ u8  ropeSwingAngle;
    /* 0xAD */ u8  ropeSwingTimer;
    u8  ropePointIndex;
    u8  unk_AF;
    /* 0xB0 */ u8  unk_B0[0x2C];  // ShotPath spans +0xB0 to +0x114. Both aim traces write it here.
    f32 unk_DC[3];  // position
    f32 unk_E8[3];  // direction
    u8  padF4[0x20];
    /* 0x114 */ s16 height;  // world units, from actor_get_size
    /* 0x116 */ s16 width;  // world units, from actor_get_size
    /* 0x118 */ s16 depth;  // world units, from actor_get_size
    /* 0x11A */ u8  actionStage;  // 0 none, 1 starting, 2 ready, 3 ending (currentAction is then already 0); not every action uses it
    u8  respawnIndex;  // also selects a door group
    u8  pad11C[0x4];
    /* 0x120 */ u8  deathStage;  // 0 alive, 1 to 9 the steps from death to respawn, 10 no respawn, 11 and 12 a shorter way to the respawn
    /* 0x121 */ u8  deathType;  // selector saved by player_die for its restart check
    /* 0x122 */ u8  respawnRequested;  // lets deathStage go from 5 to 6
    u8  unk123;
    /* 0x124 */ s16 deathStageTicks;  // time left in deathStage 2 or 7; in 1/60 s
    u16 pad126;
    u8  matchItemFlags;
    /* 0x129 */ s8  targetIndex;  // actor index, -1 for none
    /* 0x12A */ s8  aimError;  // 0 or 1, chosen at random; 1 makes the computer aim 10 degrees and 400 units off
    u8  unk_12B;
    u16 matchItemCharge;
    u8  pad12E[0x2];
    /* 0x130 */ Vec3f viewDirection;  // unit vector from viewOrigin to viewTarget
    /* 0x13C */ Vec3f viewOrigin;  // eye position of the aiming view
    /* 0x148 */ Vec3f viewTarget;  // point the aiming view looks at
    u8  pad154[0xC];
    Vec3f unk_160;
    /* 0x16C */ f32 viewYaw;  // degrees, follows viewYawTarget; 0 is +x, 90 is -z
    /* 0x170 */ f32 viewPitch;  // degrees, follows viewPitchTarget; positive looks down
    /* 0x174 */ f32 viewYawTarget;  // degrees, moved by the stick; the computer may set it directly
    /* 0x178 */ f32 viewPitchTarget;  // degrees, moved by the stick; the computer may set it directly
    /* 0x17C */ f32 viewYawSpeed;  // speed state of the smoothing of viewYaw
    /* 0x180 */ f32 viewPitchSpeed;  // speed state of the smoothing of viewPitch
    /* 0x184 */ f32 viewZoomX;  // zoom kept from the last use of the first person view; 0 is none, more negative is closer
    /* 0x188 */ f32 viewZoomY;  // viewZoomX times the view's height divided by its width
    f32 unk_18C;
    /* 0x190 */ s32 viewZoomAction;  // the action that viewZoomX was chosen for
    /* 0x194 */ u8  resetViewAngles;  // 1 makes the next first person view start from the actor's yaw
    s8  snipedTimer;  // counts down from 0x1E
    s8  snipedByActorIndex;  // index of the actor whose line met this one, set by actor_mark_snipe_target
    /* 0x197 */ u8  firstPersonView;  // 0 off, 2 on
    u8  aimState;
    u8  pad199;
    /* 0x19a */ u8  grenade_count;
    /* 0x19B */ u8  grenadeThrowStage;  // 0 none, 1 to 4 one kind of throw, 5 to 7 the other
    /* 0x19C */ u16 grenadeFuse;  // 1/60 s left on the grenade in the hand, from 240; the thrown grenade takes it over
    /* 0x19E */ u16 attackDelay;  // 1/60 s until the next attack is allowed
    u16 unk1A0;
    u8  pad1A2[0x4];
    /* 0x1A6 */ u16 extraHeight;  // added to the actor's height by actor_get_size; one attachment type adds 0xAA
    u8  deferredTicks;  // game ticks that actor_prepare_update_ticks has kept back
    u8  unk1A9;
    /* 0x1AA */ s16 attackCount;  // attacks counted for the accuracy percentage: shots, grenade throws, starts of action 0x15, about one per second of flame, and amounts added by scripts; hits are divided by it, and it breaks score ties (fewer is better); kept across a respawn
    u8  onFire;
    u8  pad1AD;
    s8  ammoCount;
    /* 0x1AF */ s8  swayContactScale;  // radius scale for placed_object_update_sway, unsigned byte with 64 for 1.0
    s8  lastTeamRespawnIndex;
    u8  unk_1B1;
    u8  unk_1B2;
    /* 0x1B3 */ u8  strafing;  // 1 when the C buttons moved the actor in this update
    u8  shotRequests;  // requests for actor_process_shot_requests, one bit each
    u8  pad1B5[0x3];
    /* 0x1B8 */ f32 turretPitch;  // degrees relative to the vehicle, -20 to 80, positive is up
    /* 0x1BC */ f32 turretYaw;  // degrees relative to the vehicle, 0 to 360
} ActorExtension;

/*
 * One spawn record, 48 bytes. gSpawnRecords holds gSpawnRecordCount of them: a fixed prefix of five or
 * sixteen records, then bank 0E's list of the current scene. actor_spawn builds an actor from one
 * and keeps its address in Actor.spawnRecord.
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
    /* 0xD */ u8  scriptKey;  // start value of the actor's scriptKey; some players get 1 instead
    /* 0xE */ u8  healthAndFlags;  // low four bits: health at the start, a player's health is then set from its PlayerRecord; 0x80: long falls take no health
    /* 0xF */ u8  moveTurnStep;  // largest turn of the move angle per time step, 256 per turn; also the first faceTurnStep
    /* 0x10 */ u8  drawFlags;  // bits 0-1 own vertex buffers, 2-3 lighting, 0x10 no plain shadow, 0x20 posed even when no view shows it, 0x80 no near limit
    /* 0x11 */ u8  zoneSetId;  // id of the ZoneSet that limits the position, 0 for none
    u8  unk_12;
    u8  objectLink;
    s16 objectOffsetY;
    u8  unk_16[0x2];
    s32 flags;  // the actor's noShoveFlags
    /* 0x1C */ u8  defaultNearRange;  // units of 8; distance that starts the near script when the script gives no range
    /* 0x1D */ u8  sightRange;  // units of 8; 0xFF for no limit of its own
    u8  unk_1E[0x2];
    f32 xzScale;
    f32 yScale;
    u8  id;  // the actor's unique_id
    /* 0x29 */ u8  attachmentSet;  // entry of gAttachmentSets plus 1, the parts to attach; 0 for none
    /* 0x2A */ u16 updateRadius;  // 0 always updates; else the actor rests while no view shows a sphere of this radius and no player is near its path; players always update
    /* 0x2C */ u16 drawDistance;  // 0 uses the model's, 1 for no limit
    /* 0x2E */ u8  keepModels;  // 0xFF keeps the actor's models loaded
    /* 0x2F */ u8  maxLights;  // 0 for the default: 5 for player 0, 3 for others
} SpawnRecord;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} WorldVector;

typedef struct {
    /* 0x0 */ void (*endCallback)(void);  // selected by AnimationRoute.endCallbackIndex
    /* 0x4 */ u16 animationId;  // low 15 bits; 0x8000 stops on the last frame instead of looping
    /* 0x6 */ u16 previousAnimationId;  // animationId of the animation being blended out
    /* 0x8 */ f32 animationTime;  // in animation frames, 30 per second at speed 1; below duration when looping, up to duration - 1 when it stops at the end
    /* 0xC */ f32 previousAnimationTime;  // animationTime of the animation being blended out; does not advance
    /* 0x10 */ f32 animationSpeed;  // 1 is 30 animation frames per second, or half a frame per game tick; negative plays backwards
    f32 previousAnimationSpeed;
    /* 0x18 */ f32 duration;  // in animation frames, 30 per second at speed 1
    f32 previousDuration;
    f32 loopStart;
    f32 previousLoopStart;
    s32 frameRom;  // 0 when reset, 1 for a clip with zero frame stride
    s32 previousFrameRom;
    s32 frameData;  // address in the frame buffer
    s32 previousFrameData;
    s8  nextFrameOffset;  // byte distance to the next stored frame
    s8  previousNextFrameOffset;
    /* 0x3A */ s16 blendStep;  // taken from blendRemaining per game tick (1/60 s)
    /* 0x3C */ s16 blendRemaining;  // share of the old animation in 1024ths, counted down from 0x3FF or less; above 0 while blending
    u8  unk_3E[0x2];
    /* 0x40 */ u8  rootXBaseByte;  // first byte of the 0x1D0-byte descriptor
    u8  slotCountPlusOne;
    u8  rootYBaseByte;
    u8  durationByte;  // duration, 0xFF for the values in animation_start
    u8  rootZBaseByte;
    /* 0x45 */ u8  frameStride;  // bytes per stored frame, 0 when the animation has no frames; a new attached model starts with 1
    u8  rootXYWidths;
    u8  flagsAndRootZWidth;  // option bits and Z width
    u8  unk_48[0x3];  // first byte is the stored frame interval minus one
    u8  endTurnByte;  // used when descriptor flag 0x20 is set
    u8  unk_4C[0x1C4];
    /* 0x210 */ u8  previousRootXBaseByte;  // first byte of the old descriptor
    u8  previousSlotCountPlusOne;
    u8  unk_212[0x3];
    /* 0x215 */ u8  previousFrameStride;  // the same for the animation being blended out
    u8  unk_216[0x1CA];
} AnimationPlayback; // size: 0x3E0

struct ActorScriptCommand {
    u8 opcode;
    u8 argument0;
    u8 argument1;
    u8 argument2;
    u8 argument3;
};

/* The debug ROM's inspector labels some of these members: docs/evidence/names/README.md. */
struct Actor {
    /* 0x00 */  s32 interaction_state;
    /* 0x04 */  u8  id; // bank-01 model index; not an actor-instance ID
    u8  drawType;  // kind
    /* 0x6 */ u8  animationModel;  // bank 02 index of the model whose animations this actor uses
    /* 0x7 */ u8  opacity;  // 0 to 255; at 0 the actor is not drawn
    /* 0x8 */ u8  targetOpacity;  // value opacity moves to
    /* 0x9 */ u8  opacityStep;  // change of opacity per update
    /* 0xA */ u8  fadeMode;  // 0 when no fade runs; 5 and 6 remove the actor at the end; a lower request cannot replace a higher one
    u8  viewOpacity[4];  // opacity in each view, multiplied by opacity in actor_get_view_opacity
    u8  viewFadeFlags;  // one bit per view: 0 to 3 fades out, 4 to 7 the next change applies at once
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
    /* 0x38 */ s16 removeBelowY;  // an actor at or below this height is removed; a player goes to player_lose_life instead; -10000 by default
    /* 0x3A */ s8  hopVelocity;  // y_velocity given while the actor is on the ground, 0 for none; if bit 0 or 1 is set, only on updates whose count has the set bits clear
    /* 0x3B */  u8  unique_id;
    /* 0x3C */  f32 xz_velocity;
    /* 0x40 */ f32 yaw;  // degrees about y, for the model matrix; usually facingAngle plus a quarter turn, for thrown objects moveAngle plus a quarter turn
    f32 stickSpeed;
    /* 0x48 */ f32 timeScale;  // factor on the actor's time step and animation speed, 1.0 by default
    /* 0x4C */  f32 animation_speed;
    u32 pad50;
    f32 unk_54;
    u8  *unk_58;  // bank 02 address of the model's animations, kept by actor_assign_model; NULL to look it up
    /* 0x5C */ u32 parentJoint;  // joint matrix of the parent that this actor follows
    /* 0x60 */ s16 spriteFrame;  // texture frame of a sprite actor, 8.8 fixed point
    /* 0x62 */ s16 spriteFrameStep;  // added to spriteFrame each update
    /* 0x64 */ s8  animationLoopTicks;  // in 1/30 s; an animation event takes the time of the update off it and, while it is not negative, jumps back in the animation
    /* 0x65 */ u8  parentIndexPlusOne;  // index + 1 of the actor this one is attached to, 0 if none
    u8  drawFlags;  // flags
    u8  pad67;
    /* 0x68 */ u8  textureIndex[2];  // entries of the model's texture table bound to segments 10 and 11
    /* 0x6A */ u8  blinkControl[2];  // per eye, order unproven, toggled by actor_update_blink_timer
    /* 0x6C */ u8  blinkCode[2];  // per eye channel: below 10 a blink step, else a texture index + 10
    /* 0x6E */ u8  blinkTimer;  // in 1/60 s, counted down; the blink controls change at 0
    /* 0x6F */ u8  expression;  // index of the current expression record
    /* 0x70 */ u8  defaultExpression;  // expression restored when the timer of the current one ends
    /* 0x71 */ u8  expressionPriority;  // a request replaces a running non-default expression only with a higher priority; 3 always replaces it
    /* 0x72 */ u16 expressionTimer;  // time left, in 1/60 s; 0xFFFF and 0xFFFE do not count down
    /* 0x74 */ u8  hiddenViews;  // bits 0 to 3: not drawn in that view; bit 7 is set while the actor's detached parts are in use
    s8  pad75;
    /* 0x76 */ u16 moveAngle;  // direction of xz_velocity, 65536 per turn: 0 is +x, 0x4000 is -z
    /* 0x78 */ u16 targetAngle;  // angle that moveAngle and facingAngle turn towards, same units
    /* 0x7A */ u16 facingAngle;  // direction the model faces, same units as moveAngle
    u16 modAngle;
    u8  unk7E;
    /* 0x7F */ u8  groundedUpdates;  // updates spent on the ground; for a player up to 250, 0 again above 20 units, and some landings set 10; a thrown object is removed at 31
    u8  counter2;  // counter
    u8  counter3;  // counter
    /* 0x82 */ u8  homingHalfAngle;  // a homing actor turns only while its target is within this angle of moveAngle, 256 per turn
    u8  counter5;  // used
    /* 0x84 */ union {
        u16 uh;
        u8  ub[2];
    }   animationId;  // index in the animation table of the model; 0xFFFF for none, or to force a restart
    u8  unk86;
    u8  unk87;
    u8  unk88;
    /* 0x89 */  u8  disable_run;   // slowdown?
    /* 0x8A */  u8  disable_jump; // unk8A;
    u16 soundHandle;
    u16 soundHandle2;
    s16 objectOffsetY;
    u16 objectLink;
    /* 0x94 */ s32 hiddenParts;  // one bit per primary part of the model
    u32 pad98;
    /* 0x9C */ s32 hiddenJoints;  // one bit per joint; the 3x3 part of its matrix is set to 0
    // Mode 1 uses a percentage pointer or a value below 0x100 (lw 0x1502EC7C, lwc1 through it 0x1502EC94).
    // 4 to 7 a packed colour, alpha in the high byte, then red, green, blue (lw 0x1502ED3C and 0x1502EE2C)
    union {
        s32 w;
        f32 *p;
    }   tintData;
    /* 0xA4 */ u8  tintMode;
    /* 0xA5 */ u8  tintParam0;  // red, fade amount or pulse phase
    /* 0xA6 */ u8  tintParam1;  // green, fade step or phase step
    /* 0xA7 */ u8  tintParam2;  // blue or pulse fade amount
    u8  unkA8;
    u8  unkA9;
    /* 0xAA */ u8  speedPercent;  // percent applied to the wanted speed, 0 leaves it alone
    u8  unkAB;
    u8  unk_AC;
    /* 0xAD */  u8  in_water;
    u8  coastUpdates;
    u8  padAF;
    /* 0xB0 */ s8  floatWeight;  // percent; below 50 the actor floats, 1.2 lower in the water per point, from 50 it sinks; 0 for no floating
    u8  padB1;
    u16 airUsedTicks;  // player air gauge, reused as a toggle by thrown objects
    /* 0xB4 */ f32 animationTime;  // copy of the time of the actor's animation state
    /* 0xB8 */ f32 pitch;  // degrees about the model's X axis, positive tips the front down
    f32 unk_BC;
    /* 0xC0 */  f32 target_speed;
    /* 0xC4 */ f32 roll;  // degrees about the model's Z axis
    /* 0xC8 */ f32 modelOffsetY;  // the model is drawn this far above y_position, before y_scale
    /* 0xCC */ s16 rootOffsetY;  // added to the drawn height of the animated root
    /* 0xCE */ s16 targetRootOffsetY;  // rootOffsetY moves to this by a twelfth of the difference plus 1 per player update
    /* 0xD0 */ u8  attackMoveIndexPlusOne;  // current entry of the table from actor_get_moves (hits on other actors), 0 for none
    s8  padD1;
    /* 0xD2 */ s16 hitRadius;  // radius of the volume that hits are tested against
    /* 0xD4 */ s16 hitHalfHeight;  // half height of the hit volume
    /* 0xD6 */ s16 hitCenterY;  // centre of the hit volume above y_position
    /* 0xD8 */ s16 hitSideOffset;  // centre of the hit volume to the actor's right
    /* 0xDA */ s16 hitForwardOffset;  // centre of the hit volume in front of the actor
    /* 0xDC */ f32 hitRadiusOverHeight;  // hitRadius / hitHalfHeight, 0 if either was 0 in actor_update_hit_ratios; some actors store 1.0
    /* 0xE0 */ f32 hitHeightOverRadius;  // hitHalfHeight / hitRadius, 0 if either was 0 in actor_update_hit_ratios; some actors store 1.0
    /* 0xE4 */ s16 collisionRadius;  // 0 turns collision with other actors off; the other actor needs 2 or more
    /* 0xE6 */ s16 collisionHalfHeight;  // half height of the collision volume
    /* 0xE8 */ s16 collisionCenterY;  // centre of the collision volume above y_position
    u16 unkEA;
    /* 0xEC */ f32 collisionRadiusOverHeight;  // collisionRadius / collisionHalfHeight, 0 if either was 0 in actor_update_collision_ratios; some actors store 1.0
    /* 0xF0 */ f32 collisionHeightOverRadius;  // collisionHalfHeight / collisionRadius, 0 if either was 0 in actor_update_collision_ratios; some actors store 1.0
    s32 movementControl;
    s32 noShoveFlags;  // flags
    s32 hitVoice;
    /* 0x100 */ u8  movementAnimationFlags;  // set by animation events and tested on landing
    u8  unk101;  // flags
    u8  unk102;
    u8  unk103;
    /* 0x104 */ u8  stunned; //unk104;
    /* 0x105 */ u8  actionPhase;  // next phase of the action record to play, 0 to 2; 3 when none is left or to cut the action short
    /* 0x106 */ u8  actionIndex;  // record in the model's action table, from actor_find_action_by_kind; 0 also if none fits
    u8  hasHit;
    /* 0x108 */ u8  lastHitActor;  // index of the actor this one hit last, plus 0x80
    /* 0x109 */ u8  hitReactionParam;  // from the hit reaction, also used by impact handler 13
    /* 0x10A */ u8  lastHitBy;  // index of the actor that hit this one last, plus 0x80; the owner's index if that actor has one; below 0x80 for none
    /* 0x10B */ u8  hitActionFlags;  // set on hit, low bit from the action phase
    /* 0x10C */ s16 actionPhaseTime;  // hundredths of a frame, also a height offset times 100 while carried
    u8  deathActionKind;
    /* 0x10F */ u8  actionFramesLeft;  // set on phase zero, counts down when free of a carrier
    u8  unk_110;
    u8  pad111;
    /* 0x112 */ u16 slideHeading;  // downhill direction, 65536 per turn
    /* 0x114 */ f32 attackMoveTimeLeft;  // in time steps (gActorTimeStep); the attack move ends below 0; 254 or more does not run out
    /* 0x118 */ f32 waterY;  // height of the water here, or of the ground if that has material type 8; 10000 below a surface of type 8; -10000 if none
    /* 0x11C */ f32 previousWaterY;  // waterY of the update before
    /* 0x120 */ s16 minWaterY;  // waterY is raised to at least this, set by a zone; -10000 if none
    /* 0x122 */ u8  spriteSize;  // size of a sprite actor
    u8  unk123;
    u8  owner;  // owner
    /* 0x125 */ u8  immune; // used
    /* 0x126 */ u8  homingTarget;  // index of the actor that a homing actor steers to
    /* 0x127 */ u8  playerIndex;  // 0xFF if not a player
    /* 0x128 */ u8  team;  // 0xFF if none
    u8  pad129[0x3];
    u32 pad12C;
    u32 pad130;
    /* 0x134 */ u8  morph;
    /* 0x135 */ u8  morphDuration;
    u8  unk_136;
    u8  unk137;
    u8  specialCounter;
    u8  idleOverrideSequence;
    u8  idleOverrideUpdates;
    u8  unk_13B;
    /* 0x13C */ u8  carriedActor;  // index + 100 of the actor this one carries or of its rider, 0 if none
    /* 0x13D */ u8  carrierActor;  // index + 100 of the actor that carries this one, 0 if none or if it rides; scripts can store values below 100
    /* 0x13E */ u8  yawFromCarrier;  // facingAngle less the carrier's, 256 per turn
    /* 0x13F */ u8  spawnIndex;  // index of its record in gSpawnRecords and of its path in gSpawnPaths, 0xFF if none; equals the index in gActors only for players
    u8  unk140;
    u8  pad141[0x3];
    /* 0x144 */ SpawnRecord *spawnRecord;
    f32 unk148;
    /* 0x14C */ f32 xz_scale;
    /* 0x150 */ f32 y_scale;
    /* 0x154 */ f32 targetXzScale;  // xz_scale moves to this by scaleStep
    /* 0x158 */ f32 targetYScale;  // y_scale moves to this by scaleStep
    /* 0x15C */ f32 scaleStep;  // largest change of either scale per update
    u16 shadowSize;
    u8  unk_162;
    u8  pad163;
    /* 0x164 */ f32 extraVelocityX;  // added to the movement (xz_velocity counts half); eased to a push down the slope, 0 on flat ground
    /* 0x168 */ f32 extraVelocityZ;  // as extraVelocityX
    /* 0x16C */ f32 extraVelocity2X;  // second push, added like extraVelocityX; loses 15% per player update, no slope part
    /* 0x170 */ f32 extraVelocity2Z;  // as extraVelocity2X
    f32 unk_174;
    f32 unk_178;
    /* 0x17C */ f32 ceilingY;  // lowest downward-facing surface above the actor, 20000 if none
    /* 0x180 */ f32 groundY;  // height of the ground below the actor, -10000 if none
    /* 0x184 */ u32 groundMaterial;  // material word of the ground triangle; the low five bits are the type
    /* 0x188 */ void *groundTriangle;  // NULL when the query copies the corners into groundVertices
    /* 0x18C */ s16 groundVertices[3][3];  // corners of the ground triangle: x, y, z each
    /* 0x19E */ u16 groundTriangleIndex;  // index of the ground triangle in the level's list, or in the list of the model stood on for layer 3
    /* 0x1A0 */ u16 groundObjectIndexPlusOne;  // layer 2 placement index plus one, zero for none
    /* 0x1A2 */ u16 groundLayer;  // collision layer the ground was found on, 0 to 3
    s16 boxFrontX;
    s16 boxFrontY;
    s16 boxFrontZ;
    s16 boxTopY;
    s16 boxPointAX;
    s16 boxPointAY;
    s16 boxPointAZ;
    s16 boxPointBX;
    s16 boxPointBY;
    s16 boxPointBZ;
    s8  boxForward[3];
    u8  pad1BB;
    s16 jointPointX;  // joint plus an offset along Y, or actor position
    s16 jointPointY;
    s16 jointPointZ;
    u8  pad1C2[0x2];
    s32 events;
    /* 0x1C8 */ u8  representationIndex;  // last applied entry of representationModels; 0 at spawn
    /* 0x1C9 */ u8  representationOverride;  // 0 for automatic, else entry + 1; 0xFF asks for a reset
    /* 0x1CA */ u8  health;
    u8  unk1CB;
    /* 0x1CC */ f32 fallStartY;  // height that falls are measured from; 70000 or 1000000 forces a long fall, -100000 prevents one
    s8  wantedBlendTime;
    /* 0x1D1 */ s8  aimPitch;  // 200/65536 turn per unit, positive is down
    u16 pad1D2;
    /* 0x1D4 */ f32 (*jointMatrices)[4][4];  // one 4x4 matrix per joint, NULL while not drawn; actor_matrices_to_fixed turns them into fixed-point Mtx in place
    /* 0x1D8 */ f32 (*savedJointMatrices)[4][4];  // previous pose for moving platforms
    u8  unk_1DC;  // 0xFF at the start
    /* 0x1DD */ u8  ambientColor[3];  // red, green, blue; ambient light of the last draw, smoothed over time
    u8  unk_1E0[3];
    /* 0x1E3 */ u8  textBoxActive;  // set on text_box_create and cleared at the end of the normal fade
    /* 0x1E4 */ u8  zoneSetId;  // id of the ZoneSet in gZoneSets whose pillars limit x and z, 0 for none
    /* 0x1E5 */ u8  moveTurnStep;  // largest turn of moveAngle per time step (gActorTimeStep), 256 per turn
    /* 0x1E6 */ u8  faceTurnStep;  // largest turn of facingAngle per time step (gActorTimeStep), 256 per turn
    /* 0x1E7 */ u8  moveTurnStepLow;  // low byte of moveTurnStep
    /* 0x1E8 */ u8  faceTurnStepLow;  // low byte of faceTurnStep; actor_turn_towards adds it to any step it is given
    u8  pad1E9;
    /* 0x1EA */ u16 maxTurnStepChange;  // how far a turn step may differ from the last one, per time step (gActorTimeStep), 65536 per turn; 0 for no limit
    /* 0x1EC */ u16 lastTurnStep;  // last signed turn of moveAngle, 65536 per turn
    u8  pad1EE[0x2];
    u32 pad1F0;
    f32 unk1F4;
    f32 unk_1F8;
    /* 0x1FC */ u8  motionFlags;  // 1 animation travel valid, 2 animation restarted, 4 animation looped, 8 skip the next move
    /* 0x1FD */ u8  animationEndTurn;  // heading change when the animation ends, 1/256 turn
    /* 0x1FE */ u8  firstJointAmount;
    /* 0x1FF */ u8  firstJointMode;
    /* 0x200 */ s8  firstJointTicks;
    /* 0x201 */ s8  firstJointRange;
    /* 0x202 */ u8  firstJointSpreadAndStep[0x2];
    /* 0x204 */ s16 secondJointAmount;
    /* 0x206 */ u8  secondJointMode;
    /* 0x207 */ u8  secondJointTicks;
    /* 0x208 */ s8  secondJointRange;
    /* 0x209 */ u8  secondJointStep;
    u8  unk_20A;
    /* 0x20B */ u8  visibleWithIds[4];  // unique ids of actors; this actor counts as visible when one of them is
    /* 0x20F */ u8  pathNode;  // node the actor walks to next or stands at, index in gPathNodes; 0xFF if none
    /* 0x210 */ u8  previousPathNode;  // the node before pathNode, 0xFF if none
    /* 0x211 */ u8  goalPathNode;  // last node of the walk, index in gPathNodes; 0xFF if none
    u8  pathNodeHints[0x2];  // node to avoid and last nearest node, respectively
    s16 unk214;
    /* 0x216 */ s16 goalPathDistance;  // path length from pathNode to goalPathNode; no meaning while goalPathNode is 0xFF
    /* 0x218 */ ActorScriptCommand *scriptCommand;  // next command or label, NULL starts the script for scriptKey
    u16 scriptTimer;
    /* 0x21E */ u8  pathPointIndex;  // point the actor goes to: entry + 1 of gSpawnPaths[spawnIndex]
    /* 0x21F */ u8  pathPointLimit;  // one past the last point; 0 for the whole path
    /* 0x220 */ u8  firstPathPoint;  // lowest value of pathPointIndex
    /* 0x221 */ s8  pathStep;  // thrown objects reuse this as an actor slot, -1 for none
    /* 0x222 */ u8  scriptTarget;  // index in gActors
    /* 0x223 */ u8  moveMode;  // how the running script command moves the actor: 0 to a path point, 1 chase, 2 flee, 3 charge, 4 jump to a path point, 5 orbit a path point, 6 orbit the target, 8 stand without gravity, 9 and 0xC go to the target, 0xA patrol, 0xD turn, 0xE chase in flight, 0xF chase outside the area, 0x10 intercept, 0x11 zigzag
    s16 unk224;
    u8  unk226;  // tilt scale; for path flyers the height-tracking width (0 off, 0xFF falls)
    u8  pad227;
    /* 0x228 */ u8  inputBlockTime;  // time left without player input, counted down by gFrameSteps (1/30 s)
    /* 0x229 */ u8  sightHeight;  // units of 8; 0 any height, 0xFF same as sightRange
    /* 0x22A */ u8  nearBlockedHeight;  // units of 8; no near check while the height to actor 0 is less than this; 0 unused
    s8  unk22B;
    /* 0x22C */ u16 moveFlags;  // 1 orbit place follows the target's facing, 4 snap to the path point on arrival, 8 move in three dimensions, 0x10 stand still on the ground, 0x80 end the chase at another ground height, 0x100 respawned, 0x200 placed
    /* 0x22E */ u16 sightDelay;  // time until the sight and near checks run again, counted down by gFrameSteps (1/30 s); stands still in moveMode modes 1, 2, 3 and most of 6
    u8  pad230;
    /* 0x231 */ u8  interceptSpeed;  // speed assumed when leading the target (moveMode 0x10)
    /* 0x232 */ u8  scriptKey;  // key of the script that starts when scriptCommand is NULL, see actor_find_script_command; the running script can be another one
    /* 0x233 */ u8  sightScriptKey;  // script started when actor 0 is seen; 0 off. With taskAttributes bit 0 also when actor unk_25B is inside the circle of path entry 0
    /* 0x234 */ u8  nearScriptKey;  // script started when the target is within nearRange and nearAngle; 0 off
    /* 0x235 */ u8  wideSightScriptKey;  // used instead of sightScriptKey, with a cone three times as wide; 0 off
    /* 0x236 */ u8  nearRange;  // units of 8; 0 uses defaultNearRange, 0xFF any distance
    /* 0x237 */ u8  nearAngle;  // full width of the near check, 1/256 turn; 0 turns the near check off
    /* 0x238 */ u8  stunEndScriptKey;
    /* 0x239 */ u8  hitRuleSet;  // low 7 bits: row of gActorHitRuleSets and gActorHitRuleCounts, 0 none
    /* 0x23A */ u8  pendingStunScriptKey;
    /* 0x23B */ u8  hitActionOverride;  // action that picks this actor's reaction when it is hit, in place of that of the hit; 0 off
    /* 0x23C */ u8  defaultNearRange;  // units of 8; used when nearRange is 0
    /* 0x23D */ u8  sightRange;  // units of 8; 0xFF no own limit, sight then ends at 10000 units
    /* 0x23E */ u8  arrivalDistance;  // units of 8; the path point counts as reached inside it
    /* 0x23F */ u8  soughtRange;  // units of 8; range of the search for soughtId
    /* 0x240 */ u8  soughtId;  // model id of the actors looked for
    /* 0x241 */ u8  foundScriptKey;  // script started when an actor with soughtId is seen; 0 off
    /* 0x242 */ u8  foundActorScriptKey;  // script the found actor starts; 0 none
    u8  pad243;
    /* 0x244 */ u16 wantedAnimation;  // animation id actor_update_wanted_animation plays
    /* 0x246 */ u8  animationRateControl;  // low 5 bits: bits 8 to 12 of a value; 0x80 value / 2560 is the rate, else xz_velocity is divided by the value; 0x20, 0x40 flags; 0xFF stopped
    /* 0x247 */ u8  acceleration;  // tenths, added to xz_velocity per time step (gActorTimeStep); value / 10 is also the animation rate while standing
    /* 0x248 */ u8  deceleration;  // tenths, taken from xz_velocity per time step (gActorTimeStep)
    /* 0x249 */ u8  animationRateControlLow;  // bits 0 to 7 of the value in animationRateControl
    /* 0x24A */ u8  sharpTurnScriptKey;  // script started when a fast actor must turn more than maxTurn; 0 off
    u8  pad24B;
    /* 0x24C */ u8  landedOnScriptKey;  // script started when a player's slam (unkA9 2) lands on this actor; 0 off. An ordinary landing does not start it
    u8  unk24D;
    /* 0x24E */ u8  wallScriptKey;  // script started when the collision check moves the actor in x or z; 0 off; cleared then and whenever an animation starts
    /* 0x24F */ u8  turnAnimationSet;  // row + 1 of gTurnAnimationSets, 0 none
    /* 0x250 */ u8  turnAnimationRate;  // low 7 bits: rate of the turn animation
    /* 0x251 */ u8  scriptState;  // actor_script_set_state
    /* 0x252 */ u8  fallAction;  // action that picks the reaction once the actor is more than fallActionHeight below fallStartY; 0 none
    /* 0x253 */ u8  fallActionHeight;  // units of 8
    /* 0x254 */ u8  hitPlayerScriptKey;  // script started when its attack hits an actor with interaction_state 1; 0 off
    /* 0x255 */ u8  dropScriptKey;  // script started when the ground falls away by dropHeight; 0 off
    /* 0x256 */ u8  dropHeight;  // units of 8
    /* 0x257 */ u8  orbitStep;  // 1/256 turn added to the orbit angle per update
    /* 0x258 */ u8  orbitRadius;  // units of 16
    u8  pad259;
    u8  unk_25A;
    u8  unk_25B;
    s32 taskAttributes;
    /* 0x260 */ void *morphBlend;  // blend between two vertex sets of the model: amount, rate and the two set numbers, 12 bytes; NULL for most models
    void *hitVertices;  // world vertices of the collision triangles, NULL for none
    void *hitTriangleBounds;  // four s16 for each of those triangles: lowest x, lowest z, highest x, highest z (actor_build_vertices)
    void *hitTriangleHeights;  // two s16 for each of those triangles: lowest y, highest y (actor_build_vertices)
    /* 0x270 */ f32 scaledRadius;  // model radius times xz_scale
    /* 0x274 */ u8  platformIndexPlusOne;  // actor this one stands on, 0 if none
    /* 0x275 */ u8  touchedIndexPlusOne;  // last actor whose triangles the collision check met, 0 if none
    /* 0x276 */ u8  tileMotion;  // what drives tileOffsets while unk282 is not 0: 0 circles, 1 scrolls, 2 aims at attached model 0x2B, 3 centres, 4 swings, 5 set angles, 6 fixed
    u8  pad277;
    u16 unk278;  // look state; kind of a spawned object
    /* 0x27A */ s16 tileOffsets[4];  // [0] and [1] s, [2] and [3] t of texture tiles 5 and 4, quarter texels
    u16 unk282;  // look timer; countdown of a spawned object
    s8  unk284;  // 0x284-0x287: look offset steps
    s8  unk285;
    s8  unk286;
    s8  unk287;
    /* 0x288 */ u8  soundTableIndex;  // index in gActorSoundTables
    u8  pad289[0x3];
    /* 0x28C */ void *representationVertices[7][2]; // vertex buffers, one per frame, for each entry of representationModels
    /* 0x2C4 */ u8  *representationModels;  // model ids
    /* 0x2C8 */ u8  automaticRepresentationCount;  // entries the distance to the view can select
    /* 0x2C9 */ u8  representationCount;  // all entries
    /* 0x2CA */ s8  lookYaw;  // 1/256 turn, yaw of the first joint turned to the look target; added to the facing angle in the sight checks
    /* 0x2CB */ s8  bounceFactor;  // percent of the fall speed kept on landing
    /* 0x2CC */ s32 impactSound;  // sound event for landing and wall hits, 0 none
    /* 0x2D0 */ AnimationPlayback *animation;  // playback state (time, speed, length), 0x3E0 bytes
    /* 0x2D4 */ u8  *groundShadow;  // effect 0x4B: textured square laid on the ground below the actor, smaller and fainter with height (model 0x4D: fades in to full instead)
    f32 unk_2D8[3];
    union {
        s32 w;
        s16 h[2];
    }   unk2E4;
    s32 unk2E8;
    s32 unk2EC;
    u8  pad2F0[0x4];
    /* 0x2F4 */ void *attachedEffects;  // list head: actor_attach_effect adds, attached_effect_find finds, attached_effect_remove removes
    u16 lookAndAnimationFlags;  // low three bits select the look mode
    /* 0x2FA */ u8  visibleFlags;  // the actor is updated only while this is not 0: 1 a view may show it or a player is near path entry 0 (always for players), 0x80 kept on by a script
    u8  poseFlags;
    /* 0x2FC */ u8  forcedHiddenViews;  // one bit per view, added to hiddenViews when the actor is drawn
    /* 0x2FD */ u8  snapUpdates;  // updates left in which fades and lights jump to their goal; 2 for a new actor
    u8  unk_2FE;  // 1 once actor_draw_model has drawn the actor
    /* 0x2FF */ u8  hasUpdated;  // 0 until the first update; while it is 0 animations start without a blend
    /* 0x300 */ u8  moved;  // 1 if the last update changed the position
    /* 0x301 */ u8  lightCounts[0x3];  // [0] most lights the buffers hold, [1] lights of the last draw without the ambient one (bit 7: the shared gBlackLight is one of them)
    /* 0x304 */ void *viewLights[4];  // light buffers, one per view, 0x60 bytes per light
    /* 0x314 */ void *ambientLight;  // ambient light, 8 bytes per frame buffer
    /* 0x318 */ Camera *camera;
    /* 0x31C */ ActorExtension *extension;  // extra 0x1C0-byte state; NULL for most actors
    u8  pad320[0x4];
    /* 0x324 */ void *lookJoints;  // up to three joints that turn to a look target: yaw, pitch and speeds of each, 0x48 bytes; NULL if the model has none
    s8  teamPlusOne;  // team + 1, 0 if none
    u8  pad329[0x3];
};

/* Blend of a view between two camera set-ups, part of Camera. */
typedef struct CameraBlend {
    /* 0x0 */ u16 stage;  // 0 no blend, 1 to be set up, 2 running
    /* 0x4 */ Vec3f startLookAt;  // lookAt at the start, taken from focus
    /* 0x10 */ Vec3f endLookAt;  // lookAt at the end: x and z of the followed actor, y from camera_update_look_at_height
    /* 0x1C */ f32 startDistance;
    /* 0x20 */ f32 startYaw;  // degrees
    u8  pad24[0x4];
    /* 0x28 */ f32 endDistance;
    /* 0x2C */ f32 endYaw;  // degrees, 999 when not set
    u8  pad30[0x4];
    /* 0x34 */ f32 endYawOffset;  // degrees
    /* 0x38 */ f32 endPitchOffset;  // degrees
    /* 0x3C */ f32 fraction;  // 0 at the start, 1 at the end
    /* 0x40 */ u16 duration;  // 1/60 s
} CameraBlend;

/*
 * Save slots of the camera: savedMovementMode and the other 21-entry tables. The debug
 * ROM labels the entries of two of them.
 */
enum {
    CAMERA_SLOT_NORMAL = 0,
    CAMERA_SLOT_AIM,
    CAMERA_SLOT_ZONES,
    CAMERA_SLOT_TRANSPORT,
    CAMERA_SLOT_ANIMATION,
    CAMERA_SLOT_PAUSE,
    CAMERA_SLOT_RAIL,
    CAMERA_SLOT_ZONE_FLAGS,
    CAMERA_SLOT_PICKED_UP,
    CAMERA_SLOT_DOOR,
    CAMERA_SLOT_CUTSCENE,
    CAMERA_SLOT_DEBUG,
    CAMERA_SLOT_FIXED,
    CAMERA_SLOT_SFLY,
    CAMERA_SLOT_GUIDE_RAIL,
    CAMERA_SLOT_BEHIND_BACK,
    CAMERA_SLOT_BOMB,
    CAMERA_SLOT_TASK,
    CAMERA_SLOT_ROB_MODES,
    CAMERA_SLOT_ON_LADDER
};

/* Camera of one view; cameras_init_level allocates one per view behind gCameras. The
 * debug ROM's inspector labels some of the members: docs/evidence/names/README.md. */
struct Camera {
    /* 0x000 */ u16 movementModeIndex;  // number of the bit set in movementMode
    /* 0x002 */ u16 savedMovementModeIndex[21];  // one per save slot
    /* 0x02C */ s32 movementMode;  // one bit; selects the function that moves the camera
    /* 0x030 */ s32 savedMovementMode[21];  // one per save slot
    /* 0x084 */ s32 availableModes;  // flags
    /* 0x088 */ s32 unk88[21];
    /* 0x0DC */ s32 motion;
    /* 0x0E0 */ s32 unkE0[21];
    /* 0x134 */ s32 angleOffsetPreset;  // row of gCameraAngleOffsetPresets, the settings for pitchOffset and yawOffset
    /* 0x138 */ s32 savedAngleOffsetPreset[21];  // one per save slot
    /* 0x18C */ f32 verticalOffset;  // upward shift of position and lookAt, world units
    /* 0x190 */ f32 targetVerticalOffset;  // value verticalOffset moves to
    /* 0x194 */ f32 sideOffset;  // shift of position and lookAt to the left of the view, world units; negative to the right
    /* 0x198 */ f32 targetSideOffset;  // value sideOffset moves to
    /* 0x19C */ f32 fovOffsetX;  // degrees added to the field of view of GameRenderView.baseFovX; below 0 zooms in
    /* 0x1A0 */ f32 fovOffsetY;  // the same for GameRenderView.baseFovY
    /* 0x1A4 */ f32 targetFovOffsetX;  // value fovOffsetX moves to
    /* 0x1A8 */ f32 targetFovOffsetY;  // value fovOffsetY moves to
    /* 0x1AC */ u8  pad1AC[0x8];
    /* 0x1B4 */ s16 distancePreset;  // row of gCameraDistancePresets: targetDistance and defaultHeight; button 0x8 goes down to the next allowed one and from the lowest back to 3, but does nothing at 1
    /* 0x1B6 */ s16 savedDistancePreset[21];  // one per save slot
    /* 0x1E0 */ s16 allowedPresets;  // bit n set: distancePreset n can be chosen with the button
    /* 0x1E2 */ s16 savedAllowedPresets[21];  // one per save slot
    /* 0x20C */ s16 savedSlotUsed[21];  // 1 while the save slot holds a copy
    /* 0x236 */ u8  pad236[0x2];
    /* 0x238 */ s32 lastFrame;
    /* 0x23C */ u8  snapUpdates;  // while not 0 the camera jumps to its goals with no smoothing; 1 less each camera update, only 1 is ever set
    /* 0x23D */ u8  viewIndex;  // index of this view in gCameras and in the per-view tables
    /* 0x23E */ u8  actorContext;  // mode of the actor's extension, its currentAction
    /* 0x23F */ u8  unk23F;
    /* 0x240 */ s32 specialMoveFlags;
    /* 0x244 */ s16 secondActorIndex;  // 0 when there is none
    /* 0x246 */ u8  pad246[0x2];
    /* 0x248 */ Actor *secondActor;  // focus is the middle of this and actor
    /* 0x24C */ f32 distanceSpeedXZ;
    /* 0x250 */ f32 distanceSpeedY;
    /* 0x254 */ u8  pad254[0x4];
    /* 0x258 */ f32 distanceVelocity;
    /* 0x25C */ f32 heightVelocity;
    /* 0x260 */ u8  pad260[0x4];
    /* 0x264 */ f32 rollVelocity;
    /* 0x268 */ u8  pad268[0x4];
    /* 0x26C */ f32 slackenFactor;
    /* 0x270 */ u8  pad270[0x2];
    /* 0x272 */ s16 cameraPointIndex;  // entry of gCameraPoints used by the fixed camera, -1 for none
    /* 0x274 */ s16 fixedTransitionStatus;
    /* 0x276 */ u8  pad276[0x2];
    /* 0x278 */ f32 fixedMaxDistance;  // the fixed camera stays put until lookAt is farther away than this
    /* 0x27C */ Vec3f unk_27C;
    /* 0x288 */ Vec3f fixedPosition;  // position of the camera point in use
    /* 0x294 */ u8  pad294[0x4];
    /* 0x298 */ s16 actorMoved;  // 1 if the actor is not where it was last frame; always 0 in movementMode 0x100
    /* 0x29A */ u8  pad29A[0x2];
    /* 0x29C */ f32 swayPhase;  // radians; its sine drives roll while the camera sways
    /* 0x2A0 */ f32 lookAtVelocityY;  // velocity of lookAt.y in the smoothing
    /* 0x2A4 */ Vec3f focus;  // x and z ease to the actor, or to the middle of two actors, and are copied to lookAt; lookAt.y does not come from it; in scenes it is the point looked at
    /* 0x2B0 */ Vec3f previousActorPosition;  // position of the followed actor at the end of the last frame
    /* 0x2BC */ Vec3f lookAt;  // the point the camera looks at, world units
    /* 0x2C8 */ Vec3f previousLookAt;  // lookAt of the frame before
    /* 0x2D4 */ u8  pad2D4[0xC];
    /* 0x2E0 */ Vec3f savedLookAt;  // lookAt before the view offsets are added; put back at the start of the next frame unless snapUpdates or movementMode bit 0x400000 is set; not a save slot
    /* 0x2EC */ Vec3f savedPosition;  // position before the view offsets are added; put back like savedLookAt; not a save slot
    /* 0x2F8 */ Vec3f position;
    /* 0x304 */ Vec3f previousPosition;  // position of the frame before
    /* 0x310 */ u8  pad310[0x34];
    /* 0x344 */ f32 height;  // height of position above baseY; 5 while the camera is held 5 above the water
    /* 0x348 */ f32 targetHeight;  // height above baseY the camera moves to
    /* 0x34C */ f32 defaultHeight;  // in movementMode 1, 2, 8, 0x400 and 0x800 targetHeight is set to this each frame, unless the zone gives a height
    /* 0x350 */ u8  pad350[0x4];
    /* 0x354 */ f32 baseY;  // level that the camera height is measured from; usually the floor or water under the camera, or focus.y if that is higher; lookAt.y in movementMode 0x100
    /* 0x358 */ f32 unk358;  // previous unk35C
    /* 0x35C */ f32 unk35C;  // floor
    /* 0x360 */ f32 waterY;  // y of the water surface, or of the floor if that has material type 8; -10000 if none, 10000 below a surface of type 8; replaced by waterYOverride
    /* 0x364 */ f32 waterYOverride;  // water level that replaces waterY, from a zone or view command 9; -10000 when there is none
    /* 0x368 */ s16 controllerIndex;  // controller whose newly pressed buttons are read while actorContext is not 0; always the same as viewIndex
    /* 0x36A */ u16 pressedButtons;  // buttons that went down this frame; some bits are masked or forced
    /* 0x36C */ OSContPad *controller;
    /* 0x370 */ f32 distance;  // horizontal distance from lookAt to position
    /* 0x374 */ f32 targetDistance;  // horizontal distance the camera moves to; in movementMode 0x80 the full distance
    /* 0x378 */ u8  pad378[0x4];
    /* 0x37C */ f32 yaw;  // degrees, direction from lookAt to the camera
    /* 0x380 */ f32 viewYaw;  // degrees, yaw less yawOffset; the one the drawing code uses
    /* 0x384 */ f32 controlYaw;  // degrees; reference yaw for stick input; 999: use yaw
    /* 0x388 */ f32 pitch;  // degrees, negative when the camera looks down; pitchOffset is already taken off, as in viewYaw, not as in yaw
    /* 0x38C */ f32 addedPitch;
    /* 0x390 */ f32 relativeYaw;  // degrees, 0 to 360, 0 when the camera is behind the actor; in zone sub-types 10 and 14 yaw less the direction from focus to the point of the zone
    /* 0x394 */ u8  pad394[0x4];
    /* 0x398 */ f32 pitchRadians;  // pitch in radians
    /* 0x39C */ f32 yawRadians;  // yaw in radians
    /* 0x3A0 */ f32 viewYawRadians;  // viewYaw in radians
    /* 0x3A4 */ f32 returnYaw;  // degrees; yaw the camera takes when a scene ends without a blend; -1 at the start of a scene; gCameraSceneReturnYaw replaces it when not 999
    /* 0x3A8 */ f32 pitchOffset;  // degrees added to the pitch of the view matrix
    /* 0x3AC */ u8  pad3AC[0x8];
    /* 0x3B4 */ f32 followRate;  // rate of the smoothing of distance and height; a quarter of it for focusFollowFraction
    /* 0x3B8 */ f32 followResponse;  // response of the same smoothing; a quarter of it for focusFollowFraction
    /* 0x3BC */ u8  pad3BC[0x4];
    /* 0x3C0 */ Vec3f positionVelocity;  // units per second; velocity of position in movementMode 0x40, 0x80 and 0x800000
    /* 0x3CC */ s16 actorIndex;
    /* 0x3CE */ u8  pad3CE[0x2];
    /* 0x3D0 */ Actor *actor;  // the actor the camera follows
    /* 0x3D4 */ ActorExtension *actorExtension;  // extension of that actor
    /* 0x3D8 */ u8  pad3D8[0x4];
    /* 0x3DC */ f32 swimLockedYaw;
    /* 0x3E0 */ f32 fixedZoneAngleRadians;
    /* 0x3E4 */ u8  pad3E4[0x4];
    /* 0x3E8 */ u8  collisionFree;  // 0 when the collision step hit something this frame; 1 when it did not or was skipped
    /* 0x3E9 */ u8  pad3E9[0x3];
    /* 0x3EC */ f32 swingAngle;  // degrees to turn round lookAt to get past what hides it
    /* 0x3F0 */ s16 closeUpTicks;  // 1/60 s left with targetDistance 150 because the view is blocked on both sides; starts at 30
    /* 0x3F2 */ u8  pad3F2[0x2];
    /* 0x3F4 */ f32 distanceBeforeCloseUp;  // targetDistance kept while closeUpTicks runs, -1 when nothing is kept
    /* 0x3F8 */ f32 heightBeforeCloseUp;  // targetHeight kept while closeUpTicks runs, -1 when nothing is kept
    /* 0x3FC */ Vec3f swingVelocity;  // velocity of position while the camera swings round something that hides the view
    /* 0x408 */ u8  pad408[0x1C4];
    /* 0x5CC */ f32 controlYawFraction;  // 0 to 1, share of the way controlYaw moves to yaw per step; grows by 0.006 each step, at 1 controlYaw becomes 999
    /* 0x5D0 */ f32 clampYAngle;
    /* 0x5D4 */ f32 clampYTop;
    /* 0x5D8 */ f32 clampYBottom;
    /* 0x5DC */ f32 panButtonYaw;
    /* 0x5E0 */ u8  pad5E0[0x8];
    /* 0x5E8 */ f32 yawOffset;  // degrees added to the yaw of the view matrix
    /* 0x5EC */ f32 roll;  // degrees
    /* 0x5F0 */ s32 specialFlags;  // flags
    /* 0x5F4 */ u8  pad5F4[0x4];
    /* 0x5F8 */ s16 sideHitsClear;
    /* 0x5FA */ s16 verticalHitsCounter;
    /* 0x5FC */ s16 clearDepthFrames;  // frames for which rowDepths is cleared and not scanned
    /* 0x5FE */ s16 blockedTicksLeft;  // counts down from 60 (1 s) in 1/60 s while both sides are blocked; at 0 the camera is put on the actor
    /* 0x600 */ u8  distanceBlocked;  // 1 when a wall shortened targetDistance this frame
    /* 0x601 */ u8  pad601[0x3];
    /* 0x604 */ f32 freeDistance;  // distance to the wall less 12 or 16, at least 50; targetDistance when none is hit
    /* 0x608 */ u8  pad608[0x4];
    /* 0x60C */ f32 depthScanRadius;  // pixels to each side of lookAt that are scanned, smoothed
    /* 0x610 */ f32 unk_610;
    /* 0x614 */ Vec3f *activeFacedPoint;  // &facedPoint, or NULL when it is not used
    /* 0x618 */ Vec3f facedPoint;  // world point the camera faces across the actor: yaw is kept on the far side of the actor from it (movementMode 0x400)
    /* 0x624 */ u8  pad624[0x4];
    /* 0x628 */ s32 unk_628;
    /* 0x62C */ f32 unk_62C;
    /* 0x630 */ f32 autoRotateVelocity;  // velocity of yaw while camera_move_face_point turns the camera
    /* 0x634 */ u8  pad634[0xC];
    /* 0x640 */ s32 attributes;
    /* 0x644 */ s32 floorTriangle;  // cleared when the query copies the corners into floorVertices
    /* 0x648 */ s32 floorVertices;  // the 3 corners of floorTriangle, 9 s16; this is the first word
    /* 0x64C */ u8  pad64C[0x10];
    /* 0x65C */ f32 pitchOffsetVelocity;
    /* 0x660 */ f32 yawOffsetVelocity;
    /* 0x664 */ f32 unk664;
    /* 0x668 */ f32 unk668;
    /* 0x66C */ f32 unk66C;
    /* 0x670 */ f32 focusFollowFraction;  // 0 to 1, share of the way focus moves to the actor per frame, x and z only
    /* 0x674 */ f32 targetFocusFollowFraction;  // value focusFollowFraction moves to
    /* 0x678 */ f32 focusFollowFractionVelocity;
    /* 0x67C */ f32 nearPlane;
    /* 0x680 */ u8  pad680[0x18];
    /* 0x698 */ s32 unk698;
    /* 0x69C */ u8  pad69C[0x14];
    /* 0x6B0 */ s32 unk6B0;
    /* 0x6B4 */ u8  pad6B4[0x10];
    /* 0x6C4 */ f32 unk_6C4;
    /* 0x6C8 */ s32 zoneCommandApplied;  // 1 while the settings of a zone are in force; sub-types 0xB, 0xD and 0xF do not set it
    /* 0x6CC */ s16 zoneCommandReceived;  // set each frame a zone command comes, else 0
    /* 0x6CE */ u8  pad6CE[0x22];
    /* 0x6F0 */ f32 minHeight;  // lowest targetHeight that a zone allows; used only when maxHeight is not 0 either
    /* 0x6F4 */ f32 maxHeight;  // highest targetHeight that a zone allows; used only when minHeight is not 0 either
    /* 0x6F8 */ f32 maxDistance;  // limit of targetDistance from a zone, 0 for none
    /* 0x6FC */ u32 zoneSubtype;  // subType of the zone; selects what camera_apply_zone does; set to 0xD when the settings of a zone are undone
    /* 0x700 */ s16 zoneIndex;  // entry of gZones that gives the camera settings
    /* 0x702 */ u8  pad702[0x2];
    /* 0x704 */ u32 unk_704;
    /* 0x708 */ u8  pad708[0x4];
    /* 0x70C */ s16 zoneX;  // position of the zone
    /* 0x70E */ s16 zoneY;
    /* 0x710 */ s16 zoneZ;
    /* 0x712 */ s16 zoneRadius;  // radius, half width of a box, or half length of the line of the line camera
    /* 0x714 */ s16 unk_714;
    /* 0x716 */ s16 halfDepth;
    /* 0x718 */ u32 unk_718;
    /* 0x71C */ u32 unk_71C;
    /* 0x720 */ f32 zoneCosPitch;
    /* 0x724 */ f32 zoneSinPitch;
    /* 0x728 */ f32 zoneCosYaw;
    /* 0x72C */ f32 zoneSinYaw;
    /* 0x730 */ s16 zoneCameraHeight;  // used instead of defaultHeight when not 0
    /* 0x732 */ u8  pad732[0x2];
    /* 0x734 */ s32 heldZone;  // zone index | 0x4000 of a zone that stays in force while the camera of view 0 is inside it, even if the actor has left; 0 for none
    /* 0x738 */ s32 lastMagnitudesZone;
    /* 0x73C */ s16 aiming;
    /* 0x73E */ u8  pad73E[0xE];
    /* 0x74C */ f32 offsetX;  // shift of position and lookAt along x, world units
    /* 0x750 */ u8  pad750[0x4];
    /* 0x754 */ f32 offsetZ;  // shift of position and lookAt along z, world units
    /* 0x758 */ u8  pad758[0x8];
    /* 0x760 */ f32 unk_760;  // yaw while bit 0x100 of movementMode is set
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
    /* 0x79C */ f32 offsetVelocityX;
    /* 0x7A0 */ f32 offsetVelocityZ;
    /* 0x7A4 */ u8  pad7A4[0xC];
    /* 0x7B0 */ f32 stretchPhase;  // radians, -pi to pi; the view is stretched by its sine and cosine (under water, in movementMode 0x80000, or with bit 0x8 of specialFlags)
    /* 0x7B4 */ f32 timeStep;  // seconds since the last update; not slowed by gFrameTimeDivisor
    /* 0x7B8 */ s32 distanceChangeTicks;  // 1/60 s left of a change of distance; the preset button waits for 0
    /* 0x7BC */ f32 centerBias;
    /* 0x7C0 */ f32 targetCenterBias;
    /* 0x7C4 */ u8  pad7C4[0x4];
    /* 0x7C8 */ f32 yawVelocity;  // degrees per second; only for the turn of yaw to behind the actor in movementMode 8
    /* 0x7CC */ s32 forcedButtonDelay;  // frames until button 0x10 is forced down for the player (actor modes 3 and 0x1A); 2 in other modes, 1 while it is forced
    /* 0x7D0 */ f32 sideOffsetVelocity;
    /* 0x7D4 */ f32 verticalOffsetVelocity;
    /* 0x7D8 */ f32 stretchAmplitudeVelocity;
    /* 0x7DC */ f32 stretchAmplitude;
    /* 0x7E0 */ f32 spinDirection;  // 1 or -1, picked at random; way the camera turns while gFrameTimeDivisor is not 0
    /* 0x7E4 */ u8  placedViewActive;  // 1 while camera_update_front_view runs a scene camera in front of the actor, facing it (actor mode 0x2A)
    /* 0x7E5 */ u8  pad7E5;
    /* 0x7E6 */ u16 alignBehindCounter;
    /* 0x7E8 */ f32 cameraRadius;
    /* 0x7EC */ u8  pad7EC[0x8];
    /* 0x7F4 */ CameraBlend blend;
    /* 0x838 */ f32 blendEndHeight;  // camera height at the end of the blend
    /* 0x83C */ f32 blendStartHeight;  // camera height at the start of the blend
    /* 0x840 */ s16 blendTicksLeft;  // 1/60 s left of the blend
    /* 0x842 */ u8  pad842[0x2];
    /* 0x844 */ f32 ladderYawVelocity;
    /* 0x848 */ u8  unk_848;
    /* 0x849 */ u8  pad849;
    /* 0x84A */ s16 aimTimeouts;
    /* 0x84C */ u8  aimOnTarget;
    /* 0x84D */ u8  viewAnimationStage;  // 0 none, 1 start, 2 playing; moves on only in the first-person view
    /* 0x84E */ u8  viewAnimationFrame;
    /* 0x84F */ u8  unk_84F;
    /* 0x850 */ s32 viewAnimation;  // entry of gCameraViewAnimations and gCameraViewAnimationLengths
    /* 0x854 */ f32 animationRoll;  // degrees, sum of the animation frames; fades out when none plays
    /* 0x858 */ f32 animationPitch;  // degrees, the same
    /* 0x85C */ f32 animationYaw;  // degrees, the same
    /* 0x860 */ f32 deltaX;
    /* 0x864 */ f32 deltaY;
    /* 0x868 */ f32 deltaZ;
    /* 0x86C */ f32 pitchOverride;  // degrees, used in movementMode 0x80 instead of the pitch of the actor; 999 for none
    /* 0x870 */ u8  lineOffsetDirection;  // side on which the camera keeps off the line: 0 and 1 to the sides, 2 forward, 3 back
    /* 0x871 */ u8  pad871[0x3];
    /* 0x874 */ f32 lineOriginX;  // start of the line through the zone that the camera moves along
    /* 0x878 */ f32 lineOriginY;
    /* 0x87C */ f32 lineOriginZ;
    /* 0x880 */ u8  pad880[0x18];
    /* 0x898 */ f32 lineFollowRate;  // rate of the smoothing of position in the line camera
    /* 0x89C */ f32 lineFollowResponse;  // response of the same smoothing
    /* 0x8A0 */ u8  pad8A0[0x14];
    /* 0x8B4 */ f32 lastGunRecoil;
    /* 0x8B8 */ u8  depthRowValid;  // 0 when lookAt is off the right or bottom edge; then no row is copied to rowDepths
    /* 0x8B9 */ u8  unk_8B9;
    /* 0x8BA */ u16 depthRow;  // screen row of lookAt
    /* 0x8BC */ u16 *rowDepths;  // 16-bit depths of screen row depthRow, one per column
    /* 0x8C0 */ u8  pad8C0[0x4];
    /* 0x8C4 */ f32 targetBaseYOffset;  // value baseYOffset moves to, -300 to 300
    /* 0x8C8 */ f32 baseYOffsetVelocity;
    /* 0x8CC */ f32 baseYOffset;  // added to baseY while bit 0x40 of specialFlags is set: up when the actor falls, down when it rises
    /* 0x8D0 */ s32 ropeDirection;
    /* 0x8D4 */ f32 targetYawTurnFraction;  // value yawTurnFraction moves to: 0, 0.5 or 0.75
    /* 0x8D8 */ f32 yawTurnFractionVelocity;
    /* 0x8DC */ f32 yawTurnFraction;  // share of the change of direction between camera and lookAt since the last frame that is added to yaw
    /* 0x8E0 */ f32 recenterYawVelocity;  // velocity of yaw while the camera turns behind the actor
    /* 0x8E4 */ u8  recenterHeldTicks;  // button 0x4: 1 at the press, counts to 15 (1/60 s) while held; keeps its value while the turn goes on after a short press, 0 when no turn runs
    /* 0x8E5 */ u8  pad8E5[0x3];
    /* 0x8E8 */ s32 recenterTicks;  // 1/60 s left to turn behind the actor after button 0x4 is let go; not affected by slow motion
    /* 0x8EC */ u8  recenterDistanceSet;  // 1 while the held button has replaced the distance preset by 300 and 150
    /* 0x8ED */ u8  holdUntilActorMoves;
    /* 0x8EE */ u8  pad8EE[0x2];
    /* 0x8F0 */ f32 railTargetX;
    /* 0x8F4 */ f32 pathVelocityX;
    /* 0x8F8 */ f32 railTargetY;
    /* 0x8FC */ f32 pathVelocityY;
    /* 0x900 */ f32 railTargetZ;
    /* 0x904 */ f32 pathVelocityZ;
    /* 0x908 */ f32 pathFollowRate;  // rate of the smoothing of position on the path
    /* 0x90C */ f32 pathFollowResponse;  // response of the same smoothing
    /* 0x910 */ f32 targetPathFollowRate;  // value pathFollowRate moves to
    /* 0x914 */ f32 targetPathFollowResponse;  // value pathFollowResponse moves to
    /* 0x918 */ f32 pathFollowRateVelocity;
    /* 0x91C */ f32 pathFollowResponseVelocity;
    /* 0x920 */ u16 pathFlags;  // 0x8: y not on the path; 0x10: x, z not on the path; 0x40: faster; 0x4: also sets heldZone; 0x2: slower while buttons 0x7 are held; 1, 2, 4, 0x20 set camera flags
    /* 0x922 */ u8  pad922[0x2];
    /* 0x924 */ f32 pathDistance;  // targetDistance on the path
    /* 0x928 */ f32 railMagnitudeY;
    /* 0x92C */ u8  pathActive;  // 1 while the camera moves along the path nodes
    /* 0x92D */ u8  pad92D[0xB];
    /* 0x938 */ f32 keepOutRadius;
    /* 0x93C */ f32 keepOutX;  // axis of an upright cylinder the camera is pushed out of
    /* 0x940 */ f32 keepOutY;  // y of the same zone; no effect, the push works in x and z only
    /* 0x944 */ f32 keepOutZ;
    /* 0x948 */ u8  keepOutActive;  // set by a zone, cleared after each use
    /* 0x949 */ s8  unk_949;
    /* 0x94A */ u8  pad94A[0x2];
    /* 0x94C */ f32 unk_94C;  // width that unk_95C moves to
    /* 0x950 */ f32 unk_950;  // height that unk_960 moves to
    /* 0x954 */ f32 unk_954;  // velocity of unk_95C
    /* 0x958 */ f32 unk_958;  // velocity of unk_960
    /* 0x95C */ f32 unk_95C;  // width of the box that actor_get_size returns
    /* 0x960 */ f32 unk_960;  // its height
    /* 0x964 */ f32 easedFollowRate;  // followRate while it changes slowly
    /* 0x968 */ f32 easedFollowResponse;  // followResponse while it changes slowly
    /* 0x96C */ f32 yawFollowRate;  // rate of the smoothing of yaw while gMultiplayer is not 0
    /* 0x970 */ f32 yawFollowResponse;  // response of the smoothing of yaw while gMultiplayer is not 0
    /* 0x974 */ f32 targetFollowRate;  // value easedFollowRate moves to
    /* 0x978 */ f32 targetFollowResponse;  // value easedFollowResponse moves to
    /* 0x97C */ f32 targetYawFollowRate;  // value yawFollowRate moves to
    /* 0x980 */ f32 targetYawFollowResponse;  // value yawFollowResponse moves to
    /* 0x984 */ f32 followRateVelocity;
    /* 0x988 */ f32 followResponseVelocity;
    /* 0x98C */ f32 yawFollowRateVelocity;
    /* 0x990 */ f32 yawFollowResponseVelocity;
    /* 0x994 */ f32 focusSideOffset;  // shift of focus to the left of the view, world units; negative to the right
    /* 0x998 */ f32 focusSideOffsetVelocity;
    /* 0x99C */ f32 targetFocusSideOffset;  // value focusSideOffset moves to
};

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

/* Kinds of trigger zone, kindAndShape >> 2. The debug ROM's zone inspector prints a label for each number. */
enum {
    ZONE_KIND_CAMERA = 0,
    ZONE_KIND_CHARACTER_FLAGS,
    ZONE_KIND_SOUND,
    ZONE_KIND_NEUTRAL,
    ZONE_KIND_MINI_SHAPE,
    ZONE_KIND_BADDY_GROUP,
    ZONE_KIND_REFLECTION,
    ZONE_KIND_TUNE_CHANNEL,
    ZONE_KIND_WARP,
    ZONE_KIND_LIGHT_SETUP,
    ZONE_KIND_LIGHT_CONTROL,
    ZONE_KIND_CONTEXT,
    ZONE_KIND_EFFECT,
    ZONE_KIND_CUTSCENE,
    ZONE_KIND_TUNE,
    ZONE_KIND_LIGHT_AMBIENT_LOCAL,
    ZONE_KIND_LIGHT_DIRECTIONAL,
    ZONE_KIND_POINT_GLOW,
    ZONE_KIND_FIRE,
    ZONE_KIND_FLAK,
    ZONE_KIND_BULLET,
    ZONE_KIND_MISSILE,
    ZONE_KIND_DISCO_BALL,
    ZONE_KIND_LASER_TUBE,
    ZONE_KIND_LIGHT_DIRECTIONAL_LOCAL,
    ZONE_KIND_AUDIO_CONTROL
};

/* One trigger zone of the current level's zone table. The shape (kindAndShape & 3) is 0 cylinder, 1 sphere, 2 box, 3 plane. */
typedef struct Zone {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;  // base of a cylinder, box or plane; centre of a sphere
    /* 0x4 */ s16 z;
    /* 0x6 */ s16 halfWidth;  // along x before the yaw; the radius of a cylinder or sphere
    /* 0x8 */ s16 height;  // not used by a sphere
    /* 0xA */ s16 halfDepth;  // along z before the pitch and yaw, box only
    /* 0xC */ f32 pitch;  // degrees
    /* 0x10 */ f32 yaw;  // degrees
    /* 0x14 */ u8  disabled;  // 1 when the volume is skipped
    /* 0x15 */ u8  kindAndShape;  // kind in bits 2-7; shape in bits 0-1: 0 cylinder, 1 sphere, 2 box, 3 plane
    /* 0x16 */ u8  flags;  // 1: actor must be within 5 units of the ground; 4: left out of the volume masks; 8: listed with the planes
    u8  subType;  // mode, the sub-type within the kind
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
    /* 0x24 */ f32 sinPitch;
    /* 0x28 */ f32 cosPitch;
    /* 0x2C */ f32 sinYaw;
    /* 0x30 */ f32 cosYaw;
} Zone;

/* One exponent of the packed 16-bit z-buffer format: z = base + (mantissa << shift). */
typedef struct DepthEncoding {
    s32 shift;
    s32 base;
} DepthEncoding;

/* Camera placement of a cutscene, sent to a view as command 7, 8 or 10 (camera_process_commands). */
typedef struct CameraPacket {
    /* 0x00 */ s32 unk_0;  // 1: 0x20 to 0x28 are angles in degrees; 0 or 2: they are the target
    /* 0x04 */ s32 unk_4;  // entry of gCutsceneState
    /* 0x08 */ f32 fovOffset;  // degrees added to both field of view angles
    /* 0x0C */ f32 returnYaw;  // commands 8 and 10: yaw of the camera after the scene; 999 in command 10: behind the actor
    /* 0x10 */ s32 blendDuration;  // command 10: length of the blend back to the actor, in 1/60 s
    /* 0x14 */ Vec3f position;
    /* 0x20 */ f32 unk_20;  // target x, or roll
    /* 0x24 */ f32 unk_24;  // target y, or pitch
    /* 0x28 */ f32 unk_28;  // target z, or yaw
    /* 0x2C */ f32 unk_2C;  // with a target: roll
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ f32 unk_34;
} CameraPacket;

/* Fixed camera placement; the camera resource read by cameras_init_level is an array of these. */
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
    /* 0x28 */ f32 elapsed;  // -1 after camera_shake_stop resets the shake
    /* 0x2C */ f32 amplitude;
    /* 0x30 */ f32 threshold[4];
    /* 0x40 */ f32 rate[4];
    /* 0x50 */ s32 state;  // 5 when no shake runs; also reached as gCameraShakeStateWords
    /* 0x54 */ Vec3f offset;  // waves 0 to 2, a translation along the view's axes
    /* 0x60 */ f32 roll;  // wave 3, half of it added to the roll
    /* 0x64 */ s32 mode;
} CameraShake;

/*
 * One placed object of the current level, 0xA0 bytes. placed_objects_load allocates gPlacedObjectCount of them behind
 * gPlacedObjects, the level's own placements first and gPlacedObjectExtraCount extra ones last.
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
        u8  b[4];  // lbu of b[3] at 0x1511BE20 and 0x1511F938
    }   settings;  // packed parameters of the update callback
    s32 material;  // surface flags of every triangle when materials is NULL
    s32 *materials;  // surface flags per triangle
    u8  unk_48[0x4];
    /* 0x4C */ u8  hasShadow;  // 0 drops the shadow
    /* 0x4D */ u8  shadowSize;  // in units of 4, times scaleX
    /* 0x4E */ u8  transformSource;  // below 3 its own angles and position, 3 the matrix made at load, 0x65 to 0x7C the position (not the angles) of actor value - 0x64
    u8  flags;
    u16 width;
    u16 depth;
    u16 modelIndex;  // 0x8000 marks a shared level model
    u16 triangleCount;
    u16 firstTriangle;  // in gCollisionTriangles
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
    void (*contact)(struct PlacedObject *, Actor *);
    // the halfwords of all three are read by lh in placed_object_interpolate_packed_path, 0x150BE2F4 to 0x150BE31C
    union {
        s32 w;
        f32 f;
        void *p;
        s16 h[2];
    }   unk_7C;
    union {
        s32 w;
        f32 f;
        s16 h[2];
    }   unk_80;
    union {
        s32 w;
        f32 f;
        s16 h[2];
        void *p;
    }   unk_84;
    u16 fadeRange;
    u8  alpha;
    u8  viewAlpha[4];
    u8  unk_8F;
    u16 range;  // draw distance, 0 for the default
    /* 0x92 */ u8  contactForAllActors;  // 0 calls contact only for actors with a player index
    u8  unk_93;
    /* 0x94 */ void *shadow;  // effect made by ground_shadow_create, NULL for none
    s32 unk_98;
    s32 unk_9C;
} PlacedObject;

/* One music track of a scene. */
typedef struct SceneMusicTrack {
    s16 id;
    u16 volume;
    u16 fade;
} SceneMusicTrack;

/* The music settings of a scene, copied whole by music_start_level. */
typedef struct SceneMusic {
    SceneMusicTrack tracks[2];
    u8  mode;
    u8  unk_D;
} SceneMusic;

/*
 * Header of the current scene, the 76-byte first child of its bank 15 record (gSceneHeader, set by level_load_header).
 * Evidence: docs/evidence/data-layout/us_scene_headers.md
 */
typedef struct SceneHeader {
    /* 0x0 */ u16 farPlane;  // also the default draw distance of placed objects
    /* 0x2 */ u16 nearPlane;
    u8  unk_4;
    u8  color[3];
    u8  mode;  // index into gSkyDrawCallbacks
    u8  selection;  // index into gSkyFaceBases
    u8  initializer;  // index into gLevelInitCallbacks, 0 for none
    u8  updateCallback;  // index into gLevelUpdateCallbacks, 0 for none
    u8  firstDrawCallback;  // index into gLevelFirstDrawCallbacks, 0 for none
    u8  secondDrawCallback;  // index into gLevelSecondDrawCallbacks, 0 for none
    /* 0xE */ u8  cameraInitCallback;  // index into gLevelCameraInitCallbacks, 0 for none
    /* 0xF */ u8  cameraUpdateCallback;  // index into gLevelCameraUpdateCallbacks, 0 for none
    /* 0x10 */ u8  flarePosition;  // index into gLevelFlarePositions, 0 for none
    s8  unk_11;
    u8  lookupCount;  // number of IDs in the record's second child
    u8  unk_13;
    u8  testCameraHeight;  // 1 compares heights with threshold
    u8  unk_15;
    s16 threshold;
    /* 0x18 */ u16 maxGroundSprites;  // entries ground_sprites_create allocates, the last one is a spare
    u16 matrixCount;
    u16 commandCount;  // display-list length, 0 for the default
    u16 shadowLevel;
    u8  unk_20;
    u8  flags;
    u8  unk_22[0x7];
    /* 0x29 */ u8  viewTint;  // gViewTintPresets index, active while bit 0 of specialFlags is set
    u8  unk_2A;
    /* 0x2B */ u8  microcode;  // set of graphics microcode that microcode_load loads from gGraphicsMicrocodeRanges
    SceneMusic music;
    /* 0x3A */ s16 fogStart;  // no fog nearer than this; 0 is the near plane, 1000 the far plane, even steps of 1/distance; presets also hold values over 1000
    /* 0x3C */ s16 fogSecondaryStart;
    s16 fogEnd;  // same scale as fogStart, full fog from here on; 0 for no fog
    /* 0x40 */ s16 fogSecondaryEnd;
    /* 0x42 */ u8  fogColor[4];  // red, green, blue; nothing reads the fourth byte
    /* 0x46 */ s8  fogPreset;  // entry of gFogPresets (fog color, fog range and both planes), -1 for the values of this header; fog is drawn only if fogEnd of the header is not 0
    u8  unk_47[0x2];
    /* 0x49 */ u8  actorPreUpdateCallback;  // index into gActorPreUpdateCallbacks, 0 for none
    /* 0x4A */ u8  actorPostUpdateCallback;  // index into gActorPostUpdateCallbacks, 0 for none
    u8  assetList;  // index into gLevelAssetLists, 0 for none
} SceneHeader;

/* 0x10-byte node of the map's path network, gPathNodes[gPathNodeCount].
 * path_node_find_index_by_id finds a node by its id; an unused link is 0xFF. */
typedef struct PathNode {
    /* 0x0 */ s16 pos[3];
    /* 0x6 */ u8 group; /* height band, see path_nodes_group_at_height */
    /* 0x7 */ u8 id;
    /* 0x8 */ u8 radius;
    /* 0x9 */ u8 links[5];
    /* 0xE */ u8 type;
    /* 0xF */ u8 raceCode;
} PathNode;

/* Per-model defaults, gModelDescriptors[model]: bank 0x11's first relocated pointer,
 * 0x10 bytes into its block (actor_release_model_resources steps back to free it). */
typedef struct ModelDescriptor {
    /* 0x00 */ s16 boxHeight;  // from the origin of matrix boxMatrix to the top along its second axis, times y_scale
    /* 0x02 */ s16 shadowSize;  // times xz_scale, 0 for no shadow
    /* 0x04 */ u8 linkedCount; /* models listed in gActorRepresentationModelLists[linkedList], 0 for the model alone */
    /* 0x05 */ u8 linkedList;
    /* 0x06 */ s16 modelOffsetY;  // the model is drawn this far above y_position, before y_scale
    /* 0x08 */ u8 choices[2][3];
    /* 0x0E */ u16 radius;
    /* 0x10 */ s16 height;
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13;
    /* 0x14 */ s16 jointPointOffset;
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 cone;
    /* 0x18 */ u8 minSpeed;
    /* 0x19 */ u8 maxTurn;
    /* 0x1A */ s16 collisionRadius;  // times xz_scale
    /* 0x1C */ s16 collisionHalfHeight;  // times y_scale
    /* 0x1E */ s16 collisionCenterY;  // above y_position, times y_scale
    /* 0x20 */ s16 hitRadius;  // radius of the volume that hits are tested against, times xz_scale
    /* 0x22 */ s16 hitHalfHeight;  // times y_scale
    /* 0x24 */ s16 hitCenterY;  // above y_position, times y_scale
    /* 0x26 */ u8 boxMatrix;  // index of the matrix whose origin and axes place the face made by actor_update_model_box_points
    /* 0x27 */ u8 jointPointIndex; /* matrix index */
    /* 0x28 */ u8 flags;
    /* 0x29 */ u8 jointTable;  // 1-based index into gJointHandlerLists, a list of joint and value pairs; 0 for none
    /* 0x2A */ u16 drawDistance;  // used when the spawn record gives 0; 0 for no limit
    /* 0x2C */ s8 yawMin;
    /* 0x2D */ s8 yawMax;
    /* 0x2E */ s8 pitchMax;
    /* 0x2F */ s8 pitchMin;
    /* 0x30 */ s8 boxFront;  // from the origin of matrix boxMatrix to the face along its third axis, may be negative, times y_scale
    /* 0x31 */ u8 unk_31[2];
    /* 0x33 */ s8 bounceFactor;  // percent of the fall speed kept on landing
    /* 0x34 */ s32 impactSound;  // sound event for landing and wall hits, 0 for none
    /* 0x38 */ u8 extraLinkedCount;  // models listed after linkedCount, not picked by the view distance
    /* 0x39 */ u8 unk_39;
    /* 0x3A */ u8 boxHalfWidth;  // half width of the face along the first axis of matrix boxMatrix, times y_scale
    /* 0x3B */ u8 texture0;  // entry of the model's texture table bound to segment 10
    /* 0x3C */ u8 texture1;  // entry of the model's texture table bound to segment 11
    /* 0x3D */ u8 unk_3D;
    /* 0x3E */ u16 minDrawDistance;  // times xz_scale, not drawn in a closer view; 0 uses collisionRadius, 1 for no limit
} ModelDescriptor;

/* 0xC-byte texture entry of a bank-01 model, gModelTextures[model][gModelTextureCounts[model]].
 * model_load_descriptor_flat_textures loads each textureId and stores the result in address; values
 * below 0x10000000 have not been loaded yet. */
typedef struct ModelTexture {
    /* 0x0 */ u32 address;
    /* 0x4 */ s32 textureId;
    /* 0x8 */ u16 width;
    /* 0xA */ u16 height;
} ModelTexture;

/* 8-byte animation route, gModelAnimationRoutes[model][gModelAnimationRouteCounts[model]]; a route whose
 * descriptor is 0x3E7 ends the table (animation_routes_relocate_event_offsets). A 0x10-byte header precedes
 * the table (model_load_animation_routes): script entries, a second pointer, animation
 * records and the records' byte size. */
typedef struct AnimationRoute {
    /* 0x0 */ u16 descriptor;  // bank 02 segment of the animation; 999 ends the table, 0x7530 and up plays none
    /* 0x2 */ u16 endCallbackIndex;
    /* 0x4 */ s32 events; /* relocated from an offset, 0 for none */
} AnimationRoute;

/* 8-byte spatial records: an origin/bounds prefix and indexed points.
 * The final halfword is metadata, not padding: actor_apply_current_along_path reads it with
 * lhu as a path node's speed (0 selects a default), and in the prefix record
 * it is a radius (actor_path_area_contains). */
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
    s16 placement;      // index into the placements at gPlacedObjects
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
    u8  kind;           // row of the part tables in detached_parts.c
    u8  state;          // 0 is off, 1 moving, 2 requested (stays 2 until the actor has its matrices)
} DetachedPartSlot;

/* The start of every effect object; the payload follows. effect_create fills it in and puts the byte at 0x0C after it. */
typedef struct EffectLink {
    u8  type;           // index into the class table gEffectTypes
    u8  group;          // 0 or 1
    u8  pad2[2];
    struct EffectLink *prev;
    struct EffectLink *next;
} EffectLink;

/* Match counters of one player, part of MenuState. */
typedef struct MenuPlayerStats {
    /* 0x0 */ s16 hits;  // hits on actors of another team
    u8  pad02[0x2];
    s16 unk_04;
    /* 0x6 */ s16 attackCount;  // copy made at the end of the match, divides hits for the percentage
    /* 0x8 */ s16 hitsTaken;  // hits by any actor, its own and its team's too; nothing reads it
    /* 0xA */ s16 teamKills;  // kills on the own team, the own death by an own hit counts too
} MenuPlayerStats;

/* State of the menu camera, the menu pages and the match being set up, gMenuState points to it. */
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
    /* 0x2D */ s8  nearestStop;  // stop nearest to the camera, before gMatchMenuPages turns it into page
    s8  stickX[4];
    s8  stickY[4];
    s8  holdX[4];  // time the stick has been held
    s8  holdY[4];
    s8  mode;  // 0 main menu, 1 match setup
    /* 0x3F */ s8  setupScreen;  // screen of the match menu: 0 match list, 1 teams, 2 settings, 3 results after a match, 4 players joining, 5 number of added players
    /* 0x40 */ s8  drawnSetupScreen;  // setupScreen before this update, for drawing
    s8  cursor;
    s8  rules;  // index of the chosen rules in gMatchRules
    /* 0x43 */ s8  queuedTurn;
    /* 0x44 */ s8  turnOnReturn;
    u8  pad45;
    s16 scores[16];
    MenuPlayerStats players[4];
} MenuState;

/* One player's match values, written by player_set_stat and read by player_get_stat. */
typedef struct PlayerRecord {
    /* 0x0 */ s32 appearance;  // selects the actor kind, as in gMenuCharacterTable
    s32 unk_04;
    /* 0x8 */ s8  lives;  // adding stops at 100; with bit 0 of gMatchFlags it is set to 6 and never taken from
    /* 0x9 */ s8  health;  // copy of the actor's health; adding stops at 99, taking away stops at 0
    u8  unk_0A;
    u8  pad0B;
    /* 0xC */ s32 score;  // set from the start score of the scene; taking away stops at 0; in team matches records 0 and 1 hold the team scores
    u8  pad10[0xC];
} PlayerRecord;
/* The player block at gPlayerState, cleared as one unit of 0x20C bytes. */
typedef struct PlayerState {
    /* 0x0 */ s32 viewMode;  // index into gViewCountsByPlayerState
    PlayerRecord records[16];
    u8  pad1C4[0x44];
    u16 playerMask;  // one bit per player; code also reaches it as gPlayerMask
} PlayerState;

struct TextureIdList;
/*
 * Start of a loaded model, bank 9, entries 0xAD to 0xB7. The header is four pairs of offset and size in bytes, bit 31
 * marks the last size. asset_relocate_directory clears the top four bits of each size and turns the offsets into
 * addresses, NULL for a pair of size 0 or offset -1.
 */
typedef struct ModelResource {
    Vtx *upVertices;
    s32 upVerticesSize;
    Vtx *downVertices;
    s32 downVerticesSize;
    /* 0x10 */ Gfx *setupDisplayList;  // creature_flock_draw_setup calls it before the models are drawn
    /* 0x14 */ s32 setupDisplayListSize;
    Gfx *displayList;
    s32 displayListSize;
} ModelResource;
/* One of the 11 model slots at gCreatureFlockModels. */
typedef struct ModelSlot {
    ModelResource *resource;  // NULL when the slot is free
    Vtx *upVertices;
    Vtx *downVertices;
    Gfx *displayList;
    /* 0x10 */ struct TextureIdList *textureList;  // setupDisplayList textures, freed by display_list_release_textures
} ModelSlot;

/* One surface found below or above a point, gSurfaceCandidates holds the last search. */
typedef struct SurfaceCandidate {
    s32 height;  // in 1/256 units
    s16 *(*tri)[3];  // the triangle: an address or an offset from base for each vertex
    u8  *base;  // vertices of a placed object, NULL for the level
    s32 id;  // index of the object or actor
} SurfaceCandidate;

/* A circle added by bot_add_danger_area; it sends the computer players in it to a path node. */
typedef struct BotDangerArea {
    f32 radiusSq;
    s16 x;
    s16 y;
    s16 z;
    s16 unk_A;
} BotDangerArea;
/*
 * State of the computer players in a match, gBotTable points to it. Most arrays of 16 have one element per
 * player and most of 32 one per item; teamScores is per team, forcedKinds is also indexed by player, and itemPlaceNodes
 * holds the path nodes of the itemPlaceCount places where items appear.
 */
typedef struct BotTable {
    u8  pad00[4];
    s32 currentPlayer;
    u8  pad08[4];
    /* 0xC */ s32 aimTickThreshold;  // aimTicks must exceed this for the scripted 0x2000 press
    s32 playerCount;
    s32 activeMask;
    /* 0x18 */ s32 seenInactiveMask;  // one bit per actor without its activeMask bit that had its last update; stays set when the actor gets the activeMask bit back
    /* 0x1C */ s32 resetFlags[16];  // cleared every update, set on placement, a hit or a pending reset
    /* 0x5C */ s32 pendingResets[16];  // the script clears each flag after testing it with resetFlags
    /* 0x9C */ s32 pathGroups[16];  // height group (path_nodes_group_at_height), -1 when not updated
    u8  padDC[0x40];
    /* 0x11C */ s32 targetActors[16];  // actor index, -1 for none
    /* 0x15C */ s32 rolesOrRoutes[16];  // team assignment, route number in the beach script
    /* 0x19C */ s32 aiStates[16];  // the scripts report unknown values with INVALID AI-STATE
    u8  pad1DC[0x40];
    s32 aimTicks[16];
    /* 0x25C */ s32 stateTimers[16];  // ticks remaining, also gates periodic 0x8000 presses in state 3
    /* 0x29C */ s32 fireTimers[16];  // 1/60 s since the current firing interval began, negative while the first shot is delayed
    u8  pad2DC[0x40];
    /* 0x31C */ s32 aimTargetPlusTwo[16];  // actor index plus 2, 0 for none; bot_aim_at_target looks it up as spawnIndex, the same number for players
    /* 0x35C */ s32 deathHandled[16];  // 1 once the death or the drop-out was handled, also set for a newly placed actor; 0 again while the actor has health
    /* 0x39C */ s32 health[16];  // 0 when not updated
    /* 0x3DC */ s32 lastAttacker[16];  // actor index, plus 0x80 in the update after the hit; also 0 before the first hit
    /* 0x41C */ s32 aButtonTimers[16];  // ticks remaining after a scripted 0x8000 press
    s32 chosenTargetCosts[16];
    s32 chosenTargets[16];
    /* 0x4DC */ s32 grenadeCounts[16];
    /* 0x51C */ s32 nearestEnemyDistances[16];  // horizontal distance before weighting, capped at 32000
    /* 0x55C */ s32 exitNodes[16];  // id of a path node outside the BotDangerArea circle the actor is in, -1 for none
    /* 0x59C */ s32 deathNodes[16];  // path node saved when deathHandled is set, -1 for none
    /* 0x5DC */ s32 enemyRanking[256];  // 16 per actor: actor indexes from the lowest cost, -1 ends the row
    /* 0x9DC */ s32 enemyCosts[256];  // weighted distances in the order of enemyRanking
    /* 0xDDC */ s32 teamScores[16];  // per team, adjusted on death and by the match script
    u8  padE1C[0x48];
    s32 teams[16];
    /* 0xEA4 */ s32 itemCount;
    /* 0xEA8 */ s32 itemPlaceCount;
    /* 0xEAC */ s32 itemReturnTime;  // 1/60 s until a taken or left item appears again
    /* 0xEB0 */ s32 heldItems[16];  // item index per actor, -1 for none
    /* 0xEF0 */ s32 itemObjects[32];  // objectId of the placed object
    /* 0xF70 */ s32 itemOwners[32];  // actor index, 0x2000 may be set, -1 for none and for a held item with flag 2
    /* 0xFF0 */ s32 forcedKinds[32];  // per actor: item kind that replaces the one from heldItems, 0 for no replacement, 0x457 for empty hands
    /* 0x1070 */ s32 itemTimers[32];  // 1/60 s until the item appears, 0 when it can be taken, -1 while it is held (never -1 with flag 2)
    /* 0x10F0 */ s32 itemPlaces[32];  // place the item is at, -1 for none
    /* 0x1170 */ s32 defaultKind;  // item kind of actors that hold no item
    /* 0x1174 */ s32 itemKinds[32];
    /* 0x11F4 */ s32 itemFlags[32];  // 1 random place, 2 comes back while it is still held, 4 gets no new place when it comes back
    /* 0x1274 */ s32 fixedItemPlaces[32];  // place index per item, used when itemFlags has neither 1 nor 4
    /* 0x12F4 */ s32 dropTimers[32];  // 1/60 s a dropped item stays where its owner died, 0 when not dropped
    /* 0x1374 */ s32 dropX[32];  // where the owner died
    /* 0x13F4 */ s32 dropY[32];  // 50 units above the owner
    /* 0x1474 */ s32 dropZ[32];
    /* 0x14F4 */ s32 itemPlaceNodes[32];  // id of the path node of each place
    /* 0x1574 */ s32 beachTimers[16];  // starts at 90 seconds in the beach script, displayed in whole seconds
    /* 0x15B4 */ u8  enemyWeights[0x100];  // 16 per actor, factor of the enemy cost in units of 1/255
    /* 0x16B4 */ f32 frameTime;  // gFrameTicks (1/60 s since the last update), but 1 instead of 0
    /* 0x16B8 */ f32 playerCostScale;  // factor on the cost of local players, from the bot level
    /* 0x16BC */ s16 tableId;  // id of the script whose data this table is (gCurrentEventScriptKey), 0xB7 to 0xBE without 0xBC
    u8  pad16BE[2];
    /* 0x16C0 */ s32 sightMasks[16];  // bit n: line of sight to actor n that crosses no link between type 1 path nodes; bit 16 + n: line of sight to actor n
    /* 0x1700 */ u8  sightActorA;  // pair whose line of sight was tested last
    /* 0x1701 */ u8  sightActorB;
    /* 0x1702 */ s8  actorCursor;  // actor that bot_get_next_index looked at last
    /* 0x1703 */ s8  playerCursor;  // local player that bot_get_next_player returned last
    /* 0x1704 */ s8  rankingCursor;  // actor whose row of enemyRanking was rebuilt last
    /* 0x1705 */ s8  wantedAimSide[16];  // -50, 0 or 50; aimSide moves towards it
    /* 0x1715 */ s8  wantedAimDrop[16];  // 0 or 50; aimDrop moves towards it
    /* 0x1725 */ s8  aimSide[16];  // units the aim passes beside the target
    /* 0x1735 */ s8  aimDrop[16];  // units the aim is lowered
    /* 0x1745 */ s8  dangerAreaCount;
    u8  unk_1746[2];
    /* 0x1748 */ BotDangerArea dangerAreas[8];
    /* 0x17A8 */ f32 aimX[16];  // point the actor aims at
    /* 0x17E8 */ f32 aimY[16];
    /* 0x1828 */ f32 aimZ[16];
    /* 0x1868 */ f32 aimRate[16];  // share of the way to the target the aim point moves per 1/60 s
} BotTable;

/* The newest save of one slot, gSaveSlots holds the three slots. */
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
 * One node of the level's area tree at gSpatialTree. The offsets are in bytes from the node itself, 0 for none; the
 * triangle list of a leaf follows the node.
 */
typedef struct SpatialNode {
    s16 unk_00;  // one bit per player, written by visibility_decode_row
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

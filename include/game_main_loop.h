#ifndef CONKER_GAME_MAIN_LOOP_H
#define CONKER_GAME_MAIN_LOOP_H

#include "types.h"
#include "level_ids.h"

/*
 * Globals that the main loop unit, src/game/game_45B80.c, uses. That unit
 * cannot include globals.h (see its hoist-externs note), so they are declared
 * here and globals.h includes this header.
 */
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include <PR/os_message.h>
#include <PR/os_cont.h>

extern u16 *gFrameBuffers[2];
extern s8 D_8002AC60;
extern s16 D_8002AC64;
extern s32 gLastActivity;
extern s32 D_80043B40[508][2]; /* page table of the TLB fault handler: [0] RAM address of the page or 0, [1] its age, the oldest page goes first; the first boot clear of the main .bss stops here */
extern s32 gViewLastIndex;
extern s32 gViewCurrent;
extern s16 gViewDrawDisabled;
extern Mtx gMatrixIdentity;
extern u8 gMotionTrailMode;
extern u8 gFrameStepTicks;
extern u8 gViewHeaderPending;
extern u8 gLevelChange;
extern u8 gMultiplayer;
extern u8 gFrameHistoryIndex;
extern u8 gFrameHistoryCount;
extern s32 gScreenWidth;
extern s32 gScreenHeight;
extern u8 gViewOrder[];
extern OSContPad **gPlayerControllers;
extern u8 gFrameSteps;
extern f32 gFrameTimeStep;
extern f32 gFrameTimeStepInverse;
extern s32 gDisplayTicks;
extern s32 gDisplayTickPhase30;
extern u8 gLevelStartKind;
extern f32 gSmoothedFrameTimeStep;
extern f32 gSmoothedFrameTimeStepInverse;
extern u8 gFrameBufferIndex;
extern u16 *gDepthBuffer;
extern Gfx *gDisplayLists[2];
extern Gfx *gDisplayListBuffer1;
extern Gfx *gDisplayListHead;
extern Gfx *gDisplayListStarts[2];
extern s32 gFrameTicks;
extern s32 gLevel;
extern s32 gFrameTicksUnscaled;
extern u8 gFrameTimeDivisor;
extern OSMesgQueue gGameQueue;
extern s16 gPendingFrames;
extern u8 gPaused;
extern u8 gPauseRequested;
extern u8 gPauseEndFrames;
extern u8 *gGraphicsPrimaryData;
extern u8 gGraphicsStartWithPrimary;
extern s32 gDisplayListLimit;
extern u8 gGraphicsPrimaryText[];
extern u8 gCutsceneState[2];
extern u8 gActorShotRequestsPending;
extern u16 gPlayersOutMask;
extern u16 gPlayersOutFading;
extern u8 gPlayersOutAlpha[4];
extern u16 gPlayerMask;
extern s8 gRaceCameraUpdatePending;
extern s16 gViewValueByPitchSign;
extern u8 gViewFieldOfViewPending;
extern u8 gViewClipPlanesPending;
extern LookAt gViewLookAt[2];
extern u8 *gViewMatrices[2];
extern s32 gFlareBeamCount;
extern u8 gAmbientLightPriority;
extern u8 gMenuScreen;

#endif

#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/animation_step.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

typedef struct AnimationPlaybackPrefix {
    void (*endCallback)(f32);
    u16 flags;
    u8 unk_6[2];
    f32 time;
    u8 unk_C[4];
    f32 speed;
    u8 unk_14[4];
    f32 end;
    u8 unk_1C[4];
    f32 start;
    u8 unk_24[4];
    s32 frameRom;
    u8 unk_2C[0xE];
    s16 blendStep;
    s16 blendRemaining;
} AnimationPlaybackPrefix;

f32 actor_run_animation_events(void *, f32, u8);

void animation_advance(AnimationPlaybackPrefix *playback, f32 timeStep, Actor *actor, s32 sceneSlot) {
    f32 time;
    s32 flags;
    u8 restarted;
    f32 frameDelta;
    s32 oldFrameRom;
    f32 eventTime;
    f32 limit;
    s32 turnStep;

    if (playback->frameRom == 0) {
        return;
    }
    if (actor != NULL) {
        if (gCutsceneState[0] == 0) {
            if (gFrameTimeStep < 2.0f) {
                timeStep = gFrameTimeStep * timeStep;
            } else {
                timeStep = timeStep + timeStep;
            }
        } else {
            timeStep = gFrameTimeStep;
        }
    }
    if (gFrameTimeDivisor != 0) {
        timeStep = 0.0f;
    }
    limit = playback->end;
    frameDelta = playback->speed * timeStep;
    if (limit < frameDelta) {
        time = limit;
        time += playback->time;
    } else {
        time = frameDelta;
        time += playback->time;
    }
    flags = playback->flags & 0x8000;
    if (actor != NULL) {
        flags |= actor->movementControl & 0xE;
        actor->motionFlags &= 0xFFFB;
        gDebugActorIndex = actor - gActors;
        gActorCurrent = actor;
    }
    restarted = 0;
    if (actor != NULL && (gCutsceneState[sceneSlot] != 1 || gCutsceneAllowAnimationEvents[sceneSlot] != 0)) {
        eventTime = actor_run_animation_events(gActorCurrent, time, 0);
        if (eventTime != 0.0f) {
            time = eventTime;
        }
    }
    if (playback->speed >= 0.0f) {
        limit = playback->end - 1.0f;
        if (limit <= time && playback->time < limit && playback->endCallback != NULL) {
            oldFrameRom = playback->frameRom;
            if (actor != NULL && (actor->movementControl & 8)) {
                actor->actionPhaseTime = 0;
                actor->events = 0;
                playback->speed = 0.0f;
            }
            if (gCutsceneState[0] == 0) {
                playback->endCallback(time);
            }
            if (oldFrameRom != playback->frameRom) {
                time = playback->time;
                restarted = 1;
            }
        }
        if (actor != NULL && (turnStep = actor->animationEndTurn) != 0 && playback->end - 1.0f <= time) {
            actor->moveAngle += turnStep << 8;
            actor->facingAngle = actor->moveAngle;
            actor->targetAngle = actor->moveAngle;
            playback->time = playback->start;
            if (actor->movementControl & 4) {
                actor->scriptTimer = 0;
            }
        } else if (flags == 0 && (limit = playback->end) <= time) {
            restarted = 1;
            playback->time = (time - limit) + playback->start;
            if (actor != NULL) {
                actor->motionFlags |= 4;
            }
        } else if (flags != 0 && (limit = playback->end - 1.0f) <= time) {
            if ((actor != NULL && (actor->movementControl & 0xA)) || (playback->flags & 0x8000)) {
                playback->time = limit;
            } else if (playback->time < limit) {
                playback->time = limit;
                if (actor != NULL && (actor->movementControl & 4)) {
                    actor->scriptTimer = 0;
                }
            } else {
                playback->time = playback->start;
                if (actor != NULL) {
                    actor->specialCounter = 0;
                    actor->motionFlags |= 2;
                }
            }
            if (actor != NULL && (actor->movementControl & 8)) {
                actor->actionPhaseTime = 0;
                actor->events = 0;
                playback->speed = 0.0f;
            }
            if (playback->time < 0.0f) {
                playback->time = 0.0f;
            }
        } else {
            playback->time = time;
        }
    } else {
        limit = playback->start;
        if (time < limit) {
            playback->time = (time - limit) + playback->end;
        } else {
            playback->time = time;
        }
    }
    if (playback->blendRemaining > 0) {
        playback->blendRemaining -= playback->blendStep * gFrameTicks;
    }
    if (actor != NULL) {
        if (restarted) {
            actor_run_animation_events(gActorCurrent, playback->time, 0);
        }
        actor->animationTime = playback->time;
    }
}
s32 cutscene_controls_actor(void *);

void actors_advance_visible_animations(s32 sceneSlot) {
    s32 i;
    Actor *entry;
    s32 animation;

    for (i = 0; i < 25; i++) {
        entry = &gActors[i];
        if (entry->interaction_state == 0) continue;
        if (entry->taskAttributes & 0x200) continue;
        if ((sceneSlot != 0) && (entry->drawType != 4)) continue;
        if ((gCutsceneActorsOnly != 0) && (gCutsceneUpdateAllActors[0] == 0) &&
            (cutscene_controls_actor(entry) == 0)) continue;
        animation = (s32)entry->animation;
        if ((animation != 0) && (entry->visibleFlags != 0)) {
            animation_advance((AnimationPlaybackPrefix *)animation, entry->timeScale, entry, sceneSlot);
        }
    }
}
void actor_sync_child_animation_time(Actor *child, Actor *parent) {
    f32 lastFrame;
    AnimationPlayback *childAnimation;
    AnimationPlayback *parentAnimation;

    childAnimation = child->animation;
    parentAnimation = parent->animation;
    if ((childAnimation != 0) && (parentAnimation != 0)) {
        childAnimation->animationTime = parentAnimation->animationTime;
        lastFrame = childAnimation->duration - 1.0f;
        if (lastFrame <= childAnimation->animationTime) {
            childAnimation->animationTime = lastFrame;
        }
    }
}

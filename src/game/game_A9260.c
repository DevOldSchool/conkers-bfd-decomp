#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_A9260.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

typedef struct GameA9260Anim {
    void (*callback)(f32);
    u16 flags;
    u8 pad6[2];
    f32 time;
    u8 padC[4];
    f32 speed;
    u8 pad14[4];
    f32 end;
    u8 pad1C[4];
    f32 start;
    u8 pad24[4];
    s32 id;
    u8 pad2C[0xE];
    s16 step;
    s16 countdown;
} GameA9260Anim;

f32 actor_run_animation_events(void *, f32, u8);

void func_1507BDB0(GameA9260Anim *arg0, f32 arg1, Actor *arg2, s32 arg3) {
    f32 time;
    s32 flags;
    u8 changed;
    f32 scaled;
    s32 id;
    f32 result;
    f32 limit;
    s32 step;

    if (arg0->id == 0) {
        return;
    }
    if (arg2 != NULL) {
        if (gCutsceneState[0] == 0) {
            if (gFrameTimeStep < 2.0f) {
                arg1 = gFrameTimeStep * arg1;
            } else {
                arg1 = arg1 + arg1;
            }
        } else {
            arg1 = gFrameTimeStep;
        }
    }
    if (gFrameTimeDivisor != 0) {
        arg1 = 0.0f;
    }
    limit = arg0->end;
    scaled = arg0->speed * arg1;
    if (limit < scaled) {
        time = limit;
        time += arg0->time;
    } else {
        time = scaled;
        time += arg0->time;
    }
    flags = arg0->flags & 0x8000;
    if (arg2 != NULL) {
        flags |= arg2->movementControl & 0xE;
        arg2->motionFlags &= 0xFFFB;
        gDebugActorIndex = arg2 - gActors;
        gActorCurrent = arg2;
    }
    changed = 0;
    if (arg2 != NULL && (gCutsceneState[arg3] != 1 || gCutsceneAllowAnimationEvents[arg3] != 0)) {
        result = actor_run_animation_events(gActorCurrent, time, 0);
        if (result != 0.0f) {
            time = result;
        }
    }
    if (arg0->speed >= 0.0f) {
        limit = arg0->end - 1.0f;
        if (limit <= time && arg0->time < limit && arg0->callback != NULL) {
            id = arg0->id;
            if (arg2 != NULL && (arg2->movementControl & 8)) {
                arg2->unk10C = 0;
                arg2->events = 0;
                arg0->speed = 0.0f;
            }
            if (gCutsceneState[0] == 0) {
                arg0->callback(time);
            }
            if (id != arg0->id) {
                time = arg0->time;
                changed = 1;
            }
        }
        if (arg2 != NULL && (step = arg2->animationEndTurn) != 0 && arg0->end - 1.0f <= time) {
            arg2->moveAngle += step << 8;
            arg2->facingAngle = arg2->moveAngle;
            arg2->targetAngle = arg2->moveAngle;
            arg0->time = arg0->start;
            if (arg2->movementControl & 4) {
                arg2->scriptTimer = 0;
            }
        } else if (flags == 0 && (limit = arg0->end) <= time) {
            changed = 1;
            arg0->time = (time - limit) + arg0->start;
            if (arg2 != NULL) {
                arg2->motionFlags |= 4;
            }
        } else if (flags != 0 && (limit = arg0->end - 1.0f) <= time) {
            if ((arg2 != NULL && (arg2->movementControl & 0xA)) || (arg0->flags & 0x8000)) {
                arg0->time = limit;
            } else if (arg0->time < limit) {
                arg0->time = limit;
                if (arg2 != NULL && (arg2->movementControl & 4)) {
                    arg2->scriptTimer = 0;
                }
            } else {
                arg0->time = arg0->start;
                if (arg2 != NULL) {
                    arg2->specialCounter = 0;
                    arg2->motionFlags |= 2;
                }
            }
            if (arg2 != NULL && (arg2->movementControl & 8)) {
                arg2->unk10C = 0;
                arg2->events = 0;
                arg0->speed = 0.0f;
            }
            if (arg0->time < 0.0f) {
                arg0->time = 0.0f;
            }
        } else {
            arg0->time = time;
        }
    } else {
        limit = arg0->start;
        if (time < limit) {
            arg0->time = (time - limit) + arg0->end;
        } else {
            arg0->time = time;
        }
    }
    if (arg0->countdown > 0) {
        arg0->countdown -= arg0->step * gFrameTicks;
    }
    if (arg2 != NULL) {
        if (changed) {
            actor_run_animation_events(gActorCurrent, arg0->time, 0);
        }
        arg2->animationTime = arg0->time;
    }
}
s32 cutscene_controls_actor(void *);

void func_1507C22C(s32 arg0) {
    s32 i;
    Actor *entry;
    s32 animation;

    for (i = 0; i < 25; i++) {
        entry = &gActors[i];
        if (entry->interaction_state == 0) continue;
        if (entry->taskAttributes & 0x200) continue;
        if ((arg0 != 0) && (entry->drawType != 4)) continue;
        if ((gCutsceneActorsOnly != 0) && (gCutsceneUpdateAllActors[0] == 0) &&
            (cutscene_controls_actor(entry) == 0)) continue;
        animation = (s32)entry->animation;
        if ((animation != 0) && (entry->visibleFlags != 0)) {
            func_1507BDB0((GameA9260Anim *)animation, entry->timeScale, entry, arg0);
        }
    }
}
void actor_sync_child_animation_time(Actor *child, Actor *parent) {
    f32 lastFrame;
    struct197 *childAnimation;
    struct197 *parentAnimation;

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

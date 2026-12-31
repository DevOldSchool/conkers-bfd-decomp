#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_update_war.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct {
    u8 pad00[0xAD];
    u8 state;
} Game1308E0State;

typedef struct {
    u8 pad00[0x84];
    u32 flags;
    u8 pad88[0x1B5];
    u8 event;
    u8 pad23E[0x192];
    Game1308E0State *state;
} Game1308E0Actor;

s32 event_script_query(s32, s32, s32, ...);

void level_wmp_war_camera_update(Game1308E0Actor *arg0) {
    s32 event;

    event = arg0->event | 0x9000;
    if (arg0->state->state == 1) {
        arg0->flags |= 0x01000000;
    } else {
        arg0->flags &= 0xFEFFFFFF;
    }
    if (gLevel == LEVEL_WMP_TUNNELS) {
        if (event_script_query(1, 0x406D, 6, event)) arg0->flags |= 0x200;
        else arg0->flags &= ~0x200;
        return;
    }
    if (gLevel == LEVEL_WMP_BEACH_WAR) {
        if (event_script_query(1, 0x403C, 6, event) || event_script_query(1, 0x403D, 6, event))
            arg0->flags |= 0x200;
        else arg0->flags &= ~0x200;
        return;
    }
    if (gLevel == LEVEL_WMP_MAIN_WAR) {
        if (event_script_query(1, 0x4053, 6, event) || event_script_query(1, 0x4054, 6, event) ||
            event_script_query(1, 0x4056, 6, event) || event_script_query(1, 0x4057, 6, event))
            arg0->flags |= 0x20000000;
        else arg0->flags &= 0xDFFFFFFF;
        if (event_script_query(1, 0x4058, 6, 0x9000) || event_script_query(1, 0x4059, 6, 0x9000))
            arg0->flags |= 0x80000000;
        else arg0->flags &= 0x7FFFFFFF;
        return;
    }
    if (gLevel == LEVEL_WMP_TUNNELS) {
        if (event_script_query(1, 0x406E, 6, event)) arg0->flags |= 0x20000000;
        else arg0->flags &= 0xDFFFFFFF;
    }
}

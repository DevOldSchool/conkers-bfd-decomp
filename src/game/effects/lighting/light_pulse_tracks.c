#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/lighting/light_pulse_tracks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

/* Delays in ticks between flashes of a type 2 light fade, which pulse_tracks_update steps through and repeats.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gPulseTrackBlinkTimes[8] = { 60, 6, 100, 6, 40, 55, 6, 90 };

void bzero(void *, s32);

typedef union Game1B5370FadeWord {
    f32 f;
    s32 i;
    u32 u;
} Game1B5370FadeWord;

typedef struct Game1B5370Fade {
    u8 color[6];            // the two ends, red, green and blue of each
    u8 current[3];          // between them by t; pulse_tracks_update writes it every update
    u8 pad9[3];
    f32 t;
    u32 type;
    f32 rate;
    s32 unk18;
    Game1B5370FadeWord a;
    Game1B5370FadeWord b;
} Game1B5370Fade;

extern Game1B5370Fade gPulseTracks[];

s32 pulse_track_add(s32 arg0, f32 rate, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    if (gPulseTrackCount < 5) {
        gPulseTracks[gPulseTrackCount].type = arg0;
        gPulseTracks[gPulseTrackCount].rate = rate;
        gPulseTracks[gPulseTrackCount].color[0] = gPulseTracks[gPulseTrackCount].current[0] = arg2;
        gPulseTracks[gPulseTrackCount].color[1] = gPulseTracks[gPulseTrackCount].current[1] = arg3;
        gPulseTracks[gPulseTrackCount].color[2] = gPulseTracks[gPulseTrackCount].current[2] = arg4;
        gPulseTracks[gPulseTrackCount].color[3] = arg5;
        gPulseTracks[gPulseTrackCount].color[4] = arg6;
        gPulseTracks[gPulseTrackCount].color[5] = arg7;
        bzero(&gPulseTracks[gPulseTrackCount].unk18, 0xC);
        gPulseTrackCount++;
        return gPulseTrackCount - 1;
    }
    return -1;
}
void bzero(void *arg0, s32 arg1);

void pulse_tracks_reset(void) {
    bzero(&gPulseTracks, 0xB4);
    gPulseTrackCount = 0;
}
void pulse_track_get_color(s32 arg0, s32 *arg1) {
    Game1B5370Fade *fade;

    if ((arg0 < gPulseTrackCount) && (arg0 >= 0)) {
        fade = &gPulseTracks[arg0];
        arg1[0] = fade->current[0];
        arg1[1] = fade->current[1];
        arg1[2] = fade->current[2];
    }
}

void pulse_track_get_level(s32 arg0, f32 *arg1) {
    if ((arg0 < gPulseTrackCount) && (arg0 >= 0)) {
        *arg1 = gPulseTracks[arg0].t;
    }
}
void pulse_track_set_level(s32 arg0, f32 arg1) {
    if ((arg0 < gPulseTrackCount) && (arg0 >= 0)) {
        if (arg1 > 1.0f) {
            arg1 = 1.0f;
        } else if (arg1 < 0.0f) {
            arg1 = 0.0f;
        }
        gPulseTracks[arg0].t = arg1;
    }
}
f32 sinf(f32);
s32 guRandom(void);

void pulse_tracks_update(void) {
    s32 i;

    for (i = 0; i < gPulseTrackCount; i++) {
        switch (gPulseTracks[i].type) {
        case 0:
            break;
        case 1:
            gPulseTracks[i].t = (sinf(gPulseTracks[i].a.f) + 1.0f) * 0.5f;
            gPulseTracks[i].a.f += gPulseTracks[i].rate * gFrameTimeStep;
            if (gPulseTracks[i].a.f >= 6.2831855f) {
                gPulseTracks[i].a.f -= 6.2831855f;
            }
            break;
        case 2:
            if (gPulseTracks[i].b.i == 0) {
                gPulseTracks[i].b.i = -8;
                gPulseTracks[i].t = 1.0f;
            } else if (gPulseTracks[i].b.i < 0) {
                gPulseTracks[i].b.i += gFrameTicks;
                if (gPulseTracks[i].b.i >= 0) {
                    gPulseTracks[i].t = 0.0f;
                    if (++gPulseTracks[i].a.u >= 8) {
                        gPulseTracks[i].a.u = 0;
                    }
                    gPulseTracks[i].b.i = gPulseTrackBlinkTimes[gPulseTracks[i].a.u];
                }
            } else {
                gPulseTracks[i].b.i -= gFrameTicks;
                if (gPulseTracks[i].b.i < 0) {
                    gPulseTracks[i].b.i = 0;
                }
            }
            break;
        case 3:
            switch (gPulseTracks[i].a.u) {
            case 0:
                gPulseTracks[i].t += gPulseTracks[i].rate * gFrameTicks;
                if (gPulseTracks[i].b.f <= gPulseTracks[i].t) {
                    gPulseTracks[i].t = gPulseTracks[i].b.f;
                    if (gPulseTracks[i].b.f == 1.0f) {
                        gPulseTracks[i].b.f = !(guRandom() & 1) ? 0.0f : 0.5f;
                        gPulseTracks[i].a.u = 2;
                    } else {
                        gPulseTracks[i].a.u = 1;
                        gPulseTracks[i].b.i = guRandom() % 30 + 30;
                    }
                }
                break;
            case 1:
                gPulseTracks[i].b.i -= gFrameTicks;
                if (gPulseTracks[i].b.i <= 0) {
                    gPulseTracks[i].a.u = (guRandom() % 2) * 2;
                    if (gPulseTracks[i].a.u == 0) {
                        gPulseTracks[i].b.f = 1.0f;
                    } else {
                        gPulseTracks[i].b.f = 0.0f;
                    }
                }
                break;
            case 2:
                gPulseTracks[i].t -= gPulseTracks[i].rate * gFrameTicks;
                if (gPulseTracks[i].t <= gPulseTracks[i].b.f) {
                    gPulseTracks[i].t = gPulseTracks[i].b.f;
                    if (gPulseTracks[i].b.f == 0.0f) {
                        gPulseTracks[i].a.u = 3;
                        gPulseTracks[i].b.i = guRandom() % 30 + 30;
                    } else {
                        gPulseTracks[i].a.u = 1;
                        gPulseTracks[i].b.i = guRandom() % 30 + 30;
                    }
                }
                break;
            case 3:
                gPulseTracks[i].b.i -= gFrameTicks;
                if (gPulseTracks[i].b.i <= 0) {
                    gPulseTracks[i].a.u = 0;
                    gPulseTracks[i].b.f = !(guRandom() & 1) ? 0.5f : 1.0f;
                }
                break;
            }
            break;
        }
        gPulseTracks[i].current[0] = (u32)((u32)gPulseTracks[i].color[0] + (gPulseTracks[i].color[3] - gPulseTracks[i].color[0]) * gPulseTracks[i].t);
        gPulseTracks[i].current[1] = (u32)((u32)gPulseTracks[i].color[1] + (gPulseTracks[i].color[4] - gPulseTracks[i].color[1]) * gPulseTracks[i].t);
        gPulseTracks[i].current[2] = (u32)((u32)gPulseTracks[i].color[2] + (gPulseTracks[i].color[5] - gPulseTracks[i].color[2]) * gPulseTracks[i].t);
    }
}

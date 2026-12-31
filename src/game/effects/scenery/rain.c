#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/scenery/rain.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 */

void rain_reset(void) {
    gRainMode = 0;
    gRainState = 0;
    gRainStateTimer = 0x258;
    gRainGustTimer = 0xF0;
    gRainGustStrength = 0x14;
    gRainDropCount = 0;
    gRainDrops = NULL;
}
void memory_free(s32);
void sound_stop(u16);

void rain_set_mode(s32 mode) {
    s32 i;
    void *entry;

    if (mode == 2) {
        gRainMode = 0;
        gRainState = 0;
        if (gRainDrops != NULL) {
            for (i = 0; i < 300; i++) {
                entry = gRainDrops[i];
                if (entry != NULL) {
                    effect_destroy(entry);
                    gRainDrops[i] = NULL;
                }
            }
            memory_free((s32)gRainDrops);
            gRainDrops = NULL;
        }
        sound_stop(gRainSoundHandle);
        gRainStateTimer = 0;
        gRainDropCount = 0;
        return;
    }
    if (mode == 3) {
        if (gRainState == 0) {
            gRainStateTimer = 0x258;
        } else if (gRainState == 3) {
            gRainState = 1;
        }
        gRainMode = mode;
        return;
    }
    gRainMode = mode;
}
void *memory_alloc(s32, s32, s32, s32);
void sound_set_parameter(u16, s32, s32);
s32 sound_play_with_pan(s32, s32, s32, s32, s32);
void rain_update_center(void);
void rain_create_drop(s32, s32);
void rain_retire_one_drop(void);
void rain_create_ground_splashes(s32);

void rain_update(s32 view) {
    s32 timer;
    s32 i;
    s32 count = 300;

    timer = gRainGustTimer;
    timer -= gFrameTicks;
    if (timer <= 0) {
        if (gRainGustStrength < 40) {
            timer = random_u32() % 31 + 20;
            gRainGustStrength = (random_u32() & 0xF) + 170;
        } else {
            timer = random_u32() % 63 + 60;
            gRainGustStrength = (random_u32() & 0xF) + 20;
        }
    }
    gRainGustTimer = timer;
    switch (gRainState) {
    case 0:
        if (gRainMode != 0) {
            if (gRainMode == 4 || gRainStateTimer >= 600) {
                gRainDrops = memory_alloc(count * 4, 1, 0, 0);
                i = 0;
                do {
                    gRainDrops[i] = NULL;
                    i++;
                } while (i < count);
                if (gRainDrops != NULL) {
                    gRainState = 1;
                    gRainStateTimer = 0;
                    gRainSoundHandle = sound_play_with_pan(0x6F, 0xC8, 0x40, 0, 0x80);
                }
            } else if (gCutsceneState[view] == 0) {
                gRainStateTimer += gFrameTicks;
            }
        }
        break;
    case 1:
        if (gRainDropCount == count) {
            gRainState = 2;
            gRainStateTimer = 0;
        } else {
            for (i = 0; i < 4; i++) {
                if (gRainDropCount != count) {
                    rain_create_drop(1, 1);
                }
            }
            if (gRainStateTimer > 10 && gRainDropCount < count) {
                sound_set_parameter(gRainSoundHandle, 8, (gRainDropCount << 14) / count);
                sound_set_parameter(gRainSoundHandle, 0x2000, 0);
            }
            gRainStateTimer += gFrameTicks;
        }
        break;
    case 2:
        if (gRainMode == 1) {
            gRainState = 4;
            gRainStateTimer = gRainDropCount;
        } else if (gRainMode == 0 || gRainStateTimer >= 120) {
            gRainState = 3;
            gRainStateTimer = gRainDropCount;
        } else if (gRainMode == 3 && gCutsceneState[view] == 0) {
            gRainStateTimer += gFrameTicks;
        }
        break;
    case 3:
        if (gRainDropCount == 0) {
            gRainState = 0;
            gRainStateTimer = 0;
            sound_stop(gRainSoundHandle);
            memory_free((s32)gRainDrops);
            gRainDrops = NULL;
        } else {
            for (i = 0; i < 4; i++) {
                rain_retire_one_drop();
            }
            if (gRainStateTimer != 0) {
                sound_set_parameter(gRainSoundHandle, 8, (gRainDropCount << 13) / gRainStateTimer);
            }
        }
        break;
    case 4:
        for (i = 0; i < gRainDropCount; i++) {
            rain_retire_one_drop();
        }
        gRainState = 3;
        gRainMode = 0;
        break;
    }
    if (gRainDropCount != 0) {
        rain_update_center();
        rain_create_ground_splashes(gRainDropCount / 30);
    }
}
f32 math_cos(f32);
f32 math_sin(f32);

void rain_update_center(void) {
    s32 x;
    s32 y;
    s32 z;
    f32 zero = 0.0f;
    f32 horizontal;
    f32 depth;
    f32 trig;
    f32 cosine;
    f32 angle;

    x = (s32)gCameras->position.x;
    y = (s32)gCameras->position.y;
    z = (s32)gCameras->position.z;
    angle = gCameras->pitchRadians;
    trig = math_sin(angle);
    cosine = math_cos(angle);
    horizontal = 500.0f * trig;
    depth = -500.0f * cosine;
    angle = gCameras->viewYawRadians;
    trig = math_sin(angle);
    cosine = math_cos(angle);
    x = (s32)((f32)x + (zero + (depth * trig)));
    z = (s32)((f32)z + ((depth * cosine) - zero));
    y = (s32)((f32)y + horizontal);
    gRainCenter[0] = x;
    gRainCenter[2] = z;
    gRainCenter[1] = y;
}
void upright_sprite_init_vertices(u8 *, u8, u8, u8, u8);

void rain_create_drop(s32 randomizeHeight, s32 flags) {
    s32 x;
    s32 y;
    s32 z;
    s32 baseX;
    s32 baseY;
    s32 baseZ;
    Camera *camera;
    void *effect;
    s32 random;
    s32 spD0;
    u8 packet[0xA8];

    packet[0xA0] = 0x11;
    *(s16 *)(packet + 0x8A) = 0x33;
    packet[0xA2] = 1;
    *(s16 *)(packet + 0x98) = 0;
    upright_sprite_init_vertices(packet, 0xFF, 0xFF, 0xFF, 0x50);
    camera = gCameras;
    baseX = (s32)camera->position.x;
    baseY = (s32)camera->position.y;
    baseZ = (s32)camera->position.z;
    x = ((s32)random_u32() % 500) + baseX;
    z = ((s32)random_u32() % 500) + baseZ;
    if (randomizeHeight == 0) {
        y = baseY + 500;
    } else {
        y = ((s32)random_u32() % 500) + baseY;
    }
    random = (u32)random_u32() % 10U;
    *(s16 *)(packet + 0x8C) = x;
    *(s16 *)(packet + 0x90) = z;
    *(s16 *)(packet + 0x8E) = y;
    *(s16 *)(packet + 0x9C) = 0;
    *(s16 *)(packet + 0x9E) = 0;
    *(s16 *)(packet + 0x92) = 4;
    *(s16 *)(packet + 0x94) = random + 0x23;
    *(u16 *)(packet + 0x98) = 0x8C00;
    packet[0xA1] = random + 0xA;
    *(s32 *)(packet + 0x80) = flags;
    *(s16 *)(packet + 0x84) = gRainDropCount;
    effect = upright_sprite_create(packet, 0xFF, 0);
    if (effect != 0) {
        *(void **)((u8 *)(s32)gRainDrops + (gRainDropCount * 4)) = effect;
        gRainDropCount += 1;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

/* A quad of type 0xE that falls near the camera; rain_create_drop makes it. */
typedef struct RainDrop {
    EffectLink link;
    u8 unk_0C[4];
    u8 vertices[2][0x40];
    s32 flags;              // 1: hidden until it wraps, 2: ends when it wraps
    s16 index;              // in gRainDrops
    s16 unk_96;
    s16 progress;
    s16 progressSpeed;
    s16 x;
    s16 y;
    s16 z;
    u8 unk_A2[0xC];
    u16 angle;              // in 1/256 of math_cos_byte's unit
    u8 unk_B0;
    u8 speed;
    u8 unk_B2[2];
    u8 alpha;
    u8 unk_B5[3];
} RainDrop;           // size 0xB8

void rain_update_drop(RainDrop *drop) {
    s32 value;
    s32 centerX;
    s32 centerY;
    s32 centerZ;
    f32 step;
    s32 wrapped;
    s32 temp;
    f32 trig;

    trig = sqrtf(((f32)drop->z - gCameras->position.z) *
                     ((f32)drop->z - gCameras->position.z) +
                 ((f32)drop->x - gCameras->position.x) *
                     ((f32)drop->x - gCameras->position.x));
    value = 80.0f - (80.0f * trig) / 1000.0f;
    if (value < 0) {
        value = 0;
    }
    temp = drop->angle;
    drop->alpha = value;
    temp += ((u32)(gRainGustStrength * 0x10 * ((random_u32() & 0xFF) + 0x80))) >> 9;
    temp = (f32)temp * 0.88889f;
    if (temp > 0x3200) {
        temp = 0x3200;
    }
    drop->angle = temp;
    step = (s32)(drop->speed * gFrameTicks);
    trig = math_sin_byte(drop->angle >> 8);
    drop->x = drop->x + step * trig;
    trig = math_cos_byte(drop->angle >> 8);
    temp = drop->x;
    drop->y = drop->y - step * trig;
    centerX = gRainCenter[0];
    centerY = gRainCenter[1];
    centerZ = gRainCenter[2];
    wrapped = 0;
    if (temp < centerX - 500) {
        drop->x = (centerX - 500) - ((centerX - 500) - temp) + 1000;
        wrapped = 1;
    } else if (centerX + 500 < temp) {
        drop->x = (centerX + 500) + (temp - (centerX + 500) - 1000);
        wrapped = 1;
    }
    {
        s32 pos;

        pos = drop->y;
        if (pos < centerY - 500) {
            drop->y = (centerY - 500) - ((centerY - 500) - pos) + 1000;
            wrapped = 1;
        } else if (centerY + 500 < pos) {
            drop->y = (centerY + 500) + (pos - (centerY + 500) - 1000);
            wrapped = 1;
        }
        pos = drop->z;
        if (pos < centerZ - 500) {
            drop->z = (centerZ - 500) - ((centerZ - 500) - pos) + 1000;
            wrapped = 1;
        } else if (centerZ + 500 < pos) {
            drop->z = (centerZ + 500) + (pos - (centerZ + 500) - 1000);
            wrapped = 1;
        }
    }
    if ((drop->flags & 2) && wrapped) {
        gRainDropCount -= 1;
        gRainDrops[drop->index] = 0;
        effect_destroy(drop);
    } else if (drop->flags & 1) {
        if (wrapped) {
            drop->flags ^= 1;
        } else {
            drop->alpha = 0;
        }
    }
}
void rain_retire_one_drop(void) {
    void **ptr;
    RainDrop *drop;
    s32 offset;
    int lastIndex;
    s32 index;
    s32 flags;

    lastIndex = gRainDropCount - 1;
    index = lastIndex;
    if (index >= 0) {
        offset = index * 4;
        ptr = (void **)((u8 *)(s32)gRainDrops + offset);
        do {
            drop = *ptr;
            offset -= 4;
            if (drop != 0) {
                flags = drop->flags;
                if (!(flags & 2)) {
                    drop->flags = flags | 2;
                    return;
                }
            }
            ptr--;
        } while (offset >= 0);
    }
}
s32 collision_get_level_height(s32, s32, s32, s32 *);
void upright_sprite_init_vertices(u8 *, u8, u8, u8, u8);

void rain_create_ground_splashes(s32 attempts) {
    s16 baseX;
    s16 baseZ;
    s32 x;
    s32 z;
    s32 value;
    s32 count;
    f32 sentinel;

    baseX = gRainCenter[0];
    baseZ = gRainCenter[2];
    count = 0;
    if (attempts > 0) {
        sentinel = -10000.0f;
        do {
            x = baseX + (s32)random_u32() % 500;
            z = baseZ + (s32)random_u32() % 500;
            value = collision_get_level_height(x, 0x2710, z, 0);
            if (sentinel != (f32)value) {
                u8 packet[0xB0];

                *(s32 *)(packet + 0x80) = 0;
                *(s16 *)(packet + 0x8A) = 0x80;
                *(s16 *)(packet + 0x8C) = x;
                *(s16 *)(packet + 0x8E) = value;
                *(s16 *)(packet + 0x90) = z;
                *(s16 *)(packet + 0x94) = 0x19;
                *(s16 *)(packet + 0x92) = 0x19;
                *(s16 *)(packet + 0x96) = 0;
                packet[0xA2] = 0xE;
                packet[0xA0] = 0x12;
                *(u16 *)(packet + 0x98) = 0x9804;
                packet[0xA1] = 0;
                upright_sprite_init_vertices(packet, 0xFF, 0xFF, 0xFF, 0xFF);
                upright_sprite_create(packet, 0xFF, 0);
            }
            count++;
        } while (count != attempts);
    }
}

void rain_update_splash_alpha(RainDrop *splash) {
    f32 dx;
    f32 dz;
    f32 scale;

    dz = (f32) splash->z - gCameras->position.z;
    dx = (f32) splash->x - gCameras->position.x;
    scale = 160.0f;
    scale *= sqrtf((dz * dz) + (dx * dx));
    splash->alpha = (s8) (u32) (255.0f - (scale / 1000.0f));
}

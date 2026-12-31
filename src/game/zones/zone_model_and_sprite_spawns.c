#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/zones/zone_model_and_sprite_spawns.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void model_resources_reset(void) {
    s32 i;

    for (i = 0; i < 233; i++) {
        gModelResourceUsers[i] = 0;
    }
    gModelResourcesHead = 0;
    gModelResourcesTail = 0;
    gModelEffectCount = 0;
}
u32 osGetCount(void);
void zone_sample_xz_and_heights(void *, f32 *, f32 *, f32 *, f32 *);
void collision_select_layer(s32);
void *spatial_tree_find_leaf(s32, s32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void zone_spawn_from_nine_models(void *zone, f32 density) {
    f32 count;
    f32 range;
    ModelEffectParams particle;
    f32 high;
    f32 low;
    f32 y;

    count = zone_get_volume(zone) * density * 2e-06f;
    if (count > 1.0f) {
        particle.groundOffset = 1.0f;
        particle.bounce = 1.0f;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x5D40;
        particle.timer = 300;
        particle.callbackSet = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 0xE;
        particle.updateCallback2 = 0;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 2;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.rotationSpeed.y = 0.0f;
        do {
            const u16 resources[9] = { 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4E, 0x4F, 0x50, 0x51 };
            u32 ticks;

            zone_sample_xz_and_heights(zone, &particle.position.x, &particle.position.z, &high, &low);
            range = high - low;
            ticks = osGetCount();
            y = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * (range * 0.5f) + (low + range * 0.25f);
            particle.velocity.y = y;
            {
                f32 above = fabsf(y - high);
                f32 below;
                f32 dist;

                particle.position.y = y;
                below = fabsf(y - low);
                dist = (below < above) ? below : above;
                ticks = osGetCount();
                particle.gravity = ((f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.75f + 0.25f) * dist;
            }
            ticks = osGetCount();
            particle.velocity.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 2.0f * 3.1415927f;
            ticks = osGetCount();
            particle.velocity.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.013f + 0.0050000004f;
            ticks = osGetCount();
            particle.rotation.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotation.y = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotation.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotationSpeed.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.rotationSpeed.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.modelIndex = resources[(random_u32() * ticks) % 9];
            if (particle.modelIndex == 0x4B || particle.modelIndex == 0x48 || particle.modelIndex == 0x4E ||
                particle.modelIndex == 0x4F || particle.modelIndex == 0x50 || particle.modelIndex == 0x51) {
                ticks = osGetCount();
                particle.xzScale = particle.yScale =
                    (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 0.5f;
            } else {
                ticks = osGetCount();
                particle.xzScale = particle.yScale =
                    (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 1.0f;
            }
            collision_select_layer(0);
            particle.visibility = spatial_tree_find_leaf((s32)particle.position.x, (s32)particle.position.z);
            model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 1);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

#define RANDF() ((f32)((osGetCount() * random_u32()) & 0xFFFF) * inv)

typedef struct ZoneSpriteWobble {
    f32 size;
    u8 anglesAndSteps[4];
    f32 amplitudeX;
    f32 amplitudeY;
    f32 scaleX;
    f32 scaleY;
    f32 unk_18;
} ZoneSpriteWobble;

void zone_spawn_dark_bobbing_sprites(Zone *zone, f32 density) {
    f32 count;
    f32 inv;

    count = zone_get_volume(zone) * density * 2e-06f;
    if (count > 1.0f) {
        SpriteEffectParams packet;
        ZoneSpriteWobble extra;
        f32 size;
        f32 top;
        f32 bottom;

        packet.modes = 0x4403;
        packet.geometrySet = 0x200005;
        packet.colorAlpha = 0xFF;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.red2 = 0;
        packet.green2 = 0;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.resizeTime = 1;
        packet.resizeRate = 1.0f;
        packet.timer = 300;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.primMode = 6;
        packet.envMode = 8;
        packet.updateCallback = 0x17;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        extra.anglesAndSteps[0] = 0;
        extra.anglesAndSteps[1] = 0;
        extra.scaleX = 1.0f;
        extra.scaleY = 1.0f;
        inv = 0.000015259022f;
        do {
            SpriteEffect *result;
            f32 y;

            {
                f32 above;
                f32 below;
                f32 dist;

                {
                    f32 range;
                    u32 bit40;

                    size = RANDF() * 350.0f + 50.0f;
                    if (random_u32() & 1) {
                        packet.texture = 0x58;
                        packet.halfHeight = size;
                        packet.halfWidth = size;
                        extra.size = size;
                    } else {
                        packet.texture = 0x40;
                        packet.halfHeight = size * 0.7f;
                        packet.halfWidth = size * 0.7f;
                        extra.size = size * 0.7f;
                    }
                    packet.alpha = (osGetCount() * random_u32()) % 101 + 50;
                    extra.anglesAndSteps[2] = ((osGetCount() * random_u32()) & 3) + 2;
                    extra.anglesAndSteps[3] = ((osGetCount() * random_u32()) & 3) + 2;
                    extra.amplitudeX = (RANDF() * 0.25f + 0.2f) * extra.size;
                    extra.amplitudeY = (RANDF() * 0.25f + 0.2f) * extra.size;
                    bit40 = (random_u32() & 1) ? 0x40 : 0;
                    packet.flags = bit40 | ((random_u32() & 1) ? 0x80 : 0) | 0x4000 | 0x8000 | 0x10000 | 0x20000;
                    zone_sample_xz_and_heights(zone, &packet.position.x, &packet.position.z, &top, &bottom);
                    range = top - bottom;
                    y = RANDF() * (range * 0.5f) + (bottom + range * 0.25f);
                    packet.velocity.y = y;
                }
                above = fabsf(y - top);
                packet.position.y = y;
                below = fabsf(y - bottom);
                dist = (below < above) ? below : above;
                packet.gravity = (RANDF() * 0.75f + 0.25f) * dist;
            }
            packet.velocity.x = 2.0f * RANDF() * 3.1415927f;
            packet.velocity.z = RANDF() * 0.013f + 0.0050000004f;
            collision_select_layer(0);
            packet.visibility = spatial_tree_find_leaf((s32)packet.position.x, (s32)packet.position.z);
            result = sprite_effect_create_with_ground(&packet, 2, NULL, 0x1C, 0xFF, 1);
            if (result != NULL) {
                memcpy(result + 1, &extra, 0x1C);
            }
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

void zone_spawn_bobbing_beams(Zone *zone, f32 density) {
    f32 count;
    f32 inv;

    count = zone_get_volume(zone) * density * 0.0000002f;
    if (count > 1.0f) {
        BeamEffectParams effect;
        f32 extra[7];
        f32 top;
        f32 bottom;

        effect.texture = 0x57;
        effect.callbackSet = 0;
        effect.modes = 0x3B03;
        effect.timer = 0x12C;
        effect.frame = 0;
        effect.frameSpeed = 0;
        effect.colorAlpha = 0xFF;
        effect.unk_34.x = 0.0f;
        effect.unk_34.y = 0.0f;
        effect.unk_34.z = 0.0f;
        effect.flags = 0x037C0000;
        effect.intensity = 0xFF;
        effect.unk_46 = 0;
        effect.unk_47 = 6;
        extra[5] = 0.0f;
        effect.red = 0xFF;
        effect.green = 0xFF;
        effect.blue = 0xFF;
        inv = 0.000015259022f;
        do {
            BeamEffect *result;

            effect.width = effect.height = RANDF() * 12.0f + 10.0f;
            zone_sample_xz_and_heights(zone, &effect.position.x, &effect.position.z, &top, &bottom);
            {
                f32 range;

                range = top - bottom;
                effect.position.y = RANDF() * (range * 0.5f) + (bottom + range * 0.25f);
                extra[0] = effect.position.y;
            }
            {
                f32 above;
                f32 below;
                f32 dist;

                above = fabsf(effect.position.y - top);
                below = fabsf(effect.position.y - bottom);
                dist = (below < above) ? below : above;
                extra[1] = (RANDF() * 0.75f + 0.25f) * dist;
            }
            extra[2] = 2.0f * RANDF() * 3.1415927f;
            extra[3] = RANDF() * 0.013f + 0.0050000004f;
            extra[4] = RANDF();
            extra[6] = RANDF();
            effect.unk_28.x = RANDF() * 360.0f;
            effect.unk_28.y = RANDF() * 360.0f;
            effect.unk_28.z = RANDF() * 360.0f;
            effect.alpha = (osGetCount() * random_u32()) % 156 + 100;
            collision_select_layer(0);
            effect.visibility = spatial_tree_find_leaf(effect.position.x, effect.position.z);
            result = beam_effect_create_with_colors(&effect, gBeamDefaultColors, 0x23, 0, 0, 0x1E, 0, 3, 0xFF, 0x1C, 0xFF, 1);
            if (result != NULL) {
                memcpy((u8 *)(result + 1), extra, 0x1C);
            }
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

void zone_spawn_bobbing_model_53(void *zone, f32 density) {
    f32 count;
    f32 range;
    ModelEffectParams particle;
    f32 high;
    f32 low;
    f32 y;
    u32 ticks;

    count = zone_get_volume(zone) * density * 2e-07f;
    if (count > 1.0f) {
        particle.groundOffset = 1.0f;
        particle.bounce = 1.0f;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x4D40;
        particle.timer = 300;
        particle.callbackSet = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 0xE;
        particle.updateCallback2 = 0;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 2;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.modelIndex = 0x53;
        particle.rotationSpeed.y = 0.0f;
        do {
            zone_sample_xz_and_heights(zone, &particle.position.x, &particle.position.z, &high, &low);
            range = high - low;
            ticks = osGetCount();
            y = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * (range * 0.5f) + (low + range * 0.25f);
            particle.velocity.y = y;
            {
                f32 above = fabsf(y - high);
                f32 below;
                f32 dist;

                particle.position.y = y;
                below = fabsf(y - low);
                dist = (below < above) ? below : above;
                ticks = osGetCount();
                particle.gravity = ((f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.75f + 0.25f) * dist;
            }
            ticks = osGetCount();
            particle.velocity.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 2.0f * 3.1415927f;
            ticks = osGetCount();
            particle.velocity.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.013f + 0.0050000004f;
            ticks = osGetCount();
            particle.rotation.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotation.y = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotation.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotationSpeed.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.rotationSpeed.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.xzScale = particle.yScale =
                    (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 1.0f;
            collision_select_layer(0);
            particle.visibility = spatial_tree_find_leaf((s32)particle.position.x, (s32)particle.position.z);
            model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 1);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}
void zone_spawn_from_fourteen_models(void *zone, f32 density) {
    f32 count;
    f32 range;
    ModelEffectParams particle;
    f32 high;
    f32 low;
    f32 y;

    count = zone_get_volume(zone) * density * 2e-06f;
    if (count > 1.0f) {
        particle.groundOffset = 1.0f;
        particle.bounce = 1.0f;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x4D40;
        particle.timer = 300;
        particle.callbackSet = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 0xE;
        particle.updateCallback2 = 0;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 2;
        particle.lightMode = 0;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.rotationSpeed.y = 0.0f;
        do {
            const u16 resources[14] = { 0x76, 0x77, 0x78, 0x79, 0x53, 0x3E, 0x3D, 0x39, 0x02, 0x03, 0x4E, 0x4F, 0x50, 0x51 };
            u32 ticks;

            zone_sample_xz_and_heights(zone, &particle.position.x, &particle.position.z, &high, &low);
            range = high - low;
            ticks = osGetCount();
            y = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * (range * 0.5f) + (low + range * 0.25f);
            particle.velocity.y = y;
            {
                f32 above = fabsf(y - high);
                f32 below;
                f32 dist;

                particle.position.y = y;
                below = fabsf(y - low);
                dist = (below < above) ? below : above;
                ticks = osGetCount();
                particle.gravity = ((f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.75f + 0.25f) * dist;
            }
            ticks = osGetCount();
            particle.velocity.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 2.0f * 3.1415927f;
            ticks = osGetCount();
            particle.velocity.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.013f + 0.0050000004f;
            ticks = osGetCount();
            particle.rotation.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotation.y = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotation.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 360.0f;
            ticks = osGetCount();
            particle.rotationSpeed.x = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.rotationSpeed.z = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 1.6f;
            ticks = osGetCount();
            particle.modelIndex = resources[(random_u32() * ticks) % 14];
            ticks = osGetCount();
            particle.yScale = (f32)((random_u32() * ticks) & 0xFFFF) * 1.5259022e-05f * 0.25f + 0.5f;
            particle.xzScale = particle.yScale;
            if (particle.modelIndex == 0x39) {
                particle.xzScale *= 0.35f;
                particle.yScale *= 0.35f;
            }
            collision_select_layer(0);
            particle.visibility = spatial_tree_find_leaf((s32)particle.position.x, (s32)particle.position.z);
            model_effect_create(&particle, 3, 0xFF, 0, 0xFF, 1);
            count -= 1.0f;
        } while (count > 1.0f);
    }
}
#define RANDF_LIT() ((f32)((osGetCount() * random_u32()) & 0xFFFF) * 1.5259022e-05f)

void zone_spawn_red_bobbing_sprites(Zone *zone, f32 density) {
    f32 count;
    f32 y;

    count = zone_get_volume(zone) * density * 2e-06f;
    if (count > 1.0f) {
        SpriteEffectParams packet;
        ZoneSpriteWobble extra;
        f32 size;
        f32 top;
        f32 bottom;

        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.colorAlpha = 0xFF;
        packet.intensity = 0xFF;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.green2 = 0;
        packet.blue2 = 0;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.resizeTime = 1;
        packet.resizeRate = 1.0f;
        packet.timer = 300;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.primMode = 8;
        packet.envMode = 6;
        packet.updateCallback = 0x17;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        extra.anglesAndSteps[0] = 0;
        extra.anglesAndSteps[1] = 0;
        extra.scaleX = 1.0f;
        extra.scaleY = 1.0f;
        packet.texture = 0x6C;
        do {
            SpriteEffect *result;

            {
                f32 above;
                f32 below;
                f32 dist;

                {
                    f32 range;
                    u32 bit40;

                    size = RANDF_LIT() * 600.0f + 200.0f;
                    packet.halfHeight = size;
                    packet.halfWidth = size;
                    extra.size = size;
                    packet.alpha = (osGetCount() * random_u32()) % 71 + 50;
                    extra.anglesAndSteps[2] = (osGetCount() * random_u32()) % 3;
                    extra.anglesAndSteps[3] = (osGetCount() * random_u32()) % 3;
                    extra.amplitudeX = (RANDF_LIT() * 0.15f + 0.3f) * extra.size;
                    extra.amplitudeY = (RANDF_LIT() * 0.15f + 0.3f) * extra.size;
                    bit40 = (random_u32() & 1) ? 0x40 : 0;
                    packet.flags = bit40 | ((random_u32() & 1) ? 0x80 : 0) | 0x4000 | 0x8000 | 0x20000 | 0x800000;
                    packet.red2 = (osGetCount() * random_u32()) % 56 + 80;
                    packet.red = (osGetCount() * random_u32()) % 46 + 180;
                    zone_sample_xz_and_heights(zone, &packet.position.x, &packet.position.z, &top, &bottom);
                    range = top - bottom;
                    y = RANDF_LIT() * (range * 0.5f) + (bottom + range * 0.25f);
                    packet.velocity.y = y;
                }
                above = fabsf(y - top);
                packet.position.y = y;
                below = fabsf(y - bottom);
                dist = (below < above) ? below : above;
                packet.gravity = (RANDF_LIT() * 0.75f + 0.25f) * dist;
            }
            packet.velocity.x = 2.0f * RANDF_LIT() * 3.1415927f;
            packet.velocity.z = RANDF_LIT() * 0.010000001f + 0.002f;
            collision_select_layer(0);
            packet.visibility = spatial_tree_find_leaf((s32)packet.position.x, (s32)packet.position.z);
            result = sprite_effect_create_with_ground(&packet, 2, NULL, 0x1C, 0xFF, 1);
            if (result != NULL) {
                memcpy(result + 1, &extra, 0x1C);
            }
            count -= 1.0f;
        } while (count > 1.0f);
    }
}

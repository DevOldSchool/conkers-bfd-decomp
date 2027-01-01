#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/particle_stream_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct StreamBurstSpriteLarge {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x2B];
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    u8 unk_58[0x10];
    s32 flags;
} StreamBurstSpriteLarge;

void colored_trail_emit(ColoredTrailEmission *, u8, s32, void *);

void particle_stream_burst_10_to_25(StreamBurstSpriteLarge *sprite) {
    ColoredTrailEmission descriptor;

    descriptor.countBase = 0xA;
    descriptor.countRange = 0xF;
    descriptor.position = sprite->position;
    if (sprite->flags & 0x1000) {
        descriptor.position.x += sprite->offset.x;
        descriptor.position.y += sprite->offset.y;
        descriptor.position.z += sprite->offset.z;
    }
    descriptor.widthBase = (sprite->halfWidth + sprite->halfHeight) * 0.5f * 0.0212f;
    descriptor.widthRange = (sprite->halfWidth + sprite->halfHeight) * 0.5f * 0.0532f;
    descriptor.gravityBase = -1.031f;
    descriptor.gravityRange = 0.0f;
    descriptor.speedBase = 8.0f;
    descriptor.speedRange = 8.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x56;
    descriptor.capacityBase = 3;
    descriptor.capacityRange = 2;
    descriptor.lifeBase = 0xF;
    descriptor.lifeRange = 0x1E;
    descriptor.trailFlags = 1;
    descriptor.motionFlags = 4;
    descriptor.primMode = 2;
    descriptor.envMode = 3;
    descriptor.secondColorBase[0] = 0xFF;
    descriptor.secondColorBase[1] = 0xC8;
    descriptor.secondColorBase[2] = 0xC8;
    descriptor.secondColorBase[3] = 0xFF;
    descriptor.secondColorRange[0] = 0;
    descriptor.secondColorRange[1] = 0x37;
    descriptor.secondColorRange[2] = 0x37;
    descriptor.secondColorRange[3] = 0;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.intensityBase = 0xFF;
    descriptor.intensityRange = 0;
    descriptor.renderMode = 1;
    descriptor.combineMode = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.fadeOutStart = 0xF;
    descriptor.fadeOutRate = 0x11;
    descriptor.widthDecayStart = 1;
    descriptor.widthDecayPaused = 0;
    descriptor.widthDecayFactor = 1.0f;
    descriptor.pointCallback = -1;
    descriptor.lengthCallback = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, (s32) sprite->eventKey, (s32) sprite->group, sprite);
}

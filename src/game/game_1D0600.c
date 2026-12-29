#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D0600.c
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

void colored_trail_emit(Game152B38Config *, u8, s32, void *);

void particle_stream_burst_10_to_25(StreamBurstSpriteLarge *sprite) {
    Game152B38Config descriptor;

    descriptor.countBase = 0xA;
    descriptor.countRange = 0xF;
    descriptor.position = sprite->position;
    if (sprite->flags & 0x1000) {
        descriptor.position.x += sprite->offset.x;
        descriptor.position.y += sprite->offset.y;
        descriptor.position.z += sprite->offset.z;
    }
    descriptor.sizeBase = (sprite->halfWidth + sprite->halfHeight) * 0.5f * 0.0212f;
    descriptor.sizeRange = (sprite->halfWidth + sprite->halfHeight) * 0.5f * 0.0532f;
    descriptor.spreadBase = -1.031f;
    descriptor.spreadRange = 0.0f;
    descriptor.speedBase = 8.0f;
    descriptor.speedRange = 8.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x56;
    descriptor.burstBase = 3;
    descriptor.burstRange = 2;
    descriptor.lifeBase = 0xF;
    descriptor.lifeRange = 0x1E;
    descriptor.kind = 1;
    descriptor.unk_42 = 4;
    descriptor.unk_43 = 2;
    descriptor.unk_44 = 3;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xC8;
    descriptor.colorBase[2] = 0xC8;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0x37;
    descriptor.colorRange[2] = 0x37;
    descriptor.colorRange[3] = 0;
    descriptor.fadeBase[0] = 0xFF;
    descriptor.fadeBase[1] = 0xFF;
    descriptor.fadeBase[2] = 0xFF;
    descriptor.fadeBase[3] = 0xFF;
    descriptor.fadeRange[0] = 0;
    descriptor.fadeRange[1] = 0;
    descriptor.fadeRange[2] = 0;
    descriptor.fadeRange[3] = 0;
    descriptor.unk_55 = 0xFF;
    descriptor.unk_56 = 0;
    descriptor.unk_57 = 1;
    descriptor.unk_58 = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 0xF;
    descriptor.period = 0x11;
    descriptor.repeat = 1;
    descriptor.unk_6A = 0;
    descriptor.scale = 1.0f;
    descriptor.unk_70 = -1;
    descriptor.unk_71 = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, (s32) sprite->eventKey, (s32) sprite->group, sprite);
}

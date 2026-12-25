#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_EDE60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_chain_resource_emitters.md
 */

void func_150C0A48(u8 *arg0);

void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_150C09B0(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, (s32) arg2, arg0 + 0x20, arg0 + 0x24, arg0);
}
void func_150C09F0(void *arg0) {
    func_150C0A48(arg0);
    func_15169804(arg0);
}
void func_150C0A1C(void *arg0) {
    func_150C0A48(arg0);
    func_15169824(arg0);
}
typedef struct {
    void *resource;
    s16 next_index;
    u8 pad6[2];
} GameEDE60ResourceEntry;

typedef struct {
    u8 pad0[0x40];
    GameEDE60ResourceEntry *entries;
    s16 first_index;
    s16 last_index;
} GameEDE60ResourceList;

void func_150C0A48(u8 *arg0) {
    GameEDE60ResourceList *list;
    GameEDE60ResourceEntry *entries;
    s32 index;
    s32 offset;

    list = (GameEDE60ResourceList *)arg0;
    index = list->first_index;
    if (index != -1) {
        entries = list->entries;
        do {
            offset = index * sizeof(GameEDE60ResourceEntry);
            func_1516972C(((GameEDE60ResourceEntry *)((u8 *)entries + offset))->resource);
            entries = list->entries;
            index = ((GameEDE60ResourceEntry *)((u8 *)entries + offset))->next_index;
        } while (index != -1);
    }
}
/* SDK memcpy alias and the matched allocator declaration. */
void *func_10022EC0(void *, const void *, u32);

typedef struct GameEDE60Emitter {
    u8 pad0;
    u8 field01;
    u8 pad2[0xA];
    u8 field0C;
    u8 padD[3];
    s32 unk_10;
    s32 unk_14;
    Vec3f *source;
    u8 pad1C[4];
    struct127 *target;
    u8 field24;
    u8 pad25[3];
    f32 rate;
    s16 count;              // entries
    s16 timer;
    u8 flags;
    u8 pad31[3];
    f32 lastX;
    f32 lastZ;
    f32 counter;
    GameEDE60ResourceEntry *entries;
    s16 first_index;
    s16 last_index;
} GameEDE60Emitter;         // size 0x48, the entries follow

void *func_150C0AC0(AttachedEffectPacket *arg0, u8 arg1, s32 arg2) {
    GameEDE60Emitter *allocated;
    s32 size;
    s16 index;

    size = (arg0->field_14 * 8) + 0x48;
    if (!(arg0->field_18 & 2)) {
        if (arg0->actor == 0) {
            return 0;
        }
        if (arg0->actor->interaction_state == 0) {
            return 0;
        }
    }
    allocated = func_15167A68(0x25, arg2, size, 1, arg1, 1);
    if (allocated == 0) {
        return 0;
    }
    func_10022EC0(&allocated->source, arg0, 0x1C);
    allocated->entries = (GameEDE60ResourceEntry *)(allocated + 1);
    if (arg0->field_18 & 2) {
        allocated->lastX = allocated->source->x;
        allocated->lastZ = allocated->source->z;
    } else {
        allocated->lastX = allocated->target->x_position;
        allocated->lastZ = allocated->target->z_position;
    }
    allocated->counter = 0.0f;
    allocated->first_index = -1;
    allocated->last_index = 0;
    for (index = 0; index < arg0->field_14 - 1; index++) {
        allocated->entries[index].next_index = index + 1;
    }
    allocated->entries[arg0->field_14 - 1].next_index = -1;
    allocated->unk_10 = 1;
    allocated->unk_14 = 0;
    return allocated;
}
typedef struct GameEDE60Packet {
    u32 geometrySet, geometryClear;
    s16 modes, timer;
    u32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3f position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ, gravity;
    u32 flags;
    u8 pad5C[4];
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 pad66[0xA];
} GameEDE60Packet;

f32 func_150ADA68(void);

void func_150C0C38(GameEDE60Emitter *arg0) {
    GameEDE60Emitter *self;
    u8 kill;
    Vec3f position;
    s32 i;
    GameEDE60Packet packet;
    void *owner;
    f32 sinv;
    f32 cosv;
    f32 radius;

    self = arg0;
    kill = 0;
    if (!(arg0->flags & 2)) {
        if (arg0->target->interaction_state == 0) kill = 1;
        if (arg0->target->unique_id != arg0->field24) kill = 1;
        position.x = arg0->target->x_position;
        position.y = arg0->target->groundY;
        position.z = arg0->target->z_position;
    } else {
        func_10022EC0(&position, arg0->source, 0xC);
        position.y -= 65.0f;
    }
    if (kill == 0) {
        u8 enabled;
        u8 random;
        u8 flip;
        i = arg0->first_index;
        enabled = 1;
        if (i != -1) {
            do {
                *(Vec3f *)&((SpriteEffect *)arg0->entries[i].resource)->position = position;
                i = arg0->entries[i].next_index;
            } while (i != -1);
        }
        if (arg0->flags & 4) {
            if (arg0->target->animationId.uh != 0x1D && arg0->target->animationId.uh != 0x1E) enabled = 0;
        }
        if (arg0->target->xz_velocity < 3.0f) enabled = 0;
        if ((position.x != arg0->lastX || position.z != arg0->lastZ) && enabled) {
            arg0->counter += arg0->rate * D_800BE9A4;
            if (arg0->counter > 1.0f) {
                s32 index;
                packet.texture = 0x6C;
                packet.modes = 0x5103;
                packet.geometrySet = 0x200005;
                packet.geometryClear = 0x1F0600;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.colorAlpha = 0xFF;
                packet.intensity = 0xFF;
                packet.velocityX = 0.0f;
                packet.velocityY = 0.0f;
                packet.velocityZ = 0.0f;
                packet.gravity = 0.0f;
                packet.fadeTime = 0x1E;
                packet.fadeRate = 8;
                packet.flags = 0x80DE01;
                packet.field60 = 8;
                packet.field61 = 6;
                packet.updateCallback = -1;
                packet.expiredCallback = 0;
                packet.drawCallback = -1;
                packet.callbackSet = 0;
                owner = arg0;
                while (arg0->counter > 1.0f && self->last_index != -1) {
                    index = arg0->last_index;
                    random = func_150ADA20() & 0xFF;
                    sinv = func_151423D8(random - 0x40);
                    cosv = func_151423D8(random);
                    radius = func_150ADA68() * 33.0f + 40.0f;
                    packet.red2 = 0x52;
                    packet.green2 = 0x6B;
                    packet.blue2 = 0x97;
                    packet.red = 0x87;
                    packet.green = 0x6B;
                    packet.blue = 0x97;
                    packet.alpha = func_150ADA20() % 121U + 0x50;
                    packet.halfWidth = packet.halfHeight = func_150ADA68() * 17.0f + 67.0f;
                    packet.position = position;
                    packet.offsetX = radius * sinv;
                    packet.offsetY = 0.0f;
                    packet.offsetZ = radius * cosv;
                    packet.flags &= ~0xC0;
                    flip = func_150ADA20() & 1 ? 0x80 : 0;
                    packet.flags |= (func_150ADA20() & 1 ? 0x40 : 0) | flip;
                    packet.timer = packet.field22 = func_150ADA20() % 22U + 0x46;
                    packet.field24 = 1.035227f;
                    arg0->entries[index].resource = func_15130280(&packet, 1, NULL, 4, arg0->field0C, arg0->field01);
                    if (arg0->entries[index].resource != NULL) {
                        func_10022EC0((SpriteEffect *)arg0->entries[index].resource + 1, &owner, 4);
                        arg0->last_index = arg0->entries[index].next_index;
                        arg0->entries[index].next_index = arg0->first_index;
                        arg0->first_index = index;
                    }
                    arg0->counter -= 1.0f;
                }
                while (arg0->counter > 1.0f) arg0->counter -= 1.0f;
            }
        }
        arg0->lastX = position.x;
        arg0->lastZ = position.z;
    }
    if (arg0->flags & 1) {
        arg0->timer -= D_800BE9E4;
        if (arg0->timer < 0) kill = 1;
    }
    if (kill) func_1516972C(arg0);
}
void func_150C1198(SpriteEffect *arg0) {
    GameEDE60ResourceList *list;
    s16 index;
    s16 previous;
    s32 found;

    list = *(GameEDE60ResourceList **)(arg0 + 1);
    found = 0;
    previous = -1;
    index = list->first_index;
    if (index != -1) {
        do {
            if (arg0 == list->entries[index].resource) {
                found = 1;
            } else {
                previous = index;
                index = list->entries[index].next_index;
            }
        } while ((index != -1) && (found == 0));
    }
    if (found != 0) {
        if (index == list->first_index) {
            list->first_index = list->entries[index].next_index;
        } else {
            list->entries[previous].next_index = list->entries[index].next_index;
        }
        list->entries[index].next_index = list->last_index;
        list->last_index = index;
    }
}

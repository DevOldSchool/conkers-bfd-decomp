#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_render_view.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/characterflamethrower.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_characterflamethrower.md
 */


struct CharacterFlamethrowerActor;
void flamethrower_trail_apply_attacks(struct CharacterFlamethrowerActor *arg0, f32 arg1, s32 arg2);
void sound_play_with_pan(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void flamethrower_trail_release(void *arg0);
void sound_stop(u16 arg0);
struct CharacterFlamethrowerPanel *texture_scroll_add_to_list(s32, s32, s32, s32, s32, s32, s32);

typedef struct CharacterFlamethrowerDispatch {
    char pad0[0x18];
    struct CharacterFlamethrowerBinding *bindings;
    s32 unk1C;
} CharacterFlamethrowerDispatch;

typedef struct CharacterFlamethrowerEmitter {
    f32 rate;
    f32 rate_range;
    s16 life;
    s16 life_range;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    s16 unk80;
    s16 unk82;
    f32 unk84;
    u8 unk88;
    u8 unk89;
    char pad8A[2];
    f32 unk8C;
} CharacterFlamethrowerEmitter;

typedef struct CharacterFlamethrowerSmokeEmitter {
    Vec3f offset;
    f32 rate;
    f32 rate_range;
    s32 fade;
    s32 fade_range;
    s16 life;
    s16 life_range;
    f32 size;
    f32 size_range;
    f32 speed;
    f32 speed_range;
    f32 spread;
    f32 growth;
    f32 growth_range;
    s16 alpha;
    s16 alpha_range;
    s16 unk_40;
    s16 unk_42;
} CharacterFlamethrowerSmokeEmitter;

typedef struct CharacterFlamethrowerParticleEmitter {
    Vec3f offset;
    f32 rate;
    f32 rate_range;
    s16 life;
    s16 life_range;
    s16 alpha;
    s16 alpha_range;
    f32 size;
    f32 size_range;
    f32 speed;
    f32 speed_range;
    f32 spread;
    f32 unk_30;
    f32 unk_34;
    s16 fadeTime;
    s16 fadeRate;
} CharacterFlamethrowerParticleEmitter;

typedef struct CharacterFlamethrowerState {
    Actor *identity;
    u8 generation;
    u8 joint;
    u8 flags6;
    char unk_7;
    Vec3f first;
    Vec3f second;
    f32 gravity;
    f32 unk_24;
    f32 maxLength;
    f32 width;
    f32 size_rate;
    char pad34;
    s8 attackCallback;
    s8 endCallback;
    char pad37;
    s8 moveSoundCallback;
    s8 stopSoundCallback;
    u8 pointAlpha;
    char pad3B;
    f32 fadeStartFraction;
    f32 textureSpeed;
    f32 textureScale;
    s8 continueCallback;
    char pad49[3];
    union {
        CharacterFlamethrowerEmitter emitter;
        struct {
            char pad4C[0x1A];
            u16 soundHandle;
        } jet;
    } kind;
    CharacterFlamethrowerSmokeEmitter smoke;
    CharacterFlamethrowerParticleEmitter particle;
    Vec3f unk_110;
    Vec3f unk_11C;
    f32 unk_128;
    f32 unk_12C;
    u16 soundHandle;
    char pad132[2];
    f32 unk134;
    f32 unk_138;
    f32 unk_13C;
    f32 fadeAlpha;
    f32 textureOffset;
    LightEffect *light;
    f32 spacing;
    u8 flags150;
    s8 unk_151;
    s16 unk_152;
    char unk_154[4];
    s32 unk158;             // unk158 and unk15C: FlamethrowerTimerParams.animations
    s32 unk15C;
} CharacterFlamethrowerState;

typedef struct CharacterFlamethrowerActor {
    char pad0;
    u8 group;
    char pad2[0xA];
    u8 unkC;
    char padD[3];
    f32 position[3];
    char pad1C[0x2];
    u16 flags1E;
    char pad20[0x5];
    u8 point_capacity;
    char pad26[0x6];
    s8 unk2C;
    s8 point_index;
    s8 point_end;
    char pad2F[0x1];
    s8 unk30;
    char pad31[0xA];
    u8 unk3B;
    char pad3C[0x18];
    Vec3f last_position;
    char pad60[0x34];
    void *points;
    CharacterFlamethrowerState *state;
} CharacterFlamethrowerActor;

typedef struct CharacterFlamethrowerContext {
    LightEffect light;
    f32 values[8];
    CharacterFlamethrowerActor *actor;
} CharacterFlamethrowerContext;

typedef struct CharacterFlamethrowerControl {
    char pad0[0x12];
    char unk12;
    char unk13;
} CharacterFlamethrowerControl;

typedef struct CharacterFlamethrowerLocal {
    CharacterFlamethrowerActor *actor;
    u8 unk4;
} CharacterFlamethrowerLocal;

void trail_effect_send_event(void *arg0, u8 arg1, CharacterFlamethrowerActor *arg2);

void flamethrower_light_release(struct CharacterFlamethrowerContext *);

void *memory_alloc(s32, s32, s32, s32); /* extern */

CharacterFlamethrowerListNode *texture_scroll_alloc_node(
    s32 arg0,
    CharacterFlamethrowerListNode **arg1,
    CharacterFlamethrowerListNode **arg2
) {
    CharacterFlamethrowerListNode *node;
    CharacterFlamethrowerListNode *head;

    node = memory_alloc(arg0, 1, 0, 0);
    if (node != 0) {
        node->previous = 0;
        head = *arg2;
        if (head != 0) {
            node->next = head;
            (*arg2)->previous = node;
            *arg2 = node;
        } else {
            node->next = 0;
            *arg2 = node;
            *arg1 = node;
        }
    }
    return node;
}

void texture_scroll_noop(void) {
}
CharacterFlamethrowerListNode *texture_scroll_alloc_node(s32, CharacterFlamethrowerListNode **, CharacterFlamethrowerListNode **);
void texture_scroll_init(void) {
    gTextureScrollBindingTail = gTextureScrollBindingHead = 0;
    gTextureScrollTail = gTextureScrollHead = 0;
    gTextureScrollNextUnnamedId = -2;
}

s32 texture_scroll_find_tile_command(Gfx *commands, s32 texture, s32 occurrence, s32 *count) {
    s32 index;
    s32 scan;
    s8 opcode;
    s8 tile;
    s8 next;

    *count = 0;
    index = -1;
    for (;;) {
        index++;
        while (*(s8 *)&commands[index] != -3 && *(s8 *)&commands[index] != -0x21) {
            index++;
        }
        if (*(s8 *)&commands[index] == -0x21) {
            return -1;
        }
        if (commands[index].words.w1 == gFlatAssetData[texture] || texture == 0) {
            if (occurrence-- < 1) {
                break;
            }
        }
    }
    opcode = *(s8 *)&commands[index];
    while (opcode != -0xE) {
        index++;
        opcode = *(s8 *)&commands[index];
    }
    scan = index;
    do {
        (*count)++;
        scan++;
        tile = *(s8 *)&commands[scan];
        scan++;
        next = *(s8 *)&commands[scan];
    } while (tile == -0xB && next == -0xE);
    return index;
}
CharacterFlamethrowerPanel *texture_scroll_create(s32 identity, s32 dimensions, s32 position, s32 doubled) {
    CharacterFlamethrowerPanel *node;
    CharacterFlamethrowerPanel *result;
    register s32 scaled_width;
    register s32 width;
    register s32 scaled_height;
    register s32 height;
    s32 index;

    node = (CharacterFlamethrowerPanel *)texture_scroll_alloc_node(sizeof(CharacterFlamethrowerPanel), &gTextureScrollTail, &gTextureScrollHead);
    result = node;
    if (node != 0) {
        node->bindings = 0;
        for (index = 0; index < 5; index++) {
            node->first[index] = -1;
        }
        for (index = 0; index < 5; index++) {
            node->second[index] = -1;
        }
        node->identity = identity;
        scaled_width = ((dimensions >> 12) & 0xFFF) + 2;
        scaled_height = (dimensions & 0xFFF) + 2;
        width = scaled_width;
        height = scaled_height;
        if (doubled != 0) {
            scaled_width = width * 2;
            scaled_height = height * 2;
        }
        node->position[0] = (position >> 12) & 0xFFF;
        node->position[1] = position & 0xFFF;
        node->width = scaled_width;
        node->height = scaled_height;
        node->position[0] *= 8;
        node->position[1] *= 8;
        node->active = 1;
    }
    return result;
}
s16 texture_scroll_keep_tile_index(s16 index, s32 panel, s32 dimensions, s32 doubled) {
    return index;
}
s32 texture_scroll_find_tile_command(Gfx *, s32, s32, s32 *);

s32 texture_scroll_add(Gfx *commands, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 occurrence;
    s32 index;
    s32 dimensions;
    s32 count;
    s32 key;
    s32 position;
    CharacterFlamethrowerPanel *panel;

    occurrence = arg3;
    panel = 0;
    if (commands == 0) {
        return 0;
    }
    if (arg3 == -1) {
        occurrence = 0;
    }
    do {
        index = texture_scroll_find_tile_command(commands, arg1, occurrence, &count);
        if (index == -1) {
            arg3 = 0;
            continue;
        }
        if (arg1 == 0) {
            arg1 = gTextureScrollNextUnnamedId;
        }
        // RULE-EXCEPTION: selection of twin texture_scroll_add_to_list (ruling of 2026-12-25): the search below compares with 0, so key is
        // never read here and the ROM shows no test. The statement is copied from texture_scroll_add_to_list; other arm values and the ?: form give the same
        // bytes. The ROM only shows arg4 loaded at 0x15195B00 (lw $s6,0x70($sp)) and stored back at 0x15195CBC (sw $s6,0x70($sp)); without the
        // selection it scores 1408, with an empty if 2935.
        if (arg4 != 0) {
            key = -1;
        } else {
            key = arg1;
        }
        dimensions = commands[index].words.w1;
        position = commands[index].words.w0;
        panel = (CharacterFlamethrowerPanel *)gTextureScrollTail;
        while (panel != 0 && panel->identity != 0) {
            panel = (CharacterFlamethrowerPanel *)panel->links.previous;
        }
        if (panel == 0) {
            panel = texture_scroll_create(arg1, dimensions, position, arg2);
            if (panel != 0) {
                arg4 = 0;
                panel->control12 = arg6;
                panel->control13 = arg7;
            } else {
                return 0;
            }
        } else {
            index = texture_scroll_keep_tile_index(index, (s32)panel, dimensions, arg2);
            arg4 = 0;
        }
        if (panel->active < count) {
            panel->active = count;
        }
        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): key holds the panel key selection above, then the free slot
        // index here. The ROM does not show which local was shared: the index is only ever in $v0 (0x15195C08, 0x15195C5C) and the 0x60 frame
        // (0x15195AA8) has no room for another local; a separate local in each arm grows it to 0x68 and scores 374, one shared by both arms 3041.
        if (arg5 == 0) {
            key = 0;
            while (key < 5 && panel->first[key] != -1) {
                key++;
            }
            if (key < 5) {
                panel->first[key] = index;
                panel->unk_30[key] = count;
            }
        } else {
            key = 0;
            while (key < 5 && panel->second[key] != -1) {
                key++;
            }
            if (key < 5) {
                panel->second[key] = index;
                panel->unk_35[key] = count;
            }
        }
        occurrence++;
    } while (arg3 == -1);
    if (arg1 == gTextureScrollNextUnnamedId) {
        gTextureScrollNextUnnamedId--;
    }
    return (s32)panel;
}
typedef struct CharacterFlamethrowerBinding {
    CharacterFlamethrowerListNode links;
    s32 identity;
    u16 kind;
    u8 flags;
    u8 padF;
    struct CharacterFlamethrowerBinding *next;
} CharacterFlamethrowerBinding;

void texture_scroll_bind_command(CharacterFlamethrowerDispatch *owner, s32 identity, s32 kind, s32 flags) {
    CharacterFlamethrowerBinding *tail;
    CharacterFlamethrowerBinding *node;

    node = owner->bindings;
    if (node != 0) {
        tail = node;
        do {
            if (identity == tail->identity && kind == tail->kind) {
                return;
            }
            node = tail->next;
            if (node != 0) {
                tail = node;
                node = node->next;
            }
        } while (node != 0);
        node = (CharacterFlamethrowerBinding *)texture_scroll_alloc_node(sizeof(CharacterFlamethrowerBinding), &gTextureScrollBindingTail, &gTextureScrollBindingHead);
        tail->next = node;
    } else {
        node = (CharacterFlamethrowerBinding *)texture_scroll_alloc_node(sizeof(CharacterFlamethrowerBinding), &gTextureScrollBindingTail, &gTextureScrollBindingHead);
        owner->bindings = node;
    }
    node->identity = identity;
    node->kind = kind;
    node->flags = flags;
    node->next = 0;
}
s32 texture_scroll_find_tile_command(Gfx *, s32, s32, s32 *);

CharacterFlamethrowerPanel *texture_scroll_add_to_list(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 occurrence;
    s32 index;
    s32 dimensions;
    s32 count;
    s32 key;
    s32 position;
    // RULE-EXCEPTION: uninitialised read, panel is returned unset when the first lookup fails; the reference loads its never-stored home (lw $s0,0x44($sp) at 0x15195E34), panel = 0 adds move $s0,$zero (scores 400)
    CharacterFlamethrowerPanel *panel;

    occurrence = arg3;
    if (arg0 == 0) {
        return 0;
    }
    if (gPaused != 0) {
        return 0;
    }
    if (arg3 == -1) {
        occurrence = 0;
    }
    do {
        index = texture_scroll_find_tile_command((Gfx *)arg0, arg1, occurrence, &count);
        if (index == -1) {
            arg3 = 0;
            continue;
        }
        if (arg1 == 0) {
            arg1 = gTextureScrollNextUnnamedId;
        }
        if (arg4 != 0) {
            key = -1;
        } else {
            key = arg1;
        }
        panel = (CharacterFlamethrowerPanel *)gTextureScrollTail;
        while (panel != 0 && key != panel->identity) {
            panel = (CharacterFlamethrowerPanel *)panel->links.previous;
        }
        dimensions = ((Gfx *)arg0)[index].words.w1;
        position = ((Gfx *)arg0)[index].words.w0;
        if (panel == 0) {
            panel = texture_scroll_create(arg1, dimensions, position, arg2);
            if (panel != 0) {
                arg4 = 0;
                panel->control12 = arg5;
                panel->control13 = arg6;
            } else {
                return 0;
            }
        } else {
            index = texture_scroll_keep_tile_index(index, (s32)panel, dimensions, arg2);
            arg4 = 0;
        }
        if (panel->active < count) {
            panel->active = count;
        }
        texture_scroll_bind_command((CharacterFlamethrowerDispatch *)panel, arg0, index, count);
        occurrence++;
    } while (arg3 == -1);
    if (arg1 == gTextureScrollNextUnnamedId) {
        gTextureScrollNextUnnamedId--;
    }
    return panel;
}


CharacterFlamethrowerPanel *texture_scroll_add_to_object(
    PlacedObject *arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    s32 arg6
) {
    return texture_scroll_add_to_list((s32)arg0->commands, arg1, arg2, arg3, arg4, arg5, arg6);
}

void texture_scroll_update(s32 arg0, s32 arg1) {
    s32 index;
    u32 commands[8];
    CharacterFlamethrowerPanel *panel;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 tileX;
    s32 tileY;
    s32 count;
    s32 slot;
    CharacterFlamethrowerBinding *binding;

    panel = (CharacterFlamethrowerPanel *)gTextureScrollTail;
    while (panel != 0) {
        width = panel->width;
        height = panel->height;
        x = panel->position[0];
        y = panel->position[1];
        tileX = x / 8 + 2;
        tileY = y / 8 + 2;
        if (tileX >= width) {
            tileX -= width;
        }
        if (tileY >= height) {
            tileY -= height;
        }
        for (count = 0; count < 8 && count < panel->active; count++) {
            commands[count] = ((tileX & 0xFFF) << 12) | 0xF2000000 | (tileY & 0xFFF);
            tileX /= 2;
            tileY /= 2;
        }
        width *= 8;
        height *= 8;
        if (gPaused == 0) {
            x += (s8)panel->control12 * gFrameTicks;
            y += (s8)panel->control13 * gFrameTicks;
        }
        if (x < 0) {
            x += width;
        } else if (x >= width) {
            x -= width;
        }
        if (y < 0) {
            y += height;
        } else if (y >= height) {
            y -= height;
        }
        panel->position[0] = x;
        panel->position[1] = y;
        for (slot = 0; slot < 5 && panel->first[slot] != -1; slot++) {
            index = panel->first[slot];
            for (count = 0; count < panel->unk_30[slot]; count++) {
                *(u32 *)(arg0 + (index + count * 2) * 8) = commands[count];
            }
        }
        for (slot = 0; slot < 5 && panel->second[slot] != -1; slot++) {
            index = panel->second[slot];
            for (count = 0; count < panel->unk_35[slot]; count++) {
                *(u32 *)(arg1 + (index + count * 2) * 8) = commands[count];
            }
        }
        binding = panel->bindings;
        while (binding != 0) {
            index = binding->kind;
            for (count = 0; count < binding->flags; count++) {
                *(u32 *)(binding->identity + (index + count * 2) * 8) = commands[count];
            }
            // RULE-EXCEPTION: redundant test, the reference tests next before copying it (0x151962D8 beqz $v0, or $t3,$zero,$zero then or $t3,$v0,$zero); binding = binding->next scores 920
            if (binding->next != 0) {
                binding = binding->next;
            } else {
                binding = 0;
            }
        }
        panel = (CharacterFlamethrowerPanel *)panel->links.previous;
    }
}

void texture_scroll_set_speed(CharacterFlamethrowerControl *arg0, s32 arg1, s32 arg2) {
    if (arg0 != 0) {
        arg0->unk12 = arg1;
        arg0->unk13 = arg2;
    }
}
typedef struct CharacterFlamethrowerJet {
    Actor *owner;
    u8 unk4;
    u8 jointIndex;
    u8 unk6;
    s8 powerCallback;
    Vec3f unk8;
    Vec3f unk14;
    Vec3f unk20;
    Vec3f unk2C;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    u8 texture;
    u8 unk51;
    u8 unk52;
    u8 intensity;
    u8 delay;
    f32 unk58;
    f32 unk5C;
    s8 startCallback;
    s8 hitCallback;
    s8 endCallback;
    s8 startSoundCallback;
    s8 moveSoundCallback;
    s8 stopSoundCallback;
    s16 soundHandle;
    s8 pointCallback;
    u8 flameStyle;
    u8 unk6A;
    f32 unk6C;
    f32 unk70;
    u8 burstPreset;
    f32 unk78;
    f32 unk7C;
    u8 emissionPreset;
    f32 unk84;
    f32 unk88;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
} CharacterFlamethrowerJet;

void flame_jet_free_later(TrailEffect *effect) {
    CharacterFlamethrowerJet *jet;
    s8 stopSoundIndex;
    s8 endIndex;

    jet = effect->data;
    stopSoundIndex = jet->stopSoundCallback;
    if (stopSoundIndex != -1) {
        gFlameJetStopSoundCallbacks[stopSoundIndex](effect);
    }
    endIndex = jet->endCallback;
    if (endIndex != -1) {
        gFlameJetEndCallbacks[endIndex](effect);
    }
    trail_effect_free_later(effect);
}
void flame_jet_free(TrailEffect *effect) {
    CharacterFlamethrowerJet *jet;
    s8 stopSoundIndex;
    s8 endIndex;

    jet = effect->data;
    stopSoundIndex = jet->stopSoundCallback;
    if (stopSoundIndex != -1) {
        gFlameJetStopSoundCallbacks[stopSoundIndex](effect);
    }
    endIndex = jet->endCallback;
    if (endIndex != -1) {
        gFlameJetEndCallbacks[endIndex](effect);
    }
    trail_effect_free(effect);
}
typedef struct CharacterFlamethrowerJetTemplate {
    s16 timer;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    s32 capacity;
    u8 jointIndex;
    Vec3f unk18;
    Vec3f unk24;
    s8 powerCallback;
    u8 unk31;
    u8 intensity;
    u8 delay;
    f32 unk34;
    f32 unk38;
    s8 startCallback;
    s8 hitCallback;
    s8 endCallback;
    s8 startSoundCallback;
    s8 moveSoundCallback;
    s8 stopSoundCallback;
    s8 pointCallback;
    u16 flags;
    u8 flameStyle;
    u8 unk47;
    f32 unk48;
    u8 burstPreset;
    f32 unk50;
    u8 emissionPreset;
    f32 unk58;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F;
} CharacterFlamethrowerJetTemplate;

typedef struct CharacterFlamethrowerJetSpawn {
    f32 position[3];
    s16 timer;
    u16 flags;
    s32 callbackSet;
    u8 updateCallback3;
    u8 capacity;
} CharacterFlamethrowerJetSpawn;

typedef struct CharacterFlamethrowerFlameStyle {
    f32 width;
    f32 height;
    s16 life;
    s16 lifeRange;
} CharacterFlamethrowerFlameStyle;

typedef struct {
    f32 radius, speed, speedRange, size, sizeRange, growth, growthRange;
    s16 life, lifeRange, fade, fadeRange;
} CharacterFlamethrowerBurstPreset;

typedef struct CharacterFlamethrowerEmissionPreset {
    f32 radius;
    f32 speed;
    f32 speed_range;
    s16 acceleration;
    s16 acceleration_range;
    s16 fade;
    s16 fade_range;
    s16 size;
    s16 size_range;
} CharacterFlamethrowerEmissionPreset;

/* Flame styles, burst and emission presets, and jet templates.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const CharacterFlamethrowerFlameStyle sFlameJetStyles[2] = {
    { 1.0f, 1.0f, 9, 12 },
    { 0.656f, 1.3f, 5, 12 },
};

static const CharacterFlamethrowerBurstPreset sFlameJetBurstPresets[2] = {
    { 20.0f, 0.114f, 0.506f, 5.0f, 12.0f, 0.0f, 0.47f, 55, 10, 3, 7 },
    { 20.0f, 0.5f, 0.8f, 5.0f, 5.0f, 1.0f, 1.0f, 17, 10, 3, 2 },
};

static const CharacterFlamethrowerEmissionPreset sFlameJetEmissionPresets[2] = {
    { 45.19f, 40.0f, 25.0f, -314, 186, 8, 11, 385, 386 },
    { 40.0f, 30.0f, 20.0f, -100, 70, 10, 20, 200, 150 },
};

static const CharacterFlamethrowerJetTemplate sFlameJetTemplates[7] = {
    {
        600, 1.141f, 1.04f, 255, 20, 12,
        { 0.0f, 0.0f, 80.0f }, { 0.0f, -2.0f, 102.0f },
        0, 30, 155, 20, 4.8f, 17.0f,
        -1, 0, -1, -1, -1, -1, 0,
        2, 0, 127, 0.726f, 0, 0.226f, 0, 0.135f, 6, 42, 6, 42,
    },
    {
        30, 0.1f, 0.49f, 255, 24, 0,
        { 0.0f, 40.0f, 8.0f }, { 0.0f, 40.0f, 10.0f },
        2, 192, 255, 8, 1.2f, 0.9f,
        -1, -1, -1, -1, -1, -1, -1,
        3, 0, 127, 0.726f, 0, 0.226f, 0, 0.135f, 6, 42, 6, 42,
    },
    {
        30, 0.1f, 0.49f, 255, 24, 0,
        { 0.0f, 40.0f, 8.0f }, { 0.0f, 40.0f, 10.0f },
        2, 192, 255, 8, 1.2f, 0.9f,
        -1, -1, -1, -1, -1, -1, -1,
        3, 0, 127, 0.726f, 0, 0.226f, 0, 0.135f, 6, 42, 6, 42,
    },
    {
        600, 1.141f, 1.04f, 255, 20, 13,
        { 22.0f, 22.0f, 165.0f }, { 22.0f, 22.0f, 180.0f },
        0, 40, 255, 19, 4.8f, 17.0f,
        0, -1, 0, 0, 0, 0, -1,
        2, 0, 127, 0.726f, 0, 0.226f, 0, 0.135f, 6, 42, 6, 42,
    },
    {
        600, 0.0f, 2.14f, 255, 20, 9,
        { -4.734001f, -111.957596f, 33.473396f }, { -8.837997f, -159.75f, 33.473396f },
        0, 12, 200, 0, 4.0f, 9.0f,
        -1, -1, -1, -1, -1, -1, 0,
        2, 1, 100, 0.8f, 1, 0.15f, 1, 0.2f, 6, 42, 6, 42,
    },
    {
        600, 0.0f, 2.14f, 255, 20, 9,
        { -4.734001f, -111.957596f, 33.473396f }, { -8.837997f, -159.75f, 33.473396f },
        0, 12, 200, 0, 4.0f, 9.0f,
        -1, 1, -1, -1, -1, -1, 0,
        2, 1, 100, 0.8f, 1, 0.15f, 1, 0.2f, 6, 42, 6, 42,
    },
    {
        600, 0.0f, 2.14f, 255, 20, 9,
        { 12.0f, -44.0f, 136.0f }, { 12.0f, -54.0f, 175.0f },
        0, 12, 200, 0, 4.0f, 9.0f,
        -1, 2, -1, 0, 0, 0, 0,
        2, 1, 100, 0.8f, 1, 0.15f, 1, 0.2f, 6, 42, 6, 42,
    },
};
void matrix_transform_offset(const f32 *, f32 *, s32);
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void *flame_jet_create(Actor *owner, s32 arg1, u8 arg2, s32 group) {
    s8 kind;
    CharacterFlamethrowerJetSpawn spawn;
    CharacterFlamethrowerJet local;
    TrailEffect *result;
    s32 matrix;
    const CharacterFlamethrowerJetTemplate *entry;
    CharacterFlamethrowerJet *jet;

    if (owner == NULL) {
        return NULL;
    }
    if (owner->jointMatrices == 0) {
        return NULL;
    }
    local.owner = owner;
    entry = &sFlameJetTemplates[arg1];
    local.unk4 = owner->unique_id;
    local.unk6 = 2;
    local.texture = 0;
    local.unk4C = 0.0f;
    local.unk70 = 0.0f;
    local.unk7C = 0.0f;
    local.unk88 = 0.0f;
    local.startCallback = entry->startCallback;
    local.hitCallback = entry->hitCallback;
    local.endCallback = entry->endCallback;
    spawn.timer = entry->timer;
    local.unk40 = entry->unk4;
    local.unk48 = entry->unk8;
    local.unk51 = entry->unkC;
    spawn.capacity = entry->capacity;
    local.jointIndex = entry->jointIndex;
    local.unk8 = entry->unk18;
    local.unk14 = entry->unk24;
    local.powerCallback = entry->powerCallback;
    local.unk52 = entry->unk31;
    local.intensity = entry->intensity;
    local.delay = entry->delay;
    spawn.flags = entry->flags;
    local.unk6A = entry->unk47;
    local.burstPreset = entry->burstPreset;
    local.emissionPreset = entry->emissionPreset;
    local.startSoundCallback = entry->startSoundCallback;
    local.unk58 = entry->unk34;
    local.unk5C = entry->unk38;
    local.unk6C = entry->unk48;
    local.unk78 = entry->unk50;
    local.unk84 = entry->unk58;
    local.moveSoundCallback = entry->moveSoundCallback;
    local.stopSoundCallback = entry->stopSoundCallback;
    local.pointCallback = entry->pointCallback;
    local.flameStyle = entry->flameStyle;
    local.unk8C = entry->unk5C;
    local.unk8D = entry->unk5D;
    local.unk8E = entry->unk5E;
    local.unk8F = entry->unk5F;
    if (local.startSoundCallback != -1) {
        local.soundHandle = gFlameJetStartSoundCallbacks[local.startSoundCallback]();
    } else {
        local.soundHandle = 0;
    }
    matrix = (s32)&local.owner->jointMatrices[local.jointIndex];
    matrix_transform_offset(&local.unk8.x, &local.unk20.x, matrix);
    matrix_transform_offset(&local.unk14.x, &local.unk2C.x, matrix);
    spawn.callbackSet = 3;
    spawn.position[0] = local.unk20.x;
    spawn.position[1] = local.unk20.y;
    spawn.position[2] = local.unk20.z;
    local.unk3C = 0.0f;
    result = trail_effect_create((TrailEffectParams *)&spawn, (void *)0x90, 0x24, 2, 2, 2, 0, 0, 0,
                           arg2, group);
    if (result != NULL) {
        jet = result->data;
        memcpy(result->data,
                      &local, 0x90);
        kind = jet->powerCallback;
        if (kind != -1) {
            jet->unk38 = gFlameJetPowerCallbacks[kind](result, kind);
        } else {
            jet->unk38 = 0.0f;
        }
        if (local.startCallback != -1) {
            gFlameJetStartCallbacks[local.startCallback](result);
        }
    }
    return result;
}
typedef struct CharacterFlamethrowerRibbonNode {
    Vec3f position;
    Vec3f velocity;
    f32 width;
    s16 intensity;
    s8 delay;
    u8 alpha;
    u8 texture;
    u8 emitted;
    u8 pad22[2];
} CharacterFlamethrowerRibbonNode;

// RULE-EXCEPTION: layout, flame_jet_update_points needs each ring advance on one source line (120 when expanded over lines).
#define CHARACTER_FLAMETHROWER_NEXT_POINT(index, capacity) (index)++; if ((index) == (capacity)) (index) = 0
#define CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, capacity) (index)--; if ((index) < 0) (index) = (capacity) - 1

void flame_jet_emit_beams(struct CharacterFlamethrowerActor *, s32);

s32 flame_jet_update_points(CharacterFlamethrowerActor *trail) {
    CharacterFlamethrowerJet *state;
    CharacterFlamethrowerRibbonNode *points;
    s32 index;

    state = (CharacterFlamethrowerJet *)trail->state;
    points = trail->points;
    if (trail->unk2C < 2 && (state->unk6 & 1)) {
        return 0;
    }
    index = trail->point_end;
    while (index != trail->point_index) {
        CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, trail->point_capacity);
        points[index].velocity.y += state->unk40 * gFrameTimeStep;
        points[index].position.x += points[index].velocity.x * gFrameTimeStep;
        points[index].position.y += points[index].velocity.y * gFrameTimeStep;
        points[index].position.z += points[index].velocity.z * gFrameTimeStep;
        points[index].alpha = 0xFF;
        if (points[index].delay > 0) {
            points[index].delay -= gFrameTicks;
        } else {
            points[index].intensity -= state->unk52 * gFrameTicks;
        }
        if (points[index].intensity < state->unk6A && points[index].emitted == 0) {
            flame_jet_emit_beams(trail, index);
        }
        points[index].width += state->unk58 * gFrameTimeStep;
        if (points[index].intensity < 0) {
            state->unk6 &= ~2;
            while (index != trail->point_index) {
                CHARACTER_FLAMETHROWER_NEXT_POINT(trail->point_index, trail->point_capacity);
                trail->unk2C--;
            }
            points[trail->point_index].intensity = 0;
        }
    }
    if (state->unk6 & 2) {
        u8 alpha = 0;
        s16 count;

        index = trail->point_index;
        count = state->unk8C;
        do {
            points[index].alpha = alpha;
            alpha += state->unk8D;
            CHARACTER_FLAMETHROWER_NEXT_POINT(index, trail->point_capacity);
        } while (--count != 0 && index != trail->point_end);
    }
    if (state->unk6 & 4) {
        u8 fade = 0;
        s16 count;

        count = state->unk8E;
        index = trail->point_end;
        CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, trail->point_capacity);
        do {
            points[index].alpha = (points[index].alpha * fade) >> 8;
            fade += state->unk8F;
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, trail->point_capacity);
        } while (--count != 0 && index != trail->point_end);
    }
    if (state->moveSoundCallback != -1) {
        gFlameJetMoveSoundCallbacks[state->moveSoundCallback](trail);
    }
    if (state->pointCallback != -1) {
        gFlameJetPointCallbacks[state->pointCallback](trail);
    }
    if (state->hitCallback != -1 && gFlameJetHitCallbacks[state->hitCallback](trail) == 0) {
        return 0;
    }
    if (trail->unk2C > 0) {
        trail->last_position = points[trail->point_index].position;
    } else {
        trail->last_position.x = 0.0f;
        trail->last_position.y = 0.0f;
        trail->last_position.z = 0.0f;
    }
    return 1;
}
void flame_jet_emit_trails(struct CharacterFlamethrowerActor *, Vec3f *);
void flame_jet_emit_moving_effects(struct CharacterFlamethrowerActor *, Vec3f *);

s32 flame_jet_update_emit(CharacterFlamethrowerActor *arg0, s32 arg1) {
    CharacterFlamethrowerJet *state;
    CharacterFlamethrowerRibbonNode *points;
    Vec3f tip;
    s32 matrix;
    f32 inv;
    f32 t;
    f32 tStep;
    Vec3f delta1;
    Vec3f delta2;
    f32 dw;
    f32 dv;
    Vec3f start;
    Vec3f end;
    f32 v;
    f32 width;
    f32 step1x;
    f32 step1y;
    f32 step1z;
    f32 step2x;
    f32 step2y;
    f32 step2z;
    f32 stepWidth;
    f32 stepV;

    state = (CharacterFlamethrowerJet *)arg0->state;
    points = arg0->points;
    if (state->owner->jointMatrices == NULL) {
        return 0;
    }
    if (state->powerCallback != -1) {
        state->unk44 = gFlameJetPowerCallbacks[state->powerCallback](arg0, arg1);
    }
    matrix = (s32)&state->owner->jointMatrices[state->jointIndex];
    matrix_transform_offset(&state->unk8.x, arg0->position, matrix);
    matrix_transform_offset(&state->unk14.x, &tip.x, matrix);
    state->unk4C += state->unk48 * gFrameTimeStep;
    if (state->unk4C > 1.0f) {
        inv = 1.0f / state->unk4C;
        t = state->unk3C + gFrameTimeStep;
        start = state->unk20;
        end = state->unk2C;
        tStep = t * inv;
        width = state->unk5C + state->unk58 * t;
        v = state->unk38;
        delta1.x = arg0->position[0] - state->unk20.x;
        delta1.y = arg0->position[1] - state->unk20.y;
        delta1.z = arg0->position[2] - state->unk20.z;
        delta2.x = tip.x - state->unk2C.x;
        delta2.y = tip.y - state->unk2C.y;
        delta2.z = tip.z - state->unk2C.z;
        dw = state->unk5C - (state->unk5C + state->unk58 * t);
        dv = state->unk44 - v;
        step1x = delta1.x * inv;
        step1y = delta1.y * inv;
        step1z = delta1.z * inv;
        step2x = delta2.x * inv;
        step2y = delta2.y * inv;
        step2z = delta2.z * inv;
        stepWidth = dw * inv;
        stepV = dv * inv;
        for (;;) {
            state->unk7C += state->unk78;
            if (state->unk7C > 1.0f) {
                flame_jet_emit_trails(arg0, &tip);
            }
            state->unk88 += state->unk84;
            if (state->unk88 > 1.0f) {
                flame_jet_emit_moving_effects(arg0, &tip);
            }
            points[arg0->point_end].emitted = 0;
            points[arg0->point_end].position.x = start.x;
            points[arg0->point_end].position.y = start.y;
            points[arg0->point_end].position.z = start.z;
            points[arg0->point_end].velocity.x = (end.x - start.x) * v;
            points[arg0->point_end].velocity.y = (end.y - start.y) * v;
            points[arg0->point_end].velocity.z = (end.z - start.z) * v;
            points[arg0->point_end].width = width;
            points[arg0->point_end].intensity = state->intensity;
            points[arg0->point_end].delay = state->delay;
            points[arg0->point_end].alpha = 0xFF;
            points[arg0->point_end].texture = state->texture;
            state->texture += random_u32() % 6U + 3;
            points[arg0->point_end].velocity.y += state->unk40 * t;
            points[arg0->point_end].position.x += points[arg0->point_end].velocity.x * t;
            points[arg0->point_end].position.y += points[arg0->point_end].velocity.y * t;
            points[arg0->point_end].position.z += points[arg0->point_end].velocity.z * t;
            t -= tStep;
            CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_end, arg0->point_capacity);
            arg0->unk2C++;
            if (arg0->point_end == arg0->point_index) {
                CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_index, arg0->point_capacity);
                arg0->unk2C--;
            }
            start.x += step1x;
            start.y += step1y;
            start.z += step1z;
            end.x += step2x;
            end.y += step2y;
            end.z += step2z;
            v += stepV;
            width += stepWidth;
            state->unk4C -= 1.0f;
            if (!(state->unk4C > 1.0f)) {
                break;
            }
        }
        state->unk20 = start;
        state->unk2C = end;
        state->unk38 = v;
        state->unk3C = t;
    }
    return 1;
}
typedef struct CharacterFlamethrowerRibbonStyle {
    u8 pad0[0x51];
    u8 shade;
    u8 pad52[0xA];
    f32 width;
} CharacterFlamethrowerRibbonStyle;

void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Gfx *flame_jet_draw(u8 *arg0, Gfx *gdl, s16 arg2) {
    Vtx_t *vtx;
    CharacterFlamethrowerRibbonNode *records;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    CharacterFlamethrowerRibbonStyle *settings;
    Vec3f *camera;
    f32 length;
    s32 tc;
    Vec3f normal;
    s32 index;
    u8 curTexture;
    u8 nextTexture;
    u8 flag;
    u8 alpha;
    f32 width;
    s32 previous;

    if (((TrailEffect *)arg0)->count >= 2) {
        double_buffer_get(((TrailEffect *)arg0)->buffers, arg2, (((TrailEffect *)arg0)->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = &gCameras[arg2].position;
            settings = ((TrailEffect *)arg0)->data;
            records = ((TrailEffect *)arg0)->points;
            flag = 1;
            {
                TextureSource texture;
                u32 texel;

                texel = gFlameJetTexture.image;
                texture.image.table = &texel;
                texture.frames = gFlameJetTexture.frames;
                texture.width = gFlameJetTexture.width;
                texture.height = gFlameJetTexture.height;
                texture.format = gFlameJetTexture.format;
                texture.size = gFlameJetTexture.size;
                gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&texture, 0, 0, 0x100, 0x100, 0, 4, 0, &flag, 3);
            }
            gdl = render_set_env_color(gdl, settings->shade, settings->shade, settings->shade, 0xFF, &flag);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_combine_mode(gdl, 0xB, &flag);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (((TrailEffect *)arg0)->flags & 2) {
                index = ((TrailEffect *)arg0)->head - 1;
                if (index < 0) {
                    index = ((TrailEffect *)arg0)->capacity - 1;
                }
                cur = ((TrailEffect *)arg0)->position;
                next = records[index].position;
                curTexture = nextTexture = records[index].texture;
                width = settings->width;
            } else {
                previous = ((TrailEffect *)arg0)->head - 1;
                if (previous < 0) {
                    previous = ((TrailEffect *)arg0)->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = ((TrailEffect *)arg0)->capacity - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                curTexture = records[previous].texture;
                nextTexture = records[index].texture;
                width = records[index].width;
            }
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
            if (length == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = width / length;

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            tc = (curTexture + 0x100) << 6;
            alpha = (records[index].intensity * records[index].alpha) >> 8;
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = tc;
            vtx->tc[1] = 0x47C0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = tc;
            vtx->tc[1] = 0x4000;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = alpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                if (length == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    f32 scale = records[index].width / length;

                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                tc = (nextTexture + 0x100) << 6;
                alpha = (records[index].intensity * records[index].alpha) >> 8;
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = tc;
                vtx->tc[1] = 0x47C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = tc;
                vtx->tc[1] = 0x4000;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    memcpy(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                }
                curTexture = nextTexture;
                previous = index;
                index--;
                if (index < 0) {
                    index = ((TrailEffect *)arg0)->capacity - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                nextTexture = records[index].texture;
            } while (previous != ((TrailEffect *)arg0)->tail);
        }
    }
    return gdl;
}
f32 flame_jet_get_power_fixed_low(s32 arg0) {
    return 1.32f;
}

f32 flame_jet_get_power_tuned(s32 arg0) {
    return (f32)tuning_value_midpoint(0xA, "power", 1, 0x1F4,
                              "../Effects/CharacterFlameThrower/characterflamethrower.c", 0x8CC) * 0.01f;
}

f32 flame_jet_get_power_fixed_high(s32 arg0) {
    return 10.9f;
}

void flame_jet_stop(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerLocal sp18;

    if (actor != 0) {
        sp18.actor = actor;
        sp18.unk4 = actor->unk3B;
        trail_effect_send_event(&sp18, 8, actor);
    }
}

/* The payload of the beams that flame_jet_emit_beams throws. */
typedef struct CharacterFlamethrowerFlameMotion {
    f32 field0;
    f32 field4;
    f32 width;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 height;
    s16 field1C;
    s16 field1E;
    f32 field20;
    f32 field24;
    u8 pad28[4];
    s16 field2C;
    u8 pad2E[2];
    Vec3f end;
    Vec3f start;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    s16 field58;
    s16 field5A;
} CharacterFlamethrowerFlameMotion;

s32 flame_jet_beam_move(BeamEffect *effect) {
    CharacterFlamethrowerFlameMotion *motion = (CharacterFlamethrowerFlameMotion *)(effect + 1);
    f32 damp1;
    f32 grav;
    f32 damp2;

    damp1 = motion->field4C;
    grav = motion->field48;
    damp2 = motion->field50;
    motion->end.x *= damp1;
    motion->end.y += grav * gFrameTimeStep;
    motion->end.z *= damp1;
    motion->start.x *= damp2;
    motion->start.y += grav * gFrameTimeStep;
    motion->start.z *= damp2;
    effect->position.x += motion->end.x * gFrameTimeStep;
    effect->position.y += motion->end.y * gFrameTimeStep;
    effect->position.z += motion->end.z * gFrameTimeStep;
    effect->unk_40.x += motion->start.x * gFrameTimeStep;
    effect->unk_40.y += motion->start.y * gFrameTimeStep;
    effect->unk_40.z += motion->start.z * gFrameTimeStep;
    return 1;
}
s32 flame_jet_beam_grow_and_fade(BeamEffect *arg0) {
    CharacterFlamethrowerFlameMotion *motion = (CharacterFlamethrowerFlameMotion *)(arg0 + 1);
    f32 width;
    f32 height;
    f32 temp_fv1;

    height = arg0->height;
    temp_fv1 = motion->field54;
    width = arg0->width;
    arg0->height = (f32) (height - (height * temp_fv1));
    arg0->width = (f32) (width - (width * temp_fv1));
    if (arg0->timer < motion->field58) {
        arg0->alpha = (s8)(arg0->timer * motion->field5A);
    }
    return 1;
}
typedef struct CharacterFlamethrowerBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} CharacterFlamethrowerBeamVertex;

typedef struct CharacterFlamethrowerBeam {
    u8 unknown0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unknown4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} CharacterFlamethrowerBeam;



void *flame_jet_beam_build_vertices(CharacterFlamethrowerBeam *arg0, s16 arg1) {
    CharacterFlamethrowerBeamVertex *vertices;
    void *result;
    f32 progress;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    u8 fresh;
    Vec3f *eye;
    f32 scale;

    double_buffer_get(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            memcpy(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    progress = arg0->progress;
    dx = arg0->end.x - arg0->start.x;
    dy = arg0->end.y - arg0->start.y;
    dz = arg0->end.z - arg0->start.z;
    tip.x = arg0->start.x + dx * progress;
    tip.y = arg0->start.y + dy * progress;
    tip.z = arg0->start.z + dz * progress;
    eye = &gCameras[arg1].position;
    dx = tip.x - arg0->start.x;
    dy = tip.y - arg0->start.y;
    dz = tip.z - arg0->start.z;
    vx = arg0->start.x - eye->x;
    vy = arg0->start.y - eye->y;
    vz = arg0->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = arg0->start.x + nx;
    vertices->y = arg0->start.y + ny;
    vertices->z = arg0->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = arg0->start.x - nx;
    vertices->y = arg0->start.y - ny;
    vertices->z = arg0->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}
typedef union CharacterFlamethrowerEvent {
    struct {
        Actor *identity;
        u8 generation;
    } removed;
    struct {
        Actor *first;
        Actor *second;
        u8 first_generation;
        u8 second_generation;
    } replaced;
} CharacterFlamethrowerEvent;

void flame_jet_stop_emitting(struct CharacterFlamethrowerActor *);

void flame_jet_event(CharacterFlamethrowerActor *actor, CharacterFlamethrowerEvent *event, u8 kind) {
    s32 key;
    CharacterFlamethrowerState *state = actor->state;

    if (kind == 0 || kind == 2 || kind == 8) {
        if (event->removed.identity == state->identity || event->removed.generation == state->generation) {
            flame_jet_stop_emitting(actor);
        }
    } else if (kind == 0x2D) {
        actor = (CharacterFlamethrowerActor *)event->replaced.first;
        key = (s32)state->identity;
        if ((s32)actor == key) {
            state->identity = event->replaced.second;
            state->generation = event->replaced.second_generation;
            return;
        }
        key = (s32)event->replaced.second ^ key;
        if (key == 0) {
            state->identity = (Actor *)actor;
            state->generation = event->replaced.first_generation;
        }
    }
}
typedef struct CharacterFlamethrowerFlamePoint {
    Vec3f position;
    Vec3f origin;
    f32 radius;
    u8 pad1C[5];
    u8 emitted;
    u8 pad22[2];
} CharacterFlamethrowerFlamePoint;

void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);

typedef struct CharacterFlamethrowerFlameObject {
    u8 unk_000[0x110];
    CharacterFlamethrowerFlameMotion motion;
} CharacterFlamethrowerFlameObject;

void flame_jet_emit_beams(CharacterFlamethrowerActor *arg0, s32 arg1) {
    CharacterFlamethrowerJet *state;
    CharacterFlamethrowerFlamePoint *points;
    CharacterFlamethrowerFlamePoint *current;
    const CharacterFlamethrowerFlameStyle *style;
    BeamEffectParams packet;
    CharacterFlamethrowerFlameMotion motion;
    s32 nextIndex;
    u16 angleA;
    u16 angleB;
    f32 cosA;
    f32 sinA;
    f32 cosB;
    f32 sinB;
    f32 radius;
    CharacterFlamethrowerFlameObject *result;
    Vec3f offset;

    state = (CharacterFlamethrowerJet *)arg0->state;
    points = arg0->points;
    state->unk70 += state->unk6C;
    style = &sFlameJetStyles[state->flameStyle];
    // RULE-EXCEPTION: byte stride, the reference adds points first (0x15198180 addu $s4,$s1,$t9); &points[arg1] scores 10
    current = (CharacterFlamethrowerFlamePoint *)((u8 *)points + arg1 * sizeof(*points));
    current->emitted = 1;
    if ((nextIndex = arg1 + 1) == arg0->point_capacity) {
        nextIndex = 0;
    }
    if (state->unk70 > 1.0f && nextIndex != arg0->point_end) {
        CharacterFlamethrowerFlamePoint *next;
        packet.frame = 0;
        motion.field20 = 25137.0f;
        motion.field24 = 6733.0f;
        packet.frameSpeed = (motion.field20 + motion.field24) * 0.5f;
        motion.field2C = 0;
        motion.field48 = state->unk40;
        motion.field4C = 0.828f;
        motion.field50 = 0.753f;
        motion.field54 = -0.012f;
        motion.field58 = 8;
        motion.field5A = 0x20;
        motion.field0 = style->width * 30.090544f;
        motion.field4 = style->width * 18.355232f;
        motion.field1C = 0;
        packet.width = (motion.field0 + motion.field4) * 0.5f;
        motion.width = packet.width;
        motion.fieldC = style->height * 3.96174f;
        motion.field10 = style->height * 2.919177f;
        motion.field14 = style->height * 8.116549f;
        motion.field1E = 0;
        packet.unk_34.x = 1.0f;
        packet.unk_34.z = 1.0f;
        packet.flags = 0x40000001;
        packet.alpha = 0xFF;
        packet.intensity = 0xFF;
        packet.height = (motion.fieldC + motion.field10) * 0.5f;
        motion.height = packet.height;
        packet.unk_34.y = 0.0f;
        if (random_u32() & 1) {
            packet.texture = 0x13;
        } else {
            packet.texture = 0x14;
        }
        packet.red = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.colorAlpha = 0x68;
        packet.modes = 0x301;
        // RULE-EXCEPTION: byte stride, the reference adds points first (0x1519836C addu $s2,$s1,$t6); &points[nextIndex] scores 10
        next = (CharacterFlamethrowerFlamePoint *)((u8 *)points + nextIndex * sizeof(*points));
        motion.end = next->origin;
        motion.start = current->origin;
        do {
            angleA = random_u32() & 0xFF;
            angleB = random_u32() & 0xFF;
            cosA = effect_cos_byte(angleA - 0x40);
            sinA = effect_cos_byte(angleA);
            cosB = effect_cos_byte(angleB - 0x40);
            sinB = effect_cos_byte(angleB);
            radius = next->radius * 0.8f;
            packet.timer = random_u32() % (style->lifeRange + 1) + style->life;
            offset.x = radius * sinB * cosA;
            offset.y = -radius * cosB;
            offset.z = radius * sinB * sinA;
            packet.position.x = next->position.x + offset.x;
            packet.position.y = next->position.y + offset.y;
            packet.position.z = next->position.z + offset.z;
            packet.unk_28.x = current->position.x + offset.x;
            packet.unk_28.y = current->position.y + offset.y;
            packet.unk_28.z = current->position.z + offset.z;
            result = beam_effect_create(&packet, 0xA, 0xB, 0, 9, ((random_u32() & 1) ? 1 : 0) | 2, 0x5C, 0xFF, 0);
            if (result != NULL) {
                memcpy(&result->motion, &motion, sizeof(motion));
            }
            state->unk70 -= 1.0f;
        } while (state->unk70 > 1.0f);
    }
}

typedef struct CharacterFlamethrowerPoint {
    Vec3f position;
    u8 padC[0x18];
} CharacterFlamethrowerPoint;

s32 actor_take_hit(void *, s32, u16, s32);
s32 joint_emitter_create_preset(void *, s16, s16, u8, u8, s32, const void *);

s32 flame_jet_hit_first_player(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerPoint *points;
    s32 index;
    Actor *actor;
    Vec3f position;
    f32 radius;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ratio;
    f32 scale;
    f32 distance;

    state = arg0->state;
    points = arg0->points;
    actor = gActors;
    index = arg0->point_end;
    while (index != arg0->point_index) {
        index--;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        position = points[index].position;
        radius = actor->collisionRadius;
        height = actor->collisionHalfHeight;
        dx = position.x - actor->x_position;
        dz = position.z - actor->z_position;
        ratio = radius / height;
        scale = (1.0f + ratio) * 0.5f;
        dy = position.y - (actor->y_position + (f32)actor->collisionCenterY);
        dy *= scale;
        distance = dx * dx + dy * dy + dz * dz;
        if (distance < radius * radius) {
            actor_take_hit(gActors, 0x60006, actor->facingAngle, ((s32)state->identity - (s32)gActors) / 0x32C);
            joint_emitter_create_preset(gActors, 0xB, 0, 1, arg0->unkC, arg0->group, "Characterflamethrower");
            while (index != arg0->point_index) {
                arg0->point_index++;
                if (arg0->point_index == arg0->point_capacity) {
                    arg0->point_index = 0;
                }
                arg0->unk2C--;
            }
        }
    }
    return 1;
}

s32 flame_jet_cut_at_actors(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerPoint *points;
    Actor *actor;
    s32 index;
    s32 i;
    Vec3f position;
    f32 radius;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 ratio;
    f32 scale;
    f32 distance;

    state = arg0->state;
    points = arg0->points;
    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        if (actor->interaction_state == 0 || actor->parentIndexPlusOne != 0 || state->identity->unique_id == actor->unique_id) {
            continue;
        }
        index = arg0->point_end;
        while (index != arg0->point_index) {
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            position = points[index].position;
            radius = actor->collisionRadius;
            height = actor->collisionHalfHeight;
            dx = position.x - actor->x_position;
            dz = position.z - actor->z_position;
            ratio = radius / height;
            scale = (1.0f + ratio) * 0.5f;
            dy = position.y - (actor->y_position + (f32)actor->collisionCenterY);
            dy *= scale;
            distance = dx * dx + dy * dy + dz * dz;
            if (distance < radius * radius + 2500.0f) {
                while (index != arg0->point_index) {
                    arg0->point_index++;
                    if (arg0->point_index == arg0->point_capacity) {
                        arg0->point_index = 0;
                    }
                    arg0->unk2C--;
                }
            }
        }
    }
    return 1;
}

typedef struct CharacterFlamethrowerGroups {
    u8 ids[3];
} CharacterFlamethrowerGroups;

typedef struct CharacterFlamethrowerFlame {
    EffectLink link;
    u8 unk_0C[0x85];
    s8 unk_91;
    s16 unk_92;
    Vtx *downVertices;
    Vec3f position;
    u8 unk_A4[0x4];
    f32 unk_A8;
    u8 unk_AC[0x8];
    f32 unk_B4;
    f32 unk_B8;
    u8 unk_BC[0xC];
    f32 unk_C8;
    u8 unk_CC[0x21];
    u8 unk_ED;
} CharacterFlamethrowerFlame;

extern CharacterFlamethrowerGroups gFlameJetFlockGroups;
void creature_flock_load_model(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

s32 flame_jet_hit_flock_creatures(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerRibbonNode *points;
    Actor *identity;
    ActorExtension *control;
    CharacterFlamethrowerFlame *node;
    s32 index;
    s32 i;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 radius;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x8C that no instruction touches; without this local the frame is 0xC0 not 0xC8 (score 74)
    f32 distSq;
    CharacterFlamethrowerGroups groups;
    Vec3f position;

    state = arg0->state;
    points = arg0->points;
    groups = gFlameJetFlockGroups;
    identity = state->identity;
    control = identity->extension;
    if (control == NULL) {
        return 0;
    }
    if (control->idleMode != 1) {
        identity->lookAndAnimationFlags &= 0xFEFF;
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (gEffectLists[0][groups.ids[i]] != NULL) {
            node = (CharacterFlamethrowerFlame *)gEffectLists[0][groups.ids[i]];
            index = arg0->point_end;
            gEffectWalkDepth++;
            while (node != NULL) {
                gEffectWalkNext[gEffectWalkDepth] = node->link.next;
                x = node->position.x;
                y = node->position.y;
                z = node->position.z;
                while (index != arg0->point_index) {
                    index--;
                    if (index < 0) {
                        index = arg0->point_capacity - 1;
                    }
                    position = points[index].position;
                    radius = points[index].width;
                    dx = position.x - x;
                    dy = position.y - y;
                    dz = position.z - z;
                    distSq = dx * dx + dy * dy + dz * dz;
                    // RULE-EXCEPTION: loop form, the continue guard adds the loop block that keeps points memory-resident at sp+0xC0 (sw $t6/lw) like the reference; an if-body scores 1500
                    if (!(distSq < radius * radius + 900.0f)) {
                        continue;
                    }
                    creature_flock_load_model(5);
                    effect_move_to_list(node, 0x18);
                    node->unk_ED = 5;
                    node->downVertices = gCreatureFlockModels[5].downVertices;
                    node->unk_92 = 9;
                    node->unk_B8 = 40.0f;
                    node->unk_A8 = 40.0f;
                    node->unk_B4 = 0.0f;
                    node->unk_C8 = collision_get_level_height(node->position.x, node->position.y, node->position.z, NULL);
                    node->unk_91 = 4;
                }
                node = (CharacterFlamethrowerFlame *)gEffectWalkNext[gEffectWalkDepth];
            }
            gEffectWalkDepth--;
        }
    }
    return 1;
}
void flame_jet_start_sound(void) {
    sound_play_with_pan(0x1AA, 0x7FFF, 0x40, 0, 0);
}
void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);

void flame_jet_move_sound(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    f32 (*points)[9] = actor->points;
    u16 sound;

    if (actor->unk2C != 0) {
        sound = state->kind.jet.soundHandle;
        if (sound != 0) {
            sound_update_position(sound, 0x7FFF, 0, 0, 0,
                         (s32)points[actor->point_index][0], (s32)points[actor->point_index][1], (s32)points[actor->point_index][2],
                         500, 5000);
        }
    }
}
void flame_jet_stop_sound(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *temp_v0 = arg0->state;
    u16 temp_a0;

    if (arg0->unk2C != 0) {
        temp_a0 = temp_v0->kind.jet.soundHandle;
        if (temp_a0 != 0) {
            sound_stop(temp_a0);
        }
    }
}

void flame_jet_point_noop(s32 jet) {

}

f32 random_fraction(void);

void flame_jet_emit_trails(CharacterFlamethrowerActor *arg0, Vec3f *arg1) {
    TrailRenderParams flags;
    f32 speed;
    f32 cosine1;
    CharacterFlamethrowerJetSpawn spawn;
    TrailMotionParams motion;
    f32 sine1;
    f32 cosine2;
    f32 z;
    f32 sine2;
    f32 x;
    f32 y;
    u8 angle1;
    u8 angle2;
    u32 rnd;
    const CharacterFlamethrowerBurstPreset *preset;
    CharacterFlamethrowerJet *state;

    state = (CharacterFlamethrowerJet *)arg0->state;
    preset = &sFlameJetBurstPresets[state->burstPreset];
    spawn.flags = 1;
    motion.texture = 10;
    motion.intensity = 255;
    motion.flags = 40;
    motion.alpha = 130;
    *(Vec3f *)spawn.position = *(Vec3f *)arg0->position;
    flags.renderFlags = 0;
    flags.geometrySet = 1;
    flags.geometryClear = 0x160600;
    flags.renderMode = 3;
    flags.combineMode = 16;
    flags.renderFlags2 = 128;
    flags.renderFlags3 = 32;
    flags.primMode = 0;
    flags.envMode = 9;
    do {
        speed = random_fraction() * preset->speedRange + preset->speed;
        rnd = random_u32();
        angle1 = rnd & 255;
        rnd = random_u32();
        angle2 = rnd & 255;
        cosine1 = effect_cos_byte(angle1 - 64);
        sine1 = effect_cos_byte(angle1);
        cosine2 = effect_cos_byte(angle2 - 64);
        sine2 = effect_cos_byte(angle2);
        x = arg1->x + preset->radius * sine2 * cosine1;
        y = arg1->y - preset->radius * cosine2;
        z = arg1->z + preset->radius * sine2 * sine1;
        spawn.capacity = random_u32() % (u32)(preset->fadeRange + 1) + preset->fade;
        spawn.timer = random_u32() % (u32)(preset->lifeRange + 1) + preset->life;
        motion.width = random_fraction() * preset->sizeRange + preset->size;
        motion.gravity = random_fraction() * preset->growthRange + preset->growth;
        motion.velocity.x = (x - arg0->position[0]) * speed;
        motion.velocity.y = (y - arg0->position[1]) * speed;
        motion.velocity.z = (z - arg0->position[2]) * speed;
        trail_effect_create_with_motion((TrailEffectParams *)&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0,
                     arg0->unkC, arg0->group);
        state->unk7C -= 1.0f;
    } while (state->unk7C > 1.0f);
}

f32 random_fraction(void);
/* Actor kinds that the flame searches accept. */
static const u8 sFlamethrowerZoneIds[6] = { 6, 7, 8, 9, 10, 11 };

void flame_jet_emit_moving_effects(CharacterFlamethrowerActor *arg0, Vec3f *arg1) {
    f32 speed;
    MovingEffectParams packet;
    f32 cosine1;
    f32 sine1;
    f32 cosine2;
    f32 sine2;
    f32 x;
    f32 y;
    f32 z;
    u8 angle1;
    u8 angle2;
    u32 rnd;
    const CharacterFlamethrowerEmissionPreset *preset;
    CharacterFlamethrowerJet *state;

    state = (CharacterFlamethrowerJet *)arg0->state;
    preset = &sFlameJetEmissionPresets[state->emissionPreset];
    packet.x = arg0->position[0];
    packet.y = arg0->position[1];
    packet.z = arg0->position[2];
    packet.fx = 0;
    packet.fy = 0;
    packet.fz = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.env0 = 0;
    packet.env1 = 0;
    packet.env2 = 0;
    packet.alpha = 0xFF;
    packet.callback = -1;
    packet.flags = 0x12;
    packet.frame = 0;
    packet.step = 0;
    packet.source = &gFlameJetParticleTexture;
    packet.lifetime = 300;
    do {
        speed = random_fraction() * preset->speed_range + preset->speed;
        rnd = random_u32();
        angle1 = rnd & 255;
        rnd = random_u32();
        angle2 = rnd & 255;
        cosine1 = effect_cos_byte(angle1 - 64);
        sine1 = effect_cos_byte(angle1);
        cosine2 = effect_cos_byte(angle2 - 64);
        sine2 = effect_cos_byte(angle2);
        x = arg1->x + preset->radius * sine2 * cosine1;
        y = arg1->y - preset->radius * cosine2;
        z = arg1->z + preset->radius * sine2 * sine1;
        packet.vx = (x - arg0->position[0]) * speed;
        packet.vy = (y - arg0->position[1]) * speed;
        packet.vz = (z - arg0->position[2]) * speed;
        packet.gravity = random_u32() % (u32)(preset->acceleration_range + 1) + preset->acceleration;
        packet.fade = random_u32() % (u32)(preset->fade_range + 1) + preset->fade;
        packet.scaleX = packet.scaleY = random_u32() % (u32)(preset->size_range + 1) + preset->size;
        moving_effect_create(&packet, 0, 0, -1, arg0->unkC, arg0->group);
        state->unk88 -= 1.0f;
    } while (state->unk88 > 1.0f);
}
void flame_jet_stop_emitting(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state = arg0->state;

    arg0->unk30 = 0;
    arg0->flags1E &= 0xFFFD;
    state->flags6 |= 1;
    state->flags6 |= 4;
}

void flame_jet_enable_zone(CharacterFlamethrowerActor *effect) {
    CharacterFlamethrowerState *state;
    Actor *identity;
    s32 zoneIndex;
    s32 found;
    u8 *zoneId;
    s32 actorId;

    state = effect->state;
    identity = state->identity;
    zoneIndex = 0;
    found = 0;
    actorId = identity->unique_id;
    zoneId = (u8 *)sFlamethrowerZoneIds;
    do {
        if (actorId == *zoneId) {
            found = 1;
        } else {
            zoneIndex++;
            zoneId++;
        }
    } while ((found == 0) && (zoneIndex < 6));
    if (found != 0) {
        gFlamethrowerZones[zoneIndex]->disabled = 0;
    }
}
void flame_jet_disable_zone(CharacterFlamethrowerActor *effect) {
    CharacterFlamethrowerState *state;
    Actor *identity;
    s32 zoneIndex;
    s32 found;
    u8 *zoneId;
    s32 actorId;

    state = effect->state;
    identity = state->identity;
    zoneIndex = 0;
    found = 0;
    actorId = identity->unique_id;
    zoneId = (u8 *)sFlamethrowerZoneIds;
    do {
        if (actorId == *zoneId) {
            found = 1;
        } else {
            zoneIndex++;
            zoneId++;
        }
    } while ((found == 0) && (zoneIndex < 6));
    if (found != 0) {
        gFlamethrowerZones[zoneIndex]->disabled = 1;
    }
}
typedef struct {
    Actor *owner;
    u8 generation, joint, flags, pad07;
    Vec3f first, second;
    u8 pad20[0x14];
    s8 initialize, field35, field36, sound;
    u8 field38, field39, size;
    u8 pad3B[0x11];
} CharacterFlamethrowerSeed;
typedef struct { s32 words[17]; } CharacterFlamethrowerRecord44;
typedef struct { s32 words[15]; } CharacterFlamethrowerRecord3C;
typedef struct CharacterFlamethrowerSetup {
    s32 kind;
    CharacterFlamethrowerSeed seed;
    u8 red, green, blue, alpha, flags;
    u8 pad55[3];
    CharacterFlamethrowerRecord44 first, second;
    CharacterFlamethrowerRecord3C third;
} CharacterFlamethrowerSetup;
typedef struct {
    CharacterFlamethrowerSeed seed;
    CharacterFlamethrowerRecord44 first, second;
    CharacterFlamethrowerRecord3C third;
    Vec3f firstPosition, secondPosition;
    f32 field128, field12C;
    u8 pad130[4];
    f32 field134, field138, field13C, size, minimum;
    void *light;
    f32 field14C;
    u8 flags, field151;
    s16 field152;
} CharacterFlamethrowerInitialState;
void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
LightEffect *flamethrower_light_create(s32, f32 *, u8, u8, u8, u8, u8, s32);

void *flamethrower_trail_create(s32 arg0, CharacterFlamethrowerSetup *arg1, u8 arg2, s32 group) {
    CharacterFlamethrowerActor *result;
    TrailEffectParams spawn;
    CharacterFlamethrowerInitialState initial;
    Actor *owner;
    const f32 *inputs[2];
    f32 *outputs[2];
    CharacterFlamethrowerState *state;

    owner = arg1->seed.owner;
    if (owner->jointMatrices == NULL) {
        return NULL;
    }
    spawn.capacity = arg1->kind;
    spawn.timer = 0x12C;
    spawn.flags = 0x12;
    spawn.callbackSet = 0xE;
    spawn.updateCallback3 = 0;
    initial.seed = arg1->seed;
    inputs[0] = &initial.seed.first.x;
    inputs[1] = &initial.seed.second.x;
    outputs[0] = &initial.firstPosition.x;
    outputs[1] = &initial.secondPosition.x;
    matrix_transform_offsets(inputs, outputs,
                   (s32)&owner->jointMatrices[initial.seed.joint], 2);
    {
        s32 flag8;
        s32 flag4;
        s32 flag2;
        s32 flag32;
        s32 flags;

        spawn.position = initial.firstPosition;
        initial.field128 = 0.0f;
        initial.field12C = 0.0f;
        initial.size = (f32)(u32)initial.seed.size;
        initial.minimum = -16384.0f;
        initial.first = arg1->first;
        initial.field134 = 0.0f;
        initial.second = arg1->second;
        initial.field138 = 0.0f;
        initial.third = arg1->third;
        initial.field13C = 0.0f;
        initial.field14C = 0.0f;
        flags = arg1->flags;
        flag8 = (flags & 8) ? 8 : 0;
        flag4 = (flags & 4) ? 4 : 0;
        flag2 = (flags & 2) ? 2 : 0;
        flag32 = (flags & 0x10) ? 0x20 : 0;
        initial.flags = flag32 | flag2 | flag4 | flag8;
        initial.field152 = 0;
        initial.field151 = 0;
        result = trail_effect_create(&spawn, (void *)(arg0 + 0x158), 0x28,
                               0xC, 0xC, 0xC, 0, 0, 0, arg2, group);
        if (result != NULL) {
            state = result->state;
            memcpy(state, &initial, 0x154);
            if (initial.seed.sound != -1) {
                state->soundHandle = gFlamethrowerTrailStartSoundCallbacks[initial.seed.sound]();
            } else {
                state->soundHandle = 0;
            }
            if (initial.seed.initialize != -1) {
                gFlamethrowerTrailStartCallbacks[initial.seed.initialize](result);
            }
            if (arg1->flags & 1) {
                state->light = flamethrower_light_create((s32)result, &spawn.position.x,
                                   arg1->red, arg1->green, arg1->blue, arg1->alpha,
                                   arg2, group);
            } else {
                state->light = NULL;
            }
        }
    }
    return result;
}
void flamethrower_trail_stop(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerLocal sp18;

    if (actor != 0) {
        sp18.actor = actor;
        sp18.unk4 = actor->unk3B;
        trail_effect_send_event(&sp18, 0x26, actor);
    }
}
void flamethrower_trail_event(CharacterFlamethrowerActor *actor, CharacterFlamethrowerEvent *event, u8 kind) {
    s32 key;
    CharacterFlamethrowerState *state = actor->state;

    if (kind == 0 || kind == 2 || kind == 0x26) {
        if (event->removed.identity == state->identity || event->removed.generation == state->generation) {
            effect_destroy(actor);
        }
    } else if (kind == 0x2D) {
        actor = (CharacterFlamethrowerActor *)event->replaced.first;
        key = (s32)state->identity;
        if ((s32)actor == key) {
            state->identity = event->replaced.second;
            state->generation = event->replaced.second_generation;
            return;
        }
        key = (s32)event->replaced.second ^ key;
        if (key == 0) {
            state->identity = (Actor *)actor;
            state->generation = event->replaced.first_generation;
        }
    }
}
void flamethrower_trail_free_later(void *effect) {
    flamethrower_trail_release(effect);
    trail_effect_free_later(effect);
}
void flamethrower_trail_free(void *effect) {
    flamethrower_trail_release(effect);
    trail_effect_free(effect);
}
void flamethrower_trail_release(void *effect) {
    CharacterFlamethrowerState *state;
    s8 stopSound;
    s8 finish;
    void *light;

    state = ((CharacterFlamethrowerActor *)effect)->state;
    stopSound = state->stopSoundCallback;
    if (stopSound != -1) {
        gFlamethrowerTrailStopSoundCallbacks[stopSound]();
    }
    finish = state->endCallback;
    if (finish != -1) {
        gFlamethrowerTrailEndCallbacks[finish](effect);
    }
    light = state->light;
    if (light != 0) {
        effect_destroy(light);
    }
    return;
}
typedef struct CharacterFlamethrowerMovingPoint {
    Vec3f position;
    Vec3f velocity;
    f32 size;
    f32 length;
    u8 alpha;
    u8 pad21[3];
    f32 texture;
} CharacterFlamethrowerMovingPoint;

void flamethrower_trail_move_point(Vec3f *, Vec3f *, f32, f32);

s32 flamethrower_trail_update_points(CharacterFlamethrowerActor *trail) {
    CharacterFlamethrowerMovingPoint *point;
    s32 index;
    CharacterFlamethrowerState *state;
    u8 *points;
    PointLight *light;
    CharacterFlamethrowerMovingPoint *head;

    state = trail->state;
    points = trail->points;
    state->flags150 &= ~0x10;
    if ((trail->unk2C < 2) && (trail->flags1E & 8)) {
        return 0;
    }
    if ((state->continueCallback != -1) &&
        (gFlamethrowerTrailContinueCallbacks[state->continueCallback](trail) == 0)) {
        return 0;
    }
    index = trail->point_end;
    if (index != trail->point_index) {
        do {
            index--;
            if (index < 0) {
                index = trail->point_capacity - 1;
            }
            point = (CharacterFlamethrowerMovingPoint *)(index * 0x28 + points);
            flamethrower_trail_move_point(&point->position, &point->velocity, state->gravity, gFrameTimeStep);
            point->size += state->size_rate * gFrameTimeStep;
        } while (index != trail->point_index);
    }
    {
        LightEffect *attachment = state->light;
        if ((attachment != 0) && (trail->unk2C >= 2)) {
            s32 idx = trail->point_index;
            light = attachment->light;
            head = (CharacterFlamethrowerMovingPoint *)(idx * 0x28 + points);
            light->position[0] = (s16)(s32)head->position.x;
            light->position[1] = (s16)(s32)head->position.y;
            light->position[2] = (s16)(s32)head->position.z;
        }
    }
    if (state->moveSoundCallback != -1) {
        gFlamethrowerTrailMoveSoundCallbacks[state->moveSoundCallback](trail);
    }
    state->flags150 &= ~1;
    if (trail->unk2C > 0) {
        trail->last_position = ((CharacterFlamethrowerMovingPoint *)points)[trail->point_index].position;
    } else {
        trail->last_position.x = 0.0f;
        trail->last_position.y = 0.0f;
        trail->last_position.z = 0.0f;
    }
    return 1;
}
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 vector_get_perpendiculars(f32 *, Vec3f *, Vec3f *);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

s32 flamethrower_trail_update_emit(CharacterFlamethrowerActor *arg0) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerMovingPoint *points;
    Actor *identity;
    Vec3f first;
    Vec3f second;
    Vec3f third;
    Vec3f fourth;

    state = arg0->state;
    points = arg0->points;
    identity = state->identity;
    if (identity->interaction_state == 0 || identity->unique_id != state->generation) {
        return 0;
    }
    if ((identity->hiddenViews & 0xF) == 0xF) {
        state->flags150 |= 0x10;
    } else {
        state->flags150 &= ~0x10;
    }
    if (identity->jointMatrices) {
        const f32 *inputs[4];
        f32 *outputs[4];

        inputs[0] = &state->first.x;
        inputs[1] = &state->second.x;
        inputs[2] = &state->smoke.offset.x;
        inputs[3] = &state->particle.offset.x;
        outputs[0] = &first.x;
        outputs[1] = &second.x;
        outputs[2] = &third.x;
        outputs[3] = &fourth.x;
        matrix_transform_offsets(inputs, outputs, (s32)&identity->jointMatrices[state->joint], 4);
        state->flags150 &= ~1;
    } else {
        Vec3f forward;
        Vec3f up;

        actor_get_aim_vectors(identity, &forward, &up, NULL, 0.0f);
        first.x = identity->x_position;
        first.y = identity->y_position + 33.0f;
        first.z = identity->z_position;
        second.x = forward.x * 0.032f + first.x;
        second.y = forward.y * 0.032f + first.y;
        second.z = forward.z * 0.032f + first.z;
        state->flags150 |= 1;
    }
    *(Vec3f *)arg0->position = first;
    state->unk_12C += state->unk_24 * gFrameTimeStep;
    if (state->unk_12C > 1.0f) {
        f32 inverse;
        f32 size;
        f32 sizeStep;
        Vec3f delta1;
        Vec3f delta2;
        Vec3f current1;
        Vec3f current2;
        f32 step1x;
        f32 step1y;
        f32 step1z;
        f32 step2x;
        f32 step2y;
        f32 step2z;

        inverse = 1.0f / state->unk_12C;
        size = state->unk_128 + gFrameTimeStep;
        sizeStep = size * inverse;
        current1 = state->unk_110;
        current2 = state->unk_11C;
        delta1.x = first.x - state->unk_110.x;
        delta1.y = first.y - state->unk_110.y;
        delta1.z = first.z - state->unk_110.z;
        delta2.x = second.x - state->unk_11C.x;
        delta2.y = second.y - state->unk_11C.y;
        delta2.z = second.z - state->unk_11C.z;
        step1x = delta1.x * inverse;
        step1y = delta1.y * inverse;
        step1z = delta1.z * inverse;
        step2x = delta2.x * inverse;
        step2y = delta2.y * inverse;
        step2z = delta2.z * inverse;
        do {
            CharacterFlamethrowerMovingPoint *point;

            point = &points[arg0->point_end];
            point->position = current1;
            point->velocity.x = current2.x - current1.x;
            point->velocity.y = current2.y - current1.y;
            point->velocity.z = current2.z - current1.z;
            point->size = state->width;
            point->length = 0.0f;
            point->alpha = state->pointAlpha;
            point->texture = state->textureOffset;
            flamethrower_trail_move_point(&point->position, &point->velocity, state->gravity, size);
            point->size += state->size_rate * size;
            CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_end, arg0->point_capacity);
            arg0->unk2C++;
            if (arg0->point_end == arg0->point_index) {
                CHARACTER_FLAMETHROWER_NEXT_POINT(arg0->point_index, arg0->point_capacity);
                arg0->unk2C--;
            }
            current1.x += step1x;
            current1.y += step1y;
            current1.z += step1z;
            current2.x += step2x;
            current2.y += step2y;
            current2.z += step2z;
            size -= sizeStep;
            state->unk_12C -= 1.0f;
        } while (state->unk_12C > 1.0f);
        state->unk_110 = current1;
        state->unk_11C = current2;
        state->unk_128 = size;
    }
    if (identity->jointMatrices && (identity->hiddenViews & 0xF) != 0xF) {
        state->unk_138 += (state->smoke.rate + random_fraction() * state->smoke.rate_range) * gFrameTimeStep;
        if (state->unk_138 > 1.0f) {
            TrailEffectParams spawn;
            TrailMotionParams motion;
            TrailRenderParams flags;

            flags.geometrySet = 0x200005;
            flags.geometryClear = 0x1F0600;
            flags.renderMode = 3;
            flags.combineMode = 0x22;
            flags.renderFlags = 0;
            flags.renderFlags2 = 0x80;
            flags.renderFlags3 = 0x20;
            flags.primMode = 0;
            flags.envMode = 7;
            spawn.flags = 0x15;
            spawn.callbackSet = 1;
            spawn.updateCallback3 = -1;
            motion.flags = 0x68;
            motion.texture = 0xA;
            motion.intensity = 0xFF;
            motion.unk_14 = -10000.0f;
            motion.fadeOutStart = state->smoke.unk_40;
            motion.fadeOutRate = state->smoke.unk_42;
            do {
                spawn.capacity = random_u32() % (state->smoke.fade_range + 1) + state->smoke.fade;
                spawn.timer = random_u32() % (state->smoke.life_range + 1) + state->smoke.life;
                motion.width = random_fraction() * state->smoke.size_range + state->smoke.size;
                {
                    Vec3f direction;
                    Vec3f basis1;
                    Vec3f basis2;
                    f32 cone2;
                    f32 cone1;
                    f32 speed;

                    spawn.position = first;
                    direction = third;
                    direction.x -= spawn.position.x;
                    direction.y -= spawn.position.y;
                    direction.z -= spawn.position.z;
                    if (vector_get_perpendiculars(&direction.x, &basis1, &basis2) != 0) {
                        speed = random_fraction() * state->smoke.speed_range + state->smoke.speed;
                        math_polar_to_xy(random_u32() & 0xFF, random_fraction() * state->smoke.spread, &cone1, &cone2);
                        motion.velocity.x = (basis1.x * cone1 + basis2.x * cone2 + direction.x) * speed;
                        motion.velocity.y = (basis1.y * cone1 + basis2.y * cone2 + direction.y) * speed;
                        motion.velocity.z = (basis1.z * cone1 + basis2.z * cone2 + direction.z) * speed;
                        motion.gravity = random_fraction() * state->smoke.growth_range + state->smoke.growth;
                        motion.alpha = random_fraction() * state->smoke.alpha_range + state->smoke.alpha;
                        trail_effect_create_with_motion(&spawn, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0, &flags, 0, arg0->unkC, arg0->group);
                    }
                    state->unk_138 -= 1.0f;
                }
            } while (state->unk_138 > 1.0f);
        }
    }
    if (identity->jointMatrices && (identity->hiddenViews & 0xF) != 0xF) {
        state->unk_13C += (state->particle.rate + random_fraction() * state->particle.rate_range) * gFrameTimeStep;
        if (state->unk_13C > 1.0f) {
            SpriteEffectParams particle;

            particle.texture = 0x28;
            particle.modes = 0x2203;
            particle.geometrySet = 0x200005;
            particle.geometryClear = 0x1F0600;
            particle.frame = 0;
            particle.frameSpeed = 0;
            particle.red = 0xFF;
            particle.green = 0xFF;
            particle.blue = 0xFF;
            particle.colorAlpha = 0xFF;
            particle.red2 = 0xFF;
            particle.green2 = 0xFF;
            particle.blue2 = 0xFF;
            particle.position = first;
            particle.offset.x = 0.0f;
            particle.offset.y = 0.0f;
            particle.offset.z = 0.0f;
            particle.fadeTime = state->particle.fadeTime;
            particle.fadeRate = state->particle.fadeRate;
            particle.resizeTime = 1;
            particle.resizeRate = 1.0f;
            particle.flags = 0xC207;
            particle.primMode = 6;
            particle.envMode = 8;
            particle.updateCallback = -1;
            particle.expiredCallback = -1;
            particle.drawCallback = -1;
            particle.callbackSet = 0;
            do {
                particle.timer = random_u32() % (state->particle.life_range + 1) + state->particle.life;
                particle.alpha = random_u32() % (state->particle.alpha_range + 1) + state->particle.alpha;
                particle.halfWidth = particle.halfHeight = random_fraction() * state->particle.size_range + state->particle.size;
                {
                    Vec3f direction2;
                    Vec3f basis3;
                    Vec3f basis4;
                    f32 cone4;
                    f32 cone3;
                    f32 speed;

                    direction2 = fourth;
                    direction2.x -= particle.position.x;
                    direction2.y -= particle.position.y;
                    direction2.z -= particle.position.z;
                    if (vector_get_perpendiculars(&direction2.x, &basis3, &basis4) != 0) {
                        speed = random_fraction() * state->particle.speed_range + state->particle.speed;
                        math_polar_to_xy(random_u32() & 0xFF, random_fraction() * state->particle.spread, &cone3, &cone4);
                        particle.velocity.x = (basis3.x * cone3 + basis4.x * cone4 + direction2.x) * speed;
                        particle.velocity.y = (basis3.y * cone3 + basis4.y * cone4 + direction2.y) * speed;
                        particle.velocity.z = (basis3.z * cone3 + basis4.z * cone4 + direction2.z) * speed;
                        particle.gravity = random_fraction() * state->particle.unk_34 + state->particle.unk_30;
                        sprite_effect_create_with_ground(&particle, 1, NULL, 0, arg0->unkC, arg0->group);
                    }
                    state->unk_13C -= 1.0f;
                }
            } while (state->unk_13C > 1.0f);
        }
    }
    state->unk_151 += gFrameTicks;
    if (state->unk_151 >= 0x3D) {
        Actor *owner;

        owner = state->identity;
        if (owner != NULL && owner->extension != NULL) {
            owner->extension->attackCount++;
        }
        state->unk_151 = 0;
    }
    if ((state->flags150 & 8) && identity->camera != NULL) {
        state->unk_152 -= gFrameTicks;
        if (state->unk_152 < 0) {
            RumbleEffectParams event;

            event.flags = 1;
            event.timer = random_u32() % 21U + 20;
            event.viewMask = 1 << identity->camera->viewIndex;
            event.strength = random_u32() % 7U + 2;
            event.updateCallback = -1;
            rumble_effect_create(&event, 0, arg0->unkC, arg0->group);
            state->unk_152 = random_u32() % 21U + 120;
        }
    }
    return 1;
}
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 math_wrap_range(f32, f32, f32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void bot_add_danger_area(f32, f32, f32, f32);

typedef struct CharacterFlamethrowerSparkMotion {
    Vec3f velocity;
    Vec3f origin_velocity;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28;
    s16 unk2A;
} CharacterFlamethrowerSparkMotion;

typedef struct CharacterFlamethrowerSpark {
    u8 pad0[0x110];
    CharacterFlamethrowerSparkMotion motion;
} CharacterFlamethrowerSpark;

typedef struct CharacterFlamethrowerSparkPacket {
    u8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 pad06[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f unk_28;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46;
    u8 unk_47;
    s32 visibility;
} CharacterFlamethrowerSparkPacket;

s32 flamethrower_trail_clip_and_texture(CharacterFlamethrowerActor *trail) {
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerMovingPoint *points;
    f32 limit;
    Actor *identity;
    Vec3f *end;
    s32 last;
    Vec3f hit;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 distance;
    f32 dz;
    Vec3f *previous;
    s32 index;
    Vec3f delta;
    s32 tailIndex;
    f32 t;
    f32 fade;
    f32 range;
    f32 inverse;
    f32 total;
    s32 i;
    CharacterFlamethrowerMovingPoint *record;
    s32 hitFound;
    s32 textureIndex;
    f32 textureSum;
    u8 mode;
    CharacterFlamethrowerMovingPoint *texturePoint;
    s32 head;
    s32 next;
    CharacterFlamethrowerSparkPacket packet;
    CharacterFlamethrowerSparkMotion motion;
    f32 size;
    f32 sum;
    s32 found;
    CharacterFlamethrowerMovingPoint *prior;
    Vec3f position;
    s32 j;
    Vec3f direction;
    Vec3f *first;
    f32 threshold;
    f32 fraction;
    CharacterFlamethrowerMovingPoint *headPoint;
    CharacterFlamethrowerMovingPoint *nextPoint;
    f32 a;
    f32 speed;
    f32 b;
    CharacterFlamethrowerSpark *spark;
    Vec3f *tail;
    Vec3f offset;

    state = trail->state;
    points = trail->points;
    limit = state->maxLength;
    if ((state->flags150 & 4) && (trail->unk2C >= 2)) {
        identity = state->identity;
        if (trail->flags1E & 2) {
            end = (Vec3f *)trail->position;
        } else {
            last = trail->point_end;
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(last, trail->point_capacity);
            end = &points[last].position;
        }
        x = identity->x_position;
        y = identity->y_position + 48.0f;
        z = identity->z_position;
        dx = end->x - x;
        dy = end->y - y;
        dz = end->z - z;
        hitFound = collision_cast_ray(x, y, z, dx, dy, dz, NULL, NULL, &hit.x, &hit.y, &hit.z, &distance, NULL, NULL, 0.0f);
        if (hitFound != 0 && distance < limit) {
            limit = distance;
        }
    }
    if (trail->unk2C >= 2) {
        index = trail->point_end;
        state->spacing = 0.0f;
        if (trail->flags1E & 2) {
            previous = (Vec3f *)trail->position;
        } else {
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, trail->point_capacity);
            previous = &points[index].position;
        }
        do {
            CharacterFlamethrowerMovingPoint *point;

            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(index, trail->point_capacity);
            point = &points[index];
            delta.x = point->position.x - previous->x;
            delta.y = point->position.y - previous->y;
            delta.z = point->position.z - previous->z;
            point->length = vector_length(&delta);
            state->spacing += point->length;
            if (limit < state->spacing) {
                if (point->length != 0) {
                    t = (state->spacing - limit) / point->length;
                    point->position.x -= delta.x * t;
                    point->position.y -= delta.y * t;
                    point->position.z -= delta.z * t;
                    point->length *= 1.0f - t;
                }
                while (index != trail->point_index) {
                    CHARACTER_FLAMETHROWER_NEXT_POINT(trail->point_index, trail->point_capacity);
                    trail->unk2C--;
                }
                state->spacing = limit;
            }
            previous = &point->position;
        } while (index != trail->point_index);
    }
    if (trail->unk2C >= 2) {
        fade = state->spacing * state->fadeStartFraction;
        range = state->spacing - fade;
        inverse = 1.0f / range;
        total = 0.0f;
        i = trail->point_end;
        do {
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(i, trail->point_capacity);
            record = &points[i];
            total += record->length;
            if (fade < total) {
                f32 excess = total - fade;

                record->alpha = state->fadeAlpha * ((range - excess) * inverse);
            } else {
                record->alpha = state->pointAlpha;
            }
        } while (i != trail->point_index);
    }
    if (trail->unk2C >= 2) {
        f32 coordinate;

        state->textureOffset += state->textureSpeed * gFrameTimeStep;
        state->textureOffset = math_wrap_range(state->textureOffset, 16383.0f, -16384.0f);
        textureIndex = trail->point_end;
        textureSum = 0.0f;
        do {
            CHARACTER_FLAMETHROWER_PREVIOUS_POINT(textureIndex, trail->point_capacity);
            texturePoint = &points[textureIndex];
            textureSum += texturePoint->length;
            coordinate = state->textureOffset + textureSum * state->textureScale;
            texturePoint->texture = math_wrap_range(coordinate, 16383.0f, -16384.0f);
        } while (textureIndex != trail->point_index);
    }
    if ((trail->unk2C >= 3) && (!(state->flags150 & 0x20) || !(state->flags150 & 0x10)) && (limit <= state->spacing)) {
        state->unk134 += (state->kind.emitter.rate + random_fraction() * state->kind.emitter.rate_range) *
                         points[trail->point_index].size * gFrameTimeStep;
        if (state->unk134 > 1.0f) {
            head = trail->point_index;
            size = 0.0f;
            next = head + 1;
            if (next == trail->point_capacity) {
                next = 0;
            }
            sum = 0.0f;
            found = 0;
            prior = NULL;
            threshold = state->spacing * state->kind.emitter.unk84;
            j = trail->point_end;
            do {
                CharacterFlamethrowerMovingPoint *current;

                CHARACTER_FLAMETHROWER_PREVIOUS_POINT(j, trail->point_capacity);
                current = &points[j];
                sum += current->length;
                if (threshold <= sum) {
                    found = 1;
                    if ((prior != NULL) && (current->length != 0)) {
                        fraction = (sum - threshold) / current->length;
                        position.x = current->position.x + (prior->position.x - current->position.x) * fraction;
                        position.y = current->position.y + (prior->position.y - current->position.y) * fraction;
                        position.z = current->position.z + (prior->position.z - current->position.z) * fraction;
                        size = current->size + (prior->size - current->size) * fraction;
                        direction.x = current->position.x - prior->position.x;
                        direction.y = current->position.y - prior->position.y;
                        direction.z = current->position.z - prior->position.z;
                    } else {
                        position = current->position;
                        size = current->size;
                        direction.x = 0.0f;
                        direction.y = 0.0f;
                        direction.z = 0.0f;
                    }
                }
                prior = current;
            } while ((j != trail->point_index) && (found == 0));
            packet.frame = 0;
            packet.frameSpeed = 0;
            motion.unk1C = state->kind.emitter.unk78;
            motion.unk20 = state->kind.emitter.unk7C;
            motion.unk24 = state->kind.emitter.unk8C;
            motion.unk28 = state->kind.emitter.unk80;
            motion.unk2A = state->kind.emitter.unk82;
            packet.modes = 0x2203;
            packet.color[0] = 0xFF;
            packet.unk38 = 0.0f;
            packet.callbackSet = 0;
            packet.color[1] = 0xFF;
            packet.color[2] = 0xFF;
            packet.color[3] = 0xFF;
            packet.unk34 = 1.0f;
            packet.unk3C = 1.0f;
            packet.flags = 0x40CC05E1;
            packet.intensity = 0xFF;
            packet.unk_46 = 0;
            packet.unk_47 = 7;
            packet.visibility = 0;
            headPoint = &points[head];
            nextPoint = &points[next];
            do {
                a = random_fraction() * state->kind.emitter.unk60 + state->kind.emitter.unk58;
                b = random_fraction() * state->kind.emitter.unk64 + state->kind.emitter.unk5C;
                speed = random_fraction() * state->kind.emitter.unk6C + state->kind.emitter.unk68;
                packet.width = 24.222889f * a;
                packet.height = 3.4404585f * b;
                motion.velocity.x = nextPoint->velocity.x * speed;
                motion.velocity.y = nextPoint->velocity.y * speed;
                motion.velocity.z = nextPoint->velocity.z * speed;
                motion.origin_velocity.x = headPoint->velocity.x * speed;
                motion.origin_velocity.y = headPoint->velocity.y * speed;
                motion.origin_velocity.z = headPoint->velocity.z * speed;
                motion.unk18 = random_fraction() * state->kind.emitter.unk74 + state->kind.emitter.unk70;
                if (random_u32() & 1) {
                    packet.texture = 0x13;
                } else {
                    packet.texture = 0x14;
                }
                packet.timer = random_u32() % (state->kind.emitter.life_range + 1) + state->kind.emitter.life;
                math_spherical_to_vector(random_u32() & 0xFF, (random_u32() & 0x7F) - 0x3F, size, &offset);
                packet.position.x = position.x + offset.x;
                packet.position.y = position.y + offset.y;
                packet.position.z = position.z + offset.z;
                packet.unk_28.x = packet.position.x + direction.x;
                packet.unk_28.y = packet.position.y + direction.y;
                packet.unk_28.z = packet.position.z + direction.z;
                packet.alpha = random_u32() % (state->kind.emitter.unk89 + 1) + state->kind.emitter.unk88;
                mode = ((random_u32() & 1) ? 1 : 0) | 2;
                spark = beam_effect_create_with_colors((BeamEffectParams *)&packet, gBeamDefaultColors, 0x1F, 0x22,
                    0, 0x1A, mode, 0, 0, 0x2C, trail->unkC, trail->group);
                if (spark != NULL) {
                    memcpy(&spark->motion, &motion, sizeof(motion));
                }
                state->unk134 -= 1.0f;
            } while (state->unk134 > 1.0f);
        }
    }
    if (state->attackCallback != -1) {
        gFlamethrowerTrailAttackCallbacks[state->attackCallback](trail);
    }
    if ((state->flags150 & 2) && (trail->unk2C >= 2)) {
        if (trail->flags1E & 2) {
            tail = (Vec3f *)trail->position;
        } else {
            tailIndex = trail->point_end - 1;
            if (tailIndex < 0) {
                tailIndex = trail->point_capacity - 1;
            }
            tail = &points[tailIndex].position;
        }
        first = &points[trail->point_index].position;
        bot_add_danger_area((first->x + tail->x) * 0.5f, (first->y + tail->y) * 0.5f, (first->z + tail->z) * 0.5f,
                      state->spacing * 0.5f);
    }
    return 1;
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)
Vec3f *camera_get_position(s32);
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *flamethrower_trail_draw(CharacterFlamethrowerActor *arg0, Gfx *gdl, s16 arg2) {
    CharacterFlamethrowerState *state;
    Vec3f next;
    Vec3f cur;
    s32 index;
    CharacterFlamethrowerMovingPoint *records;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 previous;
    f32 lengthSquared;
    u8 flag;
    f32 nextWidth;
    f32 curWidth;
    u8 nextAlpha;
    f32 nextTexture;
    f32 curTexture;
    Vtx_t *vtx;
    u8 curAlpha;

    if (arg0->unk2C < 2) {
        return gdl;
    }
    state = arg0->state;
    records = arg0->points;
    if ((state->flags150 & 0x20) && (gMultiplayer == 0) && (state->flags150 & 0x10)) {
        return gdl;
    }
    if (state->flags150 & 1) {
        s32 tail;
        CharacterFlamethrowerMovingPoint *first;
        CharacterFlamethrowerMovingPoint *last;
        f32 dx;
        f32 dy;
        f32 dz;

        tail = arg0->point_end - 1;
        index = arg0->point_index;
        if (tail < 0) {
            tail = arg0->point_capacity - 1;
        }
        last = &records[index];
        first = &records[tail];
        dx = first->position.x - last->position.x;
        dy = first->position.y - last->position.y;
        dz = first->position.z - last->position.z;
        if (view_test_box(&gViews[arg2], gViewMatricesFloat + arg2 * 0x40,
                          (last->position.x + first->position.x) * 0.5f,
                          (last->position.y + first->position.y) * 0.5f,
                          (last->position.z + first->position.z) * 0.5f,
                          sqrtf(dx * dx + dz * dz), fabsf(dy) + (state->width + state->width), 20000.0f) == 0) {
            return gdl;
        }
    }
    double_buffer_get(((TrailEffect *)arg0)->buffers, arg2, (arg0->point_capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = camera_get_position(arg2);
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[107], 0, 0, 0, 0, 0x6B, 0, 0, &flag, 3);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
    gdl = render_set_combine_mode(gdl, 0x4C, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &flag);
    if (arg0->flags1E & 2) {
        index = arg0->point_end - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        cur = *(Vec3f *)arg0->position;
        curWidth = state->width;
        curAlpha = state->pointAlpha;
        curTexture = state->textureOffset;
    } else {
        previous = arg0->point_end - 1;
        if (previous < 0) {
            previous = arg0->point_capacity - 1;
        }
        index = previous - 1;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        cur = records[previous].position;
        curWidth = records[previous].size;
        curAlpha = records[previous].alpha;
        curTexture = records[previous].texture;
    }
    next = records[index].position;
    nextWidth = records[index].size;
    nextAlpha = records[index].alpha;
    nextTexture = records[index].texture;
    delta.x = cur.x - next.x;
    delta.y = cur.y - next.y;
    delta.z = cur.z - next.z;
    toCamera.x = cur.x - camera->x;
    toCamera.y = cur.y - camera->y;
    toCamera.z = cur.z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared != 0.0f) {
        f32 scale = curWidth / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = cur.x + normal.x;
    vtx->ob[1] = cur.y + normal.y;
    vtx->ob[2] = cur.z + normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x47C0;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x4000;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = curAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        delta.x = cur.x - next.x;
        delta.y = cur.y - next.y;
        delta.z = cur.z - next.z;
        toCamera.x = next.x - camera->x;
        toCamera.y = next.y - camera->y;
        toCamera.z = next.z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared != 0.0f) {
            f32 scale = nextWidth / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x47C0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x4000;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = nextAlpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 1, 3, 2, 0);
        if (nextTexture < curTexture) {
            memcpy(vtx, vtx - 2, 0x20);
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = arg0->point_capacity - 1;
        }
        cur = records[previous].position;
        next = records[index].position;
        nextWidth = records[index].size;
        nextAlpha = records[index].alpha;
        curTexture = records[previous].texture;
        nextTexture = records[index].texture;
    } while (previous != arg0->point_index);
    return gdl;
}
void flamethrower_trail_move_point(Vec3f *arg0, Vec3f *arg1, f32 arg2, f32 arg3) {
    Vec3f temp;

    temp = *arg1;
    arg1->y = (f32) (arg1->y + (arg2 * arg3));
    arg0->x = (f32) (arg0->x + (temp.x * arg3));
    arg0->y = (f32) (arg0->y + ((temp.y * arg3) + (0.5f * arg2 * arg3 * arg3)));
    arg0->z = (f32) (arg0->z + (temp.z * arg3));
}
void flamethrower_trail_enable_zone(CharacterFlamethrowerActor *effect) {
    CharacterFlamethrowerState *state;
    Actor *identity;
    s32 zoneIndex;
    s32 found;
    u8 *zoneId;
    s32 actorId;

    state = effect->state;
    identity = state->identity;
    zoneIndex = 0;
    found = 0;
    actorId = identity->unique_id;
    zoneId = (u8 *)sFlamethrowerZoneIds;
    do {
        if (actorId == *zoneId) {
            found = 1;
        } else {
            zoneIndex++;
            zoneId++;
        }
    } while ((found == 0) && (zoneIndex < 6));
    if (found != 0) {
        gFlamethrowerZones[zoneIndex]->disabled = 0;
    }
}
void flamethrower_trail_disable_zone(CharacterFlamethrowerActor *effect) {
    CharacterFlamethrowerState *state;
    Actor *identity;
    s32 zoneIndex;
    s32 found;
    u8 *zoneId;
    s32 actorId;

    state = effect->state;
    identity = state->identity;
    zoneIndex = 0;
    found = 0;
    actorId = identity->unique_id;
    zoneId = (u8 *)sFlamethrowerZoneIds;
    do {
        if (actorId == *zoneId) {
            found = 1;
        } else {
            zoneIndex++;
            zoneId++;
        }
    } while ((found == 0) && (zoneIndex < 6));
    if (found != 0) {
        gFlamethrowerZones[zoneIndex]->disabled = 1;
    }
}
void flamethrower_trail_start_sound(void) {
    sound_play_with_pan(0x1AA, 0x7FFF, 0x40, 0, 0);
}
void flamethrower_trail_move_sound(CharacterFlamethrowerActor *actor) {
    CharacterFlamethrowerState *state = actor->state;
    f32 (*points)[10] = actor->points;
    u16 sound;

    if (actor->unk2C != 0) {
        sound = state->soundHandle;
        if (sound != 0) {
            sound_update_position(sound, 0x7FFF, 0, 0, 0,
                         (s32)points[actor->point_index][0], (s32)points[actor->point_index][1], (s32)points[actor->point_index][2],
                         500, 5000);
        }
    }
}
void flamethrower_trail_stop_sound(CharacterFlamethrowerActor *arg0) {
    register CharacterFlamethrowerState *temp_v0 = arg0->state;
    register u16 temp_a1 = temp_v0->soundHandle;

    if (temp_a1 != 0) {
        sound_stop(temp_a1);
    }
}
void *memcpy(void *, const void *, u32);

LightEffect *flamethrower_light_create(s32 arg0, f32 *arg1, u8 range, u8 arg3, u8 arg4,
                 u8 arg5, u8 arg6, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    s32 position[3];
    s32 owner;
    f32 values[8];

    values[0] = 35.0f;
    values[1] = 5.0f;
    owner = arg0;
    descriptor.flags = 2;
    descriptor.updateCallback = 2;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 0x22;
    values[2] = 110.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 7.0f;
    values[6] = 0.2489f;
    values[7] = 127.0f;
    position[0] = (s32)arg1[0];
    position[1] = (s32)arg1[1];
    position[2] = (s32)arg1[2];
    result = light_effect_create(&descriptor, position, range, arg3, arg4,
                          arg5, 0xFF, 0, 0x24, arg6, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x20);
        memcpy(&((CharacterFlamethrowerContext *)result)->actor, &owner, 4);
    }
    return result;
}
void flamethrower_light_free_later(LightEffect *effect) {
    flamethrower_light_release((CharacterFlamethrowerContext *)effect);
    light_effect_free_later(effect);
}
void flamethrower_light_free(LightEffect *effect) {
    flamethrower_light_release((CharacterFlamethrowerContext *)effect);
    light_effect_free(effect);
}
void flamethrower_light_release(CharacterFlamethrowerContext *arg0) {
    void *state = arg0->actor->state;

    ((CharacterFlamethrowerState *)state)->light = 0;
}
typedef struct CharacterFlamethrowerVelocity {
    Vec3f first;
    Vec3f second;
    f32 gravity;
    f32 damping;
    f32 second_damping;
} CharacterFlamethrowerVelocity;

typedef struct CharacterFlamethrowerMotion {
    u8 pad0[0x34];
    Vec3f position;
    Vec3f second_position;
    u8 pad4C[0xC4];
    CharacterFlamethrowerVelocity motion;
} CharacterFlamethrowerMotion;

s32 flamethrower_beam_move(CharacterFlamethrowerMotion *effect) {
    f32 time_squared;
    Vec3f first;
    Vec3f second;
    Vec3f first_acceleration;
    Vec3f second_acceleration;
    CharacterFlamethrowerVelocity *velocity;

    velocity = &effect->motion;
    time_squared = gFrameTimeStep * gFrameTimeStep;
    first = velocity->first;
    second = effect->motion.second;
    effect->motion.first.y += effect->motion.gravity * gFrameTimeStep;
    effect->motion.second.y += effect->motion.gravity * gFrameTimeStep;
    {
        s32 steps;

        for (steps = gFrameTicks; steps > 0; steps--) {
            velocity->first.x *= velocity->damping;
            velocity->first.y *= velocity->damping;
            velocity->first.z *= velocity->damping;
            velocity->second.x *= velocity->second_damping;
            velocity->second.y *= velocity->second_damping;
            velocity->second.z *= velocity->second_damping;
        }
    }
    first_acceleration.x = (velocity->first.x - first.x) * gFrameTimeStepInverse;
    first_acceleration.y = (velocity->first.y - first.y) * gFrameTimeStepInverse;
    first_acceleration.z = (velocity->first.z - first.z) * gFrameTimeStepInverse;
    second_acceleration.x = (velocity->second.x - second.x) * gFrameTimeStepInverse;
    second_acceleration.y = (velocity->second.y - second.y) * gFrameTimeStepInverse;
    second_acceleration.z = (velocity->second.z - second.z) * gFrameTimeStepInverse;
    effect->position.x += first.x * gFrameTimeStep + 0.5f * first_acceleration.x * time_squared;
    effect->position.y += first.y * gFrameTimeStep + 0.5f * first_acceleration.y * time_squared;
    effect->position.z += first.z * gFrameTimeStep + 0.5f * first_acceleration.z * time_squared;
    effect->second_position.x += second.x * gFrameTimeStep + 0.5f * second_acceleration.x * time_squared;
    effect->second_position.y += second.y * gFrameTimeStep + 0.5f * second_acceleration.y * time_squared;
    effect->second_position.z += second.z * gFrameTimeStep + 0.5f * second_acceleration.z * time_squared;
    return 1;
}

s32 flamethrower_beam_shrink_and_fade(BeamEffect *arg0) {
    typedef struct Damping { u8 pad0[0x24]; f32 factor; s16 threshold, multiplier; } Damping;
    Damping *damping = (Damping *)(arg0 + 1);
    s32 i;

    for (i = gFrameTicks; i > 0; i--) {
        arg0->width -= arg0->width * damping->factor;
        arg0->height -= arg0->height * damping->factor;
    }
    if (arg0->timer < damping->threshold) {
        s32 limit = arg0->timer * damping->multiplier;

        if (limit < arg0->alpha) {
            arg0->alpha = limit;
        }
    }
    return 1;
}
typedef struct CharacterFlamethrowerRibbon {
    u8 pad00[0x2C];
    f32 width;
    f32 fraction;
    Vec3f start;
    Vec3f end;
} CharacterFlamethrowerRibbon;

typedef struct CharacterFlamethrowerVertex {
    s16 x, y, z;
    u16 flags;
    u8 attributes[8];
} CharacterFlamethrowerVertex;

void segment_closest_point(void *, void *, void *, void *, f32 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *flamethrower_beam_build_vertices(CharacterFlamethrowerRibbon *arg0, s16 arg1) {
    CharacterFlamethrowerVertex *output;
    void *result;
    Vec3f *camera;
    Vec3f direction;
    Vec3f endpoint;
    f32 x, y, z;
    f32 crossX, crossY, crossZ;
    Vec3f closest;
    f32 parameter;
    f32 lengthSquared;
    u8 fresh;

    double_buffer_get((void **)((BeamEffect *)arg0)->vertexBuffers, arg1, 0x40, (void **)&output, &fresh);
    result = output;
    if (output != NULL) {
        if (fresh != 0) {
            memcpy(((BeamEffect *)arg0)->vertexBuffers[arg1], ((BeamEffect *)arg0)->templateVertices, 0x40);
            memcpy((Vtx *)((BeamEffect *)arg0)->vertexBuffers[arg1] + 4, ((BeamEffect *)arg0)->templateVertices, 0x40);
        }
    } else {
        return NULL;
    }
    camera = camera_get_position(arg1);
    direction.x = arg0->end.x - arg0->start.x;
    direction.y = arg0->end.y - arg0->start.y;
    direction.z = arg0->end.z - arg0->start.z;
    endpoint.x = arg0->start.x + direction.x * arg0->fraction;
    endpoint.y = arg0->start.y + direction.y * arg0->fraction;
    endpoint.z = arg0->start.z + direction.z * arg0->fraction;
    direction.x = endpoint.x - arg0->start.x;
    direction.y = endpoint.y - arg0->start.y;
    direction.z = endpoint.z - arg0->start.z;
    segment_closest_point(&arg0->start, &direction, camera, &closest, &parameter);
    x = closest.x - camera->x;
    y = closest.y - camera->y;
    z = closest.z - camera->z;
    crossX = direction.y * z - y * direction.z;
    crossY = direction.z * x - z * direction.x;
    crossZ = direction.x * y - x * direction.y;
    lengthSquared = crossX * crossX + crossY * crossY + crossZ * crossZ;
    if (lengthSquared != 0.0f) {
        f32 scale;

        scale = arg0->width / sqrtf(lengthSquared);
        crossX *= scale;
        crossY *= scale;
        crossZ *= scale;
    } else {
        crossX = 0.0f;
        crossY = 0.0f;
        crossZ = 0.0f;
    }
    output->x = (s32)(arg0->start.x + crossX);
    output->y = (s32)(arg0->start.y + crossY);
    output->z = (s32)(arg0->start.z + crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(arg0->start.x - crossX);
    output->y = (s32)(arg0->start.y - crossY);
    output->z = (s32)(arg0->start.z - crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(endpoint.x - crossX);
    output->y = (s32)(endpoint.y - crossY);
    output->z = (s32)(endpoint.z - crossZ);
    output->flags = 0;
    output++;
    output->x = (s32)(endpoint.x + crossX);
    output->y = (s32)(endpoint.y + crossY);
    output->z = (s32)(endpoint.z + crossZ);
    output->flags = 0;
    return result;
}
s32 flamethrower_trail_test_animation(CharacterFlamethrowerActor *arg0) {
    register CharacterFlamethrowerState *temp_v0 = arg0->state;
    register Actor *identity = temp_v0->identity;
    u16 temp_a1 = identity->animationId.uh;

    if ((temp_a1 != temp_v0->unk158) && (temp_a1 != temp_v0->unk15C)) {
        return 0;
    }
    return 1;
}
s32 flamethrower_trail_attack_28(CharacterFlamethrowerActor *arg0) {
    flamethrower_trail_apply_attacks(arg0, 0.25f, 0x1C);
    return 0;
}
s32 flamethrower_trail_attack_29(CharacterFlamethrowerActor *arg0) {
    flamethrower_trail_apply_attacks(arg0, 0.5f, 0x1D);
    return 0;
}
s32 flamethrower_trail_attack_29_dense(CharacterFlamethrowerActor *arg0) {
    flamethrower_trail_apply_attacks(arg0, 0.2f, 0x1D);
    return 0;
}
typedef union {
    CharacterFlamethrowerSetup setup;
    struct {
        s32 field000;
        Actor *field004;
        u8 field008;
        s8 field009;
        u8 pad00A[0x2];
        f32 field00C;
        f32 field010;
        f32 field014;
        f32 field018;
        f32 field01C;
        f32 field020;
        f32 field024;
        f32 field028;
        f32 field02C;
        f32 field030;
        f32 field034;
        s8 field038;
        s8 field039;
        s8 field03A;
        s8 field03B;
        s8 field03C;
        s8 field03D;
        u8 field03E;
        u8 pad03F[0x1];
        f32 field040;
        f32 field044;
        f32 field048;
        s8 field04C;
        u8 pad04D[0x3];
        s8 field050;
        u8 field051;
        u8 field052;
        s8 field053;
        s8 field054;
        u8 pad055[0x3];
        f32 field058;
        f32 field05C;
        s16 field060;
        s16 field062;
        f32 field064;
        f32 field068;
        f32 field06C;
        f32 field070;
        f32 field074;
        f32 field078;
        f32 field07C;
        f32 field080;
        f32 field084;
        f32 field088;
        s16 field08C;
        s16 field08E;
        f32 field090;
        s8 field094;
        s8 field095;
        u8 pad096[0x2];
        f32 field098;
        f32 field09C;
        f32 field0A0;
        f32 field0A4;
        f32 field0A8;
        f32 field0AC;
        s32 field0B0;
        s32 field0B4;
        s16 field0B8;
        s16 field0BA;
        f32 field0BC;
        f32 field0C0;
        f32 field0C4;
        f32 field0C8;
        f32 field0CC;
        f32 field0D0;
        f32 field0D4;
        s16 field0D8;
        s16 field0DA;
        s16 field0DC;
        s16 field0DE;
        f32 field0E0;
        f32 field0E4;
        f32 field0E8;
        f32 field0EC;
        f32 field0F0;
        s16 field0F4;
        s16 field0F6;
        s16 field0F8;
        s16 field0FA;
        f32 field0FC;
        f32 field100;
        f32 field104;
        f32 field108;
        f32 field10C;
        f32 field110;
        f32 field114;
        s16 field118;
        s16 field11A;
    } values;
} CharacterFlamethrowerPreset;

void *flamethrower_trail_create(s32, CharacterFlamethrowerSetup *, u8, s32);

void flamethrower_timer_create_trail(void *arg0) {
    void *result;
    CharacterFlamethrowerPreset preset;
    Actor *owner;
    CharacterFlamethrowerState *state;
    f32 firstScale;
    f32 secondScale;

    firstScale = 0.1f;
    secondScale = 0.05f;
    owner = ((FlamethrowerTimerParams *)((TimedEffect *)arg0 + 1))->owner.actor;
    preset.values.field004 = owner;
    preset.values.field008 = owner->unique_id;
    preset.values.field010 = -147.0f;
    preset.values.field014 = 54.0f;
    preset.values.field01C = -228.0f;
    preset.values.field020 = 80.0f;
    preset.values.field024 = 0.87f;
    preset.values.field028 = 0.697f;
    preset.values.field02C = 703.0f;
    preset.values.field040 = 0.56f;
    preset.values.field030 = 8.400001f;
    preset.values.field034 = 6.6f;
    preset.values.field044 = -234.0f;
    preset.values.field048 = 9.58f;
    preset.values.field058 = 0.00195f;
    preset.values.field05C = 0.0069999998f;
    preset.values.field064 = 0.503f;
    preset.values.field06C = 0.512f;
    preset.values.field068 = 0.29900002f;
    preset.values.field070 = 0.39200002f;
    preset.values.field074 = 0.555f;
    preset.values.field078 = 0.708f;
    preset.values.field07C = 0.042000003f;
    preset.values.field080 = 0.34100002f;
    preset.values.field084 = 0.973477f;
    preset.values.field088 = 0.975986f;
    preset.values.field090 = 0.43600002f;
    preset.values.field098 = 0.006f;
    preset.values.field0A8 = 0.20400001f;
    preset.values.field0AC = 0.40300003f;
    preset.values.field0BC = 4.0f;
    preset.values.field0C0 = 6.0f;
    preset.values.field0CC = 50.0f;
    preset.values.field0D0 = 0.31100002f;
    preset.values.field0D4 = 0.30800003f;
    preset.values.field009 = 9;
    preset.values.field0F0 = 0.351f;
    preset.values.field03E = 0xC8;
    preset.values.field038 = -1;
    preset.values.field03A = -1;
    preset.values.field000 = 0xF;
    preset.values.field054 = 0xF;
    preset.values.field050 = 0x3C;
    preset.values.field051 = 0xFF;
    preset.values.field052 = 0xEB;
    preset.values.field053 = 0x52;
    preset.values.field060 = 0x14;
    preset.values.field0FC = 134.0f;
    preset.values.field062 = 0xD;
    preset.values.field08C = 0xC;
    preset.values.field08E = 0x15;
    preset.values.field094 = 0x64;
    preset.values.field095 = 0x50;
    preset.values.field0B0 = 4;
    preset.values.field0B4 = 3;
    preset.values.field0B8 = 0x32;
    preset.values.field0BA = 0x15;
    preset.values.field0D8 = 0x50;
    preset.values.field00C = 7.0f;
    preset.values.field018 = 7.0f;
    preset.values.field039 = 0;
    preset.values.field03B = 0;
    preset.values.field03C = 0;
    preset.values.field03D = 0;
    preset.values.field04C = 0;
    preset.values.field09C = 7.0f;
    preset.values.field0A0 = -218.0f;
    preset.values.field0A4 = 150.0f;
    preset.values.field0C4 = firstScale;
    preset.values.field0C8 = firstScale;
    preset.values.field0DA = 0xAF;
    preset.values.field0DC = 0x16;
    preset.values.field0DE = 0xB;
    preset.values.field0E0 = 7.0f;
    preset.values.field0E4 = -218.0f;
    preset.values.field0E8 = 150.0f;
    preset.values.field0EC = secondScale;
    preset.values.field0F4 = 0x3C;
    preset.values.field0F6 = 0x14;
    preset.values.field0F8 = 0x9B;
    preset.values.field0FA = 0x64;
    preset.values.field104 = secondScale;
    preset.values.field118 = 0x17;
    preset.values.field11A = 0xB;
    preset.values.field100 = 120.0f;
    preset.values.field108 = 0.060000002f;
    preset.values.field10C = 43.0f;
    preset.values.field110 = -0.25f;
    preset.values.field114 = 0.178f;
    result = flamethrower_trail_create(8, &preset.setup,
        ((TimedEffect *)arg0)->eventKey, ((TimedEffect *)arg0)->link.group);
    if (result != NULL) {
        state = ((CharacterFlamethrowerActor *)result)->state;
        memcpy(&state->unk158, ((FlamethrowerTimerParams *)((TimedEffect *)arg0 + 1))->animations, 8U);
    }
}
void flamethrower_timer_update(TimedEffect *arg0) {
    Actor *actor;

    actor = ((EffectOwner *)(arg0 + 1))->actor;
    if ((actor->interaction_state == 0) || (actor->id == 0xFF) || (actor->unique_id != ((EffectOwner *)(arg0 + 1))->actorKey)) {
        arg0->timer = -1;
        arg0->flags |= 1;
    }
}
typedef struct CharacterFlamethrowerTrailPoint {
    f32 position[3];
    u8 padC[0x10];
    f32 distance;
    u8 pad20[0x8];
} CharacterFlamethrowerTrailPoint;

void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

void flamethrower_trail_apply_attacks(CharacterFlamethrowerActor *arg0, f32 arg1, s32 arg2) {
    f32 spacing;
    f32 factor;
    f32 total;
    f32 next;
    u8 *points;
    s32 index;
    CharacterFlamethrowerState *state;
    CharacterFlamethrowerTrailPoint *point;
    Actor *identity;
    f32 *previous;

    state = arg0->state;
    points = arg0->points;
    previous = arg0->position;
    if (arg0->unk2C >= 2) {
        f32 interpolated_z;
        total = 0.0f;
        spacing = state->spacing * arg1;
        index = arg0->point_end;
        next = 0.0f;
        do {
            f32 distance;
            index--;
            if (index < 0) {
                index = arg0->point_capacity - 1;
            }
            point = (CharacterFlamethrowerTrailPoint *)(index * 0x28 + points);
            distance = point->distance;
            total += distance;
            if (next <= total) {
                identity = state->identity;
                factor = (total - next) / distance;
                area_attack_apply(((previous[0] - point->position[0]) * factor) + point->position[0],
                    ((previous[1] - point->position[1]) * factor) + point->position[1],
                    (interpolated_z = ((previous[2] - point->position[2]) * factor) + point->position[2]), arg2,
                    ((s32)identity - (s32)gActors) / 0x32C,
                    identity->moveAngle, 0, 0);
                next += spacing;
            }
            previous = point->position;
        } while (index != arg0->point_index);
    }
}

/*
 * This unit's complete .data section, 0x8008F870-0x8008F8C8 plus end-of-object padding to 0x8008F8D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 flame_jet_hit_flock_creatures(CharacterFlamethrowerActor *);

f32 (*gFlameJetPowerCallbacks[])(void *, s32) = {
    (f32 (*)(void *, s32))flame_jet_get_power_fixed_low,
    (f32 (*)(void *, s32))flame_jet_get_power_tuned,
    (f32 (*)(void *, s32))flame_jet_get_power_fixed_high,
};
void (*gFlameJetStartCallbacks[])(void *) = { (void (*)(void *))flame_jet_enable_zone };
s32 (*gFlameJetHitCallbacks[])(CharacterFlamethrowerActor *) = { flame_jet_hit_first_player, flame_jet_hit_flock_creatures, flame_jet_cut_at_actors };
void (*gFlameJetEndCallbacks[])(void *) = { (void (*)(void *))flame_jet_disable_zone };
s16 (*gFlameJetStartSoundCallbacks[])(void) = { (s16 (*)(void))flame_jet_start_sound };
void (*gFlameJetMoveSoundCallbacks[])(CharacterFlamethrowerActor *) = { flame_jet_move_sound };
void (*gFlameJetStopSoundCallbacks[])(void *) = { (void (*)(void *))flame_jet_stop_sound };
void (*gFlameJetPointCallbacks[])(CharacterFlamethrowerActor *) = {
    (void (*)(CharacterFlamethrowerActor *))flame_jet_point_noop
};
CharacterFlamethrowerGroups gFlameJetFlockGroups = { { 21, 22, 23 } };
void (*gFlamethrowerTrailStartCallbacks[])(void *) = { (void (*)(void *))flamethrower_trail_enable_zone };
s32 (*gFlamethrowerTrailAttackCallbacks[])(CharacterFlamethrowerActor *) = { flamethrower_trail_attack_28, flamethrower_trail_attack_29, flamethrower_trail_attack_29_dense };
void (*gFlamethrowerTrailEndCallbacks[])(void *) = { (void (*)(void *))flamethrower_trail_disable_zone };
s16 (*gFlamethrowerTrailStartSoundCallbacks[])(void) = { (s16 (*)(void))flamethrower_trail_start_sound };
void (*gFlamethrowerTrailMoveSoundCallbacks[])(CharacterFlamethrowerActor *) = { flamethrower_trail_move_sound };
void (*gFlamethrowerTrailStopSoundCallbacks[])(void) = { (void (*)(void))flamethrower_trail_stop_sound };
s32 (*gFlamethrowerTrailContinueCallbacks[])(CharacterFlamethrowerActor *) = { flamethrower_trail_test_animation };

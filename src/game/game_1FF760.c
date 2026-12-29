#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "game_collision.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1FF760.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* Burst model IDs and scales followed by a single debris model ID and scale.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gModel44DeathPieceModels[12] = {
    63, 64, 64, 65, 66, 66, 66, 66, 67, 67, 2, 3,
};
const f32 gModel44DeathPieceScales[12] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};
const s32 gModel44DeathDebrisModels[1] = { 57 };
const f32 gModel44DeathDebrisScales[1] = { 1.0f };

typedef struct Model44DeathActor {
    u8 unk_0[0x14C];
    f32 xzScale;
    f32 yScale;
} Model44DeathActor;

/* func_15151A38 config (same layout as Game1FC830ImpactSpray). */
typedef struct Game1FF760Spray {
    Vec3f position;
    f32 sizeBase, sizeRange, growthBase, growthRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 fadeBase, fadeRange, lifeBase, lifeRange;
    u8 green, enabled, red, unk_3B;
    s32 callbacks[6];
    u8 blue, alphaBase, alphaRange, unk_57;
    s32 words58[9];
    u8 bytes7C[4];
    s16 unk_80, unk_82;
    s32 unk_84;
} Game1FF760Spray;

void sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
void sound_stop_actor(void *);
void collision_get_actor_ground(Game71820Hit *, void *);
void model_effect_emit_each(Game15080CConfig *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, s32, f32, u8, u8, u8, s32);
void model_effect_emit(Game152190Config *, const s32 *, const f32 *, u32, f32, u8, u8, s32);
void func_15151A38(Game1FF760Spray *, u8, s32);

void actor_death_model_44_burst(Model44DeathActor *actor, u8 eventKey, s32 group) {
    Vec3f position;
    f32 upper;
    f32 lower;
    f32 radius;
    Game71820Hit hit;

    if (actor != NULL) {
        sound_play_at_actor_channel2(0xAA, actor, 0x7FFF, 0x3E8, 0xBB8);
        sound_stop_actor(actor);
        radius = (actor->xzScale + actor->yScale) * 0.5f;
        actor_get_collision_cylinder(actor, &position, &upper, &lower);
        collision_get_actor_ground(&hit, actor);
        {
            Game15080CConfig burst;

            burst.countBase = 5;
            burst.countRange = 5;
            burst.position = position;
            burst.yawBase = 0;
            burst.yawRange = 0xFF;
            burst.pitchBase = -0x3C;
            burst.pitchRange = 0x34;
            burst.speedBase = 15.0f;
            burst.speedRange = 20.0f;
            burst.gravityBase = -1.447f;
            burst.gravityRange = 0.57900006f;
            burst.lifeBase = 0x50;
            burst.lifeRange = 0x1E;
            // RULE-EXCEPTION: R17, the reference multiplies the radius by 1.0 and 0.0 (0x151D23A4 mul.s $ft3,$ft2,$fv1; 0x151D23B0 mul.s $ft5,$ft4,$fv1); IDO folds 1.0f * radius away (score 1781)
            burst.sizeBase = 1 * radius;
            burst.sizeRange = 0 * radius;
            burst.spinRange = 20.248001f;
            burst.chance = 1.0f;
            burst.unk_40 = 0xB;
            model_effect_emit_each(&burst, (s32 *)gModel44DeathPieceModels, (f32 *)gModel44DeathPieceScales, 0xC,
                                   NULL, 0, 0, 1, -1, (s32)&hit, 20.0f, 0, 0, eventKey, group);
        }
        {
            Game152190Config debris;

            debris.countBase = 0xF;
            debris.countRange = 7;
            debris.position = position;
            debris.yawBase = 0;
            debris.yawRange = 0xFF;
            debris.pitchBase = -0x1D;
            debris.pitchRange = 0x14;
            debris.speedBase = 30.0f;
            debris.speedRange = 10.0f;
            debris.gravityBase = -1.309f;
            debris.gravityRange = 0.42000002f;
            debris.lifeBase = 0x20;
            debris.lifeRange = 0x12;
            debris.sizeBase = 0.10700001f;
            debris.sizeRange = 0.3f;
            debris.spinRange = 19.238f;
            model_effect_emit(&debris, (s32 *)gModel44DeathDebrisModels, (f32 *)gModel44DeathDebrisScales, 1, 0.0f,
                              0, eventKey, group);
        }
        {
            Game1FF760Spray spray;

            spray.position = position;
            spray.sizeBase = 5.0f;
            spray.sizeRange = 10.0f;
            spray.growthBase = 0.499f;
            spray.growthRange = 0.70400006f;
            spray.speedBase = 20.0f;
            spray.speedRange = 25.0f;
            spray.countBase = 0xA;
            spray.countRange = 7;
            spray.yawBase = 0;
            spray.yawRange = 0xFF;
            spray.pitchBase = -0x32;
            spray.pitchRange = 0x1E;
            spray.fadeBase = 3;
            spray.fadeRange = 3;
            spray.lifeBase = 0x23;
            spray.lifeRange = 0xF;
            spray.green = 0;
            spray.enabled = 1;
            spray.red = 0x48;
            spray.callbacks[0] = 1;
            spray.callbacks[1] = 0;
            spray.callbacks[2] = 0;
            spray.callbacks[3] = 0;
            spray.callbacks[4] = 0;
            spray.callbacks[5] = 0;
            spray.blue = 0;
            spray.alphaBase = 0xC8;
            spray.alphaRange = 0x37;
            spray.words58[0] = 3;
            spray.words58[1] = 0xFF;
            spray.words58[2] = 0;
            spray.words58[3] = 0x220005;
            spray.words58[4] = 0x1D0600;
            spray.words58[5] = 3;
            spray.words58[6] = 0x3B;
            spray.words58[7] = 0x80;
            spray.words58[8] = 0x20;
            spray.bytes7C[0] = 0;
            spray.bytes7C[1] = 7;
            spray.unk_80 = 0xC;
            spray.unk_82 = 0x15;
            // RULE-EXCEPTION: uninitialised read, unk_84 (sp+0xD8) is never stored here, but func_15151A38 forwards it (0x15151ADC lw $t6,0x84($s0)); the matched impact spray in game_1FC830.c leaves it unset the same way
            func_15151A38(&spray, eventKey, group);
        }
    }
}

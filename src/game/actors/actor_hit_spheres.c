#include "types.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_hit_spheres.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

typedef struct ActorHitSphere {
    u8 joint;
    u8 priority;
    u16 radius;
    s16 x, y, z;
} ActorHitSphere;

f32 cosf(f32);
f32 sinf(f32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);
typedef struct ActorHitSphereModel {
    u16 model;
    u8 sphereSet;
    u8 unk_03;
} ActorHitSphereModel;

/*
 * This unit's .rodata tables, 0x8009BD30-0x8009CBD8. actor_find_hit_sphere_model searches the
 * 23 model entries; sphereSet selects one of the twelve sphere lists below.
 * Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const ActorHitSphereModel gActorHitSphereModels[23] = {
    { 0x53, 0, 0 }, { 0x0, 1, 0 }, { 0x1, 1, 0 }, { 0x2, 1, 0 },
    { 0x3, 1, 0 }, { 0x4, 1, 0 }, { 0x3B, 2, 0 }, { 0x5A, 3, 0 },
    { 0x74, 3, 0 }, { 0x7A, 3, 0 }, { 0x75, 4, 0 }, { 0x80, 5, 0 },
    { 0x88, 6, 0 }, { 0x90, 7, 0 }, { 0x96, 8, 0 }, { 0x9F, 10, 0 },
    { 0xA0, 10, 0 }, { 0x9C, 11, 0 }, { 0x9D, 11, 0 }, { 0xB2, 11, 0 },
    { 0xB4, 11, 0 }, { 0xB0, 11, 0 }, { 0xB1, 11, 0 },
};

/* Collision spheres: joint, priority, radius, and centre in the joint's space. */
const ActorHitSphere gFangyHitSpheres[7] = {
    { 1, 0, 63, 0, 0, 0 }, { 2, 0, 65, 0, 0, 0 }, { 3, 0, 35, 0, 0, 0 },
    { 4, 0, 25, 0, 0, 0 }, { 5, 0, 58, 0, 42, 115 }, { 6, 0, 44, 0, -34, 67 },
    { 7, 0, 69, 0, -37, 0 },
};
const ActorHitSphere gActorHitSphereSet9[4] = {
    { 14, 10, 50, 0, 12, -1 }, { 2, 0, 31, 0, 0, 0 }, { 13, 0, 19, 0, 0, 0 },
    { 1, 0, 29, 0, 0, 0 },
};
const ActorHitSphere gConkerHitSpheres[42] = {
    { 12, 10, 38, 0, 33, 11 }, { 12, 0, 14, 0, -9, 0 }, { 0, 0, 19, 0, 0, 4 },
    { 0, 0, 24, 0, 12, 6 }, { 1, 0, 20, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 0, 6, 16, -22, -2 }, { 2, 0, 7, 10, -15, -1 },
    { 2, 0, 6, 4, -9, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 8, 5, -13, 0 },
    { 3, 0, 8, 9, -22, 0 }, { 4, 0, 12, 0, -11, 0 }, { 4, 0, 11, 6, -22, 0 },
    { 7, 0, 7, -6, -13, -2 }, { 7, 0, 6, -12, -18, -3 }, { 8, 0, 9, 0, 0, 0 },
    { 8, 0, 7, -9, -10, 0 }, { 9, 0, 9, 3, 1, 0 }, { 9, 0, 11, 0, -12, 2 },
    { 9, 0, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 0, 14, -2, -9, -1 },
    { 17, 0, 10, 0, 0, 0 }, { 17, 0, 10, 3, -13, 0 }, { 18, 0, 11, 0, -11, 0 },
    { 19, 0, 19, 0, -8, 0 }, { 19, 0, 20, 3, -3, 11 }, { 20, 0, 12, 0, -10, 0 },
    { 20, 0, 10, 0, -20, 0 }, { 21, 0, 9, -5, -14, 0 }, { 22, 0, 13, -4, -16, 4 },
    { 22, 0, 20, -5, -21, 20 }, { 23, 0, 20, -4, -3, 7 }, { 12, 10, 22, 20, 21, 9 },
    { 12, 10, 22, -22, 21, 6 }, { 25, 0, 27, 0, 0, 0 }, { 26, 0, 43, 0, 0, 0 },
    { 27, 0, 34, 0, 0, 0 }, { 27, 0, 41, 0, 0, 32 }, { 25, 0, 34, 0, 6, -24 },
};
const ActorHitSphere gConkerBlackOutfitHitSpheres[37] = {
    { 12, 10, 38, 0, 33, 11 }, { 12, 0, 14, 0, -9, 0 }, { 0, 0, 19, 0, 0, 4 },
    { 0, 0, 24, 0, 12, 6 }, { 1, 0, 20, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 0, 6, 16, -22, -2 }, { 2, 0, 7, 10, -15, -1 },
    { 2, 0, 6, 4, -9, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 8, 5, -13, 0 },
    { 3, 0, 8, 9, -22, 0 }, { 4, 0, 12, 0, -11, 0 }, { 4, 0, 11, 6, -22, 0 },
    { 7, 0, 7, -6, -13, -2 }, { 7, 0, 6, -12, -18, -3 }, { 8, 0, 9, 0, 0, 0 },
    { 8, 0, 7, -9, -10, 0 }, { 9, 0, 9, 3, 1, 0 }, { 9, 0, 11, 0, -12, 2 },
    { 9, 0, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 0, 14, -2, -9, -1 },
    { 17, 0, 10, 0, 0, 0 }, { 17, 0, 10, 3, -13, 0 }, { 18, 0, 11, 0, -11, 0 },
    { 19, 0, 19, 0, -8, 0 }, { 19, 0, 20, 3, -3, 11 }, { 20, 0, 12, 0, -10, 0 },
    { 20, 0, 10, 0, -20, 0 }, { 21, 0, 9, -5, -14, 0 }, { 22, 0, 13, -4, -16, 4 },
    { 22, 0, 20, -5, -21, 20 }, { 23, 0, 20, -4, -3, 7 }, { 12, 10, 22, 20, 21, 9 },
    { 12, 10, 22, -22, 21, 6 },
};
const ActorHitSphere gActorHitSphereSet11[37] = {
    { 12, 10, 38, 0, 33, 11 }, { 12, 0, 14, 0, -9, 0 }, { 0, 0, 19, 0, 0, 4 },
    { 0, 0, 24, 0, 12, 6 }, { 1, 0, 20, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 0, 6, 16, -22, -2 }, { 2, 0, 7, 10, -15, -1 },
    { 2, 0, 6, 4, -9, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 8, 5, -13, 0 },
    { 3, 0, 8, 9, -22, 0 }, { 4, 0, 12, 0, -11, 0 }, { 4, 0, 11, 6, -22, 0 },
    { 7, 0, 7, -6, -13, -2 }, { 7, 0, 6, -12, -18, -3 }, { 8, 0, 9, 0, 0, 0 },
    { 8, 0, 7, -9, -10, 0 }, { 9, 0, 9, 3, 1, 0 }, { 9, 0, 11, 0, -12, 2 },
    { 9, 0, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 0, 14, -2, -9, -1 },
    { 17, 0, 10, 0, 0, 0 }, { 17, 0, 10, 3, -13, 0 }, { 18, 0, 11, 0, -11, 0 },
    { 19, 0, 19, 0, -8, 0 }, { 19, 0, 20, 3, -3, 11 }, { 20, 0, 12, 0, -10, 0 },
    { 20, 0, 10, 0, -20, 0 }, { 21, 0, 9, -5, -14, 0 }, { 22, 0, 13, -4, -16, 4 },
    { 22, 0, 20, -5, -21, 20 }, { 23, 0, 20, -4, -3, 7 }, { 12, 10, 22, 20, 21, 9 },
    { 12, 10, 22, -22, 21, 6 },
};
const ActorHitSphere gTedizVariant2HitSpheres[35] = {
    { 12, 10, 38, 0, 33, 5 }, { 12, 0, 14, 0, -9, 0 }, { 0, 0, 21, 0, 0, 4 },
    { 0, 0, 24, 0, 12, 6 }, { 1, 0, 20, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 0, 6, 16, -22, -2 }, { 2, 0, 7, 10, -15, -1 },
    { 2, 0, 6, 4, -9, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 8, 5, -13, 0 },
    { 3, 0, 8, 9, -22, 0 }, { 4, 0, 12, 0, -11, 0 }, { 4, 0, 11, 6, -22, 0 },
    { 7, 0, 7, -6, -13, -2 }, { 7, 0, 6, -12, -18, -3 }, { 8, 0, 9, 0, 0, 0 },
    { 8, 0, 7, -9, -10, 0 }, { 9, 0, 9, 3, 1, 0 }, { 9, 0, 11, 0, -12, 2 },
    { 9, 0, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 0, 14, -2, -9, -1 },
    { 17, 0, 10, 0, 0, 0 }, { 17, 0, 10, 3, -13, 0 }, { 18, 0, 11, 0, -11, 0 },
    { 19, 0, 19, 0, -8, 0 }, { 20, 0, 12, 0, -10, 0 }, { 20, 0, 10, 0, -20, 0 },
    { 21, 0, 9, -5, -14, 0 }, { 22, 0, 13, -4, -16, 4 }, { 22, 0, 20, -5, -21, 20 },
    { 12, 10, 22, 20, 21, 9 }, { 12, 10, 22, -22, 21, 6 },
};
const ActorHitSphere gWiseGuyHitSpheres[43] = {
    { 12, 10, 25, 0, 19, 17 }, { 12, 10, 17, 0, 15, 38 }, { 12, 0, 20, 0, 8, 56 },
    { 12, 0, 17, 0, 6, 74 }, { 12, 0, 10, 0, 12, 89 }, { 12, 0, 9, 0, 14, 101 },
    { 12, 0, 9, 0, 22, 117 }, { 12, 0, 13, 0, -9, 0 }, { 0, 0, 19, 0, 0, 4 },
    { 0, 0, 17, 0, 12, 6 }, { 1, 0, 16, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 0, 6, 16, -22, -2 }, { 2, 0, 7, 10, -15, -1 },
    { 2, 0, 6, 4, -9, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 8, 5, -13, 0 },
    { 3, 0, 8, 9, -22, 0 }, { 4, 0, 12, 0, -11, 0 }, { 4, 0, 11, 6, -22, 0 },
    { 7, 0, 7, -6, -13, -2 }, { 7, 0, 6, -12, -18, -3 }, { 8, 0, 9, 0, 0, 0 },
    { 8, 0, 7, -9, -10, 0 }, { 9, 0, 9, 3, 1, 0 }, { 9, 0, 11, 0, -12, 2 },
    { 9, 0, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 0, 14, -2, -9, -1 },
    { 17, 0, 10, 0, 0, 0 }, { 17, 0, 10, 3, -13, 0 }, { 18, 0, 11, 0, -11, 0 },
    { 19, 0, 19, 0, -8, 0 }, { 19, 0, 27, 5, -10, 19 }, { 19, 0, 17, 0, -12, 42 },
    { 20, 0, 12, 0, -10, 0 }, { 20, 0, 10, 0, -20, 0 }, { 21, 0, 9, -5, -14, 0 },
    { 22, 0, 13, -4, -16, 4 }, { 22, 0, 20, -5, -21, 20 }, { 23, 0, 25, -10, -9, 22 },
    { 23, 0, 14, -7, -9, 43 },
};
const ActorHitSphere gTedizHitSpheres[21] = {
    { 1, 0, 31, 0, 12, 8 }, { 1, 0, 24, 0, 26, 8 }, { 3, 10, 33, 0, 24, 2 },
    { 3, 10, 17, 0, 16, 26 }, { 3, 10, 17, 25, 11, 0 }, { 3, 10, 17, -23, 14, 0 },
    { 13, 0, 12, 0, 0, 0 }, { 14, 0, 12, 14, -9, 0 }, { 14, 0, 14, 0, -6, 0 },
    { 15, 0, 25, 0, -9, 0 }, { 18, 0, 9, -15, 1, 0 }, { 18, 0, 9, 0, 0, 0 },
    { 19, 0, 11, -9, -7, -3 }, { 19, 0, 10, 0, 0, 0 }, { 20, 0, 22, 6, -7, -1 },
    { 22, 0, 15, 0, 0, 0 }, { 23, 0, 16, 0, 0, 0 }, { 24, 0, 19, 0, 8, 0 },
    { 25, 0, 16, 0, 0, 4 }, { 26, 0, 15, 0, 0, 0 }, { 27, 0, 19, -6, 4, 3 },
};
const ActorHitSphere gShcSoldierVariantHitSpheres[42] = {
    { 12, 10, 38, 0, 33, 11 }, { 12, 0, 14, 0, -9, 0 }, { 0, 0, 19, 0, 0, 4 },
    { 0, 0, 24, 0, 12, 6 }, { 1, 0, 20, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 0, 6, 16, -22, -2 }, { 2, 0, 7, 10, -15, -1 },
    { 2, 0, 6, 4, -9, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 8, 5, -13, 0 },
    { 3, 0, 8, 9, -22, 0 }, { 4, 0, 12, 0, -11, 0 }, { 4, 0, 11, 6, -22, 0 },
    { 7, 0, 7, -6, -13, -2 }, { 7, 0, 6, -12, -18, -3 }, { 8, 0, 9, 0, 0, 0 },
    { 8, 0, 7, -9, -10, 0 }, { 9, 0, 9, 3, 1, 0 }, { 9, 0, 11, 0, -12, 2 },
    { 9, 0, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 0, 14, -2, -9, -1 },
    { 17, 0, 10, 0, 0, 0 }, { 17, 0, 10, 3, -13, 0 }, { 18, 0, 11, 0, -11, 0 },
    { 19, 0, 19, 0, -8, 0 }, { 19, 0, 20, 3, -3, 11 }, { 20, 0, 12, 0, -10, 0 },
    { 20, 0, 10, 0, -20, 0 }, { 21, 0, 9, -5, -14, 0 }, { 22, 0, 13, -4, -16, 4 },
    { 22, 0, 20, -5, -21, 20 }, { 23, 0, 20, -4, -3, 7 }, { 12, 10, 22, 20, 21, 9 },
    { 12, 10, 22, -22, 21, 6 }, { 25, 0, 27, 0, 0, 0 }, { 26, 0, 43, 0, 0, 0 },
    { 27, 0, 34, 0, 0, 0 }, { 27, 0, 41, 0, 0, 32 }, { 25, 0, 34, 0, 6, -24 },
};
const ActorHitSphere gUgaBugaHitSpheres[31] = {
    { 0, 0, 39, 0, 0, 0 }, { 1, 0, 29, 0, 0, 3 }, { 12, 10, 30, 0, 30, 7 },
    { 12, 10, 27, 0, 39, 8 }, { 12, 10, 32, 0, 12, 23 }, { 2, 0, 10, 0, -12, 0 },
    { 2, 0, 9, 9, -27, -2 }, { 3, 0, 9, 0, 0, 0 }, { 3, 0, 9, 0, -11, 0 },
    { 3, 0, 11, 4, -18, 0 }, { 4, 0, 12, 0, 0, 0 }, { 4, 0, 17, 0, -16, 0 },
    { 5, 0, 17, -4, 0, -3 }, { 7, 0, 9, 0, 0, 0 }, { 7, 0, 8, 0, -11, 0 },
    { 7, 0, 8, 0, -22, 0 }, { 8, 0, 9, 0, 0, 0 }, { 8, 0, 10, 0, -14, 0 },
    { 9, 0, 14, 0, 0, 0 }, { 9, 0, 16, 0, -16, 0 }, { 10, 0, 16, 3, 0, -2 },
    { 17, 0, 13, 0, 0, 0 }, { 18, 0, 13, 0, 0, 0 }, { 18, 0, 17, 0, -1, 21 },
    { 19, 0, 24, 0, 6, 0 }, { 19, 0, 20, 0, 0, 12 }, { 21, 0, 11, 0, 0, 0 },
    { 22, 0, 17, 0, 0, 0 }, { 22, 0, 16, -3, 0, 23 }, { 23, 0, 25, 2, 0, 0 },
    { 23, 0, 18, 0, -4, 11 },
};
const ActorHitSphere gSurfPunkSunglassesHitSpheres[27] = {
    { 0, 0, 40, 0, 0, -8 }, { 1, 0, 30, 0, 0, 0 }, { 12, 10, 36, 0, 21, 14 },
    { 12, 10, 31, 0, 49, 8 }, { 15, 10, 39, 0, 6, 27 }, { 2, 0, 11, 0, 0, 0 },
    { 2, 0, 8, 6, -16, 0 }, { 3, 0, 11, 0, 0, 0 }, { 3, 0, 10, 5, -16, 0 },
    { 4, 0, 11, -2, 0, 0 }, { 4, 0, 16, 3, -14, 1 }, { 5, 0, 20, -9, 4, 0 },
    { 7, 0, 9, 0, 0, 0 }, { 7, 0, 7, -3, -12, 0 }, { 8, 0, 11, 0, 0, 0 },
    { 8, 0, 10, -6, -15, 0 }, { 9, 0, 11, 2, 0, 0 }, { 9, 0, 16, -2, -17, 0 },
    { 10, 0, 15, 3, 0, 0 }, { 18, 0, 17, 0, 0, 0 }, { 18, 0, 17, 9, 0, 23 },
    { 19, 0, 20, 18, 8, -5 }, { 19, 0, 22, 20, 0, 12 }, { 22, 0, 17, 0, 0, 0 },
    { 22, 0, 24, -10, 0, 24 }, { 23, 0, 30, -16, -6, 0 }, { 23, 0, 19, -22, 0, 17 },
};
const ActorHitSphere gZombieHitSpheres[37] = {
    { 12, 10, 38, 0, 33, 11 }, { 12, 0, 14, 0, -9, 0 }, { 0, 4, 19, 0, 0, 4 },
    { 0, 4, 24, 0, 12, 6 }, { 1, 5, 20, 0, 14, 7 }, { 2, 0, 13, -6, -5, 0 },
    { 7, 0, 12, 3, -8, 0 }, { 2, 9, 6, 16, -22, -2 }, { 2, 9, 7, 10, -15, -1 },
    { 2, 9, 6, 4, -9, -2 }, { 3, 9, 9, 0, 0, 0 }, { 3, 9, 8, 5, -13, 0 },
    { 3, 9, 8, 9, -22, 0 }, { 4, 9, 12, 0, -11, 0 }, { 4, 9, 11, 6, -22, 0 },
    { 7, 8, 7, -6, -13, -2 }, { 7, 8, 6, -12, -18, -3 }, { 8, 8, 9, 0, 0, 0 },
    { 8, 8, 7, -9, -10, 0 }, { 9, 8, 9, 3, 1, 0 }, { 9, 8, 11, 0, -12, 2 },
    { 9, 8, 11, -5, -24, 0 }, { 1, 0, 9, 0, 49, 0 }, { 16, 7, 14, -2, -9, -1 },
    { 17, 7, 10, 0, 0, 0 }, { 17, 7, 10, 3, -13, 0 }, { 18, 7, 11, 0, -11, 0 },
    { 19, 7, 19, 0, -8, 0 }, { 19, 7, 20, 3, -3, 11 }, { 20, 6, 12, 0, -10, 0 },
    { 20, 6, 10, 0, -20, 0 }, { 21, 6, 9, -5, -14, 0 }, { 22, 6, 13, -4, -16, 4 },
    { 22, 6, 20, -5, -21, 20 }, { 23, 6, 20, -4, -3, 7 }, { 12, 10, 15, 22, 17, -4 },
    { 12, 10, 15, -30, 17, -3 },
};

/* Number of spheres in each list of gActorHitSphereSets. */
const u8 gActorHitSphereCounts[12] = {
    7, 42, 43, 21, 35, 42, 31, 27, 37, 4, 37, 37,
};

extern const ActorHitSphere *gActorHitSphereSets[];

s32 actor_test_forward_sphere_attack(Actor *attacker, Actor *target, s32 sphereSet, f32 reach, f32 attackRadius,
                                     s32 hitFlags) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 radius;
    f32 height;
    f32 savedX;
    f32 position[3];
    f32 bounds;
    f32 distance;
    s32 model;
    s32 index;
    f32 local[3];
    f32 world[3];
    s32 count;
    f32 (*transform)[4][4];
    const ActorHitSphere *spheres;

    reach *= attacker->xz_scale;
    attackRadius *= attacker->xz_scale;
    angle = attacker->pitch * 0.017453292f;
    sine = sinf(angle);
    cosine = cosf(angle);
    position[0] = 0.0f;
    position[1] = -reach * sine;
    position[2] = reach * cosine;
    angle = attacker->yaw * 0.017453292f;
    sine = sinf(angle);
    cosine = cosf(angle);
    savedX = position[0] * cosine + position[2] * sine;
    position[2] = -position[0] * sine + position[2] * cosine;
    position[0] = savedX;
    position[0] += attacker->x_position;
    position[1] += attacker->y_position;
    position[2] += attacker->z_position;
    model = target->id;
    bounds = gModelDescriptors[model]->radius * target->xz_scale;
    height = gModelDescriptors[model]->height * target->y_scale;
    dx = position[0] - target->x_position;
    dy = position[1] - (target->y_position + height);
    dz = position[2] - target->z_position;
    distance = dx * dx + dy * dy + dz * dz;
    if (bounds * bounds < distance) {
        return 0;
    }
    spheres = gActorHitSphereSets[sphereSet];
    count = gActorHitSphereCounts[sphereSet];
    transform = target->jointMatrices;
    for (index = 0; index < count; index++) {
        local[0] = spheres[index].x;
        local[1] = spheres[index].y;
        local[2] = spheres[index].z;
        matrix_transform_offset(local, world, (s32)transform[spheres[index].joint]);
        dx = position[0] - world[0];
        dy = position[1] - world[1];
        dz = position[2] - world[2];
        radius = spheres[index].radius * target->xz_scale + attackRadius;
        if (radius * radius < dx * dx + dy * dy + dz * dz) {
            continue;
        }
        if (target->immune == 0) {
            area_attack_apply(target->x_position, target->y_position, target->z_position, hitFlags,
                attacker - gActors, 0, 0, 0);
        }
        return spheres[index].joint + 1;
    }
    return 0;
}
s32 actor_find_hit_sphere_model(Actor *actor) {
    s32 index;

    for (index = 0; index < 0x17; index++) {
        if (actor->id == gActorHitSphereModels[index].model) {
            return index;
        }
    }
    return -1;
}
s32 ray_intersect_sphere(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 shot_intersect_joint_spheres(Actor *actor, void *origin, void *direction, Vec3f *outHit, Vec3f *outSecondPoint,
                  Vec3f *outCenter, f32 *outDistance, s32 *outIndex, s32 *outJoint, s32 *outPriority,
                  s16 *outOffset) {
    s32 index;
    const ActorHitSphere *spheres;
    s32 count;
    s32 i;
    s32 best;
    f32 t;
    f32 t2;
    s32 priority;
    Vec3f pos;
    Vec3f bestCenter;
    Vec3f hit;
    Vec3f secondPoint;
    f32 local[3];
    Vec3f bestHit;
    Vec3f bestSecondPoint;
    f32 radius;
    f32 (*transform)[4][4];

    if (actor->jointMatrices == NULL) {
        return -1;
    }
    index = actor_find_hit_sphere_model(actor);
    if (index == -1) {
        return -1;
    }
    spheres = gActorHitSphereSets[gActorHitSphereModels[index].sphereSet];
    count = gActorHitSphereCounts[gActorHitSphereModels[index].sphereSet];
    *outDistance = -1.0f;
    pos.x = actor->x_position;
    pos.y = gModelDescriptors[actor->id]->height * actor->y_scale + actor->y_position;
    pos.z = actor->z_position;
    radius = gModelDescriptors[actor->id]->radius * actor->y_scale;
    if (ray_intersect_sphere(origin, direction, &pos, radius, &hit, &secondPoint, &t, &t2) == 0) {
        return 0;
    }
    priority = -1;
    for (i = 0; i < count; i++) {
        if (actor->hiddenJoints & (1 << spheres[i].joint)) {
            continue;
        }
        transform = actor->jointMatrices;
        local[0] = spheres[i].x;
        local[1] = spheres[i].y;
        local[2] = spheres[i].z;
        matrix_transform_offset(local, &pos.x, (s32)transform[spheres[i].joint]);
        if (ray_intersect_sphere(origin, direction, &pos, spheres[i].radius * actor->xz_scale, &hit, &secondPoint,
             &t, &t2) == 0) {
            continue;
        }
        if (*outDistance == -1.0f || (t < *outDistance && spheres[i].priority >= priority)) {
            *outDistance = t;
            bestHit = hit;
            bestSecondPoint = secondPoint;
            bestCenter = pos;
            best = i;
            priority = spheres[i].priority;
        }
    }
    if (*outDistance == -1.0f) {
        return 0;
    }
    *outDistance = t;
    *outIndex = best;
    *outPriority = spheres[best].priority;
    *outJoint = spheres[best].joint;
    outOffset[0] = spheres[best].x;
    outOffset[1] = spheres[best].y;
    outOffset[2] = spheres[best].z;
    *outHit = bestHit;
    *outSecondPoint = bestSecondPoint;
    if (outCenter != NULL) {
        *outCenter = bestCenter;
    }
    return 1;
}
s32 actor_test_forward_sphere_attack(Actor *, Actor *, s32, f32, f32, s32);
s32 actor_find_hit_sphere_model(Actor *);

s32 actor_attack_first_sphere_model(s32 attacker, f32 reach, f32 attackRadius, void **outActor, s32 hitFlags,
                                    s32 model) {
    Actor *target;
    s32 i;
    s32 jointPlusOne;
    s32 modelIndex;

    *outActor = 0;
    for (i = 0; i < 25; i++) {
        target = &gActors[i];
        if ((target->interaction_state == 0) || (target->jointMatrices == 0) || (model != target->id)) continue;
        modelIndex = actor_find_hit_sphere_model(target);
        if (modelIndex != -1) {
            jointPlusOne = actor_test_forward_sphere_attack((Actor *)attacker, target,
                gActorHitSphereModels[modelIndex].sphereSet, reach, attackRadius, hitFlags);
            if (jointPlusOne != 0) {
                *outActor = target;
                return jointPlusOne;
            }
        }
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x80086C60-0x80086C90: the twelve
 * sphere lists actor_test_forward_sphere_attack and shot_intersect_joint_spheres index in step with gActorHitSphereCounts.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const ActorHitSphere *gActorHitSphereSets[] = {
    gFangyHitSpheres, gConkerHitSpheres, gWiseGuyHitSpheres, gTedizHitSpheres,
    gTedizVariant2HitSpheres, gShcSoldierVariantHitSpheres, gUgaBugaHitSpheres, gSurfPunkSunglassesHitSpheres,
    gConkerBlackOutfitHitSpheres, gActorHitSphereSet9, gZombieHitSpheres, gActorHitSphereSet11,
};

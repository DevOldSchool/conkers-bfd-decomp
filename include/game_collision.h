#ifndef CONKER_GAME_COLLISION_H
#define CONKER_GAME_COLLISION_H

#include "types.h"

/* Collision hit record shared by the game overlay (size 0x24).
 * Promoted from six identical source-local copies (collision_queries_and_triggers.c,
 * joint_angle_scorch_and_lighting.c, moving_ground_light_emitter.c and joint_strands_and_ground_tracks.c as Game71820Hit,
 * actor_script_commands.c as GameA28B0Transform, hay_covered_haybot_ground.c as GameE7DE0Hit) under
 * docs/decompilation-workflow.md, Shared type definitions.
 * Field evidence: docs/evidence/names/collision_surface_hit_names.md
 */
typedef struct CollisionSurfaceHit {
    f32 height;
    s16 points[9];
    s32 surfaceFlags;
    u8 flags;
    u8 active;
    u8 unk_1E[2];
    PlacedObject *placedObject;
} CollisionSurfaceHit;

/* What shot_cast_ray finds along a line. */
typedef struct ShotPath {
    void *actor;
    f32 dist;
    Vec3f hit;
    Vec3f normal;
    Vec3f point;
    Vec3f start;
    Vec3f end;              // not a point: the direction from start
    s16 surface[9];
    s16 joint;
    u8 priority;
    u8 type;
    s8 sphereIndex;
    u8 unk_5B;
    PlacedObject *placedObject;
    s32 surfaceFlags;
} ShotPath;

#endif

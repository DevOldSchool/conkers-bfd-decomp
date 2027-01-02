#ifndef CONKER_GAME_EFFECTS_H
#define CONKER_GAME_EFFECTS_H

/* Include types.h first. */
#include "game_collision.h"
#include "game_objects.h"

/*
 * Effect objects. effect_create(type, group, size, ...) allocates one: a base
 * structure that belongs to the code which draws and updates that kind of
 * effect, followed at once by the payload of the unit that asked for it. The
 * payload of `effect` is therefore `effect + 1`. The class table gEffectTypes
 * has one row per type, and the allocation sizes below come from the calls in
 * the units named with each structure.
 *
 * Members called unk_NN have no established purpose. The width of a single one
 * is what the ROM uses, except for a few bytes that no code was seen to touch;
 * nor was any seen to touch the unk_NN arrays.
 */

/* What effect_draw_lights needs to light an effect: a set of lights for each view. */
typedef struct EffectLights {
    s32 maxLights;
    u8 count;
    u8 unk_05[3];
    void *lights[4];        // from light_alloc_array(maxLights), one per view
    void *ambient;          // from light_alloc_ambient()
    s32 mask;
} EffectLights;

/* Types 0x23 and 0x5F, timed_effects.c. Runs a callback every frame and another when its timer ends. */
typedef struct TimedEffect {
    EffectLink link;
    u8 eventKey;            // compared with the key in events 0x0F and 0x10
    u8 flags;               // bit 0: count the timer down
    s16 timer;
    s8 expiredCallback;     // row of gTimedEffectExpiredCallbacks, -1 for none
    s8 tickCallback;        // row of gTimedEffectTickCallbacks, -1 for none
    s8 drawCallback;        // row of gTimedEffectDrawCallbacks, -1 for none
    u8 callbackSet;         // row of gTimedEffectFreeLaterCallbacks, gTimedEffectFreeCallbacks and gTimedEffectEventCallbacks
    void *buffers[4];       // one vertex buffer per view, for draw callbacks that call double_buffer_get
    u8 unk_24[4];
} TimedEffect;              // size 0x28

/* Payload of the TimedEffect with tickCallback 0x20: ground_vapor_create_near_camera makes it, ground_vapor_update reads it. */
typedef struct GroundVaporState {
    Vec3f position;         // where the particles start
    f32 counter;            // grows each update; past 1.0 particles are made
} GroundVaporState;           // size 0x10

/*
 * Type 0x27, ground_fire_sweep.c. A point that moves to a target; shots fly from
 * source to the ground under the path of the point. gGroundFireSweeps holds up to
 * eight of these, and scripts name one by its index plus 1.
 */
typedef struct SweepEffect {
    EffectLink link;
    u8 eventKey;              // the fifth argument of effect_create
    u8 unk_0D[3];
    Vec3f position;
    Vec3f target;
    Vec3f source;
    f32 speed;              // units per 1/60 s
    f32 startY;             // position.y at the start; nothing reads it
    struct Actor *targetActor;  // target follows this actor while it is not NULL
    s32 hitFlags;             // handed to bullet_create for each shot
    s32 overrunTimer;       // time left, in 1/60 s, after the point has passed an actor; 0 before
    u8 index;               // in gGroundFireSweeps; also 0 when all eight places were taken, and then the object is not in the table
    u8 unk_49;
    u16 soundHandle;        // from sound_start_dynamic, 0 for none
    f32 shotRemainder;      // shots due but not fired yet, a fraction between updates
    f32 flashRemainder;             // the same count for the calls of muzzle_flash_sprite_create at source
    CollisionSurfaceHit ground;    // under the last shot
    Vec3f *targetPosition;  // target follows this while targetActor is NULL
    s16 timer;              // time left, in 1/60 s; -0x63 for no limit
} SweepEffect;              // size 0x80

/* Types 0x22 and 0x4D, trail_effects.c. A trail of points that follows a position. */
typedef struct TrailEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    Vec3f position;
    s16 timer;
    u16 flags;              // bit 0: count the timer down
    s32 callbackSet;        // row of gTrailEffectFreeLaterCallbacks, gTrailEffectFreeCallbacks and gTrailEffectEventCallbacks
    s8 updateCallback3;     // row of gTrailEffectUpdateCallbacks3, -1 for none
    u8 capacity;            // points in the ring
    u8 unk_26[2];
    s32 groundMaterial;
    s8 count;
    s8 tail;                // the oldest point
    s8 head;                // the next free place
    u8 updateCallback;              // row of gTrailEffectUpdateCallbacks
    u8 updateCallback2;              // row of gTrailEffectUpdateCallbacks2
    u8 drawCallback;              // row of gTrailEffectDrawCallbacks
    u8 unk_32[2];
    EffectLights lights;
    Vec3f lightPosition;    // position passed to effect_draw_lights
    CollisionSurfaceHit ground;
    void *buffers[4];
    void *points;           // the ring, `capacity` entries, after the payload
    void *data;             // the payload, `effect + 1`
    u8 unk_9C[4];
} TrailEffect;              // size 0xA0

/* Argument of trail_effect_create and trail_effect_create_with_motion, copied into a TrailEffect from `position` on. */
typedef struct TrailEffectParams {
    Vec3f position;
    s16 timer;
    u16 flags;              // 0x40: effect type 0x4D instead of 0x22
    s32 callbackSet;
    s8 updateCallback3;     // row of gTrailEffectUpdateCallbacks3, -1 for none
    u8 capacity;
    u8 unk_16[2];
    s32 groundMaterial;
} TrailEffectParams;        // size 0x1C

/* One point of a trail that TrailMotion draws. */
typedef struct TrailMotionPoint {
    Vec3f position;
    f32 velocityY;
    u16 textureOffset;
    u8 unk_12[2];
} TrailMotionPoint;

/*
 * Payload of the trails that trail_effect_create_with_motion makes and trail_motion.c moves and draws. The caller's own data, if any,
 * follows at `motion + 1`. The callbacks receive the TrailEffect; 0 stands for none.
 */
typedef struct TrailMotion {
    f32 width;              // from the middle to each edge
    f32 velocityX;
    f32 velocityY;          // of a new point
    f32 velocityZ;
    f32 gravity;
    f32 unk_14;
    u8 flags;               // 0x40: fade out at the end
    u8 texture;             // row of gTrailMotionTextureIds
    u8 intensity;           // of the env colour
    u8 alpha;
    s16 fadeOutStart;       // once the timer is below this, alpha is at most timer * fadeOutRate
    s16 fadeOutRate;
    u8 update;              // row of gTrailMotionUpdateCallbacks
    u8 callback;            // row of gTrailMotionUpdateCallbacks2
    u8 endCallback;         // row of gTrailMotionEndCallbacks
    u8 hitCallback;         // row of gTrailMotionHitCallbacks
    u8 hitCallback3;        // row of gTrailMotionWaterHitCallbacks, used instead when ground.active is 3
    u8 unk_25;              // the ninth argument of trail_effect_create_with_motion; nothing reads it
    u8 unk_26[2];
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;         // row of gRenderModes
    s32 combineMode;        // row of gEffectCombineInputs
    s32 renderFlags2;
    s32 renderFlags3;
    s8 primMode;            // see effect_get_prim_color
    s8 envMode;             // see effect_get_env_color
    u8 unk_46[2];
} TrailMotion;              // size 0x48

/* Types 0x1B and 0x4A, quad_and_beam_effects.c. One textured quad that can fade out. */
typedef struct QuadEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 active;             // bit 0: update and draw
    s32 unk_14;
    s32 flags;              // bit 0: count the timer down
    s16 timer;
    u8 texture;
    u8 callbackSet;         // row of gQuadEffectFreeLaterCallbacks and gQuadEffectFreeCallbacks
    s32 frame;
    s32 frameSpeed;
    u8 alpha;
    u8 intensity;           // of the colour
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 unk_2E;
    u8 unk_2F;
    s32 unk_30;
    s32 unk_34;
    u8 viewMask;            // one bit per view
    u8 unk_39;
    s16 fadeTime;
    s16 fadeRate;
    u8 unk_3E[2];
    u8 vertices[0x40];
    u8 updateCallback;      // row of gQuadEffectUpdateCallbacks, 0 for none
    u8 expiredCallback;     // row of gQuadEffectExpiredCallbacks, 0 for none
    u8 unk_82[2];
    EffectLights lights;
    Vec3f unk_A4;           // where effect_draw_lights takes the light for
} QuadEffect;               // size 0xB0

/* Types 0x1C, 0x49 and 0x56, quad_and_beam_effects.c. A textured quad; its update and vertex callbacks decide what unk_40 and unk_4C mean. */
typedef struct BeamEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 active;             // bit 0: update and draw
    s32 unk_14;
    u8 texture;
    u8 callbackSet;         // row of gBeamEffectFreeLaterCallbacks and gBeamEffectFreeCallbacks
    u16 modes;
    s16 timer;
    u8 unk_1E;
    u8 unk_1F;
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f unk_40;
    Vec3f unk_4C;
    s32 flags;
    u8 alpha;
    u8 intensity;           // of the colour
    u8 unk_5E;
    u8 unk_5F;
    s16 *visibility;
    u8 viewMask;
    u8 unk_65[3];
    s32 unk_68;
    s16 fadeTime;
    s16 fadeRate;
    u8 updateCallback;      // row of gBeamEffectUpdateCallbacks, 0 for none
    u8 updateCallback2;     // row of gBeamEffectUpdateCallbacks2
    u8 expiredCallback;     // row of gBeamEffectExpiredCallbacks
    u8 vertexCallback;      // row of gBeamEffectVertexCallbacks
    u8 unk_74;
    u8 unk_75[3];
    CollisionSurfaceHit ground;
    EffectLights lights;
    u8 unk_BC[4];
    u8 templateVertices[0x40];
    void *vertexBuffers[4];
} BeamEffect;               // size 0x110

/* What the makers of a LightEffect are given. light_effect_create_with_light copies the six bytes to `settings`. */
typedef struct LightSettings {
    u8 flags;               // bit 0: count the timer down and end with it; bit 1: destroying the effect frees the light too
    s8 updateCallback;      // row of gLightEffectUpdateCallbacks, -1 for none
    s16 timer;              // in 1/60 s
    u8 callbackSet;         // row of gLightEffectEventCallbacks, gLightEffectFreeLaterCallbacks and gLightEffectFreeCallbacks
    u8 unk_05;
} LightSettings;

/*
 * Type 0x35, effects/light.c. Moves or changes a light of the level: light_effect_create makes the light too, light_effect_create_with_light
 * is given one. What follows the object depends on the callbacks.
 */
typedef struct LightEffect {
    EffectLink link;
    u8 eventKey;            // the fifth argument of effect_create
    u8 unk_0D;
    LightSettings settings;
    struct PointLight *light;
} LightEffect;              // size 0x18

/* The actor a light belongs to: payload of update row 10, and the start of others. */
typedef struct LightOwner {
    struct Actor *actor;
    u8 uniqueId;
    u8 eventCallback;              // row of gLightEffectActorEventCallbacks with callbackSet 0x15
} LightOwner;

/* Payload of update row 2, and of row 18 after its LightOwner: the range moves to targets picked at random. */
typedef struct LightFlicker {
    f32 middle;
    f32 low;
    f32 high;
    f32 target;
    f32 timer;
    f32 duration;
    f32 weight;
    f32 range;
} LightFlicker;

/* Types 0x19 and 0x48, model_effects.c. A model with its own motion. */
typedef struct ModelEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    f32 groundOffset;
    f32 bounce;
    f32 xzScale;
    f32 yScale;
    Vec3f rotation;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer;
    u16 modelIndex;         // of the model resource that model_effect_create_with_params loads
    u8 callbackSet;         // row of gModelEffectFreeLaterCallbacks, gModelEffectFreeCallbacks and gModelEffectEventCallbacks
    u8 unk_69[3];
    s16 *visibility;
    u8 alpha;
    u8 updateCallback;              // row of gModelEffectUpdateCallbacks
    u8 updateCallback2;              // row of gModelEffectUpdateCallbacks2
    u8 groundCallback;              // row of gModelEffectGroundCallbacks
    u8 secondListCallback;  // row of gModelEffectSecondListCallbacks
    u8 wallCallback;              // row of gModelEffectWallCallbacks
    u8 expiredCallback;              // row of gModelEffectExpiredCallbacks
    u8 impactCallback;      // row of gModelEffectImpactCallbacks
    u8 matrixCallback;              // row of gModelEffectMatrixCallbacks
    s8 drawCallback;              // row of gModelEffectDrawCallbacks, -1 for none
    u8 lightMode;
    u8 unk_7B;
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 unk_81;
    s16 fadeTime;
    s16 fadeRate;
    u8 unk_86[2];
    s32 soundHandle;
    void *resourceNode;
    u8 matrices[2][0x40];
    CollisionSurfaceHit ground;
    Vec3f origin;
    f32 speed;
    f32 inverseImpactSpeed;
    u8 collisionFlags;
    u8 impactPhase;
    s8 wallAngle;
    u8 unk_14B;
    EffectLights lights;
    u8 unk_16C[4];
} ModelEffect;              // size 0x170

/* Types 0x2B, 0x47 and 0x52, sprite_effects.c. A sprite with its own motion. */
typedef struct SpriteEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 geometrySet;
    s32 geometryClear;
    u16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha;
    u8 intensity;           // of the first colour
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 resizeTime;
    f32 resizeRate;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s16 *visibility;
    u8 primMode;
    u8 envMode;
    s8 updateCallback;              // row of gSpriteEffectUpdateCallbacks, -1 for none
    s8 expiredCallback;              // row of gSpriteEffectExpiredCallbacks, -1 for none
    s8 drawCallback;              // row of gSpriteEffectDrawCallbacks, -1 for none
    u8 callbackSet;         // row of gSpriteEffectFreeLaterCallbacks, gSpriteEffectFreeCallbacks and gSpriteEffectEventCallbacks
    u8 viewMask;
    u8 unk_77;
    s16 minSize;
    u8 unk_7A[2];
    f32 maxSize;
    CollisionSurfaceHit ground;
    u8 unk_A4[4];
} SpriteEffect;             // size 0xA8

/* Type 0x2E, actor_state_effect_create.c and actor_state_effect_update.c. Follows the water, movement and animation state of an actor. */
typedef struct ActorStateEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 unk_10;
    s32 unk_14;
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 id;                  // row of gActorStateEffectProfiles
    u8 unk_1E[2];
    Vec3f position;         // the actor's, as of the last update
    u8 state[5];
    u8 flags;
    u8 unk_32[2];
    CollisionSurfaceHit ground;    // what lies under the actor
} ActorStateEffect;         // size 0x58

/* Argument of mesh_effect_create, which copies it into the effect. */
typedef struct MeshEffectParams {
    u8 flags;               // 1: the effect ends when timer runs out, 2: only the views in viewMask draw it
    s8 updateCallback;      // row of gMeshEffectUpdateCallbacks, -1 for none
    s8 renderCallback;      // row of gMeshEffectDrawCallbacks, -1 for none
    u8 unk_03;
    s16 timer;
    u8 unk_06[2];
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    u8 unk_24;
    u8 unk_25;
    u8 unk_26[0xA];
    s32 unk_30;             // unk_30 and unk_34 tell asset_load_relocated which model to load
    s32 unk_34;
    u8 kind;                // row of gMeshEffectFreeLaterCallbacks and gMeshEffectFreeCallbacks
    u8 viewMask;            // one bit per view
    u8 unk_3A[2];
} MeshEffectParams;         // size 0x3C

/* The loaded model: its vertices, then its display list. */
typedef struct MeshModel {
    s32 displayList;        // address
    u8 unk_04[0x24];
    u8 vertices[1];
} MeshModel;

/*
 * Types 0x38 and 0x54, mesh_effects.c. A model with its own copies of the vertices, two per view. Those copies come
 * right after this structure, so the payload is `verticesSize` bytes behind `effect + 1`.
 */
typedef struct MeshEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    MeshEffectParams params;
    MeshModel *model;
    s32 verticesSize;
    s32 displayList;
    void *vertices[2][4];   // by gFrameBufferIndex and view
    u8 matrices[2][0x40];   // by gFrameBufferIndex
} MeshEffect;               // size 0xF8

/*
 * Mesh update 3 (lab_mesh_update_swing) and draw 6 (lab_mesh_build_matrix) share this payload.
 * The model stands at `position` and swings about the x and z axes.
 */
typedef struct MeshSwing {
    f32 phaseX, phaseZ;     // radians
    f32 speedX, speedZ;
    f32 amplitudeX, amplitudeZ;
    Vec3f position;
    f32 angleX, angleZ;     // set by lab_mesh_update_swing every frame
} MeshSwing;                // size 0x2C

/* Types 0x57 and 0x5D, screen_effects.c. A flat picture, placed relative to the centre of the view. */
typedef struct ScreenEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 unk_21;
    s16 timer;
    u16 flags;
    s16 fadeTime;
    s16 fadeRate;
    u8 eventCallback;              // row of gScreenEffectEventCallbacks; screen_effect_overlaps also looks for effects by it
    u8 env[4];              // this colour and prim: primMode and envMode pick which one is drawn as which
    u8 prim[4];
    u8 intensity;
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;         // row of gRenderModes
    s32 combineMode;        // row of gEffectCombineInputs
    s32 renderFlags2;
    s32 renderFlags3;
    s8 primMode;            // see effect_get_prim_color
    s8 envMode;             // see effect_get_env_color
    u8 unk_52[2];
    u8 view;
    u8 unk_55[3];
    f32 scaleS;
    f32 scaleT;
    f32 offsetS;
    f32 offsetT;
    u8 updateCallback;              // the low four bits: row of gScreenEffectUpdateCallbacks
    u8 unk_69[7];
} ScreenEffect;             // size 0x70

/*
 * What the makers of the effects above are given: each copies its packet into the effect, so a member
 * here is the member of the effect with the same name. docs/evidence/names/README.md lists the makers.
 */

/* Argument of sprite_effect_create_with_ground and sprite_effect_create, copied into a SpriteEffect from `geometrySet` on. */
typedef struct SpriteEffectParams {
    s32 geometrySet;
    s32 geometryClear;
    u16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha;
    u8 intensity;           // of the first colour
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 resizeTime;
    f32 resizeRate;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    u32 flags;
    s16 *visibility;
    u8 primMode;
    u8 envMode;
    s8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    u8 callbackSet;
    u8 viewMask;
    u8 unk_67;
    s16 minSize;
    u8 unk_6A[2];
    f32 maxSize;
} SpriteEffectParams;       // size 0x70

/* Argument of model_effect_create_with_params and model_effect_create, copied into a ModelEffect from `unk_10` on. */
typedef struct ModelEffectParams {
    f32 groundOffset;
    f32 bounce;
    f32 xzScale;
    f32 yScale;
    Vec3f rotation;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer;
    u16 modelIndex;         // of the model resource that model_effect_create_with_params loads
    u8 callbackSet;
    u8 unk_59[3];
    s16 *visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 secondListCallback;
    u8 wallCallback;
    u8 expiredCallback;
    u8 impactCallback;
    u8 matrixCallback;
    s8 drawCallback;
    u8 lightMode;
    u8 unk_6B;
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 unk_71;
    s16 fadeTime;
    s16 fadeRate;
    u8 unk_76[2];
    s32 soundHandle;
} ModelEffectParams;        // size 0x7C

/* Argument of beam_effect_create_with_colors, beam_effect_create, beam_effect_create_on_ground_with_lights and flare_beam_effect_create, copied into a BeamEffect from `texture` on. */
typedef struct BeamEffectParams {
    u8 texture;
    u8 callbackSet;
    u16 modes;
    s16 timer;
    u8 unk_06;
    u8 unk_07;
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f unk_28;
    Vec3f unk_34;
    s32 flags;
    u8 alpha;
    u8 intensity;           // of the colour
    u8 unk_46;
    u8 unk_47;
    s16 *visibility;
    u8 viewMask;
    u8 unk_4D[3];
    s32 groundMaterial;
    s16 fadeTime;
    s16 fadeRate;
} BeamEffectParams;         // size 0x58

/* Argument of quad_effect_create, quad_effect_create_on_triangle_with_lights and quad_effect_create_on_triangle, copied into a QuadEffect from `flags` on. */
typedef struct QuadEffectParams {
    s32 flags;
    s16 timer;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 alpha;
    u8 intensity;           // of the colour
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 unk_16;
    u8 unk_17;
    s32 unk_18;
    s32 unk_1C;
    u8 viewMask;            // one bit per view
    u8 unk_21;
    s16 fadeTime;
    s16 fadeRate;
    u8 unk_26[2];
} QuadEffectParams;         // size 0x28

/* Argument of screen_effect_create, copied into a ScreenEffect from `x` on. */
typedef struct ScreenEffectParams {
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 unk_11;
    s16 timer;
    u16 flags;
    s16 fadeTime;
    s16 fadeRate;
    u8 eventCallback;
    u8 env[4];
    u8 prim[4];
    u8 intensity;
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;         // row of gRenderModes
    s32 combineMode;        // row of gEffectCombineInputs
    s32 renderFlags2;
    s32 renderFlags3;
    s8 primMode;
    s8 envMode;
    u8 unk_42[2];
    u8 view;
    u8 unk_45[3];
    f32 scaleS;
    f32 scaleT;
    f32 offsetS;
    f32 offsetT;
} ScreenEffectParams;       // size 0x58

/* Second argument of trail_effect_create_with_motion, copied to the start of a TrailMotion. */
typedef struct TrailMotionParams {
    f32 width;              // from the middle to each edge
    Vec3f velocity;
    f32 gravity;
    f32 unk_14;
    u8 flags;               // 0x40: fade out at the end
    u8 texture;             // row of gTrailMotionTextureIds
    u8 intensity;           // of the env colour
    u8 alpha;
    s16 fadeOutStart;
    s16 fadeOutRate;
} TrailMotionParams;        // size 0x20

/* Twelfth argument of trail_effect_create_with_motion, copied into a TrailMotion from `renderFlags` on. */
typedef struct TrailRenderParams {
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;         // row of gRenderModes
    s32 combineMode;        // row of gEffectCombineInputs
    s32 renderFlags2;
    s32 renderFlags3;
    s8 primMode;            // see effect_get_prim_color
    s8 envMode;             // see effect_get_env_color
    u8 unk_1E[2];
} TrailRenderParams;        // size 0x20

/* First argument of liquid_trail_emit: the direction of the pieces, each angle `rand % (range + 1) + base`. */
typedef struct LiquidTrailAngles {
    s16 yawBase, yawRange;
    s16 pitchBase, pitchRange;
} LiquidTrailAngles;

/*
 * What the emitters of particle_spread_and_emission.c are given. Each pair of members gives a value for every particle:
 * `rand % (range + 1) + base`, or `rand * range + base` in model_effect_emit_from_surface.
 */

/* Argument of model_effect_emit. */
typedef struct RandomModelBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, spinRange;
} RandomModelBurst;         // size 0x3C

/* Argument of colored_trail_emit. */
typedef struct ColoredTrailEmission {
    s32 countBase, countRange;
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    s32 capacityBase, capacityRange;
    s16 lifeBase, lifeRange;
    u16 trailFlags;
    u8 motionFlags, primMode, envMode;
    u8 secondColorBase[4], secondColorRange[4], colorBase[4], colorRange[4];
    u8 intensityBase, intensityRange, renderMode, combineMode;
    u8 unk_59[3];
    s32 geometrySet, geometryClear;
    s16 fadeOutStart, fadeOutRate, widthDecayStart;
    u8 widthDecayPaused, unk_6B;
    f32 widthDecayFactor;
    s8 pointCallback, lengthCallback, unk_72, unk_73;
} ColoredTrailEmission;         // size 0x74

/* Second argument of liquid_trail_emit. */
typedef struct LiquidTrailEmission {
    Vec3f position;
    f32 widthBase, widthRange;
    f32 gravityBase, gravityRange;
    f32 speedBase, speedRange;
    s16 countBase, countRange;
    s16 capacityBase, capacityRange;
    s16 lifeBase, lifeRange;
    s16 alphaBase, alphaRange;
    u8 kind;
    u8 unk_35[3];
    f32 chance;
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} LiquidTrailEmission;         // size 0x44

/* Argument of model_effect_emit_from_surface. */
typedef struct SurfaceModelBurst {
    s32 countBase, countRange;
    Vec3f position;
    Vec3f normal;
    ParticleTriangle triangle;
    f32 spread;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, spinRange;
} SurfaceModelBurst;         // size 0x58

/* Argument of model_effect_emit_each. */
typedef struct ModelListBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange;
    s16 pitchBase, pitchRange;
    f32 speedBase, speedRange;
    f32 gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange;
    f32 spinRange, chance;
    u8 groundCallback;
} ModelListBurst;         // size 0x44

/* Argument of rumble_effect_create, copied into the type 0x3F effect of rumble_effects.c from `flags` on. */
typedef struct RumbleEffectParams {
    u8 flags;               // bit 0: count the timer down
    u8 unk_01;
    s16 timer;
    u8 strength;            // what rumble_start_level gets for each view of viewMask
    u8 viewMask;            // one bit per view
    s8 updateCallback;      // row of gRumbleEffectUpdateCallbacks, -1 for none
    u8 unk_07;
} RumbleEffectParams;   // size 8

/* How types 0x21, 0x2E, 0x30, 0x32 and 0x46 begin, as far as effect_control_active needs it. */
typedef struct UpdatedEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 flags;              // bit 0: update
} UpdatedEffect;
/* Type 0x24, actor_start_effects.c: attached_effect_create makes it and actor_attach_effect puts it in the list of the actor that `object`
 * follows, Actor.attachedEffects. */
typedef struct AttachedEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    void *object;           // an effect, or a PointLight for kind 0x18
    struct AttachedEffect *next;
    struct AttachedEffect *previous;
    s16 kind;               // row of gAttachedEffectKinds
    u8 unk_1E[2];
} AttachedEffect;           // size 0x20

/* Two phases control X and Z offsets. vector_damp scales velocity by damping. */
typedef struct SpriteSway {
    u8 phase[2];
    u8 phaseStep[2];
    f32 amplitude[2];
    f32 damping;
} SpriteSway;

/* How many payloads begin: the actor that the effect belongs to. */
typedef struct EffectOwner {
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 unk_05[3];
} EffectOwner;

/* effects/holtenrope.c: holten_rope_create makes it. */
typedef struct HoltenRopePoint {
    f32 x;
    f32 y;
    f32 z;
    Vec3f velocity;
} HoltenRopePoint;

typedef struct HoltenRopeLink {
    struct Actor *target;
    u8 id;
} HoltenRopeLink;

typedef struct HoltenRopeEffect {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    s16 timer;
    u8 primaryState[0xC];
    u8 secondaryState[0xC];
    s8 primaryCallback;
    s8 secondaryCallback;
    u8 renderCallback;
    u8 pad2F;
    f32 width;
    s8 updateCallback;
    u8 pad35[3];
    f32 radius;
    f32 gain;
    f32 stiffness;
    u8 lifecycleCallback;            // row of gHoltenRopeEventCallbacks and gHoltenRopeFreeCallbacks
    u8 pad45[3];
    HoltenRopePoint points[10];
    f32 doubledRadiusSquared;
    s32 scaledRadius;
    u8 vertexBuffers[0x10];
    HoltenRopeLink link;
} HoltenRopeEffect;

/* scatter_effect.c: scatter_effect_create makes it and copies its argument to the first 0x28 bytes of `scatter`. Its tick calls
 * emitCallback for random points of a circle, or of the trigger zone `owner`. */
typedef struct ScatterState {
    u8 flags;               // 1: emits, 2: in the zone, 4: only while `node` is in view, 8: no floor test
    u8 pad1[3];
    struct Zone *owner;
    f32 rate;
    f32 randomRate;
    f32 x, y, z;
    f32 lowerY;
    f32 radius;
    u8 eventMode;           // 1 forwards events to scatter_set_enabled_by_key
    s8 testCallback;
    s8 emitCallback;        // row of gScatterEffectEmitCallbacks
    u8 pad27;
    f32 accumulator;
    f32 groundY;
    u8 triangleBytes[0x14];  // nine s16 triangle coordinates and alignment
    s32 groundObject;
    u8 groundFlags;
    u8 groundActive;
    u8 pad4A[2];
    s32 groundPlacedObject;
    void *node;
    f32 area;
} ScatterState;

typedef struct ScatterEffect {
    TimedEffect timed;
    ScatterState scatter;
} ScatterEffect;            // size 0x80

typedef struct FlareBeamState {
    f32 nearWidth;
    f32 nearHeight;
    f32 farWidth;
    f32 farHeight;
    f32 nearOffset;
    f32 farOffset;
    f32 nearTint;
    f32 farTint;
    f32 falloff;
    s32 x[4];
    s32 y[4];
    struct FlareNode *flareNode;
    f32 size;
    u16 packedDepth[4];
    u8 alpha[4];
    u8 callbackSet;         // row of gFlareBeamEventCallbacks, gFlareBeamFreeLaterCallbacks and gFlareBeamFreeCallbacks
    s8 visibleCallback;             // row of gFlareBeamVisibleCallbacks, -1 for none
} FlareBeamState;

/* flare_beams.c: flare_beam_effect_create makes it from a BeamEffect. */
typedef struct FlareBeamEffect {
    BeamEffect beam;
    FlareBeamState flare;
    u8 unk_16C[4];
} FlareBeamEffect;          // size 0x170

/* What dinosaur_ground_effect and actor_create_ground_impact make through beam_effect_create_on_ground: a beam that grows until its timer has
 * come down to `duration`. */
typedef struct BeamSprayTail {
    s16 duration;
    f32 scale;
} BeamSprayTail;

typedef struct BeamSprayEffect {
    BeamEffect beam;
    Vec3f unk_110[2];       // written by beam_effect_set_ground_axes
    BeamSprayTail tail;
} BeamSprayEffect;          // size 0x130

/* Type 0x28, effects/blood.c: blood_drip_create(params, payload size, ...). Drips from a joint of an actor. */
typedef struct BloodDripEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 unk_10[2];          // by gFrameBufferIndex
    u8 actorKey;            // the actor's unique_id
    u8 unk_19[3];
    struct Actor *actor;
    u8 joint;
    u8 unk_21[3];
    Vec3f offset;           // from the joint
    f32 radius;
    f32 rate;
    s16 timer;
    u8 flags;
    u8 emitter;
    s8 updateCallback;
    u8 callbackSet;
    u8 unk_3E[2];
    Vec3f previous;         // the position of the last update
    f32 inverseDiameter;
    f32 accumulator;
    u8 unk_54[4];
} BloodDripEffect;          // size 0x58

/* Type 0x2A, effects/blood.c: blood_trail_create(params, payload size). Leaves particles behind a point that the caller moves. */
typedef struct BloodTrailEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    f32 *x;
    f32 *y;
    f32 *z;
    f32 radius;
    f32 rate;
    s16 lifetime;
    u8 flags;
    u8 emitter;             // row of gBloodTrailEmitCallbacks
    u8 callbackSet;
    s8 callback;            // row of gBloodTrailUpdateCallbacks, -1 for none
    u8 unk_2A[2];
    Vec3f previous;         // the point of the last update
    f32 inverseDiameter;
    f32 accumulator;
} BloodTrailEffect;         // size 0x40

/* Type 0x29, effects/blood.c: blood_spray_create(params, payload size). Sprays between two points that hang on a joint of an actor. */
typedef struct BloodSprayEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    s32 flags;
    s32 unk_14;
    u8 actorKey;            // the actor's unique_id
    u8 unk_19[3];
    struct Actor *actor;
    u8 joint;
    u8 unk_21[3];
    Vec3f offsets[2];       // of the two points, from the joint
    u8 cycleFlags;
    u8 unk_3D;
    s16 onTime;
    s16 offTime;
    s16 timer;
    u16 sound;
    s8 cycleCallback;              // row of gBloodSprayUpdateCallbacks, -1 for none
    s8 shapeCallback;              // row of gBloodSprayEmitCallbacks, -1 for none
    s8 scaleCallback;              // row of gBloodSprayPowerCallbacks, -1 for none
    u8 unk_49[3];
    f32 rate;
    u8 callbackSet;
    s8 updateCallback;      // row of gBloodSprayActiveCallbacks, -1 for none
    u8 unk_52[2];
    s16 cycleTimer;
    u8 unk_56[2];
    Vec3f points[2];        // of the last update
    f32 accumulator;
    f32 power;             // what the callback of scaleCallback returned
    f32 sampleAge;
    u8 unk_7C[4];
} BloodSprayEffect;         // size 0x80

/* Types 0x36, 0x4C and 0x5B, model_animation_effects.c: animated_model_effect_create allocates it. An animated model. */
typedef struct AnimatedModelEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    u8 flags;               // bit 0: count the timer down; 0x20: fade out at the end
    s8 updateCallback;      // row of gAnimatedModelEffectUpdateCallbacks, -1 for none
    s8 updateCallback2;     // row of gAnimatedModelEffectUpdateCallbacks2, -1 for none
    s8 preCallback;
    s8 postCallback;
    u8 unk_15;
    s16 timer;
    s32 modelId;            // attached_model_create loads it, shared_model_release releases it
    s32 animationSet;
    s32 state;
    s32 geometrySet;
    s32 geometryClear;
    s32 presetIndex;
    u8 unk_30[3];
    u8 combine;
    s32 modeBits1;
    s32 modeBits2;
    s8 primColorMode;
    s8 envColorMode;
    u8 unk_3E[2];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha2;
    u8 unk_48;
    u8 unk_49[3];
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 attachmentMode;
    u8 unk_52[2];
    Vec3f position;
    void *visibility;
    s16 fadeTime;           // once the timer is below this, alpha is at most timer * fadeRate
    s16 fadeRate;
    struct AttachedModel *model;
    void *displayLists;
    u8 partCount;
    u8 unk_71[3];
    void *vertices;
    void *unk_78;           // attached_model_create fills it in
    f32 matrices[2][16];    // by gFrameBufferIndex
    EffectLights lights;
    u8 unk_11C[4];
} AnimatedModelEffect;      // size 0x120

/* Type 0x61, drawn by flat_quad_effect_draw and updated by flat_quad_effect_update. A textured quad. No code that makes one is known. */
typedef struct FlatQuadEffect {
    EffectLink link;
    u8 unk_0C;
    u8 unk_0D[3];
    u8 texture;             // row of gTextureSources
    u8 flags;               // bit 0: count the timer down
    u8 animationFlags;
    u8 unk_13;
    s16 timer;
    u8 unk_16[2];
    s32 frame;
    s32 frameSpeed;
    u8 colorA[4];
    u8 colorB[4];
    u8 colorScale;
    u8 primMode;            // see effect_get_prim_color
    u8 envMode;             // see effect_get_env_color
    u8 renderMode;          // row of gRenderModes
    u8 combineMode;
    u8 unk_2D[3];
    s32 geometrySet;
    s32 geometryClear;
    s8 updateCallback;      // row of gFlatQuadUpdateCallbacks, -1 for none
    s8 expiredCallback;     // row of gFlatQuadExpiryCallbacks, -1 for none
    u8 unk_3A[0x16];
    u8 vertices[0x40];
} FlatQuadEffect;           // read up to 0x90

/* Type 0x21, joint_emitter_presets.c: joint_emitter_create allocates it. Emits particles from the joints of an actor. */
typedef struct JointEmitterEffect {
    EffectLink link;
    u8 eventKey;              // the fifth argument of effect_create
    u8 unk_0D[3];
    s32 flags;              // bit 0: update
    s32 unk_14;
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 unk_1D;
    s16 timer;
    u8 timerFlags;          // bit 0: count the timer down
    s8 callback;            // -1 for none
    u8 table;               // which emitters run; joint_emitter_set_table changes it
    u8 unk_23;
    f32 spawnAccumulator;
    s32 activeCount;
    u8 mode;
    u8 emitterMode;
    u8 unk_2E[2];
    void *scaleLink;
    f32 scale;
    Vec3f position;
    u8 unk_44[4];
    u8 slots[0x960];        // 100 slots, see JointEmitterSlot of joint_emitter_presets.c
    u8 unk_9A8[0x44];
} JointEmitterEffect;       // size 0x9EC

struct ParticleListEffect;

/* Type 0x3D, particle_lists.c: listed_particle_create allocates it. A particle that follows a joint of an actor, in the list of a ParticleListEffect. */
typedef struct ListedParticleEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 unk_15[3];
    Vec3f offset;           // from the joint
    u8 joint;
    u8 unk_25;
    s16 timer;
    u8 flags;
    s8 updateCallback;
    s8 endCallback;         // row of gListedParticleEndCallbacks, -1 for none
    u8 unk_2B;
    BeamEffect *effect;     // the quad that is drawn; ends with this
    struct ParticleListEffect *list;
    Vec3f position;
    struct ListedParticleEffect *next;
    struct ListedParticleEffect *prev;
} ListedParticleEffect;     // size 0x48

/* Type 0x3E, particle_lists.c: particle_list_create allocates it. Emits particles on an actor and holds the list of them. */
typedef struct ParticleListEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    struct Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 unk_15;
    s16 timer;
    u8 flags;               // bit 0: count the timer down; bit 1: the actor is drawn
    s8 updateCallback;      // row of gParticleListUpdateCallbacks, -1 for none
    s8 shownCallback;       // row of gParticleListShownCallbacks, when bit 1 of flags is set
    s8 hiddenCallback;      // row of gParticleListHiddenCallbacks, when it is cleared
    s8 expiredCallback;     // row of gParticleListExpiredCallbacks, -1 for none
    u8 callbackSet;         // row of gParticleListFreeCallbacks and gParticleListEventCallbacks
    u8 unk_1E[2];
    s16 count;
    u8 unk_22[2];
    ListedParticleEffect *head;
    ListedParticleEffect *tail;
    u8 unk_2C[4];
} ParticleListEffect;       // size 0x30

/*
 * What a class's event callback (func(effect, event, code)) receives. Codes 0,
 * 4, 0x1A and 0x2A carry an object and, in unk_04, its key: with code 0 the
 * object is going away and most effects that belong to it end. Code 0x49 carries
 * the same, except that cutscene_handle_control_event sends it with no event at all. Code 0x2D
 * carries two objects that trade places, with their keys in unk_08 and unk_09.
 * Other codes may use another layout.
 */
typedef struct EffectEvent {
    union {
        void *object;
        struct Actor *actor;
        s32 address;        // the object, compared as a number
        u8 key;             // callbackSet of the lights meant, codes 0x17, 0x18, 0x1C, 0x1F and 0x22 of a LightEffect
    } subject;
    union {
        void *object;
        struct Actor *actor;
        s32 address;
        u8 key;
    } unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0A[2];
} EffectEvent;

/* Emitter data of src/game/effects/liquids/body_drips.c: gBodyDripEmitters holds four emitters, each with a table of joint-relative
 * points, and gBodyDripShapes the two delay shapes. The data is in src/game/data/game_data_8008FA70.c. */
typedef struct BodyDripSize {
    f32 width;
    f32 height;
} BodyDripSize;

typedef struct BodyDripShape {
    s16 lifeBase;
    s16 lifeRange;
    BodyDripSize baseSize;
    BodyDripSize amplitude;
} BodyDripShape;

typedef struct BodyDripPoint {
    f32 offset[3];
    u8 joint;
    u8 unk_D[3];
} BodyDripPoint;

typedef struct BodyDripEmitter {
    u8 shape;
    u8 unk_1[3];
    s32 count;
    const BodyDripPoint *points;
    f32 rate;
    s32 limit;
    s16 lifeBase;
    s16 lifeRange;
} BodyDripEmitter;

/* joint_emitter_update reads gJointEmitterProfiles for rows of emitter pointers
 * and animation groups. Each emitter has points and a particle definition. See
 * src/game/data/game_data_8008D690.c. */
typedef struct JointParticleDefinition {
    f32 widthEnd;
    f32 widthStart;
    f32 heightPivot;
    f32 heightStart;
    f32 heightEnd;
    f32 maxFrameSpeed;
    f32 minFrameSpeed;
    Vec3f gravityDragShrink;
    s16 fadeThreshold;
    s16 alphaPerTick;
    f32 endpointBlend;
    f32 swing;
    s16 releaseLifeMin;
    s16 releaseLifeRange;
    u8 updateCallback;
    u8 updateCallback2;
    u8 vertexCallback;
    u8 releaseCallbacks[4];
    u8 setupCallback;
} JointParticleDefinition;

typedef struct JointEmitterPoint {
    Vec3f offset;
    s16 bone;
    u8 unk_E[2];  // not read
} JointEmitterPoint;

typedef struct JointEmitterConfig {
    JointParticleDefinition *def;
    s32 slotCount;
    JointEmitterPoint *points;
    f32 rate;
    s32 activeLimit;
    s16 holdMin;
    s16 holdRange;
    u8 shape;
    u8 mode;
    u8 unk_1A[2];  // not read
    f32 radius;
    f32 height;
    f32 offsetY;
    Vec3f local;
    u8 bone;
} JointEmitterConfig;

typedef struct JointEmitterAnimationGroup {
    s16 count;
    u8 unk_2[2];  // not read
    u8 *animationIds;
} JointEmitterAnimationGroup;

/* Each profile points to six representation rows. Each row has
 * groupCount + 2 entries. The animation groups select the first columns. */
typedef struct JointEmitterProfile {
    JointEmitterConfig **rows;
    s16 groupCount;
    s16 unk_6;  // not read
    JointEmitterAnimationGroup *animationGroups;
} JointEmitterProfile;

/* lives_display_create copies gLivesDigitTextures and selects values[digit] for each displayed digit. */
typedef struct LivesDigitTextures {
    s32 values[10];
} LivesDigitTextures;

/* bubble_emitter_create_for_zone copies rate and randomRate to the descriptor.
 * The rest of this 0x34-byte preset goes to the payload read by
 * scatter_effect_emit_smoke_source and bubble_emitter_update. */
typedef struct BubbleZoneEmitterPreset {
    f32 rate;
    f32 randomRate;
    s16 lifeBase;       // duration of the timed effect that emits the particles
    s16 lifeRange;      // random part of that duration
    f32 rateBase;
    f32 rateRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 rotationBase;
    f32 rotationRange;
    f32 speed;
    f32 damping;
    u8 alphaBase;
    u8 alphaRange;
    u8 color[3];
    u8 pad31[3];        // zero, copied but not read
} BubbleZoneEmitterPreset;

/* What a bounce does; the last argument of the gSpriteEffectLandingCallbacks callbacks. */
typedef struct SpriteLandingParams {
    u8 flags;
    s8 callback;            // row of gSpriteEffectLandingCallbacks, -1 for none
    u8 unk_02[2];
    f32 speed;              // factor for the velocity after it
} SpriteLandingParams;

/* Update slots 0x1C and 0x1D damp velocity before the landing check.
 * stuffing_sprite_create uses 0x1D for horizontal damping with a bounce. */
typedef struct SpriteFallPayload {
    f32 damping;
    u8 unk_04[4];
    SpriteLandingParams landing;
} SpriteFallPayload;

/* Two bytes copied as a halfword. gSideFlashHiddenParts gives a hiddenParts bit per side.
 * flares_draw reads one byte per kind from gFlareSizeRows, gFlareSpriteCounts and gFlareDistanceFactors. */
typedef union { u16 word; u8 bytes[2]; } EffectBytePair;

/* actor_death_model_25_burst copies gModel25DeathPieceModels and reads ids[i] for each of the seven pieces. */
typedef struct Model25DeathPieces {
    s32 ids[7];
} Model25DeathPieces;

/* Each gCharacterFireSettings entry takes 0x50 bytes. The constructor copies
 * the selected record to offset 0x34 of the effect in character_fire. */
typedef struct CharacterFireSettings {
    f32 rate;           // character_fire_update: counter += (rate + random * rateRange) * gFrameTimeStep
    f32 rateRange;
    f32 burst;          // character_fire_burst: counter = burst + burstRange * random
    f32 burstRange;
    f32 width;          // width + widthRange times a random fraction, likewise for height
    f32 height;
    f32 widthRange;
    f32 heightRange;
    u8 alpha;           // fourth argument of rising_beam_create: alpha + random % (alphaRange + 1)
    u8 alphaRange;
    s16 duration;       // duration + random % (durationRange + 1)
    s16 durationRange;
    u8 unk_26[2];        // zero, copied but not read
    s32 limit;          // character_fire_emit spawns while the effect's count is below it
    f32 velocityScale;  // release velocity per unit of displacement
    f32 acceleration;
    f32 accelerationRange;
    f32 retention;
    s16 fadeTime;       // the beam starts fading below this time
    s16 fadeRate;       // alpha per remaining tick
    s16 minLife;
    s16 lifeRange;
    s32 pointSet;          // index into gEmissionPointSets, gEmissionPointCounts and gEmissionPointAssetIds
    u8 flags;           // bit 0 picks upright attachment and movement after release
    u8 unk_49[3];        // zero, copied but not read
    f32 tipBlend;       // eighth argument of rising_beam_create
} CharacterFireSettings;

typedef struct CharacterFirePacket {
    f32 accumulator;
    CharacterFireSettings record;
    struct LightEffect *light;
    s8 updateCallback;  // row of gCharacterFireUpdateCallbacks, -1 for none
    s8 expiredCallback;
    u8 eventCallback;
    u8 unk_5B;
} CharacterFirePacket;

/* Types 5 and 0x42, moving_effect_create(params, kind, payload size, end callback, ...): a small moving picture. */
typedef struct MovingEffect {
    EffectLink link;
    u8 unk_0C[4];
    struct TextureSource *source;
    s32 unk_14;             // with flag 0x100 the draw function reads a row of gRenderModes (low half) and the argument of render_set_combine_mode (high half); update callbacks use it their own way, see moving_effect_fade_after_delay
    s32 unk_18;
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz;
    s16 unk_2A;             // an update callback's own
    u8 fx, fz, fy;
    s8 callback;
    s16 vy, gravity;
    s16 scaleX, scaleY;
    s16 lifetime;
    s8 fade;
    u8 unk_3B;
    u8 red, green, blue;
    u8 alpha;
    u8 env0, env1, env2;
    u8 unk_43;
    u16 flags;
    u8 unk_46[2];
    s8 endCallback;
    u8 unk_49[7];
} MovingEffect;   // size 0x50

/* Argument of moving_effect_create, copied into a MovingEffect from `source` on. */
typedef struct MovingEffectParams {
    struct TextureSource *source;
    s32 unk_04;
    s32 unk_08;
    s16 frame, step;
    s16 x, y, z;
    s16 vx, vz;
    s16 unk_1A;             // an update callback's own
    u8 fx, fz, fy;
    s8 callback;
    s16 vy, gravity;
    s16 scaleX, scaleY;
    s16 lifetime;
    s8 fade;
    u8 unk_2B;
    u8 red, green, blue;
    u8 alpha;
    u8 env0, env1, env2;
    u8 unk_33;
    u16 flags;
    u8 unk_36[2];
} MovingEffectParams; // size 0x38

/* What character_fire_create_from_settings makes: the list effect with its settings. */
typedef struct CharacterFireEffect {
    ParticleListEffect list;
    CharacterFirePacket packet;
    u8 unk_8C[4];
} CharacterFireEffect;      // size 0x90

/* actor_start_impact_fire appends this for multiplayer fires that deal damage.
 * character_fire_apply_damage calls actor_take_hit once per elapsed period. */
typedef struct CharacterFireDamage {
    s32 period;
    s32 elapsed;
    struct Actor *source;
} CharacterFireDamage;

/* joint_emitter_send_event copies gJointEmitterEventKind to the stack
 * and passes its value as a list of length 1 to effect_send_event. */
typedef struct JointEmitterEventKind {
    s32 value;
} JointEmitterEventKind;

/* gFlameEmitterTemplates: an emitter template of zone_create_flame_emitter (zone_effect_setup), 0x38 bytes; the level object's word 0x18 picks one. */
typedef struct FlameEmitterTemplate {
    f32 density;
    f32 scaleRanges[4];
    s16 timerRange[2];
    f32 accelerationRange[2];
    f32 sizeRates[4];
    u8 groundAndAlpha[3];
    u8 hasSound;
    u8 useVisibility;
    u8 unk_35[3];
} FlameEmitterTemplate;

/* Each splash kind selects a trail burst, a drop burst and a ripple.
 * A negative index disables that part of the splash. */
typedef struct SurfaceSplashSelection {
    s8 trailRange, trailStyle, dropRange, dropStyle, ripple;
} SurfaceSplashSelection;

typedef struct SurfaceSplashRange {
    f32 radius;
    s16 base;
    u16 range;
} SurfaceSplashRange;

typedef struct SurfaceSplashRipple {
    f32 scale;
    s16 duration;
    u8 pad6[2];
    f32 magnitude;
} SurfaceSplashRipple;

typedef struct {
    u8 alphaBase, alphaRange;
    s16 pitchBase;
    u16 pitchRange;
    u8 pad06[2];
    f32 speedBase, speedRange;
    s32 fadeBase, fadeRange;
    s16 lifeBase;
    u16 lifeRange;
    f32 sizeBase, sizeRange, growthBase, growthRange, chance;
} SurfaceSplashTrailStyle;

typedef struct SurfaceSplashDropStyle {
    u8 unk_00[4];       // 00 0A 00 19 in every row of gSurfaceSplashDropStyles; no code reads it. It may be two s16, 10 and 25.
    s16 angle;
    u16 angleRange;
    f32 speed;
    f32 speedRange;
    s16 life;
    u16 lifeRange;
    u8 alpha;
    u8 alphaRange;
    u8 pad16[2];
    f32 size;
    f32 sizeRange;
    f32 rate;
    f32 rateRange;
    f32 probability;
} SurfaceSplashDropStyle;

/* rising_beam_scatter_create copies the selected settings after ScatterEffect.
 * scatter_emit_rising_beam samples the two beam phases from this copy. */
typedef struct RisingBeamScatterSettings {
    f32 width;
    f32 height;
    f32 widthRange;
    f32 heightRange;
    s16 life;
    s16 lifeRange;
    s16 secondLife;
    s16 secondLifeRange;
    s16 alpha;
    s16 alphaRange;
    s16 fadeTime;
    s16 fadeRate;
    f32 acceleration;
    f32 accelerationRange;
    u8 flags;
} RisingBeamScatterSettings;

typedef struct RisingBeamScatterPreset {
    f32 rate, randomRate;
    u8 red, green, blue, callbackSet, lightPreset;
    u8 unk_D[3];
    const RisingBeamScatterSettings *settings;
} RisingBeamScatterPreset;

/* The reader of each table in game_data_8008F980.c determines the type.
 * scatter_effect_update tests the result from gScatterEffectTestCallbacks.
 * zone_dispatch_scatter passes the zone and index to gZoneScatterCallbacks.
 * ground_points_run_callback passes the point and four parameters to gGroundPointCallbacks. */
struct ScatterEffect;
struct ScatterZone;
typedef s32 (*ScatterTestCallback)(struct ScatterEffect *);
typedef void (*ZoneScatterCallback)(struct ScatterZone *, s32);
typedef void (*Game1D6570LandCallback)(f32 *, s32, s32, u8, s32);

/* character_fire_event passes the fire, event and code to the selected
 * gCharacterFireEventCallbacks entry when that entry is non-null. */
struct CharacterFireEffect;
typedef void (*CharacterFireEventCallback)(struct CharacterFireEffect *, void *, u8);

typedef struct ScatterQuadTextures {
    s16 values[3];
} ScatterQuadTextures;

/* gRotatingLightPresets holds angular velocities and a range scale.
 * event_command_effect sends one row to rotating_lights_event as event 0x32. */
typedef struct RotatingLightPreset {
    Vec3f angularVelocity;
    f32 rangeScale;
} RotatingLightPreset;

/* One row of gActorGroundEffectHandlers, ground_effects_and_render_helpers.c: an effect that the selector callback of an actor's model (gActorGroundEffectSelectors) can ask
 * for. actor_start_effect_handler makes a timed object for it (timer_callback_object_create) and attaches it to the actor with id 0x1A;
 * actor_start_ground_effect then calls handler(actor, its own second argument, the object's timer) for every such object. */
typedef struct ActorEffectHandler {
    void (*handler)();      // no parameter list: actor_start_ground_effect calls it with three arguments in its loop and with four directly
    s32 timer;              // what actor_start_effect_handler sets the object's timer to; when not positive, actor_start_ground_effect makes no object and calls handler(actor, its second argument, 0, effect index) at once
} ActorEffectHandler;

/* The payload of the models that explosion_emit_debris throws; explosion_debris_expire frees the linked effect. */
typedef struct ExplosionDebrisState {
    f32 settleVelocity;
    void *trail;
    u8 spawnFlames;
    u8 useExpiry;
    s16 flameLifeBase;
    s16 flameLifeRange;
} ExplosionDebrisState;

/* The payload of the picture that cutscene_create_track_ring stands up: where its owner keeps the values. */
typedef struct TrackRingValues {
    Vec3f *position;
    f32 *yaw;               // degrees
    f32 *halfWidth;
    f32 *halfHeight;
    f32 *alpha;             // 0 to 255
} TrackRingValues;

/* The bursts of twin_jets_create_timed (twin_jets_zone_lights_and_million_display) and twin_jets_create (projectile_trails_and_twin_jets): a timed effect that lists two
 * flickering beams and two flares, and what each of those keeps. */
typedef struct TwinJetState {
    void *owner;
    u8 id;
    u8 unk_5[3];
    BeamEffect *sparks[2];
    FlareBeamEffect *glows[2];
} TwinJetState;

typedef struct JetSparkState {
    void *owner;
    u8 id;
    u8 index;
    u8 unk_6[2];
    f32 widthBase;
    f32 heightBase;
    f32 widthRange;
    f32 shortHeightRange;
    f32 targetWidth;
    f32 targetHeight;
    f32 longHeightRange;
    f32 widthTimer;
    f32 heightTimer;
    f32 alphaBase;
    f32 alphaRange;
    f32 targetAlpha;
    f32 alphaTimer;
    f32 alpha;
    f32 widthScale;
    f32 lengthScale;
    f32 targetWidthScale;
    f32 targetLengthScale;
    TimedEffect *object;    // the one that lists this, 0 for none
    f32 ownerScale;
    u8 flags;                // bit 0 enables the spark ribbon
    u8 unk_59[3];
} JetSparkState;

typedef struct TwinJetGlowState {
    s16 textureTimer;
    u8 unk_2[2];
    f32 targetSize;
    TimedEffect *object;    // the one that lists this, 0 for none
    u8 index;
    u8 unk_D[3];
    void *owner;
    u8 id;
    u8 unk_15[3];
} TwinJetGlowState;

/* muzzle_flash_create stores two endpoints relative to a joint or attachment. */
typedef struct MuzzleFlashLink {
    EffectOwner owner;
    s32 matrixOffset;
    s16 part;               // -1 for a joint of the actor itself
    s32 joint;
    u8 flags;               // 1: the points are valid
    Vec3f points[2];
} MuzzleFlashLink;

/* rising_beam_create adds any caller storage after this motion record. */
typedef struct RisingBeamMotion {
    f32 values[14];
    Vec3f velocity;
    Vec3f parameters;  // vertical acceleration, per-tick retention and tip blend
} RisingBeamMotion;

/* The payload of the text effects that caption_create makes. */
typedef struct CaptionTextCursor {
    u8 captionId;
    u8 unk_1[7];
    u8 flags;
    u8 unk_9[3];
    s32 lineStart;            // the string that caption_copy_line copies from
    u8 *cursor;
    u8 lineLength;
    u8 page;
    u8 unk_16[2];
    u8 *buffers[2];
    void *state;
    s8 drawIndex;
    u8 eventIndex;
    u8 unk_26[2];
} CaptionTextCursor;

/* The first argument of pipe_stream_create. */
typedef struct PipeStreamParams {
    Vec3f direction;
    f32 gravity;
    u8 phaseRange;
    u8 unk_11[3];
    f32 scaleBase;
    f32 scaleRange;
    u8 flags;
    u8 unk_1D[3];
    f32 pointRate;
    u8 intensity;
    u8 unk_25;
    s16 alpha;
    f32 widthRate;
    f32 halfWidth;
    u8 textureStepBase;
    u8 textureStepRange;
    u8 tailFadeCount;
    u8 tailFadeStep;
    u8 headFadeCount;
    u8 headFadeStep;
    s16 pointLife;
    u8 childPreset;
    u8 unk_39[3];
    f32 childRate;
} PipeStreamParams;

/* The record of a playing sound that its callback gets: the position it is heard from, and the arguments that
 * sound_start_dynamic was given for the callback. */
typedef struct SoundSource {
    u16 unk_00;
    s16 x;
    s16 y;
    s16 z;
    u8 unk_08[4];
    s32 value;              // valueC in SoundArrayRecord of init_EB00, the same record
    s32 flags;
    u8 unk_14[4];
    void *owner;
    u32 key;                // may be an actor
    s16 cents;
    u8 unk_22[2];
    u16 handle;             // of the sound itself, sound_stop stops it
} SoundSource;

typedef struct ParticleSprite {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s16 velocityY;
    u8 imageAndColor[5];
    u8 alpha;
    u8 environmentRgb[3];
    u8 kind;
    u8 active;
    u8 yFraction;
    s8 velocityXHigh;
    u8 velocityXLow;
    s8 velocityZHigh;
    u8 velocityZLow;
    u8 xFraction;
    u8 zFraction;
    u8 sizeHigh;            // sizeHigh and sizeLow: two bytes that each callback uses its own way
    u8 sizeLow;
    s8 unk_2E;
    u8 unk_2F;
    struct TriggerVolume *link;
} ParticleSprite;

/* What follows the TimedEffect that holds the ropes of `actor`, some of them to `other`: reins_create makes it. */
typedef struct ReinsController {
    struct Actor *actor;
    u8 actorKey;            // the unique_id of actor
    struct Actor *rider;
    u8 riderKey;
    u8 state;               // from reins_get_state
    void *effects[3];       // the ropes
    void *line;
} ReinsController;           // size 0x20

/* An end of a rope: a point of an actor. */
typedef struct ReinAnchor {
    struct Actor *actor;
    u8 actorKey;
    u8 joint;
    u8 unk_6[2];
    Vec3f offset;
} ReinAnchor;

/* The payload of a rope between two anchors, on one actor or two, from HoltenRopeEffect.link on. */
typedef struct ReinRopeLink {
    ReinAnchor first;
    ReinAnchor second;
    TimedEffect *owner;     // a ReinsController follows it
    u8 slot;              // the rope's place in ReinsController.effects
    u8 unk_2D[3];
} ReinRopeLink;

typedef struct Game1944C0AnimatedEffect {
    u8 pad0[0x10];
    u8 *data;
    s16 frame;
    s16 step;
    s16 x;
    s16 y;
    s16 z;
    u8 pad1E[4];
    s8 fade;
    u8 alpha;
    u8 callback;            // row of gAnimatedEffectUpdateCallbacks
    u8 unk_25;
} Game1944C0AnimatedEffect;

typedef struct ParticleSpriteEmitter {
    u8 type;                // this and the next 0xB bytes are an EffectLink
    u8 owner;               // EffectLink.group: 0 or 1
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D;
    s16 x;
    s16 y;
    s16 z;
    s16 scaleX;
    s16 scaleY;
    s16 scaleTargetX;
    s16 scaleTargetY;
    s16 angle;
    u16 spread;
    u16 timer;
    u16 flags;
    u8 data[0x25];          // mostly byte arguments of particle_emitter_create; 0x18 the first timer, 0x1B an actor index or 0xFF, 0x1E the time left
    u8 pad49[3];
} ParticleSpriteEmitter;

/* Object type 0x5E, a picture on the screen: tiled_image_effect_create makes it. */
typedef struct TiledImageEffect {
    EffectLink link;
    u8 unk_0C[4];
    void *image;
    void *palette;
    union {                 // what callback keeps for itself
        s32 words[3];
        struct {            // row 7: moves from start to end while timer runs down
            s16 endX, endY;
            s32 duration;
            s16 startX, startY;
        } slide;
    } own;
    s16 timer;              // time left; 0: no limit
    s16 frame;              // in 1/256 of a frame
    s16 frameSpeed;
    u8 unk_2A[2];
    f32 x;
    f32 y;
    s16 sOffset;
    s16 rightEdgeOffset;
    s16 scaleX;
    s16 scaleY;
    u16 imageWidth;
    u16 imageHeight;
    s8 callback;            // row of gAnimatedEffectUpdateCallbacks, 0 for none
    u8 frameCount;
    u8 red, green, blue, alpha;
    u8 mode, material, blend, flags;
} TiledImageEffect;

/* A beam scales its direction vector. A pendulum light scales the object angles. */
typedef struct SwingAttachment {
    f32 offset;
    f32 scale;
    PlacedObject *object;
    Vec3f position;
} SwingAttachment;

/* What follows the TimedEffect that projectile_start_flamethrower_timer makes. */
typedef struct FlamethrowerTimerParams {
    EffectOwner owner;
    s32 animations[2];      // animationId of the actor while the effect lasts
} FlamethrowerTimerParams;

/* Type 0x32, flat_quad_and_actor_velocity.c: actor_velocity_effect_create allocates it, attached to its actor as kind 0x16. Measures how the actor moves. */
typedef struct ActorVelocityEffect {
    EffectLink link;
    u8 unk_C[4];
    s32 unk_10;
    s32 unk_14;
    Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 flags;               // bit 0: count the timer down
    s16 timer;
    Vec3f position;         // the actor's
    Vec3f previous;         // position before the last update
    Vec3f backwards;        // (previous - position) per second
    s32 unk_44;
    s32 unk_48;
} ActorVelocityEffect;

/* The payload of the beam that lightning_beam_create makes from one actor to another, and the parts that go with it. */
typedef struct LightningBoltHandle {
    u8 unk_0[0x60];
    void *attachment;
} LightningBoltHandle;

typedef struct LightningSparksPayload {
    void *parent;
    f32 accumulator;
} LightningSparksPayload;

typedef struct LightningSparksEmitter {
    u8 unk_0[0x28];
    LightningSparksPayload payload;
} LightningSparksEmitter;

typedef struct LightningBeamLink {
    Actor *actor;
    u8 actorKey;
    u8 unk_5[3];
    Actor *target;
    u8 targetKey;
    u8 slot;
    u8 unk_E[2];
    f32 widthPhase;
    f32 alphaPhase;
    u8 flags;
    LightningBoltHandle *parts[2];
    LightningSparksEmitter *sparks;
    s32 flare;
    LightEffect *light;
    Vec3f direction;
    f32 distance;
    f32 inverse;
} LightningBeamLink;

/* The payload of the glow at the end of the beam that beam_effect_create_for_actor makes; `parent` is that beam. */
typedef struct ActorBeamTriangle {
    s16 data[9];
} ActorBeamTriangle;

typedef struct ActorBeamSurfaceState {
    u8 flags;               // bit 0: draw it
    u8 unk_1;
    ActorBeamTriangle hit;      // the triangle that the beam ends on
    BeamEffect *parent;
} ActorBeamSurfaceState;

/* The payload of the timed effect that actor_create_underside_beam makes: a beam and a light that stay on an actor. */
typedef struct UndersideBeamState {
    struct Actor *owner;
    u8 id;                  // the unique_id of owner
    BeamEffect *effect;     // a JetSparkState follows it
    LightEffect *light;
} UndersideBeamState;

/* Payload of an effect of type 0x3F: explosion_rumble_create copies it behind the effect, rumble_effect_update_distance reads it. */
typedef struct RumbleDistance {
    Vec3f position;
    f32 fullDistance;       // full strength up to this distance
    f32 falloffDistance;    // nothing from fullDistance + falloffDistance on
    f32 falloffPerUnit;     // strength lost per unit of distance in between
    u8 view;                // view whose position is compared
    u8 unk_19[3];
} RumbleDistance;   // size 0x1C

/* Argument of ground_sprite_emitter_create. */
typedef struct GroundSpriteEmitterParams {
    Vec3f *source;         // where the sprites are, with bit 1 of flags
    f32 unk_4;
    Actor *actor;       // gives the position without that bit; its speed is always read
    u8 targetId;
    u8 unk_D[3];
    f32 rate;
    s16 capacity;           // sprites
    s16 timer;
    u8 flags;
} GroundSpriteEmitterParams;

/* Payload of a screen effect with update row 13 of gScreenEffectUpdateCallbacks.
 * cutscene_marker_update creates these particles and cutscene_marker_particle_update moves them. */
typedef struct CutsceneMarkerParticleMotion {
    f32 velocityX, velocityY;
    f32 accelerationY;
    f32 bounceY;
} CutsceneMarkerParticleMotion;          // size 0x10

/* animated_model_build_payload_matrix reads this transform immediately after the animated effect. */
typedef struct AnimatedModelTransform {
    Vec3f angles;
    f32 scale;              // of the first and third axis
    f32 scaleY;
} AnimatedModelTransform;

/*
 * What upright_sprite_create copies behind the link header of a type 0xE effect, one
 * upright textured sprite; upright_sprite_draw draws it and upright_sprite_update steps it.
 */
typedef struct UprightSpritePacket {
    Vtx vertices[2][4];     // by gFrameBufferIndex
    s32 unk_80;
    s16 unk_84;
    s16 unk_86;
    s16 frame;              // 1/256 of a frame, -1 at the end
    s16 frameSpeed;
    s16 x, y, z;
    s16 halfWidth, halfHeight;
    s16 unk_96;
    u16 flags;
    s16 unk_9A;
    s16 unk_9C;             // two angles, of which the high byte is used
    s16 unk_9E;
    u8 texture;             // row of gEffectTextureSources
    u8 unk_A1;
    s8 callback;            // row of gMovingEffectUpdateCallbacks, -1 for none
    s8 unk_A3;
    u8 alpha;
    u8 unk_A5[3];
} UprightSpritePacket;   // size 0xA8

/* Type 0xE: what upright_sprite_create makes of the packet. */
typedef struct DripSpriteEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    UprightSpritePacket packet;
} DripSpriteEffect;         // size 0xB8

/* How a spark ends: once the timer is below a limit, colour and alpha are timer * rate and the size changes by sizeRate
 * for each 1/60 s. */
typedef struct SparkFadeLimits {
    s16 colorLimit, colorRate;
    s16 alphaLimit, alphaRate;
    s16 sizeLimit, sizeRate;
} SparkFadeLimits;

typedef struct CharacterFlamethrowerListNode {
    struct CharacterFlamethrowerListNode *next;
    struct CharacterFlamethrowerListNode *previous;
} CharacterFlamethrowerListNode;

/* texture_scroll_create makes a panel in the list at gTextureScrollTail.
 * placed_object_scroll_with_cog_speed keeps one in unk_7C. */
typedef struct CharacterFlamethrowerPanel {
    CharacterFlamethrowerListNode links;
    s16 identity;
    s16 width;
    s16 height;
    u16 position[2];
    u8 control12;
    u8 control13;
    u8 active;
    u8 pad15[3];
    struct CharacterFlamethrowerBinding *bindings;
    s16 first[5];
    s16 second[5];
    u8 unk_30[5];
    u8 unk_35[5];
    u8 unk_3A[2];
} CharacterFlamethrowerPanel;

/* Payload of a FlareBeamEffect with update row 2 of gBeamEffectUpdateCallbacks, flare_beam_update_on_joint, that flare_beam_create_on_joint makes: both ends follow a joint of an actor. */
typedef struct JointFlareAttachment {
    f32 startOffset[3];
    f32 endOffset[3];
    struct Actor *target;
    u8 jointIndex;
    u8 actorKey;
    s8 visibilityTest;
    u8 unk_1F;
} JointFlareAttachment;

/* Bank-01 model header: seven relocated offset/size regions, data follows. */
typedef struct ModelStreamHeader {
    void *vertices;
    u32 vertexSize;
    Gfx **displayLists;
    u32 displayListSize;
    s32 joints;
    u32 jointSize;
    ModelTexture *textures;
    u32 textureSize;
    s32 normals;
    u32 normalSize;
    Gfx **altDisplayLists;
    u32 altDisplayListSize;
    s32 data_address;
    u32 length;
} ModelStreamHeader;

#endif

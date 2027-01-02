#ifndef CONKER_GAME_OBJECTS_H
#define CONKER_GAME_OBJECTS_H

#include "types.h"
#include "main_sched.h"

/*
 * Objects behind shared globals (docs/decompilation-workflow.md, ruling of 2026-12-23) and argument blocks that several
 * units fill for one function, one structure each. Sizes and members come from the allocations, clears, loads and stores
 * of the matched code. globals.h includes this header.
 * New shared structures go here and not into types.h: src/main/init_34E0.c sees types.h, and IDO moves that
 * unit's static storage when the number of types in view changes.
 */

/* One ping-pong texture animation of dino_arena_texture_swings.c, gTextureSwings points to ten of them. */
typedef struct TextureSwing {
    u8  table;          // 0 or 1, index into gDinoArenaTextureTables
    u8  pad01;
    s8  dir;            // 1 or -1
    u8  pad03;
    s16 pos;            // 0 to 0x4FF; the high byte is the frame
    s16 speed;
    s16 target;         // speed to reach
} TextureSwing;

/* One respawn point, gRespawnPoints points to gRespawnPointCount of them. */
typedef struct SpawnPoint {
    s16 x;
    s16 y;
    s16 z;
    u8  pitch;          // 1/256 turns, goes to Actor.pitch
    u8  heading;        // 1/256 turns
    f32 cameraX;        // first position of the actor's camera
    f32 cameraY;
    f32 cameraZ;
    u8  unk_14;
    s8  unk_15;
    /* 0x16 */ s8  alternateSpawn;  // another point to use instead, -1 or 0 for none
    u8  pad17;
} SpawnPoint;

/* Bounding box of one trigger volume of gZones, gZoneBounds points to one per volume. */
typedef struct VolumeBounds {
    u64 mask[3];        // one bit per volume that overlaps this one
    u8  count;          // bits set in mask; zone_check_actor remembers the volume with the lowest count
    u8  pad19;
    s16 minX;
    s16 maxX;
    s16 minY;
    s16 maxY;
    s16 minZ;
    s16 maxZ;
} VolumeBounds;

/* One of the 40 samples of a wave surface, gWaveSurfaceSamples holds one list per surface. */
typedef struct WaveSurfaceSample {
    f32 acceleration;
    f32 velocity;
    f32 height;         // in 1/16 units
} WaveSurfaceSample;

/* One loaded resource of the two sets at gModelMorphCache, freed when the timer runs out. */
typedef struct BlendResource {
    s32 resource;       // address of the vertex positions, 0 when free
    u8  timer;
} BlendResource;

/* One light with a lens flare, gFlares is the start of the list. */
typedef struct FlareNode {
    f32 position[3];
    f32 screenX;
    f32 screenY;
    f32 direction[3];
    f32 threshold;      // compared with the cosine to the view position when flag 4 is set
    struct FlareNode *next;
    s16 level;          // current brightness
    u16 encodedDepth;   // depth buffer value at screenX, screenY
    u16 depth;
    u8  flags;          // 1 is the level's own light, 2 also fades gWhiteOverlayAlpha, 4 has a direction
    u8  kind;           // index into gFlareSizeRows, gFlareSpriteCounts and gFlareDistanceFactors
    u8  intensity;
    u8  unk_31[3];
} FlareNode;

/*
 * Flight and wing settings of one model at gCreatureFlockModels; gCreatureFlockPresets holds 11 of them, gCreatureFlockUpPresets
 * three more for the upward wing model.
 * The meaning of 0x18 to 0x28 depends on the function that moves the model's wings.
 */
typedef struct FlyerPreset {
    u8  maxSpeed;
    u8  minSpeed;
    u8  turnTime;       // ticks to the next turn, after a random turn
    u8  turnDelay;      // the same, after a turn toward or away from home
    f32 rollLimit;
    f32 pitchLimit;
    f32 unk_0C;
    f32 yawStepLimit;
    f32 unk_14;
    f32 unk_18;         // angle (creature_flock_flap_vertices), wing angle (creature_flock_flap_two_pairs), first step (creature_flock_sway_vertices)
    f32 unk_1C;         // step of the angle at 0x24 (creature_flock_flap_two_pairs), second step (creature_flock_sway_vertices)
    f32 unk_20;         // the up and down models swap only within this wing angle (creature_flock_update_member), first angle (creature_flock_sway_vertices)
    f32 unk_24;         // velocity (creature_flock_flap_vertices), angle (creature_flock_flap_two_pairs), second angle (creature_flock_sway_vertices)
    f32 amplitude;      // largest wing angle, the upper limit in creature_flock_flap_vertices; largest vertex x in creature_flock_sway_vertices
    f32 minAngle;       // lower limit in creature_flock_flap_vertices
    f32 radius;
    f32 secondRadius;
} FlyerPreset;

/* Callbacks of one kind of placed object, gPlacedObjectBehaviors holds them. */
typedef struct PlacedObjectBehavior {
    void (*update)(PlacedObject *);
    void (*contact)(PlacedObject *, Actor *);
    s32 contactForAllActors; // goes to PlacedObject.contactForAllActors
} PlacedObjectBehavior;

/* One target color per vertex index for level_colors_blend_groups. */
typedef struct ColorRgb {
    u8  red;
    u8  green;
    u8  blue;
} ColorRgb;
typedef struct LevelColorGroup {
    ColorRgb *colors;   // NULL ends the list
    u16 *indices;       // vertex of each color
    s32 count;
} LevelColorGroup;

/*
 * Start of a loaded level or object model. In the scene's list the pointers are offsets until level_load_model adds the
 * address; colorGroups stays an offset, gLevelColorGroups holds the relocated list.
 * The header is five pairs of offset and size in bytes, bit 31 of the last size ends it.
 */
typedef struct LevelModel {
    Gfx *commands;
    s32 commandsSize;
    s32 unk_08;         // also an address, goes to PlacedObject.unk_9C
    s32 unk_0C;         // size of the data at unk_08
    s32 *materials;     // surface flags per triangle, 8 bytes in for model 0
    s32 materialsSize;
    s32 unk_18;
    s32 unk_1C;
    LevelColorGroup *colorGroups;
    s32 colorGroupsSize;
    Vtx vertices[1];    // up to commands
} LevelModel;

/* The scene's model list, gLevelModels points to it. */
typedef struct LevelModelEntry {
    LevelModel *model;
    s32 size;  // in bytes, 0 for an empty entry
} LevelModelEntry;

/* One upright sprite on the ground, gGroundSprites points to gGroundSpriteCount of them sorted by x or z. */
typedef struct GroundSprite {
    s16 x;
    s16 y;
    s16 z;
    u8  type;           // slot in the lower four bits, shade in bits 5 and 6
    u8  phase;          // index into gGroundSpritePhases
    u8  texture;        // index into gGroundSpriteTextureInfo
    u8  pad09;
    u8  variant;        // second index into gGroundSpriteVariantChoices
    u8  touched;        // 0, or 0x22 and then 0x21 once something came near; shows the frame in gGroundSpriteTouchedFrames
    s8  width;          // half the width, divided by 4
    s8  height;         // divided by 4
} GroundSprite;

/* A ground sprite texture, gGroundSpriteTextureInfo holds them. */
typedef struct GroundSpriteTexture {
    u8  flags;
    u8  frames;         // code also reads it by its own address, 0x80095CE1, as gGroundSpriteTextureInfo[0].frames
    u16 frameSize;      // in bytes
    s16 width;          // half the width of the sprite
    s16 height;         // negative when the sprite hangs down
    u8  textureWidth;
    u8  unk_09;         // 5 for two textures, otherwise 0
} GroundSpriteTexture;

/* Source of the texture in one of the 15 slots at gGroundSpriteTextures; gGroundSpriteFrameAddresses points to
 * the unpacked frames. */
typedef struct GroundSpriteResource {
    void *source;       // ROM address, NULL when the slot is not used
    s32 size;
    s32 buffer;         // compressed copy waiting for ground_sprites_unpack_textures to unpack it, otherwise 0
    u8  active;         // drawn in this frame
    u8  pad0D[3];
} GroundSpriteResource;

/* How one kind of ground sprite is placed and moved, gGroundSpriteMethods holds them. */
typedef struct GroundSpriteCreator {
    s32 (*create)(s32, s32, s32, s32, s32, s16 **);
    s32 (*update)(GroundSprite *, Vtx *, s32 *, u8 *);  // sets position, frame and alpha; nonzero skips the sprite
    s32 unk_08;
} GroundSpriteCreator;

/* Creator and its first argument for one variant, gGroundSpriteVariantChoices holds eight per row. */
typedef struct GroundSpriteChoice {
    s16 creator;        // index into gGroundSpriteMethods
    s16 value;          // number of sprites; row of gGroundSpritePatterns (ground_sprites_place_pattern); sound distance (ground_sprite_place_with_sound)
} GroundSpriteChoice;

/* Placement of an ActorAttachment on its joint; attachment_set_placement allocates it. */
typedef struct AttachmentPlacement {
    f32 x;
    f32 y;
    f32 z;
    /* 0xC */ f32 angleX;  // degrees
    /* 0x10 */ f32 angleY;
    /* 0x14 */ f32 angleZ;
} AttachmentPlacement;

/* Skinned model of an ActorAttachment, 0x3F8 bytes; attached_model_create allocates it. */
typedef struct AttachedModel {
    AnimationPlayback animation;
    f32 *parentMatrix[2];  // one per frame, in both arrays
    f32 (*matrices[2])[4][4];
    /* 0x3F0 */ s32 joints;  // jointCount entries of 16 bytes
    u8  jointCount;
    /* 0x3F5 */ u8  animationSet;  // entry of bank 0A with the animations of this model
    /* 0x3F6 */ u8  matricesReady;  // set once the matrices are filled in
    u8  pad3F7;
} AttachedModel;

/* Model attached to a joint of an actor, list gActorAttachments; 0x5C bytes, attachment_create allocates it. */
typedef struct ActorAttachment {
    u8  actorId;  // unique_id of the actor
    u8  type;
    u8  joint;
    u8  opacity;
    u8  flags;
    /* 0x5 */ u8  matrixReady;  // set by attachment_update_all, the node is not drawn before
    u8  id;
    u8  callback;  // index into gAttachmentCallbacks, 0 for none
    u8  ownsVertices;
    u8  loaded;
    u16 animations[3];  // the node goes when the actor plays none of these
    u8  pad10[0x3];
    u8  hiddenParts;  // one bit per display list
    u8  partCount;
    u8  unk_15;
    u8  unk_16;
    /* 0x17 */ s8  animationSet;  // entry of bank 0A with the animations of this model, -1 for a rigid model
    u16 textures[2];  // on segments 6 and 7, 0 for none
    u16 lifetime;  // 0xFFFF for no limit
    u16 parentId;  // attachment this one hangs on, 0 for the actor itself
    u16 parentJoint;
    /* 0x22 */ s16 angleZ;  // 65536 per turn
    Gfx **displayLists;
    void *vertices[2];  // one buffer per frame
    void *unk_30;
    f32 (*matrices)[4][4];  // one per frame
    s32 unk_38;  // unk_38 and unk_3C belong to the callback
    s32 unk_3C;
    f32 scale;
    AttachmentPlacement *placement;
    AttachedModel *model;
    f32 (*reflections[2])[4][4];  // one per frame
    struct ActorAttachment *next;
    struct ActorAttachment *previous;
} ActorAttachment;

/* Callback of an attachment type; a non-zero result removes the node. */
typedef s32 (*AttachmentCallback)(ActorAttachment *, Actor *);

/* One command for a view; camera_push_command queues it, camera_process_commands runs it. */
typedef struct ViewCommand {
    s32 type;
    union {
        void *pointer;
        s32 index;
        Zone *point;
        CameraPacket *packet;
        f32 *value;
    } data;
} ViewCommand;

/* One 20-entry command ring per view, gViewCommandQueues; cameras_init_level allocates them. */
typedef struct ViewCommandQueue {
    ViewCommand commands[20];
    u8  padA0[0x8];
    s32 readIndex;
    s32 writeIndex;
} ViewCommandQueue;

/* Lists gAmbientLightZones (kind 15) and gDirectionalLightZones (kind 24) of level points that set a colour. */
typedef struct LevelPointLink {
    struct LevelPointLink *next;
    Zone *point;
} LevelPointLink;

/* Box around a point that acts on the player; list gTriggerVolumes, 0x20 bytes, trigger_volume_create_following makes it. */
typedef struct TriggerVolume {
    struct TriggerVolume *next;
    s16 timer;  // -1 for no limit
    s16 x;
    s16 y;
    s16 z;
    u8  test;  // index into gTriggerVolumeTests
    u8  action;  // index into gTriggerVolumeActions
    u8  delay;
    u8  pad0F;
    s16 depth;
    s16 width;
    s16 height;
    u8  yaw;
    u8  pad17;
    s16 *source;  // position to follow, for trigger_volume_test_following
    s16 *sourceSize;
} TriggerVolume;

/* Text box to show; bank entries hold it, and callers of text_box_create fill their own. */
typedef struct TextDescriptor {
    u32 flags;
    union {
        s32 index;  // in the bank
        u8 *string;
    } text;
    u8  count;  // strings in text, 0xBD ends each one but the last
    u8  actorIndex;
    u8  unk_0A;
    u8  pad0B;
    Vec3f position;
    f32 *x;  // percent of the view, used instead of position when flags has 0x8000
    f32 *y;  // the same, counted from the bottom
    /* 0x20 */ f32 *anglePercent;  // gives the box an angle from 55 to 125 degrees
    s16 unk_24;
    /* 0x26 */ u16 countdownStart;  // units of 1/30 s; start of a countdown while a string is complete; nothing tests it, the box waits for a button or flag 0x100
    u8  rgb[3];
    u8  unk_2B;
    void (*callback)(struct TextDescriptor *, s32, s32);
} TextDescriptor;

/* One expression of a model. */
typedef struct ModelExpression {
    u8 blinkCode[2];
    u8 morph;               // to Actor.morph
    u8 morphDuration;
    u8 actionSelector;
    u8 unk_05;
    u16 actionParameterRaw;
    u8 texture[2];          // 0 for the model's own
} ModelExpression;

/* Type 0x51: the box that text_box_create makes for a TextDescriptor. */
typedef struct TextBoxEffect {
    EffectLink link;
    u8 eventKey;
    u8 textSource;
    u8 drawEnabled;
    u8 initialStyleFlags;
    TextDescriptor *config;
    u8 blockButtonAdvance;
    u8 state;               // 0 when done
    s16 countdownStart;
    s16 fadeTicks;
    u8 alpha;
    u8 bubbleAlpha[3];
    u8 bubbleFadeIndex;
    u8 initialised;
    s8 messageIndex;        // current string, counts up to config->count
    u8 unk_21[3];
    u8 *text;
    f32 scale;
    f32 scaleRate;
    f32 textHalfWidth;
    f32 textHalfHeight;
    f32 width;
    f32 height;
    f32 outX;
    f32 outY;
    f32 drawX;
    f32 drawY;
    f32 screenX;
    f32 screenY;
    f32 angle;
    f32 x;
    f32 y;
    f32 baseX;
    f32 baseY;
    f32 yaw;
    f32 thoughtDotX;
} TextBoxEffect;            // size 0x74

typedef void (*TextCallback)(TextDescriptor *, s32, s32);

/* Entry of the text banks gTextBoxPrimaryBank and gTextBoxSecondaryBank. */
typedef struct TextBankEntry {
    union {
        TextDescriptor *descriptor;
        u8 *string;
    } data;
    u32 pad04;
} TextBankEntry;

/* Vertex distortion of one object, gVertexEffects; vertex_effect_create allocates it. */
typedef struct VertexEffect {
    u8  objectId;
    u8  flags;
    u8  shared;  // an earlier effect uses the same object
    u8  pad03;
    /* 0x4 */ f32 inverseRadiusSq;  // of radius / 100, used for vertexAmplitudes only (flags & 4); 0 when radius is 0, the wave is then flat
    /* 0x8 */ f32 amplitude;  // of the wave, before the distance is applied
    u16 radius;
    s16 x;
    s16 y;
    s16 z;
    /* 0x14 */ u16 phase;  // 12 bits
    /* 0x16 */ s8  phaseSpeed;  // added to phase on each call
    /* 0x17 */ s8  phaseStep;  // per 100 units of distance, 256 per turn, gives vertexPhases (phase itself has 4096 per turn)
    /* 0x18 */ u8  colorWave[6];  // base and range of red, green and blue
    u8  pad1E[2];
    /* 0x20 */ f32 *vertexAmplitudes;  // one per vertex, height of its wave: multiplied by the sine and added to y; only with flags & 4
    /* 0x24 */ u8  *vertexPhases;  // one per vertex, 256 per turn; phase / 16 is subtracted from it
    /* 0x28 */ u8  *vertexDirections;  // one per vertex, 256 per turn; tilts the normal
} VertexEffect;

/* Loaded model resource, one node per active index in gModelResourceAssetIndices.
 * The list runs from gModelResourcesHead to gModelResourcesTail. */
typedef struct ModelResourceNode {
    void *resource;
    struct ModelResourceNode *next;
    struct ModelResourceNode *prev;
    u16 index;
    u8  keepLoaded;  // keep the resource without users
} ModelResourceNode;

/* Space for one glyph, one byte per pixel. gGlyphBitmaps needs the typedef: IDO records u8 (*x[])[224] as a 224-byte symbol. */
typedef u8 GlyphBitmap[224];

/*
 * Current values of one track of a loaded path set. gCutsceneTrackStates holds one array per set; cutscene_update_paths fills in the
 * position from the points at gCutscenePaths and the rest from the keys. The kind in GameTrackChannel and the commands of
 * the track decide what the later members drive.
 */
typedef struct GameTrackState {
    f32 x;
    f32 y;
    f32 z;
    f32 unk_C;   // vertical angle of a camera, x angle of a prop or actor, in degrees; x of a text box in percent
    f32 yaw;     // degrees; y of a text box in percent
    f32 unk_14;  // third angle of a camera, prop or actor; anglePercent of a text box
    f32 unk_18;  // unk_18 to unk_20: scales of a prop in percent, -9999 for none; an actor uses the first two; unk_18 is also the range of a light
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;  // red of a light
    f32 unk_28;  // green of a light
    f32 unk_2C;  // blue of a light
    f32 unk_30;
    f32 unk_34;  // alpha of an actor or prop; limited to -20 to 40 for a camera
    f32 height;  // added to y
    f32 unk_3C;
    f32 unk_40;
} GameTrackState;

/* What one track of a path set drives; gCutsceneTrackChannels holds one array per set. */
typedef struct GameTrackChannel {
    u16 kind;  // 0 none of these, 1 camera, 2 actor, 3 prop, 4 light, 5 see cutscene_apply_tracks, 6 and 7 move the whole set, see cutscene_transform_paths
    u8  index;  // actor or prop number; kind 1 looks at: 0 nothing, 1 a track, 2 an actor, 3 a prop; kind 6: 0 an actor, 1 a prop
    s8  target;  // number of that track, actor or prop
    s16 offsetY;  // kind 1: added to the y of the target
    u8  pad06[2];
} GameTrackChannel;

/*
 * A run of consecutive vertices that one matrix transforms. model_build_vertex_batches builds the array of a model at gModelVertexBatches,
 * sorted by vertices, with gModelVertexBatchCounts entries.
 */
typedef struct ModelVertexBatch {
    Vtx *vertices;
    s32 count;
    u32 matrix;  // index of the model matrix
} ModelVertexBatch;

/* One of the three text boxes a path set can open at gCutsceneTextSlots. */
typedef struct TextSlot {
    s16 owner;  // number of the track that opened it plus 1, 0 when free
    u8  pad02[2];
    TextDescriptor descriptor;
    void *box;  // returned by text_box_create
} TextSlot;

/* A text with the sound codes to play with it, from asset section 0x1A. */
typedef struct TextResource {
    u8  *text;
    u32 pad04;
    u16 *codes;
    u32 codeBytes;
} TextResource;

/* target_points_load fills gTargetPoints with gTargetPointCount level targets.
 * actor_look_select_target skips flagged entries. */
typedef struct TargetPoint {
    s16 x;
    s16 y;
    s16 z;
    u16 flags;  // not used as a target when set, 2 = removed
    u32 radiusSquared;
    s16 unk_0C;
    s16 maxX;  // x plus and minus the radius
    s16 minX;
    s16 unk_12;
} TargetPoint;

/* Upright cylinder in a level zone, tested by actor_keep_in_zone_set. */
typedef struct ZonePillar {
    s16 x;
    s16 z;
    s16 y;
    s16 height;
    u16 radius;  // 0x8000: actors are kept outside, otherwise inside
} ZonePillar;

/* The zones of a level at gZoneSets; an entry without pillars ends the list. */
typedef struct ZoneSet {
    ZonePillar *pillars;  // an offset from the list until zones_load_pillars adds its address
    u16 count;
    u16 id;
} ZoneSet;

/*
 * Saved multiplayer settings; gMatchSettings points to the ten records in the save block at gMatchSettingsBlock. gMatchRules[rules].unk4
 * gives the record of each set of rules; several can share one.
 */
typedef struct MatchSettings {
    u8 unk_00;
    /* 0x1 */ s8 lives;  // at least 1; with a time limit every player gets 99 instead
    /* 0x2 */ s8 timeLimit;  // minutes; below 3 for none
    /* 0x3 */ u8 botLevel;  // 0 to 4, column of the bot tables from gBotPlayerCostScales
    /* 0x4 */ u8 showRadar;  // the round map of the actors near each player, radar_draw
    u8 unk_05;  // the meaning of unk_05 and unk_06 depends on the mode, see match_options_load
    u8 unk_06;
    u8 pad07;
    u8 unk_08;
    /* 0x9 */ u8 scoreLimit;  // without teams, the match ends when one player has this many kills; 0 for none
} MatchSettings;

/* One racer on the track of a race; race_entries_create allocates the array at gRaceEntries: gRaceEntryCount racers, then gRaceExtraEntryCount spare entries. */
typedef struct RaceEntry {
    /* 0x0 */ f32 trackSide;  // position across the track, 0 at the path node and 1 at its linked node; can lie outside that while state is 0
    /* 0x4 */ f32 targetTrackSide;  // value trackSide moves towards
    f32 phase;  // position between nodes[1] and nodes[2], 0 to 1
    f32 directionX;
    f32 directionZ;
    f32 speed;
    s32 previousTime;  // value of elapsed when the last lap ended, negated on the final lap
    s32 elapsed;
    s32 lastTime;  // duration of the last lap
    s16 steps;  // nodes passed
    s8  length;  // nodes in one lap
    s8  lap;
    s8  highestLap;  // highest lap reached
    s8  rank;
    s8  place;  // order of finishing, 0x7F while racing
    u8  nodes[4];  // the node behind, the last one passed, the next two
    s8  group;
    s8  state;
    s8  actor;  // entry of gActors
    s8  frames;  // gFrameTicks of the previous call
    s8  nextFrames;  // gFrameTicks of this call
    f32 cameraPhase;
    f32 cameraX;
    f32 cameraY;
    f32 cameraZ;
    u8  cameraNodes[4];
    u8  stickSpeed;
    s8  cameraActive;
    u8  cameraNode;
    u8  cameraNextNode;
    CameraPacket packet;
} RaceEntry;

/*
 * One motion trail in the lists at gMotionTrails: the last few matrices of an actor (type 0) or of a placed object
 * (type 1), drawn again with falling alpha. motion_trail_start_for_object allocates the object kind without unk_14.
 */
typedef struct MotionTrail {
    u8 type;
    u8 length;  // steps kept
    u8 filled;  // steps recorded so far
    u8 fade;  // opacity
    u8 maxStep;  // greatest distance between two steps, 0 for no limit
    u8 pad5;
    s16 timer;
    s32 buffer;  // two frames of length steps, one 0x40 byte matrix per bone of an actor or one per object
    struct MotionTrail *next;
    union {
        Actor *actor;
        PlacedObject *object;
    }   owner;
    /* 0x14 */ s32 hiddenParts;  // replaces the actor's hiddenParts while the trail is drawn
} MotionTrail;

/*
 * One light of the list at gPointLights, 0x34 bytes from point_light_alloc. lights_draw_nearest picks the nearest ones for an object
 * and leaves them in gLevelLights. A position[0] of -0x8000 makes position[1] and position[2] the two halves of the
 * address of a Vec3f to follow.
 */
typedef struct PointLight {
    struct PointLight *next;
    u8 unk_4;  // only 0 is drawn
    u8 color[3];
    /* 0x8 */ u8 objectMask;  // tested against the mask of the draw: bit 0 the level, bit 1 actors; a light with bit 0 lights actors only in views in visibleViews
    u8 disabled;
    /* 0xA */ u8 hiddenViews;  // one bit per view that does not get the light
    u8 group;  // point_light_set_group_disabled switches the lights of one group
    /* 0xC */ u8 visibleViews;  // one bit per view whose level drawing picked the light, cleared by point_lights_reset_views
    u8 padD;
    s16 position[3];
    s16 cache[4][3];  // position in each view
    u8 unk_2C[3];
    u8 range;  // in units of 1 << 17 of the squared distance
    u8 cacheMask;  // one bit per view with a valid cache
} PointLight;

/* One trigger zone in the list at gWeightedZones; an effect picks a zone at random, weighted by area. */
typedef struct WeightedZone {
    Zone *zone;
    f32 volume;
    f32 area;
    struct WeightedZone *next;
} WeightedZone;

/* One of 20 records in gFragmentProfiles, selected by actor_get_fragment_effect_profile_index. Size 0x10. */
typedef struct FragmentProfile {
    f32 offset[3];  // origin of the fragments, in the space of joint 12
    u16 kind;  // model selector of the burst made by actor_throw_head
    u8 variant;  // 1 changes the look of the fragments, 2 has no sprays
    u8 padF;
} FragmentProfile;

/* One of the six bubbles of the air gauge at gAirBubbles, 0x10 bytes. */
typedef struct AirBubble {
    s16 x;
    s16 y;
    s16 originX;
    s16 size;
    s16 radius;
    s16 timer;
    u8 speed;  // upward, in 1/16 per tick, grows by 1 per tick up to 0x20
    u8 state;  // 0 free, 1 growing, 2 rising, 3 bursting
    u8 angle;
    u8 phase;
} AirBubble;

/* One lost health piece that falls off the gauge, in the list at gFallingHealthPieces; made by hud_drop_health_piece. */
typedef struct FallingHealthPiece {
    Mtx matrices[2];  // one per frame
    struct FallingHealthPiece *next;
    f32 position[3];
    f32 velocity[3];
    f32 rotation[3];  // degrees
    f32 spin[3];
    u8 timer;
    u8 padB5[3];
} FallingHealthPiece;

/* Position and color of one vertex in one shape of a model whose vertices are blended. */
typedef struct MorphVertex {
    s16 pos[3];
    u8 color[4];
} MorphVertex;

/*
 * The air gauge model at gAirGauge, blended between two shapes; 0xC0 bytes, cleared by hud_reset.
 * Its shape and color follow unkB2 of the player.
 */
typedef struct AirGaugeModel {
    Mtx matrices[2];  // one per frame
    u32 displayList;
    u32 buffers[2];  // vertices, one buffer per frame
    MorphVertex *shapes[2];
    f32 blend;
    f32 blendSpeed;
    f32 progress;
    f32 angleX;  // degrees, drawn as -1 - angleX
    f32 angleXSpeed;
    f32 angleY;  // degrees, swings between -2 and 2, drawn as angleY - 11
    f32 angleYSpeed;
    u16 resources[4];  // textures
    s16 timer;  // ticks to the next swing
    u8 alpha;  // 0 hides the model
    u8 count;  // vertices
} AirGaugeModel;

/* One image to load, filled from a TextureSource by texture_source_resolve and drawn by texture_load_resolved. */
typedef struct ResolvedTexture {
    u32 image;  // a texture id when below 0x10000000, otherwise an address
    u16 width;
    u16 height;
    u8 format;  // G_IM_FMT_*, or 5 as in TextureSource
    u8 size;  // G_IM_SIZ_*
    u8 frames;  // number of frames, 0x80 is a flag
    u8 padB;
} ResolvedTexture;

/*
 * Shared animation state of some actor models at gModelAnimationState, 0x18 bytes, cleared by actors_reset.
 * actors_scroll_textures holds one part per model id; model_7b_scale_joint_62 and model_7b_append_joint_angles own the last two members.
 */
typedef struct ModelAnimationState {
    f32 spin;  // degrees, turns the texture coordinates of one part of model 0x24
    f32 slowSpin;  // the same for another part
    s8 jitter;  // texture step, -2 to 2
    s8 scroll;  // texture offset, 0 to 0x29 and back, model 0x2C
    s8 scrollStep;  // 1 or -1
    u8 colorAngle[4];  // 256 steps a turn, one per vertex color group, model 0x3A
    u8 timer;  // model 0x4B
    u8 fade;  // model 0x54
    u8 pad11;
    s16 jointAngle;
    s16 scaleAngle;
} ModelAnimationState;

/* Where the shots of one player hit, 0x1C bytes, at gPlayerShotImpacts: a shot in the same direction reuses the hit. */
typedef struct ShotImpact {
    s16 yaw;  // the actor's moveAngle less the aimYawOffset of its extension
    s8 pitch;  // the actor's aimPitch
    u8 chance;  // percent chance of a ricochet
    f32 x;
    f32 y;
    f32 z;
    f32 normal[3];  // of the surface hit
} ShotImpact;

/* One of the three pipes at gPipeOrigins, 0x10 bytes. */
typedef struct PipeOrigin {
    Vec3f position;
    u8 angle;
    u8 padD[3];
} PipeOrigin;

/* One of the ten points of a pipe at gSparkingWallPoints, 0x10 bytes, found by barn_arena_create_sparking_walls; all 0 when there is none. */
typedef struct PipePoint {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[4];
} PipePoint;

/* Flags in the key of an EventScript. The debug ROM's task lister prints a label for each of these bits (debugger
 * 0x16007B70 to 0x16007C58, string table 0x1600AEF0). It has labels for the first two in the same order but does not
 * print them; the uses in task_scripts agree. With neither 0x2000 nor 0x1000 the task runs between sections. */
#define TASK_FLAG_PURGE 0x8000
#define TASK_FLAG_INIT 0x4000
#define TASK_FLAG_SUSPEND_BETWEEN_SECTIONS 0x2000
#define TASK_FLAG_PURGE_BETWEEN_SECTIONS 0x1000
#define TASK_FLAG_KEEP_BSS 0x800
#define TASK_FLAG_RUN_INIT_ONCE 0x400

/* One loaded event script: this header, then its code, constants and data. The list at gEventScripts is sorted by key.
 * The debug ROM lists the same record as "Task Working Set" (debugger 0x16007B1C). */
typedef struct EventScript {
    u16 key;  // task number in the low ten bits (task_ids.h), flags above
    u16 scene;  // the level that loaded it
    u16 size;  // of the whole block
    u16 bssSize;
    u16 dataOffset;  // of the constants
    u16 bssOffset;  // of the data cleared at the start, from this header
    u16 unk_C;
    u16 initOffset;  // the entries for the commands of event_script_run
    u16 runOffset;
    u16 purgeOffset;
    u16 doneOffset;
    u8 pad16[2];
    struct EventScript *next;
    struct EventScript *prev;
} EventScript;

typedef struct EventScriptList {
    u16 count;
    u8 pad2[2];
    EventScript *head;
    EventScript *tail;
} EventScriptList;

/*
 * Settings for streams leaving one point. particle_streams_emit_about_axis and
 * particle_streams_emit_from_triangle both call particle_streams_emit_in_cone.
 * Each stream has its own speed, size and growth and holds several particles. A Base is the minimum of a random value and
 * the Range above it goes up to Base + Range.
 */
typedef struct ParticleSpreadConfig {
    s32 streamCountBase;
    s32 streamCountRange;
    Vec3f position;
    f32 speedBase;
    f32 speedRange;
    f32 sizeBase;       // of the first particle in a stream
    f32 sizeRange;
    f32 growthBase;     // size gained along the stream: particle i of n has i/n of it
    f32 growthRange;
    s32 countBase;      // particles per stream
    s32 countRange;
    f32 scatterRadius;  // largest distance of a particle from its path
    f32 damping;        // factor per frame on the speed
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 alphaBase;
    s16 alphaRange;
    s16 fadeSteps;
    s16 trackSteps;     // frames in which the environment grey falls to 0
    s8  callbackIndex;  // index into gParticleStreamBurstCallbacks, -1 for none
} ParticleSpreadConfig;

/* Corner points of a surface triangle, three times x, y, z. */
typedef struct ParticleTriangle {
    s16 values[9];
} ParticleTriangle;

/* The argument of particle_streams_emit_about_axis: the streams fan out around axis. */
typedef struct ParticleEmitter {
    Vec3f axis;
    f32 spread;         // largest sideways part of the direction, against 1000 times axis
    ParticleSpreadConfig config;
} ParticleEmitter;

/* The argument of particle_streams_emit_from_triangle: the streams fan out around the normal of triangle, on the side axis points to. */
typedef struct ParticleSurfaceEmitter {
    Vec3f axis;
    ParticleTriangle triangle;
    f32 spread;         // as above, against 1000 times the normal
    ParticleSpreadConfig config;
} ParticleSurfaceEmitter;

/* Settings for display_list_debris_emit, which throws spinning pieces from one point. Base and Range as above. */
typedef struct ParticleBurstConfig {
    s32 countBase;
    s32 countRange;
    Vec3f position;
    f32 scaleBase;
    f32 scaleRange;
    s16 angleBase;      // direction of flight, 1/256 turns
    s16 angleRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 spin;           // largest turning speed, either way
    f32 gravityBase;
    f32 gravityRange;
    f32 damping;        // factor per frame on the speed
    u8  kind;
    u8  pad3D;
    s16 lifeBase;
    s16 lifeRange;
} ParticleBurstConfig;

/* One entry of the per-view lists gPlacedObjectDrawListRefs: a placed object to draw. */
typedef struct PlacedDrawEntry {
    u16 index;          // into gPlacedObjects
    u16 viewDepth;      // |z| in view space from view_test_box; placed_object_draw is given it and does not read it
} PlacedDrawEntry;

/* A row of gDriftingModelChoices: particle kinds and their scales; camera_drifting_model_emitter_update and zone_drifting_model_emitter_update pick one at random. */
typedef struct ParticleChoices {
    u8 count;
    u8 unk_01[3];
    const u16 *kinds;
    const f32 *scales;
} ParticleChoices;

/* Defaults of one placed-object type, 0x0C bytes, a row of gPlacedObjectTypeDefaults: placed_objects_load copies each member into the
 * PlacedObject member of the same name. */
typedef struct PlacedObjectType {
    u8 hasShadow;
    u8 shadowSize;
    s16 depth;
    s16 width;
    u16 range;
    u8 flags;
    u8 flags70;      // copied with bit 3 cleared
    u16 effectFlags;
} PlacedObjectType;

/* One entry of the lists gAttachmentSets points at, 0x10 bytes. actor_add_attachment_set and
 * actor_remove_attachment_set of actor_spawning_and_shots read the bytes. When kind is not zero,
 * attachment_create of actor_attachments reads the three halfwords. */
typedef struct AttachmentSetEntry {
    u8 modelIndex;
    u8 joint;
    u8 stateOrCallback;
    u8 kind;               // 0, 1 or 2: selects how the entry is handled
    u8 unk_04;
    u8 unk_05;
    u8 animationIdOrSet;   // read when kind is 0 or 2
    u8 flags;              // read when kind is not 0
    u16 animations[3];     // read when kind is not 0
    u8 parentId;           // read when kind is not 0
    u8 parentJoint;        // read when kind is not 0
} AttachmentSetEntry;

/* One move of an actor's move set, 0x28 bytes: the default set gDefaultMoves, the set gHitReactionMoves that the hit rules
 * switch to, and the sets loaded with an actor. From src/game/actors/actor_movement_combat_and_animation.c, which reads them. */
typedef struct {
    u8 action;
    u8 unk_1[3];
    s32 sound;
    u8 handler;
    u8 length;
    u8 width;
    u8 unk_B;
    s16 height;
    u8 reach;
    u8 damageAndFlags;
    u8 angle;
    u8 unk_11[3];
    f32 forward;
    f32 lift;
    f32 gravity;
    u8 reactionParam;      // speed adjustment in stun and script key in impact handler 13
    u8 unk_21;
    u8 immunityOverride;   // bit 7 sets immune to the low six bits
    u8 unk_23;
    u16 traits;
    u8 unk_26[2];
} ActorMove;

/* What stands before the animation routes of a model (gModelAnimationRoutes). */
typedef struct ModelRouteHeader {
    void *entries;  // ActorScriptEntry entries, NULL for none
    ActorMove *moves;  // the model's moves, NULL for none; actor_get_moves returns it
    void *records;  // ActorActionRecord entries, NULL for none
    s32 recordsSize;  // in bytes
} ModelRouteHeader;

/* One hit rule, four bytes; gActorHitRuleSets gives the rules of a rule set and gActorHitRuleCounts their number
 * (actor_receive_attack). Bit 7 of action inverts the id test. */
typedef struct {
    u8 kind;
    u8 id;
    u8 action;
    u8 scriptKey;
} ActorHitRule;

/* gModelMorphConfigs: the morph vertex set of one model kind (model_morph_vertices). actor_blend_morph_vertices and
 * actor_spawn of actor_spawning_and_shots look a kind up by its set number. */
typedef struct ModelMorphConfig {
    u8 set;
    u8 slots;
    u16 vertexCounts[3];
} ModelMorphConfig;

/* damage_stages_finish_pair sends both selectors in a row of gDamageStageSelectorPairs with event 0x42. */
typedef struct DamageStageSelectorPair {
    u8 first;
    u8 second;
} DamageStageSelectorPair;

/* The Canyon emitter copies both texture indices before choosing one at random. */
typedef struct CanyonBeamTextures {
    s32 value[2];
} CanyonBeamTextures;

/* gTwinJetGlowTextures and gGrowingStainTextures hold four texture indices each.
 * twin_jet_glow_update and ground_stain_create_growing copy a whole list, then pick one with two random bits. */
typedef struct EffectTextureChoices {
    s32 values[4];
} EffectTextureChoices;

/* harbour_texture_zone_disabled copies gHarbourTextureZones.
 * life_pickup_create_model in life_pickup_and_lives_display makes the same three-byte copy of gLifePickupModelCallbackSets. */
typedef struct ThreeByteIndices {
    u8 values[3];
} ThreeByteIndices;

/* Placed-object tables shared with the data unit at 0x80089320.
 * The morph updater reads a bank and frame count. Texture animation selects a sequence by
 * level and model. The linked scroll callback selects a preset from the object's flags. */
typedef struct PlacedObjectMorphAnimation {
    u8 bank;
    u8 frames;
} PlacedObjectMorphAnimation;

typedef struct PlacedObjectTextureSequence {
    s32 *entries;
    u8 count, kind;
    s8 world;
    u8 stride, bounce;
    u8 pad9[3];
} PlacedObjectTextureSequence;

typedef struct PlacedGroupPanSounds {
    u16 id[3];
} PlacedGroupPanSounds;

typedef struct PlacedObjectScrollPreset {
    f32 rate;
    f32 step;
    u16 base;
    u16 scale;
    u8 phase;
    u8 unk_D;
    u16 amplitude;
    u8 speed;
    u8 counter;
    u8 unk_12[2];
} PlacedObjectScrollPreset;

#endif

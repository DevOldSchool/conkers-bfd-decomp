# Particle sprites and effect drawing

[Names and their evidence](README.md)

These US names await review.

An emitter and a sprite have separate lifetimes. Follow the
[effect table](../../../src/game/effects/effect_dispatch_and_lifetime.c) into the
[emitter and sprite callbacks](../../../src/game/effects/particles/particle_emitters_and_sprites.c).
Class 0x11 emits class 0x12. The alternate pair is 0x66 and 0x67.
The first callback walk stops before index 0x65, so a shared callback
alone does not establish when the alternate pair runs.

The emitter keeps its period, time to the next burst, probability
threshold and burst size in consecutive bytes at data indices 0x1D
through 0x20. The sprite has its own time remaining. Its update
first consumes ticks and then calls one of nine motion routines.
A zero timer starts the fade in several routines. The callback's
return value decides when to destroy the sprite.

The [shared records](../../../include/game_effects.h) keep the
original layouts. In ParticleSprite the five bytes at 0x1A select
the texture, frame and primitive RGB. Alpha follows at 0x1F.
The three environment channels start at 0x20. Several other bytes
serve different purposes in different callbacks, so a velocity
field in one profile can carry an opacity step in another.

## Emitters and particles

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1516D400` | `particle_emitter_advance_cooldowns` | Advances four counters by gFrameSteps, saturating at 255. The init callback walk reaches the entry for type 0x11. |
| `D_800DD2A0` | `gParticleEmitterElapsedSteps` | Four bytes set to 255 on level setup. The rate-limited emitter compares one against its interval and clears it on a request. |
| `func_1516D99C` | `particle_emitter_create` | Allocates a 0x4C-byte emitter of type 0x11 or 0x66. Records position, initial and target scales, timer, flags and the particle arguments. |
| `func_1516DB90` | `particle_emitter_update` | Types 0x11 and 0x66. Counts down to a burst, resolves a point or joint, varies the velocity and scale and passes each sample to the sprite creator. |
| `func_15170034` | `particle_emitter_random_direction` | Chooses a polar angle from 64 or 128 byte-angle steps and an azimuth from 256. Returns their sine and cosine products as an XYZ direction. |
| `D_800A6E30` | `gParticleEmitterJointOffsets` | Six rows of two XYZ offsets and a random mask for the second Z. The emitter transforms these points through an actor joint. |
| `func_1516D4E8` | `particle_sprite_create` | Allocates 0x34 bytes for type 0x12 or 0x67. Initializes the sprite and optionally attaches a trigger volume to its position and scale. |
| `func_1516D678` | `particle_sprite_update` | Decrements the active timer and calls the selected update. A return of 1 expires the trigger and destroys the sprite. Otherwise advances Y with eight fractional bits. |
| `func_1516D738` | `particle_sprite_draw` | Selects a texture and frame, sets the primitive and environment colors and submits position, scale and alpha through the sprite renderer. |
| `D_8008CB70` | `gParticleSpriteSetupDL` | The start list shared by types 0x12 and 0x67 in gEffectTypes. |
| `D_8008CB90` | `gParticleSpriteEndDL` | The matching end list for both sprite types. |
| `D_8008CBA0` | `gParticleSpriteUpdates` | Nine function pointers. The update dispatch indexes them with the byte at offset 0x23. |

## Sprite motion and fading

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1516F864` | `particle_sprite_advance_xz` | Integrates the signed velocities over gFrameTicks, retaining the low eight bits of both positions. |
| `func_1516F8EC` | `particle_sprite_scale_velocity_x` | Multiplies the combined X velocity by a factor, shifts right eight and writes the two bytes back. |
| `func_1516F91C` | `particle_sprite_scale_velocity_z` | Performs the same fixed-point operation on the Z pair. |
| `func_1516F94C` | `particle_sprite_scale_velocity_xz` | Passes the same factor to the X and Z helpers. |
| `func_1516F984` | `particle_sprite_scale_velocity` | Scales X and Z together and applies the same factor to the Y halfword. |
| `func_1516E8CC` | `particle_sprite_update_color_ramp` | Slot 0. Grows both axes and interpolates between adjacent RGB entries using the remaining time or fading alpha. |
| `D_800A6E00` | `gParticleSpriteColorThresholds` | Descending byte thresholds. The zero at the end of each sequence bounds the interval search. |
| `D_800A6E0C` | `gParticleSpriteColorKeys` | One RGB triple per threshold. Slot 0 interpolates between this entry and the preceding one. |
| `func_1516ECAC` | `particle_sprite_update_scaled_fade` | Slot 1. Uses a configurable fade rate and derives both scales from a packed size and opacity. |
| `func_1516F024` | `particle_sprite_update_profile` | Slot 2. Uses four parallel tables to bound alpha, fade, grow and damp a moving particle. |
| `D_8008CBC4` | `gParticleSpriteVelocityFactors` | Slot 2 passes this per-profile factor to the XZ velocity scaler. |
| `D_8008CBD0` | `gParticleSpriteGrowthRates` | The per-profile scale increment multiplied by the tick count in slot 2. |
| `D_8008CBDC` | `gParticleSpriteAlphaLimits` | The upper bound for the rising alpha of each profile. |
| `D_8008CBE8` | `gParticleSpriteFadeRates` | The amount of alpha subtracted per tick after the active period. |
| `func_1516F9C4` | `particle_sprite_update_damped` | Slot 3. Scales both axes with alpha and reduces all three velocity components by a factor of 240 over 256. |
| `func_1516FBCC` | `particle_sprite_update_scale_steps` | Slot 4. Applies separate scale steps and fades by the tick count shifted by fadeShift. |
| `func_1516FD50` | `particle_sprite_update_vertical_acceleration` | Slot 5. Moves on the XZ plane and adds the signed high size byte to vertical velocity. |
| `func_151707E0` | `particle_sprite_update_random_drag` | Slot 6. Moves on the XZ plane and applies separately randomized factors to the two horizontal velocities. |
| `func_1516A648` | `particle_sprite_update_bounce` | Slot 7. Advances XZ and clamps Y ten units above the floor, reversing vertical speed at half magnitude. |
| `func_150BF0F4` | `particle_sprite_update_alpha_steps` | Slot 8. Takes the alpha limit, rise and fall rates from three separate bytes and adjusts scale on each axis. |

## Emitter requests

The cutscene route is in [cutscene_events.c](../../../src/game/cutscenes/cutscene_events.c).
These names describe the requests. A request can fail to allocate.
The impact pair retains the existing uninitialized read on the path
that takes a pointer to the actor position. Only the second request
has an unambiguous kind on that path.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1516E778` | `particle_emitter_create_at_track_position` | The cutscene dispatcher passes its track position pointer. Stores the two halves in the emitter coordinate pair with flag 0x20 set. |
| `func_1516ED68` | `particle_emitter_create_for_model_58` | The byte at gActors plus 4 is Actor.id. It must be model 58 (0x3A) before this code emits from joint offset row 5. |
| `func_1516EED4` | `particle_emitter_create_if_ready` | Checks a four-entry elapsed step array and the requested interval before starting a joint emitter for the given actor. |
| `func_1516F1C0` | `particle_emitter_create_ground_single` | Called by the ground event and cutscene code. Requests one emitter on joint offset row 2, texture index 0x2D. |
| `func_1516F2F8` | `particle_emitter_create_ground_pair` | The other ground event path makes two requests on row 3 with texture index 0x2B. |
| `func_1516F548` | `particle_emitter_create_with_sound` | Passes the same XYZ position to multiple emitter requests and starts dynamic sound 7 there. |
| `func_1516FA88` | `particle_emitter_create_damped_burst` | Requests a two-tick emitter with a burst count of ten and sprite update slot 3, the damped motion routine. |
| `func_1516FE1C` | `particle_emitter_create_impact_pair` | Called by actor_impact_smoke_create. Makes two requests, using an actor joint or the address of the actor position according to interaction_state. |
| `func_151700D8` | `particle_sprite_scatter_on_square` | The two actor square effects pass their four vertices here. Samples positions along edges and emits colored sprites. |
| `D_8008CC00` | `gParticleSquareSizeRanges` | The selected float times the caller's scale gives the random size range. |
| `D_8008CC0C` | `gParticleSquareColors` | The square scatter routine supplies a selected row as red, green and blue. |
| `func_15170500` | `particle_sprite_create_ground_scatter` | The ground sprite pass supplies a point above the selected sprite. Creates a moving particle or an emitter with texture index 0x2A and random drag. |
| `func_151709B4` | `particle_sprite_scatter_upward` | Samples the upper hemisphere and applies a speed to create falling particles with texture index 0x2F. |
| `D_800CC2D4` | `gFirstActorModelId` | The offset of Actor.id from gActors. Indexed with the 0x32C-byte actor stride here, in actor_joint_adjustments and in the actor script comparison. |
| `D_800CC34A` | `gFirstActorFacingAngle` | The facingAngle halfword at gActors plus 0x7A. The ground scatter reads it directly and actor scripts read it with the actor stride. |

## Texture upload and projection

The [texture loader](../../../src/game/rendering/sprite_drawing.c) resolves the
image before emitting the load and render tiles. Its callers in
[ground_effects_and_render_helpers.c](../../../src/game/effects/ground_effects_and_render_helpers.c) distinguish the
tile offsets from the flags that control wrapping. Compare the
tile arguments with gDPSetTile and gDPSetTileSize in the SDK header.
The rectangle calculation and draw are separate calls. Their
shared scratch values run from the horizontal scale through the height.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15094FE8` | `texture_source_load_with_offset` | Shares the resolver and upload path with texture_source_load and passes both caller-supplied tile offsets instead of 0x100. |
| `func_150950D4` | `texture_load_resolved` | Computes the texel count for a ResolvedTexture, obtains the image, loads a tile and sets its bounds. |
| `D_8009DEB0` | `gTextureLoadRoundBias` | The value added to width times height before dividing the texel count by four or two. |
| `D_8009DEB4` | `gTextureLoadCountShift` | Converts the rounded count to the units used by the load block command. |
| `D_8009DEB8` | `gTextureTileLineFactors` | The width multiplier in the render tile line calculation, after halving width for 4-bit texels. |
| `D_8009DEBC` | `gTextureLoadTexelSizes` | Indexed by source size for both the texture image and load tile commands. |
| `D_800D2CA0` | `gSpriteTextureImage` | Starts as the descriptor image, resolves an asset index if needed and receives the frame displacement before the image command. |
| `D_800873D0` | `gSpriteDrawSetupDL` | Called by sprite_draw_begin. Also starts the moving sprite classes in the effect table. |
| `D_80087408` | `gSpriteDrawEndDL` | Called when sprite drawing ends and used as an end list by several effect classes. |
| `func_1509563C` | `sprite_project_point` | Multiplies XYZ by the current combined matrix. Rejects W at either depth limit and projects X and Y about the viewport center. |
| `func_15095760` | `sprite_draw_projected` | Projects the input position, emits the primitive depth command and calls sprite_draw_scaled with the projected X, Y and W. |
| `func_150958B0` | `sprite_prepare_projected_rect` | Uses the same projection and calls sprite_compute_screen_rect. Writes a depth command when the visibility flag is set. |
| `func_15095D0C` | `sprite_draw_screen_rect_default` | Calls sprite_draw_screen_rect with all three options zero. |
| `D_800D2C70` | `gSpriteRectScaleX` | Horizontal scale used in the width calculation. The inset option uses it again when drawing. |
| `D_800D2C74` | `gSpriteRectScaleY` | Vertical scale used for the height and the inset. |
| `D_800D2C78` | `gSpriteRectLeft` | Projected X minus half the computed width. |
| `D_800D2C7C` | `gSpriteRectTop` | Projected Y minus half the computed height. |
| `D_800D2C80` | `gSpriteRectDivisor` | Divides the scaled texture dimensions and the optional inset. The projected path passes W. |
| `D_800D2C84` | `gSpriteRectWidth` | Cached scaled width, reduced by twice the inset when the draw option requests it. |
| `D_800D2C88` | `gSpriteRectHeight` | Cached scaled height, reduced by twice the vertical inset. |
| `D_800D2DA8` | `gSpritePrimRed` | Red passed to the primitive color command in sprite_draw_screen_rect. |
| `D_800D2DA9` | `gSpritePrimGreen` | The green component of that command. |
| `D_800D2DAA` | `gSpritePrimBlue` | The blue component of that command. |
| `D_800D2DAB` | `gSpriteSkipPrimColor` | When set, sprite_draw_screen_rect omits its primitive color command. The moving effect draw setup sets this byte. |

## Shared effect drawing state

Follow the reset in effect_draw_layer, the comparisons before
gDPSetEnvColor and gDPSetPrimColor in
[ground_effects_and_render_helpers.c](../../../src/game/effects/ground_effects_and_render_helpers.c) and the reads in
[the upright sprite renderer](../../../src/game/rendering/upright_sprite_draw.s).
That routine reads some cache words as halfwords. Their declarations
and its original address operands are unchanged. The cached image
and frame can be shared by several draws in one class.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008CA4C` | `gEffectTextureSources` | An array of TextureSource pointers indexed by effect descriptors. The sprite code reads dimensions, frame tables and image IDs through these entries. |
| `D_8008CA64` | `gEffectTextureSource6` | The pointer 24 bytes into gEffectTextureSources, read directly as the resource in swarm_members. |
| `D_800DD1B0` | `gRenderLastTexture` | Compared with the resolved texture key before loading and updated after the load. Cleared to −1 at the start of an effect class. |
| `D_800DD1B4` | `gEffectLastImage` | In the textured quad path a changed image or frame requires a load. The shadow path compares the same word to the shadow texture. |
| `D_800DD1B8` | `gEffectLastFrame` | The paired frame key for the texture comparison and load in ground_decals. |
| `D_800DD1BC` | `gEffectBlendMode` | The particle path selects a mode by format. The textured quad path keeps cycle and combine choices in separate nibbles. |
| `D_800DD1BE` | `gEffectCombineMode` | The beam path and upright_sprite_draw compare a mode number before changing the color combiner. |
| `D_800DD1C0` | `gRenderPrimRed` | Cached red of gDPSetPrimColor. The effect draw loop resets the color cache for each class. |
| `D_800DD1C2` | `gRenderPrimGreen` | Cached primitive green. |
| `D_800DD1C4` | `gRenderPrimBlue` | Cached primitive blue. |
| `D_800DD1C6` | `gRenderPrimAlpha` | Cached primitive alpha, also compared by the shadow renderer. |
| `D_800DD1C8` | `gRenderEnvRed` | Cached red of gDPSetEnvColor. The particle sprite draw compares it with the secondary color. |
| `D_800DD1CA` | `gRenderEnvGreen` | Cached environment green. |
| `D_800DD1CC` | `gRenderEnvBlue` | Cached environment blue. |
| `D_800DD1CE` | `gRenderEnvAlpha` | Cached environment alpha. |
| `D_800DD1D0` | `gFirstViewYawSinCos` | The single-view path writes sine and cosine of the first camera's viewYawRadians in that order. |
| `D_800DD204` | `gRenderPrimMinLevel` | First value after the command pointer in gDPSetPrimColor, compared and saved with its color. |
| `D_800DD206` | `gRenderPrimLodFraction` | Second field of the same command, compared and saved together with the minimum level. |
| `D_800DD208` | `gRenderTextureWrapMode` | Compared by render_load_texture and passed as the addressing mode for S and T in the render tile command. |
| `D_800DD20C` | `gRenderTextureOffsetS` | First of the two cached offsets applied to the tile bounds. |
| `D_800DD210` | `gRenderTextureOffsetT` | Second cached offset. The load helper shifts it by two to form the top tile coordinate. |
| `D_800DD214` | `gRenderTextureOwnerKey` | Compared with the owner passed to texture_source_resolve. The class loop clears the key and the load path retains its existing self-assignment. |

## Effect class helpers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1516865C` | `upright_sprite_init_vertices` | Uses texture width and height to build the vertex texture coordinates and fills the vertex colors in the creation packet. |
| `func_15168800` | `upright_sprite_create` | Allocates type 0x0E and copies the packet after the effect header. The draw callback in upright_sprite_draw builds the upright quad. |
| `func_15168870` | `upright_sprite_update` | First callback of type 0x0E. Reads the descriptor's frame count and dispatches through the moving effect callbacks. |
| `func_15168A2C` | `effect_move_to_first_list` | The first callback of class 1 calls effect_move_to_list with list 0. |
| `func_15168B44` | `moving_effect_fade_after_delay` | The low halfword counts down calls before the high halfword becomes the alpha decrement. Clears lifetime when the fade ends. |
| `func_15168BAC` | `animated_effect_dispatch_update` | Class 0x10 tests the callback byte and dispatches nonzero indices through gAnimatedEffectUpdateCallbacks. |
| `func_15168BE4` | `animated_effect_create_from_state` | Allocates the 0xF0-byte type 0x10 and copies the supplied state into it. |
| `func_15168C4C` | `animated_effect_draw_state` | Class 0x10 builds a scaled, rotated and translated matrix for the current frame and emits the display list with the effect's alpha. |
| `func_15168F08` | `display_list_rebase_vertex_and_matrix_addresses` | Walks eight-byte commands to G_ENDDL. Replaces the segment byte with the supplied base for G_VTX and G_MOVEMEM with G_MV_MATRIX. |
| `func_15169668` | `moving_effect_draw_setup` | The shared pre-draw callback of types 5, 0x3B, 0x42 and 0x5E sets the flag suppressing the default primitive color. |

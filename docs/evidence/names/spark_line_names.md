# Spark lines, pipe debris and class display lists

[Names and their evidence](README.md)

These US names await review.

Line effects draw a narrow triangle between two moving endpoints.
[Their constructor](../../../src/game/effects/beams/line_effects_and_sparking_walls.c) selects
class 0x2C or 0x53. The two classes have the same line update and
draw routines. Each endpoint starts at the supplied point. Its
velocity is the input direction times its own speed. The draw
takes the cross product with the eye vector and uses the width
at +0x48 to offset two vertices at the start. The tip is at the
other end.

The [common emitter](../../../src/game/effects/particle_spread_and_emission.c) and
[pipe burst](../../../src/game/effects/pipeexplode.c) agree on
the line parameters. Two more consumers use direct constructor
packets, with both colour groups and the same two speeds.

## Line effects

The line packet at +0x18 and +0x1C supplies the two speeds.
The two colours are copied into the vertex template in the order
second, first, first. The draw uses the two bytes at effect +0x44
for render and combine modes. It reads +0x4C as environment alpha.
Update flag 8 enables a cap at remaining ticks times fade rate below
the fade threshold. The draw buffers start at +0x88, also the point
passed to effect_release_slots.

[Haybot](../../../src/game/effects/ground/haybot_ground_effects.c) and
[the joint 25 effect](../../../src/game/effects/actors/joint_25_impact.c) choose random
colours and individual speeds. For the walls,
[barn_arena_create_sparking_walls](../../../src/game/effects/projection_footsteps_and_sparks.c)
prepares three rows of ten possible points. The timed update skips
points with a zero component. The sprite uses the texture table in
[game_data_80090150.c](../../../src/game/data/game_data_80090150.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15156388` | `line_effect_create_default` | Calls the constructor with event key 0xFF and list group zero. Forwards the parameters, class selector and extra size. |
| `func_150B2570` | `arc_point_haybot_spark` | Point callback 7. The Haybot ground handler passes a 135-unit radius. The callback uses palette 8 for both end colours and line class selector 1. |
| `func_150B3C0C` | `arc_point_joint_25_spark` | Point callback 8. The vertical arc at joint 25 passes a pitch and heading. Emits two lines with the same parameters, one in each group. |
| `D_8009FBC0` | `sJoint25ImpactOffset` | The local point (58, -30, 0) passed to matrix_transform_offset with joint matrix 25. |
| `func_15156D24` | `sparking_wall_create_burst` | Copies the selected wall point and fills parameters for 10 to 40 lines and a white sprite with a 7 to 9 tick timer. |
| `func_151568F8` | `sparking_wall_emit_burst` | Sends the first part to line_effect_emit and the other fields to sprite_effect_create at the same point with the same event key. |
| `D_80090874` | `gSparkingWallSpriteTextureIds` | The sprite uses source 43. Its sole texture is 0x1042. |

## Pipe explosion

The [object control path](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) takes the
pipe index from bits 8 through 15 of the child settings. The tuning
calls retain the original Effects/PipeExplode/pipeexplode.c string.
The burst at these three origins requests point 9. The tuning path
is separately registered at 10 in [the arc table](../../../src/game/effects/beams/arc_point_callbacks.c).
Registration alone does not establish a live call to slot 10.

motion_trail_emit maps its size range to width, its acceleration
range to gravity and its first duration pair to capacity. The bytes
at +0x38, +0x39 and +0x54 reach texture, flags and intensity. Both
sets of pipe trails select second update 7. The latter also selects
hit callback 5, which receives ground height and triangle from
[trail_motion_update](../../../src/game/effects/trails/trail_motion.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150B2740` | `pipe_explosion_create` | Uses the requested pipe position and facing for the burst. Emits models, line sparks and two sets of motion trails. Also shakes the camera and plays sound. |
| `D_8009F920` | `gPipeOrigins` | Three world positions with facing bytes 148, 234 and 63. The barn setup also reads these angles to place wall effects. |
| `func_150B2EB4` | `arc_point_pipe_fragment` | Point callback 9. Creates model 0x1C. Uses the point direction, arc radius and forwarded scale in the launch angles. |
| `func_150B3188` | `arc_point_tuned_pipe_fragment` | Point callback 10. Reads the PipeExplode tuning entries for lifetime, gravity, speed, size and angle. Appends a vertical velocity threshold of -18 and selects ground callback 5. |
| `func_150B36AC` | `pipe_fragment_hit_ground` | Model ground callback 5. Stops and limits remaining life to 32 when vertical velocity exceeds the threshold. Otherwise reverses vertical movement and scales velocity and spin. |
| `func_150B378C` | `pipe_trail_fade` | Second trail update 7. Caps alpha by 16 times the remaining time, clamped to 255. |
| `func_150B37C8` | `pipe_trail_hit_ground` | Trail hit callback 5. Places a quad on the contact triangle at the tail and emits another trail with positive vertical velocity, three quarters of the width and 60 ticks of life. |
| `D_80088700` | `gPipeImpactQuadTextures` | Chooses one of three texture indices, 15, 16 or 17, for that quad. |

## Display lists by effect class

In [effect_draw_layer](../../../src/game/effects/effect_dispatch_and_lifetime.c) a nonzero
pointer at +0x10 of the class row supplies a display list before
the pre-draw hook. A nonzero pointer at +0x24 supplies one after
the node walk and before the post-draw hook. The table below uses
the draw function at +8 to identify the owner of each list.
A shared list is named once for all its rows.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008B480` | `gUprightSpriteSetupDL` | Class 0x0E enables texturing and clears culling, fog, lighting and level of detail. |
| `D_8008B498` | `gAnimatedStateEndDL` | Class 0x10 loads the identity modelview after animated_effect_draw_state. |
| `D_8008A1D0` | `gTrailEffectSetupDL` | Classes 0x22 and 0x4D share trail_effect_draw. The list loads the identity and enables texturing. |
| `D_8008A1F0` | `gTrailEffectEndDL` | Both trail rows disable texturing on exit. |
| `D_8008A470` | `gTimedEffectSetupDL` | Classes 0x23 and 0x5F call timed_effect_call_draw. The start list sets a conversion tuple ending in 255. |
| `D_8008A498` | `gTimedEffectEndDL` | Both timed rows disable texturing and restore the conversion coefficients. |
| `D_80089700` | `gSpriteEffectSetupDL` | Classes 0x2B, 0x47 and 0x52 use sprite_effect_draw. Enables texturing and sets blend alpha to 32. |
| `D_80089730` | `gSpriteEffectEndDL` | Those three classes turn off texturing, clear fog and lighting and select smooth shading and depth buffering. |
| `D_8008AD40` | `gLineEffectSetupDL` | Classes 0x2C and 0x53 load the identity modelview before line_effect_draw. |
| `D_8008F910` | `gLightningBoltSetupDL` | Class 0x2D loads the identity and enables texturing for lightning_bolt_draw. |
| `D_8008F930` | `gLightningBoltEndDL` | Class 0x2D disables texturing afterwards. |
| `D_8008FB18` | `gHoltenRopeSetupDL` | Class 0x33 loads the identity, enables texturing and sets conversion coefficients for holten_rope_draw. |
| `D_8008FB40` | `gHoltenRopeEndDL` | Class 0x33 restores conversion coefficients after the rope. |
| `D_8008AD60` | `gAnimatedModelSetupDL` | Classes 0x36, 0x4C and 0x5B enable texturing for animated_model_effect_draw. |
| `D_8008AD80` | `gAnimatedModelEndDL` | The three animated model rows all disable texturing on exit. |
| `D_8008ADD0` | `gDisplayListEffectSetupDL` | Classes 0x37 and 0x55 enable texturing before display_list_effect_draw. |
| `D_8008ADF0` | `gDisplayListEffectEndDL` | Both rows disable texturing afterwards. |
| `D_80089BC0` | `gMeshEffectSetupDL` | Classes 0x38 and 0x54 set texture filtering, perspective, conversion and dithering before mesh_effect_draw. |
| `D_80089C08` | `gMeshEffectEndDL` | Both mesh rows turn texturing off. |
| `D_80088BE0` | `gElectricArcSetupDL` | Class 0x40 loads the identity and enables texturing for electric_arc_draw. |
| `D_80088C00` | `gElectricArcEndDL` | Class 0x40 disables texturing after the arc. |
| `D_80088768` | `gTetherLineSetupDL` | Class 0x46 sets the initial conversion coefficients before tether_line_draw. |
| `D_80088790` | `gTetherLineEndDL` | Class 0x46 restores the conversion coefficients. |
| `D_8008AD30` | `gActionMarkerEndDL` | Class 0x50 loads the identity modelview after action_marker_draw. |
| `D_8008AC70` | `gScreenEffectSetupDL` | Classes 0x57 and 0x5D set alpha comparison and load a matrix for screen_effect_draw. |
| `D_8008AC98` | `gScreenEffectEndDL` | Both screen rows restore texture perspective and pixel depth and disable texturing. |

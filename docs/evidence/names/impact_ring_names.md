# Impact rings and point callbacks

[Names and their evidence](README.md)

These US names await review.

The [ring effect](../../../src/game/effects/ground/impact_ring_and_stomp.c) is class 0x31.
The two calls to its constructor both copy 0x30 bytes to +0x10,
starting with a world position. The next fields in the effect
are the size of the cross-section at +0x40, the distance from
the centre at +0x44 and the angle between segments at +0x48.
The constructor divides a full turn by the segment count.

[actor_create_stomp](../../../src/game/effects/ground/impact_ring_and_stomp.c) uses 13
segments, speed 43.2 and a life of 101 ticks, with fragment and
actor callbacks enabled. [actor_create_ground_impact](../../../src/game/effects/ground/actor_ground_impact.c)
uses 12 segments, speed 70.6 and a life of 40 ticks, with no
callbacks. The two local parameter types describe the same bytes.

## Expanding ring

The 0x368-byte fixed part is followed by the direction pairs, two
banks of five vertices per column and any extra bytes requested.
The first column is repeated, so there are segments + 1 columns.
The 0x408 in the allocation accounts for the fixed part and the
two extra columns. Each vertex is 16 bytes.

The draw and the emission loop both test squared distance from the
world origin in XZ against 10894295. The emitter field at +0x20
is the speed from the common parameter block. Its +1 and +0xC
bytes are the list group and key inherited by the child effect.

The actor test uses a 250-unit band with a 100-unit distance
adjustment. An unladen Fangy gets another 150 units of adjustment.
[Model 0x53](../../../src/game/effects/ground_effects_and_render_helpers.c) takes the script
path. The other eligible actors go through actor_take_hit.
The extra arguments passed through the callback tables are left
as declared. Some of the target functions ignore them.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C88D0` | `impact_ring_create` | Allocates the class, copies the parameters and fills a sine and cosine pair per segment. Reserves two vertex buffers with one extra copy of the first cross-section. |
| `func_150C8A68` | `impact_ring_update` | Advances the radius by speed times the time step. Grows and shrinks the profile, emits along the circumference and runs the optional update and check. |
| `func_150C8DB8` | `impact_ring_draw` | Builds five vertices per segment with colours from dust_get_color_at_z. Wraps the last direction to the first to close the ring. |
| `D_800A0500` | `gImpactRingProfilePoints` | Five pairs of radial offset and height in profile units. The greatest lift is 5. Both coordinates are multiplied by size. |
| `D_80088820` | `gImpactRingProfile` | A count of five and a pointer to the points. Both vertex loops advance by eight bytes per point. |
| `D_80088828` | `gImpactRingSetupDL` | The class start list loads the identity modelview and turns on texturing. |
| `D_80088848` | `gImpactRingEndDL` | The matching end list turns texturing off. |
| `D_80090924` | `gImpactRingTextureIds` | Source 67 used in the draw. One texture ID, 0xDC5. |
| `D_80088858` | `gImpactRingEmitCallbacks` | Selected during the loop over pending emissions. Each call gets a point on the circle and a byte angle. |
| `D_80088860` | `gImpactRingCheckCallbacks` | A zero result would expire the ring. The only entry is null and both constructors pass -1. |
| `D_80088864` | `gImpactRingUpdateCallbacks` | Called after emission with the ring and its previous radius. Stomps use entry zero. |
| `func_150C99B4` | `impact_ring_emit_sprite` | Entry zero creates a sprite with texture 0x26, velocity based on the ring speed and a random downward acceleration. |
| `func_150C9DC4` | `impact_ring_emit_fragment` | Entry one sets model 0x20 and scales the launch speed by the ring speed. Selects update 7. |
| `func_150CA07C` | `impact_ring_fragment_update` | Model update 7 integrates velocity and gravity and spins the fragment about all three axes. |
| `func_150C9BDC` | `impact_ring_check_actor_hits` | Tests 25 actor slots against the current radius. Applies hit 0x6000E or sets the script and movement state of Fangy. |

## Point generators

All four [point generators](../../../src/game/effects/beams/arc_point_callbacks.c)
use gArcPointCallbacks. A callback gets the mode and index,
point XYZ, origin XYZ, current angle, starting angle or heading,
radius and four forwarded arguments. The last is the event key
in the uses below. A zero return stops the loop. The existing
arc_run_point_callback uses mode 2 and random horizontal angles.
The line variant decrements a float and can take a final step
beyond the endpoint for fractional counts.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1514C2F0` | `arc_run_stepped_callback` | Adds a signed byte step to a byte angle after each point. Passes mode 1. |
| `func_1514C470` | `arc_run_line_callback` | Steps a point along the vector between two endpoints and passes mode 0. Uses the supplied floating-point count minus one as the divisor. |
| `func_1514C858` | `arc_run_vertical_callback` | Chooses a pitch in the given range for a fixed heading. Uses its sine for vertical displacement and its cosine for horizontal reach. Passes mode 3. |

## Stomp and impact marks

In [actor_ground_impact.c](../../../src/game/effects/ground/actor_ground_impact.c), the three
impact records give the texture, joint, local offset and the
base and range for alpha, growth ticks, size and growth rate.
The caller subtracts the randomised growth interval from the
timer to get the threshold used by the update.

The texture numbers are indices into
[gTextureSources](../../../src/game/data/game_data_80090150.c).
The array names give a use observed here. A texture may also
be used by other effects.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150CA930` | `stomp_emit_dust_ring` | Passes a count from 10 to 30, a radius from 170 to 229 and the full byte angle range to point callback 19. |
| `func_150CA9D0` | `stomp_quad_fade` | Quad update 12 caps alpha at eight times the timer in its last 32 ticks. All four stomp marks use it. |
| `func_150CAA04` | `arc_point_stomp_dust` | Point 19 makes a texture 0x29 sprite and copies a damping factor of 0.95100003 into four extra bytes. |
| `func_150CAC28` | `stomp_dust_update` | Sprite update 9 multiplies X and Z velocity by that factor once per tick. |
| `func_150CADD0` | `arc_point_stomp_fragment` | Point 20 creates model 0x20 at the sampled point with a random pitch, gravity and spin. Uses model update 4. |
| `func_150CB008` | `stomp_fragment_update` | Model update 4 advances position, vertical speed and rotation. |
| `func_150CC638` | `ground_impact_mark_update` | Second beam update 24 grows both dimensions while the timer is above the stored limit. Caps alpha in the last 32 ticks. |
| `func_150CC6B8` | `arc_point_ground_impact_dust` | Point 17 creates a texture 0x29 sprite and appends the factor 0.901. |
| `func_150CC8D4` | `ground_impact_dust_update` | Sprite update 8 applies the appended factor to horizontal velocity each tick. |
| `func_150CCA7C` | `arc_point_ground_impact_fragment` | Point 18 launches model 0x20 with model update 3 and passes through the event key. |
| `func_150CCCB4` | `ground_impact_fragment_update` | Model update 3 integrates gravity, position and rotation. |
| `D_80090860` | `gGroundDustTextureIds` | Texture 0x29, shared by the stomp and ground impact dust callbacks. One ID, 0x721. |
| `D_80090948` | `gGroundImpactTexture77Ids` | Texture 77 from ground impact row 2. One ID, 0x126F. |
| `D_8009094C` | `gGroundImpactTexture78Ids` | Texture 78 from ground impact rows 0 and 1. One ID, 0x1270. |
| `D_80090958` | `gStompQuadTexture81Ids` | First of four flat quads in actor_create_stomp. One ID, 0x126A. |
| `D_8009095C` | `gStompQuadTexture82Ids` | Second stomp quad. One ID, 0x126B. |
| `D_80090960` | `gStompQuadTexture83Ids` | Third stomp quad. One ID, 0x126C. |
| `D_80090964` | `gStompQuadTexture84Ids` | Fourth stomp quad. One ID, 0x126D. |

## Cutscene actor bursts

The [cutscene dispatcher](../../../src/game/cutscenes/cutscene_events.c) passes
the actor and scene index to [the model switch](../../../src/game/effects/particles/particle_rings_and_actor_bursts.c).
Models 0x13 and 0x23 share a trail ring and sound. Model 0x54 is
[Buga the Knut](../../../src/game/effects/ground_effects_and_render_helpers.c). Its
[ground burst](../../../src/game/effects/ground/buga_ground_burst.c) has its own
callbacks, separate from the footstep handlers.

For model 0x1E, [the edge emitter](../../../src/game/effects/actors/shed_pieces_and_edge_trails.c)
transforms all three [point tables](../../../src/game/data/game_data_8009FF40.c)
through the same joint matrix. Its first line uses direction pair
2 and its second line uses pair 3. The direction is passed in
argument 14 of the callback.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15171BF4` | `cutscene_emit_actor_burst` | Actor branch of command 0x28. Tests the model at +4 and forwards the scene index to the selected burst. |
| `func_150CDBB0` | `buga_emit_ground_burst` | Model 0x54. Finds the ground beneath the actor and emits two rings of points at radii 251 and 290. |
| `func_150CDCF4` | `arc_point_buga_burst_dust` | Point 23 launches a texture 0x29 sprite with update 10 and a horizontal damping factor of 0.95091. |
| `func_150CDF10` | `arc_point_buga_burst_fragment` | Point 24 launches model 0x20 with update 8. |
| `func_150BD740` | `actor_emit_edge_trails` | Model 0x1E. Transforms four corners and two sets of direction points, then samples two adjacent edges with callback 13. |
| `D_8009FF40` | `gEdgeTrailCorners` | Four corners of a square at Y 3. Connects 2 to 3 and 3 to 0. |
| `D_8009FF70` | `gEdgeTrailDirectionStarts` | Four edge centres at Y 3. Their transformed coordinates are subtracted from the outer points. |
| `D_8009FFA0` | `gEdgeTrailDirectionEnds` | Points at Y 139 and radius 360. Together with the centres they give an upward and outward direction. |
| `func_150BD954` | `arc_point_edge_trail` | Point 13 creates a trail with texture 9. Multiplies all three direction components by the same random scale to get velocity. |
| `func_150BDB3C` | `edge_trail_fade` | Second trail update 11 caps the alpha of the motion record at eight times the timer. |

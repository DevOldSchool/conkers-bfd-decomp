# Slingshot bands

[Names and their evidence](README.md)

These US names await review.

[player_dispatch_context_action](../../../src/game/players/player_aim_and_actions.c)
selects the first two rows of `gHeldItemActionAnimations` for actions
2 and 19. They share the draw, aim and put-away animations 0x138,
0x3E and 0x139. Their fire animations are 0x3D and 0xD9.
[attachment_check_allowed_animation](../../../src/game/actors/actor_attachments.c)
groups those five with 0x41 when excluding attachment 0x11.

The slingshot identification combines those animation phases and
the shape of the moving geometry. To check in play, follow actor
zero as the slingshot is drawn and fired. Watch the animation ID
and vertex zero through frames 7 and 21 of the release.
[actor_draw_all](../../../src/game/actors/actor_draw_and_pose.c) calls the
[band renderer](../../../src/game/weapons/slingshot_bands.c) for actor zero.
It requires one of the two actions and attachment 8. That attachment
supplies the color. The four fork vertices use matrix 4 and the
common end moves between the midpoint of the fork and an offset on
joint 9. The two triangles use indices 0,1,2 and 0,3,4.

## Setup and drawing

In [the vertex array](../../../src/game/data/game_data_80084300.c),
the texture coordinates at the common end differ by 32 texels
horizontally from both edges of each fork. The tip snaps to joint 9
during aim, from frame 36 of 0x138 and after frame 21 of either
release. Otherwise it approaches the transformed midpoint. The
blend is one for the early draw, put-away and the interval after
frame 7 through frame 21 of the release, and 0.7 by default.
In US bank 15 entry zero, animation route 312 adds attachment
set 8 at time 22. Route 313 removes it at time 36. The set
references bank 9 entry 17, the orange gloved hand in
[model inspection](../../../config/model-inspection.json).
Check the action records with
[model_attachment_events.py](../../../scripts/model_attachment_events.py).
The hand supplies color to the separate band geometry.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15004D50` | `slingshot_init_band_vertices` | Starts with five writable vertices. Allocates and copies another 0x50 bytes per extra view. |
| `func_15036570` | `slingshot_update_band_anchor` | Updates vertex zero using animation and frame. The joint 9 offset is also its initial local position. |
| `func_150368C4` | `slingshot_draw_bands` | Copies RGB from vertex 48 of the attachment, updates the anchor and emits both textured triangles. |
| `D_80084300` | `gSlingshotBandVertices` | Five vertices. Vertices 2 and 3 have Z equal to 60 and give the midpoint used for the slack position. |
| `D_80084350` | `gSlingshotBandSetupDL` | Six commands enabling texture, setting geometry and shade modulation and selecting opaque depth-buffered rendering. |
| `D_800903B8` | `gSlingshotBandTextureIds` | The single frame is runtime ID 0x50D. |
| `D_800903BC` | `gSlingshotBandTexture` | The renderer loads this 32 by 16 RGBA16 strip after the lighting commands. |

## Overlapping addresses

Compare the stores in [slingshot_band_init.c](../../../src/game/weapons/slingshot_band_init.c)
with the signed halfword loads and stores in the updater. These
views of memory overlap. The renderer returns before writing a
position for any positive actor index. The extra pointers are not
assumed to survive an update for actor zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800C3FC0` | `gSlingshotBandVertexSets` | The initializer stores the original array at index zero and copies in later entries. The draw path reads index zero. |
| `D_800C3FC4` | `gSlingshotBandAnchorPositions` | Signed halfword triples at six-byte intervals. The first triple begins at the address of the second pointer. |

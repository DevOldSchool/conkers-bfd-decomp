# Model triangle offsets, vertex color ramps and joint animation

[Names and their evidence](README.md)

These US names await review.

The [bank 1 loader](../../../src/game/models/model_resources.c) and
[batch builder](../../../src/game/levels/level_geometry.c) use different units.
Vertices occupy 16 bytes. A batch holds a vertex pointer, a vertex
count and a matrix index. A triangle holds three byte offsets from
the model vertex base. The [platform code](../../../src/game/actors/actor_draw_and_pose.c)
adds the offsets back to that base before looking up the batches.

## Model geometry

The [model release](../../../src/game/actors/actor_spawning_and_shots.c) frees the
triangle triples. The [surface query](../../../src/game/collision/ground_queries_and_spatial_tree.c)
subtracts the per-model pointer from a hit pointer to recover the
triangle index. The maintained assembly keeps its address labels.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800C57A0` | `gModelVertexCounts` | The loader takes the bytes after the 0x38 header up to the offset table or display lists, then shifts right four. Representation buffers use this count times 0x10. |
| `D_800C5918` | `gModelTriangleCounts` | Counts one, two or four for the three triangle instruction families. The batch builder allocates one triple of signed words per triangle. |
| `D_800C5EF8` | `gModelVertexBatchCounts` | Records the number of runs after merging adjacent loads that use the same matrix. The platform path stops its search at that number. |
| `D_800C6070` | `gModelTriangleOffsets` | One pointer per model. The load cache holds byte offsets after subtracting the header. Each triangle copies three cache entries in command order. |

## Vertex color

The [ramp code](../../../src/game/rendering/actor_vertex_colors.c) selects the
active representation and frame at the offsets of representationIndex
and representationVertices in [Actor](../../../include/types.h).
The [texture update](../../../src/game/actors/actor_movement_combat_and_animation.c) passes four
weights for 0x3A and one shared fade for 0x54.

The sample calculation has no endpoint clamp. A weight of one
can select the final sample while the expression still reads the
next one. The names describe the indexing without changing the
table sizes or assuming another sample exists.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1501B660` | `actor_apply_vertex_color_ramps` | Reads the group from bits 8 through 14 of the vertex flags. Interpolates adjacent RGB samples with one weight per group or one shared weight. Leaves alpha alone. |
| `D_80084040` | `gVertexColorRamps` | Five pointers selected by the one-based group minus one. The first two point to the same four colors. |
| `D_80096920` | `gVertexColorRampLengths` | The interpolation interval is one divided by the selected length minus one. Lengths are 4, 4, 3, 3 and 2. |
| `D_80096928` | `gVertexColorRamp1And2` | Four RGB triples for groups 1 and 2. Orange, red and two white samples. |
| `D_80096934` | `gVertexColorRamp3` | Three RGB triples for group 3. Green falls from 90 to 30 before the white sample. |
| `D_80096940` | `gVertexColorRamp4` | Three RGB triples for group 4. The first two have red 180, followed by white. |
| `D_8009694C` | `gVertexColorRamp5` | Two RGB triples for group 5, white then red. |
| `D_800860F0` | `gModel3AColorAngleSteps` | The four phase increments used to update the four cosine weights for model 0x3A are 4, 6, 4 and 5. |

## Model animation state

Compare the [joint update](../../../src/game/animation/actor_joint_adjustments.c),
[command builder](../../../src/game/animation/actor_joint_commands.c) and
[three callbacks](../../../src/game/effects/beams/lightning_beam_and_actor_glow.c). The actor base
and the shared model animation state are distinct.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC298` | `gModelAnimationState` | Cleared in actors_reset. The model scroll loop shares the spin, scroll, color angles, timer and fade across actors. The final two angles feed the model 0x7B updates. |
| `D_800CC354` | `gFirstActorAnimationId` | gActors plus 0x84, the first animation ID. The 0x7B command writer indexes by the 0x32C actor stride. A separate test compares actor zero's animation with 0x4B. |
| `D_80088B00` | `gModel7BScaleSteps` | Phase increments 720, 2000 and 3000. The low two flag pairs select the rate, with mask 0xC taking priority over mask 3. |
| `func_150F1A00` | `model_7b_scale_joint_62` | The post-matrix switch selects ID 0x7B. Adds the scaled tick count to the phase and multiplies the 3 by 3 basis of matrix 0x3E by a cosine scale from 0.9 to 1.25. |
| `func_150F1B48` | `model_7b_append_joint_angles` | The command switch selects ID 0x7B. Animation 0x21 decreases the angle, other animations increase it. Writes the same value at six offsets starting at 0xB2 with stride six. |
| `func_150F1CB0` | `model_7b_update_textures` | The scroll loop calls this for 0x7B. Animation 0x14 selects the first texture, the two flag pairs select the second with the same precedence as the scale step. |

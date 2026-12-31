# Placed mesh views

[Names and their evidence](README.md)

These US names await review.

The [mesh updates](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) read the vertex
count, two writable buffers, source vertices and packed settings at
the corresponding offsets in [PlacedObject](../../../include/types.h).
The views stay separate because each update uses different state
starting at 0x7C.

- The neighboring placements supply the two Z angles. The mesh keeps
  both previous angles to detect a change.
- Actor scroll uses the reference actor's X and Z position. Linked
  scroll follows a placement ID and reads an angle through its link.
- The wave stores four bytes of original S and T coordinates per
  vertex. Its next two words go to the [texture animator](../../../src/game/placed_objects/placed_object_texture_animation.c),
  which packs the command indices into one and direction and position
  into the other. The wave adds the cosine component to S and the
  sine component to T.
- Texture rotation uses a separate coordinate copy and advances its
  phase by the signed low half of the settings word times 0.01 per tick.
- The right-angle swing increments acceleration, then velocity, then
  the Z angle. At 90 degrees a separate phase drives the wobble.
  The sway update reads the health word from script 0xBA at 0x1FE4.

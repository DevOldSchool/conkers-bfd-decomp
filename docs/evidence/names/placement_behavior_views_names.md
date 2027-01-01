# Placement behavior views

[Names and their evidence](README.md)

These US names await review.

The [behavior table](../../../src/game/data/game_data_80088C90.c)
has 89 rows. [Level loading](../../../src/game/placed_objects/placed_object_loading.c) and
[the event command](../../../src/game/events/event_placed_object.c) copy the update
and contact pointers and the contact scope into the placement. The
declaration names follow the 82 update and five contact functions.
The two declarations in the shared header keep their unnamed arguments.

The partial views line up with [PlacedObject](../../../include/types.h).

- The [clock](../../../src/game/levels/frontend_clock.c) updates the Z angles
  of two consecutive placements. Each update sets both Z spin rates.
- The [hinge](../../../src/game/placed_objects/placed_object_doors_and_vertices.c) packs a timer and
  control bits into 0x7C, followed by acceleration and speed. The
  vertex transform in that unit reads the Y angle and selects groups
  using the model index.
- The [door](../../../src/game/placed_objects/placed_object_follow_and_sink.c) caches the first panel's
  X and Y in one word. The two halves of its progress word move the
  vertical pair and the horizontal pair, each in 13 steps.
- The [cavern mesh](../../../src/game/levels/bronto_cavern_and_impact_debris.c) builds a translation
  along Y. Its other matrix uses three rotation angles, three scales
  and the placement's X, Y and Z. Each output vertex is 16 bytes.
- The [linked tile update](../../../src/game/placed_objects/cog_land_gears.c) finds the
  command whose first byte is 0xF2. The [SDK](../../../lib/ultralib/include/PR/gbi.h)
  identifies it as `G_SETTILESIZE`. The low 12 bits of its first
  word hold the upper left T coordinate. This value depends on
  another placement's Y position.
- The [camera test](../../../src/game/levels/haunted_house_visibility.c) sets the low
  bit of the flags byte at 0x4F according to camera Z. The test
  alone does not say what the bit controls.

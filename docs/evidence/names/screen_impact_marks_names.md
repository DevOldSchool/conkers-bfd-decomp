# Screen impact positions and overlap tests

[Names and their evidence](README.md)

These US names await review.

[Actor effect 1](../../../src/game/zones/zone_triggers.c) skips slot 255.
For a valid slot [the zone roll](../../../src/game/weapons/tracer_streams_and_blasts.c)
tries a mark with probability 0.0042. The second draw selects a
free position below 0.75000006 or a screen edge otherwise.
The sound, shake and rumble run even if the mark is rejected.

[The screen effect constructor](../../../src/game/effects/screen/screen_effects.c)
uses the supplied list of two event selectors, 4 and 5, to reject
an overlap with either kind of mark. Both event callbacks are null.
The free mark uses selector 4 and texture 0x44. It sets flag 0x40,
which hides it during cutscenes. The edge mark uses selector 5.
In both packets byte 0x23 controls intensity.

## Screen placement

The origin is the centre of the rectangle. For the first two edges
the random Y coordinate spans -80 to 80. For the other two, X spans
-130 to 130. The screen drawing code reverses the texture step in
S for mask 0x02 and in T for mask 0x04.

| Choice | Fixed coordinate | Texture | Flip |
| --- | --- | --- | --- |
| 0 | X = 145 minus half size | 0x48 to 0x4A | S |
| 1 | X = half size minus 145 | 0x48 to 0x4A | none |
| 2 | Y = 110 minus half size | 0x45 to 0x47 | T |
| 3 | Y = half size minus 110 | 0x45 to 0x47 | none |

[Player death](../../../src/game/players/player_death_and_respawn.c) also asks for four
to six marks in the slot-zero case in `LEVEL_W2_OUTSIDE_MOLEHOLE`.
This path skips the overlap test. Tick 16 reads the sampled XY
pairs at payload offset 0x10 after the rate, fraction, count and
index. It waits for the accumulated value to exceed one, pans the
sound by X and ends the timer at the last point.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150E7290` | `zone_try_screen_impact` | Tests the chance, picks a point or an edge, then plays sound 0x360 and sends the slot to the shake effect. |
| `func_150E76D0` | `screen_impact_mark_create_at_edge` | Chooses one of four edges, clears both flip bits and sets the one needed by the chosen edge. |

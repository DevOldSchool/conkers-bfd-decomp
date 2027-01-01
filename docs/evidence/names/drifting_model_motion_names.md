# Drifting model motion and emitters

[Names and their evidence](README.md)

These US names await review.

[drifting_model_create](../../../src/game/effects/scenery/drifting_models.c) installs both updates and event set 8 from the [model effect tables](../../../src/game/effects/model_effects.c). It copies 40 bytes at offset 0x170 containing the travel time, centre, angular motion, orientation, radius and flags. Travel time is distance times inverse speed. The live path through update 22 has no explicit return value.

The camera emitter uses a 12-byte timer payload with a camera, fractional count, condition index and row. The [zone emitter](../../../src/game/effects/twin_jets_zone_lights_and_million_display.c) stores zones 35 and 34 and a fractional count in the same space. It always uses row 1 and requests distance fading and sound. Its fade is zero below 500 units and reaches full opacity at 1200. The low half of the sound word holds the requested ID and the high half receives the playback handle.

## Model callbacks

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F48D0` | `drifting_model_update` | Model update 22 advances the centre along the velocity vector, offsets the visible position by the polar components and integrates all three rotation rates. |
| `func_150F4A38` | `drifting_model_update_fade_and_sound` | Second update 7 sets opacity from camera distance when bit 0 is set. With bit 1 set and bit 2 clear it updates an existing sound pan at any distance or starts playback below 200 units. |
| `func_150F4CFC` | `drifting_model_event` | Model event slot 8 handles 0x4E by clearing the first update index, enabling the fade and blocking sound updates. Event 0x4F destroys the effect. |

## Choice rows

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800A19F0` | `gDriftingModelKinds0` | Row 0 supplies three model indices to the camera emitter. |
| `D_800A19F8` | `gDriftingModelScales0` | Each of the three models in row 0 has a unit scale multiplier. |
| `D_800A1A04` | `gDriftingModelKinds1` | Both the zone emitter and a camera emitter selecting row 1 pick from sixteen model indices. |
| `D_800A1A24` | `gDriftingModelScales1` | The same random index selects one of sixteen multipliers before each emitter applies its scale range. |

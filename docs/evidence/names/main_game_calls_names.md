# Main calls into GAME

[Names and their evidence](README.md)

These US names await review.

The [GAME map](../../../config/symbols/game-us.txt) records the
entry points at 0x15xxxxxx. A jump from main supplies its own high
nibble, giving 0x85xxxxxx in the main link. The low 28 bits select
the same instructions. The names refer to the existing GAME bodies.

## Sound playback and paths

| Was | Name | Evidence |
| --- | --- | --- |
| `func_850ADA20` | `random_u32_main` | The [body](../../../src/game/math/random_and_approximate_length.s) at 0x150ADA20 is `random_u32`. The [GAME declarations](../../../include/game_functions.h) already own that name. The `_main` entry takes no arguments and supplies [sound playback](../../../src/main/init_EB00.c) with random delays and sound choices. |
| `func_850AD900` | `vector_dot` | The [body](../../../src/game/math/vector_dot_and_magnitude.s) at 0x150AD900 multiplies corresponding components and adds the products. [Path attenuation](../../../src/main/init_A420.c) calls it three times with the direction and relative position. |
| `func_850AD930` | `vector_magnitude` | The [body](../../../src/game/math/vector_dot_and_magnitude.s) at 0x150AD930 takes the square root of the sum of the squared components. [The same path](../../../src/main/init_A420.c) measures the direction twice. |
| `func_850AD960` | `math_approximate_distance` | The [body](../../../src/game/math/approximate_distance.s) at 0x150AD960 estimates the distance between two points in the plane. [Attenuation](../../../src/main/init_A420.c) compares X and Z with the origin at 0x8000A464 and 0x8000A4FC. |
| `func_850AD9A0` | `math_approximate_length` | The [body](../../../src/game/math/random_and_approximate_length.s) at 0x150AD9A0 takes three differences. [The other attenuation path](../../../src/main/init_A420.c) passes X, Y and Z at 0x8000A478. |

## Entry and display

| Was | Name | Evidence |
| --- | --- | --- |
| `func_85007830` | `game_main` | The [body](../../../src/game/entrypoint.c) at 0x15007830 is the [main thread](../../../src/main/init_1050.c) call at 0x80001404 after initialization. |
| `func_85015FBC` | `views_set_layouts_main` | The [body](../../../src/game/rendering/multiplayer_view_layouts.c) at 0x15015FBC is `views_set_layouts`. The main map also lists its GAME address. The `_main` name selects the main call at 0x80003A68, which passes the screen width and height from [video setup](../../../src/main/init_39C0.c). |
| `func_85042D50` | `hud_init_layouts` | The [body](../../../src/game/ui/hud_layouts_and_ring_buffer.c) at 0x15042D50 clears the HUD layout head. [Temporary memory cleanup](../../../src/main/init_3C40.c) calls it at 0x80004334. |
| `func_8515FDA0` | `colour_framebuffer_run_effects` | The [body](../../../src/game/effects/colourframebuffer.c) at 0x1515FDA0 takes the completed framebuffer from [the graphics scheduler](../../../src/main/init_49E0.c) at 0x8000505C. |

## Music and sound

| Was | Name | Evidence |
| --- | --- | --- |
| `func_85178EFC` | `rain_set_mode` | The [body](../../../src/game/effects/scenery/rain.c) at 0x15178EFC resets the rain state for mode 2. Both [front end cue paths](../../../src/main/init_B1B0.c) pass 2, at 0x8000C3F0 and 0x8000C42C. |
| `func_850C851C` | `texture_swings_set_target` | The [body](../../../src/game/levels/dino_arena_texture_swings.c) at 0x150C851C sets the target for the texture swings. [The music update](../../../src/main/init_B1B0.c) passes the cue value minus one at 0x8000BC98. |
| `func_8510F8CC` | `material_get_kind` | The [body](../../../src/game/collision/ground_queries_and_spatial_tree.c) at 0x1510F8CC returns the low five bits of the material. [Surface sound selection](../../../src/main/init_EB00.c) calls it at 0x80011ECC. |
| `func_8502B9B4` | `asset_get_path_load_size` | The [body](../../../src/game/system/asset_directory.c) at 0x1502B9B4 walks an asset path to get its load size. [Audio setup](../../../src/main/init_8180.c) asks for the size of path 0x17, 0 at 0x8000824C. |
| `func_85016170` | `mp3_init_playback` | The [body](../../../src/game/audio/mp3_playback_init.c) at 0x15016170 clears the playback state and allocates buffers from the heap passed by [voice setup](../../../src/main/init_12560.c) at 0x80012590. |

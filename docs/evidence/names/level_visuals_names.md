# Cog Land lighting and the two scrolling tiles

[Names and their evidence](README.md)

These US names await review.

The [Cog Land initializer](../../../src/game/levels/level_init_cog_land.c) copies the current lighting after making the ropes and placing the emitters. Each copy widens a byte to a float. These names describe the source and time of the copies. No direct C reader establishes a later use.

Timer expiry callback 1 reads the [drip payload](../../../src/game/effects/liquids/drip_sprites.c) immediately after the 0x28-byte timer. The emitter has three signed coordinates, an impact height and a mode. Mode 1 requests a ripple on impact, while mode 2 also makes the falling sprite but skips the ripple. A height of -10000 overrides the mode and places the impact 200 units below the start.

The scene header's initializer is row 11. Its level update is [row 8](../../../src/game/placed_objects/cog_land_gears.c), which reads the camera position for the current view. The camera update is a separate callback.
The upper music region tests integer camera coordinates. Y must be at least 2301 and horizontal distance from (-2418, 1775) must be strictly below 1200. Only a change of region sends the transition calls. The strip emitter uses the same center with a radius of 900 and requires Y below 1583.

## Cog Land

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800DCDA4` | `gCogLandInitialAmbientRed` | Copies the red channel of gAmbientLightColor. |
| `D_800DCDA8` | `gCogLandInitialAmbientGreen` | Copies the green channel of gAmbientLightColor. |
| `D_800DCDAC` | `gCogLandInitialAmbientBlue` | Copies the blue channel of gAmbientLightColor. |
| `D_800DCDB0` | `gCogLandInitialDirectionalAmbientRed` | Copies the red channel of gDirectionalAmbientColor. |
| `D_800DCDB4` | `gCogLandInitialDirectionalAmbientGreen` | Copies the green channel of gDirectionalAmbientColor. |
| `D_800DCDB8` | `gCogLandInitialDirectionalAmbientBlue` | Copies the blue channel of gDirectionalAmbientColor. |
| `D_800DCDBC` | `gCogLandInitialDirectionalLightAmount` | Copies gDirectionalLightAmount. |
| `D_800DCDC0` | `gCogLandInitialDirectionalAmbientAmount` | Copies gDirectionalAmbientAmount. |
| `D_800887F4` | `gCogLandUpperMusicActive` | The view entering the upper cylinder starts the music transition and sets the flag. Leaving reverses the transition and clears it. |

## Tile origins

[Poo Boss](../../../src/game/levels/poo_boss_and_cutscene_markers.c) and [U Bend](../../../src/game/levels/u_bend_and_split_spray.c) use level update rows 20 and 19. The draw function emits two G_SETTILESIZE commands. The SDK's gDPSetTileSize puts upper left S and T in the first word of command 0xF2. The tile numbers in the second words are 0 and 1. The [level draw](../../../src/game/rendering/level_draw.c) calls this for Poo Boss. The [placed object draw](../../../src/game/placed_objects/placed_object_update_and_draw.c) calls it when effect flag 0x200 is set.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088890` | `gLevelTile0ScrollS` | Bits 7 to 18 supply the upper left S coordinate of tile 0. Poo Boss adds 26 per tick and U Bend adds 40. |
| `D_80088894` | `gLevelTile0ScrollT` | The low 12 bits after the shift supply T for tile 0. The two updates subtract 28 and 66 per tick respectively. |
| `D_80088898` | `gLevelTile1ScrollS` | Supplies S in the second command. Poo Boss subtracts 28 per tick and U Bend subtracts 8. |
| `D_8008889C` | `gLevelTile1ScrollT` | Supplies T in the second command. U Bend adds 92 per tick and Poo Boss leaves it alone. |

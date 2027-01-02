# Scene model and particle sources

[Names and their evidence](README.md)

These US names await review.

The two model aliases follow from the array bases and the indices used by the loaders. [Shared model loading](../../../src/game/models/shared_models.c) stores a pointer for each id. The third level list is independent of the tree path switch. For the blood lines the [receiving routine](../../../src/game/effects/blood.c) subtracts the start point from the end to get the direction.

## Level geometry

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800BEAAA` | `gLevelTreeDrawEnabled` | [game_main](../../../src/game/entrypoint.c) sets this byte before starting the game loop. In [level_draw](../../../src/game/rendering/level_draw.c) it enables the path that tests gCollisionTreesReady and handles the secondary list. With the byte clear, the primary list can still be submitted directly. |
| `D_800B0E08` | `gLevelThirdDisplayList` | Alias of gLevelDisplayLists[2]. [level_load_model](../../../src/game/levels/level_model_and_collision.c) fills the first four slots from the model command pointers. After the lights, level_draw submits this slot if present. |
| `D_800E03E0` | `gActionMarkerModel` | [The marker](../../../src/game/ui/action_markers.c) loads and releases shared model 0xA6. Its draw routine takes the display list from the first word of this model pointer at gSharedModels + 4 times 0xA6. |

## Particle choices

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008CB14` | `gEffectTextureSource50` | [death_drip_expire](../../../src/game/camera/windmill_camera_and_death_drips.c) uses the pointer at byte 0xC8 of [gEffectTextureSources](../../../src/game/effects/effect_dispatch_and_lifetime.c). That entry points to gDeathDripBurstTexture. |
| `D_8008F8D0` | `gGroundBitIntensity` | [The arc point callback](../../../src/game/effects/ground/ground_bits_ring.c) assigns the same byte to red, green and blue. The selector also chooses between the two shot impact textures. |
| `D_800A9DF0` | `sBloodJointLines` | [actor_create_blood_from_row](../../../src/game/effects/actors/actor_blood_row.c) uses one of 27 JointLine records. It applies that row's joint matrix to both endpoints and passes them to blood_create_along_direction. |

# Scenery visibility and deformation

[Names and their evidence](README.md)

These US names await review.

[Placed object drawing](../../../src/game/placed_objects/placed_object_update_and_draw.c) and [visibility decoding](../../../src/game/collision/ground_queries_and_spatial_tree.c) identify the view arguments. Two separate level initializers set up the camera test and the hit callback.

## Level paths

Follow the pointer in [level_init_haunted_house.c](../../../src/game/levels/level_init_haunted_house.c) and [haunted_house_visibility.c](../../../src/game/levels/haunted_house_visibility.c). Trace the callback from [level_init_outside_molehole.c](../../../src/game/levels/level_init_outside_molehole.c) through the [bullet hit path](../../../src/game/weapons/bullet_motion_and_hits.c) to [level_update_outside_molehole.c](../../../src/game/levels/level_update_outside_molehole.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F33F8` | `haunted_house_update_leaf_visibility` | The level-specific step follows row decoding. With camera Z below -2100, it sets this view's bit above Y 840 and clears it at or below 840. Otherwise it leaves the decoded value alone. |
| `D_800D9A40` | `gHauntedHouseLeafViewMask` | After selecting collision layer zero the Haunted House initializer stores the spatial leaf at (0x1500, 0x700). The view update reads and changes one bit of the pointed halfword. |
| `func_150EA904` | `outside_molehole_bullet_hit_object` | The Outside Molehole initializer installs this as gBulletHitObjectCallback. The shot path passes the contact and an object index. For ID 0xE0 the callback sets the low two state bits to 3. |

## Deformation

In [placed_object_texture_deformation.c](../../../src/game/placed_objects/placed_object_texture_deformation.c) the phase advances by its step times the frame ticks. The amplitude drops on wrap and on crossing 0x81, by a factor of 0.5 below the threshold and 0.8 otherwise. The vertex values approach the current sine target at individual rates. Each random phase selects one of four lanes by its low two bits. The packed lane phases advance by one to four each frame. The low byte at 0x3C supplies scale and the high halfword supplies radius.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1511A7C0` | `placed_object_restart_deformation` | State 3 requests this reset. It clears every vertex displacement, enables the sine wave and sets amplitude 260, damping threshold 100, phase zero and step 7. |

## Empty hooks

[The frame path](../../../src/game/system/game_main_loop.c) and the placed object branches establish the calls into [framebuffer_and_draw_hooks.c](../../../src/game/placed_objects/framebuffer_and_draw_hooks.c). They do not establish what the hooks once drew.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1511FC20` | `frame_buffer_index_noop` | The frame path supplies gFrameBufferIndex between scenery update and motion trail update. This hook returns immediately. |
| `func_1511FC2C` | `placed_object_draw_effect_with_param_noop` | Effect flags 1 and 0x10 pass the display list, adjusted position, an extra float and the view. One path uses the Y angle. Both return the same display list. |
| `func_1511FC44` | `placed_object_draw_effect_noop` | Flag 0x20 passes the display list, adjusted position and view. The function returns the input list unchanged. |

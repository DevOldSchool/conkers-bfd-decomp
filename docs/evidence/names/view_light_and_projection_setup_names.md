# Level music and view setup

[Names and their evidence](README.md)

These US names await review.

[Game startup](../../../src/game/levels/level_start.c) calls two helpers in [level_music_and_views.c](../../../src/game/levels/level_music_and_views.c). The second helper is also used by [views_init](../../../src/game/rendering/view_render_setup.c).

## Level setup

The initial color clear covers all four slots. The allocation and projection reset loops end at gViewLastIndex inclusive. They touch every third float of gViewPendingFieldOfView and every second float of gViewPendingClipPlanes.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15000090` | `game_release_stopped_music` | game_start_at_level calls this wrapper after bots_reset. Its only action is music_release_stopped. |
| `func_150006E0` | `views_init_level_lights_and_planes` | Loads the scene header's near and far planes, resets tint and per-view colors, allocates eleven lights per active view and initializes both ambient buffers to white. It cancels pending field-of-view and clip changes. |

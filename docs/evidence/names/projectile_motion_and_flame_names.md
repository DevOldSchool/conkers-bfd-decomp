# Projectile motion and distant flame callbacks

[Names and their evidence](README.md)

These US names await review.

The [actor state table](../../../src/game/actors/actor_and_player_updates.c) and the two
[beam update tables](../../../src/game/effects/quad_and_beam_effects.c) refer to routines in
[the same unit](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c). The actor names describe
the motion and effects common to those states. They do not identify a
particular model.

For the distant flame, compare the callback settings in the emitter with
[flame_create](../../../src/game/effects/fire/flame_effects.c). The beam occupies 0x110
bytes, its motion record follows for 0x50 bytes and the extra word stores
the angle used to position the flame. The emitter's own four floats at
0x28 supply a position in one path and an accumulator in the other.

## Actor movement and impact

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C3230` | `actor_update_timed_attachment` | State 38 follows a parent, selects animation by the parent's pose and counts down the word at 0x2E4. It reports a danger area in multiplayer and passes the owner, position and parent index to the release effect. |
| `func_150C3574` | `actor_update_rolling` | State 24 derives speed from displacement and pitches the model by the direction of travel. Carrying forces zero speed. Channel 2 follows speed and stops near rest. |
| `func_150C3994` | `actor_update_spinning_projectile` | States 19 and 20. The first tick sets the attack window and spin. Pitch increases as the rate decays. Landing after the delay, a hit or depleted health produces the impact and removes the actor. |
| `func_150C1660` | `projectile_emit_trail_arc` | The state handler supplies the launch position and event key. The wrapper visits 25 points at radius 80 with byte angle step 3 and callback 2 in gArcPointCallbacks. |
| `func_150C3D5C` | `projectile_emit_impact` | Plays radial sprites, scattered particles and a short light at the actor position when the spinning projectile ends. |
| `func_150C3160` | `actor_scroll_tile_four` | actor_emit_tile_sizes routes IDs 0x89 and 0xBA here. Uses the remaining fraction at 0x2E4 and 0x2E8 to emit one tile-size command for tile 4. The next vertical offset derives from this frame's horizontal offset. |

## Distant flames

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C308C` | `distant_flame_check_view` | Slot 20 of gBeamEffectUpdateCallbacks. Shortens the timer to five when the camera is inside the radius or the angular difference exceeds 0.4 radians. |
| `func_150C2FCC` | `distant_flame_shrink_and_move` | Slot 25 of gBeamEffectUpdateCallbacks2. Shrinks the width and height by their value times the shrink rate, integrates vertical position and velocity and stops below size 10. |

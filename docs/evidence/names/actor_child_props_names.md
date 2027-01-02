# Child actors and projectile attachment

[Names and their evidence](README.md)

These US names await review.

The [state dispatch](../../../src/game/actors/actor_and_player_updates.c) selects
[these updates](../../../src/game/actors/actor_death_and_projectiles.c) by interaction
state. Parent and platform references are one-based. Animation
and model IDs use their own tables.

## Parent and animation

Check [bank 1](../../../config/model-inspection.json) for the
model numbers. Model 65 is the anvil. Models 29, 110 and 47
are crossbows. The respective parent animation pairs are
0xC4 and 0xC7, 0xFB and 0xFC, and 0x2C8 and 0x2C9. The
attachment requests use set 57 for the first crossbow and
81 for the other two.

The [animation helper](../../../src/game/animation/animation_step.c) reads
the second actor's time but the first actor's duration. See
also the [call with the parent](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150548E4` | `platform_start_parent_script` | State 18. When a player stands on this actor and the parent is running script 1, selects script 2 or 3 and plays the paired sound on the parent. |
| `func_15054A0C` | `actor_remove_at_animation_end` | State 27. Requests removal at animation duration minus one, if an animation is present. |
| `func_1507C324` | `actor_sync_child_animation_time` | Copies the parent's animation time to the child and limits it to the child's last frame. Both animation pointers must be present. |
| `func_15054A94` | `actor_update_anvil_or_crossbow` | State 28. The anvil path checks the parent's animation. The three crossbow models have separate enter and hold animation pairs. |

## Projectiles

In the kind 0x42 path, a positive result from the sphere
test gives the joint plus one. The [attachment set table](actor_attachment_sets_names.md)
maps set 77 to object 50 in bank 9, labeled small knife.
The [attachment creator](../../../src/game/actors/actor_attachments.c)
places the source relative to the supplied joint. The update
removes the projectile after this call. The set number is
separate from the source actor's model and projectile kind.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1505528C` | `projectile_update_motion_and_hits` | State 33. Selects flight and impact behavior by kind, including a joint hit test, ground response and explosion effects. |
| `func_15055260` | `projectile_attach_knife_at_joint` | Passes attachment set 77, the hit target and joint to attachment_create_from_actor_transform. |

# Held actions, aim offsets and player animation

[Names and their evidence](README.md)

These US names await review.

The [action unit](../../../src/game/players/player_aim_and_actions.c) ties together the
attachment sets, actor extension, input and animation. Its local extension
view has the same offsets as [ActorExtension](../../../include/types.h).
In particular, 0x72 is the exclusion timer, 0x7A and 0x7B are the zone
index and instant action, and 0x19C counts down the held grenade fuse.
The narrow view of a fixed joint reads the integer half of the Y
translation at 0x1A.

## Equipment and action selection

[Script commands](../../../src/game/events/event_actor.c) 0x6C and 0x6D
select equipment by action. The sound lists are also described in
[the table evidence](../data-layout/game_rodata_tables.md).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15063404` | `player_equip_action_9` | The script passes action 9. Adds sets 29 and 30, makes 9 current and ready, starts animation 0x7F and sets the reload counter to 60. |
| `func_150634E4` | `player_unequip_action_9` | The matching script case for 9 removes both sets and clears the current action, stage and movement restrictions. |
| `func_15063570` | `player_equip_shotgun` | Script case 0x3B sets this action to ready and adds set 137. Shot requests for 0x3B call the shotgun muzzle functions. |
| `func_15063E84` | `player_try_action_transition` | On a grounded B press checks the current animation and stage. A nonzero action enters stage 1, zero starts stage 3. Returns the supplied animation or 999. |
| `func_150641D8` | `player_pick_attack_animation` | Starts with one of two animations. From either, a sufficient hit value allows the third. Turns toward the actor found in front and returns the animation or 999. |
| `func_15063C60` | `actor_find_child_by_id` | Searches the first 25 actors for an active entry with the requested ID and the caller's one-based index as parent. |
| `D_800996A0` | `gHeldItemActionAnimations` | Four animation numbers per action. The dispatcher chooses rows in order for 2, 19, 10 and 52. |
| `D_800996C0` | `gAction9SoundAnimations` | Passed with the actor and callback at 1000EFB4 from case 9. Three animations followed by zero. |
| `D_800996C8` | `gAction56SoundAnimations` | The same callback in case 0x38. Three animations followed by zero. |
| `D_800996D0` | `gAction27SoundAnimations` | Case 0x1B passes the two animations 0x1A4 and 0x350 with the terminating zero. Both are also parent-dependent choices. |

## Aiming and throws

The [projectile callback](../../../src/game/weapons/projectile_effect_dispatch.c) at
index 11 consumes the actor, position and one-based actor index.
The [impact path](../../../src/game/effects/actors/actor_impact_effects.c) checks the throw
stage after a player death. The view launcher uses the same 0x13C,
0x16C and 0x170 offsets as the shared view origin, yaw and pitch.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15063390` | `player_target_heading` | Calls math_heading with the X and reversed Z differences to the actor indexed by the player's byte at 0x222. |
| `func_150639BC` | `player_cpu_aim_yaw_error` | Subtracts the target heading from facing minus the aim offset, then clamps the signed result to ±16000. The controlled aiming path uses it instead of stick X. |
| `func_15063A38` | `player_update_held_aim_yaw` | When the supplied mask is held, integrates stick X or CPU error. Excess beyond ±9000 turns both facing and movement. Stores the clamped offset. |
| `D_800CC2B2` | `gActorAimYawTarget` | Reset for the actor, used as scratch during input and targeting, then approached by aimYawOffset in the animation update. |
| `D_800CC2B4` | `gActorAimYawDivisor` | The update multiplies the remaining difference by gActorTimeStep divided by this float. Defaults to 4, changes to 12 in held aiming and 16 for drunk movement. |
| `func_15063B64` | `player_explode_held_grenade` | Called on fuse expiry and death during a throw. With a held attachment, dispatches projectile effect 11 at joint 4 or the actor origin, removes the set and decrements a nonzero grenade count. |
| `func_15063FA0` | `player_throw_from_view` | Shot requests pass a kind to thrown_object_create. Launches from an offset relative to the view origin, with view angles or a direction to the stored aim point. |

## Animation choice and timing

The [player step](../../../src/game/players/player_movement_and_slopes.c) supplies the
heading, speed and tilt variables. The [animation update](../../../src/game/actors/actor_and_player_updates.c)
supplies the same blended speed in two argument slots. Its special
movement helper uses one for rates and the other for thresholds.
The drunk movement name follows the caller and observable stores.
It makes no claim about the removed heading calculation.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150649A0` | `actor_copy_animation_time` | Copies from the first argument's actor into the second when both animations exist. Clamps at the destination duration minus one. |
| `func_15064A14` | `player_play_parent_animation` | Selects by parent ID and animation or script key. Plays on the child, then copies time from the parent to the current player. |
| `func_15064B94` | `player_play_special_movement_animation` | Picks animation, playback speed and blend for carried objects, actions, injuries and other special walking states. Returns the selected number to the movement update. |
| `func_1504C078` | `player_try_play_idle` | Unless byte 0x58 is one, clears the next byte and calls player_play_idle. Returns 999 in both cases. |
| `func_1504C0B8` | `player_tunnel_walk_animation` | Returns 0x18B in the lift and flame tunnels and 0x1B elsewhere. Used by the movement animation selector. |
| `func_1504C0E8` | `player_update_movement_animation` | Approaches the aim offset, handles a parent and tries special movement first. Blends horizontal and requested speed to pick an animation. |
| `func_1504BE2C` | `player_update_drunk_movement` | Called on drunkenness or action 3. Updates hangover, the turn setting, speed percentage and tilt or aim input. The existing compiler-deleted test remains MATCH-PENDING. |

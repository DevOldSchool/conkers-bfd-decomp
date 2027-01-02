# Actor array addresses and hit position

[Names and their evidence](README.md)

These US names await review.

The [actor array](../../../include/globals.h) starts at 0x800CC2D0.
[Actor](../../../include/types.h) occupies 0x32C bytes. Some instructions
combine an address with an index times that stride. In those cases the
label identifies the base used in the calculation and the access can
reach other actors too. These declarations share existing storage.

## Biased indices

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800B2CD0` | `gActorsByLastHitIndex` | [actor_test_attack](../../../src/game/actors/actor_movement_combat_and_animation.c) reads the interaction state using `lastHitActor`. The writer ORs 0x80 into the index. This base lies exactly 128 actor strides below `gActors`, cancelling the bias. |
| `D_800CC028` | `gActorAnimationByOneBasedIndex` | One stride below the animation ID at offset 0x84. [actor_update_timed_attachment](../../../src/game/effects/cutscene_sprays_and_projectile_effects.c) reads a halfword from `gActors[index - 1].animationId.uh`. |
| `D_800CC0E8` | `gActorSpawnRecordByOneBasedIndex` | One stride below the spawn record pointer at offset 0x144. [actor_prepare_representation_vertices](../../../src/game/actors/actor_spawning_and_shots.c) loads it from `gActors[parent - 1]` for a nonzero parent. |

## Throwing a rider

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC2F0` | `gActorFirstYVelocity` | [actor_event_throw_rider](../../../src/game/animation/actor_animation_events.c) uses the first actor as the base and writes the first throw parameter at offset 0x20, `y_velocity`. |
| `D_800CC2F4` | `gActorFirstGravity` | The same event writes the second parameter to `gravity` at offset 0x24. |
| `D_800CC351` | `gActorFirstCounter3` | The throw sets `counter3` to one at offset 0x81, just before the animation change. This identifies the existing counter without assigning it a single purpose. |
| `D_800CC49C` | `gActorFirstFallStartY` | The throw sets `fallStartY` at offset 0x1CC to −5000 or, on one path, the first actor's Y plus 800. |
| `D_800CC544` | `gActorFirstPlatformIndexPlusOne` | The platform check compares the actor number plus one with this byte at offset 0x274. |

## Searching and selecting actors

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC30B` | `gActorFirstUniqueId` | [actor_find_by_id](../../../src/game/actors/actor_spawning_and_shots.c) compares the ID with byte 0x3B and advances by one actor at a time. |
| `D_800CC37B` | `gActorFirstChildSelector` | [actor_event_set_child_flag](../../../src/game/animation/actor_animation_events.c) selects a child of the current actor by comparing the event parameter's low byte with offset 0xAB. |
| `D_800CC3D1` | `gActorFirstChildFlags` | The same search clears bit zero of the selected child's byte at 0x101 and ORs in the next byte of the parameter. |
| `D_800CC3F7` | `gActorFirstPlayerIndex` | [actor_find_by_player_index](../../../src/game/actors/actor_movement_combat_and_animation.c) compares its input with `playerIndex` at offset 0x127 in each active actor it visits. |

## First player collision volume

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC3B4` | `gActorFirstCollisionRadius` | [flame_jet_hit_first_player](../../../src/game/effects/characterflamethrower.c) reads the first actor's radius from the signed halfword at offset 0xE4. |
| `D_800CC3B6` | `gActorFirstCollisionHalfHeight` | The same test reads the vertical half extent at offset 0xE6. |
| `D_800CC3B8` | `gActorFirstCollisionCenterY` | The signed halfword at offset 0xE8 places the collision center relative to the actor's Y position. |

## Impact coordinates

The three words pass a position from an attack to its effects.
Some attack paths can reuse previous stack values, as described
in the existing exception in `actor_test_attack`.

One more store at 0x151E814C uses the same displacement as the
x coordinate. [menu_spawn_character](../../../src/game/ui/menu_and_match_flow.c)
checks for a nonzero object ID first. With an actor stride of 0x32C,
`0x800CC2C0 + objectId * 0x32C` selects the extension pointer
at offset 0x31C of `gActors[objectId - 1]`. That store does not
set the hit position.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC2C0` | `gActorHitPositionX` | [actor_test_attack](../../../src/game/actors/actor_movement_combat_and_animation.c) copies x, y and z immediately before calling `actor_receive_attack`. [Wound spray](../../../src/game/effects/actors/actor_impact_effects.c) copies the first word to position element 0. |
| `D_800CC2C4` | `gActorHitPositionY` | The y store supplies element 1 in both effect paths. |
| `D_800CC2C8` | `gActorHitPositionZ` | [Rule 5 debris](../../../src/game/animation/actor_animation_events.c) copies this final word into element 2 before using the position for the effect. |

# Character fire callbacks and damage

[Names and their evidence](README.md)

These US names await review.

Start with the [two impact handlers](../../../src/game/effects/actors/actor_impact_effects.c).
Both call the same routine. Only the multiplayer damage
path adds 12 bytes after the 0x90-byte effect and installs
update and expiry callbacks. The optional event callback
tracks a change in the source actor.

[Particle lists](../../../src/game/effects/particle_lists.c)
use effect type 62. The five bytes following their timer
flags select callbacks for the list. The three callback
selectors in the [additional packet](../../../include/game_effects.h)
have separate tables.

## Creation and lifetime

The [constructor](../../../src/game/effects/fire/character_fire.c)
requests 0x60 bytes in addition to the list and any extra data.
The first 0x5C bytes hold an accumulator, settings, a light
pointer and the callback selectors. A duration of -1 stores
300 in the timer with the countdown bit clear.

The list update tests the owner key and counts the timer
down before handling changes in visibility. It calls the shown
callback on a transition to visible, then the ordinary update
in the same tick. The sound callback only checks that its
actor pointer and interaction_state are nonzero.

The impact switch itself admits 33 models. Model 0x49 is a
valid fire preset target through other callers, but is absent
from the impact switch.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15194FF4` | `actor_start_impact_fire` | Sends the stop event before checking the model. Uses a 250-tick fire in multiplayer or a 300-tick fire otherwise. |
| `func_1518F5D0` | `character_fire_create_from_settings` | Copies the settings into a particle list with callback set 1 and optionally creates a light. Starts sound 0x4D. |
| `func_1518E298` | `character_fire_update_sound` | Follows the actor in the sound key, truncating its three coordinates. Returns one for a missing or inactive actor. |
| `func_1518F7C4` | `character_fire_update` | Adds the time-scaled emission rate, tries to emit particles and runs the selected update if present. |
| `func_1518F89C` | `character_fire_burst` | Shown callback zero replaces the accumulator with a random burst amount and emits immediately. |
| `func_1518F858` | `character_fire_expire` | Calls the expiry routine indexed at effect offset 0x89 unless the index is -1. |
| `func_151904BC` | `character_fire_release` | Destroys the optional light, stops sound tracking for this actor and releases the point set. |

## Damage

The multiplayer damage path starts at 5 ticks into a
125-tick period. It uses the attacking actor as source, except
that ID 0xFF and a nonzero owner byte select the actor at
owner minus one. The [damage callback](../../../src/game/effects/fire/character_fire_damage.c)
uses the source address relative to gActors with stride 812.
An extension with computerControlled clear receives 1000
in the bitten field even when a period has yet to elapse.

The expiry table has a void parameter list. The call
preserves the list pointer in the first argument register
for the flag clearer in this build. Keep that distinction
when reading [the table](../../../src/game/data/game_data_8008D680.c).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8008D67C` | `gCharacterFireUpdateCallbacks` | Single update for effect byte 0x88. The damage path selects zero and the ordinary path supplies -1. |
| `D_8008D680` | `gCharacterFireExpiredCallbacks` | Single expiry callback for byte 0x89. Clears the extension flag set by the damage path. |
| `func_151905BC` | `character_fire_apply_damage` | Calls actor_take_hit with 0x60021 for each elapsed period. Keeps the remainder for the next call. |
| `func_151906C4` | `character_fire_clear_flag` | Clears onFire if the actor has an extension. |

## Owner and source events

Event zero takes the generic list owner check. Event 0x2A
runs it through the fire callback. Both match if either field
agrees. The source rewrite for 0x2D is separate from the
generic swap of actor address and key in particle_list_event.
The swap of the damage source uses addresses alone.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800AB168` | `gParticleListEventKind` | One-element event list for type 62. |
| `D_8008D684` | `gCharacterFireEventCallbacks` | Index zero is null. The damage path uses entry one to update the source actor address. |
| `func_15190518` | `actor_stop_particle_lists` | Sends event 0x2A to type 62 with the actor and its key. |
| `func_15190550` | `character_fire_event` | Handles 0x2A through the list owner check before dispatching through the effect byte at 0x8A. |
| `func_151906E0` | `character_fire_swap_damage_source` | Event 0x2D replaces either matching source address with the other. |
| `func_151D33FC` | `particle_list_destroy_for_owner` | Destroys a list when either the actor address or the actor key matches. |

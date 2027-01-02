# Actor script targets and command slots

[Names and their evidence](README.md)

These US names await review.

[Actor scripts](../../../src/game/actors/actor_script_commands.c) index `gActorScriptCommands` with the first byte of a command. The linked table contains 214 function pointers. Command numbers here are decimal. The empty handlers have distinct addresses except where several entries share the same return. Their earlier purpose is unknown.

## Command table

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150762B0` | `actor_script_fade_music_pair` | Command 25 passes argument 0 to 0x1000CBA8. The [main routine at 0x8000CBA8](../../../src/main/init_B1B0.c) sets the tune gain target and step 0x500 on player slots 0 and 1 when occupied. |
| `func_1507735C` | `actor_script_shared_noop` | Commands 0, 131, 135, 136, 137 and 139 all point here. The function returns immediately. |
| `func_15076600` | `actor_script_noop_61` | Command 61 has its own empty handler. |
| `func_15076760` | `actor_script_noop_70` | Command 70 has its own empty handler. |
| `func_1507BB20` | `actor_script_noop_108` | Command 108 has its own empty handler. |
| `func_15076E48` | `actor_script_noop_113` | Command 113 has its own empty handler. |

## Actor fields

The byte at 0x222 is the script target index, distinct from the signed target at 0x129. `actor_script_target_random_actor` writes it and the distance, animation and state checks use it to select an actor. `actor_script_set_state` writes the byte at 0x251 compared by `actor_script_skip_by_state`. The signed byte at 0x221 is the step added to the path point index. `actor_script_set_path_direction` can reverse its sign. [Thrown objects](../../../src/game/actors/actor_death_and_projectiles.c) reuse that byte as an actor slot with -1 for none.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800CC521` | `gFirstActorScriptState` | The address of gActors[0].scriptState. actor_script_skip_by_target_state reads the byte at this base plus 0x32C times the target slot. |

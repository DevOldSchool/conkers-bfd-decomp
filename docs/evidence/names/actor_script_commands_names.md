# Actor script commands and labels

[Names and their evidence](README.md)

These US names await review.

The [script dispatcher](../../../src/game/actors/actor_script_commands.c) reads the cursor
at offset 0x218 as a byte pointer. The [actor](../../../include/types.h)
uses an `ActorScriptCommand` pointer at the same offset. They advance
through the same script in different units.

- Values below 0xF7 index `gActorScriptCommands`. The dispatcher loads
  bytes 1 through 4 into `gActorScriptArgument0` through
  `gActorScriptArgument3`, calls the handler and adds five bytes.
- Values from 0xF7 through 0xFF take one byte each. The dispatcher skips
  them without reading arguments or calling a handler.
- `actor_script_skip_to` advances by a command count for arguments
  below 0xF7. Otherwise it scans up to 100 entries for the requested
  label. It advances past the matched byte and backs up by one command
  to account for the dispatcher's final increment.

The [script lookup](../../../src/game/actors/actor_script_commands.c) returns the bytecode
pointer from a keyed route entry. Its fallback table has the same
stride. The script timer at 0x21C and key at 0x232 follow the cursor
in both actor views.

The script's condition 9 reads the actor extension at offsets 8 and
0x16. The [extension](../../../include/types.h) identifies those as
drunkenness and hangover. The same layout gives the action bytes at
0x75 and 0x78. The attachment control command passes three script
arguments to [actor_control_attached_effects](../../../src/game/effects/actor_start_effects.c)
as the effect kind, command and value.

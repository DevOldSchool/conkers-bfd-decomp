# Tether line controls and endpoints

[Names and their evidence](README.md)

These US names await review.

[The actor effect initializer](../../../src/game/effects/actor_start_effects.c) attaches
a new line as kind 0x15. The [kind record](../../../src/game/data/game_data_800A5E60.c)
is {0, 0, -1, 22}. Its first element selects `effect_control_active`.
The third element is -1, so the actor command does not expand the
requested kind into a group. The control loop visits every matching
attachment. The [line update and draw paths](../../../src/game/effects/trails/tether_lines.c)
both test the same bit before doing any work.

[Script value 0x46](../../../src/game/cutscenes/cutscene_events.c) uses the enable
command for a nonzero operand and disable for zero. [Native effect 4,
case 9](../../../src/game/events/event_effect.c) disables the lines on the actor
found by spawn index.

## Activating an attached line

The constructor copies 0x24 bytes to offset 0x18. The first point
stays at the anchor supplied by the initializer. The point at 0x24
starts at the actor origin. Update slot 1 transforms the offset from
joint 6 into that point or falls back to the actor position without
joint matrices. These are the two ends of one line. Update measures
their separation when the difference changes. Draw uses that length
times the scale at 0x34 times 64 for the T coordinate at the anchor.

The final byte field in the parameters selects row 1 for release,
deferred release and events. The initializer also copies a 0x14-byte
attachment to 0xC8. Its pointer and key change together when event
0x2D exchanges actors. Event 0 destroys the line on either an address
match or a key match. The word at 0x14 is zeroed on creation and its
purpose is still unknown.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150C5C74` | `actor_enable_tether_lines` | Sends command 1 to attached effects of kind 21. Control slot 0 sets bit 0 of the flags word at 0x10. |
| `func_150C5C9C` | `actor_disable_tether_lines` | Sends command 2 for the same kind. Control slot 0 clears bit 0, which stops both updating and drawing the line. |

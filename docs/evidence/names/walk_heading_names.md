# Walk heading and object contact scale

[Names and their evidence](README.md)

These US names await review.

## The second heading

[Actor script command 0x3B](../../../src/game/events/event_actor.c) sets bits
in `walkAttributes` at 0x32. With four event arguments it also writes
the low half of the fourth argument at 0x34. The three-argument form
leaves this halfword alone.

In [player_update](../../../src/game/players/player_movement_and_slopes.c) a positive speed
sets the wanted heading from the input heading and camera yaw. With
bit 1 set in the attributes, the loads at 0x1504E0FC and 0x1504E124
read the script's halfword. The first test selects that heading when
the signed difference from the wanted heading is between −0x2000 and
0x1FFF inclusive. The second applies the same test a half turn away.
The resulting direction returns to camera space before the next step.
The [shared extension](../../../include/types.h) still represents the
two bytes as an array. The script and player views name the halfword
`walkSnapHeading`.

## Contact with swaying objects

Command 0x7B writes the byte at 0x1AF. [Actor spawn](../../../src/game/actors/actor_spawning_and_shots.c)
and [taking over a bot](../../../src/game/levels/path_racing_and_bots.c) initialize it
to 0x40 for a player. [Respawn](../../../src/game/players/player_death_and_respawn.c) saves
and restores it across removal and creation of the actor.

In [placed_object_update_sway](../../../src/game/placed_objects/placed_object_mesh_and_sway.c) the
load at 0x1511E448 is signed. The mask at 0x1511E454 recovers all
eight bits before conversion to float. The contact radius starts at
100 units and scales by this value divided by 64, with another factor
of 1.4 for a computer player. The horizontal test uses the square of
that radius. The vertical tests use the radius itself.

## Checks

With the spawn lookup replaced by a fixed actor, the US command
handler wrote the heading only with an argument count of four. A
separate run from 0x1504E0D8 to 0x1504E174 covered every difference
between the two headings. Of the 65,536 differences, 16,384 selected
the supplied direction and 16,384 selected its opposite. The rest
kept the input direction. With bit 1 clear, all 512 control cases
kept the input direction. The contact calculation from 0x1511E42C to
0x1511E4B8 agreed for all 256 byte values with computer control both
on and off. These runs cover the indicated instruction ranges only.

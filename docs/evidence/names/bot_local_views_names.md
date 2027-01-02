# Bot inputs, race cameras and scene groups

[Names and their evidence](README.md)

These US names await review.

## Race cameras

The [race loop](../../../src/game/levels/path_racing_and_bots.c) pairs each `RaceEntry`
with `gActors[entry->actor]`. It skips actors without a camera. The
path camera routine reads the view index at 0x23D of that camera.
The finish routine sets both field of view offsets and both target
offsets to 30. These are the four floats from 0x19C through 0x1A8 in
[Camera](../../../include/types.h). The actor angle converted from
degrees at 0x40 is its yaw.

## Bot inputs

The local sight and aiming structs follow the actor's extension
pointer at 0x31C. The sight test checks computer control, takes three
quarters of the height at 0x114 and tests action number 9 after masking
off the top bit at 0x75. The aiming routine leads a moving target by
the difference between current and previous X and Z coordinates.
The three halfwords at 0x1A4 through 0x1A8 are the front of the
actor's box. [actor_update_model_box_points](../../../src/game/actors/actor_look_targets.c)
writes these fields before using them to construct two other points.

Compare the button writes with `ActorExtension` at 0x8A through 0x8F.
The first two halfwords store held and pressed buttons respectively.
The two angle pairs at 0x16C and 0x174 are the current and target
yaw and pitch. After changing the current angles, the bot copies them
to the targets. Firing writes the target actor index at 0x129 and the
random aim error flag at 0x12A.

## Item markers and player slots

The item update finds a placed object by ID, enables it by clearing the
byte at 0x6E and subtracts one from the word at 0x80 for the actor
index. The zero value clears that ownership.

In the Raptor takeover path, the linked actor's instance ID minus 20
indexes two arrays in the script's working storage. Both receive the
player's actor index. The first also sets bit 0x2000.

## Scene groups

[The loader](../../../src/game/players/player_and_scene_setup.c) divides the byte count
by 24. Its rebasing loop and the [lookup and removal routines](../../../src/game/levels/path_racing_and_bots.c)
use the halfword count at 2 and up to eight members at 8. Each member
packs a kind in the high four bits and an index in the low twelve.
Rebasing changes indices of kind 2 only. Group removal handles kind 2
as a placed object and kind 3 as a target point.

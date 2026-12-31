# Haunted House zone switches

[Names and their evidence](README.md)

These US names await review.

[The camera update](../../../src/game/camera/camera_update_haunted_house.c) supplies 1 for the two special cases and 0 on the restore path. The helper ignores its first argument.

[The event dispatcher](../../../src/game/events/task_scripts.c) subtracts one from the descriptor's high nibble to select a [command handler](../../../src/game/data/game_data_80088420.c). Descriptors starting with 0x4 use slot 3. [The zone handler](../../../src/game/events/event_zone.c) passes commands 0 and 1 to zone_set_disabled with the same value. The low twelve bits select the zone.

## Zone commands

| Was | Name | Evidence |
| --- | --- | --- |
| `func_150F2994` | `level_w3_haunted_house_set_zones_disabled` | Sends the same command to zones 0x16 through 0x23, 0x5D and 0x5F. With TASK_ZOMBIE_FEST complete it also sends it to 0x63 through 0x65. |

# Spring initialization and angle queries

[Names and their evidence](README.md)

These US names await review.

[The class tables](../../../src/game/data/game_data_80088420.c) select event_init_spring and event_query_match_and_spring at index 14. [Query 0](../../../src/game/events/event_match_and_spring.c) sends the first two arguments to [the angle routine](../../../src/game/events/event_angle_offset.c) and truncates the degrees to an integer. Query 1 uses the same two arguments as the first X and Z pair in a distance calculation.

The name of the byte array describes its write during initialization. Its later use and the reason for the angle origin at (-1, 44) are unknown.

## Initialization and queries

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D2FEC` | `gEventSpringInitFlags` | The initializer writes 1 to this byte at the same index where it sets the spring value and velocity. Both conditions on type and argument count must pass. |
| `func_150CF040` | `event_offset_angle_degrees` | Adds 1 to the first coordinate and subtracts 44 from the second, then multiplies the result of math_atan2 by 57.295776. |

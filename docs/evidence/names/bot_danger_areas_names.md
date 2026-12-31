# Bot danger areas

[Names and their evidence](README.md)

These US names await review.

[The bot table](../../../include/types.h) stores up to eight danger
areas. Each holds the squared radius and three coordinates. The
sources include an [electric zone](../../../src/game/zones/electric_danger_zones.c)
while its event flag is set.

[bot_add_danger_area](../../../src/game/levels/path_racing_and_bots.c) appends at
`dangerAreaCount`. In the same file `bots_find_danger_exits` tests
the height and horizontal distance to each area. For bots in range,
`path_find_exits_from_area` walks links from the nearest node and
records up to eight nodes outside the circle. The caller compares
distances and saves the chosen node's ID in `exitNodes`. It then
clears the area count.

The visited array uses bits 0 through 3 of each byte. Nodes four
indices apart in the same group of eight can share a bit.

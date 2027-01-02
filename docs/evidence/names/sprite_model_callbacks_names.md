# Sprite and model callbacks

[Names and their evidence](README.md)

These US names await review.

[Sprite dispatch](../../../src/game/effects/sprite_effects.c) copies the three
type numbers from `gSpriteEffectTypes` and passes their address and
count to [effect_send_event](../../../src/game/effects/effect_dispatch_and_lifetime.c). The
update handler gets the previous position. Expiry uses a separate
table. A draw test returning zero skips the sprite for that view.

Both the sprite and [model](../../../src/game/effects/model_effects.c) paths
use a callback set for immediate release, deferred release and events.
The selector bits in [the two layouts](../../../include/game_effects.h)
are 0x4000 for sprites and 0x100 for models. With the bit clear both
free paths choose slot zero. The sprite skips event dispatch and the
model checks event slot zero. The sprite free tables include row
11 for the joint spray. Its event table ends at row 10. The next
word is alignment space, outside the declared event array.

`model_effect_move_and_test_ground` passes the previous x, y and z,
the ground height and the collision points after the model address.
Rows 6 and 7 use only the model and height. Row 10 stops motion when
the absolute vertical speed after bouncing falls below 4. Row 12
forwards all six arguments to row 10 and can play a sound at the
previous position. The casts, formal types and argument counts in
each handler are unchanged.

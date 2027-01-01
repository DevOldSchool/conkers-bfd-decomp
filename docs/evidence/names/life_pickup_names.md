# Extra lives, the pickup model and the lives display

[Names and their evidence](README.md)

These US names await review.

The [zone callback](../../../src/game/zones/zone_effect_setup.c) passes
a number of lives. Both [cutscene dispatchers](../../../src/game/cutscenes/cutscene_events.c)
pass one and variant 2. The [pickup handler](../../../src/game/players/life_pickup_update.c)
passes this byte to [player_set_stat](../../../src/game/players/respawn_points_and_stats.c).
Operation 3 adds it to the signed lives byte, then caps the stored
value at 100. The order matters for sums above 127. The display
reads player zero with player_get_stat and index 3 even when
another player made contact.

## Pickup creation

The [creator](../../../src/game/players/life_pickup_create.c) looks up the
visibility leaf before rejecting variants 3 and above. Variant 2
always takes the animated path. Variants 0 and 1 use the ordinary
model path until the First Death bit is set. Animated mode 3
maps back to variant 0 at pickup. The creator takes seven
arguments but passes event key 0xFF and group 1 on both paths.

The payload starts at 0x120 with yaw in degrees. The pickup
test uses a point 39 units away in that direction and 40 units
lower. The rendered position stays at the original location.
The local payload fields occupy 0x14 bytes, but the existing
copy takes 0x18. The last four bytes have no assigned meaning
here. The [model parameter prefix](README.md) is also shorter
than the 0x7C copied in [model creation](../../../src/game/effects/model_effects.c).
Both declarations and copy lengths are preserved.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15013D38` | `zone_create_life_pickup` | Type 3 subtype 13 reads the zone position and yaw and requests variant 1. A zero value becomes one life. |
| `func_151BE850` | `life_pickup_create` | Checks TASK_FIRST_DEATH and the variant. Creates a collectible animated model or the alternate model at the same position. |
| `func_151BEEE0` | `life_pickup_create_model` | Builds model 0x26 with one of three callback sets. Initializes both matrix buffers. The collectible branch also calls it after a pickup. |
| `D_800AA8B0` | `gLifePickupModes` | Variant to animated mode. The three bytes are 3, 1 and 2. |
| `D_8008FBC0` | `gLifePickupModelCallbackSets` | Variant to model 0x26 callback set. The three bytes are 4, 2 and 3. |

## Contact and feedback

Distance is the length of the three-component difference
minus the cylinder radius. It must be strictly less than 43.
The loop continues after contact, so several eligible players
can trigger the effects in one update. Collection returns zero
to [the animated effect update](../../../src/game/effects/model_animation_effects.c).

The [display](../../../src/game/players/life_pickup_and_lives_display.c) shows the life
count less one when nonzero, capped at 99. Compare its sprite
indices with the [digit table](../../../src/game/players/life_pickup_create.c).
The burst sprite parameters follow the
[SpriteEmission](../../../src/game/effects/particle_spread_and_emission.c) layout.
The order at 0x44 is yaw base, pitch base, yaw range and pitch
range.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BECB8` | `life_pickup_update` | Checks every eligible player cylinder against the offset point. Contact adds lives, plays sound, starts the display, emits particles and creates the replacement model. |
| `func_151BEE94` | `life_pickup_accepts_actor` | Requires a player index other than 255, nonzero interaction state and a model ID other than 255. |
| `func_151BF0C8` | `life_pickup_emit_burst` | Emits 24 to 34 pieces from the alternate geometry pair and 20 to 28 sprites using texture 108. |
| `D_800AA8B4` | `gLivesDigitTextures` | Texture indices 196 through 205 in digit order. The display omits the tens sprite for a leading zero. |
| `D_800D213C` | `gPlayerRecords` | The first record at offset 4 of gPlayerState. Stat 3 reads the lives byte at record offset 8. The setter indexes the same records through the enclosing struct. |

## Animated matrix and visibility

The [Dog Fish callbacks](../../../src/game/players/dog_fish_life_pickup.c)
are selected by the two constructors for LEVEL_W1_DOG_FISH.
One stops the animated effect. The other returns one and sets
a bit tested by both the model update and draw paths.
The animated update still runs the secondary callback on a
frame where the first callback returns zero.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_151BEB20` | `life_pickup_build_matrix` | Secondary slot 2 rotates around Y by the first payload float, translates to the model position and scales the three axes by 0.923. |
| `func_151BEC94` | `animated_model_allow_draw` | Pre-draw slot 0 sets the proceed byte to one and returns the original display list. |
| `D_8008ADA8` | `gLifePickupMatrixCallback` | The third word of gAnimatedModelEffectUpdateCallbacks2. The Dog Fish variant delegates through it. |
| `func_150C5280` | `dog_fish_pickup_cutscene_active` | Tests state 1 of cutscene slot zero and indices 11, 12 or 13. |
| `func_150C52CC` | `dog_fish_life_pickup_update` | Secondary slot 6 returns zero during those cutscenes. Otherwise calls the normal pickup matrix builder. |
| `func_150C5310` | `dog_fish_life_model_update` | Model update slot 24 sets the hide bit 0x20000 during the same cutscenes and clears it otherwise. |

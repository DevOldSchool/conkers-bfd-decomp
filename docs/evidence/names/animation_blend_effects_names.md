# Animation blending and the airborne model effect

[Names and their evidence](README.md)

These US names await review.

Follow the positive blend test through [the two guns](../../../src/game/weapons/twin_gun.c)
and the [model attached on entering animation 0xE9](../../../src/game/effects/actors/player_animation_e9_model.c).
The two uses suppress different things.

## Blend checks

In the [playback state](../../../include/types.h) the
blend weight remaining from the previous animation sits at
offset 0x3C. Each gun returns before actor_use_round during a
blend. The [player animation selector](../../../src/game/actors/actor_movement_combat_and_animation.c)
can request animation 0xE9 with the actor above the ground,
resetting vertical velocity and reducing horizontal speed.

The model uses [matrix slot 5](../../../src/game/effects/model_effects.c)
and a single payload byte set to zero. This byte selects the
actor joint. Flag 0x20000 suppresses drawing while the blend
is active. The update still multiplies animation speed by 35
and limits the result to the range of a byte.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15142A5C` | `actor_animation_is_blending` | Reads signed halfword 0x1E of the actor's animation state. Returns one exactly when blendRemaining is positive. |
| `func_151C6EA0` | `player_create_animation_e9_model` | Selects effect model 15 on entering airborne animation 0xE9. Stores the actor and key and attaches the model to joint zero. |
| `func_151C7038` | `model_effect_update_animation_e9` | Model update 23 ends on an animation change, hides the model during a blend and sets alpha from the animation speed. |

## Dynamic sounds

The animation list is passed to the callback at 0x1000EFB4.
Compare the entries at [the other action calls](../../../src/game/players/player_aim_and_actions.c)
and the [main implementation](../../../src/main/init_EB00.c)
at 0x8000EFB4. Action 0x39 passes the
[zero-returning callback](../../../src/game/levels/war_update_and_hit_fragments.c)
with the actor address and unique ID as the lookup key.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099428` | `gSound61EAnimations` | Animation 0xE9 and a zero terminator. Passed with sound 0x61E on the same transition as the model. |
| `func_151037DC` | `sound_callback_action_57_voice` | Both the stop and start calls for voices 0x2F3 and 0x2F4 in action 57 use this callback. It always returns zero. |

## Other animation lookups

Both arrays are in [the same unit](../../../src/game/actors/actor_movement_combat_and_animation.c).
animation_start copies a halfword into duration. The four entries
cover animations 20 to 23. actors_scroll_textures copies a word
into each texture index. Codes 0 to 2 map to 18, 11 and 19.
Codes of ten and above bypass the array. Neither function adds
a bounds check to the table access.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80099420` | `gModel92AnimationDurations` | Model 0x92 uses the animation ID minus 20 to select the duration when the ordinary byte is 0xFF. Four entries precede the sound list. |
| `D_8009942C` | `gModel5BBlinkTextures` | For model 0x5B each eye uses a blink code as the table index or a direct texture number minus ten. |

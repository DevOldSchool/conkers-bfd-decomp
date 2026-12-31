# Camera zones and placed object alpha

[Names and their evidence](README.md)

These US names await review.

The [event wrappers](../../../src/game/events/task_scripts.c) use the high nibble of the descriptor minus one as a handler index. Command descriptors 0x30F3 through 0x30FA select the [placed object handler](../../../src/game/events/event_placed_object.c). Command 0x12 stores argument word 2 in the object's alpha byte. The three springs therefore drive three independent opacities.

The [spring step](../../../src/game/math/math_springs.c) scales the difference from the target to obtain a desired velocity. It moves velocity toward that value, advances the current value and stops at the target on overshoot. Both camera updates use gains 4 and 6 and take timeStep from 0x7B4 in the camera.

[U Bend](../../../src/game/camera/camera_update_u_bend.c) is camera update row 30. It tests camera 0 against zone 0x3D before checking zones 0x43 through 0x45 in order. It sends each result to two objects. [Warboss](../../../src/game/effects/particles/green_vapor_and_actor_tint.c) is row 17. It tests actor 0 against zone 0x3B, then checks zones 0x38 through 0x3A. When the first test passes but the test for zone 0x10 fails, it returns before advancing or sending the alphas. The other camera commands set a center bias from the heading and clamp the distance and height from the horizontal separation of two actors.

## Event dispatch

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D2F60` | `gEventScriptArguments` | The C query and command wrappers share these 20 words. Words 0 and 1 are the low 12 bits of the descriptor and the operation. The variable arguments follow. The wrappers save and restore the argument count. |

## U Bend

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800888C0` | `gUBendObjectF5AndFAAlpha` | Its low byte after conversion goes to F5 and FA. |
| `D_800888C4` | `gUBendObjectF4AndF9Alpha` | Its low byte after conversion goes to F4 and F9. |
| `D_800888C8` | `gUBendObjectF3AndF8Alpha` | Its low byte after conversion goes to F3 and F8. |
| `D_800888CC` | `gUBendObjectF5AndFAAlphaTarget` | Zone 0x43 selects 64 for this channel. The normal target is 255. |
| `D_800888D0` | `gUBendObjectF4AndF9AlphaTarget` | Zone 0x44 selects 64 for this channel. The normal target is 255. |
| `D_800888D4` | `gUBendObjectF3AndF8AlphaTarget` | Zone 0x45 selects 64 for this channel. The normal target is 255. |
| `D_800888D8` | `gUBendObjectF5AndFAAlphaVelocity` | Third argument to the spring that advances the F5 and FA channel. |
| `D_800888DC` | `gUBendObjectF4AndF9AlphaVelocity` | Third argument to the spring that advances the F4 and F9 channel. |
| `D_800888E0` | `gUBendObjectF3AndF8AlphaVelocity` | Third argument to the spring that advances the F3 and F8 channel. |

## Warboss

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80088AD0` | `gWarbossObjectF3Alpha` | Its low byte after conversion goes to F3. |
| `D_80088AD4` | `gWarbossObjectF4Alpha` | Its low byte after conversion goes to F4. |
| `D_80088AD8` | `gWarbossObjectF5Alpha` | Its low byte after conversion goes to F5. |
| `D_80088ADC` | `gWarbossObjectF3AlphaTarget` | Zone 0x38 selects 128 for this channel. The normal target is 255. |
| `D_80088AE0` | `gWarbossObjectF4AlphaTarget` | Zone 0x39 selects 128 for this channel. The normal target is 255. |
| `D_80088AE4` | `gWarbossObjectF5AlphaTarget` | Zone 0x3A selects 128 for this channel. The normal target is 255. |
| `D_80088AE8` | `gWarbossObjectF3AlphaVelocity` | Third argument to the spring that advances the F3 channel. |
| `D_80088AEC` | `gWarbossObjectF4AlphaVelocity` | Third argument to the spring that advances the F4 channel. |
| `D_80088AF0` | `gWarbossObjectF5AlphaVelocity` | Third argument to the spring that advances the F5 channel. |

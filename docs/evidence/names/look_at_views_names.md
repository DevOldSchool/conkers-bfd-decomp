# View matrices and reflection vectors

[Names and their evidence](README.md)

These US names await review.

[The two builders](../../../src/game/collision/collision_queries_and_triggers.c)
store right, up and backward in columns. Each translation
is the negative dot product of the eye with that column.
This distinguishes them from matrix_look_at_transform,
which stores the eye directly. [The shadow builder](../../../src/game/rendering/projected_shadows.c)
uses the ordinary view. [The camera](../../../src/game/camera/camera_view_animation.c)
uses the one with reflection vectors.

The [SDK view](../../../lib/ultralib/src/gu/lookat.c)
and [SDK reflection view](../../../lib/ultralib/src/gu/lookatref.c)
give the argument order and direction layout. The game variants
have distinct zero-length behavior and keep their existing
declarations. A coincident eye and target leaves zero axes in
the ordinary builder. The reflecting builder starts with a
positive Z difference and then negates it during normalization.

## View builders

The reflecting variant uses positive X when right is
degenerate and positive Y when the new up is degenerate.
It converts the right and up components with FTOFRAC8.
The camera stores the eye, target and direction at
0x13C, 0x148 and 0x130 of the
[actor extension](../../../include/types.h).
The animation frame has two vectors, accounting for the
24-byte divisor in camera_load_view_animations.

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15047390` | `matrix_look_at_view` | Makes the floating view matrix from eye, target and up. It substitutes 0.001 for a zero length before each division. |
| `func_15047688` | `matrix_look_at_view_fixed` | Builds the same matrix on the stack and passes it to matrix_to_fixed. |
| `func_15047700` | `matrix_look_at_view_reflect` | Also writes two signed direction vectors to a LookAt. It substitutes axes for a coincident target or a zero cross product. |
| `func_15047B80` | `matrix_look_at_view_reflect_fixed` | Calls the reflecting builder then converts the matrix to fixed point. The camera passes the buffered view matrix and LookAt addresses. |

## Display state

[Level draw](../../../src/game/rendering/level_draw.c)
and [the frame loop](../../../src/game/system/game_main_loop.c)
take the same buffer index. The camera indexes the fixed
matrix by view as well. The LookAt vectors are written
before the optional rotation and stretch. See also
[the texture-generation evidence](../assets/materials/us_character66_animated_texgen.md).

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800D9B90` | `gViewLookAt` | Two LookAt records selected by frame buffer. The camera writes them and the frame and level draw code emit commands for the two directions. |

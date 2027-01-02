# Power, angles and vectors

[Names and their evidence](README.md)

These US names await review.

The nonintegral path of [math_pow](../../../src/game/math/math_pow.c)
takes the logarithm at 0x1504A4E4, multiplies the result by the exponent
at 0x1504A4F0 and calls the exponential at 0x1504A4F4. Each call has
one floating point input in f12. The functions and their constants
occupy [two verified library ranges](../libraries/libultrare_us_math_helpers.md)
in the [GAME layout](../../../config/game/us.yaml).

The two names describe the calculations in the US code. Neither name
implies all the special cases of a standard library implementation.
In particular the logarithm helper returns zero for zero.

The [coordinate conversions](../../../src/game/effects/ground_effects_and_render_helpers.c)
use radians with the sine and cosine library functions. The XY
version takes one turn in 256 steps and shifts by a quarter turn
to obtain sine from the cosine table. The yaw and pitch outputs
are in degrees. Normalization can write both length and reciprocal
length and returns zero for a zero vector.

The [matrix decomposition](../../../src/game/actors/detached_parts.c) writes
the translation, the angles in degrees and then the signed row
lengths. The [rigid inverse](../../../src/game/math/vector_math.c) uses
the translation and rotations. It receives all three scales in
separate slots. The [heading helper](../../../src/game/actors/actor_movement_combat_and_animation.c)
uses the low 16 bits for one turn. Its offset outputs are X, Z, Y
in the order used by the [carrier](../../../src/game/actors/actor_special_movement.c).

## Fractional powers

| Was | Name | Evidence |
| --- | --- | --- |
| `func_1504A2B0` | `math_exp` | For a small magnitude the function returns one. It subtracts multiples of ln(2), sums the exponential series on the remainder and doubles once for each multiple. Negative arguments take the reciprocal. |
| `func_1504A620` | `math_natural_log` | For positive inputs the function scales the argument into the interval from one up to two. Each power of two adds or subtracts ln(2). It then sums the odd powers of (x − 1) / (x + 1), divided by their exponents and doubled. |

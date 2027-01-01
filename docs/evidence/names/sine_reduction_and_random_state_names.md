# Sine approximation and random number state

[Names and their evidence](README.md)

These US names await review.

The addresses stay separate even where the numbers agree. The
[handwritten sine routine](../../../src/game/math/math_sin_cos.s) uses two
copies of the four coefficients, with different orders for the last
multiplications. The C declarations mirror the data for comparison.
The assembly keeps its original labels.

## Angles and the direct polynomial

The cosine entry adds a quarter turn (π/2 radians) before continuing into the sine entry. For magnitudes
from 2⁻¹² up to 1.5 the polynomial runs on the argument directly.
The larger finite inputs below 2²⁸ go through reduction first.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009F680` | `gPlacedObjectRadiansPerDegree` | [placed_object_build_vertices](../../../src/game/collision/collision_surfaces.s) multiplies its angle by π/180 before calling the cosine and sine functions. |
| `D_8009F710` | `gCosinePhaseShift` | `math_cos` adds this π/2 constant to the input in $f12 and falls through to `math_sin`. |
| `D_8009F714` | `gSineDirectCoeff9` | The direct path loads this first and multiplies it by the square of the input. Three more factors of the square and one of the input give the ninth power. |
| `D_8009F718` | `gSineDirectCoeff7` | The next add brings this term in after the first multiplication by the square. |
| `D_8009F71C` | `gSineDirectCoeff5` | Two further powers of the input separate this term from the cubic term. |
| `D_8009F720` | `gSineDirectCoeff3` | The final sum of coefficients is multiplied by the separately computed cube and added to the input. |

## Range reduction and the second polynomial

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009F724` | `gSineReciprocalPi` | The reduction path multiplies by this approximation of 1/π and converts the product to an integer. The parity of that integer determines the output sign. |
| `D_8009F728` | `gSineReductionPi` | The integer converted back to float times this single-precision π is the first quantity subtracted from the input. |
| `D_8009F72C` | `gSineReductionTail` | The next subtraction uses the same integer times this small positive term. Together the two constants slightly exceed π. |
| `D_8009F730` | `gSineReducedCoeff9` | The second polynomial starts with this ninth-power coefficient times the squared remainder. |
| `D_8009F734` | `gSineReducedCoeff7` | The next add introduces this seventh-power coefficient after the first multiply. |
| `D_8009F738` | `gSineReducedCoeff5` | This fifth-power coefficient enters after the next multiply by the squared remainder. |
| `D_8009F73C` | `gSineReducedCoeff3` | After adding this term, the code multiplies by the squared remainder and then by the remainder before adding the linear term. |

## Random numbers

| Was | Name | Evidence |
| --- | --- | --- |
| `D_800885B0` | `gRandomState` | [random_set_seed](../../../src/game/math/random_and_approximate_length.s) stores the argument plus one here. Both random draws load and replace the same 64-bit word. |
| `D_8009F740` | `gRandomFractionScale` | [random_fraction](../../../src/game/math/random_and_approximate_length.s) keeps the low 16 bits of the updated state, converts them to float and multiplies by this approximation of 1/65535. |

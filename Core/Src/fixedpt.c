#include "fixedpt.h"
#include <stdint.h>

int frac_bits;

/***********************************************
 * The following four functions allow you to convert from
 * float <-> fixed point and integer <-> fixed point.
 * You do not need to modify these functions for this
 * assignment.
 ************************************************/
fixedpt float_to_fixed(float value)
{
    return ((fixedpt)(value * ((fixedpt)1 << frac_bits)));
}

float fixed_to_float(fixedpt value)
{
    return ((float)(value * ((float)(1) / (float)(1 << frac_bits))));
}

fixedpt int_to_fixed(int value)
{
    return ((fixedpt)value << frac_bits);
}

int fixed_to_int(fixedpt value)
{
    return (value >> frac_bits);
}

/***********************************************
 * fixed_add and fixed_sub perform addition and subtraction
 * of two fixed point values. As you can see, they merely
 * perform regular addition and subtraction. We only use
 * a separate function for better readability.
 ************************************************/

fixedpt fixed_add(fixedpt A, fixedpt B)
{
    return (A + B);
}

fixedpt fixed_sub(fixedpt A, fixedpt B)
{
    return (A - B);
}

/***********************************************
 * fixed_mul and fixed_div must be implemented to
 * perform fixed point multiplication and division,
 * based on what you learned in class.
 ************************************************/

fixedpt fixed_mul(fixedpt A, fixedpt B)
{
    // A and B are Q(?, frac_bits). Product is Q(?, 2*frac_bits) in 64-bit.
    int64_t prod = (int64_t)A * (int64_t)B;

    // Optional rounding to nearest (recommended if your course discussed it):
    // if (frac_bits > 0) prod += (int64_t)1 << (frac_bits - 1);

    // Scale back to Q(?, frac_bits)
    return (fixedpt)(prod >> frac_bits);
}

fixedpt fixed_div(fixedpt A, fixedpt B)
{
    // Avoid divide-by-zero (choose behavior; returning 0 is usually acceptable unless spec says otherwise)
    if (B == 0)
        return 0;

    // Shift numerator to preserve frac bits: (A << frac_bits) / B
    int64_t num = ((int64_t)A << frac_bits);

    // Optional rounding (only if you want round-to-nearest):
    // int64_t half = (B > 0) ? (B / 2) : -(B / 2);
    // num += half;

    return (fixedpt)(num / (int64_t)B);
}
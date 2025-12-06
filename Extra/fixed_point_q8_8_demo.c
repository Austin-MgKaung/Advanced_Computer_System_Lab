// fixed_point_q8_8_demo.c
// Simple fixed-point math in Q8.8 format (signed 16-bit).
//
// Q8.8: 8 integer bits, 8 fractional bits.
//  value = fixed / 256.0

#include <stdio.h>
#include <stdint.h>

typedef int16_t q8_8;

// Convert float-like double to Q8.8
q8_8 q8_8_from_double(double x)
{
    if (x > 127.996) x = 127.996;  // clamp to int16_t range
    if (x < -128.0)  x = -128.0;
    return (q8_8)(x * 256.0);
}

// Convert Q8.8 to double for printing
double q8_8_to_double(q8_8 x)
{
    return (double)x / 256.0;
}

q8_8 q8_8_add(q8_8 a, q8_8 b)
{
    return (q8_8)(a + b);
}

q8_8 q8_8_sub(q8_8 a, q8_8 b)
{
    return (q8_8)(a - b);
}

// For multiplication: (a * b) >> fractional_bits
q8_8 q8_8_mul(q8_8 a, q8_8 b)
{
    // use 32-bit intermediate
    int32_t temp = (int32_t)a * (int32_t)b;
    return (q8_8)(temp >> 8);
}

int main(void)
{
    q8_8 a = q8_8_from_double(1.5);   // 1.5
    q8_8 b = q8_8_from_double(-2.25); // -2.25

    q8_8 sum  = q8_8_add(a, b);
    q8_8 diff = q8_8_sub(a, b);
    q8_8 prod = q8_8_mul(a, b);

    printf("Q8.8 demo:\n");
    printf("a    = %7.3f\n", q8_8_to_double(a));
    printf("b    = %7.3f\n", q8_8_to_double(b));
    printf("a+b  = %7.3f\n", q8_8_to_double(sum));
    printf("a-b  = %7.3f\n", q8_8_to_double(diff));
    printf("a*b  = %7.3f\n", q8_8_to_double(prod));

    // Example: simple saturation multiply-accumulate
    q8_8 acc = q8_8_from_double(0.0);
    q8_8 k   = q8_8_from_double(0.1); // gain

    for (int i = 0; i < 10; i++) {
        acc = q8_8_add(acc, q8_8_mul(k, a)); // acc += 0.1 * a
    }

    printf("\nAfter 10 steps of acc += 0.1*a:\n");
    printf("acc = %7.3f\n", q8_8_to_double(acc));

    return 0;
}

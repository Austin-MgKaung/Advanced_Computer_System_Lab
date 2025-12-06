// bit_basic_ops.c
// Demo: &, |, ^, ~, <<, >> on an 8-bit value

#include <stdio.h>
#include <stdint.h>

int main(void)
{
    uint8_t x = 0b10101010;
    uint8_t y = 0b11001100;

    printf("x = 0x%02X\n", x);
    printf("y = 0x%02X\n\n", y);

    printf("x & y = 0x%02X\n", (uint8_t)(x & y));
    printf("x | y = 0x%02X\n", (uint8_t)(x | y));
    printf("x ^ y = 0x%02X\n", (uint8_t)(x ^ y));
    printf("~x    = 0x%02X\n", (uint8_t)(~x));

    printf("\nLeft / right shift on x:\n");
    printf("x << 1 = 0x%02X\n", (uint8_t)(x << 1));
    printf("x >> 1 = 0x%02X\n", (uint8_t)(x >> 1));

    return 0;
}

// bit_power_of_two.c
// Demo: test if a number is a power of two using x & (x - 1)

#include <stdio.h>
#include <stdint.h>

int is_power_of_two(uint32_t x)
{
    if (x == 0) return 0;              // 0 is not a power of two
    return (x & (x - 1u)) == 0u;
}

int main(void)
{
    uint32_t values[] = {0, 1, 2, 3, 4, 5, 8, 16, 18, 32};
    size_t n = sizeof(values) / sizeof(values[0]);

    for (size_t i = 0; i < n; i++) {
        uint32_t x = values[i];
        printf("%2u -> %s\n", x,
               is_power_of_two(x) ? "power of two" : "NOT power of two");
    }

    return 0;
}

// bit_popcount.c
// Demo: count set bits using two different methods

#include <stdio.h>
#include <stdint.h>

int popcount_simple(uint32_t x)
{
    int count = 0;
    while (x != 0) {
        if (x & 1u) {
            count++;
        }
        x >>= 1;
    }
    return count;
}

int popcount_kernighan(uint32_t x)
{
    int count = 0;
    while (x != 0) {
        x &= (x - 1u); // clear lowest set bit
        count++;
    }
    return count;
}

int main(void)
{
    uint32_t values[] = {0x0, 0x1, 0xF, 0x10, 0x1234, 0xFFFFFFFF};
    size_t n = sizeof(values) / sizeof(values[0]);

    for (size_t i = 0; i < n; i++) {
        uint32_t x = values[i];
        printf("x = 0x%08X : simple=%d, kernighan=%d\n",
               x, popcount_simple(x), popcount_kernighan(x));
    }

    return 0;
}

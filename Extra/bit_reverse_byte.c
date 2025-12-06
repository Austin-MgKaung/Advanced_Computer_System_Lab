// bit_reverse_byte.c
// Reverse the bits of an 8-bit value (bit 0 <-> 7, 1 <-> 6, etc.)

#include <stdio.h>
#include <stdint.h>

uint8_t reverse_bits(uint8_t x)
{
    uint8_t result = 0;

    for (int i = 0; i < 8; i++) {
        // Take bit i from x
        uint8_t bit = (x >> i) & 0x01u;
        // Place it at position (7 - i) in result
        result |= (bit << (7 - i));
    }

    return result;
}

// Pretty-print as bits
void print_bits(uint8_t x)
{
    for (int i = 7; i >= 0; i--) {
        printf("%d", (x >> i) & 1u);
    }
}

int main(void)
{
    uint8_t values[] = {0x00, 0x01, 0x0F, 0x81, 0xA5, 0xFF};
    size_t n = sizeof(values) / sizeof(values[0]);

    for (size_t i = 0; i < n; i++) {
        uint8_t x = values[i];
        uint8_t r = reverse_bits(x);

        printf("x = 0x%02X (", x);
        print_bits(x);
        printf(")  ->  r = 0x%02X (", r);
        print_bits(r);
        printf(")\n");
    }

    return 0;
}

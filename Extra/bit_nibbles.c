// bit_nibbles.c
// Demo: pack two 4-bit values into a byte and unpack them

#include <stdio.h>
#include <stdint.h>

uint8_t pack_nibbles(uint8_t high, uint8_t low)
{
    high &= 0x0F; // keep only low 4 bits
    low  &= 0x0F;
    return (uint8_t)((high << 4) | low);
}

void unpack_nibbles(uint8_t byte, uint8_t *high, uint8_t *low)
{
    *high = (byte >> 4) & 0x0F;
    *low  = byte & 0x0F;
}

int main(void)
{
    uint8_t high = 0x0A; // 1010
    uint8_t low  = 0x03; // 0011

    uint8_t packed = pack_nibbles(high, low);
    printf("Packed (high=0x%X, low=0x%X) -> byte = 0x%02X\n",
           high, low, packed);

    uint8_t u_high, u_low;
    unpack_nibbles(packed, &u_high, &u_low);
    printf("Unpacked -> high=0x%X, low=0x%X\n", u_high, u_low);

    return 0;
}

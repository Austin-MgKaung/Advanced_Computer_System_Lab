// endian_conversion_demo.c
// Demonstrate endianness detection and manual byte-swap functions.
//
// Compile:
//   gcc endian_conversion_demo.c -o endian_conversion_demo
// Run:
//   ./endian_conversion_demo

#include <stdio.h>
#include <stdint.h>

int is_little_endian(void)
{
    uint16_t x = 0x0102;
    uint8_t *p = (uint8_t *)&x;
    return (p[0] == 0x02); // lowest address has lowest byte
}

uint16_t swap16(uint16_t x)
{
    return (uint16_t)((x << 8) | (x >> 8));
}

uint32_t swap32(uint32_t x)
{
    return ((x & 0x000000FFu) << 24) |
           ((x & 0x0000FF00u) <<  8) |
           ((x & 0x00FF0000u) >>  8) |
           ((x & 0xFF000000u) >> 24);
}

// "host to big-endian" assuming host is little-endian
uint16_t h2be16(uint16_t x)
{
    if (is_little_endian()) return swap16(x);
    return x;
}

uint32_t h2be32(uint32_t x)
{
    if (is_little_endian()) return swap32(x);
    return x;
}

int main(void)
{
    printf("System is %s-endian\n\n", is_little_endian() ? "little" : "big");

    uint16_t v16 = 0x1234;
    uint32_t v32 = 0x12345678;

    printf("Original v16 = 0x%04X\n", v16);
    printf("swap16(v16)  = 0x%04X\n", swap16(v16));
    printf("h2be16(v16)  = 0x%04X\n\n", h2be16(v16));

    printf("Original v32 = 0x%08X\n", v32);
    printf("swap32(v32)  = 0x%08X\n", swap32(v32));
    printf("h2be32(v32)  = 0x%08X\n\n", h2be32(v32));

    // Show raw bytes via a union
    union {
        uint32_t u32;
        uint8_t  b[4];
    } u;
    u.u32 = v32;

    printf("Bytes of 0x%08X in memory: ", v32);
    for (int i = 0; i < 4; i++) {
        printf("%02X ", u.b[i]);
    }
    printf("\n");

    return 0;
}

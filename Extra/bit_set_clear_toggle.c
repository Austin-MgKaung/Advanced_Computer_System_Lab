// bit_set_clear_toggle.c
// Demo: setting, clearing, toggling, and testing bits

#include <stdio.h>
#include <stdint.h>

#define BIT(n)          (1u << (n))
#define SET_BIT(x, n)   ((x) |= BIT(n))
#define CLEAR_BIT(x, n) ((x) &= ~BIT(n))
#define TOGGLE_BIT(x,n) ((x) ^= BIT(n))
#define TEST_BIT(x, n)  (((x) & BIT(n)) != 0u)

int main(void)
{
    uint8_t x = 0x00;

    printf("Initial x = 0x%02X\n", x);

    // Set bit 0 and bit 3
    SET_BIT(x, 0);
    SET_BIT(x, 3);
    printf("After SET bit 0 and 3: x = 0x%02X\n", x);

    // Test bits
    printf("Bit 3 is %s\n", TEST_BIT(x, 3) ? "SET" : "CLEAR");
    printf("Bit 2 is %s\n", TEST_BIT(x, 2) ? "SET" : "CLEAR");

    // Toggle bit 3
    TOGGLE_BIT(x, 3);
    printf("After TOGGLE bit 3:   x = 0x%02X\n", x);

    // Clear bit 0
    CLEAR_BIT(x, 0);
    printf("After CLEAR bit 0:    x = 0x%02X\n", x);

    return 0;
}

// bit_flags.c
// Demo: using bit masks as flags (like embedded status registers)

#include <stdio.h>
#include <stdint.h>

#define FLAG_TX_READY  (1u << 0)
#define FLAG_RX_READY  (1u << 1)
#define FLAG_ERROR     (1u << 2)

int main(void)
{
    uint32_t status = 0;

    // Set TX_READY and RX_READY
    status |= FLAG_TX_READY;
    status |= FLAG_RX_READY;

    printf("Status after setting TX & RX ready: 0x%08X\n", status);

    // Test flags
    if (status & FLAG_TX_READY) {
        printf("TX is ready\n");
    }

    if (status & FLAG_RX_READY) {
        printf("RX is ready\n");
    }

    if (status & FLAG_ERROR) {
        printf("ERROR flag set\n");
    } else {
        printf("ERROR flag not set\n");
    }

    // Now set error and clear RX_READY
    status |= FLAG_ERROR;
    status &= ~FLAG_RX_READY;

    printf("\nStatus after setting ERROR and clearing RX_READY: 0x%08X\n", status);

    printf("RX_READY is %s\n",
           (status & FLAG_RX_READY) ? "SET" : "CLEAR");
    printf("ERROR    is %s\n",
           (status & FLAG_ERROR) ? "SET" : "CLEAR");

    return 0;
}

// uart_reg_demo.c
// Simulate a hardware UART register using bitfields and bit masks

#include <stdio.h>
#include <stdint.h>

// -----------------------------------------------------------------------------
// Part A: Bitfield-based "register"
// -----------------------------------------------------------------------------

typedef struct {
    unsigned TX_ENABLE   : 1;  // bit 0
    unsigned RX_ENABLE   : 1;  // bit 1
    unsigned PARITY_EN   : 1;  // bit 2
    unsigned PARITY_ODD  : 1;  // bit 3 (0 = even, 1 = odd)
    unsigned RESERVED    : 4;  // bits 4..7
} UartCtrlRegBF;

typedef struct {
    unsigned TX_READY    : 1;  // bit 0
    unsigned RX_READY    : 1;  // bit 1
    unsigned OVERRUN_ERR : 1;  // bit 2
    unsigned PARITY_ERR  : 1;  // bit 3
    unsigned RESERVED    : 4;  // bits 4..7
} UartStatusRegBF;

// -----------------------------------------------------------------------------
// Part B: Mask-based "register"
// -----------------------------------------------------------------------------

#define UART_CTRL_TX_ENABLE   (1u << 0)
#define UART_CTRL_RX_ENABLE   (1u << 1)
#define UART_CTRL_PARITY_EN   (1u << 2)
#define UART_CTRL_PARITY_ODD  (1u << 3)

#define UART_STATUS_TX_READY    (1u << 0)
#define UART_STATUS_RX_READY    (1u << 1)
#define UART_STATUS_OVERRUN_ERR (1u << 2)
#define UART_STATUS_PARITY_ERR  (1u << 3)

int main(void)
{
    // -------------------------------------------------------------------------
    // Bitfield simulation
    // -------------------------------------------------------------------------
    UartCtrlRegBF   ctrl_bf  = {0};
    UartStatusRegBF stat_bf  = {0};

    // Enable TX + RX, enable parity, use odd parity
    ctrl_bf.TX_ENABLE  = 1;
    ctrl_bf.RX_ENABLE  = 1;
    ctrl_bf.PARITY_EN  = 1;
    ctrl_bf.PARITY_ODD = 1;

    // Pretend hardware set TX_READY and RX_READY
    stat_bf.TX_READY = 1;
    stat_bf.RX_READY = 1;

    printf("=== Bitfield version ===\n");
    printf("CTRL: TX_EN=%u RX_EN=%u PARITY_EN=%u PARITY_ODD=%u\n",
           ctrl_bf.TX_ENABLE,
           ctrl_bf.RX_ENABLE,
           ctrl_bf.PARITY_EN,
           ctrl_bf.PARITY_ODD);

    printf("STATUS: TX_READY=%u RX_READY=%u OVERRUN_ERR=%u PARITY_ERR=%u\n\n",
           stat_bf.TX_READY,
           stat_bf.RX_READY,
           stat_bf.OVERRUN_ERR,
           stat_bf.PARITY_ERR);

    // -------------------------------------------------------------------------
    // Mask-based simulation (more typical in real embedded code)
    // -------------------------------------------------------------------------
    uint8_t ctrl_reg   = 0u;
    uint8_t status_reg = 0u;

    // Enable TX + RX, parity, odd parity
    ctrl_reg |= UART_CTRL_TX_ENABLE;
    ctrl_reg |= UART_CTRL_RX_ENABLE;
    ctrl_reg |= UART_CTRL_PARITY_EN;
    ctrl_reg |= UART_CTRL_PARITY_ODD;

    // TX and RX are ready
    status_reg |= UART_STATUS_TX_READY;
    status_reg |= UART_STATUS_RX_READY;

    printf("=== Mask version ===\n");
    printf("ctrl_reg   = 0x%02X\n", ctrl_reg);
    printf("status_reg = 0x%02X\n", status_reg);

    // Check flags
    if (status_reg & UART_STATUS_TX_READY) {
        printf("TX is ready (mask version)\n");
    }
    if (status_reg & UART_STATUS_RX_READY) {
        printf("RX is ready (mask version)\n");
    }

    // Simulate overrun error
    status_reg |= UART_STATUS_OVERRUN_ERR;

    printf("After overrun, status_reg = 0x%02X\n", status_reg);
    printf("OVERRUN_ERR is %s\n",
           (status_reg & UART_STATUS_OVERRUN_ERR) ? "SET" : "CLEAR");

    // Clear RX_READY flag
    status_reg &= ~UART_STATUS_RX_READY;
    printf("After clearing RX_READY, status_reg = 0x%02X\n", status_reg);

    return 0;
}

// uart_ringbuffer_demo.c
// Simulated UART RX ring buffer + volatile status register + bit flags
//
// This is written like embedded code but runs as a normal Linux program.
//
// Compile:
//   gcc uart_ringbuffer_demo.c -o uart_ringbuffer_demo
//
// Run:
//   ./uart_ringbuffer_demo
//

#include <stdio.h>
#include <stdint.h>

// -----------------------------------------------------------------------------
// UART status register bit masks (like a hardware peripheral)
// -----------------------------------------------------------------------------

#define UART_STATUS_RX_READY    (1u << 0)  // at least one byte in RX buffer
#define UART_STATUS_OVERRUN_ERR (1u << 1)  // RX buffer overflow

// Simulated hardware RX status register (volatile because it can change
// "asynchronously" from the point of view of main code).
volatile uint8_t UART_STATUS_REG = 0u;

// -----------------------------------------------------------------------------
// UART RX ring buffer
// -----------------------------------------------------------------------------

#define UART_RX_BUF_SIZE 16u              // must be power of two for & mask trick
#define UART_RX_BUF_MASK (UART_RX_BUF_SIZE - 1u)

// Volatile because these are shared between "ISR" (uart_rx_isr) and main code.
static volatile uint8_t uart_rx_buf[UART_RX_BUF_SIZE];
static volatile uint8_t uart_rx_head = 0u;   // write index
static volatile uint8_t uart_rx_tail = 0u;   // read index

// -----------------------------------------------------------------------------
// Simulated RX interrupt handler
// In real embedded code, this would be called by hardware when a new byte arrives.
// Here we just call it manually from main() to simulate incoming data.
// -----------------------------------------------------------------------------

void uart_rx_isr(uint8_t data)
{
    // Compute next head index with wrap-around
    uint8_t next_head = (uint8_t)((uart_rx_head + 1u) & UART_RX_BUF_MASK);

    if (next_head == uart_rx_tail) {
        // Buffer full -> overrun
        UART_STATUS_REG |= UART_STATUS_OVERRUN_ERR;
        // Optionally drop data; here we just ignore the new byte.
        return;
    }

    // Store data in ring buffer
    uart_rx_buf[uart_rx_head] = data;
    uart_rx_head = next_head;

    // Set RX_READY flag (there is at least one byte available)
    UART_STATUS_REG |= UART_STATUS_RX_READY;
}

// -----------------------------------------------------------------------------
// Application-level API: non-blocking read from RX buffer
// Returns 1 if a byte was read, 0 if buffer was empty.
// -----------------------------------------------------------------------------

int uart_get_char(uint8_t *out)
{
    // Take a snapshot of volatile indices
    uint8_t head = uart_rx_head;
    uint8_t tail = uart_rx_tail;

    if (head == tail) {
        // Buffer empty
        UART_STATUS_REG &= (uint8_t)~UART_STATUS_RX_READY;
        return 0;
    }

    *out = uart_rx_buf[tail];
    tail = (uint8_t)((tail + 1u) & UART_RX_BUF_MASK);
    uart_rx_tail = tail;

    // If buffer becomes empty after reading, clear RX_READY
    if (tail == head) {
        UART_STATUS_REG &= (uint8_t)~UART_STATUS_RX_READY;
    }

    return 1;
}

// -----------------------------------------------------------------------------
// Helper: print bits of a byte (for debugging status register)
// -----------------------------------------------------------------------------

static void print_bits(uint8_t x)
{
    for (int i = 7; i >= 0; i--) {
        printf("%d", (x >> i) & 1u);
    }
}

// -----------------------------------------------------------------------------
// Demo main: simulate incoming UART bytes and consume them via ring buffer
// -----------------------------------------------------------------------------

int main(void)
{
    const char *test_msg = "Hello, UART ring buffer!";
    const char *p = test_msg;

    printf("Simulating UART RX...\n");
    printf("UART_RX_BUF_SIZE = %u bytes\n\n", UART_RX_BUF_SIZE);

    // 1) Simulate incoming bytes via the "ISR"
    while (*p != '\0') {
        uart_rx_isr((uint8_t)*p);
        p++;
    }

    // 2) Show status register after reception
    printf("After RX ISR calls:\n");
    printf("  UART_STATUS_REG = 0x%02X (", UART_STATUS_REG);
    print_bits(UART_STATUS_REG);
    printf(")\n");
    printf("  RX_READY    = %s\n",
           (UART_STATUS_REG & UART_STATUS_RX_READY) ? "SET" : "CLEAR");
    printf("  OVERRUN_ERR = %s\n\n",
           (UART_STATUS_REG & UART_STATUS_OVERRUN_ERR) ? "SET" : "CLEAR");

    // 3) Read bytes back using uart_get_char()
    printf("Reading back characters from ring buffer:\n  \"");
    uint8_t ch;
    while (uart_get_char(&ch)) {
        putchar((int)ch);
    }
    printf("\"\n\n");

    // 4) Show status register after reading everything
    printf("After draining RX buffer:\n");
    printf("  UART_STATUS_REG = 0x%02X (", UART_STATUS_REG);
    print_bits(UART_STATUS_REG);
    printf(")\n");
    printf("  RX_READY    = %s\n",
           (UART_STATUS_REG & UART_STATUS_RX_READY) ? "SET" : "CLEAR");
    printf("  OVERRUN_ERR = %s\n\n",
           (UART_STATUS_REG & UART_STATUS_OVERRUN_ERR) ? "SET" : "CLEAR");

    // 5) Optional: demonstrate buffer overrun
    printf("Now demonstrating RX buffer overrun...\n");

    // Fill buffer with more bytes than size to trigger overrun
    for (uint8_t i = 0; i < UART_RX_BUF_SIZE + 4u; i++) {
        uart_rx_isr((uint8_t)('A' + (i % 26u)));
    }

    printf("  UART_STATUS_REG = 0x%02X (", UART_STATUS_REG);
    print_bits(UART_STATUS_REG);
    printf(")\n");
    printf("  RX_READY    = %s\n",
           (UART_STATUS_REG & UART_STATUS_RX_READY) ? "SET" : "CLEAR");
    printf("  OVERRUN_ERR = %s\n", 
           (UART_STATUS_REG & UART_STATUS_OVERRUN_ERR) ? "SET" : "CLEAR");

    printf("\nReading buffer after overrun:\n  \"");
    while (uart_get_char(&ch)) {
        putchar((int)ch);
    }
    printf("\"\n");

    return 0;
}

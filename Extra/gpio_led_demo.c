// gpio_led_demo.c
// Simulated GPIO output register controlling 8 LEDs via bit masks.
//
// In a real MCU, GPIO_OUT would be a memory-mapped register:
//   #define GPIO_OUT (*(volatile uint8_t *)0x50000000u)
// Here we just simulate it with a global variable and printf.

#include <stdio.h>
#include <stdint.h>

#define LED0 (1u << 0)
#define LED1 (1u << 1)
#define LED2 (1u << 2)
#define LED3 (1u << 3)
#define LED4 (1u << 4)
#define LED5 (1u << 5)
#define LED6 (1u << 6)
#define LED7 (1u << 7)

static uint8_t GPIO_OUT = 0u; // simulated output register

static void print_leds(uint8_t value)
{
    // Print bits as LEDs: 1 = ON, 0 = off
    printf("GPIO_OUT = 0x%02X  [", value);
    for (int i = 7; i >= 0; i--) {
        printf("%c", (value & (1u << i)) ? '1' : '0');
    }
    printf("]\n");
}

int main(void)
{
    printf("=== GPIO / LED demo ===\n");

    // Turn on LED0 and LED3
    GPIO_OUT |= LED0;
    GPIO_OUT |= LED3;
    print_leds(GPIO_OUT);

    // Turn off LED0
    GPIO_OUT &= (uint8_t)~LED0;
    print_leds(GPIO_OUT);

    // Toggle LED3
    GPIO_OUT ^= LED3;
    print_leds(GPIO_OUT);

    // Turn on all LEDs one by one
    for (int i = 0; i < 8; i++) {
        GPIO_OUT |= (uint8_t)(1u << i);
        print_leds(GPIO_OUT);
    }

    // Turn them all off
    GPIO_OUT = 0u;
    print_leds(GPIO_OUT);

    return 0;
}

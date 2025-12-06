// crc16_demo.c
// CRC-16/CCITT (0x1021 polynomial) demo for small frames.
//
// Common in embedded protocols (Modbus variants, custom UART frames, etc.)

#include <stdio.h>
#include <stdint.h>
#include <string.h>

uint16_t crc16_ccitt(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFF; // initial value

    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;

        for (int bit = 0; bit < 8; bit++) {
            if (crc & 0x8000u) {
                crc = (uint16_t)((crc << 1) ^ 0x1021u);
            } else {
                crc <<= 1;
            }
        }
    }

    return crc;
}

int main(void)
{
    const char *msg = "HELLO";
    size_t len = strlen(msg);
    const uint8_t *bytes = (const uint8_t *)msg;

    uint16_t crc = crc16_ccitt(bytes, len);

    printf("Message: \"%s\"\n", msg);
    printf("CRC-16/CCITT = 0x%04X\n", crc);

    // Build a simple frame: [data bytes][CRC low][CRC high]
    uint8_t frame[64];
    if (len + 2 <= sizeof(frame)) {
        memcpy(frame, bytes, len);
        frame[len]     = (uint8_t)(crc & 0xFFu);        // CRC low byte
        frame[len + 1] = (uint8_t)((crc >> 8) & 0xFFu); // CRC high byte

        printf("\nFrame bytes (hex): ");
        for (size_t i = 0; i < len + 2; i++) {
            printf("%02X ", frame[i]);
        }
        printf("\n");
    }

    return 0;
}

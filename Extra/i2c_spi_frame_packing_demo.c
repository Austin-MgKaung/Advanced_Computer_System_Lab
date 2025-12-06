// i2c_spi_frame_packing_demo.c
// Pack sensor data into simple I2C-like and SPI-like frames.
//
// Compile:
//   gcc i2c_spi_frame_packing_demo.c -o i2c_spi_frame_packing_demo
// Run:
//   ./i2c_spi_frame_packing_demo

#include <stdio.h>
#include <stdint.h>
#include <string.h>

static void print_bytes(const uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
}

// Simple checksum (sum of bytes)
uint8_t simple_checksum(const uint8_t *buf, size_t len)
{
    uint8_t sum = 0;
    for (size_t i = 0; i < len; i++) {
        sum = (uint8_t)(sum + buf[i]);
    }
    return sum;
}

// Example: pack "sensor frame" over I2C:
// [START][ADDR<<1|W][REG][PAYLOAD...][CHECKSUM]
void build_i2c_frame(uint8_t addr7, uint8_t reg,
                     int16_t temperature, uint16_t pressure)
{
    uint8_t frame[16];
    size_t pos = 0;

    uint8_t addr_byte = (uint8_t)((addr7 << 1) | 0u); // write = 0

    frame[pos++] = 0x55;       // fake "start" marker (not real I2C)
    frame[pos++] = addr_byte;  // address + write
    frame[pos++] = reg;

    // Pack payload in big-endian
    frame[pos++] = (uint8_t)((temperature >> 8) & 0xFF);
    frame[pos++] = (uint8_t)(temperature & 0xFF);

    frame[pos++] = (uint8_t)((pressure >> 8) & 0xFF);
    frame[pos++] = (uint8_t)(pressure & 0xFF);

    // Compute checksum over bytes so far
    uint8_t chk = simple_checksum(frame, pos);
    frame[pos++] = chk;

    printf("I2C-like frame bytes: ");
    print_bytes(frame, pos);
}

// Example: pack SPI command word:
// 16-bit: [R/W (1 bit)][ADDR (5 bits)][DATA (10 bits)]
uint16_t build_spi_command(uint8_t rw, uint8_t addr5, uint16_t data10)
{
    rw     &= 0x01;
    addr5  &= 0x1F;
    data10 &= 0x03FF;

    uint16_t cmd = 0;
    cmd |= (uint16_t)(rw     << 15);      // bit 15
    cmd |= (uint16_t)(addr5  << 10);      // bits 14..10
    cmd |= (uint16_t)(data10      );      // bits 9..0

    return cmd;
}

int main(void)
{
    printf("=== I2C frame packing ===\n");
    int16_t  temp = 235;    // e.g. 23.5°C * 10
    uint16_t pres = 1013;   // e.g. 1013 hPa

    build_i2c_frame(0x3A, 0x10, temp, pres);

    printf("\n=== SPI command packing ===\n");
    uint8_t  rw     = 1;     // read
    uint8_t  addr   = 0x0F;  // register 15
    uint16_t data   = 0x155; // some 10-bit data

    uint16_t cmd = build_spi_command(rw, addr, data);
    printf("SPI command word = 0x%04X\n", cmd);
    printf("Binary: ");
    for (int i = 15; i >= 0; i--) {
        printf("%d", (cmd >> i) & 1u);
        if (i == 15 || i == 10) printf(" ");
    }
    printf("\n");

    return 0;
}

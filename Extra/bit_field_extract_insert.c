// bit_field_extract_insert.c
// Demo: extracting and inserting a bit field

#include <stdio.h>
#include <stdint.h>

// Extract 'width' bits starting at 'start' from value
uint32_t extract_field(uint32_t value, unsigned start, unsigned width)
{
    uint32_t mask = ((1u << width) - 1u) << start;
    return (value & mask) >> start;
}

// Replace field at [start + width - 1 : start] with 'fieldValue'
uint32_t insert_field(uint32_t reg, unsigned start, unsigned width, uint32_t fieldValue)
{
    uint32_t mask = ((1u << width) - 1u) << start;
    reg &= ~mask;                              // clear field
    reg |= (fieldValue << start) & mask;       // set field
    return reg;
}

int main(void)
{
    uint32_t reg = 0x00000000;

    // Set bits 5:3 = 0b101 (5)
    reg = insert_field(reg, 3, 3, 0b101);
    printf("After insert bits[5:3] = 0b101: reg = 0x%08X\n", reg);

    // Extract them back
    uint32_t field = extract_field(reg, 3, 3);
    printf("Extracted bits[5:3] = 0b%03X (decimal %u)\n", field, field);

    // Change to 0b011
    reg = insert_field(reg, 3, 3, 0b011);
    printf("After insert bits[5:3] = 0b011: reg = 0x%08X\n", reg);

    return 0;
}

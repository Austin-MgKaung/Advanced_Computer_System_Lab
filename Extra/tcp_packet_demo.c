// tcp_packet_demo.c
// Build a minimal TCP header in a byte buffer, using big-endian "network order".
//
// Compile:
//   gcc tcp_packet_demo.c -o tcp_packet_demo
// Run:
//   ./tcp_packet_demo

#include <stdio.h>
#include <stdint.h>
#include <string.h>

int is_little_endian(void)
{
    uint16_t x = 0x0102;
    uint8_t *p = (uint8_t *)&x;
    return (p[0] == 0x02);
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

uint16_t h2be16(uint16_t x)
{
    return is_little_endian() ? swap16(x) : x;
}

uint32_t h2be32(uint32_t x)
{
    return is_little_endian() ? swap32(x) : x;
}

static void print_bytes(const uint8_t *buf, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        printf("%02X ", buf[i]);
    }
    printf("\n");
}

// Build a 20-byte TCP header into 'hdr' (no options)
void build_tcp_header(uint8_t *hdr,
                      uint16_t src_port,
                      uint16_t dst_port,
                      uint32_t seq_num,
                      uint32_t ack_num,
                      uint8_t  flags,
                      uint16_t window_size)
{
    memset(hdr, 0, 20);

    // 0-1: Source port
    uint16_t s = h2be16(src_port);
    hdr[0] = (uint8_t)((s >> 8) & 0xFF);
    hdr[1] = (uint8_t)( s       & 0xFF);

    // 2-3: Destination port
    uint16_t d = h2be16(dst_port);
    hdr[2] = (uint8_t)((d >> 8) & 0xFF);
    hdr[3] = (uint8_t)( d       & 0xFF);

    // 4-7: Sequence number
    uint32_t seq = h2be32(seq_num);
    hdr[4] = (uint8_t)((seq >> 24) & 0xFF);
    hdr[5] = (uint8_t)((seq >> 16) & 0xFF);
    hdr[6] = (uint8_t)((seq >>  8) & 0xFF);
    hdr[7] = (uint8_t)( seq        & 0xFF);

    // 8-11: Acknowledgment number
    uint32_t ack = h2be32(ack_num);
    hdr[8]  = (uint8_t)((ack >> 24) & 0xFF);
    hdr[9]  = (uint8_t)((ack >> 16) & 0xFF);
    hdr[10] = (uint8_t)((ack >>  8) & 0xFF);
    hdr[11] = (uint8_t)( ack        & 0xFF);

    // 12: Data offset (4 bits) + reserved (3 bits) + NS flag (1 bit)
    // Data offset is number of 32-bit words in header; 5 for 20 bytes.
    uint8_t data_offset = 5;   // 5 * 4 = 20 bytes
    hdr[12] = (uint8_t)(data_offset << 4); // high nibble

    // 13: Flags (CWR,ECE,URG,ACK,PSH,RST,SYN,FIN)
    hdr[13] = flags;

    // 14-15: Window size
    uint16_t win = h2be16(window_size);
    hdr[14] = (uint8_t)((win >> 8) & 0xFF);
    hdr[15] = (uint8_t)( win       & 0xFF);

    // 16-17: Checksum (set to 0 here; would be computed with pseudo-header)
    hdr[16] = 0;
    hdr[17] = 0;

    // 18-19: Urgent pointer (0 for normal data)
    hdr[18] = 0;
    hdr[19] = 0;
}

int main(void)
{
    uint8_t tcp_hdr[20];

    // Example parameters
    uint16_t src_port    = 12345;
    uint16_t dst_port    = 80;
    uint32_t seq_num     = 0x11223344;
    uint32_t ack_num     = 0x55667788;
    uint8_t  flags       = 0x18;      // PSH + ACK (0b00011000)
    uint16_t window_size = 4096;

    build_tcp_header(tcp_hdr, src_port, dst_port,
                     seq_num, ack_num, flags, window_size);

    printf("TCP header (20 bytes) in hex:\n");
    print_bytes(tcp_hdr, sizeof(tcp_hdr));

    printf("\nField breakdown (big-endian):\n");
    printf("Source port    = %u\n", src_port);
    printf("Destination    = %u\n", dst_port);
    printf("Seq number     = 0x%08X\n", seq_num);
    printf("Ack number     = 0x%08X\n", ack_num);
    printf("Flags          = 0x%02X\n", flags);
    printf("Window size    = %u\n", window_size);

    return 0;
}

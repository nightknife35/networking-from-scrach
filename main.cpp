#include <cstdint>
#include <iostream>
#include <vector>
#include <iomanip>

// use SYN | ACK to flip both flags
constexpr uint8_t FIN = 0x01;
constexpr uint8_t SYN = 0x02;
constexpr uint8_t RST = 0x04;
constexpr uint8_t PSH = 0x08;
constexpr uint8_t ACK = 0x10;
constexpr uint8_t URG = 0x20;


struct EthernetHeader
{
    uint8_t destination_mac[6];
    uint8_t source_mac[6];
    uint16_t ether_type;
    
};


struct IPv4Header
{
    uint8_t version_ihl;
    uint8_t dscp_ecn;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags_fragment_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    uint32_t source_ip;
    uint32_t destination_ip;
    
};


struct TCPHeader
{
    uint16_t source_port;
    uint16_t destination_port;

    uint32_t sequence_number;
    uint32_t acknowledgement_number;

    uint8_t data_offset;
    uint8_t flags;

    uint16_t window_size;

    uint16_t checksum;
    uint16_t urgent_pointer;
};


int main()
{
    

    return 0;
}



#include <assert.h>
#include <stdio.h>
#include "../source/t7patch.h"

static const struct {
    uint8_t type;
    uint32_t size;
    t7_verdict verdict;
} packets[] = {
    { 101, 8, T7_PACKET_DROP },
    { 102, 8, T7_PACKET_DROP },
    { 109, 8, T7_PACKET_DROP },
    { 104, 8, T7_PACKET_PASS_IF_TRUSTED },
    { 1,   8, T7_PACKET_PASS },
    { 101, 5, T7_PACKET_PASS },
};

static const struct {
    uint8_t start, type;
    int size;
    bool dropped;
} messages[] = {
    { '1', 'h', 3,    false },
    { '1', 'h', 2049, false },
    { '1', 'h', 2,    true },
    { '1', 'h', -1,   true },
    { '1', 'h', 2050, true },
    { '2', 'h', 8,    true },
    { '1', 101, 8,    true },
    { '1', 109, 8,    true },
};

int main(void) {
    for (unsigned i = 0; i < sizeof(packets) / sizeof(packets[0]); i++) {
        uint8_t packet[8] = { 0 };
        packet[5] = packets[i].type;
        assert(t7_check_packet(packet, packets[i].size) == packets[i].verdict);
    }
    for (unsigned i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
        uint8_t message[2050] = { messages[i].start, messages[i].type };
        assert(t7_drop_message(message, messages[i].size) == messages[i].dropped);
    }
    puts("t7patch tests passed");
    return 0;
}

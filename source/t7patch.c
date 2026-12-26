#include "t7patch.h"

// the byte of a P2P packet which holds its message type
#define PACKET_TYPE_OFFSET 5

// CBUF packets run commands, a join request forces a way into the game
enum {
    PACKET_CBUF = 101,
    PACKET_JOIN_REQUEST = 102,
    PACKET_INFO_REQUEST = 104,
    PACKET_CBUF_ALT = 109,
};

// an instant message is '1', its type and at least one byte of payload
#define MESSAGE_MIN_SIZE 3
#define MESSAGE_MAX_SIZE 2049

t7_verdict t7_check_packet(const uint8_t *data, uint32_t size) {
    if (size <= PACKET_TYPE_OFFSET)
        return T7_PACKET_PASS;
    switch (data[PACKET_TYPE_OFFSET]) {
        case PACKET_INFO_REQUEST:
            return T7_PACKET_PASS_IF_TRUSTED;
        case PACKET_CBUF:
        case PACKET_JOIN_REQUEST:
        case PACKET_CBUF_ALT:
            return T7_PACKET_DROP;
        default:
            return T7_PACKET_PASS;
    }
}

bool t7_drop_message(const uint8_t *data, int size) {
    if (size < MESSAGE_MIN_SIZE || size > MESSAGE_MAX_SIZE)
        return true;
    return data[0] != '1' || data[1] == PACKET_CBUF || data[1] == PACKET_CBUF_ALT;
}

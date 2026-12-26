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

bool t7_drop_packet(const uint8_t *data, uint32_t size, bool friends_only, bool from_friend) {
    if (size <= PACKET_TYPE_OFFSET)
        return false;
    switch (data[PACKET_TYPE_OFFSET]) {
        case PACKET_INFO_REQUEST:
            return friends_only && !from_friend;
        case PACKET_CBUF:
        case PACKET_JOIN_REQUEST:
        case PACKET_CBUF_ALT:
            return true;
        default:
            return false;
    }
}

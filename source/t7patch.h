// Protections ported from T7Patch (https://github.com/Scroptss/T7Patch-src, which continues
// shiversoftdev's t7patch), kept free of game and Steam code so they can be tested alone.
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    T7_PACKET_PASS,
    T7_PACKET_PASS_IF_TRUSTED,
    T7_PACKET_DROP,
} t7_verdict;

// What to do with a received Steam P2P packet.
t7_verdict t7_check_packet(const uint8_t *data, uint32_t size);

// Whether a received instant message is malformed or of a type which must not reach the game.
bool t7_drop_message(const uint8_t *data, int size);

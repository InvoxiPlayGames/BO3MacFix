// Protections ported from T7Patch (https://github.com/Scroptss/T7Patch-src, based on
// shiversoftdev's t7patch), kept free of game and Steam code so they can be tested alone.
#include <stdbool.h>
#include <stdint.h>

// Whether a received Steam P2P packet must not reach the game.
bool t7_drop_packet(const uint8_t *data, uint32_t size, bool friends_only, bool from_friend);

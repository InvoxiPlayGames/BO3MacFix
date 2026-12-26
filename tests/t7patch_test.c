#include <assert.h>
#include <stdio.h>
#include "../source/t7patch.h"

static const struct {
    uint8_t type;
    uint32_t size;
    bool friends_only, from_friend, dropped;
} cases[] = {
    { 101, 8, false, true,  true  },
    { 102, 8, false, true,  true  },
    { 109, 8, true,  true,  true  },
    { 104, 8, true,  false, true  },
    { 104, 8, true,  true,  false },
    { 104, 8, false, false, false },
    { 1,   8, true,  false, false },
    { 101, 5, true,  false, false },
};

int main(void) {
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        uint8_t packet[8] = { 0 };
        packet[5] = cases[i].type;
        assert(t7_drop_packet(packet, cases[i].size, cases[i].friends_only, cases[i].from_friend) == cases[i].dropped);
    }
    puts("t7patch tests passed");
    return 0;
}

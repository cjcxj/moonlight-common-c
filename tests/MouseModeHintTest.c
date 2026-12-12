#include "MouseModeHint.h"
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) { fprintf(stderr, "line %d: %s\n", __LINE__, #condition); return 1; } } while (0)

int main(void) {
    const char offer[] = "a=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":1";
    CHECK(mouseModeHintOffered(offer));
    CHECK(mouseModeHintOffered("v=0\r\na=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":1\r\na=unused:0\n"));
    CHECK(!mouseModeHintOffered(NULL));
    CHECK(!mouseModeHintOffered("a=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":10\n"));
    CHECK(!mouseModeHintOffered("a=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":1junk\n"));
    CHECK(!mouseModeHintOffered("a=x-other:a=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":1\n"));
    CHECK(!mouseModeHintOffered("a=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":1\na=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":2"));
    CHECK(!mouseModeHintOffered("a=" MOUSE_MODE_HINT_CLIENT_ATTRIBUTE ":1"));

    uint8_t payload[] = {1, 0, 0, 0, 0};
    CHECK(MOUSE_MODE_HINT_OPCODE == 0x550F);
    for (unsigned mode = 0; mode <= 1; ++mode) {
        for (unsigned reason = 0; reason <= 3; ++reason) {
            payload[1] = (uint8_t)mode;
            payload[2] = (uint8_t)reason;
            CHECK(validMouseModeHint(payload, 4));
        }
    }
    CHECK(!validMouseModeHint(NULL, 4));
    for (int len = 0; len <= 5; ++len) {
        if (len != 4) CHECK(!validMouseModeHint(payload, len));
    }
    const uint8_t invalid[][4] = {{2, 0, 0, 0}, {1, 2, 0, 0}, {1, 0, 4, 0}, {1, 0, 0, 1}};
    for (size_t i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        CHECK(!validMouseModeHint(invalid[i], 4));
    }
    puts("Mouse mode hint v1: wire and SDP cases passed");
    return 0;
}

#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#define MOUSE_MODE_HINT_OPCODE 0x550F
#define MOUSE_MODE_HINT_HOST_ATTRIBUTE "x-ss-general.mouseModeHintVersion"
#define MOUSE_MODE_HINT_CLIENT_ATTRIBUTE "x-ml-general.mouseModeHintVersion"

static inline bool mouseModeHintOffered(const char* sdp) {
    const char prefix[] = "a=" MOUSE_MODE_HINT_HOST_ATTRIBUTE ":";
    bool found = false;
    while (sdp && *sdp) {
        size_t len = strcspn(sdp, "\r\n");
        if (len >= sizeof(prefix) - 1 && memcmp(sdp, prefix, sizeof(prefix) - 1) == 0) {
            if (found || len != sizeof(prefix) || sdp[len - 1] != '1') return false;
            found = true;
        }
        sdp += len;
        sdp += strspn(sdp, "\r\n");
    }
    return found;
}

static inline bool validMouseModeHint(const uint8_t* wire, int length) {
    return wire && length == 4 && wire[0] == 1 && wire[1] <= 1 && wire[2] <= 3 && wire[3] == 0;
}

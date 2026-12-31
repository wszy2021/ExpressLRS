#pragma once

#include <stdint.h>

// Stable 48-bit identifier for the ordered (receiver MAC, flight controller MAC)
// pair. This is an identifier hash, not an authentication key.
inline void uidFromMacs(const uint8_t *rxMac, const uint8_t *fcMac, uint8_t *uid)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (unsigned i = 0; i < 12; ++i)
    {
        hash ^= i < 6 ? rxMac[i] : fcMac[i - 6];
        hash *= UINT64_C(1099511628211);
    }
    hash ^= hash >> 48;
    for (unsigned i = 0; i < 6; ++i)
        uid[i] = (uint8_t)(hash >> (8 * i));
    // Keep the result valid for UID_IS_BOUND and the legacy weak-UID check.
    if (!(uid[0] | uid[1] | uid[2] | uid[3] | uid[4]) ||
        !(uid[2] | uid[3] | uid[4] | uid[5]))
        uid[2] = 1;
}

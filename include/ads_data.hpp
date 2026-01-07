#pragma once
#include <stdint.h>

struct Message {
    const char* text;
    bool blink;
};

struct Ad {
    const char* title;
    uint16_t amount;
    const Message* messages;
    uint8_t messageCount;
    uint16_t titleDurationMs;
};

extern const Ad g_ads[];
extern const uint8_t g_adsCount;

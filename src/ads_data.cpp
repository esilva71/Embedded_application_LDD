#include "../include/ads_data.hpp"

static const Message carsMessages[] = {
    {"Drive me crazy!", false},
    {"30-day moneyback guarantee", false}
};

static const Message pieMessages[] = {
    {"Making people float", true},
    {"They are hot and jammy", false}
};

static const Message washMessages[] = {
    {"Clean customers happy customers", true}
};

static const Message burgersMessages[] = {
    {"Free drinks included in menu", false},
    {"Burgermania! 2 for 59 SEK", true},
    {"Badabim... Bada BURGER!", true}
};

static const Message gymboMessages[] = {
    {"No more excuses! Only GAINS!", true},
    {"Pro Gymbono - 14 days free", false}
};

static uint16_t computeTitleDuration(uint16_t amount)
{
    if (amount < 2000)  return 5000;
    if (amount <= 4000) return 6000;
    return 7000;
}

const Ad g_ads[] = {
    { "CoolCars LLC",    5000, carsMessages,
    static_cast<uint8_t>(sizeof(carsMessages)/sizeof(carsMessages[0])),
    computeTitleDuration(5000) },

    { "Pie People",  2500, pieMessages,
    static_cast<uint8_t>(sizeof(pieMessages)/sizeof(pieMessages[0])),
    computeTitleDuration(2500) },

    { "Washomania",    4900, washMessages,
    static_cast<uint8_t>(sizeof(washMessages)/sizeof(washMessages[0])),
    computeTitleDuration(4900) },

    { "Holy Burgers",     1750, burgersMessages,
    static_cast<uint8_t>(sizeof(burgersMessages)/sizeof(burgersMessages[0])),
    computeTitleDuration(1750) },

    { "Gymbo James", 6700, gymboMessages,
    static_cast<uint8_t>(sizeof(gymboMessages)/sizeof(gymboMessages[0])),
    computeTitleDuration(6700) }
};

const uint8_t g_adsCount =
    static_cast<uint8_t>(sizeof(g_ads)/sizeof(g_ads[0]));

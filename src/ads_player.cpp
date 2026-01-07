#include "../include/ads_player.hpp"
#include "../include/ads_data.hpp"
#include "../include/lcd_driver.hpp"
#include "../include/millis.h"

enum class Phase : uint8_t {
    ShowTitle,
    ShowMessage
};

static Phase    s_phase        = Phase::ShowTitle;
static uint8_t  s_adIndex      = 0;
static uint8_t  s_msgIndex     = 0;
static uint32_t s_phaseStartMs = 0;

static const uint32_t MESSAGE_DURATION_MS = 10000;

static void showTitle(hd44780& lcd)
{
    lcd.clear();
    lcd.write_text(g_ads[s_adIndex].title);
}

static void showMessage(hd44780& lcd)
{
    lcd.clear();
    lcd.write_text(g_ads[s_adIndex].title);
    // Move cursor to second line, col 0
    // newline to move the cursor to the second line 
    lcd.write_text("\n");

    const Message& msg = g_ads[s_adIndex].messages[s_msgIndex];
    if (!msg.blink) {
        lcd.write_text(msg.text);
    } else {
        // Write once and subsequent blinking are handled by lcd.blink_text()
        lcd.write_text(msg.text);
    }
}

void ads_player_init(hd44780& lcd)
{
    s_phase        = Phase::ShowTitle;
    s_adIndex      = 0;
    s_msgIndex     = 0;
    s_phaseStartMs = millis_get();
    showTitle(lcd);
}

void ads_player_update(hd44780& lcd, uint32_t nowMs)
{
    const Ad& currentAd = g_ads[s_adIndex];

    switch (s_phase) {
    case Phase::ShowTitle:
        if (nowMs - s_phaseStartMs >= currentAd.titleDurationMs) {
            s_phase        = Phase::ShowMessage;
            s_msgIndex     = 0;
            s_phaseStartMs = nowMs;
            showMessage(lcd);
        }
        break;

    case Phase::ShowMessage: {
        const Message& msg = currentAd.messages[s_msgIndex];

        if (msg.blink) {
            // Keep blinking the current message position
            lcd.blink_text(msg.text);
        }

        if (nowMs - s_phaseStartMs >= MESSAGE_DURATION_MS) {
            ++s_msgIndex;

            if (s_msgIndex >= currentAd.messageCount) {
                s_msgIndex = 0;
                ++s_adIndex;
                if (s_adIndex >= g_adsCount)
                    s_adIndex = 0;

                s_phase        = Phase::ShowTitle;
                s_phaseStartMs = nowMs;
                showTitle(lcd);
            } else {
                s_phaseStartMs = nowMs;
                showMessage(lcd);
            }
        }
        break;
    }
    }
}

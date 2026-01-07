
#include "include/millis.h"
#include "include/lcd_driver.hpp"
#include "include/ads_player.hpp"

#include <avr/pgmspace.h>
#include <avr/interrupt.h>

class hd44780;

int main(void) {
    millis_init();
    sei();
    hd44780 lcd;
    ads_player_init(lcd);

    while(1) {
        uint32_t now = millis_get();
        ads_player_update(lcd, now);
    }

    return 0;
}

#pragma once
#include <stdint.h>

class hd44780;

void ads_player_init(hd44780& lcd);
void ads_player_update(hd44780& lcd, uint32_t nowMs);

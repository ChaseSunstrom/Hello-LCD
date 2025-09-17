#pragma once

#include "types.h"

// --- LCD low-level (4-bit) ---
void lcd_pulse_enable(void);
void lcd_send_nibble(uint8_t nib);
void lcd_send_byte(uint8_t data, uint8_t rs);
void lcd_command(uint8_t cmd);
void lcd_data(uint8_t data);
void lcd_init(void);
void lcd_set_cursor(uint8_t col, uint8_t row);
void lcd_data_string(const char *data);

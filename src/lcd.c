#include "lcd.h"
#include "defines.h"
#include "util.h"

// --- LCD low-level (4-bit) ---
void lcd_pulse_enable(void) {
  SET(E_PORT, E_BIT);
  _delay_us(1);
  CLR(E_PORT, E_BIT);
  _delay_us(100);
}

void lcd_send_nibble(uint8_t nib) {
  // D4
  if (nib & 0x1)
    SET(D4_PORT, D4_BIT);
  else
    CLR(D4_PORT, D4_BIT);
  // D5
  if (nib & 0x2)
    SET(D5_PORT, D5_BIT);
  else
    CLR(D5_PORT, D5_BIT);
  // D6
  if (nib & 0x4)
    SET(D6_PORT, D6_BIT);
  else
    CLR(D6_PORT, D6_BIT);
  // D7
  if (nib & 0x8)
    SET(D7_PORT, D7_BIT);
  else
    CLR(D7_PORT, D7_BIT);

  lcd_pulse_enable();
}

void lcd_send_byte(uint8_t data, uint8_t rs) {
  if (rs)
    SET(RS_PORT, RS_BIT);
  else
    CLR(RS_PORT, RS_BIT);
  lcd_send_nibble(data >> 4);
  lcd_send_nibble(data & 0x0F);
  _delay_us(50); // give it a little settle time
}

void lcd_command(uint8_t cmd) {
  lcd_send_byte(cmd, 0);
  // long ops need more
  if (cmd == 0x01 || cmd == 0x02)
    _delay_ms(5);
  else
    _delay_us(50);
}

void lcd_data(uint8_t data) { lcd_send_byte(data, 1); }

void lcd_init(void) {
  // directions
  SET(RS_DDR, RS_BIT);
  SET(E_DDR, E_BIT);
  SET(D4_DDR, D4_BIT);
  SET(D5_DDR, D5_BIT);
  SET(D6_DDR, D6_BIT);
  SET(D7_DDR, D7_BIT);

  _delay_ms(15);

  // 4-bit initialization sequence per HD44780
  lcd_send_nibble(0x03);
  _delay_ms(5);
  lcd_send_nibble(0x03);
  _delay_ms(5);
  lcd_send_nibble(0x03);
  _delay_us(150);
  lcd_send_nibble(0x02); // 4-bit

  lcd_command(0x28); // function set: 4-bit, 2-line, 5x8
  lcd_command(0x0C); // display on, cursor off, blink off
  lcd_command(0x01); // clear
  _delay_ms(2);
  lcd_command(0x06); // entry mode
}

void lcd_set_cursor(uint8_t col, uint8_t row) {
  // row: 0 or 1 for 16x2
  if (row > 1)
    row = 1;
  if (col > 15)
    col = 15; // clamp for 16 columns
  uint8_t addr = (row ? 0x40 : 0x00) + col;
  lcd_command(0x80 | addr); // Set DDRAM address
}

void lcd_data_string(const char *data) {
  uint8_t c = 0;
  while (data[c] != '\0' && c < 16) {
    lcd_data(data[c]);
    c++;
  }
}

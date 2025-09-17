#include "main.h"
#include "defines.h"
#include "lcd.h"
#include "types.h"
#include "util.h"

// tiny helpers
static __attribute__((used)) void _disable_wdt(void) {
  // timed sequence: WDCE (4) + WDE (3), then clear
  WDTCSR = (1 << 4) | (1 << 3);
  WDTCSR = 0x00;
}

static inline uint8_t _pgm_read_u8_far(uint32_t addr) {
  uint8_t b;
  RAMPZ = (uint8_t)(addr >> 16);
  uint16_t lo = (uint16_t)addr;
  __asm__ __volatile__("mov r30, %A1\n\t" // ZL
                       "mov r31, %B1\n\t" // ZH
                       "elpm %0, Z\n\t"   // read from flash via RAMPZ:Z
                       : "=r"(b)
                       : "r"(lo)
                       : "r30", "r31");
  return b;
}

static void _init_data(void) {
  uint8_t *dst = &__data_start;
  uint16_t n = (uint16_t)(&__data_end - &__data_start);
  uint32_t src = (uint32_t)&__data_load_start; // flash LMA
  for (uint16_t i = 0; i < n; ++i) {
    dst[i] = _pgm_read_u8_far(src + i);
  }
}
static __attribute__((used)) void _init_bss(void) {
  for (uint8_t *p = &__bss_start; p < &__bss_end; ++p)
    *p = 0;
}

static __attribute__((used)) void _start(void) {
  _disable_wdt();
  _init_data();
  _init_bss();

  static char string[] = "Hello, World!";
  static char string2[] = "YAYAYAY";

  lcd_init();
  lcd_set_cursor(0, 0);
  lcd_data_string(string);
  lcd_set_cursor(0, 1);
  lcd_data_string(string2);

  while (1) {
    RS_PORT ^= (1 << RS_BIT); // RS pin toggle
    _delay_ms(100);
  }
}

#include "util.h"
#include "types.h"

void _delay_us(uint16_t time) {
  // crude delay; assumes ~16 MHz CPU
  for (uint32_t i = 0; i < (16UL * time); ++i) {
    __asm__ __volatile__("nop");
  }
}
void _delay_ms(uint16_t time) { _delay_us(time * 1000u); }

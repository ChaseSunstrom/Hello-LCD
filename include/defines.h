#pragma once
#include "types.h"

// SFR helpers
#define _SFR_MEM8(_address) (*(volatile uint8_t *)(_address))
#define _SFR_MEM16(_address) (*(volatile uint16_t *)(_address))
#define SET(port, bit) ((port) |= (uint8_t)(1u << (bit)))
#define CLR(port, bit) ((port) &= ~(uint8_t)(1u << (bit)))

// Core regs
#define WDTCSR _SFR_MEM8(0x60)
#define RAMPZ _SFR_MEM8(0x5B)

// PORTB
#define PINB _SFR_MEM8(0x23)
#define DDRB _SFR_MEM8(0x24)
#define PORTB _SFR_MEM8(0x25)

// PORTH (addresses are >0xFF, still fine with _SFR_MEM8)
#define PINH _SFR_MEM8(0x100)
#define DDRH _SFR_MEM8(0x101)
#define PORTH _SFR_MEM8(0x102)

// RS → D7  → PH4
// E  → D8  → PH5
// D4 → D9  → PH6
// D5 → D10 → PB4
// D6 → D11 → PB5
// D7 → D12 → PB6
#define RS_PORT PORTH
#define RS_DDR DDRH
#define RS_BIT 4

#define E_PORT PORTH
#define E_DDR DDRH
#define E_BIT 5

#define D4_PORT PORTH
#define D4_DDR DDRH
#define D4_BIT 6

#define D5_PORT PORTB
#define D5_DDR DDRB
#define D5_BIT 4

#define D6_PORT PORTB
#define D6_DDR DDRB
#define D6_BIT 5

#define D7_PORT PORTB
#define D7_DDR DDRB
#define D7_BIT 6

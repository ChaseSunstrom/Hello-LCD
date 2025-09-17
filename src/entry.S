/* startup.S  — ATmega2560 vectors + reset */

    .section .vectors, "ax", @progbits
    .global _reset
    .extern _start

    /* Macro: if user didn't provide a handler symbol, alias to _default_isr */
    .macro VEC name
        .weak \name
        .set  \name, _default_isr
        jmp   \name
    .endm

    /* 0: RESET */
    jmp _reset

    /* 1..56: Interrupt vectors (names per avr-libc) */
    VEC(INT0_vect)
    VEC(INT1_vect)
    VEC(INT2_vect)
    VEC(INT3_vect)
    VEC(INT4_vect)
    VEC(INT5_vect)
    VEC(INT6_vect)
    VEC(INT7_vect)
    VEC(PCINT0_vect)
    VEC(PCINT1_vect)
    VEC(PCINT2_vect)
    VEC(WDT_vect)
    VEC(TIMER2_COMPA_vect)
    VEC(TIMER2_COMPB_vect)
    VEC(TIMER2_OVF_vect)
    VEC(TIMER1_CAPT_vect)
    VEC(TIMER1_COMPA_vect)
    VEC(TIMER1_COMPB_vect)
    VEC(TIMER1_COMPC_vect)
    VEC(TIMER1_OVF_vect)
    VEC(TIMER0_COMPA_vect)
    VEC(TIMER0_COMPB_vect)
    VEC(TIMER0_OVF_vect)
    VEC(SPI_STC_vect)
    VEC(USART0_RX_vect)
    VEC(USART0_UDRE_vect)
    VEC(USART0_TX_vect)
    VEC(ANALOG_COMP_vect)
    VEC(ADC_vect)
    VEC(EE_READY_vect)
    VEC(TIMER3_CAPT_vect)
    VEC(TIMER3_COMPA_vect)
    VEC(TIMER3_COMPB_vect)
    VEC(TIMER3_COMPC_vect)
    VEC(TIMER3_OVF_vect)
    VEC(USART1_RX_vect)
    VEC(USART1_UDRE_vect)
    VEC(USART1_TX_vect)
    VEC(TWI_vect)
    VEC(SPM_READY_vect)
    VEC(TIMER4_CAPT_vect)
    VEC(TIMER4_COMPA_vect)
    VEC(TIMER4_COMPB_vect)
    VEC(TIMER4_COMPC_vect)
    VEC(TIMER4_OVF_vect)
    VEC(TIMER5_CAPT_vect)
    VEC(TIMER5_COMPA_vect)
    VEC(TIMER5_COMPB_vect)
    VEC(TIMER5_COMPC_vect)
    VEC(TIMER5_OVF_vect)
    VEC(USART2_RX_vect)
    VEC(USART2_UDRE_vect)
    VEC(USART2_TX_vect)
    VEC(USART3_RX_vect)
    VEC(USART3_UDRE_vect)
    VEC(USART3_TX_vect)

    .text
    .type _reset, @function
_reset:
    /* Set stack to top of SRAM (RAMEND = 0x21FF on ATmega2560) */
    ldi  r16, hi8(0x21FF)
    out  SPH, r16
    ldi  r16, lo8(0x21FF)
    out  SPL, r16

    /* GCC ABI: r1 must be zero */
    clr  __zero_reg__

    /* (Optional) early watchdog off – WDTCSR is in data space: use STS
       ldi  r16, (1<<4)|(1<<3)       ; WDCE|WDE
       sts  0x0060, r16              ; WDTCSR address in data space
       clr  r16
       sts  0x0060, r16
    */

    rjmp _start

_default_isr:
    reti


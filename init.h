/*
 * 20190306.002 -> 12th April, 2025
 * OLED 128x32  -> 128x64
 *
 * File: init.h
 * Processor: PIC16F1825 -> PIC18F45K50
 * Author: wizlab.it && thetrung
 */

#ifndef INIT_H
#define	INIT_H
#include "commons.h"

// Functionalities 

// ==========================
// CONFIGURATION BITS
// ==========================
#pragma config OSC = INTIO67   // Internal oscillator, port function on RA6/7
#pragma config LVP = ON       // Low Voltage Programming disabled
#pragma config WDT = OFF       // Watchdog Timer disabled
#pragma config PBADEN = OFF    // PORTB<4:0> as digital I/O on reset
#pragma config MCLRE = OFF      // MCLR pin enabled

// ==========================
// DEFINE CLOCK FREQUENCY
// ==========================
#define _XTAL_FREQ 32000000UL   // 32 MHz internal oscillator

void Init_32Mhz(void) {
    // Step 2: Set the Internal Oscillator Frequency to 8 MHz
    // IRCF<2:0> = 111 selects the 8 MHz HFINTOSC source
    OSCCONbits.IRCF = 0b111; // 0b01110000; // 8 MHz
    
    // Step 3: Turn on the 4x PLL via software
    // PLLEN (Bit 6) of OSCTUNE enables the internal PLL
    OSCTUNEbits.PLLEN = 1;      
    
    // Step 4: Route the system clock to the primary block (FOSC settings)
    // SCS<1:0> = 00 forces the chip to look at the primary clock structure
    OSCCONbits.SCS = 0b00;      
}

#define SSD1306_128_32         // use 128x32 OLED.

void init(void);
void __interrupt() isr(void);

#endif
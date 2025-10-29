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
#define _XTAL_FREQ 8000000UL   // 8 MHz internal oscillator

#define SSD1306_128_32         // use 128x32 OLED.

void init(void);
void __interrupt() isr(void);

#endif
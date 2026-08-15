/*
 * OLED 128x32
 *
 + File: main.h
 * Processor: PIC18F4520
 * Author: thetrung
 */

#ifndef MAIN_H
#define	MAIN_H

#include "init.h"
//#include "adc.h"
#include "oled.h"
#include "i2c_master.h"
//#include "sram.h

void blink(void);
void pulse_clock();
void test_loop(void);
unsigned char read_Z84_address(void);
void write_Z84_data(unsigned char opcode);
#endif
/*
 * File:   main.c
 * Target: PIC18F4520
 * Compiler: XC8 v3.0.0
 */

//#include <xc.h>
#include "main.h"
#include "oled.h"


void blink(void){
    LATDbits.LATD3 = !LATDbits.LATD3; // Toggle LED
    delay(500);                  // 500 milliseconds delay
}

void main(void)
{
    // ==========================
    // INITIALIZATION
    // ==========================
    OSCCON = 0b01110000;  // Set internal oscillator to 8 MHz
    TRISDbits.RD3 = 0; // RB0 as output
    LATDbits.LATD3 = 0;   // Start LED off
    
    i2c_init(400000);
    blink();
    blink();
    init_OLED();
    blink();
    OLED_Printfi("        R E A D Y         "  ,0, 36);
    blink();
    blink();
    delay(1000);
    OLED_Erase_H_Line(0, 127, 36);
    
    
    // ==========================
    // MAIN LOOP
    // ==========================
    i16 count = 0;
    
    while (1)
    {
        /** NOTE :
         * sprintf (fixed_string_cache, new_string, args...);
         * OLED_text - fixed string cache of OLED driver 
         * OLED_Printf (string, X, Y) - normal string printing
         * OLED_Printfi (string, X, Y) - inversed text color printing 
         * OLED_Erase_H_Line(0, 127, 36) - erase 1st line @ 128 Pixels
         */
        sprintf(OLED_text, "       C O U N T : %d        ", count);
        OLED_Printf(OLED_text,0, 36);
        count++;    // Increment [count]
        blink();    // Blink after done.
        delay(1000);
    }
}

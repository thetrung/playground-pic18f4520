
//#include <xc.h>
#include "main.h"
#include "oled.h"
 
/**
 * Pulse Z80 Clock by HALF ( FALLING ~ RISING ) manually
 */
void pulse_clock(void){
    LATCbits.LATC2 = !LATCbits.LATC2;
//    delay(1);//us - not ms.
}
#define clk_LOW    LATCbits.LATC2 = 0
#define clk_HIGH    LATCbits.LATC2 = 1

/** 
 * Decode the address vector from RA5 and RE0..RE2
 */
unsigned char get_z80_port() {
    unsigned char port = 0;
    
    if (PORTAbits.RA5) port |= 0x01; // A0
    if (PORTEbits.RE0) port |= 0x02; // A1
    if (PORTEbits.RE1) port |= 0x04; // A2
    if (PORTEbits.RE2) port |= 0x08; // A3
    
    return port;
}
void config_Z80_PORT(void){
    // ==========================
    // CONFIG
    // ==========================   
    ADCON0 = 0x00;        // Disable ADC module conversion core
    ADCON1 = 0x0F;        // Force all pins to digital mode
    CMCON  = 0x07;        // Turn off analog comparators
    T1CONbits.T1OSCEN = 0; // Shut down Timer1 oscillator (Unlocks RC0/RC1)

    // Configure Data Bus (PortD) 
    TRISD = 0xFF;  // PORTD as Input (Connected to Z80 Data Bus D0-D7)
    
    // Configure Vector Bits 
    TRISAbits.TRISA5 = 1;  // A0. Configure RA5 as a Digital Input
    TRISEbits.TRISE0 = 1;  // A1. Configure RE0 as a Digital Input
    TRISEbits.TRISE1 = 1;  // A2. Configure RE1 as a Digital Input
    TRISEbits.TRISE2 = 1;  // A3. Configure RE2 as a Digital Input
    
    // Configure Custom Button 
    TRISAbits.TRISA0 = 1;
#define BUTTON_CLICK PORTAbits.RA0
    
    // Configure CLK as RC2
    TRISCbits.TRISC2 = 0; // RC2 as CLK = Digital Output 
    
    // Configure IOREQ + WR (RB1 ~ RB4 as INPUT) 
    TRISBbits.TRISB0 = 1; // M1
    TRISBbits.TRISB1 = 1; // IOREQ
    TRISBbits.TRISB2 = 1; // MREQ
    TRISBbits.TRISB3 = 1; // RD
    TRISBbits.TRISB4 = 1; // WR
#define Z80_M1    PORTBbits.RB0
#define Z80_IOREQ PORTBbits.RB1
#define Z80_MREQ  PORTBbits.RB2
#define Z80_RD    PORTBbits.RB3    
#define Z80_WR    PORTBbits.RB4
}

void main(void)
{
    // ==========================
    // INITIALIZATION
    // ==========================
    Init_32Mhz();
    config_Z80_PORT();
    delay(10000);//10k us
    i2c_init(400000);
    delay(100000);//100K us
    init_OLED(); 
     
// BUFFER Z80
#define BUFFER_SIZE 32
    char z80_buffer[BUFFER_SIZE];
    unsigned char buf_index = 0;
    
// Clear our software buffer
    for(int i = 0; i < BUFFER_SIZE; i++) 
        z80_buffer[i] = 0;     
    delay(10);
    
    OLED_Printf("WAITING Z80...    ", 0, 36);
    
    // 3. Main Loop
    while(1) {
        /* ========================
         *   File: out_char.asm 
         * ========================
            PORT_DISPLAY: EQU 0x00

            ORG 0x0000 ; ROM on Lower 32K 

            INIT:
              LD SP, 0x0000

            MAIN:
              LD A, 0x41              ; character 'A'
              OUT (PORT_DISPLAY), A   ; Send request

            HALT_LOOP:
              HALT                    ;LIGHT UP LED 
              JR HALT_LOOP
         */
        clk_LOW; // FALL ~ 
        
        // ----------------------------------------------------
        // 3. SAMPLE THE LINES IMMEDIATELY ON THE FALLING EDGE
        // ----------------------------------------------------
        if(Z80_IOREQ == 0 && Z80_WR == 0) {
        // Notice: 
//            OLED_Erase_H_Line(0, 127, 36);
//            sprintf(OLED_text, "Z80: IOREQ=%d WR=%d ", Z80_IOREQ, Z80_WR);
//            OLED_Printf(OLED_text,0, 36);
//            delay(3000);            
            
            // Verify if the target port is Port 0x00
            if (get_z80_port() == 0x00) {
                 
                // ~ RISE
                clk_HIGH;
                
                unsigned char incoming_byte = PORTD; // Need to be "unsigned char"
                sprintf(OLED_text,"(0x00) => %c ", incoming_byte);
                OLED_Erase_H_Line(0, 127, 36);                
                OLED_Printf(OLED_text,0, 36);    
                delay(100);
                
                // Accumulate standard printable ASCII characters
                if (incoming_byte >= 32 && incoming_byte <= 126) {
                    if (buf_index < (BUFFER_SIZE - 1)) {
                        z80_buffer[buf_index++] = incoming_byte;
                    }
                }
                // Handle Newline (0x0A) or full buffer -> Flush to Screen
                if (incoming_byte == 0x0 ||
                    incoming_byte == 0x0A ||
                    buf_index >= (BUFFER_SIZE - 1)) {
                    z80_buffer[buf_index] = '\0'; // Terminate string
                    
                    OLED_Erase_H_Line(0, 127, 36); // Erase the line..
                    sprintf(OLED_text, "(0x00): %s", z80_buffer);
                    OLED_Printf(OLED_text, 0, 36); 
                    buf_index = 0; // Reset buffer index
//                    delay(3000);   // wait to see 
                }      
                clk_LOW;// ~ FALL
            } 
            // 4. ESCAPE HATCH: Clock the Z80 until it releases the lines
            // This prevents us from double-reading the same OUT instruction
            // Typically, Pulse 2 clocks to escape.
//            int count = 0;
            while (Z80_IOREQ == 0 && Z80_WR == 0)  {
//                count++;
                pulse_clock();
//                sprintf(OLED_text, "  IOWR (pulse): %d      ", count);
//                OLED_Printf(OLED_text, 0, 24);
//                delay(1000);
            }
        } 
//        else if (BUTTON_CLICK == 0){
//                sprintf(OLED_text, " IORQ%d WR%d RD%d MREQ%d M1%d  ",
//                        Z80_IOREQ,
//                        Z80_WR,
//                        Z80_RD,
//                        Z80_MREQ,
//                        Z80_M1);
//                OLED_Printf(OLED_text, 0, 36);
//        }
        clk_HIGH; // ~ RISE  
    }
}
// ==========================
// MAIN LOOP
// ==========================
//    i16 count = 0;
//    return;
//    while (1)
//    {
//        /** NOTE :
//         * sprintf (fixed_string_cache, new_string, args...);
//         * OLED_text - fixed string cache of OLED driver 
//         * OLED_Printf (string, X, Y) - normal string printing
//         * OLED_Printfi (string, X, Y) - inversed text color printing 
//         * OLED_Erase_H_Line(0, 127, 36) - erase 1st line @ 128 Pixels
//         */
//        sprintf(OLED_text, "       C O U N T : %d        ", count);
//        OLED_Printf(OLED_text,0, 36);
//        count++;    // Increment [count]
////        blink();    // Blink after done.
//        delay(1000);
//    }
//}

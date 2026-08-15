
//#include <xc.h>
#include "main.h"
#include "oled.h"
 
/**
 * Pulse Z80 Clock by HALF ( FALLING ~ RISING ) manually
 */
void pulse_clk(void){
    LATCbits.LATC2 = 0;
    delay(2);
    LATCbits.LATC2 = 1;
    delay(2);
}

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

void main(void)
{
    // ==========================
    // INITIALIZATION
    // ==========================
    Init_32Mhz();
    i2c_init(400000);
    delay(100);
    
    init_OLED();
    delay(100);
    
    OLED_Printfi("        R E A D Y         "  ,0, 36); 
    delay(100);
    
    OLED_Erase_H_Line(0, 127, 36); 
 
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
    TRISBbits.TRISB1 = 1; // IOREQ
    TRISBbits.TRISB2 = 1; // MREQ
    TRISBbits.TRISB3 = 1; // RD
    TRISBbits.TRISB4 = 1; // WR
#define Z80_IOREQ PORTBbits.RB1
#define Z80_MREQ  PORTBbits.RB2
#define Z80_RD    PORTBbits.RB3    
#define Z80_WR    PORTBbits.RB4
    
    // BUFFER Z80
#define BUFFER_SIZE 32
    char z80_buffer[BUFFER_SIZE];
    unsigned char buf_index = 0;
 
    // Clear our software buffer
    for(int i = 0; i < BUFFER_SIZE; i++) z80_buffer[i] = 0;

     
    delay(1000);
    OLED_Printf("     CONFIG: DONE.     "  ,0, 36);
    delay(1000);
    
    OLED_Erase_H_Line(0, 127, 36);
    OLED_Printf("WAITING Z80...",0, 36);
    delay(100);
    
    // 3. Main Loop
    while(1) {
//        if(BUTTON_CLICK == 0) 
            pulse_clk();
        
        // ----------------------------------------------------
        // 3. SAMPLE THE LINES IMMEDIATELY ON THE FALLING EDGE
        // ----------------------------------------------------
        if (Z80_WR == 0 && Z80_IOREQ == 0) {
            
            OLED_Erase_H_Line(0, 127, 36);
            sprintf(OLED_text, "Z80: IOREQ=%d WR=%d ", Z80_IOREQ, Z80_WR);
            OLED_Printf(OLED_text,0, 36);
            delay(3000);
//            
            
            // Verify if the target port is Port 0x00
            if (get_z80_port() == 0x00) {
                 
                // We are currently in T2 (Falling Edge). 
                // To guarantee the data bus (D0-D7) is valid and stable,
                // we must advance the Z80 clock exactly ONE MORE half-step into Tw.
            
                pulse_clk();
                
                char incoming_byte = PORTD; // Safely read the stable data bus
                sprintf(OLED_text,"Z80: OUT (0x00), A=%c", incoming_byte);
                
                OLED_Erase_H_Line(0, 127, 36);                
                OLED_Printf(OLED_text,0, 36);    
                delay(3000);
                
                // Accumulate standard printable ASCII characters
                if (incoming_byte >= 32 && incoming_byte <= 126) {
                    if (buf_index < (BUFFER_SIZE - 1)) {
                        z80_buffer[buf_index++] = incoming_byte;
                    }
                }
                // Handle Newline (0x0A) or full buffer -> Flush to Screen
                else if (incoming_byte == 0x0 ||
                        incoming_byte == 0x0A ||
                        buf_index >= (BUFFER_SIZE - 1)) {
                    z80_buffer[buf_index] = '\0'; // Terminate string
                    
                    sprintf(OLED_text, "TEXT: %s", z80_buffer);
                    OLED_Printf(OLED_text, 0, 36); 
                    buf_index = 0; // Reset buffer index
                    delay(3000);   // wait to see 
                }        
            } 
            // 4. ESCAPE HATCH: Clock the Z80 until it releases the lines
            // This prevents us from double-reading the same OUT instruction
            while (Z80_IOREQ == 0 && Z80_WR == 0)  pulse_clk();
        
        } else {
                sprintf(OLED_text, " IOREQ=%d WR=%d MREQ=%d ",
                        Z80_IOREQ,
                        Z80_WR,
                        Z80_MREQ);
                OLED_Printf(OLED_text, 0, 36);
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
}

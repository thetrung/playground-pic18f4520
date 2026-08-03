/* 
 * File:   test_Z80.h
 * Author: thetrung
 *
 * Created on August 3, 2026, 9:18 PM
 */

#ifndef TEST_Z80_H
#define	TEST_Z80_H

/**
 * PINMAP :
 * 
 * DATA 
 * D4 = RA1
 * D3 = RA2
 * D5 = RA3
 * D6 = RA4
 * D2 = RA5
 * D7 = RE0
 * D0 = RE1
 * D1 = RC1
 * 
 * ADDRESS
 * A7 = RE2
 * A6 = RB2
 * A5 = RB3
 * A4 = RB1
 * A3 = RB4
 * A2 = RB0
 * A1 = RB5
 * A0 = RD7
 * 
 * CLK
 * pin6 = RD2
 * 
 * M1
 * pin27 = RD0
 * 
 * RESET
 * pin26 = RD1
 */
void init (void){
    // RESET = LOW
    LATDbits.LATD1 = 0; // RD1 
    pulse_clock();
    pulse_clock();
    pulse_clock();
}

void test_loop(void){
    LATDbits.LATD2 = 0;             // CLK = LOW
    if(PORTDbits.RD0 == 0){         // M1 = 0 ? 
        // Z84 is asking for data
        unsigned char address = read_Z84_address();
        OLED_Printfi("Z84 ask for data:",0, 36);
        delay(3000);
        sprintf(OLED_text, "Address: %d        ", address);
        OLED_Printf(OLED_text,0, 36);
        delay(3000);
        
        OLED_Printfi("Test NOP", 0, 36);
        write_Z84_data(0x00);
        delay(1000);
        
        for(int i = 0; i < 300; i++)
        pulse_clock(); // 300 cycles 
    }
}

void pulse_clock(void){
    LATDbits.LATD2 = 1;
    delay(100);
    LATDbits.LATD2 = 0;
    delay(100);
}

void write_Z84_data(unsigned char opcode) {
    // 1. Configure all data pins as outputs
    TRISAbits.TRISA1 = 0; TRISAbits.TRISA2 = 0; TRISAbits.TRISA3 = 0; TRISAbits.TRISA4 = 0; TRISAbits.TRISA5 = 0;
    TRISEbits.TRISE0 = 0; TRISEbits.TRISE1 = 0;
    TRISCbits.TRISC1 = 0;

    // 2. Map every bit of the opcode to your custom layout
    LATAbits.LATA1 = (opcode >> 4) & 1; // D4
    LATAbits.LATA2 = (opcode >> 3) & 1; // D3
    LATAbits.LATA3 = (opcode >> 5) & 1; // D5
    LATAbits.LATA4 = (opcode >> 6) & 1; // D6
    LATAbits.LATA5 = (opcode >> 2) & 1; // D2
    LATEbits.LATE0 = (opcode >> 7) & 1; // D7
    LATEbits.LATE1 = (opcode >> 0) & 1; // D0
    LATCbits.LATC1 = (opcode >> 1) & 1; // D1
}

unsigned char read_Z84_address(void) {
    unsigned char address = 0;

    // Bitwise reconstruction based on your map:
    if (PORTEbits.RE2) address |= (1 << 7); // A7
    if (PORTBbits.RB2) address |= (1 << 6); // A6
    if (PORTBbits.RB3) address |= (1 << 5); // A5
    if (PORTBbits.RB1) address |= (1 << 4); // A4
    if (PORTBbits.RB4) address |= (1 << 3); // A3
    if (PORTBbits.RB0) address |= (1 << 2); // A2
    if (PORTBbits.RB5) address |= (1 << 1); // A1
    if (PORTDbits.RD7) address |= (1 << 0); // A0

    return address;
}

void main_loop(){
    
//    
//    init();
     // RESET = LOW
//    OLED_Printfi(" RESET Z80 => LOW   ",0, 36);
//    LATDbits.LATD1 = 0; // RD1 
//    pulse_clock();
//    pulse_clock();
//    pulse_clock();
//    LATDbits.LATD1 = 1; // RD1 
//    blink();
//    
////    test_loop();
//    LATDbits.LATD2 = 0;             // CLK = LOW
//    if(PORTDbits.RD0 == 0){         // M1 = 0 ? 
//        // Z84 is asking for data
//        unsigned char address = read_Z84_address();
//        OLED_Printfi(" Z84 ask for data:   ",0, 36);
//        delay(3000);
//        sprintf(OLED_text, "Address: %d        ", address);
//        OLED_Printf(OLED_text,0, 36);
//        delay(3000);
//        
//        OLED_Printfi("    Test NOP     ", 0, 36);
//        write_Z84_data(0x00);
//        delay(1000);
//    }
//    else {
//         OLED_Printfi("  Found Nothing.   ",0, 36);
//    }
//    
//    for(int i = 0; i < 300; i++)
//    pulse_clock(); // 300 cycles 
//    
//    blink();
//    
//        // 1. HARDWARE RESET CYCLE
//    LATDbits.LATD1 = 0; // Force RESET Line LOW
//    for(int i = 0; i < 5; i++) {
//        pulse_clock();  // Clock must pulse while RESET is low
//    }
//    LATDbits.LATD1 = 1; // Release RESET (Z84 is now ready to boot)
//    
//    OLED_Printfi("  Z84 Booted...   ", 0, 36);
//    delay(1000);
//
//    // 2. THE CONTINUOUS INTERCEPT LOOP
//    while(1) {
//        // Step A: Drop Clock Low (Start of a T-State)
//        LATDbits.LATD2 = 0; 
//        
//        // Step B: Check if the Z84 is requesting an Opcode
//        if (PORTDbits.RD0 == 0) { 
//            sprintf(OLED_text, "Enter checking ...");
//            unsigned char address = read_Z84_address();
//            unsigned char opcode_to_send = 0x00; // Default to NOP
//
//            if (address == 0x00) {
//                opcode_to_send = 0x3E; // LD A, n
//                sprintf(OLED_text, "A:0x00->LD A,0x55");
//            } 
//            else if (address == 0x01) {
//                opcode_to_send = 0x55; // The value 0x55
//                sprintf(OLED_text, "A:0x01->Data 0x55");
//            } 
//            else if (address == 0x02) {
//                opcode_to_send = 0xD3; // OUT (n), A
//                sprintf(OLED_text, "A:0x02->OUT(01),A");
//            } 
//            else if (address == 0x03) {
//                opcode_to_send = 0x01; // Port 0x01
//                sprintf(OLED_text, "A:0x03->Port 0x01");
//            } 
//            else if (address == 0x04) {
//                opcode_to_send = 0x76; // HALT
//                sprintf(OLED_text, "A:0x04->HALT CPU ");
//            } 
//            else {
//                opcode_to_send = 0x00; // NOP safety net
//                sprintf(OLED_text, "A:0x%02X->NOP     ", address);
//            }
//
//            OLED_Printf(OLED_text, 0, 36);
//            write_Z84_data(opcode_to_send);
////            blink();
////            // Z84 active opcode fetch detected!
////            unsigned char address = read_Z84_address();
////            
////            // Format and update your OLED (Do this quickly or remove delays)
////            sprintf(OLED_text, "  A: 0x%02X -> NOP   ", address);
////            OLED_Printf(OLED_text, 0, 36);
////            
////            // Inject the NOP instruction (0x00)
////            write_Z84_data(0x00); 
////            blink();
//        }
//        
//        // Small delay to make the execution visible or let signals settle
//        delay(10); 
//        
//        // Step C: Drive Clock High (Z84 samples the data bus on this rising edge)
//        LATDbits.LATD2 = 1;
//        delay(10);
//        
//        // Step D: Release the Data Bus!
//        // Critically important: Set all PIC data pins back to INPUTS (TRIS=1) 
//        // so the PIC doesn't fight the Z84 during its internal operations.
//        TRISAbits.TRISA1 = 1; TRISAbits.TRISA2 = 1; TRISAbits.TRISA3 = 1; 
//        TRISAbits.TRISA4 = 1; TRISAbits.TRISA5 = 1;
//        TRISEbits.TRISE0 = 1; TRISEbits.TRISE1 = 1;
//        TRISCbits.TRISC1 = 1;
////        blink();
//    }
}

#endif	/* TEST_Z80_H */


/* 
 * File:   sram.h
 * Author: thetrung
 *
 * Created on August 4, 2026, 12:50 AM
 */

#ifndef SRAM_H
#define	SRAM_H

/* PIN-MAP : AS6C4008
 * A18-RA1              VCC-XXX
 * A16-RA2              A15-RB5
 * A14-RA3              A17-RB4
 * A12-RA4              WE -RB3
 * A7-RA5               A13-RB2
 * A6-RE0               A8 -RB1
 * A5-RE1               A9 -RB0
 * A4-RE2               A11-RD7
 * A3-RA7               OE -RD6
 * A2-RC0               A10-RD5
 * A1-RC1               CE -RD4
 * A0-RC2               DQ7-RC7
 * DQ0-RD0              DQ6-RC6
 * DQ1-RD1              DQ5-RC5
 * DQ2-RA0              DQ4-RD3
 * VSS-XXX              DQ3-RD2
 */

// --- Control Line Macros for AS6C4008 ---
#define CE_PIN   LATDbits.LATD4
#define OE_PIN   LATDbits.LATD6
#define WE_PIN   LATBbits.LATB3

// Data Bus Input/Output Macros
#define DATA_BUS_OUTPUT() do { \
    TRISDbits.TRISD0 = 0; TRISDbits.TRISD1 = 0; TRISAbits.TRISA0 = 0; \
    TRISDbits.TRISD2 = 0; TRISDbits.TRISD3 = 0; TRISCbits.TRISC5 = 0; \
    TRISCbits.TRISC6 = 0; TRISCbits.TRISC7 = 0; \
} while(0)

#define DATA_BUS_INPUT() do { \
    TRISDbits.TRISD0 = 1; TRISDbits.TRISD1 = 1; TRISAbits.TRISA0 = 1; \
    TRISDbits.TRISD2 = 1; TRISDbits.TRISD3 = 1; TRISCbits.TRISC5 = 1; \
    TRISCbits.TRISC6 = 1; TRISCbits.TRISC7 = 1; \
} while(0)


void GPIO_Init(void) {
    ADCON0 = 0x00;        // Disable ADC module conversion core
    ADCON1 = 0x0F;        // Force all pins to digital mode
    CMCON  = 0x07;        // Turn off analog comparators

    T1CONbits.T1OSCEN = 0; // Shut down Timer1 oscillator (Unlocks RC0/RC1)

    // --- FORCED UNLOCK SEQUENCE FOR RE0 (INDEX 6) ---
    TRISEbits.PSPMODE = 0; // 1. Turn off Parallel Slave Port mode explicitly
    TRISEbits.TRISE0 = 0;  // 2. Configure RE0 as a Digital Output
    TRISEbits.TRISE1 = 0;  // 3. Configure RE1 as a Digital Output
    TRISEbits.TRISE2 = 0;  // 4. Configure RE2 as a Digital Output
    LATEbits.LATE0 = 0;    // 5. Force the output latch down to Ground (0V)
    LATEbits.LATE1 = 0;
    LATEbits.LATE2 = 0;

    // Set all other address and control directions
    TRISAbits.TRISA1 = 0; TRISAbits.TRISA2 = 0; TRISAbits.TRISA3 = 0; TRISAbits.TRISA4 = 0;
    TRISAbits.TRISA5 = 0; TRISAbits.TRISA7 = 0;
    TRISAbits.TRISA6 = 1; // Keep RA6 as input
    
    TRISCbits.TRISC0 = 0; // A2
    TRISCbits.TRISC1 = 0; // A1
    TRISCbits.TRISC2 = 0; // A0
    
    TRISBbits.TRISB5 = 0; // A15
    TRISBbits.TRISB4 = 0; // A17
    TRISBbits.TRISB3 = 0; // WE
    TRISBbits.TRISB2 = 0; // A13
    TRISBbits.TRISB1 = 0; // A8
    TRISBbits.TRISB0 = 0; // A9
    
    TRISDbits.TRISD7 = 0; // A11
    TRISDbits.TRISD6 = 0; // OE
    TRISDbits.TRISD5 = 0; // A10
    TRISDbits.TRISD4 = 0; // CE

    LATD = 0x00; LATA = 0x00; LATC = 0x00; LATB = 0x00;
    CE_PIN = 1; OE_PIN = 1; WE_PIN = 1;
    DATA_BUS_INPUT(); 
}


void Set_Address(uint32_t addr) {
    // Map 19-bit address strictly to your finalized mapping configuration
    LATCbits.LATC2 = (addr >> 0) & 1;  // A0 (Updated to RC2)
    LATCbits.LATC1 = (addr >> 1) & 1;  // A1 (Updated to RC1)
    LATCbits.LATC0 = (addr >> 2) & 1;  // A2 (Updated to RC0)
    LATAbits.LATA7 = (addr >> 3) & 1;  // A3
    LATEbits.LATE2 = (addr >> 4) & 1;  // A4
    LATEbits.LATE1 = (addr >> 5) & 1;  // A5
    LATEbits.LATE0 = (addr >> 6) & 1;  // A6
    LATAbits.LATA5 = (addr >> 7) & 1;  // A7
    LATBbits.LATB1 = (addr >> 8) & 1;  // A8
    LATBbits.LATB0 = (addr >> 9) & 1;  // A9
    LATDbits.LATD5 = (addr >> 10) & 1; // A10
    LATDbits.LATD7 = (addr >> 11) & 1; // A11
    LATAbits.LATA4 = (addr >> 12) & 1; // A12
    LATBbits.LATB2 = (addr >> 13) & 1; // A13
    LATAbits.LATA3 = (addr >> 14) & 1; // A14
    LATBbits.LATB5 = (addr >> 15) & 1; // A15
    LATAbits.LATA2 = (addr >> 16) & 1; // A16
    LATBbits.LATB4 = (addr >> 17) & 1; // A17
    LATAbits.LATA1 = (addr >> 18) & 1; // A18
}

void SRAM_Write(uint32_t addr, uint8_t data) {
    Set_Address(addr);
    
    LATDbits.LATD0 = (data >> 0) & 1;  // DQ0
    LATDbits.LATD1 = (data >> 1) & 1;  // DQ1
    LATAbits.LATA0 = (data >> 2) & 1;  // DQ2
    LATDbits.LATD2 = (data >> 3) & 1;  // DQ3
    LATDbits.LATD3 = (data >> 4) & 1;  // DQ4
    LATCbits.LATC5 = (data >> 5) & 1;  // DQ5
    LATCbits.LATC6 = (data >> 6) & 1;  // DQ6
    LATCbits.LATC7 = (data >> 7) & 1;  // DQ7
    
    DATA_BUS_OUTPUT(); 
    __delay_us(5);     

    CE_PIN = 0; 
    WE_PIN = 0; 
    __delay_us(5); 
    
    WE_PIN = 1; // Data latched into memory array
    CE_PIN = 1; 
    
    DATA_BUS_INPUT(); 
    __delay_us(5);
}

uint8_t SRAM_Read(uint32_t addr) {
    uint8_t data = 0;
    
    DATA_BUS_INPUT(); 
    Set_Address(addr);
    __delay_us(5);

    CE_PIN = 0; 
    OE_PIN = 0; 
    __delay_us(10); 

    data |= ((uint8_t)PORTDbits.RD0 << 0);
    data |= ((uint8_t)PORTDbits.RD1 << 1);
    data |= ((uint8_t)PORTAbits.RA0 << 2);
    data |= ((uint8_t)PORTDbits.RD2 << 3);
    data |= ((uint8_t)PORTDbits.RD3 << 4);
    data |= ((uint8_t)PORTCbits.RC5 << 5);
    data |= ((uint8_t)PORTCbits.RC6 << 6);
    data |= ((uint8_t)PORTCbits.RC7 << 7);

    OE_PIN = 1; 
    CE_PIN = 1; 
    __delay_us(5);
    
    return data;
}

void walk_sram(void){
    uint8_t error_detected = 0;
    
     // First, clear memory by writing 0x00 to the base address
    SRAM_Write(0x00000, 0x00);

    // Test each of the 19 address lines individually
    for (uint8_t i = 0; i <19; i++) {
        uint32_t walk_address = ((uint32_t)1 << i); // Sets exactly ONE address bit high (e.g., A0, then A1, then A2...)
        uint8_t test_data = (uint8_t)(i & 0xFF);         // Unique data for each pin (1 to 19)
    // Test each of the 19 address lines individually
//    for (uint32_t i = 0; i <512; i++) {
//        uint32_t walk_address = (i); // Sets exactly ONE address bit high (e.g., A0, then A1, then A2...)
//        uint8_t test_data = (uint8_t)(i & 0xFF);         // Unique data for each pin (1 to 19)

        // Write unique data to the single-bit address
        SRAM_Write(walk_address, test_data);
        sprintf(OLED_text, "   write: %d      ", test_data);
        OLED_Printfi(OLED_text  ,0, 36);
        delay(5);
        
        // Read it back
        uint8_t read_back = SRAM_Read(walk_address);
        sprintf(OLED_text, "   read_back: %d      ", read_back);
        OLED_Printfi(OLED_text  ,0, 36);
        delay(5);

        // If it doesn't match, this specific address bit 'i' is broken
        if (read_back != test_data) {
            error_detected = 1;
             OLED_Printfi("    ERROR detected.   "  ,0, 36);
             delay(1000);
             
             sprintf(OLED_text, "write: %d read: %d  ", test_data ,read_back);
             OLED_Printfi(OLED_text  ,0, 36);
             delay(5000);
            // OPTIONAL DEBUG BENCHMARK: 
            // If you have a debugger or can read variables, 'i' tells you the failed line.
            // i=0 (A0), i=1 (A1), i=2 (A2), i=3 (A3), i=4 (A4), i=5 (A5), i=6 (A6), i=7 (A7)
            // i=8 (A8), i=9 (A9), i=10 (A10), i=11 (A11), i=12 (A12), i=13 (A13)
            // i=14 (A14), i=15 (A15), i=16 (A16), i=17 (A17), i=18 (A18)
            
            //break; // Stop at the first broken pin
        }
    }

    OLED_Printfi("  WALK TEST FINISHED.  "  ,0, 36);  
    delay(3000);
}

void test_pattern(void){
        // --- Execution Test Block ---
    uint32_t test_address = 0x7FFFF; // Test address (any value up to 0x7FFFF)
    uint8_t test_pattern = 123;     // Alternating bit pattern: 01010101
    uint8_t read_back = 0;

    SRAM_Write(test_address, test_pattern);
    delay(100);
    read_back = SRAM_Read(test_address);

    if (read_back == test_pattern) {
        OLED_Printfi("    matched test pattern   "  ,0, 36);
    } else {
        OLED_Printfi("    wrong test pattern   "  ,0, 36);  
    }
    
      delay(1000);
        sprintf(OLED_text, "   read_back: %d      ", read_back);
        OLED_Printfi(OLED_text  ,0, 36);
    delay(3000);
}


#endif	/* SRAM_H */


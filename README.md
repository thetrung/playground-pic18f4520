playground for PIC18F4520
============================
![alt](https://github.com/thetrung/playground-pic18f4520/blob/main/Images/Test_4520.jpg)

Setup "boilplate" project for PIC18F4520 microcontroller to work on almost any kind of stuffs.


### SPECS 
PIC18F4520 is like upgraded version of PIC16F887/877A with beefier RAM (1.5KB) & Flashh (32KB), more Timers (4xTMR), more I/O...

### INHERITANCES
Since most drivers were optimized to run flawlessly on pic16f887/877A with very little RAM (368 bytes) & Flash (14KB), it feel like nothing on 4520 with some limitations like in OLED driver.

![alt](https://github.com/thetrung/playground-pic18f4520/blob/main/Images/Test_PIC18F4520_OLED.jpg)

### DRIVERS
- OLED Driver : doesn't use 1KB buffer as full graphical mode, but write directly on target device VRAM to display or erase something on-fly.
- I2C Master Mode : use to control that OLED only, take UART for anything else.
- UART Driver : will add soon.
- ADC : has demo to auto-discover stable pin & read 14 analog pins at once.

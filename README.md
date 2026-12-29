\# Car Black Box



An automotive event data recorder (Car Black Box) built on the \*\*PIC18F4580\*\* microcontroller in Embedded C using \*\*MPLAB X IDE\*\*. It logs critical vehicle events with real-time timestamps, displays live status on a Character LCD, and supports event viewing/downloading via UART.



\## Key Modules \& Files

\- \*\*`main.c` \& `black\_box.c` / `black\_box.h`:\*\* Core state machine and event logging logic.

\- \*\*`adc.c` / `adc.h`:\*\* Reads vehicle speed (simulated via potentiometer) using the ADC.

\- \*\*`matrix\_keypad.c` / `matrix\_keypad.h`:\*\* Handles user input for gear changes, collision events, and menu navigation.

\- \*\*`i2c\_ds1307.c` / `i2c\_ds1307.h`:\*\* Interfaces with the DS1307 Real-Time Clock (RTC) over I2C to timestamp events.

\- \*\*`clcd.c` / `clcd.h`:\*\* Displays live dashboard data, speed, gear, time, and menu options on the Character LCD.

\- \*\*`uart.c` / `uart.h`:\*\* Enables serial communication to download/view logged events on a PC terminal.



\## Tools \& Hardware

\- \*\*Microcontroller:\*\* PIC18F4580

\- \*\*IDE:\*\* MPLAB X IDE

\- \*\*Language:\*\* Embedded C

\- \*\*Protocols:\*\* I2C (DS1307 RTC), UART



\## How to Open \& Build

1\. Open \*\*MPLAB X IDE\*\*.

2\. Open the \*\*`Car Black Box.X`\*\* project folder.

3\. Click \*\*Clean and Build\*\* to compile the firmware.


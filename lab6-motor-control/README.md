# Lab 6: Motor control

Speed control of a PC fan with PWM from the ATmega32U4, written in C. A potentiometer sets the speed from 0 to 100 percent, and keys on the keypad start and stop the motor.

## What the assignment required

The program had to read a potentiometer with the ADC and turn it into a percentage, and drive the fan with a PWM signal from one of the timers. The ADC reads one input, ADC1, against ground with the 5 V reference, keeps only the top 8 bits of each result and delivers it in an interrupt. The PWM comes from Timer 3 in 8-bit fast PWM mode with a prescaler of 64, on the output pin OC3A (PC6), where the value in the compare register sets how much of each period the signal is high. A state machine following a diagram in the assignment controls when the motor may run, and the display shows the state and the motor value. The signal was to be checked on an oscilloscope for duty cycle and frequency before the fan was connected. Trying other PWM settings and reading the fan's speed from its tachometer wire were optional.

## What was built

A state machine with the states off, on and running. The motor can only be switched on when the potentiometer is at zero. From then on it starts running when the potentiometer is turned up and follows it. One key switches it on and another switches it off. The display shows the state on the first row and the potentiometer value on the second. The 0 to 100 percent value is mapped onto the compare register's range of 0 to 255, and with a 16 MHz clock the PWM runs at about 1 kHz. The optional parts were not done.

## How it works

`Lab6_2.c` has the state machine. `motor/` sets up the timer for PWM and sets the speed, and `regulator/` reads the potentiometer. It is the temperature module from Lab 5 adapted for this lab. The display, keypad and delay modules come from the earlier labs.

## Hardware, language and tools

ATmega32U4 on an Arduino board, a 4-wire PC fan with its PWM wire on PC6, a potentiometer on A4, and the LCD and keypad circuit from the earlier labs. Written in C in Atmel Studio 7 with AVR-GCC.

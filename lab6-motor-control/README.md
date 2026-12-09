# Lab 6: Motor control

Speed control of a PC fan with PWM from the ATmega32U4, written in C. A potentiometer sets the speed from 0 to 100 percent, and keys on the keypad start and stop the motor.

## What the assignment required

The program had to read a potentiometer with the ADC and turn it into a percentage, and drive the fan with a PWM signal from one of the timers. A state machine had to control when the motor may run, following a state diagram in the assignment, and show the state and the motor value on the display. The PWM signal was to be checked on an oscilloscope before the fan was connected.

## What was built

A state machine with the states off, on and running. The motor can only be switched on when the potentiometer is at zero, starts running when the potentiometer is turned up, and follows it from then on. One key switches it on and another switches it off. The PWM runs at about 1 kHz. The optional parts, other PWM settings and reading the fan's speed, were not done.

## How it works

`Lab6_2.c` has the state machine. `motor/` sets up the PWM and sets the speed, and `regulator/` reads the potentiometer. It is the temperature module from Lab 5 adapted for this lab. The display, keypad and delay modules come from the earlier labs.

## Hardware, language and tools

ATmega32U4 on an Arduino board, a 4-wire PC fan, a potentiometer, and the LCD and keypad circuit from the earlier labs. Written in C in Atmel Studio 7.

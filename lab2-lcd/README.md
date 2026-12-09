# Lab 2: LCD

A 16x2 character display added to the keypad circuit from Lab 1, programmed in AVR assembly. Every key press is printed on the display.

## What the assignment required

The display controller needs pauses of known length between commands, so the first part was to write delay routines and check them with an oscilloscope. `delay_1_micros` had to take exactly 1 µs including the call and return, which at 16 MHz is 16 clock cycles, and `delay_micros` had to wait a given number of microseconds.

The display is an HD44780-compatible LCD connected in 4-bit mode. Only the data lines D4 to D7 are used, so every byte is sent as two halves, the RS line tells the display whether a byte is a command or a character, and a pulse on the E line makes it read the data. The course handed out a driver for this, and the task was to extend it with a macro for writing a character and a setting that hides the cursor, and to place text at given positions by setting the display's memory address. The final program had to print the code of each pressed key as a hexadecimal character on the second row. One press gives exactly one character, so a held key must not repeat, and the keys had to be debounced in software with the delay routines.

## What was built

Delay routines counted in clock cycles, and a main program that prints "KEY:" on the first row and then each new key press on the second. The program remembers the last key code and only prints when the code changes, so a held key prints once. The key code is turned into an ASCII character from 0 to 9 or A to B before it is printed. The keypad scan waits 20 ms at each key, which debounces it. The earlier test programs that print "HELLO" and "HELLO WORLD" at set positions are still in the main file, commented out.

## How it works

`lab2_part2_IS/lab2_part2_IS.asm` is the main program and includes `delay.inc` with the delay routines and `lcd.inc` with the display driver. The display driver was handed out by the course, with the macro and the cursor setting added in this lab.

## Hardware, language and tools

ATmega32U4 on an Arduino board at 16 MHz, an HD44780-compatible 16x2 LCD in 4-bit mode with data on PF4 to PF7, RS on PD6 and E on PD7, a potentiometer for the contrast, and the keypad circuit from Lab 1. Written in AVR assembly in Atmel Studio 7.

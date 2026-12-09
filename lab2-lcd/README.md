# Lab 2: LCD

A 16x2 character display added to the keypad circuit from Lab 1, programmed in AVR assembly. Every key press is printed on the display.

## What the assignment required

The display driver needs exact timing, so the first part was to write delay routines for microseconds and milliseconds and check them with an oscilloscope. Then the display was connected in 4-bit mode and the course's display driver was extended with a macro for writing a character and a setting that hides the cursor. The final program had to print each pressed key on the display, one character per press, with the keys debounced in software.

## What was built

Delay routines tuned to the 16 MHz clock, and a main program that prints "KEY:" on the first row and then the code of each pressed key on the second. A held key only prints once, because the program ignores a key that is the same as the previous one. The keypad scan waits a few milliseconds at each key, which debounces it.

## How it works

`lab2_part2_IS/lab2_part2_IS.asm` is the main program and includes `delay.inc` with the delay routines and `lcd.inc` with the display driver. The display driver was handed out by the course, with the macro and the cursor setting added in this lab.

## Hardware, language and tools

ATmega32U4 on an Arduino board, an HD44780-compatible 16x2 LCD with a contrast potentiometer, and the keypad circuit from Lab 1. Written in AVR assembly in Atmel Studio 7.

# Lab 1: Keypad driver

A keypad driver for the ATmega32U4, written in AVR assembly. It was the first lab where I programmed the microcontroller, and the later labs in the course build on this driver.

## What the assignment required

The task was to read a numeric keypad by polling. A 4555 decoder selects the column and a 4051 multiplexer selects the row, so the keypad needs five pins instead of seven. The driver returns the code of the pressed key, or a "no key" value, and the main program shows the code on a row of LEDs.

## What I built

A subroutine steps through every key address, waits for the multiplexer to settle and returns the first key that reads as pressed. The main loop calls it all the time and shows the result on four LEDs. The scan covers all 16 keys, which was an optional extension.

## How it works

Everything is in `Lab1/main.asm`, with the pin setup, the `read_keyboard` routine and the main loop.

## Hardware, language and tools

ATmega32U4 on an Arduino board, a 4x4 keypad, a 4555 decoder, a 4051 multiplexer and LEDs. Written in AVR assembly in Atmel Studio 7.

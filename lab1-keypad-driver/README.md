# Lab 1: Keypad driver

A keypad driver for the ATmega32U4, written in AVR assembly. It was the first lab where the microcontroller was programmed, and the later labs build on this driver.

## What the assignment required

The lab was built up in steps. It started with a minimal program that lights the built-in LED on PC7, and with toggling that pin to measure the execution time of a few instructions on an oscilloscope. Next, one column of the keypad was wired straight to PB4 to PB7 with pull-up resistors, and the keys 1, 4, 7 and \* were read and shown on four LEDs on PF4 to PF7.

The circuit was then rebuilt so that the whole keypad is read through two chips. A 4555 decoder selects one column at a time and a 4051 multiplexer selects one row, so a 4-bit address on PB4 to PB7 picks a single key and its state can be read on one input, PE6. This needs five pins instead of seven. The driver `read_keyboard` had to step through the addresses by polling and return the address of the pressed key, or `NO_KEY` (0x0F) when no key is pressed. The multiplexer needs some time after an address change before its output is valid, so the address-to-output delay had to be looked up in the 4051 datasheet and covered with NOP instructions. Wiring the fourth column and handling all 16 keys was optional.

## What was built

A polling routine steps the address through all 16 keys, waits a fixed number of NOPs for the multiplexer to settle, and returns the first address where PE6 reads high. The main loop calls it all the time, shifts the key code into the upper four bits and writes it to PORTF, so the LEDs show the code of the pressed key in binary. The built-in LED on PC7 lights while a key is pressed. Register names and constants are defined with `.DEF` and `.EQU`, so the code reads `TEMP`, `RVAL` and `NO_KEY` instead of bare register numbers and values.

## How it works

Everything is in `Lab1/main.asm`, with the pin setup, the `read_keyboard` routine and the main loop.

## Hardware, language and tools

ATmega32U4 on an Arduino board at 16 MHz, a 4x4 keypad, a 4555 decoder, a 4051 multiplexer, an LED array with a resistor network, and an oscilloscope for the timing measurements. Written in AVR assembly in Atmel Studio 7.

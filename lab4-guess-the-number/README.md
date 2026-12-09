# Lab 4: Guess the number

A guess-the-number game in C for the ATmega32U4. The game picks a number from 1 to 100 and the player guesses it on the keypad, with hints on the display. It was the first lab in C.

## What the assignment required

The course handed out the game split into modules for the display, the keypad and the user interface, with parts missing in each. The task was to move the delay routines from the assembly labs into an assembly file that C can call, write the bit macros the drivers depend on, and complete the display driver, the keypad driver and the number input. Number input had to support erasing a digit. Finally the game itself had to read the guesses and count them.

## What was built

The missing parts of every module, so the game runs from start to finish. The delay routines from the earlier labs are callable from C, the drivers write text and read keys, and the number input waits for each key to be released and erases a digit when \* is pressed.

## How it works

The program is built in layers. `lab4.c` starts the game in `guess_nr.c`, which talks to the player through `hmi/`. That module uses the display driver in `lcd/` and the keypad driver in `numkey/`, which use the macros in `common.h` and the delays in `delay/delay_asm.s`. `random/` seeds the random numbers from the noise on an unconnected analog pin.

## Hardware, language and tools

ATmega32U4 on an Arduino board with the LCD and keypad circuit from the earlier labs. Written in C and AVR assembly in Atmel Studio 7.

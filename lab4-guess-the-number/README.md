# Lab 4: Guess the number

A guess-the-number game in C for the ATmega32U4. The game picks a number from 1 to 100 and the player guesses it on the keypad, with hints on the display. It was the first lab in C.

## What the assignment required

The course handed out the game split into modules in layers, from the game at the top down to drivers for the display and keypad, with parts missing in each. The delay routines from the assembly labs had to be moved into a GNU assembler file and exported so C code can call them, which also meant following the compiler's rules for which registers a routine may use. The bit macros in `common.h` had to be written. `SET_BIT` and `CLR_BIT` change one bit of a register, and `SET_BIT_LEVELS` changes a group of bits while leaving the rest of the register as it was, which the display and keypad drivers rely on.

In the display driver the cursor settings had to be filled in and `lcd_write_str()` written by walking through the string with a pointer. In the keypad driver `numkey_read()` had to return the character of the pressed key. The number input `input_int()` had to wait for each key to be released and let the player erase a digit with \*. Finally the game had to read each guess with `input_int()` and count the guesses, and the code had to build without errors or warnings.

## What was built

The missing parts of every module, so the game runs from start to finish. The delay routines are callable from C, the display driver writes text, and the keypad driver steps through the 12 key addresses, waits 1 ms at each and looks up the character of the pressed key in a table. The number input erases a digit by moving the cursor back, writing a space and moving back again, and waits until the key is released before reading the next one. The game answers each guess with "Too low!", "Too high!" or "Correct number!" and counts the guesses.

## How it works

The program is built in layers. `lab4.c` starts the game in `guess_nr.c`, which talks to the player through `hmi/`. That module uses the display driver in `lcd/` and the keypad driver in `numkey/`, which use the macros in `common.h` and the delays in `delay/delay_asm.s`. `random/` seeds the random numbers from the noise on an unconnected analog pin.

## Hardware, language and tools

ATmega32U4 on an Arduino board with the LCD and keypad circuit from the earlier labs. Written in C and AVR assembly in Atmel Studio 7 with AVR-GCC.

# Lab 3: Dice game

An electronic dice with statistics, written in AVR assembly for the ATmega32U4. It was the last assembly lab, where the keypad and display code from Labs 1 and 2 came together in one structured program.

## What the assignment required

The program had to be split into include files with one part in each, every file with a header and a fixed order of definitions, setup, internal routines and routines used by other files, and a main program that only sets things up and loops. The keypad code was to return characters instead of key numbers, by looking them up in a table stored in program memory. Text was also to be stored in program memory, first with a fixed length and then ended by a zero byte, and printed by a general routine and a `PRINTSTRING` macro.

On top of that came the dice game itself. Holding a key rolls the dice and releasing it shows the value, with a welcome text at start. The statistics, the number of throws in total and for each side, were to be kept in SRAM with routines to store, read and clear them, reached through a pointer instead of a chain of comparisons. The statistics are shown by a module the course provided, and a monitor program from the course was to be connected to a key as well.

## What was built

The display shows a welcome text and then asks the player to press 2. While 2 is held, a counter cycles through the values 1 to 6, and the value it stops at when the key is released is the result, so the outcome depends on how long the key is held. Every throw is saved to the statistics. Other keys show the statistics, clear them, or start the course's monitor program.

The key table and the text strings are read from program memory with the `LPM` instruction through the Z pointer. The statistics take 7 bytes of SRAM from address 0x100, one byte for the total and one for each side, and the X pointer plus the dice value points straight at the right byte. The keypad scan waits 5 ms at each key with a delay routine instead of a row of NOPs.

## How it works

`lab3.asm` is a short main program that includes the other files. `keyboard.inc` reads the keypad, `Tarning.inc` has the dice and the key handling, `stat_data.inc` stores the statistics in SRAM, and `lcd.inc` and `delay.inc` come from Lab 2 with the print routine added. `stats.inc` and `monitor.inc` were provided by the course.

## Hardware, language and tools

ATmega32U4 on an Arduino board with the LCD and keypad circuit from the earlier labs. Written in AVR assembly in Atmel Studio 7.

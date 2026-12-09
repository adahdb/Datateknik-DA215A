# Lab 3: Dice game

An electronic dice with statistics, written in AVR assembly for the ATmega32U4. It was the last assembly lab, where the keypad and display code from Labs 1 and 2 came together in one structured program.

## What the assignment required

The program had to be split into include files with one part in each. The keypad code was to return characters by looking them up in a table in program memory, and text was to be stored in program memory and printed with a general print routine. On top of that came the dice game itself, where holding a key rolls the dice and releasing it shows the value. The statistics, the number of throws in total and for each side, were to be kept in SRAM and shown through a statistics module provided by the course.

## What was built

The display shows a welcome text and then asks the player to press 2. While 2 is held, a counter cycles through the values 1 to 6, and the value it stops at when the key is released is the result. Every throw is saved to the statistics. Other keys show the statistics, clear them, or start the course's monitor program.

## How it works

`lab3.asm` is a short main program that includes the other files. `keyboard.inc` reads the keypad, `Tarning.inc` has the dice and the key handling, `stat_data.inc` stores the statistics in SRAM, and `lcd.inc` and `delay.inc` come from Lab 2 with the print routine added. `stats.inc` and `monitor.inc` were provided by the course.

## Hardware, language and tools

ATmega32U4 on an Arduino board with the LCD and keypad circuit from the earlier labs. Written in AVR assembly in Atmel Studio 7.

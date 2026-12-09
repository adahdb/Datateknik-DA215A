# Datateknik (DA215A)

Lab work from this course at Malmö University. The course had two parts. The electronics part covered DC circuits and measuring voltage and current, amplifiers and operational amplifiers, diodes and transistors, combinational and sequential digital circuits, capacitors, AD and DA conversion, and how a microprocessor and memory are built. The embedded systems part covered programming the ATmega32U4 microcontroller, first in AVR assembly and then in C, with polling, interrupts, state machines, the ADC and PWM.

The embedded labs build on each other. The keypad from Lab 1 and the display from Lab 2 are used in every later lab, and the C modules from Lab 4 are reused in Labs 5 and 6.

## Embedded systems labs

| Lab | Folder | What it does |
|---|---|---|
| 1 | [lab1-keypad-driver](lab1-keypad-driver) | Reads a numeric keypad through a decoder and a multiplexer, in assembly |
| 2 | [lab2-lcd](lab2-lcd) | Prints each key press on a 16x2 LCD, in assembly |
| 3 | [lab3-dice-game](lab3-dice-game) | Electronic dice with statistics, in assembly |
| 4 | [lab4-guess-the-number](lab4-guess-the-number) | Guess-the-number game on the keypad and display, in C |
| 5 | [lab5-temperature-meter](lab5-temperature-meter) | Temperature meter with an LM35 sensor and an interrupt-driven ADC, in C |
| 6 | [lab6-motor-control](lab6-motor-control) | PWM speed control of a PC fan, in C |

## Electronics labs

These labs were done on a breadboard with measuring instruments and handed in as reports, so there is no code for them here.

| Lab | Topic |
|---|---|
| 1 | Measuring voltage and current |
| 2 | Series and parallel circuits |
| 3 | The operational amplifier |
| 4 | Combinational circuits |
| 5 | Sequential circuits |
| 6 | Oscillator and memory circuit |
| 7 | DA and AD converters |

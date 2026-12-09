# Lab 5: Temperature meter

A temperature meter in C for the ATmega32U4. An LM35 sensor is read with the microcontroller's ADC, and the temperature is shown on the display in Celsius, Fahrenheit or both.

## What the assignment required

The program had to reuse the modules from Lab 4 and be written as a state machine, with one state for each way of showing the temperature and keys 1 to 3 to switch between them. The ADC had to be set up to read the sensor with 10x gain and deliver its results through an interrupt instead of the program waiting for them. The circuit was first tested with a potentiometer and then with the sensor.

## What was built

The state machine and the ADC setup. The ADC converts all the time and the interrupt routine keeps the latest value, while the main loop reads the keypad and shows the temperature in the chosen unit. The optional parts, a software filter and a direct Fahrenheit calculation, were not done.

## How it works

`main.c` has the state machine and formats the text for the display. `temp/` sets up the ADC, handles the interrupt and converts the value to a temperature. The display, keypad and delay modules come from Lab 4.

## Hardware, language and tools

ATmega32U4 on an Arduino board, an LM35 temperature sensor, and the LCD and keypad circuit from the earlier labs. Written in C in Atmel Studio 7.

# Lab 5: Temperature meter

A temperature meter in C for the ATmega32U4. An LM35 sensor is read with the microcontroller's ADC, and the temperature is shown on the display in Celsius, Fahrenheit or both.

## What the assignment required

The program had to reuse the modules from Lab 4 together with a temperature module from the course, and be written as a state machine. There is one state for each way of showing the temperature, Celsius, Fahrenheit or both, and keys 1 to 3 switch between them. The display shows "TEMPERATURE:" on the first row and the value on the second, using the display's own degree sign.

The ADC setup in the temperature module had to be completed. It uses the 5 V supply as reference and measures the difference between two analog inputs, ADC1 against ADC0, with 10x gain, since the sensor's voltage is small. Each result had to be picked up in an interrupt routine instead of the program waiting for the conversion to finish. The circuit was first tested with a potentiometer giving 0 to 0.5 V and then with the LM35. A software filter that averages the last few readings and a Fahrenheit calculation straight from the ADC value were optional.

## What was built

The state machine and the ADC setup. The ADC runs in free-running mode, starting a new conversion as soon as the previous one is done, and the interrupt routine stores each result in a variable shared with the main program. The interrupt routine also toggles a pin, which was used for checking the conversion rate on the oscilloscope. The main loop reads the keypad, picks the next state and writes the temperature to the display with `sprintf`. The conversion from ADC value to degrees is the course's code. The optional parts were not done.

## How it works

`main.c` has the state machine and formats the text for the display. `temp/` sets up the ADC, handles the interrupt and converts the value to a temperature. The display, keypad and delay modules come from Lab 4.

## Hardware, language and tools

ATmega32U4 on an Arduino board, an LM35 temperature sensor on A4 (ADC1) with A5 (ADC0) as reference, a potentiometer for testing, and the LCD and keypad circuit from the earlier labs. Written in C in Atmel Studio 7 with AVR-GCC.

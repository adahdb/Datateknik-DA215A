/*
 * Lab5.c
 *
 *	Created: 2025-09-07 15:32:04
 *	Author: Adnan Alahdab & Omar Yassin
 *	Date: 2025-09-07
 */ 

#include <avr/io.h>
#include "hmi/hmi.h"                 // HMI: display och knappar
#include "numkey/numkey.h"           // Nummerknapp-interface
#include "regulator/regulator.h"     // Regulator (potentiometer via ADC)
#include "delay/delay.h"             // Fördröjningsbibliotek
#include "lcd/lcd.h"                 // LCD-displayfunktioner
#include <stdio.h>                   // För sprintf()

// Definierar tillstånd för motorns tillståndsmaskin
enum state
{
	MOTOR_OFF,      // Visa temperatur i Celsius
	MOTOR_ON,       // Visa temperatur i Fahrenheit
	MOTOR_RUNNING   // Visa både Celsius och Fahrenheit
};
typedef enum state state_t;


int main(void)
{
	hmi_init();        // Initiera HMI-system (display, knappar)
	temp_init();       // Initiera temperatur-sensor (ADC)
	motor_init();      // Initiera PWM för motorstyrning

	char key;                        // Variabel för tangenttryckning
	state_t nextstate;               // Nästa tillstånd
	state_t currentstate = MOTOR_OFF; // Startläge: MOTOR_OFF

	char tempStr[17];                // Textbuffer för visning av värden

	char str1[] = "MOTOR ON";
	char str2[] = "MOTOR OFF";
	char str3[] = "MOTOR RUNNING"; 
	
	uint8_t regulator = 0;           // Variabel för regulatorvärde 
	
	/* Huvudloop */
	while (1)
	{
		char key = numkey_read();                // Läs knapptryckning
		uint8_t power = regulator_read_power();  // Läs ADC-värde (motorstyrka)
		nextstate = currentstate;                // Anta att vi stannar i nuvarande tillstånd

		// Tillståndsbyte
		if (currentstate == MOTOR_OFF) {
			if(key == '2' && power == 0) {
				nextstate = MOTOR_ON; 
			}
		}

		else if (currentstate == MOTOR_ON) {
			if (key == '1')
				nextstate = MOTOR_OFF;
			else if (power > 0)
				nextstate = MOTOR_RUNNING;
		}

		else if (currentstate == MOTOR_RUNNING) {
			if(key == '1'){
				nextstate = MOTOR_OFF; 
			}
		}

		// Display och motorkontroll beroende på tillstånd
		switch (currentstate)
		{
			case MOTOR_OFF:
				sprintf(tempStr, "%u%%", power);          // Visa nuvarande effekt i %
				output_msg(str2, tempStr, 0);             // Visa "MOTOR OFF"
				motor_set_speed(0);                       // Sätt motorn till 0% (PWM 0)
				break;

			case MOTOR_ON:
				sprintf(tempStr, "%u%%", power);          // Visa effekt i %
				output_msg(str1, tempStr, 0);             // Visa "MOTOR ON"
				break;

			case MOTOR_RUNNING:
				sprintf(tempStr, "%u%%", power);          // Visa effekt i %
				output_msg(str3, tempStr, 0);             // Visa "MOTOR RUNNING"
				motor_set_speed(power);                   // Sätt motorns hastighet enligt potentiometer
				break;
		}

		currentstate = nextstate;  // Uppdatera tillstånd
	}
}

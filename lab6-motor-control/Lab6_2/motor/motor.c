/*
 * motor.c
 *
 * Created: 2025-09-09 19:17:31
 * Author: Omar Yassin & Adnan
 */

#include <avr/io.h>
#include <avr/interrupt.h>
#include "motor.h"

/*
 * Funktion: motor_init
 * --------------------
 * Initierar PWM-inställningarna för att styra motorn via Timer3 och OC3A (Pin PC6).
 * Använder Fast PWM, 8-bitars upplösning, 16 MHz / 64 prescaler.
 */
void motor_init(void) {
	DDRC |= 0xFF; // Sätt alla pins på PORTC som output (framförallt PC6 används för PWM)

	// Aktivera Compare Output Mode för kanal A:
	// COM3A1 = 1, COM3A0 = 0: Clear OC3A on Compare Match (icke-inverterad PWM)
	TCCR3A |= (1 << COM3A1);

	// Aktivera Fast PWM, 8-bit (WGM30 + WGM32 = 8-bit PWM mode)
	TCCR3A |= (1 << WGM30);  // WGM30 = 1: Bit 0 av waveform mode
	TCCR3B |= (1 << WGM32);  // WGM32 = 1: Bit 2 av waveform mode

	// Ställ in prescaler till 64 ? timerklocka = 16 MHz / 64 = 250 kHz
	TCCR3B |= (1 << CS31) | (1 << CS30); // CS31=1, CS30=1 ? prescaler = 64
}

/*
 * Funktion: motor_set_speed
 * -------------------------
 * Sätter motorhastigheten genom att ändra OCR3A-värdet.
 * Parametern `speed` är mellan 0–100 (%) och omvandlas till motsvarande PWM-duty cycle.
 */
void motor_set_speed(uint8_t speed) {
	OCR3AH = 0; // Ej nödvändigt vid 8-bit PWM, men sätts till 0 för tydlighet

	// Beräkna OCR3AL-värdet utifrån procent: (0–100%) ? (0–255)
	// Exempel: 50% ? 127.5 ? 127 ? motsvarar 50% duty cycle
	OCR3AL = (speed * 255) / 100;
}

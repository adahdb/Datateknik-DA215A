/*
 * temp.c
 *
 * This is the device driver for the LM35 temperature sensor.
 *
 * Author:	Mathias Beckius
 * Date:	2014-12-07
 * Edited by: Adnan Alahdab & Omar Yassin
 * Date: 2025-09-07
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include "regulator.h"

/* 
 * Variabel för att spara det senaste ADC-värdet.
 * Används globalt och uppdateras i avbrottsrutinen.
 * Startvärde 221 är en rimlig gissning innan ADC är igång.
 */
static volatile uint16_t adc = 221;

/*
 * Avbrottsrutin (ISR) för ADC.
 * Denna funktion körs automatiskt varje gång en ADC-omvandling är klar.
 */
ISR(ADC_vect)
{
	// Läs endast de övre 8 bitarna (ADCH) eftersom ADLAR = 1 (left adjusted).
	// Detta ger en 8-bitars upplösning (0–255).
	adc = ADCH;
}

/*
 * temp_init
 * ----------
 * Initierar ADC-modulen för att läsa temperaturvärden från LM35.
 * Konfigurerar avbrott, auto-trigger, referensspänning, prescaler m.m.
 */
void temp_init(void)
{
	// Välj AVcc som referensspänning (5V)
	ADMUX |= (1<<REFS0);

	// Välj kanal (MUX0) och vänsterjustering (ADLAR = 1) → 8-bitars resultat i ADCH
	ADMUX |= (1<<MUX0) | (1<<ADLAR);

	// Ställ in prescaler till 128 → ADC-klocka = 16 MHz / 128 ≈ 125 kHz (inom rekommenderat intervall)
	ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

	// Aktivera auto-trigger → ny ADC-start sker automatiskt efter varje omvandling
	ADCSRA |= (1 << ADATE);

	// Aktivera avbrott för ADC
	ADCSRA |= (1 << ADIE);

	// Aktivera ADC-modulen
	ADCSRA |= (1 << ADEN);

	// Inaktivera digital funktion på ADC1-ingången (sparar ström)
	DIDR0 = (1<<ADC1D);

	// Inaktivera USB-modulen så att avbrott kan fungera korrekt
	USBCON = 0;

	// Aktivera globala avbrott
	sei();

	// Starta första A/D-omvandlingen
	ADCSRA |= (1 << ADSC);
}

/*
 * temp_read_celsius
 * ------------------
 * Returnerar aktuell temperatur i Celsius.
 * Använder det sparade ADC-värdet (8 bitar) och konverterar med hjälp av LM35-skalan.
 */
uint8_t temp_read_celsius(void)
{
	uint16_t adc_correction = adc * 98;   // Anpassa till 5V referens och LM35 känslighet
	uint16_t temp = adc_correction / 1000;

	// Avrunda uppåt om resterande värde ≥ 0.5
	if ((adc_correction % 1000) >= 500) {
		temp++;
	}
	return (uint8_t) temp;
}

/*
 * temp_read_fahrenheit
 * ---------------------
 * Returnerar aktuell temperatur i Fahrenheit.
 * Använder funktionen ovan för att först få temperaturen i Celsius.
 */
uint8_t temp_read_fahrenheit(void)
{
	uint16_t convert = ((temp_read_celsius() * 90) / 5) + 320; // Omvandlingsformel
	uint16_t temp = convert / 10;

	// Avrunda uppåt om resterande värde ≥ 0.5
	if ((convert % 10) >= 5) {
		temp++;
	}
	return (uint8_t) temp;
}

/*
 * regulator_read_power
 * ---------------------
 * Returnerar ett procentvärde (0–100%) som motsvarar potentiometerns läge.
 * Baserat på det senaste ADC-värdet.
 */
uint8_t regulator_read_power(void)
{
	return (adc * 100) / 255;
}

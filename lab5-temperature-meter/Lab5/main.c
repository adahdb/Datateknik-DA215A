/*
 * Lab5.c
 *
 *	Created: 2025-09-07 15:32:04
 *	Author: Adnan Alahdab & Omar Yassin
 *	Date: 2025-09-07
 */ 

#include <avr/io.h>
#include "hmi/hmi.h"
#include "numkey/numkey.h"
#include "temp/temp.h"
#include "delay/delay.h"
#include "lcd/lcd.h"
#include <stdio.h>


enum state
{
	SHOW_TEMP_C,   // visa temperatur i Celsius
	SHOW_TEMP_F,   // visa temperatur i Fahrenheit
	SHOW_TEMP_CF   // visa både Celsius och Fahrenheit
};
typedef enum state state_t;


int main(void)
{
	hmi_init();        // initiera HMI (display, knappar osv.)
	temp_init();       // initiera temperatur-sensor
	char key;          
	state_t nextstate; 
	state_t currentstate = SHOW_TEMP_C; // startläge: Celsius
	
	char tempStr[17];  
	char str[] = "TEMPERATURE:"; // rubriktext
	
	
	
    /* Replace with your application code */
    while(1)
    {
	    // läs tangenttryckning
	    key = numkey_read();
	    
	    // logik för tillståndsbyte
	    if(currentstate == SHOW_TEMP_C){
		    if(key == '1'||key == NO_KEY){
			    nextstate = SHOW_TEMP_C;   // stanna i Celsius
		    }
		    if(key == '2') {
			    nextstate = SHOW_TEMP_F;   // byt till Fahrenheit
		    }
		    if(key == '3') {
			    nextstate = SHOW_TEMP_CF;  // byt till båda
		    }
	    }
	    else if(currentstate == SHOW_TEMP_F) {
		    if(key == '2' || key == NO_KEY) {
			    nextstate = SHOW_TEMP_F;   // stanna i Fahrenheit
		    }
		    if(key == '3') {
			    nextstate = SHOW_TEMP_CF;  // byt till båda
		    }
		    if(key == '1') {
			    nextstate = SHOW_TEMP_C;   // byt till Celsius
		    }
	    }
	    else if(currentstate == SHOW_TEMP_CF) {
		    if(key == '3' || key == NO_KEY) {
			    nextstate = SHOW_TEMP_CF;  // stanna i båda
		    }
		    if(key == '1') {
			    nextstate = SHOW_TEMP_C;   // byt till Celsius
		    }
		    if(key == '2') {
			    nextstate = SHOW_TEMP_F;   // byt till Fahrenheit
		    }
		    
	    }
	    
	    // vad ska visas beroende på tillstånd
	    switch(currentstate){
		    case SHOW_TEMP_C:
		    sprintf(tempStr, "%u%cC", temp_read_celsius(), 0xDF);   // format: 27°C
		    output_msg(str, tempStr,0);  // skicka till display
		    break;
		    
		    case SHOW_TEMP_F:
		    sprintf(tempStr, "%u%cF", temp_read_fahrenheit(), 0xDF); // format: 80°F
		    output_msg(str, tempStr,0);
		    break;
		    
		    case SHOW_TEMP_CF:
		    sprintf(tempStr, "%u%cC, %u%cF", temp_read_celsius(), 0xDF, temp_read_fahrenheit(), 0xDF); // båda
		    output_msg(str, tempStr,0);
		    break;
	    }
	    
	    // uppdatera nuvarande tillstånd
	    currentstate = nextstate;
    }
}

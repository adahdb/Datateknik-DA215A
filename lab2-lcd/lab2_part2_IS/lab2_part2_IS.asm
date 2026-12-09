/*
* lab1.asm
*
* Simple demo för kursen DA215A, Malmö universitet.
* Syfte: testa överföring till ATmega32U4 och ge en bas för laboration 1.
* Inbyggd LED på D13 (PORTC bit 7) tänds vid tangenttryckning.
*
* By Adnan Alahdab & Omar Yasin
* Date: 2025-09-02
*/


;=====================================================================
; Konstanter och register
;=====================================================================
.EQU RESET = 0x0000        
.EQU PM_START = 0x0056     
.EQU NO_KEY = 0x0F         ; Värde som indikerar ingen knapp
.DEF PVAL = R22
.DEF TEMP = R16            ; Temporärt register
.DEF RVAL = R24            ; Register för returvärde
.DEF rcntly_prssd_btn = R20

;=====================================================================
; Start av program
;=====================================================================
.CSEG
.ORG RESET
RJMP init                  ; Hoppa till init-rutin
.ORG PM_START
.INCLUDE "delay.inc"
.INCLUDE "lcd.inc"

;=====================================================================
; initierar stackpekare och hoppar till huvudprogrammet
;=====================================================================
init:
	LDI TEMP, LOW(RAMEND)  
	OUT SPL, TEMP          
	LDI TEMP, HIGH(RAMEND) 
	OUT SPH, TEMP          

	LDI R20, NO_KEY
	LDI PVAL, NO_KEY
	CALL init_pins
	CALL lcd_init         
	RJMP main              

;=====================================================================
; init_pins: ställer in portriktningar och pull-up
; Här sätts vilka portar som är utgångar respektive ingångar.
;=====================================================================
init_pins:

	LDI TEMP, 0xC0        ; Ladda 0xC0 (bitarna 6 och 7 höga) för att ställa in PD6 och PD7 som utgångar
	OUT DDRD, TEMP		  ;Sätt pinne 6 port D output	Sätt pinne 7 port D output

	LDI TEMP, 0x80         ; Mask för PORTC.7 
	OUT DDRC, TEMP         ; Gör PC7 till utgång 

	LDI TEMP, 0xFF		   ; ser till att TEMP bli tillsatt HIGH
	OUT DDRF, TEMP		   ;PORT F OUTPUT
	OUT PORTF, TEMP       

	OUT DDRB, TEMP		   ;PORT B OUTPUT
	OUT PORTB, TEMP


	LDI TEMP, 0x00         ; Gör PORTE till ingångar
	OUT DDRE, TEMP         ; DDRE = 0x00

	LDI TEMP, 0x40         ; Aktivera pull-up på PE6
	OUT PORTE, TEMP        ; PORTE = 0x40

	RET

;=====================================================================
; read_keyboard: skannar rader/kolumner och läser PE6
; - Returnerar ett värde i RVAL (NO_KEY om inget tryck)
; - Vi skiftar räknaren för att styra övre nibblen på PORTB
;=====================================================================
read_keyboard:
	LDI R18, 0x00          ; Startvärde för skannräknare
scan_key:
	MOV R19, R18             ; Copy scan counter to R19
	LSL R19                  ; Shift left 4 times for upper nibble
	LSL R19
	LSL R19
	LSL R19
	OUT PORTB, R19           ; Output to keyboard rows/columns

	; Delay for stabilization (750 ns for 16 MHz clock)
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	
	PUSH R18
	LDI R24, 20
	RCALL delay_ms
	POP R18

	; Check PINE.6 for keypress
	SBIC PINE, 6             ; Skip next instruction if PINE.6 is cleared
	RJMP return_key_val      ; Key pressed, return value in R18

	; Increment scan counter and repeat
	INC R18
	CPI R18, 12              ; Check if all rows/columns scanned
	BRNE scan_key

	; No key was pressed
	LDI R18, NO_KEY          ; Load "no key" value into R18
return_key_val:
	MOV RVAL, R18          ; Flytta resultat till RVAL
	RET

;=====================================================================
; main: huvudloop
; - Enkel logik: visa "KEY:" på rad 1 och skriv knappkoder på rad 2.
; - För att undvika upprepningar jämförs med tidigare värde (PVAL).
; - Konvertering till ASCII görs enligt labb: 0-9 => '0'..'9', 10..11 => 'A'..'B'.
;=====================================================================
; 5.3.1
; main:
; LCD_WRITE_CHAR 'H'
; LCD_WRITE_CHAR 'E'
; LCD_WRITE_CHAR 'L'
; LCD_WRITE_CHAR 'L'
; LCD_WRITE_CHAR 'O'
; LCD_WRITE_CHAR '!'
; loop:
; RJMP loop


; 5.3.5
; main:
; LDI R24, 0x83
; RCALL lcd_write_instr
; LCD_WRITE_CHAR 'H'
; LCD_WRITE_CHAR 'E'
; LCD_WRITE_CHAR 'L'
; LCD_WRITE_CHAR 'L'
; LCD_WRITE_CHAR 'O' ; Flytta pekaren till rad 1 kolumn 6 (0x46)
;
; LDI R24, 0xC6
; RCALL lcd_write_instr ; Skicka instruktionen för att ställa in markörposition


; LCD_WRITE_CHAR 'W'
; LCD_WRITE_CHAR 'O'
; LCD_WRITE_CHAR 'R'
; LCD_WRITE_CHAR 'L'
; LCD_WRITE_CHAR 'D'
; loop:
; RJMP loop


main:
	LCD_WRITE_CHAR 'K'
	LCD_WRITE_CHAR 'E'
	LCD_WRITE_CHAR 'Y'
	LCD_WRITE_CHAR ':'

	LDI R24, 0xC0
	RCALL lcd_write_instr

	
read_press:
	
	RCALL read_keyboard        ; R24 = knappkod eller NO_KEY
	CP RVAL, PVAL
	BREQ read_press            ; om samma som tidigare -> vänta
	MOV PVAL, RVAL             ; spara nytt värde
	CPI RVAL, NO_KEY
	BREQ read_press            ; om ingen knapp -> vänta

	SUBI RVAL,-48  						
	CPI RVAL, 58

	BRLT print
	SUBI RVAL, -7

	print:
	RCALL lcd_write_chr        ; skriv tecken (R24 innehåller ASCII enligt ovan)
	RJMP read_press


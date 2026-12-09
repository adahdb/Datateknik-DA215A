;;==============================================================================
; lab3.asm – Huvudprogram
;------------------------------------------------------------------------------
; - Initierar stackpekare och I/O-portar
; - Initierar LCD och nollställer statistik
; - Visar välkomstmeddelande och "Press 2 to roll"
; - Hanterar huvudloopen där tangentbordet läses och rätt rutin anropas

;   Author:Adnan Alahdab, Omar Yassin
;	Datum = 2025-09-06
;==============================================================================
 
;==============================================================================
; Definitions of registers, etc. ("constants")
;==============================================================================
	.EQU RESET		= 0x0000 
	.EQU PM_START	= 0x0056
	.DEF TEMP = R16
	.EQU CONVERT = 0x30
	.DEF RVAL = R24
	.EQU NO_KEY = 0X0F
;==============================================================================
; Start of program
;==============================================================================
	.CSEG
	.ORG RESET
	RJMP init

	.ORG PM_START
	.INCLUDE "lcd.inc"
	.INCLUDE "delay.inc"
	.INCLUDE "keyboard.inc"
	.INCLUDE "Tarning.inc"
	.INCLUDE "stats.inc"
	.INCLUDE "monitor.inc"
	.INCLUDE "stat_data.inc"

;==============================================================================
; Basic initializations of stack pointer, I/O pins, etc.
;==============================================================================
init:
	; Set stack pointer to point at the end of RAM.
	LDI TEMP, LOW(RAMEND) //
	OUT SPL, TEMP
	LDI TEMP, HIGH(RAMEND)
	OUT SPH, TEMP
	CALL init_pins
	CALL lcd_init
	RCALL clear_stat
	RJMP main

;==============================================================================
; Initialize I/O pins
;==============================================================================
init_pins:	
	LDI TEMP, 0xFF       ; Ladda TEMP med 0xFF (binärt 1111 1111) — används för att ställa hela port som utgång
	OUT DDRB, TEMP       ; Sätt PORTB-data-direction till output (PB0..PB7 = outputs).

	OUT DDRF, TEMP       ; Sätt PORTF som output 
	LDI TEMP, 0x00       ; Ladda TEMP med 0x00 
	OUT DDRE, TEMP       ; Sätt PORTE som ingång 

	LDI TEMP, 0XFF       ; Ladda TEMP med 0xFF igen för att konfigurera DDRD
	OUT DDRD, TEMP       ; Sätt PORTD som output (PD0..PD7 = outputs) 
	CBI PORTE,6          ; Clear bit 6 i PORTE (sätter PORTE.6 = 0) 

	RET                  ; Returnera till anropande kod

;==============================================================================
; Main part of program
;==============================================================================
main:	
	PRINTSTRING Str_welcome    ; Skriv ut välkomsttexten Str_welcome på LCD (macro/subrutin i lcd.inc)
	RCALL delay_1_s            ; Vänta ungefär 1 sekund (delay.inc: delay_1_s)
	RCALL lcd_clear_display    ; Rensa LCD-skärmen så nästa text visas från början
	RCALL delay_1_s            ; Vänta ytterligare ~1 sekund för att ge användaren tid att läsa
	PRINTSTRING Hold2_str      ; Skriv ut texten Hold2_str 
	RCALL read_press             ; Hoppa till diceloop (Tarning.inc) 

;5.2.6
/*
write_welcome:
    LDI ZH, high(Str_1<<1)
    LDI ZL, low(Str_1<<1)
Nxt1:
    LPM R24, Z+           ; Läs tecken från programminnet
    CPI R24, 0            ; Är det null-tecken?
    BREQ Done             ; Om ja avsluta subrutinen
    RCALL lcd_write_chr   ; Skriv tecknet till LCD
    RJMP Nxt1             ; Fortsätt till nästa tecken
Done:
    RET
	*/


;5.2.2
;write_welcome:
;	LDI ZH, high(Str_1<<1)
;	LDI ZL, low(Str_1<<1)
;	CLR R16
;Nxt1: 
;	LPM R24, Z+
;	RCALL lcd_write_chr
;	INC R16
;	CPI R16, sz_str1
;	BRLT Nxt1
;	RET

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


;main:
	;LCD_WRITE_CHAR 'K'
	;LCD_WRITE_CHAR 'E'
	;LCD_WRITE_CHAR 'Y'
	;LCD_WRITE_CHAR ':'

	;LDI R24, 0xC0
	;RCALL lcd_write_instr

	
;read_press:

	;RCALL read_keyboard		   ; R24 = knappkod eller NO_KEY
	;:CP RVAL, PVAL
	;BREQ read_press            ; om samma som tidigare -> vänta
	;MOV PVAL, RVAL             ; spara nytt värde
	;CPI RVAL, NO_KEY
	;BREQ read_press            ; om ingen knapp -> vänta

	;print:
	;RCALL lcd_write_chr        ; skriv tecken (R24 innehåller ASCII enligt ovan)
	;RJMP read_press

	;5.2.7
	;PRINTSTRING Str_1
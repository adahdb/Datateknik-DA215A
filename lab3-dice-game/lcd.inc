;==============================================================================
; lcd.inc – LCD-hantering
;------------------------------------------------------------------------------
; - Innehåller makron för att skriva tecken och strängar på LCD
; - Subrutiner för att skriva instruktioner/data till LCD (4-bitarsläge)
; - Initiering av LCD (lcd_init)
; - Funktion för att rensa skärmen (lcd_clear_display)
;	Laboranter : Omar Yassin & Adnan Alahdab
;	Datum = 2025-09-05
;
;	Author:	Mathias Beckius
;	Date:	2014-11-24
;==============================================================================

;==============================================================================
; Defines of ports and pins used by the LCD
;==============================================================================
.EQU E_PORT		= PORTD		; port for Enable pin
.EQU E			= 7			; Enable pin, bit 7
.EQU RS_PORT	= PORTD		; port for RS pin
.EQU RS			= 6			; RS pin, bit 6
.EQU D_PORT		= PORTF		; port for data/instructions 

;==============================================================================
; Konstanta strängar som kan skrivas ut på LCD:n
; Alla avslutas med 0 (null-terminator) så att utskriftsrutinen vet när den
; ska sluta skriva.
;==============================================================================
;Str_1:          .DB "Welcome!",0         
;    .EQU Sz_str1 = 8                     

Str_welcome:    .DB "Welcome to dice",0  ; Huvudmeddelande vid start
Rolling_str:    .DB "Rolling...",0,0     ; Text när tärningen "rullar"
Hold2_str:      .DB "Press 2 to roll",0  ; Text som instruerar användaren
Value_str:      .DB "Value: ",0          ; Prefix för visning av tärningsvärde
Showstat_str:   .DB "Show stat: ",0      ; Text för visning av statistik
Monitor_str:    .DB "Monitor: ",0        ; Text för monitorläge
Clearstat_str:  .DB "Clearing..",0,0     ; Text när statistiken nollställs



;==============================================================================
; Nxt – Skriver ut strängar från programminnet till LCD:n
; Förutsätter att Z-register pekar på strängens startadress.
;==============================================================================
Nxt:
    LPM R24, Z+             ; Läs byte från programminnet via Z och inkrementera Z
    CPI R24, 0              ; Är värdet = 0 (slut på sträng)?
    BREQ Nxt_End            ; Ja ? hoppa till Nxt_End och returnera
    RCALL lcd_write_chr     ; Annars skriv tecknet i R24 till LCD:n
    RJMP Nxt                ; Hoppa tillbaka och fortsätt med nästa tecken

Nxt_End:
    RET                    ; Avsluta och återgå till anroparen

;==============================================================================
; Makron för enklare LCD-anrop
;==============================================================================

;------------------------------------------------------------------------------
; LCD_WRITE_CHAR – Skriver ut ett enskilt tecken
; Användning: LCD_WRITE_CHAR 'A'
;------------------------------------------------------------------------------
    .MACRO LCD_WRITE_CHAR
    LDI R24, @0            ; Ladda det tecken som skickas som argument
    RCALL lcd_write_chr    ; Skriv det till LCD:n
    .ENDMACRO

;------------------------------------------------------------------------------
; PRINTSTRING – Skriver ut en hel sträng från programminnet
; Användning: PRINTSTRING Str_welcome
;------------------------------------------------------------------------------
    .MACRO PRINTSTRING
    LDI ZH, high(@0<<1)    ; Ladda höga delen av adressen för strängen
    LDI ZL, low(@0<<1)     ; Ladda låga delen av adressen
    RCALL Nxt              ; Anropa Nxt för att skriva ut tills null hittas
    .ENDMACRO


;==============================================================================
; Write the most significant nibble (of the content in R24) to the LCD.
;==============================================================================
lcd_write_nibble:
	OUT	D_PORT, R24			; write data
	SBI	E_PORT, E			; set Enable pin for...
	RCALL delay_1_micros	; ...1 µs!
	CBI	E_PORT, E			; clear Enable pin
	RET

;==============================================================================
; Write to the Instruction Register.
; Instruction is stored in R24.
; A minimum of 39 µs delay must be generated after each instruction!
;==============================================================================
lcd_write_instr:
	CBI	RS_PORT, RS			; select Instruction Register
	RCALL lcd_write_nibble	; write MSB's
	SWAP R24
	RCALL lcd_write_nibble	; write LSB's
	LDI R24, 45
	RCALL delay_micros
	RET

;==============================================================================
; Write a character to the Data Register.
; Character is stored in R24.
; After the character has been written, a delay of 43 µs is generated! 
;==============================================================================
lcd_write_chr:
	SBI RS_PORT, RS			; select Data Register
	RCALL lcd_write_nibble	; write MSB's
	SWAP R24
	RCALL lcd_write_nibble	; write LSB's
	LDI R24, 45
	RCALL delay_micros
	RET

;==============================================================================
; Initialize the LCD.
;==============================================================================
lcd_init:		
	LDI	R24, 20				; wait more than 15 ms after power-up!
	RCALL delay_ms
	CBI	RS_PORT, RS			; select Instruction Register
	LDI	R24, 0x30			; Function Set: 8 bit data interface
	RCALL lcd_write_nibble
	LDI	R24, 10				; wait 10 ms
	RCALL delay_ms
	LDI	R24, 0x30			; Function Set: 8 bit data interface
	RCALL lcd_write_nibble
	LDI	R24, 10				; wait 10 ms
	RCALL delay_ms
	LDI	R24, 0x30			; Function Set: 8 bit data interface
	RCALL lcd_write_nibble
	LDI	R24, 10				; wait 10 ms
	RCALL delay_ms

	LDI	R24, 0x20			; Function Set: switch to 4 bit data interface
	RCALL lcd_write_nibble
	LDI R24, 45				; must be followed by a minimum
	RCALL delay_micros		; delay of 39 µs

	LDI	R24, 0x28			; Function Set: 4 bit data interface, 2 lines,
	RCALL lcd_write_instr	;				Font 5x10

	LDI	R24, 0x0E			; Display on, Cursor On, Blinking Cursor (((markör av)
	RCALL lcd_write_instr

	LDI	R24, 0x01			; Clear Display
	RCALL lcd_write_instr
	LDI	R24, 2				; must be followed by a minimum
	RCALL delay_ms			; delay of 1.53 ms

	LDI R24, 0x06			; Entry Mode Set: incremental cursor movement,
	RCALL lcd_write_instr	;				  no display shift
	RET



;==============================================================================
; lcd_clear_display – Rensar LCD-displayen och väntar så att den hinner uppdateras
;==============================================================================

lcd_clear_display:
    LDI R24, 0x01          ; Ladda kommandot 0x01 = "Clear Display"
    RCALL lcd_write_instr  ; Skicka kommandot till LCD:n som en instruktion
    LDI RVAL, 25           ; Ladda 25 i RVAL = fördröjning i millisekunder
    RCALL delay_ms         ; Vänta 25 ms så att LCD:n hinner rensa helt
    RET                    ; Returnera till anroparen

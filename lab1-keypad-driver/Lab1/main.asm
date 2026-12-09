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

/*
Syftet med koden är att sätta sig in på de grundläggande assembly instruktionerna samt bilda en förståelse för hur multiplexer och avkodare fungerar (etc...)
*/

;=====================================================================
; Konstanter och register
;=====================================================================
.EQU RESET = 0x0000        
.EQU PM_START = 0x0056     
.EQU NO_KEY = 0x0F         ; Värde som indikerar ingen knapp
.DEF TEMP = R16            ; Temporärt register
.DEF RVAL = R24            ; Register för returvärde

;=====================================================================
; Start av program
;=====================================================================
.CSEG
.ORG RESET
RJMP init                  ; Hoppa till init-rutin
.ORG PM_START

;=====================================================================
; initierar stackpekare och hoppar till huvudprogrammet
;=====================================================================
init:
	LDI TEMP, LOW(RAMEND)  
	OUT SPL, TEMP          
	LDI TEMP, HIGH(RAMEND) 
	OUT SPH, TEMP          

	CALL init_pins         
	RJMP main              

;=====================================================================
; init_pins: ställer in portriktningar och pull-up
; Här sätts vilka portar som är utgångar respektive ingångar.
;=====================================================================
init_pins:
	LDI TEMP, 0x80         ; Mask för PORTC.7 
	OUT DDRC, TEMP         ; Gör PC7 till utgång 

	LDI TEMP, 0xF0         ; Övre nibble som utgång (tangentbord)
	OUT DDRB, TEMP         ; DDRB = 0xF0
	OUT DDRF, TEMP         ; DDRF = 0xF0 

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
	MOV R19, R18           ; Kopiera räknare
	LSL R19                ; Flytta 4 steg
	LSL R19
	LSL R19
	LSL R19
	OUT PORTB, R19         ; Sätt vilken rad/kolumn som drivs

	; Kort stabiliseringsfördröjning 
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

	; Läs PE6: SBIC hoppar över nästa instruktion om biten är satt
	SBIC PINE, 6           ; Om PE6 = 1, ingen nedtryck, hoppa över
	RJMP return_key_val    ; Om PE6 = 0 -> knapp tryckt -> gå tillbaka

	INC R18                ; Öka räknaren
	CPI R18, 16            ; Har vi skannat alla 16 möjliga?
	BRNE scan_key          ; Om inte, fortsätt...

	LDI R18, NO_KEY        ; Inget hittat
return_key_val:
	MOV RVAL, R18          ; Flytta resultat till RVAL
	RET

;=====================================================================
; main: huvudloop
; - Läser tangentbordet, visar värdet på PORTF och tänder
;   inbyggd LED på PORTC.7 om knapp är nedtryckt.
;=====================================================================
main:
	CALL read_keyboard     ; Läs tangentbord

	;Flytta till vänster 4X
	LSL RVAL               
	LSL RVAL
	LSL RVAL
	LSL RVAL
	OUT PORTF, RVAL        ; Skriv till debug-port

	; Om något annat än NO_KEY -> tänd LED
	CPI RVAL, NO_KEY       ; Jämför med "ingen knapp"
	BREQ clear_led         ; Om lika -> hoppa för att släcka
	LDI TEMP, 0x80         ; Sätt mask för PC7
	OUT PORTC, TEMP        ; Tänd inbyggd LED
	RJMP main              ; Fortsätt loop

clear_led:
	LDI TEMP, 0x00         ; Nollställ PORTC
	OUT PORTC, TEMP        ; Släck LED
	RJMP main              ; Fortsätt loop


;-) end
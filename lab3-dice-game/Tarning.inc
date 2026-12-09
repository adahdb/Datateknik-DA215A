/*
;==============================================================================
; Tarning.inc – Tärningslogik och knapphantering
;------------------------------------------------------------------------------
; - roll_dice: hanterar "rullning" och uppdaterar statistik
; - read_press: loopar tills en giltig knapp trycks (2,3,8,9)
; - handle_2: rulla tärning och visa värde
; - handle_3: visa statistik
; - handle_8: rensa statistik
; - handle_9: kör monitorfunktion
;==============================================================================
*  Created: 2025-09-05 
*   Author: Adnan Alahdab, Omar Yasin
*/ 

;==============================================================================
;  Tärningsloop 
;==============================================================================
roll_dice:
	LDI R16, 6			; Ladda räknaren R16 med 6 
test: 
	NOP					; Kort timing/pause
	NOP					; Kort timing/pause
	RCALL read_keyboard ; Läs tangentbordet (resultat i R24 / RVAL)
	CPI RVAL, '2'		; Jämför RVAL med ASCII '2' (är knapp 2 nedtryckt?)
	BREQ roll			; Om lika -> hoppa till roll (fortsätt "rulla")
	RCALL store_stat	; Annars: spara nuvarande statistik 
	RET					; Återgå till anropare (ingen knapp => avsluta)

roll: 
	DEC R16				; Minska räknaren 
	BREQ roll_dice		; Om räknaren blir 0 -> starta om (sätter R16 tillbaka till 6)
	RJMP test			; Annars, fortsätt testa knappen igen

rollagain: 
	RCALL lcd_clear_display ; Rensa skärmen
	PRINTSTRING Hold2_str  ; Skriv "press 2 to roll" 

;==============================================================================
; Knapptrycksloop
;==============================================================================
	
read_press:
	RCALL read_keyboard     ; Läs tangentbordet, resultatet (ASCII-värde) hamnar i RVAL
	CPI RVAL, '2'           ; Jämför med ASCII '2'
	BREQ handle_2           ; Om knapp 2 trycks -> hoppa till handle_2
	CPI RVAL, '3'           ; Jämför med ASCII '3'
	BREQ handle_3           ; Om knapp 3 trycks -> hoppa till handle_3
	CPI RVAL, '8'           ; Jämför med ASCII '8'
	BREQ handle_8           ; Om knapp 8 trycks -> hoppa till handle_8
	CPI RVAL, '9'           ; Jämför med ASCII '9'
	BREQ handle_9           ; Om knapp 9 trycks -> hoppa till handle_9
	RJMP read_press           ; Ingen av knapparna 2,3,8,9 tryckt -> fortsätt loopa

;==============================================================================
; Hantering av knapp 2
;==============================================================================

handle_2:
	RCALL lcd_clear_display   ; Rensa LCD-skärmen
	LDI R24, 50              ; Ladda 50 ms delay
	RCALL delay_ms           ; Kort paus

	PRINTSTRING Rolling_str  ; Visa texten "Rolling..."

	LDI R24, 50              ; Ladda ytterligare 50 ms delay
	RCALL delay_ms           ; Kort paus igen

	RCALL roll_dice          ; Anropa tärningskast-rutinen
	RCALL lcd_clear_display  ; Rensa displayen efter resultat

	LDI R24, 50              ; Kort paus efter clear
	RCALL delay_ms

	MOV RVAL, TEMP           ; Flytta tärningsresultatet från TEMP till RVAL
	LDI TEMP, CONVERT        ; Ladda ASCII-konverteringskonstanten
	ADD RVAL, TEMP           ; Lägg till för att konvertera binärt tal till ASCII
	PUSH RVAL                ; Spara resultatet på stacken

	PRINTSTRING Value_str    ; Skriv "Value" på LCD
	POP RVAL                 ; Ta tillbaka resultatet från stacken
	RCALL lcd_write_chr      ; Skriv själva tärningsresultatet på LCD

	RCALL delay_1_s          ; Vänta 1 sekund så användaren hinner läsa
	RJMP rollagain           ; Hoppa till rollagain-rutinen (visa "Press 2 to roll" igen)

;==============================================================================
; Hantering av knapp 3 
;==============================================================================
handle_3:
	RCALL showstat       ; Visa statistik på LCD
	RCALL delay_1_s      ; Vänta 1 sekund så användaren hinner läsa
	RJMP rollagain       ; Gå tillbaka till "Press 2 to roll"-meddelandet


;==============================================================================
; Hantering av knapp 8 
;==============================================================================
handle_8:
	RCALL clearstat      ; Rensa alla sparade statistikvärden
	RCALL delay_1_s      ; Kort paus efter rensning
	RJMP rollagain       ; Gå tillbaka till "Press 2 to roll"-meddelandet


;==============================================================================
; Hantering av knapp 9 
;==============================================================================
handle_9:
	RCALL monitor        ; Anropa monitor-funktionen
	RCALL delay_1_s      ; Vänta kort innan vi går vidare
	RJMP rollagain       ; Gå tillbaka till "Press 2 to roll"-meddelandet


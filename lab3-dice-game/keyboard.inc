/*
;==============================================================================
; keyboard.inc – Tangentbordshantering (4x3-matris)
;------------------------------------------------------------------------------
; - Läser av vilken knapp som trycks
; - Returnerar knappens index eller ASCII-tecken
; - Använder en tabell (map_table) för att mappa index ? ASCII
;==============================================================================
*  Created: 2025-09-06
*  Laboranter: Adnan Alahdab & Omar Yassin
*/

;==============================================================================
; Tangentbordstabell – mappning av index (0–11) till tecken
;==============================================================================
map_table: 
    .DB "147*2580369#"      ; Motsvarar knapparna på 4x3 keypad

;==============================================================================
; read_keyboard – läser vilken knapp som trycks och returnerar ASCII-tecknet
; Ut:  RVAL innehåller ASCII-värdet för knappen, t.ex. '2'
;==============================================================================
read_keyboard: 
    RCALL read_keyboard_num         ; Läs knappindex (0–11)
to_ASCII:
    LDI ZH, high(map_table <<1)     ; Ladda ZH med högbyte för tabellen
    LDI ZL, low(map_table <<1)      ; Ladda ZL med lågbyte för tabellen
    ADD ZL, RVAL                    ; Lägg till index i ZL
    LDI RVAL, 0x00                  
    ADC ZH, RVAL                    ; Ta hand om eventuell carry
    LPM RVAL, Z                     ; Hämta tecknet från tabellen
    RET

;==============================================================================
; read_keyboard_num – läser av vilken knapp som trycks
; Ut:  RVAL innehåller knappens index (0–11) eller NO_KEY om ingen trycktes
;==============================================================================
read_keyboard_num:
    LDI R18, 0              ; R18 = 0, starta scanning från första kolumnen

scan_key:                   ; Börja scanna knapparna
    MOV R19, R18            ; Kopiera nuvarande kolumn till R19
    LSL R19                 ; Skifta vänster 4 steg för att ställa in rätt bitar
    LSL R19
    LSL R19
    LSL R19

    OUT PORTB, R19          ; Skicka ut värdet på PORTB för att välja kolumn
    PUSH R18                ; Spara R18 på stacken
    LDI R24, 5
    RCALL delay_ms          ; Kort delay för att stabilisera signalerna
    POP R18                 ; Återställ R18 från stacken

    SBIC PINE, 6            ; Kontrollera om knappen är nedtryckt (input)
    RJMP return_key_val     ; Om ja, hoppa till return

    INC R18                 ; Nästa kolumn/knapp
    CPI R18, 12             ; Har vi scannat alla 12 knappar?
    BRNE scan_key           ; Om inte, fortsätt scanna

    LDI R18, NO_KEY         ; Ingen knapp trycktes – returnera NO_KEY

return_key_val:
    MOV RVAL, R18           ; Lägg det vi läst in i RVAL (index eller NO_KEY)
    RET

/* 
;==============================================================================
; stat_data.inc – Statistikhantering
;------------------------------------------------------------------------------
; - Lagrar statistik i SRAM (antal kast + antal per tärningssida)
; - store_stat: uppdaterar statistik efter kast
; - get_stat: hämtar statistik för en viss sida
; - clear_stat: nollställer all statistik
;============================================================================== 
* Skapad av: Adnan Alahdab, Omar Yasin
* Datum: 2025-09-06
*/

;==============================================================================
; Olika statistikvariabler – lagras i SRAM från adress 0x100
;==============================================================================

            .DSEG 
            .ORG 0x100
total_stat: 
            .BYTE 7             ; 7 bytes: räknare för varje tärningsvärde (1–6) samt totalt antal kast
            .CSEG


;==============================================================================
; store_stat – sparar resultat av senaste kastet i minnet
; In:  R16 innehåller värdet för tärningen (1–6)
; Ut:  Inga register returneras, men minnet uppdateras
; Påverkar: R17, X-register (XL/XH)
;==============================================================================
store_stat: 
            LDI XL, low(total_stat)    ; Ladda adressen för total_stat (låg byte)
            LDI XH, high(total_stat)   ; Ladda adressen för total_stat (hög byte)

            LD R17, X                  ; Läs nuvarande totala antalet kast
            INC R17                    ; Öka totala kast med 1
            ST X, R17                  ; Skriv tillbaka värdet till SRAM

            ADD XL, R16                ; Flytta X pekare framåt med tärningsvärdet
            LDI R24, 0                 
            ADC XH, R24                ; Justera högbyte om det blev overflow
            LD R17, X                  ; Läs räknaren för just detta tärningsvärde
            INC R17                    ; Öka räknaren med 1
            ST X, R17                  ; Skriv tillbaka till minnet

            RET


;==============================================================================
; get_stat – hämtar statistik för en viss tärningssida
; In:  RVAL innehåller indexet (0–6)
; Ut:  RVAL innehåller antalet kast för det indexet
; Påverkar: X-register (XL/XH)
;==============================================================================
get_stat:
        LDI XH, HIGH(total_stat)       ; Ladda högbyte av startadress
        LDI XL, LOW(total_stat)        ; Ladda lågbyte av startadress
        ADD XL, RVAL                   ; Lägg till index i XL
        LDI RVAL, 0
        ADC XH, RVAL                   ; Ta hand om eventuell carry
        LD RVAL, X                     ; Läs ut värdet från minnet
        RET 


;==============================================================================
; clear_stat – nollställer alla statistikvärden
; In:  Ingen
; Ut:  All statistik i SRAM blir 0
; Påverkar: R16
;==============================================================================
clear_stat:
    LDI R16, 0x00             ; Ladda 0 i R16
    STS total_stat, R16       ; Sätt räknaren för totalt kastade till 0
    STS total_stat+1, R16     ; Nollställ alla värden för tärningssida 1
    STS total_stat+2, R16     ; Nollställ alla värden för tärningssida 2
    STS total_stat+3, R16     ; Nollställ alla värden för tärningssida 3
    STS total_stat+4, R16     ; Nollställ alla värden för tärningssida 4
    STS total_stat+5, R16     ; Nollställ alla värden för tärningssida 5
    STS total_stat+6, R16     ; Nollställ alla värden för tärningssida 6
    RET

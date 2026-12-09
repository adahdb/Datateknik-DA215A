/*
;==============================================================================
; delay.inc – Fördröjningsrutiner
;------------------------------------------------------------------------------
; - delay_1_micros: kort 1 µs delay
; - delay_micros: valfri µs-fördröjning (loopbaserad)
; - delay_ms: valfri ms-fördröjning
; - delay_1_s: 1 sekunds fördröjning
;==============================================================================
 *  Author: Adnan Alahdab & Omar Yassin
 *	Created: 2025-09-06
 */

 ;==============================================================================
 ; Offentligör subrutinerna i filen
 ;==============================================================================
 ;3.2.2
.global delay_1_micros
.global delay_micros
.global delay_ms
.global delay_s

;==============================================================================
; delay_1_micros – Fördröjning på 1 µs (inklusive RCALL)
; Här används NOP-instruktioner (No Operation) för att förbruka tid.
;==============================================================================
delay_1_micros:   
    NOP                     ; Gör inget, tar 1 cykel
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
    RET                    ; Avsluta subrutinen och återgå

;==============================================================================
; delay_micros – Fördröjning på X µs
; In: R24 = antal mikrosekunder (ungefär)
; Loopar tills R24 = 0, varje iteration fördröjer ca 1 µs.
;==============================================================================
delay_micros:   
    NOP                    ; Förbruka cykler för att få rätt tidsfördröjning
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
    DEC R24               ; R24-- (räkna ner antal µs kvar)
    CPI R24, 0            ; Är vi klara?
    BRNE delay_micros     ; Om inte 0, loopa igen
    RET

;==============================================================================
; delay_ms – Fördröjning på X ms
; In: R24 = antal millisekunder att vänta
; Gör 4 st. delay_micros(250) för att uppnå 1 ms per iteration.
;==============================================================================
delay_ms:
    MOV R18, R24          ; Kopiera antal ms till R18 (räknare)
loop_dms:
    LDI R24, 250
    RCALL delay_micros    ; Fördröj 250 µs
    LDI R24, 250
    RCALL delay_micros
    LDI R24, 250
    RCALL delay_micros
    LDI R24, 250
    RCALL delay_micros    ; Totalt ? 1 ms per varv
    DEC R18               ; Minska räknaren
    CPI R18, 0
    BRNE loop_dms         ; Fortsätt tills vi gjort alla ms
    RET

;==============================================================================
; delay_1_s – Fördröjning på 1 sekund
; Använder delay_ms(250) fyra gånger = 1000 ms = 1 s
;==============================================================================
delay_s:
    LDI R24, 250
    RCALL delay_ms
    LDI R24, 250
    RCALL delay_ms
    LDI R24, 250
    RCALL delay_ms
    LDI R24, 250
    RCALL delay_ms
    RET

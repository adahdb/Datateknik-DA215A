/*
 * delay.inc
 *
 * Author:	Omar Yassin & Adnan Alahdab
 *
 * Date:	2025-09-03
 */ 

;==============================================================================
; Delay of 1 µs (including RCALL)
;==============================================================================
delay_1_micros:   /* UPPGIFT: komplettera med ett antal NOP-instruktioner!!! */

	//RCALL 3 cycles

	NOP
	NOP
	NOP
	NOP
	NOP		;9 cycles
	NOP
	NOP
	NOP
	NOP

	RET		;4 cycles

	//9+3+4=16 cycles

;==============================================================================
; Delay of X µs
;	LDI + RCALL = 4 cycles
;==============================================================================
delay_micros:
/*
	TODO:
	Den här subrutinen ska generera en fördröjning (i mikrosekunder) baserat på vad som anges i 
	R24 innan subrutinen anropas. Detta register kan betraktas som en parameter till 
	subrutinen. Om man exempelvis anger att R24 ska ha värdet 10, så är det meningen att det 
	ska genereras en fördröjning på 10 ????. Er uppgift är att komplettera subrutinen med ett 
	antal NOP-instruktioner, så subrutinen fungerar enligt denna specifikation.

	--------------------------------------------------------------------------------------------------------------------------------------------
	For all iterations without branching:
	1(DEC)+1(CPI)+2(BRNE)=4 cycles

	For the iteration with branch:
	1(DEC)+1(CPI)+1(BRNE)=3 cycles

	If R24 is 10 -> we want 10us = 10 000ns -> 16 x 10 = 160

	The current instructions will give (9x4) + 3 =  39 cycles
	160 - 39 = 121 cycles need to be added. 
	 
	Since i have 10 itrations i can spread out the nops across the iterations

	121/10 gives 12.1
	Cant have fractions of a nop so ill round up to 13. 13 nop in each iteration.

	each iteration will now take 17 cycles and depending on the value of R24 we will iterate that many times. So for r24 = 100 then we will generate 99x17 and the last iteration will be a bit different because we now dont branch and we will RET.                                                            
	----------------------------------------------------------------------------------------------------------------------------------------------

	 * delay_micros - Fördröjer R24 antal mikrosekunder.
	 * Begränsningar:
	 * - Om R24 = 0 returnerar subrutinen utan fördröjning.
	 * - Maxvärde är 255 mikrosekunder. R24 är 8-bitars register.
	 * - Precisionen påverkas av avrundningsfel, fasta overhead-cykler och oscillatorns noggrannhet.
	 * - Vid mycket små värden kan fördröjningen bli opålitlig p.g.a. fast overhead.                        
*/
   /* UPPGIFT: komplettera med ett antal NOP-instruktioner!!! */
	NOP
	NOP
	NOP
	NOP
	NOP					;							13 cycles
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP														
	DEC R24				;							1 cycle
	CPI R24, 0			;	more loops to do?		1 cycle
	BRNE delay_micros	;	continue!				1 cycle if condition is false, 2 if true
	RET					;							4 cycles

;==============================================================================
; Delay of X ms
;	LDI + RCALL = 4 cycles
;==============================================================================
/*
 * delay_ms - Genererar en fördröjning motsvarande värdet i R24 i millisekunder (ms).
 * Begränsningar:
 * - Om R24 är 0 sker ingen fördröjning utan subrutinen returnerar direkt.
 * - Största möjliga värde är 255 ms, eftersom R24 är ett 8-bitars register.
 * - Fördröjningens noggrannhet påverkas av precisionen i delay_micros som används internt.
 * - Vid höga värden ökar fördröjningstiden proportionellt, och den relativa påverkan från 
 *   fast overhead minskar jämfört med korta fördröjningar.
 */
delay_ms:
	MOV R18, R24
loop_dms:
	LDI R24, 250
	RCALL delay_micros
	LDI R24, 250
	RCALL delay_micros
	LDI R24, 250
	RCALL delay_micros
	LDI R24, 250
	RCALL delay_micros
	DEC R18
	CPI R18, 0			; more loops to do?
	BRNE loop_dms		;	continue!
	RET
/*
 * common.h
 *
 * Syfte:
 *  Denna headerfil innehåller makron för enkel och läsbar hantering av bitar
 *  i register. Funktionaliteten gör det möjligt att sätta, rensa och modifiera
 *  enskilda bitar eller flera bitar samtidigt utan att påverka övriga delar av
 *  registret. Detta underlättar utveckling inom inbyggda system där register-
 *  manipulation är vanligt förekommande.
 *
 * Funktionalitet:
 *  - SET_BIT(reg, pos):   Sätter en specifik bit till 1.
 *  - CLR_BIT(reg, pos):   Rensar (sätter till 0) en specifik bit.
 *  - SET_BIT_LEVELS(...): Modifierar flera bitar samtidigt med hjälp av mask
 *                         och data, utan att påverka övriga bitar i registret.
 *
 * Author:  Adnan Alahdab & Omar Yassin
 * Date:    2025-09-06
 */

#ifndef COMMON_H_
#define COMMON_H_

/*
 * This macro is used to set a specific bit in a register.
 */
#define SET_BIT(reg, pos)	((reg) |= (1 << (pos)))

/*
 * This macro is used to clear a specific bit in a register.
 */
#define CLR_BIT(reg, pos)	((reg) &= ~(1 << (pos)))

/*
 * This macro is used to modify several bits of a register.
 * Example:
 *	Bit 7-4 of PORTD should be set to 1010, while the
 *	rest of the register should NOT be modified! Usage:
 *		SET_BIT_LEVELS(PORTD, 0b00001111, 0b10100000);
 * The bit mask is used to clear the bits that should be modified.
 */
#define SET_BIT_LEVELS(reg, bit_mask, bit_data) \
	(reg) = (((reg) & (bit_mask)) | ((bit_data) & ~(bit_mask)))

#endif /* COMMON_H_ */
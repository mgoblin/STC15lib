#ifndef STC15HAL_COUNTER0_REG_BITS_H
#define STC15HAL_COUNTER0_REG_BITS_H

/**
 * @file counter0_reg_bits.h
 * @defgroup counter0_bits Counter0 register bit definitions
 * @details Counter0 related register bit definitions.
 *
 * @author Michael Golovanov
*/

/** @name bit definitions
 * Bit definitions
 */
///@{
/**
 * @brief Whether is P3.4/T0 configured for Timer 1(T1) programmable clock output T1CLKO or not.
 *
 * @ingroup counter0_bits
 */
#define INT_CLKO_T0CLKO_BIT 0
/**
 * @brief T0CLKO bit mask
 *
 * @ingroup counter0_bits
 */
#define INT_CLKO_T0CLKO_BIT_MASK (1 << INT_CLKO_T0CLKO_BIT)

/**
 * @brief Whether is P3.4/T0 configured for Timer 1(T1) programmable clock output T1CLKO or not.
 *
 * @ingroup counter0_bits
 */
#define INT_CLKO_T0CLKO INT_CLKO_T0CLKO_BIT_MASK

///@}

#endif //STC15HAL_COUNTER0_REG_BITS_H

#ifndef STC15_UART1SHAREDH
#define STC15_UART1SHAREDH

/**
 * @file uart1_shared.h
 * 
 * @defgroup uart1_shared UART1 commons
 * 
 * @details UART1 routines used in all UART1 modes.
 * 
 * This header file included in all UART1 mode headers and 
 * do not need to be included explicitly.
 * 
 * @author Michael Golovanov
 */

 /**
 * @brief UART1 RxD/TxD pins enum
 * 
 * @ingroup uart1_shared
 */
typedef enum 
{
    /** @brief RxD on P3.0 and TxD on P3.1 pins */
    RxD_P30_TxD_P31 = 0x00,
    /** @brief RxD on P3.6 and TxD on P3.7 pins */
    RxD_P36_TxD_P37 = 0x40,
    /** @brief RxD on P1.6 and TxD on P1.7 pins */
    RxD_P16_TxD_P17 = 0x80,

} uart1_pins_t;

/**
 * @brief AUXR register bit-0 position
 *
 * @ingroup uart1_shared
 */
#define AUXR_S1ST2_BIT 0

/**
 * @brief AUXR register bit-0 bitmask
 *
 * @ingroup uart1_shared
 */
#define AUXR_S1ST2_BIT_MASK (1 << AUXR_S1ST2_BIT)

/**
 * @brief AUXR register S1ST2 bit
 *
 * @details
 * The control bit that UART1 select Timer 2 as its baud-rate generator.
 *  * 0 : Select Timer 1 as the baud-rate generator of UART1
 *  * 1 : Select Timer 2 as the baud-rate generator of UART1. Timer 1 is released to use in other functions.
 *
 * @ingroup uart1_shared
 */
#define AUXR_S1ST2 AUXR_S1ST2_BIT_MASK

#endif

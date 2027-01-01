#ifndef POWER_MANAGEMENTH
#define POWER_MANAGEMENTH

/**
 * @file power_management.h
 * @defgroup power_management Power management
 * @details Functions and data structures related for MCU power management
 * @author Michael Golovanov
 */


#include <sys.h>
#include <bits.h>
#include <stdint.h>

/**
 * @brief Wakeup timer internal clock frequency value high byte address
 * 
 * @ingroup power_management
 */
#define WIRC_H_ADDRESS 0xf8

/**
 * @brief PCON register IDL bit position
 *
 * @ingroup power_management
 */
#define PCON_IDL_BIT_POS 0

/**
 * @brief PCON register IDL bit mask
 *
 * @ingroup power_management
 */
#define PCON_IDL_BIT_MASK (1 << PCON_IDL_BIT_POS)

/**
 * @brief PCON register IDL bit.
 *
 * @details
 * Idle mode select bit.
 *
 * @ingroup power_management
 */
#define PCON_IDL PCON_IDL_BIT_MASK

/**
 * @brief Wakeup timer internal clock frequency value low byte address
 * 
 * @ingroup power_management
 */
#define WIRC_L_ADDRESS 0xf9


/**
 * @brief Default internal wakeup generator frequency in Hz
 * 
 * @see wakeup_timer_internal_clk_freq() - function that attempts to read the actual
 *       internal clock frequency from RAM
 * @see wakeup_timer_init_seconds() - function that uses this default value when
 *       the actual frequency cannot be determined
 * 
 * @ingroup power_management
 */
#define WAKEUP_DEFAULT_FREQ 32768U

/**
 * @brief Set MCU idle mode
 * @details Shuts off 
 * clock to CPU, but clock to Timers, Interrupts, Serial Ports, and 
 * Analog Peripherals are still active. 
 * The CPU status is preserved in its entirety: 
 * the RAM, Stack Pointer, Program Counter, Program Status Word, 
 * Accumulator, and all other registers maintain their data during Idle. 
 * The port pins hold the logical states they had at the time Idle was activated.  
 * 
 * @ingroup power_management
 */
#define idle() (bit_set(PCON, PCON_IDL))

/**
 * @brief Set MCU power down mode
 * @details In the Stop/Power-Down mode, the on-chip oscillator 
 * and the Flash memory are stopped in order to minimize power consumption. 
 * Only the power-on circuitry will continue to draw power during Stop/Power-Down. 
 * The contents of on-chip RAM and SFRs are maintained.
 * 
 * @ingroup power_management
 */
#define power_down()            \
do {                            \
    bit_set(PCON, SBIT1);       \
    __asm__("nop");             \
    __asm__("nop");             \
    __asm__("nop");             \
} while(0)

/**
 * @brief Init and run wakeup timer
 * @details 
 * Wakeup time is calculated as (10^6/wakeup_timer_internal_clock_frequency) * 16 * ticks
 * 
 * @see wakeup_timer_internal_clk_freq()
 * 
 * @param ticks uint16_t wakeup timer ticks count
 * 
 * @ingroup power_management
 */
#define wakeup_timer_init(ticks)                        \
do {                                                    \
    WKTCH = (ticks >> 8) | 0x80;                        \
    WKTCL = ticks & 0xff;                               \
} while(0)


/**
 * @brief Initialize wakeup timer with a specified duration in seconds
 * 
 * This routine configures the wakeup timer to wake up the MCU after a specified
 * number of seconds. It calculates the appropriate timer ticks based on the
 * internal wakeup clock frequency.
 * 
 * The calculation uses the formula: timer_ticks = seconds * (wakeup_freq >> 4)
 * where wakeup_freq >> 4 represents the clock frequency divided by 16.
 * 
 * The function first attempts to read the actual internal clock frequency
 * using wakeup_timer_internal_clk_freq(). If this returns 0 (which happens
 * when RAM is cleared by the compiler startup code), it falls back to using
 * WAKEUP_DEFAULT_FREQ (32,768 Hz).
 * 
 * @param seconds uint16_t Number of seconds to set the wakeup timer for
 * 
 * @see wakeup_timer_internal_clk_freq() - function to get the actual internal
 *       clock frequency from RAM addresses 0xf8-0xf9
 * @see WAKEUP_DEFAULT_FREQ - default frequency used when actual frequency is unavailable
 * @see wakeup_timer_init() - lower-level function that initializes the timer with ticks
 * 
 * @ingroup power_management
 */
#define wakeup_timer_init_seconds(seconds)                          \
do {                                                                \
    uint16_t wakeup_freq = wakeup_timer_internal_clk_freq();        \
    if (!wakeup_freq) { wakeup_freq = WAKEUP_DEFAULT_FREQ; }        \
    uint16_t timer_ticks = seconds * (wakeup_freq >> 4);            \
    wakeup_timer_init(timer_ticks);                                 \
} while(0)

static volatile __idata uint8_t * const wirc_h_ptr = (__idata uint8_t *) WIRC_H_ADDRESS;
static volatile __idata uint8_t * const wirc_l_ptr = (__idata uint8_t *) WIRC_L_ADDRESS;
/**
 * @brief Get wakeup timer internal clock frequency
 * 
 * @details wakeup timer internal clock frequency after MCU powerup is placed
 * in RAM __idata 0xf8-0xf9 addresses.
 * 
 * By default SDCC compiler generate firmware part that before main() call
 * clear RAM and 0xf8-0xf9 contains 0x00 values.
 * 
 * To avoid memory clearing implement empty   
 * void _mcs51_genRAMCLEAR() {} routine. Otherwise routine call return result 0x00.
 * 
 * Default value is 0x8c0a = 35850Hz.
 * 
 * @return uint16_t wakeup timer internal clock frequency from 0xf8-0xf9 RAM 
 * 
 * @ingroup power_management
 */
#define wakeup_timer_internal_clk_freq() (((uint16_t)*wirc_h_ptr << 8) | *wirc_l_ptr)

/**
 * @brief Retrieves the status of the low voltage detection flag.
 *
 * This macro reads the state of bit 5 (SBIT5) in the PCON (Power Control) register 
 * to determine if the low voltage detection flag is set. It is typically used in 
 * microcontrollers to check whether a low voltage condition has been detected 
 * during operation.
 *
 * @return Returns the value of bit 5 in the PCON register: 
 *         - 0 if the bit is not set (no low voltage condition),
 *         - 1 if the bit is set (low voltage condition detected).
 * 
 * @ingroup power_management
 */
#define get_power_low_voltage_flag() (test_if_bit_set(PCON, 5))

/**
 * @brief Clears the low voltage detection flag in the PCON register.
 *
 * This macro clears the low voltage detection flag by resetting bit 5
 * of the PCON (Power Control) register. This flag is set when a 
 * low voltage condition is detected, and must be manually cleared by software.
 * 
 * @ingroup power_management
 */
#define clear_power_low_voltage_flag() (bit_clr(PCON, SBIT5))

#endif
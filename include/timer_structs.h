#ifndef STC15_TIMER_STRUCTSH
#define STC15_TIMER_STRUCTSH

/**
 * @brief Timer clock divider values enum
 * 
 * @ingroup timer_common
 */
typedef enum 
{
    /// Sysclk/1
    T1 = 1, 
    /// Sysclk/12
    T12 = 12
} timer_clock_divider_t;

/**
 * @brief Timer0 init mode bit mask
 *
 * @ingroup timer_common
 */
#define TIMER0_MODE_INIT_BIT_MASK 0x0f

/**
 * @brief Timer0 Mode0 init value
 *
 * @ingroup timer_common
 */
#define TIMER0_MODE0 0x00

/**
 * @brief Timer0 Mode1 init value
 *
 * @ingroup timer_common
 */
#define TIMER0_MODE1 0x01

/**
 * @brief Timer0 Mode2 init value
 *
 * @ingroup timer_common
 */
#define TIMER0_MODE2 0x02

/**
 * @brief Timer0 Mode3 init value
 *
 * @ingroup timer_common
 */
#define TIMER0_MODE3 0x03

/**
 * @brief Timer0 clock output bit position
 *
 * @ingroup timer_common
 */
#define INT_CLKO_T0CLKO_BIT 0

/**
 * @brief Timer0 clock output bit mask
 *
 * @ingroup timer_common
 */
#define INT_CLKO_T0CLKO_BIT_MASK (1 << INT_CLKO_T0CLKO_BIT)

/**
 * @brief Timer0 clock output.
 *
 * @details
 * Whether is P3.5/T1 configured for Timer 0(T0) programmable clock output T0CLKO or not
 *
 * @ingroup timer_common
 */
#define INT_CLKO_T0CLKO INT_CLKO_T0CLKO_BIT_MASK

#endif
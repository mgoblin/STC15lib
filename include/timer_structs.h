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

#define TIMER0_MODE_INIT_BIT_MASK 0x0f
#define TIMER0_MODE0 0x00
#define TIMER0_MODE1 0x01
#define TIMER0_MODE2 0x02
#define TIMER0_MODE3 0x03

#endif
/**
 * @file input.h
 * @date 2026-09-01
 * @brief System timer
 * @details This library implements a global system timer, using TMR1 and TMR3. 
 */

#ifndef SYSTIME_H
#define	SYSTIME_H

#include<stdint.h>
#include<xc.h>

/**
 * @brief Initialise the system timer
 * @details Must be called before any other systime*() functions. The system
 * timer starts in non-sleep mode. 
 */
void systimeInit(void);

/**
 * @brief Pause the system timer and put it into power saving mode
 */
void systimeSleep(void);

/**
 * @brief Resume the system timer after sleeping
 */
void systimeWakeup(void);

/**
 * @brief Get the current system time in microseconds
 * @details The system time returned by this function is 31 bits wide, i.e. it
 * rolls over every ~35min. 
 * @return Returns the current system time in microseconds.
 */
static inline uint32_t systimeGetUs(void)
{
	return ((uint32_t)TMR3 << 15) | ((uint32_t)TMR1 >> 1);
}

/**
 * @brief Get the current system time in milliseconds
 * @details For performance reasons, the returned value is not exactly in
 * milliseconds but in units of 1024 microseconds. The value rolls over every
 * ~65s since it is 16-bit wide. 
 * @return Returns the current system time in milliseconds.
 */
static inline uint16_t systimeGetMs(void)
{
	return (TMR3 << 5) | (TMR1 >> 11);
}

#endif // SYSTIME_H

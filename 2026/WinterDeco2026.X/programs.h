/**
 * @file programs.h
 * @date 2024-10-06
 * @brief Programs for creating different light patterns
 */

#ifndef PROGRAMS_H
#define	PROGRAMS_H

#include"input.h"

/**
 * @brief Data structure for programs
 */
typedef struct
{
	/// Name of the program
    char name[32];
	/// Initialisation function called at the start of a program
	void (*initFunction)(void);
	/// Update function called at 10ms intervals
	/// First parameter is the system clock. 
	/// Second parameter are the input events. A program may process and clear
	/// them (by assigning EVENT_NONE) or ignore them in which case the main
	/// function might process them. 
    void (*updateFunction)(uint16_t, InputEvent[NUM_SENSORS]);
} Program;


/**
 * @brief Number of implemented programs
 */
extern const uint8_t NUM_PROGRAMS;

/**
 * @brief Array containing all implemented programs
 * @details In addition to the regular programs which can be cycled through via
 * the left and right touch sensors, there are two special programs at indexes
 * NUM_PROGRAMS and NUM_PROGRAMS+1. 
 */
extern const Program PROGRAMS[];

#endif // PROGRAMS_H

/**
 * @file assert.h
 * @date 2026-08-26
 * @brief Assertion macro
 */

#ifndef ASSERT_H
#define	ASSERT_H

#include"stdio.h"

/**
 * @brief Assertion
 * @details If the given condition is not met, the error message is printed and
 * the program is halted.
 * @param condition Condition that must be met.
 * @param message Error message that is printed in case the assertion fails. The
 * message may include printf() placeholders like %d. 
 * @param ... Parameters to fill placeholders in message. 
 */
#define ASSERT(condition, message, ...) do{if(!(condition)){printf(message, ##__VA_ARGS__); while(1);}}while(0)

#endif // ASSERT_H
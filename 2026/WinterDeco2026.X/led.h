/**
 * @file led.h
 * @date 2026-09-01
 * @brief Driver for multiplexed LEDs
 * 
 * This driver controls the 30 LEDs (9 bi-color + 12 monochrome) in a 5x3 matrix
 * configuration (5 rows, 3 columns) with two LEDs (one forward, one backward)
 * in each cell of the matrix. The rows are on RC[3..7] and the columns on
 * RC[0..2]. Timer 0 is used for timing the multiplexing. 
 */

#ifndef LED_H
#define	LED_H

#include<stdint.h>

/* 
 * Positions of the LEDs:
 *                 ^
 *                /°\
 *               /   \
 *              /     \
 *             /  B10  \
 *      -------         -------
 *      |F12                F9|
 *      |                     |
 *      |   B12          B9   |
 *     /           6           \
 *    /                         \
 *   /          3     7          \
 *  /                             \
 * ⧼ B13     0     4     8      F10 ⧽
 *  \                             /
 *   \          1     5          /
 *    \                         /
 *     \           2           /
 *      |   B14         B14   |
 *      |                     |
 *      |F14               F14|
 *      -------         -------
 *             \       /
 *              \ F13 /
 *               \   /
 *                \ /
 *                 v
 * Forward LEDs (anode at column, cathode at row) are labelled Fn and backward
 * LEDs (anode at row, cathode at column) Bn, where  where n=3*(row-1)+column-1.
 * For the bi-color LEDs in the center, the forward one is green, the backward
 * one is red. 
 * 
 */
#define LED_HAT_LEFT 11
#define LED_HAT_RIGHT 23
#define LED_EYE_LEFT 0
#define LED_EYE_RIGHT 3
#define LED_NOSE 12
#define LED_UPPER_LIP_LEFT 4
#define LED_UPPER_LIP_RIGHT 19
#define LED_MOUTH_LEFT 8
#define LED_MOUTH_RIGHT 15
#define LED_LOWER_LIP_LEFT 16
#define LED_LOWER_LIP_RIGHT 7
#define LED_SHOULDER_LEFT 5
#define LED_SHOULDER_RIGHT 17
#define LED_BUTTON_1 20
#define LED_BUTTON_2 9
#define LED_BUTTON_3 21
#define LED_BUTTON_4 14
#define LED_BUTTON_5 2
#define LED_HAND_LEFT 1
#define LED_HAND_RIGHT 13
#define LED_KNEE_LEFT 18
#define LED_KNEE_RIGHT 10
#define LED_FOOT_LEFT 6
#define LED_FOOT_RIGHT 22

/**
 * @brief Colour depth in bits
 * 
 * Must be between 1 and 8. 
 * Note that turning this up increases the memory usage for the framebuffer
 * and at some point results in flickering. 
 */
#define COLOUR_DEPTH 4

/**
 * @brief Initialise the driver
 * @details Must be called before any other led*() function.
 */
void ledInit(void);

/**
 * @brief Start the driver
 * @details This starts the timer and actually lights up the LEDs set by
 * ledSet(). 
 */
void ledOn(void);

/**
 * @brief Stop the driver
 * @details This stops the timer and turns off all LEDs (anything set by
 * ledSet() is remembered for when ledOn() is called) to save as much power as
 * possible. Interrupts must be enabled globally separately. 
 */
void ledOff(void);

/**
 * @brief Set the value for one LED
 * @param led The number of the LED (0..31)
 * @param value The brightness value of the LED (0..255 but only the highest
 * COLOUR_DEPTH many bits are relevant)
 */
void ledSet(uint8_t led, uint8_t value);

/**
 * @brief Set a value for all LEDs
 * @param value The brightness value of the LED (0..255 but only the highest
 * COLOUR_DEPTH many bits are relevant)
 */
void ledSetAll(uint8_t value);

#endif // LED_H

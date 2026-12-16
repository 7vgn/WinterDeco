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
 *             /  TOP  \
 *      -------         -------
 *      |TLO               TRO|
 *      |                     |
 *      |   TLI         TRI   |
 *     /          C13          \
 *    /                         \
 *   /         C12   C23         \
 *  /                             \
 * ⧼ LEFT   C11   C22   C33   RIGHT ⧽
 *  \                             /
 *   \         C21   C32         /
 *    \                         /
 *     \          C31          /
 *      |   BLI         BRI   |
 *      |                     |
 *      |BLO               BRO|
 *      -------         -------
 *             \       /
 *              \ BOT /
 *               \   /
 *                \ /
 *                 v
 * Electrically, the LEDs are organised in rows (1..5) and columns (1..3) and
 * are either pointing forward (anode at column, cathode at row) or backward
 * (anode at row, cathode at column). Their number is obtained via the following
 * formula: 3*(row-1) + (column-1) + (backward?15:0)
 * For the bi-color LEDs in the center, the forward one is green, the backward
 * one is red.
 */
#define LED_CENTER_11_GREEN 0
#define LED_CENTER_11_RED 15
#define LED_CENTER_12_GREEN 3
#define LED_CENTER_12_RED 18
#define LED_CENTER_13_GREEN 6
#define LED_CENTER_13_RED 21
#define LED_CENTER_21_GREEN 1
#define LED_CENTER_21_RED 16
#define LED_CENTER_22_GREEN 4
#define LED_CENTER_22_RED 19
#define LED_CENTER_23_GREEN 7
#define LED_CENTER_23_RED 22
#define LED_CENTER_31_GREEN 2
#define LED_CENTER_31_RED 17
#define LED_CENTER_32_GREEN 5
#define LED_CENTER_32_RED 20
#define LED_CENTER_33_GREEN 8
#define LED_CENTER_33_RED 23
#define LED_TOP 25
#define LED_LEFT 28
#define LED_RIGHT 10
#define LED_BOT 13
#define LED_TOP_LEFT_OUTER 12
#define LED_TOP_LEFT_INNER 27
#define LED_TOP_RIGHT_OUTER 9
#define LED_TOP_RIGHT_INNER 24
#define LED_BOT_LEFT_OUTER 14
#define LED_BOT_LEFT_INNER 29
#define LED_BOT_RIGHT_OUTER 11
#define LED_BOT_RIGHT_INNER 26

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
 * ledSet(). Interrupts must be enabled globally. 
 */
void ledOn(void);

/**
 * @brief Stop the driver
 * @details This stops the timer and turns off all LEDs (anything set by
 * ledSet() is remembered for when ledOn() is called) to save as much power as
 * possible. 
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

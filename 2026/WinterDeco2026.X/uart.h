/**
 * @file uart.h
 * @date 2026-09-01
 * @brief Serial driver (output only) for PIC18F14Q41
 * 
 * Only implements 8-bit data mode @250kBaud.
 * Has printf() functionality.
 */

#ifndef UART_H
#define	UART_H

/**
 * @brief Initialise the driver
 * @details Must be called before any other uart*() function. 
 */
void uartInit(void);

/**
 * @brief Put UART to sleep
 * @details Shuts down the peripheral to minimise power consumption. During
 * sleep, nothing can be output, the TX pin remains idle (high). Call
 * uartWakup() to resume. 
 */
void uartSleep(void);

/**
 * @brief Wake UART from sleep
 */
void uartWakeup(void);

/**
 * @brief Transmit a byte over UART
 * 
 * While this function is non-blocking, it will still busy wait until the
 * transmit buffer is free. After writing the byte to the transmit buffer, it
 * will however not wait for it to be transmitted. 
 * @param c The byte to be transmitted
 */
void uartSend(char c);

/**
 * @brief Wait until everything has been transmitted
 */
void uartFlush(void);

#endif	/* UART_H */


/**
 * @file uart.c
 * @date 2026-09-01
 * @brief Implementation of uart.h
 */

#include<xc.h>
#include<stdio.h>
#include"uart.h"
#include"pps.h"

void uartInit(void)
{
	// Set up Pin RA2 as output, so it idles high during sleep
	LATAbits.LATA2 = 1;
	TRISAbits.TRISA2 = 0;
	
	uartWakeup();
}

void uartSleep(void)
{
	// Finish current transmission (if any)
	uartFlush();
	
	// Connect GPIO.LATA2 to Pin RA2
	ppsUnlock();
	RA2PPS = 0x00;
	ppsLock();
	
	// Disable UART1 peripheral
	PMD3bits.U1MD = 1;
}

void uartWakeup(void)
{
	// Enable and configure UART1 peripheral
	PMD3bits.U1MD = 0;
	U1CON0bits.BRGS = 0;		// Normal baud rate: F_OSC/(16*(U2BRG+1))
	U1BRG = 15;					// = 64MHz/(16*(15+1)) = 250kBaud
	U1CON0bits.MODE = 0b0000;	// Asynchronous 8-bit w/o parity
	U1CON1bits.ON = 1;			// Enable USART
	U1CON0bits.TXEN = 1;		// Enable transmitter
	
	// Connect UART1.TX to Pin RA2
	ppsUnlock();
	RA2PPS = 0x10;
	ppsLock();
}

void uartSend(char c)
{
	// Wait for transmit buffer to become empty
	while(PIR4bits.U1TXIF == 0);
	// Copy c to transmit buffer
	U1TXB = c;
}

void uartFlush(void)
{
	// Wait until everything from the transmit buffer and the transmit shift
	// register has been sent
	while(U1ERRIRbits.TXMTIF == 0);
}

/**
 * @brief Redirect printf() output to UART
 * @details This function is called by stdio to output a character. Implementing
 * it enables printf() functionality. 
 * @param c Character to send
 */
void putch(char c)
{
	uartSend(c);
}

/**
 * @file systime.c
 * @date 2026-09-01
 * @brief Implements systime.h
 */

#include"systime.h"

// Store timer values during sleep
static uint16_t tmr1Backup, tmr3Backup;

void systimeInit(void)
{
	tmr1Backup = 0;
	tmr3Backup = 0;
	TMR1 = 0;
	TMR3 = 0;
	
	systimeWakeup();
}

void systimeSleep(void)
{
	// Stop timers
	T1CONbits.ON = 0;
	T3CONbits.ON = 0;
	
	// Backup values
	tmr1Backup = TMR1;
	tmr3Backup = TMR3;
	
	// Engage module disable to save power
	PMD1bits.TMR1MD = 1;
	PMD1bits.TMR3MD = 1;
}

void systimeWakeup(void)
{
	// Disengage module disable
	PMD1bits.TMR1MD = 0;
	PMD1bits.TMR3MD = 0;
	
	// Configure TMR1 as lower 16 bits of 32-bit counter
	T1CLKbits.CS = 0b00001;		// Clock source: F_OSC/4 = 64MHz / 4 = 16MHz
	T1CONbits.CKPS = 0b11;		// Prescaler 1:8: 16MHz/8 = 2MHz
	T1CONbits.RD16 = 1;			// 16-bit operation with TMR1H buffered

	// Configure TMR3 as upper 16 bits of 32-bit counter
	T3CLKbits.CS = 0b01011;		// Clock source: TMR1_OUT
	T3CONbits.CKPS = 0b00;		// Prescaler 1:1
	T3CONbits.RD16 = 1;			// 16-bit operation with TMR3H buffered
	
	// Restore backed-up values
	TMR1 = tmr1Backup;
	TMR3 = tmr3Backup;
	
	// Start both timers
	T3CONbits.ON = 1;
	T1CONbits.ON = 1;
}

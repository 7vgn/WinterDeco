/**
 * @file pps.c
 * @date 2026-08-26
 * @brief Implements pps.h
 */

#include<xc.h>
#include<stdint.h>
#include"pps.h"

void ppsUnlock(void)
{
	uint8_t gie = INTCON0bits.GIE;
	INTCON0bits.GIE = 0;
	PPSLOCK = 0x55;
	PPSLOCK = 0xaa;
	PPSLOCKbits.PPSLOCKED = 0;
	INTCON0bits.GIE = gie;
}

void ppsLock(void)
{
	uint8_t gie = INTCON0bits.GIE;
	INTCON0bits.GIE = 0;
	PPSLOCK = 0x55;
	PPSLOCK = 0xaa;
	PPSLOCKbits.PPSLOCKED = 1;
	INTCON0bits.GIE = gie;
}

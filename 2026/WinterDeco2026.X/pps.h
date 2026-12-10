/**
 * @file pps.h
 * @date 2026-08-26
 * @brief Helper functions for PPS locking and unlocking. 
 * @details Note that the PPS1WAY configuration bit must be off in order for
 * PPS (un)locking to work repeatedly. 
 */

#ifndef PPS_H
#define	PPS_H

/**
 * @brief Unlock PPS
 * @details Interrupts are briefly disabled while doing this. 
 */
void ppsUnlock(void);

/**
 * @brief Lock PPS
 * @details Interrupts are briefly disabled while doing this. 
 */
void ppsLock(void);

#endif // PPS_H

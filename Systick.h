#ifndef SYSTICK_H_
#define SYSTICK_H_

#include "std_types.h"  // Include standard data types (e.g., uint16)

/*******************************************************************************
 *                      Function Prototypes                                    *
 *******************************************************************************/

/*
 * Initialize the SysTick timer for periodic interrupts.
 * @param a_TimeInMilliSeconds: the period in milliseconds
 */
void SysTick_Init(uint16 a_TimeInMilliSeconds);

/*
 * Start a blocking delay using SysTick.
 * @param a_TimeInMilliSeconds: the delay duration in milliseconds
 */
void SysTick_StartBusyWait(uint16 a_TimeInMilliSeconds);

/*
 * Set the callback function to be called when the SysTick interrupt occurs.
 * @param a_ptr: pointer to the callback function
 */
void SysTick_SetCallBack(void (*a_ptr)(void));

/*
 * Start the SysTick timer (for periodic interrupts).
 */
void SysTick_Start(void);

/*
 * Stop the SysTick timer.
 */
void SysTick_Stop(void);

/*
 * Disable the SysTick timer and reset its registers.
 */
void SysTick_DeInit(void);

#endif /* SYSTICK_H_ */

/******************************************************************************
 *
 * Module: SysTick
 *
 * File Name: SysTick.c
 *
 * Description: Source file for the ARM Cortex M4 SysTick driver
 *
 * Author: Mohamed Tarek (Edges For Training)
 *
 *******************************************************************************/

#include "SysTick.h"                     // Include the SysTick driver header
#include "tm4c123gh6pm_registers.h"     // Include the MCU register definitions

#define SYSTEM_CLOCK 16000000U          // Define system clock frequency (16 MHz)

/* Static pointer to callback function */
static void (*g_SysTickCallBackPtr)(void) = NULL_PTR;

/*******************************************************************************
 * Service Name: SysTick_Init
 * Description: Initializes SysTick to generate interrupts every X ms
 *******************************************************************************/
void SysTick_Init(uint16 a_TimeInMilliSeconds)
{
    SYSTICK_CTRL_REG = 0;  /* Disable SysTick and clear control register */
    SYSTICK_RELOAD_REG = ((SYSTEM_CLOCK / 1000U) * a_TimeInMilliSeconds) - 1;  /* Set reload value for desired ms */
    SYSTICK_CURRENT_REG = 0;  /* Clear current count value */
    SYSTICK_CTRL_REG = (1 << 2) | (1 << 1) | (1 << 0);  /* Enable SysTick with interrupt and system clock */
}

/*******************************************************************************
 * Service Name: SysTick_StartBusyWait
 * Description: Creates a blocking delay using busy wait
 *******************************************************************************/
void SysTick_StartBusyWait(uint16 a_TimeInMilliSeconds)
{
    SYSTICK_CTRL_REG = 0;  /* Disable SysTick before configuration */
    SYSTICK_RELOAD_REG = ((SYSTEM_CLOCK / 1000U) * a_TimeInMilliSeconds) - 1;  /* Set reload value */
    SYSTICK_CURRENT_REG = 0;  /* Clear current count */
    SYSTICK_CTRL_REG = (1 << 2) | (1 << 0);  /* Enable SysTick with system clock (no interrupt) */

    /* Wait until the COUNT flag is set (timer reaches 0) */
    while ((SYSTICK_CTRL_REG & (1 << 16)) == 0);

    SYSTICK_CTRL_REG = 0;  /* Disable SysTick after the delay */
}

/*******************************************************************************
 * Service Name: SysTick_SetCallBack
 * Description: Registers callback function to be called in SysTick_Handler
 *******************************************************************************/
void SysTick_SetCallBack(void (*a_ptr)(void))
{
    g_SysTickCallBackPtr = a_ptr;  /* Assign user function to the callback pointer */
}

/*******************************************************************************
 * Service Name: SysTick_Handler
 * Description: SysTick ISR that executes the registered callback function
 *******************************************************************************/
void SysTick_Handler(void)
{
    if (g_SysTickCallBackPtr != NULL_PTR)
    {
        g_SysTickCallBackPtr();
    }
}

/*******************************************************************************
 * Service Name: SysTick_Start
 * Description: Resumes SysTick counting
 *******************************************************************************/
void SysTick_Start(void)
{
    SYSTICK_CTRL_REG |= (1 << 0);  /* Set ENABLE bit to start SysTick */
}

/*******************************************************************************
 * Service Name: SysTick_Stop
 * Description: Stops SysTick counting
 *******************************************************************************/
void SysTick_Stop(void)
{
    SYSTICK_CTRL_REG &= ~(1 << 0);  /* Clear ENABLE bit to stop SysTick */
}

/*******************************************************************************
 * Service Name: SysTick_DeInit
 * Description: Completely disables SysTick
 *******************************************************************************/
void SysTick_DeInit(void)
{
    SYSTICK_CTRL_REG = 0;       /* Disable SysTick and clear control settings */
    SYSTICK_RELOAD_REG = 0;     /* Clear reload register */
    SYSTICK_CURRENT_REG = 0;    /* Clear current counter */
}

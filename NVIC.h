/******************************************************************************
 *
 * Module: NVIC
 *
 * File Name: NVIC.h
 *
 * Description: Header file for the ARM Cortex M4 NVIC driver
 *
 * Author: Mohamed Tarek (Edges For Training)
 *
 *******************************************************************************/

#ifndef NVIC_H_
#define NVIC_H_

/*******************************************************************************
 *                                Inclusions                                   *
 *******************************************************************************/
#include "std_types.h"  // Must define uint8, uint32, etc.

/*******************************************************************************
 *                           Preprocessor Definitions                          *
 *******************************************************************************/

#define MEM_FAULT_PRIORITY_MASK              0x000000E0
#define MEM_FAULT_PRIORITY_BITS_POS          5

#define BUS_FAULT_PRIORITY_MASK              0x0000E000
#define BUS_FAULT_PRIORITY_BITS_POS          13

#define USAGE_FAULT_PRIORITY_MASK            0x00E00000
#define USAGE_FAULT_PRIORITY_BITS_POS        21

#define SVC_PRIORITY_MASK                    0xE0000000
#define SVC_PRIORITY_BITS_POS                29

#define DEBUG_MONITOR_PRIORITY_MASK          0x000000E0
#define DEBUG_MONITOR_PRIORITY_BITS_POS      5

#define PENDSV_PRIORITY_MASK                 0x00E00000
#define PENDSV_PRIORITY_BITS_POS             21

#define SYSTICK_PRIORITY_MASK                0xE0000000
#define SYSTICK_PRIORITY_BITS_POS            29

#define MEM_FAULT_ENABLE_MASK                0x00010000
#define BUS_FAULT_ENABLE_MASK                0x00020000
#define USAGE_FAULT_ENABLE_MASK              0x00040000

/* Enable Exceptions ... This Macro enables IRQ interrupts, Programmable System Exceptions and Faults */
#define Enable_Exceptions()    __asm(" CPSIE I ")

/* Disable Exceptions ... This Macro disables IRQ interrupts, Programmable System Exceptions and Faults */
#define Disable_Exceptions()   __asm(" CPSID I ")

/* Enable Faults ... This Macro enables Faults by clearing the F-bit in FAULTMASK */
#define Enable_Faults()        __asm(" CPSIE F ")

/* Disable Faults ... This Macro disables Faults by setting the F-bit in FAULTMASK */
#define Disable_Faults()       __asm(" CPSID F ")

/*******************************************************************************
 *                           Data Types Declarations                           *
 *******************************************************************************/

/* Interrupt request type */
typedef uint8 NVIC_IRQType;

/* IRQ priority value (0 highest, 7 lowest) */
typedef uint8 NVIC_IRQPriorityType;

/* System and fault exception types */
typedef enum
{
    EXCEPTION_RESET_TYPE,
    EXCEPTION_NMI_TYPE,
    EXCEPTION_HARD_FAULT_TYPE,
    EXCEPTION_MEM_FAULT_TYPE,
    EXCEPTION_BUS_FAULT_TYPE,
    EXCEPTION_USAGE_FAULT_TYPE,
    EXCEPTION_SVC_TYPE,
    EXCEPTION_DEBUG_MONITOR_TYPE,
    EXCEPTION_PEND_SV_TYPE,
    EXCEPTION_SYSTICK_TYPE
} NVIC_ExceptionType;

/* System exception priority value */
typedef uint8 NVIC_ExceptionPriorityType;

/*******************************************************************************
 *                           Function Prototypes                               *
 *******************************************************************************/

void NVIC_EnableIRQ(NVIC_IRQType IRQn);
void NVIC_DisableIRQ(NVIC_IRQType IRQn);
void NVIC_SetPriorityIRQ(NVIC_IRQType IRQn, NVIC_IRQPriorityType priority);

void NVIC_EnableException(NVIC_ExceptionType exceptionType);
void NVIC_DisableException(NVIC_ExceptionType exceptionType);
void NVIC_SetPriorityException(NVIC_ExceptionType exceptionType, NVIC_ExceptionPriorityType priority);

/************************************************************************************
 *                                 End of File                                      *
 ************************************************************************************/

#endif /* NVIC_H_ */

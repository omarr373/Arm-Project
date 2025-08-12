#include "NVIC.h"                            // Include NVIC header
#include "tm4c123gh6pm_registers.h"         // Include register definitions for Tiva C
#include "std_types.h"

/*******************************************************************************
 * Service Name: NVIC_EnableIRQ
 * Description: Enables an IRQ in the NVIC
 *******************************************************************************/
void NVIC_EnableIRQ(NVIC_IRQType IRQn)
{
    if (IRQn < 32)                               // IRQ number 0–31
        NVIC_EN0_REG |= (1 << IRQn);             // Set the bit to enable interrupt in NVIC_EN0
    else if (IRQn < 64)                          // IRQ number 32–63
        NVIC_EN1_REG |= (1 << (IRQn - 32));      // Set the bit in NVIC_EN1
}

/*******************************************************************************
 * Service Name: NVIC_DisableIRQ
 * Description: Disables an IRQ in the NVIC
 *******************************************************************************/
void NVIC_DisableIRQ(NVIC_IRQType IRQn)
{
    if (IRQn < 32)                               // IRQ number 0–31
        NVIC_DIS0_REG |= (1 << IRQn);            // Disable by setting bit in NVIC_DIS0
    else if (IRQn < 64)                          // IRQ number 32–63
        NVIC_DIS1_REG |= (1 << (IRQn - 32));     // Disable in NVIC_DIS1
}

/*******************************************************************************
 * Service Name: NVIC_SetPriorityIRQ
 * Description: Sets the priority of an IRQ in NVIC
 *******************************************************************************/
void NVIC_SetPriorityIRQ(NVIC_IRQType IRQn, NVIC_IRQPriorityType priority)
{
    uint8 regIndex = IRQn / 4;                     // Each PRI register holds 4 IRQs
    uint8 byteOffset = (IRQn % 4) * 8 + 5;         // Each priority field is bits [7:5]

    volatile uint32* priReg = &NVIC_PRI0_REG + regIndex;
    *priReg = (*priReg & ~(0x7 << byteOffset)) | ((priority & 0x7) << byteOffset);
}

/*******************************************************************************
 * Service Name: NVIC_EnableException
 * Description: Enables a system/fault exception
 *******************************************************************************/
void NVIC_EnableException(NVIC_ExceptionType exc)
{
    switch (exc)
    {
        case EXCEPTION_MEM_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL |= MEM_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_BUS_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL |= BUS_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_USAGE_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL |= USAGE_FAULT_ENABLE_MASK;
            break;
        default:
            break;
    }
}

/*******************************************************************************
 * Service Name: NVIC_DisableException
 * Description: Disables a system/fault exception
 *******************************************************************************/
void NVIC_DisableException(NVIC_ExceptionType exc)
{
    switch (exc)
    {
        case EXCEPTION_MEM_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL &= ~MEM_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_BUS_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL &= ~BUS_FAULT_ENABLE_MASK;
            break;
        case EXCEPTION_USAGE_FAULT_TYPE:
            NVIC_SYSTEM_SYSHNDCTRL &= ~USAGE_FAULT_ENABLE_MASK;
            break;
        default:
            break;
    }
}

/*******************************************************************************
 * Service Name: NVIC_SetPriorityException
 * Description: Sets the priority of a system/fault exception
 *******************************************************************************/
void NVIC_SetPriorityException(NVIC_ExceptionType exc, NVIC_ExceptionPriorityType priority)
{
    switch (exc)
    {
        case EXCEPTION_MEM_FAULT_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~MEM_FAULT_PRIORITY_MASK)
                                 | ((priority & 0x7) << MEM_FAULT_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_BUS_FAULT_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~BUS_FAULT_PRIORITY_MASK)
                                 | ((priority & 0x7) << BUS_FAULT_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_USAGE_FAULT_TYPE:
            NVIC_SYSTEM_PRI1_REG = (NVIC_SYSTEM_PRI1_REG & ~USAGE_FAULT_PRIORITY_MASK)
                                 | ((priority & 0x7) << USAGE_FAULT_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_SVC_TYPE:
            NVIC_SYSTEM_PRI2_REG = (NVIC_SYSTEM_PRI2_REG & ~SVC_PRIORITY_MASK)
                                 | ((priority & 0x7) << SVC_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_DEBUG_MONITOR_TYPE:
            NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & ~DEBUG_MONITOR_PRIORITY_MASK)
                                 | ((priority & 0x7) << DEBUG_MONITOR_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_PEND_SV_TYPE:
            NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & ~PENDSV_PRIORITY_MASK)
                                 | ((priority & 0x7) << PENDSV_PRIORITY_BITS_POS);
            break;
        case EXCEPTION_SYSTICK_TYPE:
            NVIC_SYSTEM_PRI3_REG = (NVIC_SYSTEM_PRI3_REG & ~SYSTICK_PRIORITY_MASK)
                                 | ((priority & 0x7) << SYSTICK_PRIORITY_BITS_POS);
            break;
        default:
            break;
    }
}

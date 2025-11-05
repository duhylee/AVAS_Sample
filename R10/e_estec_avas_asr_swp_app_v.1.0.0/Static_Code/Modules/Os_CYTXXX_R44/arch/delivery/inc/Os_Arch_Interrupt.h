/*******************************************************************************
**                                                                            **
**  (C) 2021 HYUNDAI AUTOEVER Corp.                                           **
**  Confidential Proprietary Information. Distribution Limited.               **
**  This source code is permitted to be used only in projects contracted      **
**  with Hyundai Autoever, and any other use is prohibited.                   **
**  If you use it for other purposes or change the source code,               **
**  you may take legal responsibility.                                        **
**  In this case, There is no warranty and technical support.                 **
**                                                                            **
**  SRC-MODULE: Os_Arch_Interrupt.h                                           **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Header file for CYTXXX related Interrupt API                  **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: Yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: No                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-begin RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-begin RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:D4.9 [Justified:Low] "Function like macro is used to improve performance" */
/* polyspace-begin CERT-C:PRE00-C [Not a defect:Low] "Function like macro is used to improve performance" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:8.4 [Justified:Low] "Inline functions should be implemented in header file" */
/* polyspace-begin MISRA-C3:8.11 [Justified:Low] "The generator generates exact size of initializers" */
/* polyspace-begin MISRA-C3:9.5 [Justified:Low] "The generator generates exact size of initializers" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C:2.1 [Justified:Low] "Coexistence of assembly is needed for readability" */

#ifndef OS_ARCH_INTERRUPT_H_
#define OS_ARCH_INTERRUPT_H_

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_PCfg.h"
#include "Os_Arch_Regs.h"
#include "Os_Arch_Multicore.h"
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"
#endif /* End of if (OS_TIMING_PROTECTION == STD_ON) */

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/**
 * @addtogroup OS_CYTXXX_ESDD
 * @{ */
/** Macro to define the lowest ISR priority value supported by the hardware
 *  \n{Ref: SWR_OS_CYTXXX_003} */
#define OS_INT_MIN_PRIORITY              (7U)

/** @} */

typedef void  (*T_IsrFuncPtr)(void);
#define OS_START_SEC_EXCEPTION_VECTOR_ASIL_D_CORE0_GLOBAL
#include "MemMap.h"
extern const T_IsrFuncPtr Os_ExceptionVectorTableCore0[NUM_ELE_VECTOR_TABLE];
#define OS_STOP_SEC_EXCEPTION_VECTOR_ASIL_D_CORE0_GLOBAL
#include "MemMap.h"

#if (OS_MULTICORE == STD_ON)
#define OS_START_SEC_EXCEPTION_VECTOR_ASIL_D_CORE1_GLOBAL
#include "MemMap.h"
extern const T_IsrFuncPtr Os_ExceptionVectorTableCore1[NUM_ELE_VECTOR_TABLE];
#define OS_STOP_SEC_EXCEPTION_VECTOR_ASIL_D_CORE1_GLOBAL
#include "MemMap.h"
#if (OS_CORE_COUNT >= OS_THREE)
#define OS_START_SEC_EXCEPTION_VECTOR_ASIL_D_CORE2_GLOBAL
#include "MemMap.h"
extern const T_IsrFuncPtr Os_ExceptionVectorTableCore2[NUM_ELE_VECTOR_TABLE];
#define OS_STOP_SEC_EXCEPTION_VECTOR_ASIL_D_CORE2_GLOBAL
#include "MemMap.h"
#if (OS_CORE_COUNT >= OS_FOUR)
#define OS_START_SEC_EXCEPTION_VECTOR_ASIL_D_CORE3_GLOBAL
#include "MemMap.h"
extern const T_IsrFuncPtr Os_ExceptionVectorTableCore3[NUM_ELE_VECTOR_TABLE];
#define OS_STOP_SEC_EXCEPTION_VECTOR_ASIL_D_CORE3_GLOBAL
#include "MemMap.h"
#endif /* (OS_CORE_COUNT <= OS_FOUR) */
#endif /* (OS_CORE_COUNT <= OS_THREE) */
#endif /*(OS_MULTICORE == STD_ON)*/
#if (OS_ISR_COUNT != OS_PRE_ZERO)
#define OS_START_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern CONST(Tdd_Os_ISRPriority, OS_CONST) Os_GaaISRPriority[];
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"

#define OS_START_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern CONST(Tdd_Os_ISRIndex, OS_CONST) Os_GaaISRIndex[];
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"

#define OS_START_SEC_CONST_ASIL_D_GLOBAL_32
#include "MemMap.h"
#if (OS_MULTICORE == STD_OFF)
extern CONST(uint32, OS_CONST) OS_COUNTER_ISRID;
#else
extern CONST(uint32, OS_CONST) OS_COUNTER_ISRID[];
#endif
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_32
#include "MemMap.h"

#define OS_START_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern CONST(uint16, OS_CONST) Os_GaaISRTable[];
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"

#define OS_START_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"
extern CONST(Os_Cat1IsrPtrType, OS_CONST) Os_GaaCat1ISRTable[];
#define OS_STOP_SEC_CONST_ASIL_D_GLOBAL_UNSPECIFIED
#include "MemMap.h"

#endif

#define OS_NUM_NVIC_EXTERNAL 255
/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if (OS_RES_INT_SHARE == STD_ON)
extern FUNC(uint32, OS_CODE) Os_OriginalPriority
                         (P2CONST(Tdd_Os_Resource, AUTOMATIC, OS_CONST) LpResource);

extern FUNC(uint32, OS_CODE) Os_RaisePriority
          (P2VAR(Tdd_Os_Resource, AUTOMATIC, OS_VAR) LpResource, uint32 LulHwPrio);
#endif /* End of if (OS_RES_INT_SHARE == STD_ON) */

extern FUNC(uint8, OS_CODE) Os_CAT2ISRHandler(uint32 LulIsrIdx, uint32 LulNestOnEntry);
extern FUNC(void, OS_CODE) Os_ExitCAT2ISRHandler(void);
extern FUNC(void, OS_CODE) Os_IntSetEnable(uint32 intrNum);
extern FUNC(void, OS_CODE) Os_IntSetDisable(uint32 intrNum);
extern FUNC(void, OS_CODE) Os_IntClearPend(uint32 intrNum);
extern FUNC(boolean, OS_CODE) OS_NOT_IN_CAT1(void);
extern FUNC(boolean, OS_CODE) OS_IN_CAT1(void);
extern FUNC(Os_IntStatus_T, OS_CODE) Os_IntDisableConditional(void);
extern FUNC(boolean, OS_CODE) Os_CheckISR(uint8 LulIsrIdx);
#if(OS_CAT2_ISR_COUNT != OS_ZERO)
extern FUNC(StatusType, OS_CODE) Os_EnableInterruptSource (ISRType ISRID,
                                                        boolean ClearPending);
extern FUNC(StatusType, OS_CODE) Os_DisableInterruptSource (ISRType ISRID);
extern FUNC(StatusType, OS_CODE) Os_ClearPendingInterruptSource (ISRType ISRID);
#endif
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if(OS_CAT2_ISR_COUNT != OS_ZERO)
extern FUNC(StatusType, OS_CODE) Os_KernEnableInterruptSource(ISRType ISRID,
                                                      boolean ClearPending);
extern FUNC(StatusType, OS_CODE) Os_KernDisableInterruptSource(ISRType ISRID);
extern FUNC(StatusType, OS_CODE) Os_KernClearPendingInterrupt(ISRType ISRID);

/*******************************************************************************
** Function Name        : OS_DISABLECURRENTCAT2ISR                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Inline function for disabling current CAT2 ISR      **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IsrCAT2Id                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GaaISRIndex, Os_GaaISRPriority              **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
static inline FUNC(void, OS_CODE) OS_DISABLECURRENTCAT2ISR (ISRType IsrCAT2Id)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_CONST) LpISRPriority;
  P2CONST(Tdd_Os_ISRIndex, AUTOMATIC, OS_CONST) LpISRIndex;
  uint8 LucIsrCount;
  uint32 Isrmask;
  uint32 shift;
  volatile uint32 *LpIrqClrSetAddr;

  LpISRIndex = &Os_GaaISRIndex[Os_MyCore()];
  /* number of Isr */
  LucIsrCount = LpISRIndex->ucIsrCount;
  LpISRPriority = &Os_GaaISRPriority[LpISRIndex->ucIsrStartIdx];
  LpIrqClrSetAddr = (volatile uint32 *)OS_ARM_M_IRQ_EN_CLR_START;

  while (LucIsrCount != OS_ZERO)
  {
    if(IsrCAT2Id == LpISRPriority->ddTaskId)
    {
      shift = (uint32)LpISRPriority->usISRPriorityMask;
      Isrmask = ((uint32)0x1U << shift);
      *LpIrqClrSetAddr = Isrmask;
      __DSB();
      __ISB();
    }
    LpISRPriority++;
    LucIsrCount--;
  }
}

/*******************************************************************************
** Function Name        : OS_ENABLECURRENTCAT2ISR                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Inline function for enabling current CAT2 ISR       **
**                        system call                                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : IsrCAT2Id                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                             Os_GaaISRIndex, Os_GaaISRPriority              **
**                        Function(s) invoked    :                            **
**                             None                                           **
*******************************************************************************/
static inline FUNC(void, OS_CODE) OS_ENABLECURRENTCAT2ISR (ISRType IsrCAT2Id)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_CONST) LpISRPriority;
  P2CONST(Tdd_Os_ISRIndex, AUTOMATIC, OS_CONST) LpISRIndex;
  uint8 LucIsrCount;
  uint32 Isrmask;
  uint32 shift;
  volatile uint32 *LpIrqSetAddr;

  LpISRIndex = &Os_GaaISRIndex[Os_MyCore()];
  /* number of Isr */
  LucIsrCount = LpISRIndex->ucIsrCount;
  LpISRPriority = &Os_GaaISRPriority[LpISRIndex->ucIsrStartIdx];
  LpIrqSetAddr = (volatile uint32 *)OS_ARM_M_IRQ_EN_SET_START;

  while (LucIsrCount != OS_ZERO)
  {
    if(IsrCAT2Id == LpISRPriority->ddTaskId)
    {
      shift = (uint32)LpISRPriority->usISRPriorityMask;
      Isrmask = ((uint32)0x1U << shift);
      *LpIrqSetAddr = Isrmask;
      __DSB();
      __ISB();
    }
    LpISRPriority++;
    LucIsrCount--;
  }
}
#else
/* Empty function for being referenced by service Os_CAT2ISRHandler */
static inline FUNC(void, OS_CODE) OS_DISABLECURRENTCAT2ISR (ISRType IsrCAT2Id){}
static inline FUNC(void, OS_CODE) OS_ENABLECURRENTCAT2ISR (ISRType IsrCAT2Id){}
#endif
/*******************************************************************************
** Function Name        : OS_DISABLEINTERRUPTS                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Disable External interrupts                         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(void, OS_CODE) OS_DISABLEINTERRUPTS(void)
{
  __CPS(__CPS_DISABLE, __CPS_F, __CPS_DEFAULT);
  __ISB();
  __DSB();
}

/*******************************************************************************
** Function Name        : OS_ENABLEINTERRUPTS                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Enable External interrupts                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(void, OS_CODE) OS_ENABLEINTERRUPTS(void)
{
  __CPS(__CPS_ENABLE, __CPS_F, __CPS_DEFAULT);
}

/*******************************************************************************
** Function Name        : OS_DISABLE_AND_SAVE_INTERRUPTS                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set faultmask and return current state of faultmask **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Previous faultmask state                            **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(Os_OldLevel_T, OS_CODE) OS_DISABLE_AND_SAVE_INTERRUPTS(void)
{
  /* polyspace-begin MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  Os_OldLevel_T LddOldVal = __MRS(__FAULTMASK);
  __CPS(__CPS_DISABLE, __CPS_F, __CPS_DEFAULT);
  __ISB();
  /* polyspace-end MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  return LddOldVal;
}

/*******************************************************************************
** Function Name        : OS_RESTORE_INTERRUPTS                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Restore faultmask state with previous value         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LddOldVal                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(void, OS_CODE) OS_RESTORE_INTERRUPTS(Os_OldLevel_T LddOldVal)
{
  /* polyspace +1 MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  __MSR(__FAULTMASK, LddOldVal);
  __ISB();
}

/*******************************************************************************
** Function Name        : Os_IntRestore                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Restores a FAULTMASK with previously-saved status.  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : os_p - Previously-saved interrupt status            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Previous interrupt state                            **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_IntRestore(Os_IntStatus_T os_p)
{
  /* polyspace +1 MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  __MSR(__BASEPRI, os_p);
  __ISB();
}

/*******************************************************************************
** Function Name        : Os_SetInterruptPriority                             **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Set priority of an interrupt                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : intval - priority of an interrupt                   **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Previous interrupt priority                         **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(Os_IntStatus_T, OS_CODE) Os_SetInterruptPriority
                                                         (Os_IntStatus_T intval)
{
  /* polyspace +1 MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  Os_IntStatus_T oldval = __MRS(__BASEPRI);
  __MSR(__BASEPRI, intval);
  return oldval;
}

/*******************************************************************************
** Function Name        : Os_IntDisable                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sets the IRQPLM to Os_CAT2_Max_Priority             **
**                        (to disable CAT2 ISR) and returns                   **
**                        the previous state.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Previous interrupt state                            **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_CAT2_Max_Priority                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetInterruptPriority()                           **
*******************************************************************************/
static inline FUNC(Os_IntStatus_T, OS_CODE) Os_IntDisable(void)
{
  Os_IntStatus_T intval;
  intval = Os_SetInterruptPriority((Os_IntStatus_T)Os_CAT2_Max_Priority << OS_IPR_LSB);
  __ISB();
  return intval;
}

/*******************************************************************************
** Function Name        : Os_IntDisableAll                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Sets the BASEPRI to MAX ISR Priority value          **
**                        (to disable all interrupts) and returns             **
**                        the previous state.                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Previous interrupt state                            **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetInterruptPriority()                           **
*******************************************************************************/
static inline FUNC(Os_IntStatus_T, OS_CODE) Os_IntDisableAll(void)
{
  Os_IntStatus_T intval;
  intval = Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
  __ISB();
  return intval;
}

/*******************************************************************************
** Function Name        : Os_SuspendInterrupts                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used by Os_KernSuspendInterrupts(),**
**                        SuspendOSInterrupts(), Os_RunTask(),                **
**                        "It disable at the specified level" both in the     **
**                        calling context and in the current context.         **
**                        No special mechanism is in place to avoid multiple  **
**                        evaluations of the parameters. However, in practice **
**                        each parameter is only used once.                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : lvl - New priority level                            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : olp - Previous priority level                       **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetInterruptPriority()                           **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_SuspendInterrupts(Os_OldLevel_T* olp,
						                                             uint32 lvl)
{
  /* Get old priority level by setting highest priority */
  /* polyspace +1 MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  *olp = __MRS(__BASEPRI);
  if (*olp != 0u)
  {
    if (lvl != 0u)
    {
      if (lvl < *olp)  /* Cortex-M4, BASEPRI=0 has no effect */
      {
        /* Set new priority level */
        (void)Os_SetInterruptPriority(lvl << OS_IPR_LSB);
      }
      else
      {
        /* Restore old priority level */
        (void)Os_SetInterruptPriority(*olp);
      }
    }
    else
    /* polyspace +1 RTE:UNR [Justified:Low] "Below code is verified and not a defect." */
    {
      /* maintain highest priority */
      (void)Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
    }
  }
  else
  {
    if (lvl != 0u)
    {
      /* Set new priority level */
      (void)Os_SetInterruptPriority(lvl << OS_IPR_LSB);
    }
    else
    /* polyspace +1 RTE:UNR [Justified:Low] "Below code is verified and not a defect." */
    {
      (void)Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
      /* maintain highest priority */
    }
  }
  __ISB();
}

/*******************************************************************************
** Function Name        : Os_ResumeInterrupts                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used by Os_KernResumeInterrupts()  **
**                        It restores the old priority level both in the      **
**                        calling context and in the current context.         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : olp - Previous priority level                       **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetInterruptPriority()                           **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ResumeInterrupts(const Os_OldLevel_T* olp)
{
  (void)Os_SetInterruptPriority((uint32)*(olp));
  __ISB();
}

/*******************************************************************************
** Function Name        : Os_GetCurPrivMode                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to get current privilege    **
**                        level                                               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Current privilege mode                              **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static inline FUNC(Os_PrivModeType, OS_CODE) Os_GetCurPrivMode(void)
{
  Os_PrivModeType LenPrivMode = OS_PRIV_UNKNOWN;
  Os_Reg32 IPSR_val;
  Os_Reg32 CONTROL_val;
  CONST(Os_Reg32, OS_CONST) CONTROL_nPRIV_BIT = 0x1u;


  /* Get IPSR register */
  /* polyspace +1 MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
  IPSR_val = __MRS(__IPSR);

  if(IPSR_val == OS_ZERO)
  {
    /* Thread Mode */
    /* polyspace +1 MISRA-C3:D2.1 [Justified:Low] "Green Hills provides support for the system registers used by the Cortex-M family" */
    CONTROL_val = __MRS(__CONTROL);
    if((CONTROL_val & CONTROL_nPRIV_BIT) == (Os_Reg32)OS_ONE)
    {
      /* CONTROL.nPRIV = 1 */
      LenPrivMode = OS_PRIV_USER;
    }
    else
    {
      /* CONTROL.nPRIV = 0 */
      LenPrivMode = OS_PRIV_SUPERVISOR;
    }
  }
  else
  {
    /* Handler Mode */
    LenPrivMode = OS_PRIV_SUPERVISOR;
  }
  return LenPrivMode;
}

/*******************************************************************************
** Function Name        : Os_IntDisableCat2Isr                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : If current priority is less than ,                  **
**                        Os_CAT2_Max_Priority sets the BASEPRI to            **
**                        Os_CAT2_Max_Priority (to disable CAT2 ISR)          **
**                        and returns the previous state.                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Previous interrupt state                            **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_CAT2_Max_Priority                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SetInterruptPriority()                           **
*******************************************************************************/
static inline FUNC(Os_IntStatus_T, OS_CODE) Os_IntDisableCat2Isr(void)
{
  Os_IntStatus_T intval;

  /* Get old priority level by setting highest priority */
  intval = Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
  if (intval > Os_CAT2_Max_Priority)
  {
    (void)Os_SetInterruptPriority((Os_IntStatus_T)Os_CAT2_Max_Priority << OS_IPR_LSB);
  }
  else
  {
    (void)Os_SetInterruptPriority(intval << OS_IPR_LSB);
  }
  __ISB();
  return intval;
}
extern VAR(boolean, OS_VAR) Os_GblISRLock[];
extern VAR(Os_IsrLockType, OS_VAR) Os_GddISRLock[];
extern VAR(Os_OldLevel_T, OS_VAR) Os_GddOldSuspendAll[];
extern VAR(Os_OldLevel_T, OS_VAR) Os_GddOldSuspendOs[];
extern VAR(Os_IsrLockType, OS_VAR) Os_GddISR2Lock[];
extern P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) Os_GpLinkTask[];

#if(OS_SPINLOCK == STD_ON)
/*******************************************************************************
** Function Name        : Os_ArchReleaseSpinlock                              **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to release spinlock         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : SpinlockId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The function TryToGetSpinlock or GetSpinlock shall  **
**                        be called                                           **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GaaSpinlock, Os_GddOldSuspendAll, Os_GaaTask,    **
**                        Os_GpLinkTask, Os_GblISRLock, Os_GddISRLock,        **
**                        Os_GddISR2Lock, Os_GddOldSuspendOs                  **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_ReleaseSpinlock(), Os_StopAllLockMonitor(),      **
**                        Os_StopOsLockMonitor(), Os_IntRestore()             **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchReleaseSpinlock(SpinlockIdType SpinlockId)
{
  P2VAR(Tdd_Os_Spinlock, AUTOMATIC, OS_VAR) LpSpinlock;
  Os_SpinlockMethod LenLockMethod = LOCK_NOTHING;
  Os_OldLevel_T LddGlobalIE;
  Os_IntStatus_T is;

  #if(OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get curent Core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C3:D4.14 [Justified:Low] "SpinlockId have been checked before using" */
  LenLockMethod = Os_GaaSpinlock[SpinlockId].enSpinMethod;

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS(); 

  /* Take Spinlock into local variable */
  LpSpinlock = &Os_GaaSpinlock[SpinlockId];
  /* Update taskID into Spinlock structure */
  LpSpinlock->ddTaskId = OS_INVALID_VALUE;
  /* Update Spinlock id in Task structure with next Spinlock ID */
  /* polyspace +1 RTE: NIV  [Justified:Low] "variable is initialized and code is verified manually" */
  Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock = LpSpinlock->ddNextSpinIndex;

  /* Release the Spinlock */
  Os_ReleaseSpinlock(SpinlockId);

  switch (LenLockMethod)
  {
    /* Lock all Interrupt */
    case LOCK_ALL_INTERRUPTS:
      /* Check if DisableAllInterrupts() is not called */
      if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
      {
        if (Os_GddISRLock[OS_CORE_ID] == OS_ONE)
        {
          #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
          /* Process timing protection */
          Os_StopAllLockMonitor();
          #endif
          is = Os_GddOldSuspendAll[OS_CORE_ID];
          Os_GddISRLock[OS_CORE_ID] = OS_ZERO;
          Os_IntRestore(is);
        }
        else if (Os_GddISRLock[OS_CORE_ID] > OS_ZERO)
        {
          Os_GddISRLock[OS_CORE_ID]--;
        }
        else
        {
          /* Do nothing */
        }
      }
      break;
    /* Lock CAT2 Interrupt */
    #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
    case LOCK_CAT2_INTERRUPTS:
      /* Check if DisableAllInterrupts() is not called */
      if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
      {
        if ((Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
              && (Os_GddISR2Lock[OS_CORE_ID] == OS_ONE))
        {
          #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
          /* Process timing protection */
          Os_StopOsLockMonitor();
          #endif
          is = Os_GddOldSuspendOs[OS_CORE_ID];
          Os_GddISR2Lock[OS_CORE_ID] = OS_ZERO;
          Os_IntRestore(is);
        }
        else if (Os_GddISR2Lock[OS_CORE_ID] > OS_ZERO)
        {
          Os_GddISR2Lock[OS_CORE_ID]--;
        }
        else
        {
          /* Do nothing */
        }
      }
      break;
    #endif
    /* Lock RES_SCHEDULER */
    #if (OS_RES_SCHEDULER == STD_ON)
    case LOCK_WITH_RES_SCHEDULER:
      /* Do Nothing */
      break;
    #endif
    /* Lock NOTHING */
    case LOCK_NOTHING:
      /* Do Nothing */
      break;
    /* polyspace +1 RTE:UNR [No action planned:Low] "Default switch-case with no unlock methods of spinlock" */
    default:
      /* Do Nothing */
      break;
  } /* End of switch (LenLockMethod) */
  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

/*******************************************************************************
** Function Name        : Os_ArchTryToGetSpinlock                             **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to occupy spinlock          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : SpinlockId, Success                                 **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GaaSpinlock, Os_GddOldSuspendAll, Os_GaaTask,    **
**                        Os_GpLinkTask, Os_GblISRLock, Os_GddISRLock,        **
**                        Os_GddISR2Lock, Os_GddOldSuspendOs                  **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StartAllLockMonitor(), Os_StartOsLockMonitor(),  **
**                        Os_TryToGetSpinlock(), Os_StopAllLockMonitor(),     **
**                        Os_StopOsLockMonitor(), Os_IntRestore()             **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchTryToGetSpinlock(SpinlockIdType SpinlockId,
                       P2VAR(TryToGetSpinlockType, AUTOMATIC, OS_VAR) Success)
{
  P2VAR(Tdd_Os_Spinlock, AUTOMATIC, OS_VAR) LpSpinlock;
  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  boolean LblStatus;
  Os_SpinlockMethod LenLockMethod = LOCK_NOTHING;
  Os_OldLevel_T LddGlobalIE;
  Os_OldLevel_T is;

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get curent Core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();

  /* polyspace +1 RTE: NIV  [Justified:Low] "variable is initialized and code is verified manually" */
  LpTask = &Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];

  /* polyspace +1 MISRA-C3:D4.14 [Justified:Low] "SpinlockId have been checked before using" */
  LenLockMethod = Os_GaaSpinlock[SpinlockId].enSpinMethod;
  switch (LenLockMethod)
  {
    /* Lock all Interrupt */
    case LOCK_ALL_INTERRUPTS:
      /* Check if DisableAllInterrupts() is not called */
      if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
      {
        if (Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
        {
          #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
          /* Process timing protection */
          Os_StartAllLockMonitor();
          #endif
          is = (Os_OldLevel_T)Os_IntDisableAll();
          Os_GddISRLock[OS_CORE_ID] = OS_ONE;
          Os_GddOldSuspendAll[OS_CORE_ID] = is;
        }
        else if (Os_GddISRLock[OS_CORE_ID] < (Os_IsrLockType)OS_SUSPENDNESTLIMIT)
        {
          Os_GddISRLock[OS_CORE_ID]++;
        }
        else
        {
          /* Do nothing */
        }
      }
      break;
    /* Lock CAT2 Interrupt */
    #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
    case LOCK_CAT2_INTERRUPTS:
      /* Check if DisableAllInterrupts() is not called */
      if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
      {
        if ((Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
            && (Os_GddISR2Lock[OS_CORE_ID] == OS_ZERO))
        {
          #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
          /* Process timing protection */
          Os_StartOsLockMonitor();
          #endif
          is = (Os_OldLevel_T)Os_IntDisable();
          Os_GddISR2Lock[OS_CORE_ID] = OS_ONE;
          Os_GddOldSuspendOs[OS_CORE_ID] = is;
        }
        else if (Os_GddISR2Lock[OS_CORE_ID] < (Os_IsrLockType)OS_SUSPENDNESTLIMIT)
        {
          /* No need to restore the interrupt state here - they remain blocked
          * at the expected level. */
          Os_GddISR2Lock[OS_CORE_ID]++;
        }
        else
        {
          /* Do nothing */
        }
      }
      break;
    #endif
    /* Lock RES_SCHEDULER */
    #if (OS_RES_SCHEDULER == STD_ON)
    case LOCK_WITH_RES_SCHEDULER:
      break;
    #endif
    /* Lock NOTHING */
    case LOCK_NOTHING:
      /* Do Nothing */
      break;
    /* polyspace +1 RTE:UNR [No action planned:Low] "Default switch-case with no lock methods of spinlock" */
    default:
      /* Do Nothing */
      break;
  } /* End of switch (LenLockMethod) */

  /* Init status of the Spinlock  */
  /* polyspace +1 MISRA-C3:D4.14 [Justified:Low] "*Success have been checked before using" */
  *Success = TRYTOGETSPINLOCK_NOSUCCESS;

  /* Try to get The Spinlock */
  (void)Os_TryToGetSpinlock(SpinlockId, &LblStatus);

  /* Check if Spinlock is aquired */
  if (LblStatus == OS_TRUE)
  {
    /* Update status of the Spinlock  */
    *Success = TRYTOGETSPINLOCK_SUCCESS;
    /* Take Spinlock into local variable */
    LpSpinlock = &Os_GaaSpinlock[SpinlockId];
    /* polyspace +2 RTE:NIV [Not a defect:Unset] "variable is initialized and code is verified manually" */
    /* Update TaskID into Spinlock structure */
    LpSpinlock->ddTaskId = Os_GpLinkTask[OS_CORE_ID]->ddTaskID;
    /* Update ddNextSpinIndex with Index of the previously aquired Spinlock */
    LpSpinlock->ddNextSpinIndex = LpTask->ddSpinlock;
    /* Update Spinlock ID in Task structure */
    LpTask->ddSpinlock = SpinlockId;

    /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
    OS_RESTORE_INTERRUPTS(LddGlobalIE);
  } /* End of if (LblStatus == OS_TRUE) */
  else
  {
    switch (LenLockMethod)
    {
      /* Lock all Interrupt */
      case LOCK_ALL_INTERRUPTS:
        /* Check if DisableAllInterrupts() is not called */
        if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
        {
          if (Os_GddISRLock[OS_CORE_ID] == OS_ONE)
          {
            #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
            /* Process timing protection */
            Os_StopAllLockMonitor();
            #endif
            is = Os_GddOldSuspendAll[OS_CORE_ID];
            Os_GddISRLock[OS_CORE_ID] = OS_ZERO;
            Os_IntRestore(is);
          }
          else if (Os_GddISRLock[OS_CORE_ID] > OS_ZERO)
          {
            Os_GddISRLock[OS_CORE_ID]--;
          }
          else
          {
            /* Do nothing */
          }
        }
        break;
      /* Lock CAT2 Interrupt */
      #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO)
      case LOCK_CAT2_INTERRUPTS:
        /* Check if DisableAllInterrupts() is not called */
        if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
        {
          if ((Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
                && (Os_GddISR2Lock[OS_CORE_ID] == OS_ONE))
          {
            #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
            /* Process timing protection */
            Os_StopOsLockMonitor();
            #endif
            Os_GddISR2Lock[OS_CORE_ID] = OS_ZERO;
            Os_IntRestore(is);
          }
          else if (Os_GddISR2Lock[OS_CORE_ID] > OS_ZERO)
          {
            Os_GddISR2Lock[OS_CORE_ID]--;
          }
          else
          {
            /* Do nothing */
          }
        }
        break;
      #endif
      /* Lock RES_SCHEDULER */
      #if (OS_RES_SCHEDULER == STD_ON)
      case LOCK_WITH_RES_SCHEDULER:
        /* Do Nothing */
        break;
      #endif
      /* Lock NOTHING */
      case LOCK_NOTHING:
        /* Do Nothing */
        break;
      /* polyspace +1 RTE:UNR [No action planned:Low] "Default switch-case with no unlock methods of spinlock" */
      default:
        /* Do Nothing */
        break;
    } /* End of switch (LenLockMethod) */

    /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
    OS_RESTORE_INTERRUPTS(LddGlobalIE);
  }
}
#endif /* OS_SPINLOCK == STD_ON */

/*******************************************************************************
** Function Name        : Os_ArchEnableAllInterrupts                          **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to enable interrupts        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GblISRLock, Os_GddISRLock, Os_GddOldSuspendAll   **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StopAllLockMonitor()                             **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchEnableAllInterrupts(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  Os_OldLevel_T LddGlobalIE;
  Os_IntStatus_T is;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();

  /* Check if DisableAllInterrupts() is called */
  if (Os_GblISRLock[OS_CORE_ID] == OS_TRUE)
	{
	  #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
	  /* Process timing protection */
	  Os_StopAllLockMonitor();
	  #endif
	  is = Os_GddOldSuspendAll[OS_CORE_ID];
	  Os_GddISRLock[OS_CORE_ID] = OS_ZERO;
	  Os_GblISRLock[OS_CORE_ID] = OS_FALSE;
    Os_IntRestore(is);
  }
	/* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
	(void)OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

/*******************************************************************************
** Function Name        : Os_ArchDisableAllInterrupts                         **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to disable interrupts       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GblISRLock, Os_GddISRLock, Os_GddISR2Lock,       **
**                        Os_GddOldSuspendAll                                 **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StartAllLockMonitor()                            **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchDisableAllInterrupts(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  Os_OldLevel_T LddGlobalIE;
  Os_OldLevel_T is;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

	/* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
	LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();
	/* Check if DisableAll, SuspendAll and SuspendOs are not called */
	if ((Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
	   && (Os_GddISR2Lock[OS_CORE_ID] == OS_ZERO)
	   && (Os_GblISRLock[OS_CORE_ID] == OS_FALSE))
	{
	  #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
	  /* Process timing protection */
	  Os_StartAllLockMonitor();
	  #endif
    is = (Os_OldLevel_T)Os_IntDisableAll();
	  Os_GddISRLock[OS_CORE_ID] = OS_ONE;
	  Os_GblISRLock[OS_CORE_ID] = OS_TRUE;
	  Os_GddOldSuspendAll[OS_CORE_ID] = is;
	}
	/* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
	(void)OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

/*******************************************************************************
** Function Name        : Os_ArchResumeAllInterrupts                          **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to resume interrupts        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GblISRLock, Os_GddISRLock, Os_GddOldSuspendAll   **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StopAllLockMonitor()                             **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchResumeAllInterrupts(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  Os_OldLevel_T LddGlobalIE;
  Os_IntStatus_T is;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();

  /* Check if DisableAllInterrupts() is not called */
  if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
  {
    /* Check if SuspendAllInterrupts() is called */
    if (Os_GddISRLock[OS_CORE_ID] == OS_ONE)
    {
      #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
      /* Process timing protection */
      Os_StopAllLockMonitor();
      #endif
      is = Os_GddOldSuspendAll[OS_CORE_ID];
      Os_GddISRLock[OS_CORE_ID] = OS_ZERO;
      Os_IntRestore(is);
    }
    /* Check if SuspendAllInterrupts() is nested */
    else if (Os_GddISRLock[OS_CORE_ID] > 0)
    {
      Os_GddISRLock[OS_CORE_ID]--;
    }
    else
    {
      /* Do nothing */
    }
  }
  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

/*******************************************************************************
** Function Name        : Os_ArchSuspendAllInterrupts                         **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to suspend interrupts       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GblISRLock, Os_GddISRLock, Os_GddOldSuspendAll   **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StartAllLockMonitor()                            **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchSuspendAllInterrupts(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  Os_OldLevel_T LddGlobalIE;
  Os_OldLevel_T is;
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();

  /* Check if DisableAllInterrupts() is not called */
  if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
  {
    /* Check if SuspendAllInterrupts() is not called */
    if (Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
    {
      #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
      /* Process timing protection */
      Os_StartAllLockMonitor();
      #endif
      is = (Os_OldLevel_T)Os_IntDisableAll();
      Os_GddISRLock[OS_CORE_ID] = OS_ONE;
      Os_GddOldSuspendAll[OS_CORE_ID] = is;
    }
    else if (Os_GddISRLock[OS_CORE_ID] < (uint8)OS_SUSPENDNESTLIMIT)
    {
      Os_GddISRLock[OS_CORE_ID]++;
    }
    else
    {
      /* Do nothing */
    }
  } /* End of if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE) */
  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

/*******************************************************************************
** Function Name        : Os_ArchResumeOSInterrupts                           **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to resume CAT2 interrupts   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GblISRLock, Os_GddISRLock, Os_GddISR2Lock,       **
**                        Os_GddOldSuspendOs                                  **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StopOsLockMonitor(), Os_IntRestore()             **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchResumeOSInterrupts(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  Os_OldLevel_T LddGlobalIE;
  Os_IntStatus_T is;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();
  /* Check if DisableAllInterrupts() is not called */
  if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
  {
    /* Check if SuspendOS is called and SuspendAll is not called */
    if ((Os_GddISR2Lock[OS_CORE_ID] == OS_ONE)
        && (Os_GddISRLock[OS_CORE_ID] == OS_ZERO))
    {
      #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
      /* Process timing protection */
      Os_StopOsLockMonitor();
      #endif
      is = Os_GddOldSuspendOs[OS_CORE_ID];
      Os_GddISR2Lock[OS_CORE_ID] = OS_ZERO;
      Os_IntRestore(is);
    }
    /* Check if SuspendOSInterrupts() is nested */
    else if (Os_GddISR2Lock[OS_CORE_ID] > 0)
    {
      Os_GddISR2Lock[OS_CORE_ID]--;
    }
    else
    {
      /* Do nothing */
    }
  } /* End of if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE) */
  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

/*******************************************************************************
** Function Name        : Os_ArchSuspendOSInterrupts                          **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This function is called to suspend CAT2 interrupts  **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrancy                                         **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                        Os_GblISRLock, Os_GddISRLock, Os_GddISR2Lock,       **
**                        Os_GddOldSuspendOs                                  **
**                                                                            **
**                        Function(s) invoked :                               **
**                        Os_StartOsLockMonitor(), Os_IntDisable()            **
*******************************************************************************/
static inline FUNC(void, OS_CODE) Os_ArchSuspendOSInterrupts(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  Os_OldLevel_T LddGlobalIE;
  Os_OldLevel_T is;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  LddGlobalIE = OS_DISABLE_AND_SAVE_INTERRUPTS();

  /* Check if DisableAllInterrupts() is not called */
  if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE)
  {
    /* Check if SuspendAll and SuspendOS are not called */
    if ((Os_GddISRLock[OS_CORE_ID] == OS_ZERO)
        && (Os_GddISR2Lock[OS_CORE_ID] == OS_ZERO))
    {
      #if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
      /* Process timing protection */
      Os_StartOsLockMonitor();
      #endif
      is = (Os_OldLevel_T)Os_IntDisable();
      Os_GddISR2Lock[OS_CORE_ID] = OS_ONE;
      Os_GddOldSuspendOs[OS_CORE_ID] = is;
    }
    /* Check if SuspendOSInterrupts() is already called */
    else if (Os_GddISR2Lock[OS_CORE_ID] < (uint8)OS_SUSPENDNESTLIMIT)
    {
      Os_GddISR2Lock[OS_CORE_ID]++;
    }
    else
    {
      /* Do nothing */
    }
  } /* End of if (Os_GblISRLock[OS_CORE_ID] == OS_FALSE) */
  /* polyspace +1 MISRA-C:10.1 [Justified:Low] "This code is verified manually and has no impact" */
  OS_RESTORE_INTERRUPTS(LddGlobalIE);
}

#endif /* OS_ARCH_INTERRUPT_H_ */

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-end RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-end RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:D4.9 [Justified:Low] "Function like macro is used to improve performance" */
/* polyspace-end CERT-C:PRE00-C [Not a defect:Low] "Function like macro is used to improve performance" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:8.4 [Justified:Low] "Inline functions should be implemented in header file" */
/* polyspace-end MISRA-C3:8.11 [Justified:Low] "The generator generates exact size of initializers" */
/* polyspace-end MISRA-C3:9.5 [Justified:Low] "The generator generates exact size of initializers" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C:2.1 [Justified:Low] "Coexistence of assembly is needed for readability" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

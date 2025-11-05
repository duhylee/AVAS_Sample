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
**  SRC-MODULE: Os_Arch_Multicore.c                                           **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of Multicore specific functionality                 **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: yes                                          **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date           By            Description                         **
********************************************************************************
** 2.0.0     07-Mar-2025    HJKim         Jira    CP44-12057                  **
** 1.0.0     25-Aug-2023    JHLim         JIRA #CP44-2010                     **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C:1.1 [Justified:Low] "Macro definitions are needed for performance and file size" */
/* polyspace-begin MISRA-C:2.1 [Justified:Low] "Coexistence of assembly is needed for readability" */
/* polyspace-begin RTE: ABS_ADDR  [Justified:Low] "Absolute address is needed to access MCU register" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see MEMMAP003 of AUTOSAR" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/

#include "Os_Arch_Multicore.h"    /* Os Multi-core header file */
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os Ram header file */
#include "Os_Kernel.h"            /* Os Kernel header file */
#include "Os_MulticoreMessage.h"
#include "Os_Arch_Interrupt.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
/* Macro for power control key */
#define OS_SYS_PWR_CTL_KEY_OPEN      (0x05FA)
#define OS_SYS_PWR_CTL_KEY_CLOSE     (0xFA05)

/* Macro for CM status */
#define OS_SYS_CM_STATUS_OFF         (0u)
#define OS_SYS_CM_STATUS_RESET       (1u)
#define OS_SYS_CM_STATUS_RETAINED    (2u)
#define OS_SYS_CM_STATUS_ENABLED     (3u)

/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/*  Start address of the Cortex-M7_1 application */
#ifndef OS_CORTEX_M7_1_APPL_ADDR
/* This symbol is defined in the linker script */
/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin MISRA-C3:8.5 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin MISRA-C3:8.6 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "below symbol is from MCU supplier." */
extern char *  __cm7_1_vector_base_linker_symbol;
#define OS_CORTEX_M7_1_APPL_ADDR      ((uint32) &__cm7_1_vector_base_linker_symbol)
/* polyspace-end MISRA-C3:21.2 */
/* polyspace-end MISRA-C3:8.5 */
/* polyspace-end MISRA-C3:8.6 */
/* polyspace-end CERT-C:DCL37-C */
#endif

#if (OS_CORE_COUNT >= OS_THREE)
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/*  Start address of the Cortex-M7_1 application */
#ifndef OS_CORTEX_M7_2_APPL_ADDR
/* This symbol is defined in the linker script */
/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin MISRA-C3:8.5 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin MISRA-C3:8.6 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "below symbol is from MCU supplier." */
extern char *  __cm7_2_vector_base_linker_symbol;
#define OS_CORTEX_M7_2_APPL_ADDR      ((uint32) &__cm7_2_vector_base_linker_symbol)
/* polyspace-end MISRA-C3:21.2 */
/* polyspace-end MISRA-C3:8.5 */
/* polyspace-end MISRA-C3:8.6 */
/* polyspace-end CERT-C:DCL37-C */
#endif

#if (OS_CORE_COUNT >= OS_FOUR)
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/*  Start address of the Cortex-M7_1 application */
#ifndef OS_CORTEX_M7_3_APPL_ADDR
/* This symbol is defined in the linker script */
/* polyspace-begin MISRA-C3:21.2 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin MISRA-C3:8.5 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin MISRA-C3:8.6 [Justified:Low] "below symbol is from MCU supplier." */
/* polyspace-begin CERT-C:DCL37-C [Justified:Low] "below symbol is from MCU supplier." */
extern char *  __cm7_3_vector_base_linker_symbol;
#define OS_CORTEX_M7_3_APPL_ADDR      ((uint32) &__cm7_3_vector_base_linker_symbol)
/* polyspace-end MISRA-C3:21.2 */
/* polyspace-end MISRA-C3:8.5 */
/* polyspace-end MISRA-C3:8.6 */
/* polyspace-end CERT-C:DCL37-C */
#endif
#endif /* OS_CORE_COUNT >= OS_THREE */
#endif /* OS_CORE_COUNT >= OS_TWO */
#endif /* End of if (OS_MULTICORE == STD_ON) */
/* polyspace-end MISRA-C3:11.4 */
/* polyspace-end ISO-17961:intptrconv */


/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if (OS_MULTICORE == STD_ON)
/* Get lock */
static FUNC(void, OS_CODE) Os_ReleaseLock(SpinlockIdType SpinlockId)__attribute__((noinline));
/* Release lock */
static FUNC(uint32, OS_CODE) Os_GetLock(SpinlockIdType SpinlockId)__attribute__((noinline));
#endif

#if (OS_MULTICORE == STD_ON)
static Std_ReturnType OS_IPC_Sema_Set(const uint32 gateIndex);
static void OS_IPC_Sema_Clear(const uint32 gateIndex);
#endif /* End of if (OS_MULTICORE == STD_ON) */
/*******************************************************************************
** Function Name        : Os_StartCore                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This Function is used for start another core        **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : CoreID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_StartCore(CoreIdType CoreID)
{
  OS_CPUSS_CM7_1_PWR_CTL_type tPwrCtl;

  if (CoreID == OS_ONE)
  {
    if (OS_CPUSS_CM7_1_PWR_CTL.B.PWR_MODE == OS_SYS_CM_STATUS_ENABLED)
    {
      /* Already Power-Up on this core. Reset Core is needed */
      tPwrCtl.B.VECTKEYSTAT = OS_SYS_PWR_CTL_KEY_OPEN;
      tPwrCtl.B.PWR_MODE = OS_SYS_CM_STATUS_RESET;
      OS_CPUSS_CM7_1_PWR_CTL.U = tPwrCtl.U;
    }
    /* Adjust the vector address */
    OS_CPUSS_CM7_1_VECTOR_TABLE_BASE.U = OS_CORTEX_M7_1_APPL_ADDR;
    /* Enable the Power Control Key */
    tPwrCtl.B.VECTKEYSTAT = OS_SYS_PWR_CTL_KEY_OPEN;
    tPwrCtl.B.PWR_MODE = OS_SYS_CM_STATUS_ENABLED;
    OS_CPUSS_CM7_1_PWR_CTL.U = tPwrCtl.U;

    OS_CPUSS_CM7_1_CTL.B.CPU_WAIT = 0u;
  }
  #if (OS_CORE_COUNT >= OS_THREE)
  else if (CoreID == OS_TWO)
  {
    if (OS_CPUSS_CM7_2_PWR_CTL.B.PWR_MODE == OS_SYS_CM_STATUS_ENABLED)
    {
      /* Already Power-Up on this core. Reset Core is needed */
      tPwrCtl.B.VECTKEYSTAT = OS_SYS_PWR_CTL_KEY_OPEN;
      tPwrCtl.B.PWR_MODE = OS_SYS_CM_STATUS_RESET;
      OS_CPUSS_CM7_2_PWR_CTL.U = tPwrCtl.U;
    }
    /* Adjust the vector address */
    OS_CPUSS_CM7_2_VECTOR_TABLE_BASE.U = OS_CORTEX_M7_2_APPL_ADDR;
    /* Enable the Power Control Key */
    tPwrCtl.B.VECTKEYSTAT = OS_SYS_PWR_CTL_KEY_OPEN;
    tPwrCtl.B.PWR_MODE = OS_SYS_CM_STATUS_ENABLED;
    OS_CPUSS_CM7_2_PWR_CTL.U = tPwrCtl.U;

    OS_CPUSS_CM7_2_CTL.B.CPU_WAIT = 0u;
  }
  #if (OS_CORE_COUNT >= OS_FOUR)
  else if (CoreID == OS_THREE)
  {
    if (OS_CPUSS_CM7_3_PWR_CTL.B.PWR_MODE == OS_SYS_CM_STATUS_ENABLED)
    {
      /* Already Power-Up on this core. Reset Core is needed */
      tPwrCtl.B.VECTKEYSTAT = OS_SYS_PWR_CTL_KEY_OPEN;
      tPwrCtl.B.PWR_MODE = OS_SYS_CM_STATUS_RESET;
      OS_CPUSS_CM7_3_PWR_CTL.U = tPwrCtl.U;
    }   
    /* Adjust the vector address */
    OS_CPUSS_CM7_3_VECTOR_TABLE_BASE.U = OS_CORTEX_M7_3_APPL_ADDR;

    /* Enable the Power Control Key */
    tPwrCtl.B.VECTKEYSTAT = OS_SYS_PWR_CTL_KEY_OPEN;
    tPwrCtl.B.PWR_MODE = OS_SYS_CM_STATUS_ENABLED;
    OS_CPUSS_CM7_3_PWR_CTL.U = tPwrCtl.U;

    OS_CPUSS_CM7_3_CTL.B.CPU_WAIT = 0u;
  }
  #endif /* OS_CORE_COUNT >= OS_TWO */
  #endif /* OS_CORE_COUNT >= OS_THREE */
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else {
    /* Do nothing. Invalid core ID*/
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
} /* End of Os_StartCore(CoreIdType CoreID) */
#endif /* End of if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_TryToGetSpinlock                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The Os_TryToGetSpinlock indicates if the spinlock   **
**                        has been occupied or not.                           **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : Success                                             **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetLock()                                        **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_TryToGetSpinlock(SpinlockIdType SpinlockId,
                                                              boolean* Success)
{
  volatile uint32 LddRet;
  /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "configured memory access index" */
  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "below conversion does not affet operation" */

  LddRet = Os_GetLock(SpinlockId);

  if (LddRet == OS_ONE)
  {
    *Success = OS_FALSE;
  }
  else
  {
    *Success = OS_TRUE;
  }
  /* polyspace-end MISRA-C3:11.5 */
  /* polyspace-end CERT-C:EXP36-C */
}
#endif /* if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_GetSpinlock                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to get the spinlock         **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : SpinlockId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetLock()                                        **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
/* polyspace +1 CODE-METRICS:CALLING [Not a defect:Low] "Function is used to occupy OsSpinklock" */
FUNC(void, OS_CODE) Os_GetSpinlock(SpinlockIdType SpinlockId)
{
  /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "configured memory access index" */
  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "below conversion does not affet operation" */
  /* polyspace-begin MISRA-C3:D4.14 [Justified:Low] "configured memory access index" */

  volatile uint32 LddRet;
  /* polyspace-begin CERT-C:EXP36-C [Justified:Low] "configured memory access index" */
  /* polyspace-begin MISRA-C3:11.5 [Justified:Low] "below conversion does not affet operation" */

  do
  {
    LddRet = Os_GetLock(SpinlockId);
  }
  while (LddRet == OS_ONE);
  /* polyspace-end MISRA-C3:11.5 */
  /* polyspace-end MISRA-C3:D4.14 */
  /* polyspace-end CERT-C:EXP36-C */
}
#endif /* if (OS_MULTICORE == STD_ON) */
/*******************************************************************************
** Function Name        : Os_ReleaseSpinlock                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to release the spinlock     **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : SpinlockId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ReleaseLock()                                    **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
/* polyspace +1 CODE-METRICS:CALLING [Justified:Low] "Function is used to release OsSpinklock" */
FUNC(void, OS_CODE) Os_ReleaseSpinlock(SpinlockIdType SpinlockId)
{
  Os_ReleaseLock(SpinlockId);
}

#endif /* if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_GetLock                                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to get lock                 **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : SpinlockId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : UINT32    (OS_ZERO if OK, OS_ONE if NG)             **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        OS_IPC_Sema_Set()                                   **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
static FUNC(uint32, OS_CODE) Os_GetLock(SpinlockIdType SpinlockId)
{
  Std_ReturnType LddStatusReturn;

  LddStatusReturn = OS_IPC_Sema_Set(SpinlockId);

  return LddStatusReturn;
}
#endif

/*******************************************************************************
** Function Name        : Os_ReleaseLock                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to get lock                 **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : SpinlockId                                          **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        OS_IPC_Sema_Clear()                                 **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
static FUNC(void, OS_CODE) Os_ReleaseLock(SpinlockIdType SpinlockId)
{
  OS_IPC_Sema_Clear(SpinlockId);
}
#endif

/*******************************************************************************
** Function Name        : Os_InterCoreInterruptHandler                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function handles the interrupt on other cores  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask, Os_GblInterCoreInt                 **
**                        Os_GaaStaticTask, Os_GpLinkTask                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ReceiveMessage(), Os_RunTask(),                  **
**                        Os_SetTaskStackPointer(),                           **
**                        Os_IsrEntryHook(), Os_IsrExitHook()                 **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_InterCoreInterruptHandler(void)
{
  CoreIDType OS_CORE_ID;

  OS_DISABLEINTERRUPTS();
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if (OS_PROFILING_HOOK == STD_ON)
  Os_IsrEntryHook(OS_CORE_ID, INVALID_ISR);
  #endif
  /* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  /* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  /* polyspace-begin MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  Os_GblInterCoreInt[OS_CORE_ID] = OS_TRUE;
  Os_ReceiveMessage(OS_CORE_ID);
  Os_GblInterCoreInt[OS_CORE_ID] = OS_FALSE;
  /* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  /* polyspace-end CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  /* polyspace-end MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */

  /* Check if any new Task is activated by another core */
  /* polyspace-begin RTE: NIV  [Justified:Low] "variable is initialized and code is verified manually" */
  /* polyspace-begin RTE: IDP  [Justified:Low] "configured memory access index" */
  if (Os_GpStaticTask[OS_CORE_ID] != &(Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID]))
  /* polyspace-end RTE: NIV  [Justified:Low] "variable is initialized and code is verified manually" */
  /* polyspace-end RTE: IDP  [Justified:Low] "configured memory access index" */
  {
    /* New task ready to be dispatched */
    OS_SAVECONTEXT();
  }

  #if (OS_PROFILING_HOOK == STD_ON)
  Os_IsrExitHook(OS_CORE_ID, INVALID_ISR);
  #endif
  OS_ENABLEINTERRUPTS();
} /* End of InterCoreInterruptHandler(void) */
#endif /* if (OS_MULTICORE == STD_ON) */

#if (OS_MULTICORE == STD_ON)
ISR(OsIsr_IC_ISR_0)
{
  Os_InterCoreInterruptHandler();
}

ISR(OsIsr_IC_ISR_1)
{
  Os_InterCoreInterruptHandler();
}

#if (OS_CORE_COUNT >= OS_THREE)
ISR(OsIsr_IC_ISR_2)
{
  Os_InterCoreInterruptHandler();
}
#if (OS_CORE_COUNT >= OS_FOUR)
ISR(OsIsr_IC_ISR_3) 
{
  Os_InterCoreInterruptHandler();
}
#endif /* FOUR */
#endif /* THREE */
#endif /* if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_NotifyCore                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : NA                                                  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     : NA                         **
**                                                                            **
**                        Function(s) invoked    : NA                         **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_NotifyCore(uint32 Core)
{
  if(Core == 0)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_0_IPC_INDEX].INTR_MASK.B.NOTIFY = 1u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_0_IPC_INDEX].INTR_MASK.U;
  }
  else if(Core == 1)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_1_IPC_INDEX].INTR_MASK.B.NOTIFY = 1u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_1_IPC_INDEX].INTR_MASK.U;
  }
  #if (OS_CORE_COUNT >= OS_THREE)
  else if(Core == 2)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_2_IPC_INDEX].INTR_MASK.B.NOTIFY = 1u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_2_IPC_INDEX].INTR_MASK.U;
  }
  #if (OS_CORE_COUNT >= OS_FOUR)
  else if(Core == 3)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_3_IPC_INDEX].INTR_MASK.B.NOTIFY = 1u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_3_IPC_INDEX].INTR_MASK.U;
  }
  #endif /* FOUR */
  #endif /* THREE */
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /* do_nothing */
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
}
#endif /* if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : Os_AckNotifyCore                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : NA                                                  **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     : NA                         **
**                                                                            **
**                        Function(s) invoked    : NA                         **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
FUNC(void, OS_CODE) Os_AckNotifyCore(uint32 Core)
{
  if(Core == OS_ZERO)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_0_IPC_INDEX].INTR_MASK.B.NOTIFY = 0u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_0_IPC_INDEX].INTR_MASK.U;
  }
  else if (Core == OS_ONE)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_1_IPC_INDEX].INTR_MASK.B.NOTIFY = 0u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_1_IPC_INDEX].INTR_MASK.U;
  }
  #if (OS_CORE_COUNT >= OS_THREE)
  else if(Core == 2)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_2_IPC_INDEX].INTR_MASK.B.NOTIFY = 0u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_2_IPC_INDEX].INTR_MASK.U;
  }
  #if (OS_CORE_COUNT >= OS_FOUR)
  else if(Core == 3)
  {
    OS_IPC_REG.INTR_STRUCT[OS_IC_3_IPC_INDEX].INTR_MASK.B.NOTIFY = 0u;
    (void)OS_IPC_REG.INTR_STRUCT[OS_IC_3_IPC_INDEX].INTR_MASK.U;
  }
  #endif /* FOUR */
  #endif /* THREE */
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else
  {
    /* do_nothing */
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  /* polyspace +1 MISRA-C3:11.4 [Justified:Medium] "Conversion is needed for implementation" */
  *(volatile uint32 *)OS_ARM_M_IRQ_CLEAR_PENDING_START = (uint32)OS_CLEARPENDING_VALUE;   
}
#endif /* if (OS_MULTICORE == STD_ON) */


/*******************************************************************************
** Function Name        : OS_IPC_Sema_Set                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Attempt to lock a selected gate and return the      **
**                        status of the operation. This function attempts     **
**                        to lock a selected gate and checks if the operations**
**                        was successful.                                     **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulSpinlocks                                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        OS_IPC_Drv_LockAcquire(), OS_IPC_Drv_LockRelease()  **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
static Std_ReturnType OS_IPC_Sema_Set(const uint32 gateIndex)
{
  Std_ReturnType LddStatusReturn = E_OK;

  /* Check to make sure the IPC channel is released
     If so, check if specific channel can be locked. */
  if(E_OK == OS_IPC_Drv_LockAcquire(os_semaIpcStruct))
  {
    /* polyspace-begin MISRA-C3:D4.14 [Justified:Low] ""Already verified value"" */
    if(Os_GulSpinlocks[gateIndex] == 0u)
    {
      Os_GulSpinlocks[gateIndex] |= 1u;
      __DSB();
      __ISB();
      LddStatusReturn = E_OK;
    }
    else
    {
      /* CY_IPC_SEMA_NOT_ACQUIRED */
      LddStatusReturn = E_NOT_OK;
    }
    /* polyspace-end MISRA-C3:D4.14 */
    /* Release, but do not trigger a release event */
    (void)OS_IPC_Drv_LockRelease(os_semaIpcStruct, OS_IPC_NO_NOTIFICATION);
  }
  else
  {
    LddStatusReturn = E_NOT_OK;
  }
  return LddStatusReturn;
}
#endif  /* if (OS_MULTICORE == STD_ON) */

/*******************************************************************************
** Function Name        : OS_IPC_Sema_Clear                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Unlock a selected gate.                             **
**                        This function is used to unlock a selected gate.    **
**                        This operation is possible only if the selected     **
**                        gate has been locked by the same processor that     **
**                        tries to unlock                                     **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Void                                                **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulSpinlocks                                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_MULTICORE == STD_ON)
static void OS_IPC_Sema_Clear(const uint32 gateIndex)
{
  /* polyspace-begin MISRA-C3:D4.14 [Justified:Low] ""Already verified value"" */
  Os_GulSpinlocks[gateIndex] = 0u;
  /* polyspace-end MISRA-C3:D4.14 */
}
#endif /* if (OS_MULTICORE == STD_ON) */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/* polyspace-end MISRA-C:1.1 [Justified:Low] "Macro definitions are needed for performance and file size" */
/* polyspace-end MISRA-C:2.1 [Justified:Low] "Coexistence of assembly is needed for readability" */
/* polyspace-end RTE: ABS_ADDR  [Justified:Low] "Absolute address is needed to access MCU register" */
/* polyspace-end MISRA-C3:20.1 */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

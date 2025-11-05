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
**  SRC-MODULE: Os_Arch_Interrupt.c                                           **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of interrupt specific functionality                 **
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
** 1.0.1     16-Feb-2024    HGKim        Jira    CP44-4415                    **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:NIP [Justified:Low] "Initialized at other location" */
/* polyspace-begin RTE:NIV [Justified:Low] "Variable initialized at other location" */
/* polyspace-begin RTE:SHF [Justified:Low] "Calculated access to outside bounds" */
/* polyspace-begin RTE:ABS_ADDR [Justified:Low] "MCU register access" */
/* polyspace-begin RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:D4.1 [Justified:Low] "Run-time failures are justified" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:11.1 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array" */
/* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Operators on pointer is used for better performance" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_Arch_Interrupt.h"
#include "Os_Arch_Multicore.h"
#include "Os_Arch_Context.h"
#include "Os_Ram.h"
#include "Os_Error.h"
#include "Os_Interrupt.h"         /* Os Interrupt header file */
#if (OS_RES_INT_SHARE == STD_ON)
#include "Os_Resource.h"
#endif
#if(OS_STACK_MONITORING == STD_ON)
#include "Os_Stack.h"
#endif
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"
#endif
#if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_MEMBLK_CNT != OS_ZERO))
#include "Os_Arch_MemPro.h"
#endif

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_API_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Os_NonTrustedIsrTerminate                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called when non-trusted Isr        **
**                        terminated with Os_ReturnNTISRKernelStack()         **
**                        Switch to supervisor mode                           **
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
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if ((OS_TRUSTED_START_INDX != OS_ZERO) && (OS_MEMORY_PROTECTION == STD_ON))
static FUNC(void, OS_CODE) Os_NonTrustedIsrTerminate(void)
{
  OS_SYSCALL_RETURNNTISRKERNELSTACK();
}
#endif /* (OS_TRUSTED_START_INDX != OS_ZERO) */
#define OS_API_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
** Function Name        : Os_LoadTISRContext                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to switch context for         **
**                        ISR CAT2 belong to trusted applications             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulOldKernelSP, LpNewISR                            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : NA                                                  **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulOsAppSP, Os_GulUserSP,                        **
**                        Os_GulKernelSP                                      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetMSP(),                                        **
**                        Os_SetMSP(),                                        **
**                        OS_ENABLEINTERRUPTS(), OS_DISABLEINTERRUPTS(),      **
**                        Os_SetMSP()                                         **
*******************************************************************************/
/* polyspace +1 MISRA-C3:D1.1 [Justified:Low] "This is to prevent conversion inline function." */
#pragma ghs startnoinline
static FUNC(void, OS_CODE) Os_LoadTISRContext(uint32 LulOldKernelSP, \
                                   P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewISR)
{
  volatile uint32 LulISRSP;
  volatile P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpISR = LpNewISR;

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if (OS_APPLICATION == STD_ON)
  LulISRSP = (uint32)Os_GulOsAppSP[LpISR->ddAppId];
  #else
  LulISRSP = (uint32)Os_GulUserSP[OS_CORE_ID];
  #endif
  
  /*polyspace +1 CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
  LpISR->pContext->pPowerOnSP = (Os_StackType *)LulISRSP;
  LpISR->pContext->ulSP = LulISRSP;

  /* Save OS stack (used by OS) */
  Os_GulKernelSP[OS_CORE_ID] = (uint32)Os_GetMSP();

  /* MSP Setting */
  __ISB();
  __DSB();
  Os_SetMSP(LulISRSP);

  OS_ENABLEINTERRUPTS();
  /** 5. Run CAT2 ISR */
  LpISR->pFuncEntry();
  OS_DISABLEINTERRUPTS();

  /* MSP Setting */
  __ISB();
  __DSB();
  Os_SetMSP(Os_GulKernelSP[OS_CORE_ID]);

  Os_GulKernelSP[OS_CORE_ID] = LulOldKernelSP;
}
/* polyspace +1 MISRA-C3:D1.1 [Justified:Low] "This is to prevent conversion inline function." */
#pragma ghs endnoinline
/*******************************************************************************
** Function Name        : Os_LoadNTISRContext                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to switch context for         **
**                        ISR CAT2 belong to non-trusted applications         **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulOldKernelSP, LulCurrentPSP, LpNewISR             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : NA                                                  **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GulOsAppSP, Os_GulSaveSp_NTISR,                  **
**                        Os_GulKernelSP                                      **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_HandleMemoryBlock(),                             **
**                        Os_GetMSP(), OS_ENABLEINTERRUPTS(),                 **
**                        Os_LoadCurrentContext_NTISR(),                      **
**                        OS_ENABLECURRENTCAT2ISR(),                          **
**                        OS_DISABLEINTERRUPTS(), Os_SetPSP(),                **
**                        OS_DISABLECURRENTCAT2ISR()                          **
*******************************************************************************/
/* Check if Application is non-trusted */
#if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_TRUSTED_START_INDX != OS_ZERO))
/* polyspace +1 MISRA-C3:D1.1 [Justified:Low] "This is to prevent conversion inline function." */
#pragma ghs startnoinline
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified"*/
static FUNC(void, OS_CODE) Os_LoadNTISRContext(uint32 LulOldKernelSP, const uint32 LulCurrentPSP, \
                                     P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewISR)
{
  volatile uint32 LulISRSP;
  volatile TaskType LulCurrentIsrId;
  volatile uint32 LblTrusted;
  volatile uint32 LulPRIV;
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpISR = LpNewISR;

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);
  
  /* Save current PSP to avoid the optimization */
  #if (OS_APPLICATION == STD_ON)
  LulISRSP = (uint32)Os_GulOsAppSP[LpISR->ddAppId];
  #endif
  /* Init ISR context */
  /* polyspace +1 CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
  LpISR->pContext->pPowerOnSP = (Os_StackType *)LulISRSP;
  LpISR->pContext->ulEXC_RETURN = 0xFFFFFFFDu;
  LpISR->pContext->ulPSR = OS_TASK_INIT_PSR;
  /* polyspace +1 MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */  
  LpISR->pContext->ulLR = (uint32)Os_NonTrustedIsrTerminate;
  LpISR->pContext->ulPC = (uint32)LpISR->pFuncEntry;
  LpISR->pContext->ulSP = LulISRSP;

  #if ((OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_MEMBLK_CNT != OS_ZERO))
  /* Invoke function Os_HandleMemoryBlock */
  Os_HandleMemoryBlock(LpISR);
  #endif
  /* CTRL.nPRIV = 1 which means Thread mode has unprivileged access */
  LblTrusted = __MRS(__CONTROL);
  LulPRIV = LblTrusted & 0x00000001u;
  LblTrusted |= 0x00000001u;
  __MSR(__CONTROL, LblTrusted);

  /* Get current ISR Id */
  LulCurrentIsrId = LpISR->ddTaskId;

  /* Save OS stack (used by OS) */
  Os_GulSaveSp_NTISR[OS_CORE_ID] = (uint32)Os_GetMSP();

  OS_ENABLEINTERRUPTS();
  /** 5. Run CAT2 ISR */
  /* Disable current ISR temporarily to switch context of ISR in unprivileged mode with PSP */
  /* polyspace +1 MISRA-C3:2.2 [Justified:Low] "It is depended on configuration. Empty function for being referenced by service Os_CAT2ISRHandler" */
  OS_DISABLECURRENTCAT2ISR(LulCurrentIsrId);
  /* Load currrent context ISR */
  Os_LoadCurrentContext_NTISR(LpISR->pContext);
  /* Enbale current ISR */
  /* polyspace +1 MISRA-C3:2.2 [Justified:Low] "It is depended on configuration. Empty function for being referenced by service Os_CAT2ISRHandler" */
  OS_ENABLECURRENTCAT2ISR(LulCurrentIsrId);

  OS_DISABLEINTERRUPTS();

  Os_SetPSP(LulCurrentPSP);
  Os_GulKernelSP[OS_CORE_ID] = LulOldKernelSP;
  /* Reutern privileged mode */
  /* CTRL.nPRIV = 0 which means Thread mode has privileged access */
  LblTrusted = __MRS(__CONTROL);
  LblTrusted = LblTrusted & 0xFFFFFFFEu;
  /* polyspace +2 CERT-C:EXP30-C [Justified:Low] "This code is verified manually and has no impact" */
  /* polyspace +1 MISRA-C3:13.2 [Justified:Low] "This code is verified manually and has no impact" */
  LblTrusted |= LulPRIV & 0x00000001u;
  __MSR(__CONTROL, LblTrusted);
}
/* polyspace +1 MISRA-C3:D1.1 [Justified:Low] "This is to prevent conversion inline function." */
#pragma ghs endnoinline
#endif /*(OS_MEMORY_PROTECTION == STD_ON)*/
/*******************************************************************************
** Function Name        : Os_CAT2ISRHandler                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to handle Category2 interrupt **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulIsrIdx, LulNestOnEntry                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : 1 - context-switch is necessary,                    **
**                        0 - context-switch is not necessary                 **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask, Os_GpStaticTask,                  **
**                        Os_GpLinkTask, Os_GucNestingCAT2ISR,                **
**                        Os_GusCallevelCheck, Os_GddISR2Lock,                **
**                        Os_GddISRLock, Os_GblISRLock                        **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        ISR_OsIsrxx (CAT2 interrupt service routine)        **
**                        Os_CheckStack(), Os_ReleaseResourceService(),       **
**                        Os_LogTraceInfo(), Os_ITEntryForCPULoad(),          **
**                        OS_ENABLECURRENTCAT2ISR(),                          **
*******************************************************************************/
/* #if (OS_CAT2_ISR_COUNT != OS_PRE_ZERO) */
/* polyspace +4 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +3 CODE-METRIC:FXLN [Justified:Low] "The display of specific values of the number of Executable Lines is justified" */
/* polyspace +2 CODE-METRICS:PATH [Justified:Low] "The display of specific values of the number of paths is justified" */
/* polyspace +1 CODE-METRICS:CALLS [Justified:Low] */
FUNC(uint8, OS_CODE) Os_CAT2ISRHandler(uint32 LulIsrIdx, uint32 LulNestOnEntry)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewISR;
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewTaskISR;
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpPrevTaskISR;
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpNewList;

  uint32 LulOldKernelSP;
  uint8 LucIsrReturn = OS_ZERO;
  uint16 LusCallevelCat2Isr = (uint16)OS_CONTEXT_CAT2ISR;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  #if (OS_RES_INT_SHARE == STD_ON)
  Os_OldLevel_T defaultPriority;
  #endif
  /* NTISR HW Counter Handling*/
  #if (((OS_TRUSTED_START_INDX != OS_ZERO) && (OS_MEMORY_PROTECTION == STD_ON)) \
        && (OS_ISR_COUNT != OS_PRE_ZERO))
  uint32 LulCounterIsrId;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);
  
  /** 1. Save Preempted Task */
  LpPrevTaskISR = Os_GpStaticTask[OS_CORE_ID];

  #if (OS_STACK_MONITORING == STD_ON)
  /* Call function to check if stack has overflowed */
  if(LulNestOnEntry == OS_ZERO)
  {
    Os_CheckStack(LpPrevTaskISR);
  }
  #endif

  LpNewISR = &Os_GaaStaticTask[LulIsrIdx];

  #if (OS_ISR_TP_TF == STD_ON)
  if((LpNewISR->pStaticTimProtection != NULL_PTR) && 
     (LpNewISR->pStaticTimProtection->ddTimeFrame != OS_ZERO))
  {
    /* Start Time frame*/
    Os_StartTimeFrame(LpNewISR);
  }
  #endif

  #if ((OS_ISR_TP_EB == STD_ON) || (OS_TASK_TP_EB == STD_ON))
  /* Call a function to Pause Execution budget */
  Os_PauseTimingProtection();

  /* Start execution budget monitoring*/
  if (LpNewISR->pStaticTimProtection != NULL_PTR)
  {
    TickType LddRequestedTime;

    LddRequestedTime = LpNewISR->pStaticTimProtection->ddExecutionBudget;
    if (LddRequestedTime != OS_ZERO)
    {
      Os_StartMonitor(LddRequestedTime, OS_EXEC_BUDGET,
          LpNewISR->pStaticTimProtection->ucTaskExeBudgetIndex);
    }
  } /* End (LpCurrentTask->pStaticTimProtection != NULL_PTR) */
  #endif

  /** 2. Insert new ISR into Ready Queue */
  LpNewList = LpNewISR->pLinkTask;
  LpNewList->pLinkList = Os_GpLinkTask[OS_CORE_ID];
  Os_GpLinkTask[OS_CORE_ID] = LpNewList;

  /** 3. Update Os_GpStaticTask and it's state */
  Os_GpStaticTask[OS_CORE_ID] = LpNewISR;
  Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = RUNNING;

  /* Update the currently running Application */
  #if(OS_APPLICATION == STD_ON)
  Os_GddAppId[OS_CORE_ID] = LpNewISR->ddAppId;
  #endif

  /* Increment the cat2 nesting count */
  Os_GucNestingCAT2ISR[OS_CORE_ID]++;
  if(Os_GucNestingCAT2ISR[OS_CORE_ID] == OS_ONE)
  {
    Os_GusCallevelCheck[OS_CORE_ID] |= LusCallevelCat2Isr;
  }

  #if (OS_PROFILING_HOOK == STD_ON)
  Os_GucInKernel[OS_CORE_ID]++;
  Os_IsrEntryHook(OS_CORE_ID, LpNewISR->ddTaskId);
  Os_GucInKernel[OS_CORE_ID]--;
  #endif

  /** 4. Change to user stack */
  LulOldKernelSP = Os_GulKernelSP[OS_CORE_ID];

  if ((LpPrevTaskISR->usType == OS_TASK_BASIC) ||
      (LpPrevTaskISR->usType == OS_ISR2))
  {
    /* polyspace-begin MISRA-C3:11.6 [Justified:Medium] "To save address data" */
    #if (OS_APPLICATION == STD_ON)
    if (LpPrevTaskISR->ddTaskId != OS_CORE_ID)
    {
      Os_GulOsAppSP[LpPrevTaskISR->ddAppId] = (uint32)Os_GetStackPointer(LpPrevTaskISR) - OS_CONTEXT_SIZE;
    }
    else
    #endif
    {
      Os_GulUserSP[OS_CORE_ID] = (uint32)Os_GetStackPointer(LpPrevTaskISR) - OS_CONTEXT_SIZE;
    }
    /* polyspace-end MISRA-C3:11.6 */
  }
  /* Check if Application is non-trusted */
  #if ((OS_TRUSTED_START_INDX != OS_ZERO) && (OS_MEMORY_PROTECTION == STD_ON))
  #if (OS_ISR_COUNT != OS_PRE_ZERO)
  #if (OS_MULTICORE == STD_ON)
  LulCounterIsrId = OS_COUNTER_ISRID[OS_CORE_ID];
  #else
  LulCounterIsrId = OS_COUNTER_ISRID;
  #endif
  #endif
  if((LpNewISR->ddAppId < (ApplicationType)Os_Trusted_Start_Indx)
  #if (OS_ISR_COUNT != OS_PRE_ZERO)
      && (LpNewISR->ddTaskId != LulCounterIsrId)
  #endif
    )
  {
    volatile uint32 LulCurrentPSP;
    LulCurrentPSP = (uint32)Os_GetPSP();
    /* Run Isr context belong to non-trusted applicaiton thread mode has unprivileged access */
    Os_LoadNTISRContext(LulOldKernelSP, LulCurrentPSP, LpNewISR);
  }
  else
  #endif
  {
    /* Run Isr context belong to non-trusted applicaiton thread mode has privileged access */
    Os_LoadTISRContext(LulOldKernelSP, LpNewISR);
  }

  #if (OS_PROFILING_HOOK == STD_ON)
  Os_GucInKernel[OS_CORE_ID]++;
  Os_IsrExitHook(OS_CORE_ID, LpNewISR->ddTaskId);
  Os_GucInKernel[OS_CORE_ID]--;
  #endif

  /* Decrement the cat2 nesting count */
  Os_GucNestingCAT2ISR[OS_CORE_ID]--;
  if(Os_GucNestingCAT2ISR[OS_CORE_ID] == OS_ZERO)
  {
    LusCallevelCat2Isr = ~LusCallevelCat2Isr;
    Os_GusCallevelCheck[OS_CORE_ID] &= LusCallevelCat2Isr;
  }

  #if (OS_STACK_MONITORING == STD_ON)
  /* Call function to check if stack has overflowed */
  Os_CheckStack(LpNewISR);
  #endif

  #if (OS_ISR_TP_EB == STD_ON)
  if ((LpNewISR->pStaticTimProtection != NULL_PTR) && 
      (LpNewISR->pStaticTimProtection->ddExecutionBudget != OS_ZERO))
  {
    Os_StopExecutionBudget(LpNewISR);
  } 
  #endif

  /* FIXME: Not solved nested interrupt API situation */
  /* Check if interrupts are disabled */
  #if (OS_ISR_COUNT != OS_ZERO)
  #if (OS_CAT2_ISR_COUNT != OS_ZERO)
  if (Os_GddISR2Lock[OS_CORE_ID] != OS_ZERO)
  {
    Os_GddISR2Lock[OS_CORE_ID] = OS_ONE;
    /* restore the previous state */
    ResumeOSInterrupts();

    #if (OS_ERROR_HOOK == STD_ON)
    OS_PROCESS_ERROR(E_OS_DISABLEDINT);
    #endif
  }
  #endif
  if (Os_GddISRLock[OS_CORE_ID] != OS_ZERO)
  {
    if(Os_GblISRLock[OS_CORE_ID] == OS_TRUE){
      EnableAllInterrupts();
    }
	else
	{
      while(Os_GddISRLock[OS_CORE_ID] != OS_ZERO)
	  {
        ResumeAllInterrupts();
      }
    }
    #if (OS_ERROR_HOOK == STD_ON)
    OS_PROCESS_ERROR(E_OS_DISABLEDINT);
    #endif
  }
  #endif

  /* TODO: Please add test: Exit ISR without ReleaseResource when nested Resource */
  #if (OS_RES_INT_SHARE == STD_ON)
  if (LpNewISR->pTask->pResources != NULL_PTR)
  {
    defaultPriority = (Os_OldLevel_T)OS_INT_MIN_PRIORITY;
    Os_ResumeInterrupts(&defaultPriority);
    /* restore the previous state */
    Os_ReleaseResourceService(LpNewISR);
    #if (OS_ERROR_HOOK == STD_ON)
    OS_PROCESS_ERROR(E_OS_RESOURCE);
    #endif
  }
  #endif

  LpNewTaskISR = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];

  /** 7. Remove CAT2 ISR from Ready Queue if the ISR is not terminated
   *     by Stack Monitoring */
  if(LpNewISR == LpNewTaskISR)
  {
    Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = SUSPENDED;
    LpNewList = Os_GpLinkTask[OS_CORE_ID]->pLinkList;
    Os_GpLinkTask[OS_CORE_ID] = LpNewList;

    LpNewTaskISR = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];
  }

  /** 8. If there's higher priority Task, return non-zero */
  /** 9. If there's not higher priority Task, return zero */
  if(LulNestOnEntry == OS_ZERO)
  {
    if((LpNewTaskISR->usType != OS_ISR2) &&
       (LpPrevTaskISR->usType != OS_ISR2) &&
       (LpNewTaskISR != LpPrevTaskISR))
    {
      /* context-switch is necessary */
      #if (OS_MEMORY_PROTECTION == STD_ON)
      if(LpPrevTaskISR->pTask->ddState != SUSPENDED)
      #endif
      {
        #if (OS_POSTTASK_HOOK == STD_ON)
        /* Process PostTaskHook */
        /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        OS_PROCESS_POSTTASKHOOK();
        /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        #endif
        LpPrevTaskISR->pTask->ddState = READY;
        #if (OS_PROFILING_HOOK == STD_ON)
        /* FIXME: Need Os_GucInKernel[OS_CORE_ID]++; ??? */
        /* polyspace-begin MISRA-C3:2.2 [Not a defect:Low] "The function works differently depending on whether OsProfiler is used and whether Multi-Core is used" */
        Os_TaskPreemptionHook(OS_CORE_ID, LpPrevTaskISR->ddTaskId);
        /* polyspace-end MISRA-C3:2.2 [Not a defect:Low] "The function works differently depending on whether OsProfiler is used and whether Multi-Core is used" */
        #endif
      }

      LucIsrReturn = OS_ONE;
    }
    else
    {
      /* context-switch is not necessary */
      Os_GpStaticTask[OS_CORE_ID] = LpNewTaskISR;
      /* Restore previous Task or CAT2 ISR's stack base address */
      Os_SetTaskStackPointer();
      /* Update the currently running Application */
      #if(OS_APPLICATION == STD_ON)
      Os_GddAppId[OS_CORE_ID] = LpNewTaskISR->ddAppId;
      #endif

      #if ((OS_ISR_TP_EB == STD_ON) || (OS_TASK_TP_EB == STD_ON))
      if(LpNewTaskISR->pStaticTimProtection != NULL_PTR)
      {
        /* Continue Execution budget */
        Os_ContinueTimingProtection(LpNewTaskISR);
      }
      #endif /* End (OS_ISR_TP_EB == STD_ON) */
    }
  }
  else
  {
    /* Restore Os_GpStaticTask[OS_CORE_ID] */
    Os_GpStaticTask[OS_CORE_ID] = LpPrevTaskISR;
  }

  return LucIsrReturn;
}

/*******************************************************************************
** Function Name        : Os_ExitCAT2ISRHandler                               **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to handle Category2 interrupt **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulIsrIdx, LulNestOnEntry                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : 1 - context-switch is necessary,                    **
**                        0 - context-switch is not necessary                 **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask, Os_GpStaticTask,                  **
**                        Os_GpLinkTask, Os_GucNestingCAT2ISR,                **
**                        Os_GusCallevelCheck, Os_GddISR2Lock,                **
**                        Os_GddISRLock, Os_GblISRLock                        **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        ISR_OsIsrxx (CAT2 interrupt service routine)        **
**                        Os_CheckStack(), Os_ReleaseResourceService(),       **
**                        Os_LogTraceInfo(), Os_ITEntryForCPULoad(),          **
**                        Os_ITExitForCPULoad()                               **
*******************************************************************************/
/* polyspace-begin CWE:1071 [Justified:Low] "condition is depend on user configuration" */
FUNC(void, OS_CODE) Os_ExitCAT2ISRHandler(void)
{
  #if (OS_ISR_COUNT != OS_PRE_ZERO)
  #if ((OS_TIMING_PROTECTION == STD_ON) || (OS_MEMORY_PROTECTION == STD_ON))

  volatile P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewTaskISR;
  #if(OS_ISR_COUNT > OS_ZERO)
  Os_OldLevel_T LddDefaultLevel = (Os_OldLevel_T) OS_INT_MIN_PRIORITY;
  #endif
  
  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  uint32 LulCtrl;
  #endif
  /* Do not allow nesting becuase this ISR is killed */
  OS_DISABLEINTERRUPTS();

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* Check if CAT2ISR is killed */
  if(Os_GucKillCAT2ISR[OS_CORE_ID] > (uint8)OS_ZERO)
  {
    Os_GucKillCAT2ISR[OS_CORE_ID] --;
    Os_GucInKernel[OS_CORE_ID] = (uint8)OS_ZERO;

    /* Update Link and Static */
    Os_GpLinkTask[OS_CORE_ID] = Os_GpLinkTask[OS_CORE_ID]->pLinkList;
    Os_GpStaticTask[OS_CORE_ID] = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];

    /* Running Task or ISR was killed. Need Context switching */
    LpNewTaskISR = Os_GpStaticTask[OS_CORE_ID];

    #if(OS_ISR_COUNT > OS_ZERO)
    /* Set lowest priority */
    Os_ResumeInterrupts(&LddDefaultLevel);
    #endif

    #if (OS_APP_MEMBLK_CNT != OS_ZERO)
    /* polyspace +2 RTE:NIP [Justified:Medium] "ptr points to a valid value and code is verified manually" */
    /* polyspace +1 MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array"*/
    LulCtrl = __MRS(__CONTROL);
    /* If Application is non-trusted, set privileged mode to user */
    /* polyspace +1 MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array"*/
    if (LpNewTaskISR->ddAppId < (ApplicationType)Os_Trusted_Start_Indx)
    {
      /* CTRL.nPRIV = 1 which means Thread mode has unprivileged access */
      LulCtrl |= 0x00000001u;
    }
    else
    {
      /* CTRL.nPRIV = 0 which means Thread mode has privileged access */
      LulCtrl &= 0xFFFFFFFEu;
    }
    __MSR(__CONTROL, LulCtrl);
    #endif

    /* Return to Next Task/ISR */
    Os_DoContextSwitch(LpNewTaskISR->pContext);
  }
  #endif /* (OS_ISR_COUNT != OS_PRE_ZERO) */
  #endif /* SC2, SC3, SC4 */
}
/* polyspace-end CWE:1071 [Justified:Low] "condition is depend on user configuration" */

#if (OS_ISR_COUNT != OS_PRE_ZERO)
/*******************************************************************************
** Function Name        : Os_IntSetEnable                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Enable System Interrupt (external interrupts)       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : intrNum - core irq input line number                **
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
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_IntSetEnable(uint32 intrNum)
{
  volatile uint32 *irqEnSetAddr = (volatile uint32 *)OS_ARM_M_IRQ_EN_SET_START;

  *((volatile uint32 *) (irqEnSetAddr)) = ((uint32) 1 << intrNum); /* Write 0 has no effect */
}

/*******************************************************************************
** Function Name        : Os_IntSetDisable                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Disable System Interrupt (external interrupts)       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : intrNum - core irq input line number                **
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
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:D4.14 [Not a defect:Medium] "Not received from external source" */
FUNC(void, OS_CODE) Os_IntSetDisable(uint32 intrNum)
{
  volatile uint32 *irqEnSetAddr = (volatile uint32 *)OS_ARM_M_IRQ_EN_CLR_START;

  *((volatile uint32 *) (irqEnSetAddr)) = ((uint32) 1 << intrNum); /* Write 0 has no effect */
}
/* polyspace-end MISRA-C3:D4.14 */

/*******************************************************************************
** Function Name        : Os_IntClearPend                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Clear System Interrupt pending                      **
**                        state(external interrupts)                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : intrNum - core irq input line number                **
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
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_IntClearPend(uint32 intrNum)
{
  volatile uint32 *irqEnSetAddr = (volatile uint32 *)OS_ARM_M_IRQ_CLEAR_PENDING_START;

  *((volatile uint32 *) (irqEnSetAddr)) = ((uint32) 1 << intrNum); /* Write 0 has no effect */
}

/*******************************************************************************
** Function Name        : Os_SetISRPriority                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to initialize interrupt     **
**                        requests and set the priorities of interrupts       **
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
**                        Os_GaaISRIndex, Os_GaaISRPriority                   **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_SetISRPriority(void)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_CONST) LpISRPriority;
  P2CONST(Tdd_Os_ISRIndex, AUTOMATIC, OS_CONST) LpISRIndex;
  uint8 LucIsrCount;
  uint16 isrNumber;
  uint8 LucIdxICER;
  volatile uint32 *LpIrqClrSetAddr;
  CONSTP2VAR(OS_NVIC_IPR_type, OS_CONST, REGSPACE) NVIC_IPR_ADDR =
                                        (OS_NVIC_IPR_type *)OS_ARM_M_IRQ_IPR_START;
  /* Address of the priority register for OS HW Counter(SysTick) */
  /* polyspace +2 MISRA-C3:20.7 [Justified:Low] "AUTOSAR compiler abstraction" */
  CONSTP2VAR(volatile uint32, REGSPACE, OS_CONST) OS_HW_COUNTER_PRI_ADDR = OS_SHPR3_ADDR;
  /* LSB of Priority of system handler 15(SysTick exception) in SHPR3 */
  CONST(uint32, OS_CONST) OS_HW_COUNTER_PRI_SHIFT = 29u;
  uint32 LulISRPrioryti_Sub;

  LpISRIndex = &Os_GaaISRIndex[Os_MyCore()];
  /* polyspace +1 CERT-C:MEM35-C DEFECT:OUT_BOUND_PTR [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  LucIsrCount = LpISRIndex->ucIsrCount;
  LpISRPriority = &Os_GaaISRPriority[LpISRIndex->ucIsrStartIdx];

  /* Disable all IRQ (NVIC_ICER0[31:0] ~ NVIC_ICER14[31:0], NVIC_ICER15[15:0]) */
  LucIdxICER = OS_ZERO;
  LpIrqClrSetAddr = (volatile uint32 *)OS_ARM_M_IRQ_EN_CLR_START;
  while (LucIdxICER < 15)
  {
    *LpIrqClrSetAddr = 0xFFFFFFFFu;
    LpIrqClrSetAddr++;
    LucIdxICER++;
  }
  *LpIrqClrSetAddr = 0x0000FFFFu;

  while (LucIsrCount != OS_ZERO)
  {
    if (LpISRPriority->pICRAddress == OS_HW_COUNTER_PRI_ADDR)
    {
      /* Set SysTick exception priority */
      LulISRPrioryti_Sub = ((uint32)LpISRPriority->usISRPriorityMask << OS_HW_COUNTER_PRI_SHIFT);
      *(LpISRPriority->pICRAddress) |= LulISRPrioryti_Sub;
    }
    else
    {
      /** Configure the mapping of system interrupt to one of the eight external
       *  ARM Coretex-M CPU interrupts according to interrupt priority. */
      *(LpISRPriority->pICRAddress) = LpISRPriority->usISRPriorityMask;
      /** Enable the system interrupt */
      *(LpISRPriority->pICRAddress) |= OS_MASK_CPU_INT_VALID;
    }

    /* MISRA Rule   : 17.4
     *   Message      : Increment or decrement operation performed on pointer.
     *   Reason       : Increment operator used to achieve better throughput.
     *   Verification : However, part of the code is verified manually
     *                  and it is not having any impact.
     */
    LpISRPriority++;
    LucIsrCount--;
  }

  /** Set NVIC Priority of IRQ */
  /* polyspace-begin MISRA-C3:13.2 [Justified:Medium] "It's verified no side effect" */
  /* External Interrupt (IRQ0 ~ IRQ7) */
  NVIC_IPR_ADDR[ 0u] = 0u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 1u] = 1u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 2u] = 2u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 3u] = 3u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 4u] = 4u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 5u] = 5u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 6u] = 6u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 7u] = 7u << OS_IPR_LSB;
  /* Internal (software only) Interrupt (IRQ8 ~ IRQ15) */
  NVIC_IPR_ADDR[ 8u] = 0u << OS_IPR_LSB;
  NVIC_IPR_ADDR[ 9u] = 1u << OS_IPR_LSB;
  NVIC_IPR_ADDR[10u] = 2u << OS_IPR_LSB;
  NVIC_IPR_ADDR[11u] = 3u << OS_IPR_LSB;
  NVIC_IPR_ADDR[12u] = 4u << OS_IPR_LSB;
  NVIC_IPR_ADDR[13u] = 5u << OS_IPR_LSB;
  NVIC_IPR_ADDR[14u] = 6u << OS_IPR_LSB;
  NVIC_IPR_ADDR[15u] = 7u << OS_IPR_LSB;
  /* polyspace-end MISRA-C3:13.2 */

  /** Enable NVIC IRQ */
  for (isrNumber = 0u; isrNumber < OS_ARM_M_NUM_NVIC_EXTERNAL; isrNumber++)
  {
    Os_IntClearPend(isrNumber);
    Os_IntSetEnable(isrNumber);
  }
}
#endif /* End of (OS_ISR_COUNT != OS_PRE_ZERO) */

/*******************************************************************************
** Function Name        : Os_RaisePriority                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to raise priority.          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpResource - Pointer of Resource structure          **
**                        LulHwPrio - Hardware Priority that to be raised     **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : New Priority                                        **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_RES_INT_SHARE == STD_ON)
FUNC(uint32, OS_CODE) Os_RaisePriority
        (P2VAR(Tdd_Os_Resource, AUTOMATIC, OS_VAR) LpResource, uint32 LulHwPrio)
{
  uint32 LulCurPrio;
  uint32 LulNewPrio;

  LulCurPrio = Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
  LulCurPrio >>= OS_IPR_LSB;

  LulNewPrio = LulCurPrio;
  LpResource->ulOwnerPrevHwPrio = LulCurPrio;
  if ((LulCurPrio == 0U) || (LulHwPrio < LulCurPrio))
  {
    LulNewPrio = LulHwPrio;
    /* Set new priority */
    (void)Os_SetInterruptPriority(LulHwPrio << OS_IPR_LSB);
  }
  else
  {
    /* Restore original priority */
    (void)Os_SetInterruptPriority(LulCurPrio << OS_IPR_LSB);
  }
  __ISB();

  return LulNewPrio;
}
#endif

/*******************************************************************************
** Function Name        : Os_OriginalPriority                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to enable interrupts        **
**                        when Resource is released.                          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpResource Pointer of Resource structure            **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : New Priority                                        **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +3 MISRA-C3:8.13 [Justified:Low] "This pointer is modified by syscall but not visible in polyspace" */
#if (OS_RES_INT_SHARE == STD_ON)
FUNC(uint32, OS_CODE) Os_OriginalPriority
                         (P2CONST(Tdd_Os_Resource, AUTOMATIC, OS_CONST) LpResource)
{
  uint32 LulCurPrio;
  uint32 LulNewPrio;

  LulCurPrio = Os_SetInterruptPriority(OS_INT_MAX_PRIORITY << OS_IPR_LSB);
  LulCurPrio >>= OS_IPR_LSB;

  LulNewPrio = LulCurPrio;
  if ((LpResource->ulOwnerPrevHwPrio == 0U) || (LulCurPrio < LpResource->ulOwnerPrevHwPrio))
  {
    LulNewPrio = LpResource->ulOwnerPrevHwPrio;
    /* Set new priority */
    (void)Os_SetInterruptPriority(LulNewPrio << OS_IPR_LSB);
  }
  else
  {
    /* Restore original priority */
    (void)Os_SetInterruptPriority(LulCurPrio << OS_IPR_LSB);
  }
  __ISB();


  return LulNewPrio;
}
#endif

/*******************************************************************************
** Function Name        : OS_NOT_IN_CAT1                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Return true, if current context is not CAT1 ISR     **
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
** Return parameter     : True/False                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if ((OS_ALLINTLOCK_TP_EB == STD_ON) || (OS_INTLOCK_TP_EB == STD_ON))
/* polyspace +1 CODE-METRIC:calling [Justified:Low] "If current context is not CAT1 ISR, the Function will return true. " */
FUNC(boolean, OS_CODE) OS_NOT_IN_CAT1(void)
{
  boolean Ldd_OsNotInCat1;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if ((OS_ISR_COUNT != OS_PRE_ZERO) || (OS_MULTICORE == STD_ON))
  if (Os_GucNestingCAT1ISR[OS_CORE_ID] == (uint8)OS_ZERO)
  {
    Ldd_OsNotInCat1 = OS_TRUE;
  }
  else
  {
    Ldd_OsNotInCat1 = OS_FALSE; 
  }
  #else
  Ldd_OsNotInCat1 = OS_TRUE; 
  #endif
  
  return Ldd_OsNotInCat1;
}
#endif

/*******************************************************************************
** Function Name        : OS_IN_CAT1                                          **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : Return true, if current context is CAT1 ISR         **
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
** Return parameter     : True/False                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(boolean, OS_CODE) OS_IN_CAT1(void)
{
  boolean Ldd_OsInCat1;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  #if ((OS_ISR_COUNT != OS_PRE_ZERO) || (OS_MULTICORE == STD_ON))
  if (Os_GucNestingCAT1ISR[OS_CORE_ID] > (uint8)OS_ZERO)
  {
    Ldd_OsInCat1 = OS_TRUE;
  }
  else
  {
    Ldd_OsInCat1 = OS_FALSE; 
  }
  #else
  Ldd_OsInCat1 = OS_FALSE; 
  #endif
  
  return Ldd_OsInCat1;
}

/*******************************************************************************
** Function Name        : Os_IntDisableConditional                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : If current priority is less than                    **
**                        Os_CAT2_Max_Priority, sets the BASEPRI to           **
**                        Os_CAT2_Max_Priority (to disable CAT2 ISR) and      **
**                        returns the previous state.                         **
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
**                        None                                                **
*******************************************************************************/
FUNC(Os_IntStatus_T, OS_CODE) Os_IntDisableConditional(void)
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

/*******************************************************************************
** Function Name        : Os_CheckISR                                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to check wether ISR belongs    **
**                        to the Application is trusted or non-trusted        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LulIsrIdx                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : True/False                                          **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(boolean, OS_CODE) Os_CheckISR(uint8 LulIsrIdx)
{
  boolean retVal;
  /* Check whether ISR belongs to the Application is non-trusted or trusted */
  #if (OS_TRUSTED_START_INDX != OS_ZERO)
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpNewISR;
  LpNewISR = &Os_GaaStaticTask[LulIsrIdx];
  if (LpNewISR->ddAppId < (ApplicationType)Os_Trusted_Start_Indx)
  {
    retVal =  OS_FALSE;
  }
  else
  #else
  OS_UNUSED(LulIsrIdx);
  #endif
  {
    retVal =  OS_TRUE;
  }
  return retVal;
}
/*******************************************************************************
** Function Name        : Os_EnableInterruptSource                            **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to enable interrupts Source **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ISRID                                               **
**                        ClearPending                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaISRPriority, Os_ISR_Count                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if(OS_CAT2_ISR_COUNT != OS_ZERO)
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(StatusType, OS_CODE) Os_EnableInterruptSource(ISRType ISRID,
                                                        boolean ClearPending)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_CONST) LpISRPriority;
  P2CONST(Tdd_Os_ISRIndex, AUTOMATIC, OS_CONST) LpISRIndex;
  uint8 LucIsrCount;
  uint32 LulIsrNumber;
  StatusType LenStatusReturn = E_OS_ACCESS;
  uint32 LulIrqNum;
  uint32 LulIrqEnSetAddr;
  uint32 LulIrqEnClrAddr;
  uint32 LulIrqEnClrPenAddr;
  uint32 LulCounterIsrId;

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LpISRIndex = &Os_GaaISRIndex[OS_CORE_ID];
  /* polyspace +1 CERT-C:MEM35-C DEFECT:OUT_BOUND_PTR [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  LucIsrCount = LpISRIndex->ucIsrCount;
  LpISRPriority = &Os_GaaISRPriority[LpISRIndex->ucIsrStartIdx];

  while (LucIsrCount != OS_ZERO)
  {
    if((LpISRPriority->ucISRType == OS_CAT2_ISR)
        && (LpISRPriority->ddTaskId == ISRID)
        #if(OS_APPLICATION == STD_ON)
        && (LpISRPriority->ddAppId == Os_GddAppId[OS_CORE_ID])
        #endif
        )
    {
      #if (OS_MULTICORE == STD_ON)
      LulCounterIsrId = OS_COUNTER_ISRID[OS_CORE_ID];
      #else
      LulCounterIsrId = OS_COUNTER_ISRID;
      #endif
      /* polyspace-begin DEFECT:DEAD_CODE [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin MISRA-C3:2.1 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
      if((LulCounterIsrId != (uint32)OS_INVALID_ISR_ID) &&
         (LpISRPriority->ddTaskId == LulCounterIsrId))
      {
        if(OS_SYST_CSR.TICKINT == STD_OFF)
        {
          /* Clear current value */
          /* Control and Status register */
          OS_SYST_CSR.TICKINT = STD_ON;
          if(ClearPending == OS_TRUE)
          {
            /* Clear counted flag */
            OS_SYST_CSR.COUNTFLAG = STD_OFF;
          }
          LenStatusReturn = E_OK;
        }
        #if (OS_STATUS == EXTENDED)
        else
        {
          LenStatusReturn = E_OS_NOFUNC;
        }
        #endif
      }
      else
      {
        LulIsrNumber = LpISRPriority->usISRPriorityMask;
        LulIrqNum = LulIsrNumber % OS_NUM_OF_BIT_UINT32;
        LulIrqEnSetAddr = ((LulIsrNumber / OS_NUM_OF_BIT_UINT32) * sizeof(uint32));
        LulIrqEnClrAddr = LulIrqEnSetAddr;
        LulIrqEnClrPenAddr = LulIrqEnSetAddr;
        LulIrqEnSetAddr += OS_ARM_M_IRQ_EN_SET_START;
        LulIrqEnClrAddr += OS_ARM_M_IRQ_EN_CLR_START;
        LulIrqEnClrPenAddr += OS_ARM_M_IRQ_CLEAR_PENDING_START;

        if((*((volatile uint32 *)(LulIrqEnClrAddr)) & ((uint32) 1 << LulIrqNum)) == (uint32)OS_ZERO)
        {
          *((volatile uint32 *)(LulIrqEnSetAddr)) = ((uint32) 1 << LulIrqNum);

          if(ClearPending == OS_TRUE)
          {
            *((volatile uint32 *)(LulIrqEnClrPenAddr)) = ((uint32) 1 << LulIrqNum);
          }
          __DSB();
          __ISB();
          LenStatusReturn = E_OK;
          /* Exit the loop for efficiency */
          break;
        }
        #if (OS_STATUS == EXTENDED)
        /* Check whether the nested call of enable interrupt source */
        else
        {
          /* Set the status return is E_OS_NOFUNC */
          LenStatusReturn = E_OS_NOFUNC;
        }
        #endif
      }
      /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
      /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin MISRA-C3:2.1 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      /* polyspace-begin DEFECT:DEAD_CODE [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    }
    LpISRPriority++;
    LucIsrCount--;
  }

  /* Return the value */
  return (LenStatusReturn);
}
#endif
/*******************************************************************************
** Function Name        : Os_DisableInterruptSource                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to disable interrupt source **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ISRID                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaISRPriority, Os_GaaISRIndex, Os_GddAppId,     **
**                        OS_COUNTER_ISRID                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        __DSB(), __ISB()                                    **
*******************************************************************************/
#if(OS_CAT2_ISR_COUNT != OS_ZERO)
FUNC(StatusType, OS_CODE) Os_DisableInterruptSource (ISRType ISRID)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_CONST) LpISRPriority;
  P2CONST(Tdd_Os_ISRIndex, AUTOMATIC, OS_CONST) LpISRIndex;
  uint8 LucIsrCount;
  uint32 LulIsrNumber;
  StatusType LenStatusReturn = E_OS_ACCESS;
  uint32 LulIrqNum;
  uint32 LulIrqEnClrAddr;
  uint32 LulCounterIsrId;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LpISRIndex = &Os_GaaISRIndex[OS_CORE_ID];
  /* polyspace +1 CERT-C:MEM35-C DEFECT:OUT_BOUND_PTR [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  LucIsrCount = LpISRIndex->ucIsrCount;
  LpISRPriority = &Os_GaaISRPriority[LpISRIndex->ucIsrStartIdx];

  while (LucIsrCount != OS_ZERO)
  {
    if((LpISRPriority->ucISRType == OS_CAT2_ISR)
        && (LpISRPriority->ddTaskId == ISRID)
        #if(OS_APPLICATION == STD_ON)
        && (LpISRPriority->ddAppId == Os_GddAppId[OS_CORE_ID])
        #endif
        )
    {
      #if (OS_MULTICORE == STD_ON)
      LulCounterIsrId = OS_COUNTER_ISRID[OS_CORE_ID];
      #else
      LulCounterIsrId = OS_COUNTER_ISRID;
      #endif
    /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
    /* polyspace-begin DEFECT:DEAD_CODE [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin MISRA-C3:2.1 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
      if((LulCounterIsrId != (uint32)OS_INVALID_ISR_ID) &&
         (LpISRPriority->ddTaskId == LulCounterIsrId))
      {
        if(OS_SYST_CSR.TICKINT == STD_ON)
        {
          /** 3. Program Control and Status register */
          OS_SYST_CSR.TICKINT = STD_OFF;
          LenStatusReturn = E_OK;
        }
        #if (OS_STATUS == EXTENDED)
        else
        {
          LenStatusReturn = E_OS_NOFUNC;
        }
        #endif
      }
      else
      {
        LulIsrNumber = LpISRPriority->usISRPriorityMask;
        LulIrqNum = LulIsrNumber % OS_NUM_OF_BIT_UINT32;
        LulIrqEnClrAddr = ((LulIsrNumber / OS_NUM_OF_BIT_UINT32) * sizeof(uint32));
        LulIrqEnClrAddr += OS_ARM_M_IRQ_EN_CLR_START;

        if((*((volatile uint32 *)(LulIrqEnClrAddr)) & ((uint32) 1 << LulIrqNum)) != (uint32)OS_ZERO)
        {
          *((volatile uint32 *)(LulIrqEnClrAddr)) = ((uint32) 1 << LulIrqNum);

          __DSB();
          __ISB();
          LenStatusReturn = E_OK;
          /* Exit the loop for efficiency */
          break;
        }
        #if (OS_STATUS == EXTENDED)
        /* Check whether the nested call of enable interrupt source */
        else
        {
          /* Set the status return is E_OS_NOFUNC */
          LenStatusReturn = E_OS_NOFUNC;
        }
        #endif
      }
    }
    /* polyspace-begin DEFECT:DEAD_CODE [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin MISRA-C3:14.3 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin MISRA-C3:2.1 [Justified:Low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
    
    LpISRPriority++;
    LucIsrCount--;
  }

  /* Return the value */
  return (LenStatusReturn);
}
#endif

/*******************************************************************************
** Function Name        : Os_ClearPendingInterruptSource                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to clear pending interrupt  **
**                        source                                              **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : ISRID                                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaISRPriority, Os_ISR_Count, Os_GaaISRIndex     **
**                        OS_COUNTER_ISRID, Os_GddAppId                       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        __DSB(), __ISB()                                    **
*******************************************************************************/
#if(OS_CAT2_ISR_COUNT != OS_ZERO)
FUNC(StatusType, OS_CODE) Os_ClearPendingInterruptSource (ISRType ISRID)
{
  P2CONST(Tdd_Os_ISRPriority, AUTOMATIC, OS_CONST) LpISRPriority;
  P2CONST(Tdd_Os_ISRIndex, AUTOMATIC, OS_CONST) LpISRIndex;
  uint8 LucIsrCount;
  uint32 LulIsrNumber;
  StatusType LenStatusReturn = E_OS_ACCESS;
  uint32 LulIrqNum;
  uint32 LulIrqEnClrAddr;
  uint32 LulIrqEnClrPenAddr;
  uint32 LulCounterIsrId;

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  
  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  LpISRIndex = &Os_GaaISRIndex[OS_CORE_ID];
  /* polyspace +1 CERT-C:MEM35-C DEFECT:OUT_BOUND_PTR [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
  LucIsrCount = LpISRIndex->ucIsrCount;
  LpISRPriority = &Os_GaaISRPriority[LpISRIndex->ucIsrStartIdx];

  while (LucIsrCount != OS_ZERO)
  {
    if((LpISRPriority->ucISRType == OS_CAT2_ISR)
        && (LpISRPriority->ddTaskId == ISRID)
        #if(OS_APPLICATION == STD_ON)
        && (LpISRPriority->ddAppId == Os_GddAppId[OS_CORE_ID])
        #endif
        )
    {
      #if (OS_MULTICORE == STD_ON)
      LulCounterIsrId = OS_COUNTER_ISRID[OS_CORE_ID];
      #else
      LulCounterIsrId = OS_COUNTER_ISRID;
      #endif
      /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
      /*polyspace-begin DEFECT:DEAD_CODE MISRA-C3:14.3,2.2,2.1 [Not a defect:low] "Verified manually with no impacts due to error check characteristic of user configuration" */
        if((LulCounterIsrId != (uint32)OS_INVALID_ISR_ID) &&
         (LpISRPriority->ddTaskId == LulCounterIsrId))
      {
        OS_SYST_CSR.COUNTFLAG = STD_OFF;
        LenStatusReturn = E_OK;
      }
      else
      {
        LulIsrNumber = LpISRPriority->usISRPriorityMask;
        LulIrqNum = LulIsrNumber % OS_NUM_OF_BIT_UINT32;
        LulIrqEnClrAddr = ((LulIsrNumber / OS_NUM_OF_BIT_UINT32) * sizeof(uint32));
        LulIrqEnClrPenAddr = LulIrqEnClrAddr;
        LulIrqEnClrAddr += OS_ARM_M_IRQ_EN_CLR_START;
        LulIrqEnClrPenAddr += OS_ARM_M_IRQ_CLEAR_PENDING_START;

        *((volatile uint32 *)(LulIrqEnClrPenAddr)) = ((uint32) 1 << LulIrqNum);

        __DSB();
        __ISB();
        LenStatusReturn = E_OK;
        /* Exit the loop for efficiency */
        OS_UNUSED(LulIrqEnClrAddr);
        break;
      }
    }
    /*polyspace-begin DEFECT:DEAD_CODE MISRA-C3:14.3,2.2,2.1 [Not a defect:low] "Verified manually with no impacts due to error check characteristic of user configuration" */
    /* polyspace-end CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
    
    LpISRPriority++;
    LucIsrCount--;
  }

  /* Return the value */
  return (LenStatusReturn);
}
#endif

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:D4.1 [Justified:Low] "Run-time failures are justified" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:11.1 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:18.1 */
/* polyspace-end MISRA-C3:18.4 [Justified:Low] "Operators on pointer is used for better performance" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

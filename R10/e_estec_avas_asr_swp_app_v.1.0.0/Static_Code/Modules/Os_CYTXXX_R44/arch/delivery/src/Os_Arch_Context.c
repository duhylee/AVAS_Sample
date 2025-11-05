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
**  SRC-MODULE: Os_Arch_Context.c                                             **
**                                                                            **
**  TARGET    : CYTXXX                                                        **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of port specific functionality                      **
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
** 2.0.0_HF2 13-Jun-2025    JH.Lee       Jira    CP44STD-5505                 **
** 2.0.0     07-Mar-2025    HJKim        Jira    CP44-12057                   **
** 1.0.1     16-Feb-2024    HGKim        Jira    CP44-4415                    **
** 1.0.0     01-Sep-2023    HGKim        Jira    CP44-1488                    **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-begin MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:11.1 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-begin MISRA-C3:18.4 [Justified:Low] "Operators on pointer is used for better performance" */
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Medium] "Pointer not access out of array" */
/* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-begin CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os RAM header file */
#include "Os_Kernel.h"            /* Os Kernel header file */
#include "Os_Arch_Multicore.h"    /* Os Multi-core header file */
#include "Os_Application.h"       /* Os Application header file */
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"  /* Os TimerProtection header file */
#endif
#include "Os_Arch_Interrupt.h"
#include "Os_Task.h"
#include "Os_Stack.h"
#include "Os_Arch_Context.h"
#if (OS_APP_MEMBLK_CNT != OS_ZERO)
#include "Os_Arch_MemPro.h"
#endif
#include "Os_Error.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_API_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#if (OS_APP_MEMBLK_CNT != OS_ZERO)
static FUNC(void, OS_CODE) Os_EndOfTask(void);
#endif

/*******************************************************************************
** Function Name        : Os_ErrorTerminateTask                               **
**                                                                            **
** Service ID           : OSServiceId_Os_ErrorTerminateTask                   **
**                                                                            **
** Description          : This function is called when Task                   **
**                        terminated without TerminateTask()                  **
**                        This function process E_OS_MISSINGEND               **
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
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +2 MISRA-C3:8.7 [Not a defect:Low] "External visible function" */
/* polyspace +1 MISRA-C3:8.4 [Not a defect:Low] "External visible function" */
FUNC(void, OS_CODE) Os_ErrorTerminateTask(void)
{
  OS_SYSCALL_ERRORTERMINATETASK();
}

/*******************************************************************************
** Function Name        : Os_EndOfTask                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called when non-trusted Task       **
**                        terminated without TerminateTask()                  **
**                        Switch to supervisor mode and process               **
**                        E_OS_MISSINGEND                                     **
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
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ErrorTerminateTask()                             **
*******************************************************************************/
static FUNC(void, OS_CODE) Os_EndOfTask(void)
{
  Os_ErrorTerminateTask();
}

#if (OS_MEMORY_PROTECTION == STD_ON) && \
    ((OS_APP_STARTUP_HOOK == STD_ON) || (OS_APP_ERROR_HOOK == STD_ON) || \
     (OS_APP_SHUTDOWN_HOOK == STD_ON))
/*******************************************************************************
** Function Name        : Os_NonTrustedAppHookTerminate                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called when non-trusted            **
**                        Appplication Hook terminated with                   **
**                        Os_ReturnKernelStack() Switch to supervisor mode    **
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
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
static FUNC(void, OS_CODE) Os_NonTrustedAppHookTerminate(void)
{
  OS_SYSCALL_RETURNKERNELSTACK();
}
#endif /* OS_MEMORY_PROTECTION == STD_ON */

#define OS_API_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"
/*******************************************************************************
** Function Name        : Os_ReInitContext                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to initialize context          **
**                        from LpStaticTask                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of Task/ISR info             **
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
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) Os_ReInitContext(P2CONST(
                           Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask)
{
  LpStaticTask->pContext->ulLR = (uint32)&Os_EndOfTask;

  LpStaticTask->pContext->ulPSR = OS_TASK_INIT_PSR;  
  LpStaticTask->pContext->ulPC  = (uint32)LpStaticTask->pFuncEntry;
  LpStaticTask->pContext->ulEXC_RETURN = OS_EXC_RETURN_THREAD_MODE;
  #if (OS_FPU_SUPPORT == STD_ON)
  LpStaticTask->pContext->ulFPSCR = Os_GddTaskInitFPSCR;
  #endif
}

/*******************************************************************************
** Function Name        : Os_Dispatch                                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is used to dispatch new Task          **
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
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask, Os_GpLinkTask, Os_GucInKernel     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_RunTask(), Os_DoContextSwitch()                  **
*******************************************************************************/
FUNC(void, OS_CODE) Os_Dispatch(void)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  uint32 LulCtrl;
  #endif

  /* Get core ID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Get new Task */
  /* polyspace +1 RTE:NIV [Justified:Low] "Variable initialized at other location" */
  LpStaticTask = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];

  /* Os_RunTask() */
  Os_GucInKernel[OS_CORE_ID]++;
  Os_SetTaskStackPointer();
  #if (OS_TASK == STD_ON)
  Os_RunTask();
  #endif /* @OS_TASK == STD_ON*/
  Os_GucInKernel[OS_CORE_ID]--;

  #if (OS_APP_MEMBLK_CNT != OS_ZERO)
  LulCtrl = __MRS(__CONTROL);
  /* If Application is non-trusted, set privileged mode to user */
  if (LpStaticTask->ddAppId < (ApplicationType)Os_Trusted_Start_Indx)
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

  /* Context-Switch */
  Os_DoContextSwitch(LpStaticTask->pContext);
}

/*******************************************************************************
** Function Name        : Os_SetTaskStackPointer                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to set basic task or CAT2      **
**                        Isr's stack base address base address               **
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
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask, Os_GaaStaticTask, Os_GulOsAppSP,   **
**                        Os_GulUserSP, Os_GaaStack                           **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_GetStackPointer                                  **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +2 MISRA-C3:8.7 [Not a defect:Low] "External visible function" */
FUNC(void, OS_CODE) Os_SetTaskStackPointer(void)
{
  /* Type of stacks                                                          */
  /*                                                                         */
  /* 1. system stack        : used by start-up code, OS kernel               */
  /* 2. user stack          : used by Basic Task (without OS-Application),   */
  /*                          Os_sleep Task (without/with OS-Application)    */
  /* 3. application stack   : used by Basic Task (with OS-Application)       */
  /* 4. extended task stack : used by extended task                          */

  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpPreTask;
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpRunTask;
  #if (OS_EVENT == STD_ON)
  P2CONST(Tdd_Os_Stack, AUTOMATIC, OS_CONST) LpTaskStack;
  #endif
  uint32 LulNewTaskSP;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* polyspace +1 RTE: OBAI  [Justified:Low] "configured array index" */
  LpPreTask = Os_GpStaticTask[OS_CORE_ID];
  /* polyspace +2 RTE:NIV [Justified:Medium] "Variable initialized at other location" */
  LpRunTask = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];

  if(LpPreTask != LpRunTask)
  {
    /* Basic task is preempted by other task */
    /* polyspace-begin RTE: NIP  [Justified:Low] "ptr points to a valid value and code is verified manually" */
    /* polyspace +3 RTE:NIV [Justified:Medium] "Variable initialized at other location" */
    if((LpPreTask->usType == OS_TASK_BASIC) &&
                                           (LpPreTask->pTask->ddState == READY))
    /* polyspace-end RTE: NIP  [Justified:Low] "ptr points to a valid value and code is verified manually" */
    {
      /* polyspace-begin MISRA-C3:11.6 [Justified:Medium] "To save address data" */
      #if (OS_APPLICATION == STD_ON)
      if(LpPreTask->ddTaskId != OS_CORE_ID)
      {
        /* polyspace +1 RTE: OBAI  [Justified:Low] "configured array index" */
        Os_GulOsAppSP[LpPreTask->ddAppId] =
                                        (uint32)Os_GetStackPointer(LpPreTask);
      }
      else
      #endif
      {
        Os_GulUserSP[OS_CORE_ID] = (uint32)Os_GetStackPointer(LpPreTask);
      }
      /* polyspace-end MISRA-C3:11.6 */
    }
  }
  if(LpRunTask->usType == OS_TASK_BASIC)
  {
    /* Task to be run is new task */
    /* polyspace +2 RTE:NIV [Justified:Medium] "Variable initialized at other location" */
    if(LpRunTask->pTask->ddState == OS_READY_AND_NEW)
    {
      #if (OS_APPLICATION == STD_ON)
      if(LpRunTask->ddTaskId != OS_CORE_ID)
      {
        /* polyspace-begin RTE: OBAI  [Justified:Low] "configured array index" */
        /* polyspace-begin MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
        /* polyspace-begin MISRA-C:17.4 [Justified:Low] "Increment operator on pointer used to achieve better throughput" */
        LulNewTaskSP = Os_GulOsAppSP[LpRunTask->ddAppId];
        /* polyspace-end MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
        /* polyspace-end MISRA-C:17.4 [Justified:Low] "Increment operator on pointer used to achieve better throughput" */
        /* polyspace-end RTE: OBAI  [Justified:Low] "configured array index" */
      }
      else
      #endif
      {
        LulNewTaskSP = Os_GulUserSP[OS_CORE_ID];
      }
      /*polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by Osek not autron, and pointer conversion is required" */
      LpRunTask->pContext->pPowerOnSP = (Os_StackType*)LulNewTaskSP;
      LpRunTask->pContext->ulSP = LulNewTaskSP;
      /*polyspace-end CERT-C:INT36-C CWE:704 [Justified:Low] v"ariable is provided by Osek not autron, and pointer conversion is required" */
    }
    /* Task to be run is previously preempted task */
    else if((LpRunTask->pTask->ddState == READY) ||
                                         (LpRunTask->pTask->ddState == RUNNING))
    {
      /* polyspace-begin RTE: NIP  [Justified:Low] "ptr points to a valid value and code is verified manually" */
      #if (OS_APPLICATION == STD_ON)
      if(LpRunTask->ddTaskId != OS_CORE_ID)
      {
        /* polyspace +1 RTE: OBAI  [Justified:Low] "configured array index" */
        Os_GulOsAppSP[LpRunTask->ddAppId] =
                                        (uint32)LpRunTask->pContext->pPowerOnSP;
      }
      else
      #endif
      {
        Os_GulUserSP[OS_CORE_ID] = (uint32)LpRunTask->pContext->pPowerOnSP;
      }
      /* polyspace-end RTE: NIP  [Justified:Low] "ptr points to a valid value and code is verified manually" */
    }
    /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
    else
    {
      /* Do nothing */
    }
    /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  }
  else if(LpRunTask->usType == OS_ISR2)
  {
    /* polyspace-begin RTE: NIP  [Justified:Low] "ptr points to a valid value and code is verified manually" */
    #if (OS_APPLICATION == STD_ON)
    /* polyspace +1 RTE: OBAI  [Justified:Low] "configured array index" */
    Os_GulOsAppSP[LpRunTask->ddAppId] = (uint32)LpRunTask->pContext->pPowerOnSP;
    #else
    Os_GulUserSP[OS_CORE_ID] = (uint32)LpRunTask->pContext->pPowerOnSP;
    #endif
    /* polyspace-end RTE: NIP  [Justified:Low] "ptr points to a valid value and code is verified manually" */
  }
  /* polyspace-begin CWE:1071 [Justified:Low] "condition is depend on user configuration" */
  else  /* (LpRunTask usType equals OS_TASK_EXTENDED) */
  {
    #if (OS_EVENT == STD_ON)
    /* polyspace +2 RTE:NIV [Justified:Medium] "Variable initialized at other location" */
    if(LpRunTask->pTask->ddState == OS_READY_AND_NEW)
    {
      /* Make Task's context for new Task */
      LpTaskStack = &Os_GaaStack[LpRunTask->ucStackIndex];
      /* polyspace-begin MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
      /* polyspace-begin MISRA-C:17.4 [Justified:Low] "Increment operator on pointer used to achieve better throughput" */
	    LpRunTask->pContext->ulSP =
                   (uint32)((LpTaskStack->pStackArea + LpTaskStack->usStackSize)
                                                      - OS_STACK_RSVD_SIZE);
      /* polyspace-end MISRA-C:17.4 [Justified:Low] "Increment operator on pointer used to achieve better throughput" */
      /* polyspace-end MISRA-C:10.1 [Justified:Low] "It is used for consistency" */
    }
    #endif
  }
  /* polyspace-end CWE:1071 [Justified:Low] "condition is depend on user configuration" */
} /* FUNC(void, OS_CODE) Os_SetTaskStackPointer(void) */

/*******************************************************************************
** Function Name        : Os_GetStackPointer                                  **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to get stack pointer           **
**                        from LpStaticTask                                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of Task/ISR info             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Stack pointer                                       **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +2 MISRA-C3:20.7 [Justified:Low] "AUTOSAR compiler abstraction" */
FUNC(uint32*, OS_CODE) Os_GetStackPointer(P2CONST(
    Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask)
{
  P2VAR(uint32, AUTOMATIC, OS_VAR) LpStackaddress;
  /* polyspace +4 RTE:NIV [Justified:Low] "Variable initialized at other location" */
  /* polyspace +4 CERT-C:INT36-C CWE:704 [Justified:Low] "ptr point to a valid value P2VAR" */
  /* polyspace +3 RTE:NIP [Justified:Medium] "ptr points to a valid value and code is verified manually" */
  /* polyspace +2 MISRA-C3:11.6 [Justified:Medium] "To handle address data" */
  LpStackaddress = (uint32*)LpStaticTask->pContext->ulSP;

  if(LpStackaddress == (uint32*)0u)
  {
    /* polyspace +2 MISRA-C3:11.6 [Justified:Medium] "To indicate invalid address" */
    LpStackaddress = (uint32*)INVALID_STACK_POINTER;
  }

  return (LpStackaddress);
} /* End of Os_GetStackPointer(P2CONST( */

/*******************************************************************************
** Function Name        : Os_GetStackSize                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to get current task's stack    **
**                        size                                                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of Task/ISR info             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Stack Size                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStack                                         **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_STACK_MONITORING == STD_ON)
FUNC(uint16, OS_CODE) Os_GetStackSize(P2CONST(
    Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask)
{
  /* - user stack frame              */
  /*   : 8 bytes is reserved for     */
  /*     terminating task            */
  /* |--------------|                */
  /* |      LR      | -> reserved    */
  /* |--------------|                */
  /* |      BC      | -> reserved    */
  /* |--------------|                */
  /* |      ...     |                */
  /* |--------------|                */
  /* |      LR      |                */
  /* |--------------|                */
  /* |      BC      |                */
  /* |--------------|                */

  uint16 LusStackSize;

  if((LpStaticTask->usType == OS_TASK_BASIC) ||
     (LpStaticTask->usType == OS_TASK_EXTENDED))
  {
    /* polyspace +1 RTE:OBAI [Justified:Low] "Configured array index" */
    if(Os_GaaStack[LpStaticTask->ucStackIndex].usStackSize > 
                                                     (uint16)OS_STACK_RSVD_SIZE)
    {
      LusStackSize = (Os_GaaStack[LpStaticTask->ucStackIndex].usStackSize)
    		  - (uint16)OS_STACK_RSVD_SIZE;
    }
    else
    /* polyspace +1 RTE: UNR  [Justified:Low] "Although it is unreachable code, fail-safety code is necessary." */
    {
      LusStackSize = (uint16)OS_ZERO;
    }
  }
  else
  /* polyspace +1 RTE: UNR  [Justified:Low] "Although it is unreachable code, fail-safety code is necessary." */
  {
    /* polyspace +1 RTE:OBAI [Justified:Low] "Configured array index" */
    LusStackSize = (Os_GaaStack[LpStaticTask->ucStackIndex].usStackSize);
  }

  return (LusStackSize);
} /* End of Os_GetStackPointer(P2CONST( */
#endif /* End(OS_STACK_MONITORING == STD_ON) */

/*******************************************************************************
** Function Name        : OS_REMOVECONTEXT                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to removing used context       **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of Task/ISR info             **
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
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if ((OS_PROTECTION_HOOK == STD_ON) || (OS_APPLICATION == STD_ON))
FUNC(void, OS_CODE) OS_REMOVECONTEXT(P2CONST(
                           Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  OS_GET_CORE_ID(OS_CORE_ID);
  /* polyspace +3 MISRA-C3:2.1 [Justified:Low] "It is determined by configuration" */
  /* polyspace +2 MISRA-C3:14.3 [Justified:Low] "It is determined by configuration" */
  /* polyspace +1 DEFECT:DEAD_CODE [Not a defect:Low] "It is determined by configuration" */
  if ((LpStaticTask->usType == OS_ISR2)
  /* polyspace +2 RTE:OBAI [Justified:low] Configured array index */
  #if ((OS_APPLICATION == STD_ON) && ((OS_SCALABILITY_CLASS == OS_SC3) || (OS_SCALABILITY_CLASS == OS_SC4)))
      && (Os_GaaStaticApplication[LpStaticTask->ddAppId].ucType == OS_TRUSTED)
  #endif
    )
  {
    /* Increment the KillCAT2ISR count as we want to kill this CAT2 ISR */
    Os_GucKillCAT2ISR[OS_CORE_ID] ++;
  }
}
#endif

/*******************************************************************************
** Function Name        : OS_STARTUPCONTEXT                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to load the context only of    **
**                        the first Task                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticTask - Pointer of Task/ISR info             **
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
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) OS_STARTUPCONTEXT(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  OS_GET_CORE_ID(OS_CORE_ID);
  
  Os_GucSchedReq[OS_CORE_ID] = CONTEXT_SWITCHING_STARTUP;
}

/*******************************************************************************
** Function Name        : OS_LOADCONTEXT                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to load the context            **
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
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) OS_LOADCONTEXT(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  OS_GET_CORE_ID(OS_CORE_ID);
  Os_GucSchedReq[OS_CORE_ID] = CONTEXT_SWITCHING_LOAD;
}

/*******************************************************************************
** Function Name        : OS_SAVECONTEXT                                      **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to save the context            **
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
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calling [Justified:Low] "Function is used to save the context " */
FUNC(void, OS_CODE) OS_SAVECONTEXT(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  OS_GET_CORE_ID(OS_CORE_ID);
  Os_GucSchedReq[OS_CORE_ID] = CONTEXT_SWITCHING_SAVE;
}

/*******************************************************************************
** Function Name        : OS_RELOADCONTEXT                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to reload the context          **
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
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
FUNC(void, OS_CODE) OS_RELOADCONTEXT(void)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  OS_GET_CORE_ID(OS_CORE_ID);
  Os_GucSchedReq[OS_CORE_ID] = CONTEXT_SWITCHING_RELOAD;
}

/*******************************************************************************
** Function Name        : Os_NontrustedAppHook                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to process the specific     **
**                        Hooks of Os application which are not a TRUSTED one **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LddAppId, pAppHook, Error                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Os_GulOsAppSP,                **
**                        Os_GpLinkTask, Os_GaaStaticTask,                    **
**                        Os_GusCallevelCheck                                 **
**                                                                            **
**                        Function(s) invoked :                               **
**                        None                                                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:2.7 [Not a defect:Low] "The parameter is check/will used depending on user's configuration" */
#if (OS_MEMORY_PROTECTION == STD_ON) && ((OS_APP_ERROR_HOOK == STD_ON) || (OS_APP_SHUTDOWN_HOOK == STD_ON))
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified"*/
FUNC(void, OS_CODE) Os_NontrustedAppHook(ApplicationType LddAppId,
            P2FUNC(void, OS_VAR, pAppHook)(StatusType Error), StatusType Error)
{

  #if (OS_STARTUP_HOOK == STD_ON)
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpCurrentTask;
  VAR(Tdd_Os_ContextSwitch, OS_VAR) LddContext;
  VAR(Tdd_Os_StaticTask, OS_VAR) LddDummyTask;
  LddDummyTask.usType = OS_TASK_INVALID;
  
  static uint32 LulCurrentSP;
  static uint32 LulCurrentPSP;
  static ApplicationType LulCurrentAppID;
  #endif

  uint32 LulCtrl;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get the core ID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check if the current Call Level is containing OS_CONTEXT_ERRORHOOK or  OS_CONTEXT_SHUTDOWNHOOK*/
  #if (OS_STARTUP_HOOK == STD_ON)
  /* Get application ID will run shutdown hook */
  /* Get current applicaiton ID to check the application shutdown hook call from trusted or non-trusted application */
  LulCurrentAppID = GetCurrentApplicationID();
  /* polyspace-begin DEFECT:OUT_BOUND_ARRAY [Not a defect:Low] "The index of array is checked before used" */
  /* polyspace-begin MISRA-C3:D4.14 [Not a defect:Low] "The index of array is checked before used" */
  if (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_SHUTDOWNHOOK) != (uint16)OS_ZERO) ||
      ((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_ERRORHOOK) != (uint16)OS_ZERO))
  {
    /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "This conversion is need" */
    /* polyspace +2 MISRA-C3:11.4 [Justified:Low] "This is intended to handle stack address" */
    /* Take global OsApp stack address into a local context structure */
     LddContext.pPowerOnSP = (Os_StackType*)Os_GulOsAppSP[LddAppId];
    /* polyspace-end CERT-C:INT36-C CWE:704 [Justified:Low] "This conversion is need" */
    /* Take startup information into a dummy task,
     * comprising of:
     * Task ID (ddTaskId) - for use of OsApp Stack for AppStartupHook
     * Context area (pContext) - no running tasks/ISRs so far,
     *                           take full OsApp stack area */
    LddDummyTask.ddTaskId = INVALID_TASK;
    LddDummyTask.pContext = &LddContext;
    LddDummyTask.ucStackIndex = Os_GaaStaticApplication[LddAppId].ucStackIndex;
    /* Take the current ddAppId into the dummy task */
    LddDummyTask.ddAppId = LddAppId;
    #if (OS_TRUSTED_START_INDX != OS_ZERO)
    if ((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_SHUTDOWNHOOK) != (uint16)OS_ZERO)
    {
      /* Handle configured additional memory blocks and stacks during
      * only the application startup hooks */
     Os_HandleMemoryBlock(&LddDummyTask);
    }
    #endif
    /* No tasks/ISRs during OsApp Startup, LpCurrentTask is LddDummyTask */
    LpCurrentTask = &LddDummyTask;

    /* Update the currently running OsApplication ID */
    Os_GddAppId[OS_CORE_ID] = LpCurrentTask->ddAppId;
  }
  else
  {
    /* LpCurrentTask is a running task */
    /* polyspace +1 RTE:NIV [Justified:Medium] "Variable initialized at other location" */
    LpCurrentTask = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];
  } /* End of Os_GusCallevelCheck OS_CONTEXT_ERRORHOOK and OS_CONTEXT_SHUTDOWNHOOK*/

  #endif
  /* Check if the Os Application is non-trusted */
  LulCtrl = __MRS(__CONTROL);
  #if(OS_TRUSTED_START_INDX != OS_ZERO)
  if (LddAppId < Os_Trusted_Start_Indx)
  {
    /* CTRL.nPRIV = 1 which means Thread mode has unprivileged access */
    LulCtrl |= 0x00000001u;
  }
  else /* Otherwise, the Os Application is non-trusted-with-protection */
  #endif
  {
    /* CTRL.nPRIV = 0 which means Thread mode has privileged access */
    LulCtrl &= 0xFFFFFFFEu;
  }
  __MSR(__CONTROL, LulCtrl); 
  /* End (LddAppId < Os_Trusted_App_With_Protection_Start_Indx) */
  
  #if (OS_STARTUP_HOOK == STD_ON)
  if (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_ERRORHOOK) != (uint16)OS_ZERO) ||
      (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_SHUTDOWNHOOK) != (uint16)OS_ZERO) && (LulCurrentAppID == LddAppId)))
  {
    /* Save previous stack pointer(PSP) */
    LulCurrentSP = (uint32)Os_GetPSP();
  }
  else if (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_SHUTDOWNHOOK) != (uint16)OS_ZERO) &&
           (LulCurrentAppID != LddAppId))
  {
    LulCurrentSP = (uint32)Os_GulOsAppSP[LddAppId];
    LulCurrentPSP = (uint32)Os_GetPSP();
  }
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else {
    /* nothing */
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  /* Create current context */
  LpCurrentTask->pContext->ulR0 = Error;
  LpCurrentTask->pContext->ulSP = (uint32)LulCurrentSP;
  LpCurrentTask->pContext->ulEXC_RETURN = OS_EXC_RETURN_THREAD_MODE;
  LpCurrentTask->pContext->ulPSR = OS_TASK_INIT_PSR;
  /* polyspace +1 MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
  LpCurrentTask->pContext->ulLR = (uint32)Os_NonTrustedAppHookTerminate;
  LpCurrentTask->pContext->ulPC = (uint32)pAppHook;
  /*polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
  LpCurrentTask->pContext->pPowerOnSP = (Os_StackType*)LulCurrentSP;
  /*polyspace-end CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */

  /* Save previous stack pointer(MSP) */
  Os_GulSaveSp[OS_CORE_ID] = (uint32)Os_GetMSP();
  
  /* Load context error-up hook routine */
  Os_SwitchCurrentContext(LpCurrentTask->pContext);
  if (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_ERRORHOOK) != (uint16)OS_ZERO) ||
      (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_SHUTDOWNHOOK) != (uint16)OS_ZERO) && (LulCurrentAppID == LddAppId)))
  {
    /* Restore previous stack pointer(PSP) */
    Os_SetPSP(LulCurrentSP);
  }
  else if (((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_SHUTDOWNHOOK) != (uint16)OS_ZERO) &&
            (LulCurrentAppID != LddAppId)) 
  {
    /* Restore previous stack pointer(PSP) */
    Os_SetPSP(LulCurrentPSP);
  }
  /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  else {
    /* do nothing */
  }
  /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
  #else
  OS_UNUSED(Error);
  OS_UNUSED_PTR(pAppHook);
  #endif

  OS_CLEAR_KERNEL_FLAG();
  /* Exit kernel mode */
  return;
  /* polyspace-end DEFECT:OUT_BOUND_ARRAY [Not a defect:Low] "The index of array is checked before used" */
  /* polyspace-end MISRA-C3:D4.14 [Not a defect:Low] "The index of array is checked before used" */
} /* End of Os_NontrustedAppHook(ApplicationType LddAppId,
        P2FUNC(void, OS_VAR, pAppHook)(StatusType Error), StatusType Error) */
/* polyspace-end MISRA-C3:2.7 [Not a defect:Low] "The parameter is check/will used depending on user's configuration" */
#endif /* End  (OS_MEMORY_PROTECTION == STD_ON) &&((OS_APP_ERROR_HOOK == STD_ON) || (OS_APP_SHUTDOWN_HOOK == STD_ON)) */

/*******************************************************************************
** Function Name        : Os_NontrustedAppStartupHook                         **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called to process the specific     **
**                        Startup Hooks of Os application which are not a     **
**                        TRUSTED Os Application                              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LddAppId                                            **
**                        pAppStartupHook                                     **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : void                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  : Os_GulOsAppSP,                **
**                        Os_GpLinkTask, Os_GaaStaticTask,                    **
**                        Os_GusCallevelCheck                                 **
**                                                                            **
**                        Function(s) invoked : None                          **
*******************************************************************************/
#if (OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_STARTUP_HOOK == STD_ON)
FUNC(void, OS_CODE) Os_NontrustedAppStartupHook(ApplicationType LddAppId, P2FUNC(void, OS_VAR, pAppStartupHook)(void))
{

  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpCurrentTask;
  VAR(Tdd_Os_ContextSwitch, OS_VAR) LddContext;
  VAR(Tdd_Os_StaticTask, OS_VAR) LddDummyTask;
  LddDummyTask.usType = OS_TASK_INVALID;
  uint32 LulCurrentSP;

  uint32 LulCtrl;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get the core ID */
  OS_GET_CORE_ID(OS_CORE_ID);

  /* Memblocks and Stacks Handling */
  /* Check if the current Call Level is containing OS_CONTEXT_STARTUPHOOK */

  if ((Os_GusCallevelCheck[OS_CORE_ID] & OS_CONTEXT_STARTUPHOOK)
                                                            != (uint16)OS_ZERO)
  {
    /* polyspace-begin CERT-C:INT36-C CWE:704 [Justified:Low] "This conversion is need" */
    /* Take global OsApp stack address into a local context structure */
    LddContext.pPowerOnSP = (Os_StackType*)Os_GulOsAppSP[LddAppId];
    /* polyspace-end CERT-C:INT36-C CWE:704 [Justified:Low] "This conversion is need" */
    /* Take startup information into a dummy task,
     * comprising of:
     * Task ID (ddTaskId) - for use of OsApp Stack for AppStartupHook
     * Context area (pContext) - no running tasks/ISRs so far,
     *                           take full OsApp stack area */
    /* Init for dummy context */
    LddDummyTask.ddTaskId = INVALID_TASK;
    LddDummyTask.pContext = &LddContext;
    LddDummyTask.ucStackIndex = Os_GaaStaticApplication[LddAppId].ucStackIndex;
    
    /* Take the current ddAppId into the dummy task
     * Os Application ID (ddAppId) - for configured memory blocks */
    LddDummyTask.ddAppId = LddAppId;
    #if (OS_TRUSTED_START_INDX != OS_ZERO)
    /* Handle configured additional memory blocks and stacks during
     * only the application startup hooks */
    Os_HandleMemoryBlock(&LddDummyTask);
    #endif
    /* No tasks/ISRs during OsApp Startup, LpCurrentTask is LddDummyTask */
    LpCurrentTask = &LddDummyTask;

    /* Update the currently running OsApplication ID */
    Os_GddAppId[OS_CORE_ID] = LpCurrentTask->ddAppId;
  }
  else
  {
    /* LpCurrentTask is a running task */
    LpCurrentTask = &Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID];
  } /* End  of Os_GusCallevelCheck and OS_CONTEXT_STARTUPHOOK*/
  LulCurrentSP = (uint32)Os_GulOsAppSP[LddAppId];

  
  /* Check if the Os Application is non-trusted */
  LulCtrl = __MRS(__CONTROL);
  /* polyspace +1 DEFECT:DEAD_CODE MISRA-C3:14.3,2.1 CWE:561,570,571 [Justified:Lows] "Condition will be true if trusted application is configurated"*/
  if (LddAppId < Os_Trusted_Start_Indx)
  {
    /* CTRL.nPRIV = 1 which means Thread mode has unprivileged access */
    LulCtrl |= 0x00000001u;
  }
  else /* Otherwise, the Os Application is non-trusted-with-protection */
  {
    /* CTRL.nPRIV = 0 which means Thread mode has privileged access */
    LulCtrl &= 0xFFFFFFFEu;
  }
  __MSR(__CONTROL, LulCtrl); 
  /* End (LddAppId < Os_Trusted_App_With_Protection_Start_Indx) */


  /* Create current context */
  LpCurrentTask->pContext->ulSP = (uint32)LulCurrentSP;
  LpCurrentTask->pContext->ulEXC_RETURN = OS_EXC_RETURN_THREAD_MODE;
  LpCurrentTask->pContext->ulPSR = OS_TASK_INIT_PSR;
  /* polyspace +1 MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
  LpCurrentTask->pContext->ulLR = (uint32)Os_NonTrustedAppHookTerminate;
  LpCurrentTask->pContext->ulPC = (uint32)pAppStartupHook;
  /* polyspace +1 CERT-C:INT36-C CWE:704 [Justified:Low] "variable is provided by OS (not our OS), and pointer conversion is required" */
  LpCurrentTask->pContext->pPowerOnSP = (Os_StackType*)LulCurrentSP;
  /* Save previous stack pointer(MSP) */
  Os_GulSaveSp[OS_CORE_ID] = (uint32)Os_GetMSP();

  /* Load context start-up hook routine */
  Os_SwitchCurrentContext(LpCurrentTask->pContext);

  /* Exit kernel mode */
  return;
} /* End of Os_NontrustedAppStartupHook(ApplicationType LddAppId,
            P2FUNC(void, OS_VAR, pAppStartupHook)(void)) */
#endif /* End (OS_MEMORY_PROTECTION == STD_ON) && (OS_APP_STARTUP_HOOK == STD_ON) */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:18.1 */
/* polyspace-end RTE:IDP [Justified:Low] "Configured memory access index" */
/* polyspace-end MISRA-C3:2.5 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:5.4 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end MISRA-C3:11.1 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:11.4 [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end ISO-17961:intptrconv [Justified:Low] "Conversion is needed for implementation" */
/* polyspace-end MISRA-C3:18.4 [Justified:Low] "Operators on pointer is used for better performance" */
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "Macro is used for memory mapping" */
/* polyspace-end DEFECT:OUT_BOUND_ARRAY [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/* polyspace-end CERT-C:ARR30-C [Justified:Low] "The maximum number of element of array is equal to number of core. It is determined by hardware" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

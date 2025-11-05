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
**  SRC-MODULE: Os_Task.c                                                     **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of Task functionality                               **
**                                                                            **
**  PLATFORM DEPENDANT [yes/no]: no                                           **
**                                                                            **
**  TO BE CHANGED BY USER [yes/no]: no                                        **
**                                                                            **
*******************************************************************************/

/*******************************************************************************
**                      Revision History                                      **
********************************************************************************
** Revision  Date          By               Description                       **
********************************************************************************
** 2.1.0     20-Jun-2025   HJ.Ahn           Jira CP44STD-4168                 **
** 2.0.0_HF2 13-Jun-2025   JH.Lee           Jira CP44STD-5501                 **
** 2.0.0     07-Mar-2025   HJ.Kim           Jira CP44-12058                   **
** 1.5.3     16-Feb-2024   HG.Kim           Jira CP44-3828                    **
** 1.5.1     06-Oct-2023   JC.Kim           Jira CP44-2438                    **
** 1.5.0     13-Sep-2023   HJ.Kim           Jira CP44-2965                    **
**           26-Apr-2023   SH.Yoo           Jira CP44-2028                    **
**                                          Jira CP44-1988                    **
** 1.3.9.1   23-Jun-2022   KhanhPQ8         Jira CP44-287                     **
** 1.3.0     20-Aug-2021   DatNXT           R44-Redmine #18022                **
** 1.0.6.0   23-Mar-2021   Thao             Redmine #18032                    **
** 1.0.3     14-Sep-2020   TamNN1           R44-Redmine #15236 Fixed warning  **
**                                          when Compile with SIT and SQT     **
**                                          R44-Redmine #12870                **
** 1.0.2     25-Aug-2020   TamNN1           R44-Redmine #12870                **
**                                          Add comment for Misra-C 7.2       **
** 1.0.1     17-Jul-2020   DanhDC1          R44-Redmine #14601 Change the     **
**                                          type of internal                  **
**                                          variable for the ActivateTaskVount**
**                                          and Os_GaaLinkIndex variable      **
** 1.0.0     15-Dec-2019   Paul             R44-Redmine #1505 Initial version **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Array index inside bounds and code is verified manually" */
/* polyspace-begin MISRA-C3:D4.1 [Justified:Low] "Array index inside bounds and code is verified manually" */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os Ram header file */
#include "Os_Kernel.h"            /* Os Kernel header file */
#include "Os_Error.h"             /* Os Error header file */
#include "Os_Task.h"              /* Os Task header file */
#if (OS_RESOURCE == STD_ON)
#include "Os_Resource.h"          /* Os Task header file */
#endif
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"   /* Os TimerProtection header file */
#endif
#if (OS_APPLICATION == STD_ON)
#include "Os_Application.h"       /* Os Application header file */
#endif
#if (OS_MULTICORE == STD_ON)
#include "Os_MulticoreMessage.h"
#endif

/*******************************************************************************
**                      Version Information                                   **
*******************************************************************************/

/*******************************************************************************
**                      Version Check                                         **
*******************************************************************************/

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OS_START_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/* polyspace-begin MISRA-C3:8.5 [Justified:Low] "To avoid cross reference, external function needed." */

#if (OS_TASK == STD_ON)
FUNC(StatusType, OS_CODE) Os_KernActivateTask(TaskType TaskID);
FUNC(void, OS_CODE) Os_KernActivateTaskAsyn(TaskType TaskID);
FUNC(StatusType, OS_CODE) Os_KernTerminateTask(void);
FUNC(StatusType, OS_CODE) Os_KernChainTask(TaskType TaskID);
static FUNC(StatusType, OS_CODE) Os_ChainTaskError(TaskType TaskID);
FUNC(StatusType, OS_CODE) Os_KernGetTaskID(TaskRefType TaskID);
FUNC(StatusType, OS_CODE) Os_KernGetTaskState(TaskType TaskID, TaskStateRefType State);
static FUNC(StatusType, OS_CODE) Os_GetTaskID(TaskRefType TaskID);
FUNC(void, OS_CODE) Os_KernErrorTerminateTask(void);
#endif

/* polyspace-end MISRA-C3:8.5 [Justified:Low] "To avoid cross reference, external function is needed." */

/*******************************************************************************
** Function Name        : Os_DoActivateTask                                   **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : This Service transfers the TaskID from suspended    **
**                        state into the ready state                          **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID, LblRemoteCall                               **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpLinkTask, Os_GpStaticTask, Os_GblInterCoreInt  **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_StartTimeFrame(),                                **
**                        Os_ScheduleService(),                               **
**                        Os_InsertTask(),                                    **
**                        Os_TaskPreemptionHook(),                            **
**                        Os_TaskActivationHook()                             **
*******************************************************************************/
#if (OS_TASK == STD_ON)
/* polyspace +2 CODE-METRIC:level [Justified:Low] "the maximum depth of nesting of control flow structures in a function is justified" */
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified"*/
FUNC(StatusType, OS_CODE) Os_DoActivateTask
                                        (TaskType TaskID, boolean LblRemoteCall)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpLinkTask;
  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  StatusType LenStatusReturn;
  /* Intenal variable count for ActivateCount */
  uint32 LulCount;
  #if (OS_MAX_ACTIVATION_COUNT != OS_ONE)
  /* Intenal variable index of link Task */
  TaskType LulIndex;
  #endif

  LpStaticTask = &Os_GaaStaticTask[TaskID];

  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
   #if (OS_PROFILING_HOOK == STD_ON)
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  #endif

  #if (OS_SCALABILITY_CLASS > OS_SC2)

  /* Check whether the requested application is accessible */
  OS_CHECK_TASK_APPLICATION_ACCESS_CROSS_CORE(&LenStatusReturn, TaskID, LblRemoteCall);
  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  #else
  OS_UNUSED(LblRemoteCall);
  #endif /* End of (OS_SCALABILITY_CLASS > OS_SC2) */
  {
    /* Get the pointer to RAM task */
    LpTask = LpStaticTask->pTask;
    #if (OS_TASK_TP_TF == STD_ON)
    /* Check if task is invoked after the expiry of time frame */
    Os_StartTimeFrame(LpStaticTask);
    #endif
    /* Get the current count into local variable */
    LulCount = LpTask->ulActivateCount;

    /* Check whether limit is exceeded */
    if (LulCount < LpStaticTask->ulMaxActivateCount)
    {
      if (LulCount == OS_ZERO)
      {
        #if (OS_MULTICORE == STD_ON)
        /* Take core ID into local variable */
        OS_CORE_ID = LpStaticTask->ddCoreId;
        #endif

        #if (OS_TRUSTED_FUNC_COUNT != OS_PRE_ZERO)
        /* polyspace +2 MISRA-C3:10.4 [Justified:Low] "It is used for consistency" */
        if ((IS_FREE_FROM_CALLTRUSTEDFUNC((ApplicationType)(LpStaticTask->ddAppId)) == OS_TRUE) &&
            (LpStaticTask->ucBasePriority > Os_GpLinkTask[OS_CORE_ID]->scPriority))
        #else
        /* Check if task to be activated is higher priority task */
        if (LpStaticTask->ucBasePriority > (uint8)Os_GpLinkTask[OS_CORE_ID]->scPriority)
        #endif
        {
          #if (OS_POSTTASK_HOOK == STD_ON)
          /* Process PostTaskHook */
          /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          OS_PROCESS_POSTTASKHOOK();
          /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          #endif

          OS_INSERT_TASK_IN_QUEUE();
          /* Update linklist for the task */
          LpLinkTask->pLinkList = Os_GpLinkTask[OS_CORE_ID];
          /* Update Os_GpLinkTask */
          Os_GpLinkTask[OS_CORE_ID] = LpLinkTask;
          /* Call Function to Switch context of old task with new task */
          Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = READY;
          #if (OS_PROFILING_HOOK == STD_ON)
          /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
          Os_TaskPreemptionHook(OS_CORE_ID, TaskID);
          /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
          #endif

          #if (OS_USE_ARTI == STD_ON)
          if( (Os_GpStaticTask[OS_CORE_ID]->usType == OS_TASK_BASIC) || (Os_GpStaticTask[OS_CORE_ID]->usType == OS_TASK_EXTENDED) )
          {
            /* The TASK state changes from RUNNING to READY because a higher priority Task has been activated. */
            /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
            /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
            ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Preempt, Os_GpStaticTask[OS_CORE_ID]->ddTaskId);
            /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
            /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
          }
          #endif /* End of if (OS_USE_ARTI == STD_ON) */
          Os_ScheduleService();
          #if (OS_MULTICORE == STD_ON)
          if(Os_GblInterCoreInt[OS_CORE_ID] == OS_FALSE)
          #endif
          {
            OS_SAVECONTEXT();
          }
        } /* End of if (LpStaticTask->ucBasePriority >
           *Os_GpLinkTask[OS_CORE_ID]->scPriority) */
        else
        {
          /* Insert Task in Queue */
          Os_InsertTask(LpStaticTask);
        } /* End of else */
        /* Change the state to READY */
        LpTask->ddState = OS_READY_AND_NEW;
        #if (OS_PROFILING_HOOK == STD_ON)
        /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
        Os_TaskActivationHook(OS_CORE_ID, TaskID);
        /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
        #endif

        #if (OS_USE_ARTI == STD_ON)
        if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
        {
          /* The TASK state changes from SUSPENDED to OS_READY_AND_NEW because of Os_DoActivateTask() */
          /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
          ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Activate, LpStaticTask->ddTaskId);
          /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
          /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
        }
        #endif /* End of if (OS_USE_ARTI == STD_ON) */
        /* Increment Activation count of the task */
        LpTask->ulActivateCount++;
      } /* End of if (LulCount == OS_ZERO) */
      else
      {
        #if (OS_PROFILING_HOOK == STD_ON)
        /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
        Os_TaskActivationHook(OS_CORE_ID, TaskID);
        /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
        #endif

        #if (OS_USE_ARTI == STD_ON)
        /* The Task state does not change because ActivationCount is greater than 0. */
        #endif /* End of if (OS_USE_ARTI == STD_ON) */
        /* Increment Activation count of the task */
        LpTask->ulActivateCount++;
        /* Insert Task in Queue */
        Os_InsertTask(LpStaticTask);
      } /* End of else */
    } /* End of if (LulCount < LpStaticTask->ulMaxActivateCount) */
    else
    {
      /* Status Return to E_OS_LIMIT */
      LenStatusReturn = E_OS_LIMIT;
    }
  } /* End of if (LenStatusReturn == E_OK) */

  /* Return the value */
  return (LenStatusReturn);
}
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernActivateTask                                 **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : This Service transfers the TaskID from suspended    **
**                        state into the ready state                          **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SendActivateTask(), Os_DoActivateTask()          **
*******************************************************************************/
#if (OS_TASK == STD_ON)
FUNC(StatusType, OS_CODE) Os_KernActivateTask(TaskType TaskID)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  StatusType LenStatusReturn;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(ACTIVATETASK, LenStatusReturn);
  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  /* Check whether the current application can access the task */
  OS_CHECK_TASK_APPLICATION_ACCESS_SELF_CORE(&LenStatusReturn, TaskID);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    /* Store the static task corresponding to TaskID in local pointer */
    #if (OS_MULTICORE == STD_ON)
    /* Check if new task belongs to same core */
    /* polyspace +1 MISRA-C3:D4.14 [Justified:Low] "TaskID index is checked by macro OS_CHECK_TASK_ID_ERROR before using." */
    if (Os_GaaStaticTask[TaskID].ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendActivateTask to schedule task on respective core */
      LenStatusReturn = Os_SendActivateTask(TaskID);
    } /* End of if (Os_GaaStaticTask[TaskID].ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Call Os_DoActivateTask and get the return value */
      LenStatusReturn = Os_DoActivateTask(TaskID, OS_FALSE);
    }
  } /* End of if (LenStatusReturn == E_OK) */

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store the service ID of ActivateTask */
    OS_STORE_SERVICE(OSServiceId_ActivateTask);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
    /* End of if (LenStatusReturn != E_OK) */
  }
  #endif /* End of if (OS_STATUS == EXTENDED) */
  /* Return the value */
  return (LenStatusReturn);

} /* End of ActivateTask(TaskType TaskID) */
#endif /* End of if (OS_TASK == STD_ON) */
/*******************************************************************************
** Function Name        : Os_KernActivateTaskAsyn                             **
**                                                                            **
** Service ID           : N/A                                                 **
**                                                                            **
** Description          : This Service transfers the TaskID from suspended    **
**                        state into the ready state asynchronously           **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID                                              **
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
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SendAsynFunc(), Os_DoActivateTask()              **
*******************************************************************************/
#if (OS_TASK == STD_ON)
FUNC(void, OS_CODE) Os_KernActivateTaskAsyn(TaskType TaskID)
{
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  StatusType LenStatusReturn;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(ACTIVATETASKASYN, LenStatusReturn);
  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  /* Check whether the current application can access the task */
  OS_CHECK_TASK_APPLICATION_ACCESS_SELF_CORE(&LenStatusReturn, TaskID);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    /* Store the static task corresponding to TaskID in local pointer */
    #if (OS_MULTICORE == STD_ON)
    /* Check if new task belongs to same core */
    /* polyspace +1 MISRA-C3:D4.14 [Justified:Low] "TaskID index is checked by macro OS_CHECK_TASK_ID_ERROR before using." */
    if (Os_GaaStaticTask[TaskID].ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendAsynFunc to schedule task on respective core */
      Os_SendAsynFunc(TaskID, OS_ZERO);
    } /* End of if (Os_GaaStaticTask[TaskID].ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Call Os_DoActivateTask and get the return value */
      /* polyspace +1 MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      LenStatusReturn = Os_DoActivateTask(TaskID, OS_FALSE);
    }
  } /* End of if (LenStatusReturn == E_OK) */

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store the service ID of ActivateTask */
    OS_STORE_SERVICE(OSServiceId_ActivateTaskAsyn);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
    /* End of if (LenStatusReturn != E_OK) */
  }
  #else
  OS_UNUSED(LenStatusReturn);
  #endif /* End of if (OS_STATUS == EXTENDED) */
} /* End of ActivateTask(TaskType TaskID) */
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernTerminateTask                                **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service causes the termination of the          **
**                        calling task. The calling task is transferred       **
**                        from the running state into the suspended state     **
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
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask                                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ScheduleService()                                **
*******************************************************************************/
#if (OS_TASK == STD_ON)
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified" */
FUNC(StatusType, OS_CODE) Os_KernTerminateTask(void)
{
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(TERMINATETASK, LenStatusReturn);
  /* Check the task does not own a resource  */
  OS_CHECK_RUNNING_OWNS_REZ_ERROR(LenStatusReturn);
  /* Check the task does not own a spinlock */
  OS_CHECK_RUNNING_OWNS_SPINLOCK_ERROR(LenStatusReturn);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    #if (OS_POSTTASK_HOOK == STD_ON)
    /* Process PostTaskHook */
    /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
    OS_PROCESS_POSTTASKHOOK();
    /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
    #endif

    /* Change state of the running task to DYING */
    Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = DYING;
    /* Call Function to switch context with new task */
    Os_ScheduleService();
    OS_LOADCONTEXT();
  } /* End of if (LenStatusReturn == E_OK) */
  #if (OS_STATUS == EXTENDED)
  else
  {
    /* Store service ID of TerminateTask */
    OS_STORE_SERVICE(OSServiceId_TerminateTask);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of else */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return the value */
  return (LenStatusReturn);
} /* End of TerminateTask(void) */
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernChainTask                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service causes the termination of the          **
**                        calling task. After termination of the calling      **
**                        task a succeeding task <TaskID> is activated.       **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask, Os_GaaStaticTask, Os_GpLinkTask    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ChainTaskError(),                                **
**                        Os_SendActivateTask(),                              **
**                        Os_StartTimeFrame(),                                **
**                        Os_ScheduleFromChain(),                             **
**                        Os_InsertTask(),                                    **
**                        Os_ScheduleService(),                               **
**                        Os_TaskActivationHook()                             **
*******************************************************************************/
#if (OS_TASK == STD_ON)
/* polyspace +3 CODE-METRIC:level [Justified:Low] "the maximum depth of nesting of control flow structures in a function is justified" */
/* polyspace +2 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
/* polyspace +1 CODE-METRIC:CALLS [Not a defect:Low] "Function terminates the calling task and activates it again" */
FUNC(StatusType, OS_CODE) Os_KernChainTask(TaskType TaskID)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Intenal variable count for ActivateCount */
  uint32 LulCount;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Check for call from hook*/
  LenStatusReturn = Os_ChainTaskError(TaskID);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    /* Store the static task corresponding to TaskID in local pointer */
    LpStaticTask = &Os_GaaStaticTask[TaskID];
    #if (OS_MULTICORE == STD_ON)
    /* Check if new task belongs to same core */
    if (LpStaticTask->ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendActivateTask to schedule task on respective core */
      LenStatusReturn = Os_SendActivateTask(TaskID);
      /* Check whether status return is E_OK */
      if (LenStatusReturn == E_OK)
      {
        #if (OS_POSTTASK_HOOK == STD_ON)
        /* Process PostTaskHook */
        OS_PROCESS_POSTTASKHOOK();
        #endif
        /* set LenStatusReturn to OS_E_OK_AND_SCHEDULE */
        LenStatusReturn = OS_E_OK_AND_SCHEDULE;
      }
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      #if (OS_SCALABILITY_CLASS > OS_SC2)
      /* Check whether the current application can access the task */
      OS_CHECK_TASK_APPLICATION_ACCESS_SELF_CORE(&LenStatusReturn, TaskID);
      /* Check whether the requested application is accessible */
      /* polyspace +1 MISRA-C3:14.3 [Justified:Low] "The reason of result invariant is that the project is single core" */
      OS_CHECK_TASK_APPLICATION_ACCESS_CROSS_CORE(&LenStatusReturn, TaskID, \
                                                                      OS_FALSE);

      /* Check whether status return is E_OK */
      if (LenStatusReturn == E_OK)
      #endif /* End of (OS_SCALABILITY_CLASS > OS_SC2) */
      {
        #if (OS_TASK_TP_TF == STD_ON)
        /* Check if task is invoked after the expiry of time frame */
        Os_StartTimeFrame(LpStaticTask);
        #endif

        /*Check whether the activated task and the running task are the same*/
        if (LpStaticTask == Os_GpStaticTask[OS_CORE_ID])
        {
          /* Invoke schedulefromChain to schedule the same task */
          Os_ScheduleFromChain();
          /* Load the context of the new task */
          OS_RELOADCONTEXT();
        } /* End of if (LpStaticTask == Os_GpStaticTask[OS_CORE_ID]) */
        else
        {
          /* Get the pointer to RAM task */
          LpTask = LpStaticTask->pTask;
          /* Get the current count into local variable */
          LulCount = LpTask->ulActivateCount;
          /* Check whether limit is exceeded */
          if (LulCount < LpStaticTask->ulMaxActivateCount)
          {
            #if (OS_POSTTASK_HOOK == STD_ON)
            /* Process PostTaskHook */
            /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
            OS_PROCESS_POSTTASKHOOK();
            /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
            #endif
            /* Check if task is activated for the first time */
            if (LulCount == OS_ZERO)
            {
              /* Change the state to READY */
              LpTask->ddState = OS_READY_AND_NEW;

              #if (OS_USE_ARTI == STD_ON)
              if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
              {          
                /* Because of Os_KernChainTask(), the TASK state changes from SUSPENDED to OS_READY_AND_NEW */
                /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
                /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
                ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Activate, LpStaticTask->ddTaskId);
                /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
                /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
              }
              #endif /* End of if (OS_USE_ARTI == STD_ON) */
            }
            
            #if (OS_USE_ARTI == STD_ON)
            /* polyspace-begin CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
			      else
            {
              /* Because ActivationCount is greater than 0, the Task state does not change. */
            }
            /* polyspace-end CWE:1071 [Justified:Low] "No Actions depending on the conditions" */
            #endif /* End of if (OS_USE_ARTI == STD_ON) */
            #if (OS_PROFILING_HOOK == STD_ON)
            /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
            Os_TaskActivationHook(OS_CORE_ID, TaskID);
            /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
            #endif
            /* Increment Activation count of the task */
            LpTask->ulActivateCount++;
            /* Insert Task in Queue */
            Os_InsertTask(LpStaticTask);
            /* set LenStatusReturn to OS_E_OK_AND_SCHEDULE */
            LenStatusReturn = OS_E_OK_AND_SCHEDULE;
          } /* End of if (LulCount < LpStaticTask->ulMaxActivateCount) */
          else
          {
            /* Set status to E_OS_LIMIT */
            LenStatusReturn = E_OS_LIMIT;
          }
        } /* End of else */
      } /* End of if (LenStatusReturn == E_OK) */
    }
  }

  /* Check whether status return is E_OK */
  if (LenStatusReturn == OS_E_OK_AND_SCHEDULE)
  {
    /* Set the return status value to "E_OK" */
    LenStatusReturn = E_OK;

    /* the object that is currently running is put in the Dying State */
    Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = DYING;

    /* Call Function to switch context with new task */
    Os_ScheduleService();
    OS_LOADCONTEXT();
  }

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store the service ID of ChainTask */
    OS_STORE_SERVICE(OSServiceId_ChainTask);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Call Error Hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  }
  #endif /* End of if (OS_STATUS == EXTENDED) */

  return (LenStatusReturn);
} /* End of ChainTask(TaskType TaskID) */
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_ChainTaskError                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function provides the error check of ChainTask **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        None                                                **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_TASK == STD_ON)
/* polyspace +2 MISRA-C3:2.7 [Not a defect:Low] "The parameter get task ID and check validity of ID task" */
/* polyspace +1 DEFECT:UNUSED_PARAMETER [Not a defect:Low] "The parameter get task ID and check validity of ID task" */
static FUNC(StatusType, OS_CODE) Os_ChainTaskError(TaskType TaskID)
{
  StatusType LenStatusReturn;

  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(CHAINTASK, LenStatusReturn);
  #if (OS_STATUS == EXTENDED)
  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  #else
  OS_UNUSED(TaskID);
  #endif /* end of #if (OS_STATUS == EXTENDED) */
  /* Check whether call is made at the task level */
  OS_CHECK_TASK_CALL_LEVEL_ERROR(LenStatusReturn);
  /* Check the task does not own a resource  */
  OS_CHECK_RUNNING_OWNS_REZ_ERROR(LenStatusReturn);
  /* Check the task does not own a spinlock */
  OS_CHECK_RUNNING_OWNS_SPINLOCK_ERROR(LenStatusReturn);

  return(LenStatusReturn);
}
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernGetTaskID                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to get the task id from        **
**                        the task descriptor.                                **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : TaskID                                              **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpStaticTask                                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_TASK == STD_ON)
FUNC(StatusType, OS_CODE) Os_KernGetTaskID(TaskRefType TaskID)
{
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to E_OK */
  LenStatusReturn = E_OK;

  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(GETTASKID, LenStatusReturn);
  /* Check for NULL_PTR */
  OS_CHECK_NULL_PTR(TaskID, LenStatusReturn);

  if (LenStatusReturn == E_OK)
  {
    /* polyspace +2 MISRA-C3:D4.14 [Justified:Low] "TaskID have been checked before using" */
    /* Get the value of Current Running Task */
    *TaskID = Os_GpStaticTask[OS_CORE_ID]->ddTaskId;

    /* Port Specific Code to check if TaskID needs to be updated */
    LenStatusReturn = OS_PROCURE_TASK_ID(TaskID);
  } /* End of if (LenStatusReturn == E_OK) */

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store service ID of GetTaskID */
    /* Store the service ID of GetTaskID */
    OS_STORE_SERVICE(OSServiceId_GetTaskID);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKIDREF(TaskID);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of if (LenStatusReturn != E_OK) */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return the value */
  return (LenStatusReturn);
} /* End of GetTaskID(TaskRefType TaskID) */
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernGetTaskState                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to get the taskstate from      **
**                        the given taskID                                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : State                                               **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaTask, Os_GaaStaticTask                        **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SendGetTaskState()                               **
*******************************************************************************/
#if (OS_TASK == STD_ON)
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "The number of linearly independent paths through a function body is justified" */
FUNC(StatusType, OS_CODE) Os_KernGetTaskState(TaskType TaskID,
                                                        TaskStateRefType State)
{
  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  CoreIDType OS_CORE_ID;
  #endif

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(GETTASKSTATE, LenStatusReturn);
  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_STATE_ERROR(TaskID, LenStatusReturn);
  /* Check for NULL_PTR */
  OS_CHECK_NULL_PTR(State, LenStatusReturn);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    #if (OS_MULTICORE == STD_ON)
    /* Store the static task corresponding to TaskID in local pointer */
    LpStaticTask = &Os_GaaStaticTask[TaskID];
    /* Check if new task belongs to same core */
    if (LpStaticTask->ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendGetTaskState to get task state on respective core */
      LenStatusReturn = Os_SendGetTaskState(LpStaticTask, State);
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Store the task corresponding to TaskID in local pointer */
      LpTask = &Os_GaaTask[TaskID];
      /* polyspace +2 MISRA-C3:D4.14 [Justified:Low] "State have been checked before using" */
      /* Get the state of Current Task */
      *State = ((LpTask->ddState) & OS_TASK_STATUS);

      if (*State == OS_TASK_UNINITIALIZED)
      {
        *State = SUSPENDED;
      }
    }
  } /* End of if (LenStatusReturn == E_OK) */

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store service Id of GetTaskState */
    OS_STORE_SERVICE(OSServiceId_GetTaskState);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Store the parameter 2 - State */
    OS_STORE_PARAM2_STATE(State);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of else */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return the value */
  return (LenStatusReturn);
} /* End of GetTaskState(TaskType TaskID, TaskStateRefType State) */
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_ActivateTaskService                              **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called by OSEK/VDX ActivateTask    **
**                        and by raised alarm. if the task is in the          **
**                        SUSPENDED state, its state is changed to            **
**                        READY or RUNNING                                    **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : LpStaticTask                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GpLinkTask                                       **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_InsertTask(),                                    **
**                        Os_StartTimeFrame(),                                 **
**                        Os_TaskActivationHook()                             **
*******************************************************************************/
#if (OS_TASK == STD_ON)
/* polyspace +1 MISRA-C3:17.2 [Justified:Low] "Os_ActivateTaskService is only called by Os_DoTerminateApplication with OS_RESTART_TASK equal STD_ON" */
FUNC(StatusType, OS_CODE) Os_ActivateTaskService(P2CONST(
                          Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask)
{
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpLinkTask;
  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  StatusType LenStatusReturn;
  /* Intenal variable count for ActivateCount */
  uint32 LulCount;
  #if (OS_MAX_ACTIVATION_COUNT != OS_ONE)
  /* Intenal variable index of link Task */
  TaskType LulIndex;
  #endif

  #if (OS_PROFILING_HOOK == STD_ON)
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  #endif
  /* Status Return to E_OS_LIMIT */
  LenStatusReturn = E_OS_LIMIT;
  /* Get the pointer to RAM task */
  LpTask = LpStaticTask->pTask;
  #if (OS_TASK_TP_TF == STD_ON)

  /* Check if task is invoked after the expiry of time frame */ 
  /* Polyspace is giving warning about recursion in the call chain:
   * Os_ActivateTaskService-> Os_StartTimeFrame #if (OS_TASK_TP_TF == STD_ON) -> Os_ProtectionHookService -> Os_DoTerminateApplication -> #if (OS_RESTART_TASK == STD_ON) Os_ActivateTaskService
   * Using this pointer to function will make polyspace pass this recursion check */
  /* polyspace +1 MISRA-C3:17.12 [Justified:Low] "variable is provided by Compiler, and pointer conversion is required" */
  CONSTP2FUNC(void, OS_CONST, pOs_StartTimeFrame)(P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST)) = Os_StartTimeFrame;
  pOs_StartTimeFrame(LpStaticTask);
  #endif

  /* Get the current count into local variable */
  LulCount = LpTask->ulActivateCount;

  /* Check whether limit is exceeded */
  if (LulCount < LpStaticTask->ulMaxActivateCount)
  {
    if (LulCount == OS_ZERO)
    {
      /* Change the state to READY */
      LpTask->ddState = OS_READY_AND_NEW;
      #if (OS_PROFILING_HOOK == STD_ON)
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
      Os_TaskActivationHook(OS_CORE_ID, LpStaticTask->ddTaskId);
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
      #endif

      #if (OS_USE_ARTI == STD_ON)
      if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
      {
        /* Get The coreID */
        OS_GET_CORE_ID(OS_CORE_ID);

        /* Because of Os_KernTerminateApplication(), the TASK state changes from SUSPENDED/OS_TASK_UNINITIALIZED to OS_READY_AND_NEW */
        /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
        /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
        ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Activate, LpStaticTask->ddTaskId);
        /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */ 
        /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
      }
      #endif /* End of if (OS_USE_ARTI == STD_ON) */
      /* Increment Activation count of the task */
      LpTask->ulActivateCount++;
      #if (OS_MULTICORE == STD_ON)
      /* Take core ID into local variable */
      OS_CORE_ID = LpStaticTask->ddCoreId;
      #endif

      /* Check if task to be activated is higher priority task */
      if (LpStaticTask->ucBasePriority >
                                   (uint8)Os_GpLinkTask[OS_CORE_ID]->scPriority)
      {
        OS_INSERT_TASK_IN_QUEUE();
        /* Update linklist for the task */
        LpLinkTask->pLinkList = Os_GpLinkTask[OS_CORE_ID];
        /* Update Os_GpLinkTask */
        Os_GpLinkTask[OS_CORE_ID] = LpLinkTask;
        /* set LenStatusReturn to OS_E_OK_AND_SCHEDULE */
        LenStatusReturn = OS_E_OK_AND_SCHEDULE;
      } /* End of if (LpStaticTask->ucBasePriority >
         *Os_GpLinkTask[OS_CORE_ID]->scPriority) */
      else
      {
        /* Insert Task in Queue */
        Os_InsertTask(LpStaticTask);
        /* Set the return status value to "E_OK" */
        LenStatusReturn = E_OK;
      } /* End of else */
    } /* End of if (LulCount == OS_ZERO) */
    else
    {
      #if (OS_PROFILING_HOOK == STD_ON)
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
      Os_TaskActivationHook(OS_CORE_ID, LpStaticTask->ddTaskId);
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */  
      #endif

      #if (OS_USE_ARTI == STD_ON)
      /* The Task state does not change because ActivationCount is greater than 0. */
      #endif /* End of if (OS_USE_ARTI == STD_ON) */

      /* Increment Activation count of the task */
      LpTask->ulActivateCount++;
      /* Insert Task in Queue */
      Os_InsertTask(LpStaticTask);
      /* Set the return status value to "E_OK" */
      LenStatusReturn = E_OK;
    } /* End of else */
  } /* End of if (LulCount < LpStaticTask->ulMaxActivateCount) */
  /* Return the value */
  return (LenStatusReturn);
} /* End of Os_ActivateTaskService(P2CONST(Tdd_Os_StaticTask, AUTOMATIC,
   *OS_CONST) LpStaticTask) */
#endif /* End of if (OS_TASK == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernErrorTerminateTask                           **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This function is called in case if Task             **
**                        is not terminated                                   **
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
**                        Os_GaaTask, Os_GpLinkTask, Os_GblISRLock,           **
**                        Os_GddISRLock, Os_GddISR2Lock, Os_GaaSpinlock,      **
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_ReleaseResourceService(), Os_ResumeInterrupts()  **
**                        Os_KernTerminateTask(), Os_ReleaseSpinlock()        **
*******************************************************************************/
/* polyspace-begin DEFECT:UNMODIFIED_VAR_NOT_CONST [Not a defect:low] The pointer variable is const-qualified type*/
#if (OS_TASK == STD_ON)
FUNC(void, OS_CODE) Os_KernErrorTerminateTask(void)
{
  #if(OS_ISR_COUNT > OS_ZERO)
  Os_OldLevel_T LddDefaultLevel = OS_ZERO;
  #endif
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  #if (OS_SPINLOCK == STD_ON)
  SpinlockIdType LusSpinlockId;
  #endif
  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Invoke an error hook for missing terminate task */
  OS_PROCESS_ERROR(E_OS_MISSINGEND);

  #if (OS_RESOURCE == STD_ON)
  /* Release all the acquired resources */
  Os_ReleaseResourceService(&Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID]);
  #endif

  #if(OS_ISR_COUNT > OS_ZERO)
  /* Release all interrupts */
  Os_GblISRLock[OS_CORE_ID] = OS_FALSE;
  Os_GddISRLock[OS_CORE_ID] = OS_ZERO;
  #if (OS_CAT2_ISR_COUNT >= OS_ONE)
  Os_GddISR2Lock[OS_CORE_ID] = OS_ZERO;
  #endif
  Os_ResumeInterrupts(&LddDefaultLevel);
  #endif

  #if (OS_SPINLOCK == STD_ON)
  if ((Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock) != OS_ZERO)
  {
    do
    {
      LusSpinlockId = Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock;
      Os_GaaSpinlock[LusSpinlockId].ddTaskId = OS_INVALID_VALUE;
      Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock = \
                              Os_GaaSpinlock[LusSpinlockId].ddNextSpinIndex;
      (void)Os_ReleaseSpinlock(LusSpinlockId);
    } while (
      Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock != OS_ZERO);
  } /* End of if ((Os_GaaTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].ddSpinlock)
     *!= OS_ZERO) */
  #endif /* End of if (OS_SPINLOCK == STD_ON) */
  /* Invoke terminate task */
  (void)Os_KernTerminateTask();
} /* End of Os_KernErrorTerminateTask(void) */
#endif /* End of if (OS_TASK == STD_ON) */

/* polyspace-end DEFECT:UNMODIFIED_VAR_NOT_CONST [Not a defect:low] The pointer variable is const-qualified type*/
/*******************************************************************************
** Function Name        : Os_GetTaskID                                        **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to get the running object ID   **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOs() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s) :                                **
**                        Os_GpLinkTask, Os_GaaStaticTask                     **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_TASK == STD_ON)
static FUNC(StatusType, OS_CODE) Os_GetTaskID(TaskRefType TaskID)
{
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LocalList;
  const StatusType LenStatusReturn = E_OK;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  OS_GET_CORE_ID(OS_CORE_ID);
  #endif

  /* Copy the linklist from global */
  LocalList = Os_GpLinkTask[OS_CORE_ID];
  /* Loop around the linklist */
  while (LocalList != NULL_PTR)
  {
    /* Check if Task is basic or extended and state is RUNNING */
    if (((Os_GaaStaticTask[LocalList->ddTaskID].usType == OS_TASK_BASIC) ||
         (Os_GaaStaticTask[LocalList->ddTaskID].usType == OS_TASK_EXTENDED))
        && ((Os_GaaStaticTask[LocalList->ddTaskID].pTask->ddState == RUNNING)||
            (Os_GaaStaticTask[LocalList->ddTaskID].pTask->ddState == READY_AND_INTERRUPTED)))
    {
      if(LocalList->ddTaskID == OS_CORE_ID)
      {
        *TaskID = INVALID_TASK;
      }
      else
      {
        /* Update the pointer */
        *TaskID = LocalList->ddTaskID;
      }
      /* Break the loop */
      LocalList = NULL_PTR;
    } /* End of @ if ((Os_GaaStaticTask[LocalList->ddTaskID].ucType ==
       *OS_TASK_BASIC) || */
    else
    {
      /* Go to the next node */
      LocalList = LocalList->pLinkList;
    }
  }

  return LenStatusReturn;
} /* End of Os_GetTaskID(TaskRefType TaskID) */
#endif /* End of if (OS_TASK == STD_ON) */
#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "Array index inside bounds and code is verified manually" */
/* polyspace-end MISRA-C3:D4.1 [Justified:Low] "Array index inside bounds and code is verified manually" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

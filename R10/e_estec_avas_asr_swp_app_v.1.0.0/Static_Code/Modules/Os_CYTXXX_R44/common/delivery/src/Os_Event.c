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
**  SRC-MODULE: Os_Event.c                                                    **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS                                                    **
**                                                                            **
**  PURPOSE   : Provision of Event functionality.                             **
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
**           26-Apr-2023   SH.Yoo           Jira CP44-2097                    **
**                                          Jira CP44-2028                    **
**                                          Jira CP44-1988                    **
** 1.3.12.0  09-Mar-2023   TanHX            Jira CP44-1335                    **
** 1.3.9.1   23-Jun-2022   KhanhPQ8         Jira CP44-287                     **
** 1.3.0     20-Aug-2021   DatNXT           R44-Redmine #18022                **
** 1.0.6.0   23-Mar-2021   Thao             Redmine #18032                    **
** 1.0.2     14-Sep-2020   TamNN1           R44-Redmine #15236 Fixed warning  **
**                                          when Compile with SIT and SQT     **
** 1.0.1     14-Aug-2020   Thao             R44-Redmine #13463                **
**                                          Add SRS Traceability              **
** 1.0.0     15-Dec-2019   Paul             R44-Redmine #1505 Initial version **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-begin MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
/* polyspace-begin MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os_InternalTypes.h"     /* Os InternalTypes header file */
#include "Os_PortTypes.h"         /* Os PortTypes header file */
#include "Os_Ram.h"               /* Os Ram header file */
#include "Os_Kernel.h"            /* Os Kernel header file */
#include "Os_Event.h"             /* Os Event header file */
#include "Os_Error.h"             /* Os Error header file */
#if (OS_INTERNAL_RESOURCE_COUNT > OS_PRE_ZERO)
#include "Os_Resource.h"          /* Os Resource header file */
#endif
#if (OS_TIMING_PROTECTION == STD_ON)
#include "Os_TimingProtection.h"  /* Os TimerProtection header file */
#endif
#if (OS_MEMORY_PROTECTION == STD_ON)
#include "Os_Application.h"       /* Os Application header file */
#endif
#if (OS_MULTICORE == STD_ON)
#include "Os_MulticoreMessage.h"
#endif
#include "Os_SystemCallTable.h"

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

/*******************************************************************************
** Function Name        : Os_DoSetEvent                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to Set the events              **
**                        of task <TaskID> according to the event mask <Mask> **
**                        Calling SetEvent causes the task <TaskID> to be     **
**                        transferred to the ready state, if it was waiting   **
**                        for at least one of the events specified in <Mask>. **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : LpStaticTask, Mask, LblRemoteCall                   **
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
**                        Os_GpLinkTask, Os_GpStaticTask, Os_GblInterCoreInt, **
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_StartTimeFrame(),                                **
**                        Os_TaskPreemptionHook(),                            **
**                        Os_ScheduleService(),                               **
**                        Os_InsertTask(),                                    **
**                        Os_TaskReleaseHook(), Os_MemSet                     **
*******************************************************************************/
/* polyspace +4 CODE-METRIC:level [Justified:Low] "the maximum depth of nesting of control flow structures in a function is justified" */
/* polyspace +3 CODE-METRIC:calls [Justified:Low] "The number of callees of a function is justified"*/
/* polyspace +3 MISRA-C3:8.13 [Justified:Medium] "EventMaskType is possible integer or pointer" */
#if (OS_EVENT == STD_ON)
FUNC(StatusType, OS_CODE) Os_DoSetEvent
(TaskType TaskID, EventMaskType Mask, boolean LblRemoteCall)
{
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  P2VAR(Tdd_Os_LinkTask, AUTOMATIC, OS_VAR) LpCurrentLink;
  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  boolean LblIsWaitingEventIncoming;
  boolean LblIsWaitingEventRefreshed;
  LblIsWaitingEventIncoming = OS_FALSE;
  LblIsWaitingEventRefreshed = OS_FALSE;

  LpStaticTask = &Os_GaaStaticTask[TaskID];
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  #if (OS_SCALABILITY_CLASS > OS_SC2)
  /* Check whether the requested application is accessible */
  OS_CHECK_TASK_APPLICATION_ACCESS_CROSS_CORE(&LenStatusReturn, \
                                         LpStaticTask->ddTaskId, LblRemoteCall);
  #else
  OS_UNUSED(LblRemoteCall);
  #endif /* End of (OS_SCALABILITY_CLASS > OS_SC2) */
  /* Check the task is not in the SUSPENDED state */
  OS_CHECK_SUSPENDED_TASK_ERROR(LpStaticTask->ddTaskId, &LenStatusReturn);
  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn == E_OK)
  #endif
  {
    /* Get the pointer to RAM Task */
    LpTask = LpStaticTask->pTask;
    if ((LpTask->ddEventWait & Mask) != 0)
    {
      LblIsWaitingEventIncoming = OS_TRUE;
    }


    /* Cross check the event the task is waiting for and the incoming event */
    if (LblIsWaitingEventIncoming == OS_TRUE)
    {
      /* Check whether task is in the WAITING state */
      if (LpTask->ddState == WAITING)
      {
        #if (OS_TASK_TP_TF == STD_ON)
        /* Check if task is invoked after the expiry of time frame */
        Os_StartTimeFrame(LpStaticTask);
        #endif
        #if (OS_MULTICORE == STD_ON)
        /* GetCoreID into local variable */
        OS_CORE_ID = LpStaticTask->ddCoreId;
        #endif

        /* Check if task to be activated is higher priority task */
        if (LpStaticTask->ucBasePriority >
            (uint8)Os_GpLinkTask[OS_CORE_ID]->scPriority)
        {
          #if (OS_POSTTASK_HOOK == STD_ON)
          /* Process PostTaskHook */
          /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          OS_PROCESS_POSTTASKHOOK();
          /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          #endif
          /* Take Link list into a local variable */
          LpCurrentLink = LpStaticTask->pLinkTask;
          /* Update the task link list*/
          LpCurrentLink->pLinkList = Os_GpLinkTask[OS_CORE_ID];
          /* Update Os_GpLinkTask */
          Os_GpLinkTask[OS_CORE_ID] = LpCurrentLink;
          /* Call Function to Switch context of old task with new task */
          Os_GpStaticTask[OS_CORE_ID]->pTask->ddState = READY;
          #if (OS_PROFILING_HOOK == STD_ON)
          /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          Os_TaskPreemptionHook(OS_CORE_ID, Os_GpStaticTask[OS_CORE_ID]->ddTaskId);
          /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
          #endif

          #if (OS_USE_ARTI == STD_ON)
          if( (Os_GpStaticTask[OS_CORE_ID]->usType == OS_TASK_BASIC) || (Os_GpStaticTask[OS_CORE_ID]->usType == OS_TASK_EXTENDED) )
          {
            /* The TASK state changes from RUNNING to READY */            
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
        } /* End of if (LpStaticTask->ucBasePriority > */
        else
        {
          /* Insert Task in Queue */
          Os_InsertTask(LpStaticTask);
        }
        /* Set the state to READY state */
        LpTask->ddState = OS_READY_AND_WAITING;
        #if (OS_PROFILING_HOOK == STD_ON)
        /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        Os_TaskReleaseHook(OS_CORE_ID, TaskID);
        /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
        #endif

        #if (OS_USE_ARTI == STD_ON)
        if( (LpStaticTask->usType == OS_TASK_BASIC) || (LpStaticTask->usType == OS_TASK_EXTENDED) )
        {
          /* The TASK state changes from WAITING to OS_READY_AND_WAITING */
          /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
          ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Release, LpStaticTask->ddTaskId);
          /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
          /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
        }
        #endif /* End of if (OS_USE_ARTI == STD_ON) */
        
      } /* End of if (LpTask->ddState == WAITING) */
      /* Reset the Eventwait of the running task to Zero */
      LblIsWaitingEventRefreshed = OS_TRUE;
    } /* End of if (LblIsWaitingEventIncoming == OS_TRUE) */

    /* Merge the incoming event mask with the old one */
    if (LblIsWaitingEventRefreshed == OS_TRUE)
    {
      LpTask->ddEventWait = OS_ZERO;
    }

    LpTask->ddEventSet |= Mask;
  }

  /* Return The value */
  return (LenStatusReturn);
}
#endif /* End of if (OS_EVENT == STD_ON) */

/*******************************************************************************
** Function Name        : Os_DoGetEvent                                       **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service returns the current state of all       **
**                        event bits of the task.                             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskID                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : EventMaskRefType Event                              **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        None                                                **
*******************************************************************************/
#if (OS_EVENT == STD_ON)
FUNC(StatusType, OS_CODE) Os_DoGetEvent(TaskType TaskID, EventMaskRefType Event)
{
  StatusType LenStatusReturn;

  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check the task is not in the SUSPENDED state */
  OS_CHECK_SUSPENDED_TASK_ERROR(TaskID, &LenStatusReturn);
  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn == E_OK)
  #endif
  {
    /* Get the Event of Current Task */
    /* polyspace +2 MISRA-C3:D4.14 [Justified:Low] "ptr Event have been checked before using" */
    *Event = (&Os_GaaStaticTask[TaskID])->pTask->ddEventSet;
  }
  return LenStatusReturn;
}
#endif /* End of if (OS_EVENT == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernSetEvent                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to Set the events              **
**                        of task <TaskID> according to the event mask <Mask> **
**                        Calling SetEvent causes the task <TaskID> to be     **
**                        transferred to the ready state, if it was waiting   **
**                        for at least one of the events specified in <Mask>. **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskType TaskID, EventMaskType Mask                 **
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
**                        Os_SendSetEvent(), Os_DoSetEvent()                  **
*******************************************************************************/
#if (OS_EVENT == STD_ON)
/* polyspace +1 CODE-METRICS:PATH [Not a defect:Low] "The display of specific values of the number of paths is justified" */
FUNC(StatusType, OS_CODE) Os_KernSetEvent(TaskType TaskID, EventMaskType Mask)
{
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
  OS_CHECK_E_OS_CALLEVEL(SETEVENT, LenStatusReturn);

  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  /* Check the task is an extended one  */
  OS_CHECK_NOT_EXTENDED_TASK_ERROR(TaskID, LenStatusReturn);
  /* Check whether the current application can access the task */
  OS_CHECK_TASK_APPLICATION_ACCESS_SELF_CORE(&LenStatusReturn, TaskID);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    #if (OS_MULTICORE == STD_ON)
    /* Get the pointer to static task */
    LpStaticTask = &Os_GaaStaticTask[TaskID];
    /* Check if new task belongs to same core */
    if (LpStaticTask->ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendSetEvent to schedule task on respective core */
      LenStatusReturn = Os_SendSetEvent(LpStaticTask, Mask);
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Call Os_DoSetEvent and get the return value */
      LenStatusReturn = Os_DoSetEvent(TaskID, Mask, OS_FALSE);
    }
  } /* End of if (LenStatusReturn == E_OK) */

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store the service ID of SetEvent */
    OS_STORE_SERVICE(OSServiceId_SetEvent);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Store the parameter 2 - Mask */
    OS_STORE_PARAM2_MASK(Mask);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of if (LenStatusReturn != E_OK) */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return The value */
  return (LenStatusReturn);
} /* End of SetEvent(TaskType TaskID, EventMaskType Mask) */
#endif /* End of if (OS_EVENT == STD_ON) */
/*******************************************************************************
** Function Name        : Os_KernSetEventAsyn                                 **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service is used to Set the events              **
**                        of task <TaskID> according to the event mask <Mask> **
**                        Calling SetEvent causes the task <TaskID> to be     **
**                        transferred to the ready state, if it was waiting   **
**                        for at least one of the events specified in <Mask>. **
**                                                                            **
** Sync/Async           : Asynchronous                                        **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : TaskType TaskID, EventMaskType Mask                 **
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
**                        Os_SendAsynFunc(), Os_DoSetEvent()                  **
*******************************************************************************/
#if (OS_EVENT == STD_ON)
/* polyspace +1 CODE-METRICS:PATH [Not a defect:Low] "The display of specific values of the number of paths is justified" */
FUNC(void, OS_CODE) Os_KernSetEventAsyn(TaskType TaskID, EventMaskType Mask)
{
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
  OS_CHECK_E_OS_CALLEVEL(SETEVENTASYN, LenStatusReturn);
  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  /* Check the task is an extended one  */
  OS_CHECK_NOT_EXTENDED_TASK_ERROR(TaskID, LenStatusReturn);
  /* Check whether the current application can access the task */
  OS_CHECK_TASK_APPLICATION_ACCESS_SELF_CORE(&LenStatusReturn, TaskID);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    #if (OS_MULTICORE == STD_ON)
    /* Get the pointer to static task */
    LpStaticTask = &Os_GaaStaticTask[TaskID];
    /* Check if new task belongs to same core */
    if (LpStaticTask->ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendAsynFunc to schedule task on respective core */
      Os_SendAsynFunc(TaskID, Mask);
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Call Os_DoSetEvent and get the return value */
      LenStatusReturn = Os_DoSetEvent(TaskID, Mask, OS_FALSE);
    }
  } /* End of if (LenStatusReturn == E_OK) */

  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store the service ID of SetEventAsyn */
    OS_STORE_SERVICE(OSServiceId_SetEventAsyn);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Store the parameter 2 - Mask */
    OS_STORE_PARAM2_MASK(Mask);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of if (LenStatusReturn != E_OK) */
  #else
  OS_UNUSED(LenStatusReturn);
  #endif /* End of if (OS_STATUS == EXTENDED) */
} /* End of SetEvent(TaskType TaskID, EventMaskType Mask) */
#endif /* End of if (OS_EVENT == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernClearEvent                                   **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The events of the extended task calling ClearEvent  **
**                        are cleared according to the event mask <Mask>.     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : EventMaskType Mask                                  **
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
**                        None                                                **
*******************************************************************************/
#if (OS_EVENT == STD_ON)
FUNC(StatusType, OS_CODE) Os_KernClearEvent(EventMaskType Mask)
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
  /* Check for call from call level */
  OS_CHECK_E_OS_CALLEVEL(CLEAREVENT, LenStatusReturn);
  /* Check that the calling task is an extended one */
  OS_CHECK_NOT_EXTENDED_RUNNING_ERROR(LenStatusReturn);

  /* Check whether status return is E_OK */
     
  if ((LenStatusReturn == E_OK) 
  #if(OS_STATUS != EXTENDED)
  /* And check that the if calling task is an extended one 
   * The check is not done in macro OS_CHECK_NOT_EXTENDED_RUNNING_ERROR() if OS_STATUS is STANDARD 
   * so we have to do that check here if OS_STATUS is STANDARD */ 
      && (Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].usType != OS_TASK_BASIC)
  #endif /* End of if (OS_STATUS != EXTENDED) */
    )
  {
    /* Clear the Event */
    Os_GpStaticTask[OS_CORE_ID]->pTask->ddEventSet &= (EventMaskType)(~Mask);
  } /* End of if (LenStatusReturn == E_OK) */
  #if (OS_STATUS == EXTENDED)
  else
  {
    /* Store service ID of ClearEvent */
    OS_STORE_SERVICE(OSServiceId_ClearEvent);
    /* Store the parameter 1 - Mask */
    OS_STORE_PARAM1_MASK(Mask);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of else */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return The value */
  return (LenStatusReturn);
} /* End of ClearEvent(EventMaskType Mask) */
#endif /* End of if (OS_EVENT == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernGetEvent                                     **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : This service returns the current state of all       **
**                        event bits of the task.                             **
**                                                                            **
** Sync/Async           : NA                                                  **
**                                                                            **
** Re-entrancy          : Re-entrant                                          **
**                                                                            **
** Input Parameters     : TaskType TaskID, EventMaskRefType Event             **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : EventMaskRefType Event                              **
**                                                                            **
** Return parameter     : StatusType                                          **
**                                                                            **
** Preconditions        : StartOS() function should be called                 **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                        Os_GaaStaticTask                                    **
**                                                                            **
**                        Function(s) invoked    :                            **
**                        Os_SendGetEvent(), Os_DoGetEvent()                  **
*******************************************************************************/
#if (OS_EVENT == STD_ON)
FUNC(StatusType, OS_CODE) Os_KernGetEvent(TaskType TaskID,
                                                         EventMaskRefType Event)
{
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
  OS_CHECK_E_OS_CALLEVEL(GETEVENT, LenStatusReturn);
  /* Check whether TaskID is greater than number of task count */
  OS_CHECK_TASK_ID_ERROR(TaskID, LenStatusReturn);
  /* Check the task is an extended one */
  OS_CHECK_NOT_EXTENDED_TASK_ERROR(TaskID, LenStatusReturn);
  /* Check for NULL_PTR */
  OS_CHECK_NULL_PTR(Event, LenStatusReturn);

  /* Check whether status return is E_OK */
  if (LenStatusReturn == E_OK)
  {
    #if (OS_MULTICORE == STD_ON)
    /* Store the static task corresponding to TaskID in local pointer */
    LpStaticTask = &Os_GaaStaticTask[TaskID];
    /* Check if new task belongs to same core */
    if (LpStaticTask->ddCoreId != OS_CORE_ID)
    {
      /* Call Os_SendGetEvent to get event on respective core */
      LenStatusReturn = Os_SendGetEvent(TaskID, Event);
    } /* End of if (LpStaticTask->ddCoreId != OS_CORE_ID) */
    else
    #endif /* End of if (OS_MULTICORE == STD_ON) */
    {
      /* Call Os_DoGetEvent and get the return value */
      LenStatusReturn = Os_DoGetEvent(TaskID, Event);
    }
  } /* End of if (LenStatusReturn == E_OK) */
  #if (OS_STATUS == EXTENDED)
  if (LenStatusReturn != E_OK)
  {
    /* Store the service ID of GetEvent */
    OS_STORE_SERVICE(OSServiceId_GetEvent);
    /* Store the parameter 1 - TaskID */
    OS_STORE_PARAM1_TASKID(TaskID);
    /* Store the parameter 2 - Event */
    OS_STORE_PARAM2_EVENT(Event);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of if (LenStatusReturn != E_OK) */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return The value */
  return (LenStatusReturn);
} /* End of GetEvent(TaskType TaskID, EventMaskRefType Event) */
#endif /* End of if (OS_EVENT == STD_ON) */

/*******************************************************************************
** Function Name        : Os_KernWaitEvent                                    **
**                                                                            **
** Service ID           : NA                                                  **
**                                                                            **
** Description          : The state of the calling task is set to waiting     **
**                        unless at least one of the events specified         **
**                        in <Mask> has already been set.                     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non Re-entrant                                      **
**                                                                            **
** Input Parameters     : EventMaskType Mask                                  **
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
**                        Os_ReleaseInternalResource(),                       **
**                        Os_TaskWaitingHook(),                               **
**                        Os_ScheduleService(),                               **
**                        Os_StartTimeFrame(),                                **
**                        Os_MemCopy()                                        **
*******************************************************************************/
#if (OS_EVENT == STD_ON)
/* polyspace +2 CODE-METRIC:calls [Justified:Low] "the number of callees of a function is justified" */
/* polyspace +1 CODE-METRICS:PATH [Not a defect:Low] "The display of specific values of the number of paths is justified" */
FUNC(StatusType, OS_CODE) Os_KernWaitEvent(EventMaskType Mask)
{
  #if (OS_INTERNAL_RESOURCE_COUNT > OS_PRE_ZERO)
  P2CONST(Tdd_Os_StaticTask, AUTOMATIC, OS_CONST) LpStaticTask;
  #endif

  P2VAR(Tdd_Os_Task, AUTOMATIC, OS_VAR) LpTask;
  StatusType LenStatusReturn;
  #if (OS_MULTICORE == STD_ON)
  CoreIDType OS_CORE_ID;
  #endif
  boolean LblHasWaitingEventNotSet;
  LblHasWaitingEventNotSet = OS_FALSE;

  /* Get The coreID */
  OS_GET_CORE_ID(OS_CORE_ID);
  /* Set the return status value to "E_OK" */
  LenStatusReturn = E_OK;
  /* Check whether interrupts are not disabled by user */
  OS_CHECK_INTERRUPT_LOCK(&LenStatusReturn);
  /* Check for call level */
  OS_CHECK_E_OS_CALLEVEL(WAITEVENT, LenStatusReturn);
  /* Check the calling task is an extended one */
  OS_CHECK_NOT_EXTENDED_RUNNING_ERROR(LenStatusReturn);
  /* Check the task does not occupied resource(s) */
  OS_CHECK_RUNNING_OWNS_REZ_ERROR(LenStatusReturn);
  /* Check the task does not own a spinlock */
  OS_CHECK_RUNNING_OWNS_SPINLOCK_ERROR(LenStatusReturn);

  /* Check whether status return is E_OK */
  if ((LenStatusReturn == E_OK) 
  #if(OS_STATUS != EXTENDED)
  /* And check that the if calling task is an extended one 
   * The check is not done in macro OS_CHECK_NOT_EXTENDED_RUNNING_ERROR() if OS_STATUS is STANDARD 
   * so we have to do that check here if OS_STATUS is STANDARD */ 
      && (Os_GaaStaticTask[Os_GpLinkTask[OS_CORE_ID]->ddTaskID].usType != OS_TASK_BASIC)
  #endif /* End of if (OS_STATUS != EXTENDED) */
    )
  {
    #if (OS_INTERNAL_RESOURCE_COUNT > OS_PRE_ZERO)
    LpStaticTask = Os_GpStaticTask[OS_CORE_ID];
    /* Release the internal resource */
    Os_ReleaseInternalResource(LpStaticTask);
    #endif

    /* Take Task in local variable */
    LpTask = Os_GpStaticTask[OS_CORE_ID]->pTask;
    /* Get the value of Mask into EventWait of running task */
    LpTask->ddEventWait = Mask;

    if ((LpTask->ddEventSet & Mask) != OS_ZERO)
    {
      LblHasWaitingEventNotSet = OS_TRUE;
    }

    /* Check one of the event to wait is not already set */
    if (LblHasWaitingEventNotSet != OS_TRUE)
    {
      #if (OS_POSTTASK_HOOK == STD_ON)
      /* Process PostTaskHook */
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      OS_PROCESS_POSTTASKHOOK();
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      #endif

      /* Put the running task into the WAITING state */
      LpTask->ddState = WAITING;
      #if (OS_PROFILING_HOOK == STD_ON)
      /* polyspace-begin MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      Os_TaskWaitingHook(OS_CORE_ID, Os_GpStaticTask[OS_CORE_ID]->ddTaskId);
      /* polyspace-end MISRA-C3:2.2 [Justified:Low] "The content of external API which will be under user's definition" */
      #endif
      
      #if (OS_USE_ARTI == STD_ON)
      if( (Os_GpStaticTask[OS_CORE_ID]->usType == OS_TASK_BASIC) || (Os_GpStaticTask[OS_CORE_ID]->usType == OS_TASK_EXTENDED) )
      {
        /* The TASK state changes from RUNNING to WAITING */
        /* polyspace-begin MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
        /* polyspace-begin CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
        ARTI_TRACE (NOSUSP, AR_CP_OSARTI_TASK, Os, OS_CORE_ID, OsTask_Wait, Os_GpStaticTask[OS_CORE_ID]->ddTaskId);
        /* polyspace-end CERT-C:EXP30-C [Justified:Low] "The violation does not impact the use cases of the module" */
        /* polyspace-end MISRA-C3:13.2 [Justified:Low] "The violation does not impact the use cases of the module" */
      }
      #endif

      /* Call Function to switch context of old task with new task */
      Os_ScheduleService();
      OS_SAVECONTEXT();
    } /* End of if (LblHasWaitingEventNotSet != OS_TRUE) */
    #if (OS_TASK_TP_TF == STD_ON)
    else
    {
      /* Check if task is invoked after the expiry of time frame */
      Os_StartTimeFrame(Os_GpStaticTask[OS_CORE_ID]);
    } /* End of else */
    #endif /* End of if (OS_TASK_TP_TF == STD_ON) */
  } /* End of if (LenStatusReturn == E_OK) */
  #if (OS_STATUS == EXTENDED)

  if (LenStatusReturn != E_OK)
  {
    /* Store service ID of WaitEvent */
    OS_STORE_SERVICE(OSServiceId_WaitEvent);
    /* Store the parameter 1 - Mask */
    OS_STORE_PARAM1_MASK(Mask);
    /* Report an error to error hook */
    OS_PROCESS_ERROR(LenStatusReturn);
  } /* End of if (LenStatusReturn != E_OK) */
  #endif /* End of if (OS_STATUS == EXTENDED) */

  /* Return The value */
  return (LenStatusReturn);
} /* End of WaitEvent(EventMaskType Mask) */
#endif /* End of if (OS_EVENT == STD_ON) */

#define OS_STOP_SEC_CODE_ASIL_D_GLOBAL
#include "MemMap.h"

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                  **
*******************************************************************************/
/* polyspace-end MISRA-C3:20.1 [Justified:Low] "see SWS_MemMap_00003 of AUTOSAR" */
/* polyspace-end MISRA-C3:D4.1 [Justified:Low] "Ptr points to a valid value and code is verified manually" */
/* polyspace-end MISRA-C3:18.1 [Justified:Low] "Array index has been configured inside bounds and code is verified manually" */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

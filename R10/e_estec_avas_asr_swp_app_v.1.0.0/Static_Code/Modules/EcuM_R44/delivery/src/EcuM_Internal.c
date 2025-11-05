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
**  SRC-MODULE: EcuM_Internal.c                                               **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR EcuM Module                                           **
**                                                                            **
**  PURPOSE   : Internal Functionality implementation of EcuM                 **
**              EcuM_SearchMode                                               **
**              EcuM_SearchShutdownCause                                      **
**              EcuM_SearchWakeupSource                                       **
**              EcuM_SearchGoDownUser                                         **
**              EcuM_SearchAlarmClockUser                                     **
**              EcuM_ValidationProtocol                                       **
**              EcuM_OsWaitEvent                                              **
**              EcuM_OsSetEvent                                               **
**              EcuM_GoSleepSeq                                               **
**              EcuM_ClearAlarm                                               **
**              EcuM_WakeupRestartSeq                                         **
**              EcuM_CheckResetReason                                         **
**              EcuM_WakeUpReactSeq                                           **
**              EcuM_CheckSlaveSleep                                          **
**              EcuM_PollSeq                                                  **
**              EcuM_GetGptTicks                                              **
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
** 2.0.2_HF1 26-Jul-2025   Hyeonseok Park   CP44STD-4218                      **
** 2.0.1     15-Jan-2025   Hongsuk Kim      CP44_15295                        **
** 2.0.0     31-Dec-2024   Hongsuk Kim      CP44_12046                        **
** 1.2.6     14-May-2024   Hongsuk Kim      CP44-3237,7392                    **
** 1.2.0     04-Oct-2022   TriBD            R44_2021 #27878                   **
** 1.1.6     10-Aug-2022   Manje Woo        CP44-727                          **
** 1.1.5     15-Mar-2022   TriBD            R44_2021 #24753                   **
** 1.1.4     17-Jan-2022   TriBD            R44_2021 #20832                   **
** 1.1.0     22-Mar-2021   TinhPV3          R44_2021 #17960                   **
** 1.0.1     05-Mar-2021   TinhPV3          R44_2021 #17961                   **
** 0.0.3     30-Jul-2020   ThiNT8           R44-Redmine #655, #14588          **
** 0.0.2     07-Apr-2020   LocLT5           R44-Redmine #655, #8670           **
** 0.0.1     14-Feb-2020   ThangMA          R44-Redmine #655, #8668           **
*******************************************************************************/

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "EcuM.h"
#include "EcuM_Internal.h"
#include "EcuM_Ram.h"

#include "Rte_EcuM.h"
#include "SchM_EcuM.h"
#include "BswM_EcuM.h"
#include "BswM.h"
#include "Mcu.h"
#include "Os.h"
#include "Rte_Main.h"

#if (ECUM_MULTI_CORE_SUPPORT == STD_ON)
#include "Os_PortTypes.h"
#endif

#if (ECUM_ALARM_CLOCK_PRESENT == STD_ON)
#include "Gpt.h"
#endif

#if (ECUM_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

/*******************************************************************************
**                        Global Data                                         **
*******************************************************************************/

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define ECUM_START_SEC_CODE
#include "MemMap.h"
/*******************************************************************************
** Function Name        : EcuM_SearchMode                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching index corresponding to a specific mode**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : mode                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpModeIdx                                           **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_SleepModes, EcuM_ShutdownCauseTarget,        **
**                          EcuM_ResetModeId                                  **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(boolean, ECUM_CODE) EcuM_SearchMode(P2VAR(uint8, AUTOMATIC, ECUM_DATA) lpModeIdx, EcuM_ShutdownModeType mode)
{
  uint8 modeIndex;

  /* variable to break the FOR loop */
  boolean lblSearchResult;

  /* Set the search result flag to FALSE */
  lblSearchResult = FALSE;

  /* Check the mode by linear search */
  if (ECUM_SHUTDOWN_TARGET_SLEEP == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
  {
    /* Set the initial value */
    *lpModeIdx = ECUM_NO_OF_SLEEPMODES;

    for (modeIndex = (uint8)ECUM_ZERO; ((modeIndex < ECUM_NO_OF_SLEEPMODES) && (lblSearchResult == FALSE)); modeIndex++)
    {
      /* Is 'mode' matches with the configured SleepMode */
      if (EcuM_SleepModes[modeIndex].SleepModeId == mode)
      {
        /* Set the search result flag to TRUE */
        lblSearchResult = TRUE;

        /* Update index for Request Array index */
        *lpModeIdx      = modeIndex;
      }
    }
  }
  /* polyspace +1 RTE:UNR [Not a defect:Low] "The value of SelectShutdownTarget shall can change to RESET value by EcuM_SelectShutdownTarget method" */
  else if (ECUM_SHUTDOWN_TARGET_RESET == EcuM_ShutdownCauseTarget.SelectShutdownTarget)
  {
    /* Set the initial value */
    *lpModeIdx = ECUM_NO_OF_RESETMODES;

    for (modeIndex = (uint8)ECUM_ZERO; ((modeIndex < ECUM_NO_OF_RESETMODES) && (lblSearchResult == FALSE)); modeIndex++)
    {
      /* Is 'mode' matches with the configured ResetMode */
      if (EcuM_ResetModeId[modeIndex] == mode)
      {
        /* Set the search result flag to TRUE */
        lblSearchResult = TRUE;

        /* Update index for Request Array index */
        *lpModeIdx      = modeIndex;
      }
    }
  }
  else
  /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
  {
    /* do nothing  */
  }

  /* Return TRUE if found else FALSE */
  return (lblSearchResult);
}

/*******************************************************************************
** Function Name        : EcuM_SearchShutdownCause                            **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching index corresponding to a specific     **
**                         ShutdownCause                                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : target                                              **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpCauseIdx                                          **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ShutdownCauseId                              **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(boolean, ECUM_CODE)
EcuM_SearchShutdownCause(P2VAR(uint8, AUTOMATIC, ECUM_DATA) lpCauseIdx, EcuM_ShutdownCauseType target)
{
  uint8 causeIndex;

  /* variable to break the FOR loop */
  boolean searchResult;

  /* Set the search result flag to FALSE */
  searchResult = FALSE;

  /* Set the initial value */
  /* polyspace-begin RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */
  *lpCauseIdx  = (uint8)
      ECUM_NO_OF_SHUTDOWNCAUSE; /* polyspace MISRA-C3:D4.14 [Not a defect:Low] "The pointer has checked for not NULL." */
  /* polyspace-end RTE:IDP [Not a defect:Low] "The pointer has checked for not NULL." */

  /* Check the ShutdownCause by linear search */
  for (causeIndex = (uint8)ECUM_ZERO; ((causeIndex < ECUM_NO_OF_SHUTDOWNCAUSE) && (searchResult == FALSE));
       causeIndex++)
  {
    /* Is 'ShutdownCause' matches with the configured ShutdownCause */
    if (EcuM_ShutdownCauseId[causeIndex] == target)
    {
      /* Set the search result flag to TRUE */
      searchResult = TRUE;

      /* Update index for Request Array Index */
      *lpCauseIdx  = causeIndex;
    }
  }

  /* Return TRUE if found else FALSE */
  return (searchResult);
}

/*******************************************************************************
** Function Name        : EcuM_SearchWakeupSource                             **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching index corresponding to a specific user**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : WakeupSource                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpSourceIdx                                         **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_WakeupSource                                 **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(boolean, ECUM_CODE)
EcuM_SearchWakeupSource(P2VAR(uint8, AUTOMATIC, ECUM_DATA) lpSourceIdx, EcuM_WakeupSourceType WakeupSource)
{
  uint8 sourceIndex;

  /* variable to break the FOR loop */
  boolean searchResult;
  /* variables to store the number of wakeup source */
  uint8 noOfWakeupSource;

  /* Set the search result flag to FALSE */
  searchResult     = FALSE;
  /* set number of wakeup source */
  noOfWakeupSource = (uint8)ECUM_NO_OF_WAKEUPSOURCES;
  /* Set the initial value */
  *lpSourceIdx     = noOfWakeupSource;

  /* Check the WakeupSource by linear search */
  for (sourceIndex = (uint8)ECUM_ZERO; ((sourceIndex < ECUM_NO_OF_WAKEUPSOURCES) && (searchResult == FALSE));
       sourceIndex++)
  {
    /* Is 'WakeupSource' matches with the configured WakeupSource */
    if ((WakeupSource & EcuM_WakeupSource[sourceIndex].WakeupSourceId) == EcuM_WakeupSource[sourceIndex].WakeupSourceId)
    {
      /* Set the search result flag to TRUE */
      searchResult = TRUE;

      /* Update index for Request Array Index */
      *lpSourceIdx = sourceIndex;
    }
  }

  /* Return TRUE if found else FALSE */
  return (searchResult);
}

/*******************************************************************************
** Function Name        : EcuM_SearchGoDownUser                               **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching index corresponding to a specific user**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpGoDownUserIdx                                     **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_GoDownAllowedUser                            **
**                        Function(s) invoked    :                            **
*******************************************************************************/
/* polyspace +1 MISRA-C3:8.13 [Not a defect:Low] "The parameters pointer type conform to AUTOSAR R4.4.0 specfication" */
FUNC(boolean, ECUM_CODE) EcuM_SearchGoDownUser(P2VAR(uint8, AUTOMATIC, ECUM_DATA) lpGoDownUserIdx, EcuM_UserType user)
{
  /* variable to break the FOR loop */
  boolean searchResult;

  /* Set the search result flag to FALSE */
  searchResult = FALSE;

#if (ECUM_ZERO != ECUM_NO_OF_GODOWNUSERS)
  uint8 godownIndex;

  /* Set the initial value */
  *lpGoDownUserIdx = ECUM_NO_OF_GODOWNUSERS;

  /* Check the user by linear search */
  for (godownIndex = (uint8)ECUM_ZERO; ((godownIndex < ECUM_NO_OF_GODOWNUSERS) && (searchResult == FALSE));
       godownIndex++)
  {
    /* Is 'user' matches with the configured users */
    if (EcuM_GoDownAllowedUser[godownIndex] == user)
    {
      /* Set the search result flag to TRUE */
      searchResult     = TRUE;

      /* Update index for Request Array Index */
      *lpGoDownUserIdx = godownIndex;
    }
  }
#else
  ECUM_UNUSED_PTR(lpGoDownUserIdx);
  ECUM_UNUSED(user);
#endif

  /* Return TRUE if found else FALSE */
  return (searchResult);
}

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
/*******************************************************************************
** Function Name        : EcuM_SearchAlarmClockUser                           **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching index corresponding to a specific user**
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : user                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpAlarmUserIdx                                      **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_AlarmClock                                   **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(boolean, ECUM_CODE)
EcuM_SearchAlarmClockUser(P2VAR(uint8, AUTOMATIC, ECUM_DATA) lpAlarmUserIdx, EcuM_UserType user)
{
  uint8 alarmIndex;

  /* variable to break the FOR loop */
  boolean searchResult;

  /* Set the search result flag to FALSE */
  searchResult    = FALSE;

  /* Set the initial value */
  *lpAlarmUserIdx = ECUM_NO_OF_ALARMS;

  /* Check the user by linear search */
  for (alarmIndex = (uint8)ECUM_ZERO; ((alarmIndex < ECUM_NO_OF_ALARMS) && (searchResult == FALSE)); alarmIndex++)
  {
    /* Is 'user' matches with the configured users */
    if (EcuM_AlarmClock[alarmIndex].User == user)
    {
      /* Set the search result flag to TRUE */
      searchResult    = TRUE;

      /* Update index for Request Array Index */
      *lpAlarmUserIdx = alarmIndex;
    }
  }

  /* Return TRUE if found else FALSE */
  return (searchResult);
}
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

/*******************************************************************************
** Function Name        : EcuM_ValidationProtocol                             **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching a validated Wakeup Source             **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant, Non-Interruptible                    **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_PendingWakeupEvents, EcuM_State,             **
**                          EcuM_WakeupSource                                 **
**                        Function(s) invoked    :                            **
**                          EcuM_CheckValidation, BswM_EcuM_CurrentState      **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_ValidationProtocol(void)
{
  /* Local variable for wakeup sources */
  EcuM_WakeupSourceType wakeupSources;
  uint8 i;

  EcuM_State = ECUM_STATE_WAKEUP_VALIDATION;
  BswM_EcuM_CurrentState(EcuM_State);

  /* Loop FOR all configured wakeup sources */
  for (i = (uint8)ECUM_ZERO; i < ECUM_NO_OF_WAKEUPSOURCES; i++)
  {
    wakeupSources = EcuM_WakeupSource[i].WakeupSourceId;

    /* Is wakeup source pending */
    if (((EcuM_PendingWakeupEvents & wakeupSources) == wakeupSources))
    {
      /* Invoke callout for wakeup validation */
      EcuM_CheckValidation(wakeupSources);
    }
  }
}

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
/*******************************************************************************
** Function Name        : EcuM_OsWaitEvent                                    **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : It is invoked by master core for all slave core     **
**                        for the synchronized shutdown.                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_OsTask, EcuM_WaitingTaskId, EcuM_EventMask   **
**                        Function(s) invoked    :                            **
**                          GetEvent, ClearEvent                              **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:calls [Justified:Low] "This function should consider the conditions defined in the specification" */
/* polyspace +1 CODE-METRIC:level [Justified:Low] "This function should consider the conditions defined in the specification" */
FUNC(void, ECUM_CODE) EcuM_OsWaitEvent(void)
{
#if (ECUM_ZERO != ECUM_LOOP_COUNT_MAX)
  volatile uint32 loopCount;
#endif

  uint8 eventIdx;
  uint8 taskIdx;
  EventMaskType eventMask;
  EventMaskType waitEventMask;
  EventMaskType eventBit;
  StatusType status;

  eventMask     = (EventMaskType)ECUM_ZERO;
  waitEventMask = (EventMaskType)ECUM_ZERO;

  taskIdx       = (uint8)ECUM_ZERO;
  while (taskIdx < ECUM_NO_OF_OS_TASKS)
  {
    if (EcuM_WaitingTaskId == EcuM_OsTask[taskIdx])
    {
      /* Loop for number of events configured to get eventMask */
      for (eventIdx = (uint8)ECUM_ZERO; eventIdx < ECUM_NO_OF_EVENT_MASKS; eventIdx++)
      {
        /* Get the event mask for the configured events by bitwise OR operation */
        waitEventMask |= EcuM_EventMask[eventIdx];
      }

#if (ECUM_ZERO != ECUM_LOOP_COUNT_MAX)
      loopCount = 0u;
#endif

      while (waitEventMask != (EventMaskType)ECUM_ZERO)
      {
        /* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
        /* If OsResource used(ECUM_STATE_SLEEP), using GetEvent loop */
        status = GetEvent(EcuM_WaitingTaskId, &eventMask);
        /* polyspace +1 MISRA-C3:14.3 [Justified:Medium] "It's required to check the return value from OS during runtime" */
        if (status == (StatusType)E_OK)
        {
          for (eventIdx = (uint8)ECUM_ZERO; eventIdx < ECUM_NO_OF_EVENT_MASKS; eventIdx++)
          {
            eventBit = EcuM_EventMask[eventIdx];

            if ((eventMask & eventBit) == eventBit)
            {
              (void)ClearEvent(eventBit);
              waitEventMask &= (~eventBit);
            }
          }
        } /* @ end if (status == (StatusType)E_OK) */

#if (ECUM_ZERO != ECUM_LOOP_COUNT_MAX)
        /* Fail safe for infinite loop */
        if (loopCount < ECUM_LOOP_COUNT_MAX)
        {
          loopCount++;
        }
        else
        {
          break;
        }
#endif
      } /* end while (waitEventMask != (EventMaskType)ECUM_ZERO) */

      /* Set the condition to come out of while loop */
      taskIdx = ECUM_NO_OF_OS_TASKS;
    } /* @ end if (EcuM_WaitingTaskId == EcuM_OsTask[taskIdx]) */
    else
    {
      taskIdx++;
    }
  } /* end while (taskIdx < ECUM_NO_OF_OS_TASKS) */
}
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
/*******************************************************************************
** Function Name        : EcuM_OsSetEvent                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : It is invoked by slave core                         **
**                        for the synchronized shutdown.                      **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant, Non-Interruptible                    **
**                                                                            **
** Input Parameters     : lddCoreId                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ShutdownMask, EcuM_HaltMask,                 **
**                          EcuM_PollMask, EcuM_EventMask,                    **
**                          EcuM_WaitingTaskId, EcuM_CoreID                   **
**                        Function(s) invoked    :                            **
**                          GetSpinlock(), ReleaseSpinlock(), SetEvent()      **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_OsSetEvent(CoreIdType lddCoreId)
{
  uint8 coreIdx;
  uint8 eventIdx;
  uint8 coreMask;

  coreIdx = (uint8)ECUM_ONE;
  while (coreIdx < ECUM_NO_OF_CORES)
  {
    if (lddCoreId == EcuM_CoreID[coreIdx])
    {
      coreMask = ((uint8)ECUM_ONE << lddCoreId);

      (void)GetSpinlock(ECUM_OS_SPINLOCK);

      EcuM_ShutdownMask &= (~coreMask);
      EcuM_HaltMask &= (~coreMask);
      EcuM_PollMask &= (~coreMask);

      (void)ReleaseSpinlock(ECUM_OS_SPINLOCK);

      eventIdx = coreIdx - (uint8)ECUM_ONE;

      /* Call Os API SetEvent to come out of wait state for each event mask */
      (void)SetEvent(EcuM_WaitingTaskId, EcuM_EventMask[eventIdx]);

      /* Set the condition to come out of while loop */
      coreIdx = ECUM_NO_OF_CORES;
    } /* @ end if (lddCoreId == EcuM_CoreID[coreIdx]) */
    else
    {
      coreIdx++;
    }
  } /* end while (coreIdx < ECUM_NO_OF_CORES) */
}
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */

/*******************************************************************************
** Function Name        : EcuM_GoSleepSeq                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : In the GoSleepseq the ECU Manager module configures **
**                        hardware for the upcoming sleep phase and sets the  **
**                        ECU up for the next wakeup event.                   **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lucSleepModeIndex                                   **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_ShutdownCauseTarget, EcuM_SleepModes         **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, BswM_EcuM_CurrentWakeup,       **
**                          EcuM_EnableWakeupSources                          **
*******************************************************************************/
FUNC(boolean, ECUM_CODE) EcuM_GoSleepSeq(P2VAR(uint8, AUTOMATIC, ECUM_APPL_DATA) lucSleepModeIndex)
{
  EcuM_WakeupSourceType wakeupSources;

  uint8 i;
  uint8 lucWksIndex;

  boolean lblGoSleepResult;
  lblGoSleepResult = FALSE;

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* Local variable for master core result */
  boolean isMasterCore;

  isMasterCore = EcuM_IsMasterCore();
#endif

  i = (uint8)ECUM_ZERO;
  /* Loop for the configured sleep modes */
  while (i < ECUM_NO_OF_SLEEPMODES)
  {
    /* To get the index of the structure array EcuM_SleepModes for current sleep mode */
    if (EcuM_SleepModes[i].SleepModeId == EcuM_ShutdownCauseTarget.SleepMode)
    {
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
      if (TRUE == isMasterCore)
#endif
      {
        /* Loop FOR all configured wakeup sources */
        for (lucWksIndex = (uint8)ECUM_ZERO; lucWksIndex < ECUM_NO_OF_WAKEUPSOURCES; lucWksIndex++)
        {
          wakeupSources = EcuM_WakeupSource[lucWksIndex].WakeupSourceId;

          /* Is wakeup source pending */
          if (((EcuM_SleepModes[i].WakeupSourceMask & wakeupSources) != (uint32)ECUM_ZERO))
          {
            /* Indicate current status of Wakeup source to BswM */
            BswM_EcuM_CurrentWakeup(wakeupSources, ECUM_WKSTATUS_NONE);
          }
        }
      }

      /* Invoke callout to enable wakeup sources configured for this sleep mode */
      EcuM_EnableWakeupSources(EcuM_SleepModes[i].WakeupSourceMask);

      *lucSleepModeIndex = i;

      lblGoSleepResult   = TRUE;

      /* To come out of FOR loop */
      i                  = ECUM_NO_OF_SLEEPMODES;
    } /* @ end if (EcuM_SleepModes[i].SleepModeId == EcuM_ShutdownCauseTarget.SleepMode) */

    i++;
  } /* end while (i < ECUM_NO_OF_SLEEPMODES) */

  return lblGoSleepResult;
}

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
/*******************************************************************************
** Function Name        : EcuM_ClearAlarm                                     **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : It is used to clearing the Alarms corresponding     **
**                        to Master Alarm.                                    **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_AlarmTime, EcuM_MasterAlarm                  **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_ClearAlarm(void)
{
  uint8 alarmIndx;

  /* Enable data protection */
  SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
  /* Clear the master alarm */
  EcuM_MasterAlarm = (uint32)ECUM_ZERO;
  /* Disable data protection  */
  SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

  alarmIndx = (uint8)ECUM_ZERO;
  while (alarmIndx < ECUM_NO_OF_ALARMS)
  {
    /* Enable data protection  */
    SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
    /* Clear the validation timeout array */
    EcuM_AlarmTime[alarmIndx] = (uint32)ECUM_ZERO;
    /* Disable data protection */
    SchM_Exit_EcuM_ALARM_TIME_PROTECTION();
    alarmIndx++;
  }
}
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

/*******************************************************************************
** Function Name        : EcuM_WakeupRestartSeq                               **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : It gives the Wakeup Restart sequence used by EcuM   **
**                        to make the EcuM Up for any wake up event.          **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_SleepModes, EcuM_State                       **
**                        Function(s) invoked    :                            **
**                          EcuM_IsMasterCore, DisableAllInterrupts,          **
**                          Mcu_SetMode, EnableAllInterrupts,                 **
**                          EcuM_GetPendingWakeupEvents,                      **
**                          EcuM_DisableWakeupSources,                        **
**                          BswM_EcuM_CurrentWakeup,                          **
**                          EcuM_AL_DriverRestart, BswM_EcuM_CurrentState     **
*******************************************************************************/
/* polyspace +2 CODE-METRIC:calling [Not a defect:Low] "This is a standarized function for wakeup" */
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "There are a number of locks to avoid data race" */
FUNC(void, ECUM_CODE) EcuM_WakeupRestartSeq(void)
{
  EcuM_WakeupSourceType pendingWakeupEvents;
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  boolean isMasterCore;
  /* Local variable for master core result */
  isMasterCore = EcuM_IsMasterCore();
#endif

#if (ECUM_MCU_NORMAL_MODE_SUPPORT == STD_ON)
  /* Disable all interrupts */
  DisableAllInterrupts();
  /* Set MCU mode as NORMAL */
  Mcu_SetMode(ECUM_MCU_NORMAL_MODE);
  /* Enable all interrupts */
  EnableAllInterrupts();
#endif

  /*
   * Invoke callout to disable all wakeup sources
   * which are configured for the particular sleep mode
   */
  pendingWakeupEvents = EcuM_GetPendingWakeupEvents();
  EcuM_DisableWakeupSources(pendingWakeupEvents);

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  if (TRUE == isMasterCore)
#endif
  {
    /* Initiating Driver Restart */
    /* polyspace +1 MISRA-C3:2.2 [Justified:Medium] "Scope to be implemented by user" */
    EcuM_AL_DriverRestart();
    /* Enable data protection */
    SchM_Enter_EcuM_STATE_PROTECTION();
    /* Update the current state to start up one */
    EcuM_State = ECUM_STATE_STARTUP_ONE;
    /* Disable the data protection */
    SchM_Exit_EcuM_STATE_PROTECTION();
    /* Indicate state change to BswM */
    BswM_EcuM_CurrentState(EcuM_State);
  }
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  else
  /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
  {
    /*
     * MISRA Rule   : 14.2
     * Message      : This statements has no side effects it can be removed.
     * Reason       : The statement is used only to avoid compilation warning.
     * Verification : However, part of the code is verified manually
     *                 and it is not having any impact.
     */

    /* To avoid compilation warning */
  }
#endif
}

/*******************************************************************************
** Function Name        : EcuM_CheckResetReason                               **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : This service checks the reset reason.               **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : ResetReason                                         **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_PendingWakeupEvents, EcuM_WakeupSource,      **
**                          EcuM_ValidatedWakeupEvents                        **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_CheckResetReason(Mcu_ResetType ResetReason)
{
  uint8 i;
  boolean wakeupSourceFlag;

  wakeupSourceFlag = FALSE;

  /* Loop for wakeup source */
  for (i = (uint8)ECUM_ZERO; i < ECUM_NO_OF_WAKEUPSOURCES; i++)
  {
    /* Map reset reason obtained from Mcu to wakeup source */
    if (EcuM_WakeupSource[i].ResetReason == ResetReason)
    {
      wakeupSourceFlag = TRUE;

      /* Is validation required for the wakeup source */
      /* polyspace-begin RTE:UNR [Not a defect:Low] "Configuration change shall make the condition true" */
      if (EcuM_WakeupSource[i].WakeupValidationTimeOut != (uint16)ECUM_ZERO)
      {
        /*
         * Update EcuM_PendingWakeupEvents to remember the wakeup source
         * resulting from the reset reason translation
         */
        EcuM_PendingWakeupEvents |= EcuM_WakeupSource[i].WakeupSourceId;
      }
      /* polyspace-end RTE:UNR [Not a defect:Low] "Configuration change shall make the condition true" */
      else
      {
        /*
         * Update EcuM_ValidatedWakeupEvents to remember the wakeup source
         * resulting from the reset reason translation
         */
        EcuM_ValidatedWakeupEvents |= EcuM_WakeupSource[i].WakeupSourceId;
      }
    } /* @ end if (EcuM_WakeupSource[i].ResetReason == ResetReason) */
  }

  if (wakeupSourceFlag != TRUE)
  {
    /*
     * Update EcuM_ValidatedWakeupEvents to remember the wakeup source
     * resulting from the reset reason translation
     */
    EcuM_ValidatedWakeupEvents |= ECUM_WKSOURCE_RESET;
  }
}

/*******************************************************************************
** Function Name        : EcuM_PollSeq                                        **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : It gives the poll sequence used by the EcuM to      **
**                        check for any pending wakeup event.                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_WakeupSource, EcuM_ValidatedWakeupEvents,    **
**                          EcuM_PendingWakeupEvents                          **
**                        Function(s) invoked    :                            **
**                          EcuM_WakeupRestartSeq, EcuM_ClearAlarm,           **
**                          EcuM_CheckWakeup, EcuM_SleepActivity              **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_PollSeq(void)
{
  /* Local variable for looping */
  uint8 loop;
  uint8 i;

  /* Initialize loop variable */
  loop = (uint8)ECUM_ONE;
  while ((loop != (uint8)ECUM_ZERO)
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
         || (EcuM_AlarmExpired != TRUE)
#endif
  )
  {
    /* Invoke to poll wakeup source */
    /* polyspace +1 MISRA-C3:2.2 [Justified:Medium] "Scope to be implemented by user" */
    EcuM_SleepActivity();
    i = (uint8)ECUM_ZERO;
    /* For all wakeup sources */
    while (i < ECUM_NO_OF_WAKEUPSOURCES)
    {
      /* Check whether polling is set for specific wakeup source */
      /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
      if (EcuM_WakeupSource[i].WakeupSourcePolling == (boolean)ECUM_ONE)
      {
        /* Invoke to poll wakeup source */
        EcuM_CheckWakeup(EcuM_WakeupSource[i].WakeupSourceId);

        if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
        {
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
          /* Clear the alarm */
          EcuM_ClearAlarm();
#endif

          /* Perform wakeup restart sequence */
          EcuM_WakeupRestartSeq();

          /* update with zero to come out of loop */
          loop = (uint8)ECUM_ZERO;
          i    = ECUM_NO_OF_WAKEUPSOURCES;
        } /* @ end if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
           */
      } /* @ end if (EcuM_WakeupSource[i].WakeupSourcePolling == (boolean)ECUM_ONE) */
      else
      {
        loop = (uint8)ECUM_ZERO;
      }
      /* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
      i++;
    }
  }
}

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
/*******************************************************************************
** Function Name        : EcuM_SlaveShutDownOrSleep                           **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : If Multicore support is ON,It gives the poll        **
**                        sequence used by the EcuM to check for any pending  **
**                        wakeup events for slave.                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : lddCoreId                                           **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_HaltMask, EcuM_ShutdownMask, EcuM_PollMask   **
**                          EcuM_ValidatedWakeupEvents,                       **
**                          EcuM_PendingWakeupEvents                          **
**                        Function(s) invoked    :                            **
**                          EcuM_OnGoOffOne, BswM_Deinit, SchM_Deinit         **
**                          EcuM_WakeupRestartSeq, EcuM_GoSleepSeq            **
**                          EcuM_SlaveCoreHaltSequence,                       **
**                          EcuM_SlaveCorePollSequence,                       **
**                          EcuM_DetReportError                               **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "There are some pre-processing" */
FUNC(void, ECUM_CODE) EcuM_SlaveShutDownOrSleep(CoreIdType lddCoreId)
{
  uint8 slaveSleepModeIndex;
  uint8 coreMask;
  boolean sleepModeValid;
  /* polyspace-begin CERT-C:INT34-C [Not a defect:Low] "coreMask has been checked manual and not outside" */
  /* polyspace-begin RTE:SHF [Not a defect:Low] "coreMask has been checked manual and not outside */
  /* polyspace-begin CERT-C:INT32-C [Not a defect:Low] "coreMask has been checked manual and not outside" */
  /* polyspace +4 CERT-C:INT31-C [Not a defect:Low] "coreMask has been checked manual and not outside" */
  /* polyspace +3 CERT-C:INT02-C [Not a defect:Low] "coreMask has been checked manual and not outside" */
  /* polyspace +2 DEFECT:UINT_CONV_OVFL [Justified:Low] "coreMask has been checked manual and not outside" */
  /* polyspace +1 RTE:OVFL [Not a defect:Low] "coreMask has been checked manual and not outside */
  coreMask = ((uint8)ECUM_ONE << lddCoreId);
  /* polyspace-end RTE:SHF [Not a defect:Low] "coreMask has been checked manual and not outside */
  /* polyspace-end CERT-C:INT32-C [Not a defect:Low] "coreMask has been checked manual and not outside" */
  /* polyspace-end CERT-C:INT34-C [Not a defect:Low] "coreMask has been checked manual and not outside" */

  /* Perform slave shutdown sequence */
  if ((EcuM_ShutdownMask & coreMask) == coreMask)
  {
    EcuM_OnGoOffOne();

    /* Deinitializes the BSW Mode Manager */
    BswM_Deinit(); // LOOP FOR ALL PARTITIONS ON RUNNING CORE

    /* Deinitialize the schedule manager */
    SchM_Deinit();

    /* Set the event to signal the master about slave shutdown */
    EcuM_OsSetEvent(lddCoreId);
  }
  else if ((EcuM_HaltMask & coreMask) == coreMask)
  {
    /* Perform slave sleep sequence */
    sleepModeValid = EcuM_GoSleepSeq(&slaveSleepModeIndex);

    if (sleepModeValid == TRUE) /* sleepModeValid is valid */
    {
      /*
       * While in transition to sleep, if there is a wakeup source
       * start wakeup reaction sequence and do not enter halt sequence
       */
      if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
      {
        EcuM_WakeupRestartSeq();
      }
      else
      {
        /* Halt sequence */
        EcuM_SlaveCoreHaltSequence(slaveSleepModeIndex, lddCoreId);
      }
    } /* @ end if (sleepModeValid == TRUE) */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    else /* sleepModeValid is invalid */
    {
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_MAINFUNCTION_SID, ECUM_E_UNKNOWN_SLEEP_MODE);
    }
#endif
  } /* @ end if ((EcuM_HaltMask & coreMask) == coreMask) */
  else if ((EcuM_PollMask & coreMask) == coreMask)
  {
    /* Perform slave sleep sequence */
    sleepModeValid = EcuM_GoSleepSeq(&slaveSleepModeIndex);

    if (sleepModeValid == TRUE) /* sleepModeValid is valid */
    {
      /*
       * While in transition to sleep, if there is a wakeup source
       * start wakeup reaction sequence and do not enter poll sequence
       */
      if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
      {
        EcuM_WakeupRestartSeq();
      }
      else
      {
        /* Poll sequence */
        EcuM_SlaveCorePollSequence(slaveSleepModeIndex, lddCoreId);
      }
    } /* End of if(sleepModeValid is TRUE)  */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    else /* sleepModeValid is invalid */
    {
      /* Report to DET */
      (void)EcuM_DetReportError(ECUM_MAINFUNCTION_SID, ECUM_E_UNKNOWN_SLEEP_MODE);
    }
#endif
  } /* @ end if ((EcuM_PollMask & coreMask) == coreMask) */
  else
  /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
  {
    /* do nothing  */
  }
}
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
/*******************************************************************************
** Function Name        : EcuM_SlaveCoreHaltSequence                          **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Implement sequence slave core go halt.              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : slaveSleepModeIndex, lddCoreId                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_SleepModes, EcuM_ValidatedWakeupEvents,      **
**                          EcuM_PendingWakeupEvents                          **
**                        Function(s) invoked    :                            **
**                          EcuM_WakeupRestartSeq,                            **
**                          EcuM_OsSetEvent, EcuM_SetMode,                    **
**                          EnableAllInterrupts, DisableAllInterrupts         **
**                          EcuM_GetOSResource, EcuM_ReleaseOSResource,       **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_SlaveCoreHaltSequence(uint8 slaveSleepModeIndex, CoreIdType lddCoreId)
{
  /* Halt sequence */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
  /* polyspace +2 CWE:561 CWE:570 CWE:571 [Justified:Low] "It depends on user configuration" */
  /* polyspace +1 MISRA-C3:14.3 DEFECT:DEAD_CODE MISRA-C3:2.1 [Justified:Medium] "Condition is changed by user configuration" */
  if (EcuM_SleepModes[slaveSleepModeIndex].SleepModeSuspnd == TRUE)
  {
    /* Get OS Resource */
    EcuM_GetOSResource();
    /* Set the event to signal the master about slave sleep */
    EcuM_OsSetEvent(lddCoreId);
    /* Disable all the interrupts  */
    DisableAllInterrupts();
    /* Set MCU mode */
    EcuM_SetMode(EcuM_SleepModes[slaveSleepModeIndex].McuSleepModeType);
    /* Enable all the interrupts */
    EnableAllInterrupts();

    /* Start wakeup restart sequence if any validated or pending wakeup events */
    /* polyspace-begin RTE:UNR [Not a defect:Low] "The statement is used only to avoid compilation warning." */
    /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
    /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
    /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "This point is related to power consumption , global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by wake-up interrupt after MCU was in saving mode" */
    if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
    {
      EcuM_WakeupRestartSeq();
    }
    /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "This point is related to power consumption , global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by wake-up interrupt after MCU was in saving mode" */
    /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
    /* polyspace-end RTE:UNR [Not a defect:Low] "The statement is used only to avoid compilation warning." */
    /* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */

    EcuM_ReleaseOSResource();
  }
  /* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
}
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
/*******************************************************************************
** Function Name        : EcuM_SlaveCorePollSequence                          **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : Implement sequence slave core go Poll.              **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : slaveSleepModeIndex, lddCoreId                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : The ECU state Manager must be initialized           **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_SleepModes, EcuM_ValidatedWakeupEvents,      **
**                          EcuM_PendingWakeupEvents                          **
**                        Function(s) invoked    :                            **
**                          EcuM_WakeupRestartSeq, EcuM_OsSetEvent,           **
**                          Mcu_SetMode, EnableAllInterrupts,                 **
**                          DisableAllInterrupts, EcuM_ReleaseOSResource,     **
**                          EcuM_GetOSResource                                **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_SlaveCorePollSequence(uint8 slaveSleepModeIndex, CoreIdType lddCoreId)
{
  /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
  /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "Wake Up event shall be updated after api Mcu_setMode is called so polyspace can't detect is point" */
  /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "This point is related to power consumption , global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by wake-up interrupt after MCU was in saving mode" */
  /* polyspace-begin DEFECT:USELESS_IF [Not a defect:Low] "Value of SleepModeSuspnd could be changed according to user configuration" */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
  /* polyspace +1 CWE:571 [Justified:Low] "Reachable code by configuration change" */
  if (EcuM_SleepModes[slaveSleepModeIndex].SleepModeSuspnd == FALSE)
  {
    /* Get OS Resource */
    EcuM_GetOSResource();
    /* Set the event to signal the master about slave sleep */
    EcuM_OsSetEvent(lddCoreId);
    /* Disable all the interrupts */
    DisableAllInterrupts();
    /* Set MCU mode */
    Mcu_SetMode(EcuM_SleepModes[slaveSleepModeIndex].McuSleepModeType);
    /* Enable all interrupts */
    EnableAllInterrupts();

    /* Start wakeup restart sequence if any validated or pending wakeup events */
    if ((EcuM_ValidatedWakeupEvents != ECUM_NO_EVENTS) || (EcuM_PendingWakeupEvents != ECUM_NO_EVENTS))
    {
      EcuM_WakeupRestartSeq();
    }
    else
    /* polyspace +1 CWE:1071 [Justified:Low] "The statement is used only to avoid compilation warning." */
    {
      /* Do nothing */
    }

    EcuM_ReleaseOSResource();
  }
  /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "This point is related to power consumption , global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by wake-up interrupt after MCU was in saving mode" */
  /* polyspace-end RTE:UNR [Not a defect:Low] "Wake Up event shall be updated after api Mcu_setMode is called so polyspace can't detect is point" */
  /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
  /* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents would been updated by other task." */
  /* polyspace-end DEFECT:USELESS_IF [Not a defect:Low] "Value of SleepModeSuspnd could be changed according to user configuration" */
  /* polyspace-end RTE:UNR [Not a defect:Low] "Reachable code by configuration change" */
}
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
/*******************************************************************************
** Function Name        : EcuM_GetGptTicks                                    **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : It gives the next GPT ticks.                        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Non-Reentrant                                       **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpTickValue                                         **
**                                                                            **
** Return parameter     : None                                                **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)  :                               **
**                          EcuM_MasterAlarm, EcuM_RunningTimer               **
**                        Function(s) invoked :                               **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_GetGptTicks(P2VAR(uint32, AUTOMATIC, ECUM_DATA) lpTickValue)
{
  if (EcuM_MasterAlarm > EcuM_RunningTimer)
  {
    *lpTickValue = (uint32)ECUM_GPT_CHANNEL_TICK_MAX;
  }
  else
  {
    *lpTickValue = (uint32)ECUM_ZERO;
  }
}
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

#if (STD_ON == ECUM_DEV_ERROR_DETECT)
/*******************************************************************************
** Function Name        : EcuM_DetReportError                                 **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : If Dev Error Detection is enabled,                  **
**                        it stores last error status and reports to Det.     **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : LucApiId, LucErrorId                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK or E_NOT_OK)                   **
**                                                                            **
** Preconditions        : Dev Error Detection should be enabled.              **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_LastDetError                                 **
**                        Function(s) invoked    :                            **
**                          Det_ReportError                                   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calling [Not a defect:Low] "This is a standarized function for reporting error" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_DetReportError(uint8 LucApiId, uint8 LucErrorId)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  EcuM_LastDetError.InstanceId = ECUM_INSTANCE_ID;
  EcuM_LastDetError.ApiId      = LucApiId;
  EcuM_LastDetError.ErrorId    = LucErrorId;

  /*Report to DET */
  stdRetVal                    = Det_ReportError(ECUM_MODULE_ID, ECUM_INSTANCE_ID, LucApiId, LucErrorId);

  return stdRetVal;
}
#endif /* (STD_ON == ECUM_DEV_ERROR_DETECT) */

/*******************************************************************************
** Function Name        : EcuM_SearchSleepModeWakeupSource                    **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Searching index corresponding to a specific user**
**                        ONLY IN current Sleep Mode Wakeup source            **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : WakeupSource                                        **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : lpSourceIdx                                         **
**                                                                            **
** Return parameter     : boolean (TRUE, FALSE)                               **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_GusSleepModeIndex, EcuM_WakeupSource,        **
**                          EcuM_SleepModeId, EcuM_SleepModes                 **
**                        Function(s) invoked    :                            **
*******************************************************************************/
FUNC(boolean, ECUM_CODE)
EcuM_SearchSleepModeWakeupSource(P2VAR(uint8, AUTOMATIC, ECUM_DATA) lpSourceIdx, EcuM_WakeupSourceType WakeupSource)
{
  uint8 sourceIndex;

  /* variable to break the FOR loop */
  boolean searchResult;

  /* Set the search result flag to FALSE */
  searchResult = FALSE;

  /* Set the initial value */
  *lpSourceIdx = ECUM_NO_OF_WAKEUPSOURCES;

  if (EcuM_SleepModeId != ECUM_INVALID_SLEEPMODEID)
  {
    /* Check the WakeupSource by linear search */
    for (sourceIndex = (uint8)ECUM_ZERO; ((sourceIndex < ECUM_NO_OF_WAKEUPSOURCES) && (searchResult == FALSE));
         sourceIndex++)
    {
      if (EcuM_SleepModeId < ECUM_NO_OF_SLEEPMODES)
      {
        /* Is 'WakeupSource' matches with the configured WakeupSource with Sleepmode MASK */
        if (((WakeupSource & EcuM_WakeupSource[sourceIndex].WakeupSourceId) &
             (EcuM_SleepModes[EcuM_SleepModeId].WakeupSourceMask)) == EcuM_WakeupSource[sourceIndex].WakeupSourceId)
        {
          /* Set the search result flag to TRUE */
          searchResult = TRUE;

          /* Update index for Request Array index */
          *lpSourceIdx = sourceIndex;
        }
      } /* @ end if (EcuM_SleepModeId < ECUM_NO_OF_SLEEPMODES) */
    }
  } /* @ end if (EcuM_SleepModeId != ECUM_INVALID_SLEEPMODEID) */

  /* Return TRUE if found else FALSE */
  return (searchResult);
}

/*******************************************************************************
** Function Name        : EcuM_GetOSResource                                  **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Releasing OS Resource in wakeup sequence        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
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
**                          EcuM_OsResources                                  **
**                        Function(s) invoked    :                            **
**                          GetResource, GetCoreID                            **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_GetOSResource(void)
{
#if (ECUM_NO_OF_OSRESOURCES > ECUM_ZERO)
  uint8 osResInd;
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* polyspace +2 CERT-C:INT31-C [Justified:Low] "The CoreID is within 0-255 that could not be overflowed" */
  /* polyspace +1 DEFECT:UINT_CONV_OVFL [Justified:Low] "The CoreID is within 0-255 that could not be overflowed" */
  osResInd = (uint8)GetCoreID();
  /* polyspace +1 MISRA-C3:14.3 [Justified:Medium] "The coreID got from OS side and could be updated in the runtime environment" */
  if (osResInd < ECUM_NO_OF_OSRESOURCES)
  {
    (void)GetResource(EcuM_OsResources[osResInd]);
  }
#else
  osResInd = (uint8)ECUM_ZERO;
  (void)GetResource(EcuM_OsResources[osResInd]);
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */
#endif /* (ECUM_NO_OF_OSRESOURCES > ECUM_ZERO) */
}

/*******************************************************************************
** Function Name        : EcuM_ReleaseOSResource                              **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : For Releasing OS Resource in wakeup sequence        **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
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
**                          EcuM_OsResources                                  **
**                        Function(s) invoked    :                            **
**                          ReleaseResource, GetCoreID                        **
*******************************************************************************/
FUNC(void, ECUM_CODE) EcuM_ReleaseOSResource(void)
{
#if (ECUM_NO_OF_OSRESOURCES > ECUM_ZERO)
  uint8 osResInd;
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* polyspace +2 CERT-C:INT31-C [Justified:Low] "The CoreID is within 0-255 that could not be overflowed" */
  /* polyspace +1 DEFECT:UINT_CONV_OVFL [Justified:Low] "The CoreID is within 0-255 that could not be overflowed" */
  osResInd = (uint8)GetCoreID();
  /* polyspace +1 MISRA-C3:14.3 [Justified:Medium] "The coreID got from OS side and could be updated in the runtime environment" */
  if (osResInd < ECUM_NO_OF_OSRESOURCES)
  {
    (void)ReleaseResource(EcuM_OsResources[osResInd]);
  }
#else
  osResInd = (uint8)ECUM_ZERO;
  (void)ReleaseResource(EcuM_OsResources[osResInd]);
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */
#endif /* (ECUM_NO_OF_OSRESOURCES > ECUM_ZERO) */
}

/*******************************************************************************
** Function Name        : EcuM_GoHaltSequence                                 **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : EcuM_GoHaltSequence                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : sleepModeIndex                                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_HaltMask, EcuM_SleepCycle, EcuM_AlarmCycle,  **
**                          EcuM_AlarmExpired, EcuM_NextTick, EcuM_WakeupType,**
**                          EcuM_PostRunRequestStatus, EcuM_RunRequestStatus, **
**                          EcuM_PendingWakeupEvents,                         **
**                          EcuM_ValidatedWakeupEvents, EcuM_WaitingTaskId    **
**                        Function(s) invoked    :                            **
**                          GetSpinlock, ReleaseSpinlock, EcuM_DetReportError,**
**                          EcuM_OsWaitEvent, Gpt_EnableWakeup,               **
**                          EcuM_GetGptTicks, Gpt_EnableNotification,         **
**                          Gpt_StartTimer, Gpt_SetMode,                      **
**                          DisableAllInterrupts, EcuM_GenerateRamHash,       **
**                          EcuM_SetMode, EnableAllInterrupts,                **
**                          EcuM_CheckRamHash,                                **
**                          EcuM_ErrorHook, EcuM_ClearAlarm, Gpt_StopTimer,   **
**                          Gpt_DisableWakeup, Gpt_DisableNotification,       **
**                          EcuM_WakeupRestartSeq, EcuM_ReleaseOSResource,    **
**                          GetTaskID                                         **
*******************************************************************************/
/* polyspace +3 CODE-METRIC:path [Justified:Low] "High risk of code changes: HW control logic" */
/* polyspace +2 CODE-METRIC:calls [Justified:Low] "High risk of code changes: HW control logic" */
/* polyspace +1 CODE-METRIC:vg [Justified:Low] "This function should consider the conditions" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoHaltSequence(uint8 sleepModeIndex)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  uint8 retVal;

  /* Set Breakpoint Here for MODE_TEST_ECUM_LOWPOWER_MANUAL1 */

  /* Get OS Resource */
  EcuM_GetOSResource();
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  (void)GetTaskID(&EcuM_WaitingTaskId);
  (void)GetSpinlock(ECUM_OS_SPINLOCK);
  /* Set a sleep flag to be read by slave core */
  EcuM_HaltMask = ECUM_SLAVE_CORE_MASK;
  (void)ReleaseSpinlock(ECUM_OS_SPINLOCK);
  /* Wait for all slaves to complete their sleep sequence */
  EcuM_OsWaitEvent();

  /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_HaltMask would been updated by other task." */
  /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_HaltMask would been updated by other task." */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "EcuM_HaltMask shall be updated in other event" */
  /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "Related to cores synchronization mechanism, firstly EcuM_HaltMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_HaltMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  /* polyspace +1 CWE:561 CWE:570 CWE:571 [Justified:Low] "Related to cores synchronization mechanism, firstly EcuM_HaltMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_HaltMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  if (EcuM_HaltMask != (uint8)ECUM_ZERO)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_SHUTDOWN_FAILED);
#endif

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
  else
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */
  {
    EcuM_SleepCycle = TRUE;

    /* Set stdRetVal to E_OK */
    stdRetVal       = (Std_ReturnType)E_OK;

#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
    if (TRUE == EcuM_AlarmCycle)
    {
      /* Set Breakpoint Here for MODE_TEST_ECUM_LOWPOWER_MANUAL2 */

      Gpt_EnableWakeup(ECUM_GPT_CHANNEL_ID);
    }

    /* Enable data protection */
    SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
    EcuM_AlarmExpired = FALSE;
    /* Disable data protection */
    SchM_Exit_EcuM_ALARM_TIME_PROTECTION();

    /* Set Breakpoint Here for MODE_TEST_ECUM_LOWPOWER_MANUAL3 */

    while (EcuM_AlarmExpired == FALSE)
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */
    {
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
      SchM_Enter_EcuM_ALARM_TIME_PROTECTION();
      /* polyspace:begin<MISRA-C:1.1:Not a defect:Justify with annotations> Not a defect */
      if (EcuM_AlarmCycle == TRUE)
      {
        EcuM_GetGptTicks(&EcuM_NextTick);

        if (EcuM_NextTick > (uint32)ECUM_ZERO)
        {
          Gpt_EnableNotification(ECUM_GPT_CHANNEL_ID);
          Gpt_StartTimer(ECUM_GPT_CHANNEL_ID, EcuM_NextTick);
          Gpt_SetMode(GPT_MODE_SLEEP);
        }
        else
        {
          EcuM_AlarmExpired = TRUE;
          EcuM_SleepCycle   = FALSE;
        }

        EcuM_AlarmCycle = FALSE;
      }
      SchM_Exit_EcuM_ALARM_TIME_PROTECTION();
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

      /* Set Breakpoint Here for MODE_TEST_ECUM_LOWPOWER_MANUAL4 */

      DisableAllInterrupts();

      if ((TRUE == EcuM_SleepCycle) &&
          ((ECUM_NO_EVENTS == EcuM_ValidatedWakeupEvents) && (ECUM_NO_EVENTS == EcuM_PendingWakeupEvents)) &&
          (((uint8)ECUM_RUNSTATUS_RELEASED) == EcuM_RunRequestStatus) &&
          (((uint8)ECUM_RUNSTATUS_REQUESTED) != EcuM_PostRunRequestStatus))
      {
        /* Invoke before putting ECU to sleep */
        /* polyspace +1 MISRA-C3:2.2 [Justified:Medium] "Scope to be implemented by user" */
        EcuM_GenerateRamHash();

        /* Set Breakpoint Here for MODE_TEST_ECUM_LOWPOWER_MANUAL1~4 */

        /* Set Mcu mode */
        EcuM_SetMode(EcuM_SleepModes[sleepModeIndex].McuSleepModeType);
      }
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
      else
      {
        EcuM_AlarmExpired = TRUE;
      }
#endif

      EnableAllInterrupts();

      /* polyspace:end<MISRA-C:1.1:Not a defect:Justify with annotations> Not a defect */
    }

    /* Invoke after ECU is woken up from sleep */
    retVal = EcuM_CheckRamHash();

    /* Is RAM Integrity test failed */
    if (retVal == (uint8)ECUM_ZERO)
    {
      /* Invoke Callout error hook */
      EcuM_ErrorHook((uint16)ECUM_E_RAM_CHECK_FAILED);
    }
  } /* @ end if (EcuM_HaltMask is (uint8)ECUM_ZERO) */
  /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "Related to cores synchronization mechanism, firstly EcuM_HaltMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_HaltMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  /* polyspace-end RTE:UNR [Not a defect:Low] "EcuM_HaltMask shall be updated in other event" */
  /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_HaltMask would been updated by other task." */
  /* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_HaltMask would been updated by other task." */

  /* polyspace-begin RTE:UNR [Not a defect:Low] "EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents shall be updated in wakeup event" */
  if ((ECUM_NO_EVENTS != EcuM_ValidatedWakeupEvents) || (ECUM_NO_EVENTS != EcuM_PendingWakeupEvents))
  {
/* Start wakeup restart sequence if any validated or pending wakeup events */
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
    if (ECUM_WK_KNOWN_ALARM == EcuM_WakeupType)
    {
      /* Clear alarm */
      EcuM_ClearAlarm();

      /* Stop timer  */
      Gpt_StopTimer(ECUM_GPT_CHANNEL_ID);
      Gpt_DisableWakeup(ECUM_GPT_CHANNEL_ID);
      Gpt_DisableNotification(ECUM_GPT_CHANNEL_ID);
      Gpt_SetMode(GPT_MODE_NORMAL);
    }
#endif /* (STD_ON == ECUM_ALARM_CLOCK_PRESENT) */

    /* Perform wakeup restart sequence */
    EcuM_WakeupRestartSeq();

    /* Set Breakpoint Here for MODE_TEST_ECUM_LOWPOWER_MANUAL1~4 */

  } /* @ end if ((ECUM_NO_EVENTS != EcuM_ValidatedWakeupEvents) || (ECUM_NO_EVENTS != EcuM_PendingWakeupEvents)) */
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
  else
  {
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_UNKNOWN_WAKEUP_SOURCE);

    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
#endif /* End of if (STD_ON == ECUM_DEV_ERROR_DETECT) */
  /* polyspace-end RTE:UNR [Not a defect:Low] "EcuM_ValidatedWakeupEvents, EcuM_PendingWakeupEvents shall be updated in wakeup event" */

  /* Release OS Resource */
  EcuM_ReleaseOSResource();

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GoPollSequence                                 **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : EcuM_GoPollSequence                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : sleepModeIndex                                      **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_PollMask, EcuM_SleepModes,                   **
**                          EcuM_WaitingTaskId                                **
**                        Function(s) invoked    :                            **
**                          EcuM_GetOSResource, Mcu_SetMode,                  **
**                          EnableAllInterrupts, GetSpinlock, ReleaseSpinlock,**
**                          EcuM_OsWaitEvent, EcuM_DetReportError,            **
**                          EcuM_PollSeq, EcuM_ReleaseOSResource, GetTaskID   **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "There are a number of locks to avoid data race" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoPollSequence(uint8 sleepModeIndex)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Get OS Resource */
  EcuM_GetOSResource();

#if (STD_OFF == ECUM_MULTI_CORE_SUPPORT)
  /* Set Mcu mode */
  Mcu_SetMode(EcuM_SleepModes[sleepModeIndex].McuSleepModeType);
#else
  /* Disable all interrupts */
  DisableAllInterrupts();
  /* Set MCU mode */
  Mcu_SetMode(EcuM_SleepModes[sleepModeIndex].McuSleepModeType);
  /* Enable all interrupts */
  EnableAllInterrupts();
#endif

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  (void)GetTaskID(&EcuM_WaitingTaskId);
  (void)GetSpinlock(ECUM_OS_SPINLOCK);
  /* Set a shutdown flag to be read by slave core */
  EcuM_PollMask = ECUM_SLAVE_CORE_MASK;
  (void)ReleaseSpinlock(ECUM_OS_SPINLOCK);
  /* Wait for all slaves to complete their sleep sequence */
  EcuM_OsWaitEvent();

  /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_PollMask would been updated by other task." */
  /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_PollMask would been updated by other task." */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "Wake Up event shall be updated after api Mcu_setMode is called so polyspace can't detect is point" */
  /* polyspace-begin RTE:UNR [Not a defect:Low] "This point is multi task, global variables EcuM_PollMask would been updated by other task." */
  /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "Related to cores synchronization mechanism, firstly EcuM_PollMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_PollMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  /* polyspace +1 CWE:561 CWE:570 CWE:571 [Justified:Low] "Related to cores synchronization mechanism, firstly EcuM_PollMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_PollMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  if (EcuM_PollMask != (uint8)ECUM_ZERO)
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_SHUTDOWN_FAILED);
#endif
    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
  else
#endif /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */
  {
    /* Master Poll Sequence */
    EcuM_PollSeq();

    /* Set stdRetVal to E_OK */
    stdRetVal = (Std_ReturnType)E_OK;
  }
  /* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "Related to cores synchronization mechanism, firstly EcuM_HaltMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_HaltMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  /* polyspace-end RTE:UNR [Not a defect:Low] "Wake Up event shall be updated after api Mcu_setMode is called so polyspace can't detect is point" */
  /* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "This point is multi task, global variables EcuM_PollMask would been updated by other task." */
  /* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "This point is multi task, global variables EcuM_PollMask would been updated by other task." */
  /* polyspace-end RTE:UNR [Not a defect:Low] "This point is multi task, global variables EcuM_PollMask would been updated by other task." */

  EcuM_ReleaseOSResource();

  return stdRetVal;
}

/*******************************************************************************
** Function Name        : EcuM_GoDownSequence                                 **
**                                                                            **
** Service ID           : None                                                **
**                                                                            **
** Description          : EcuM_GoDownSequence                                 **
**                                                                            **
** Sync/Async           : Synchronous                                         **
**                                                                            **
** Re-entrancy          : Reentrant                                           **
**                                                                            **
** Input Parameters     : None                                                **
**                                                                            **
** InOut parameter      : None                                                **
**                                                                            **
** Output Parameters    : None                                                **
**                                                                            **
** Return parameter     : Std_ReturnType (E_OK, E_NOT_OK)                     **
**                                                                            **
** Preconditions        : None                                                **
**                                                                            **
** Remarks              : Global Variable(s)     :                            **
**                          EcuM_LastShutdown, EcuM_ShutdownCauseTarget       **
**                          EcuM_ShutdownMask, EcuM_WaitingTaskId             **
**                        Function(s) invoked    :                            **
**                          SchM_Enter_EcuM_SHUTDOWN_TARGET_PROTECTION,       **
**                          SchM_Exit_EcuM_SHUTDOWN_TARGET_PROTECTION,        **
**                          EcuM_OnGoOffOne, GetSpinlock, ReleaseSpinlock,    **
**                          EcuM_ClearAlarm, BswM_Deinit, SchM_Deinit,        **
**                          EcuM_OsWaitEvent, ShutdownAllCores,               **
**                          EcuM_DetReportError, ShutdownOS, GetTaskID        **
*******************************************************************************/
/* polyspace +1 CODE-METRIC:calls [Justified:Low] "There are a number of locks to avoid data race" */
FUNC(Std_ReturnType, ECUM_CODE) EcuM_GoDownSequence(void)
{
  /* Local variable for return value */
  Std_ReturnType stdRetVal;

  /* Enable data protection */
  SchM_Enter_EcuM_SHUTDOWN_TARGET_PROTECTION();

  /* Update Next recent shutdown Target state */
  EcuM_LastShutdown.NextRecentTarget        = EcuM_LastShutdown.MostRecentTarget;

  /* Update Last/Most Recent shutdown Target state */
  EcuM_LastShutdown.MostRecentTarget        = EcuM_ShutdownCauseTarget.SelectShutdownTarget;
  EcuM_LastShutdown.NextRecentShutDownCause = EcuM_LastShutdown.MostRecentShutDownCause;
  EcuM_LastShutdown.MostRecentShutDownCause = EcuM_ShutdownCauseTarget.ShutdownCause;
  /* Update Next recent reset mode id */
  EcuM_LastShutdown.NextRecentRstModeId     = EcuM_LastShutdown.MostRecentRstModeId;
  /* Update Last/Most Recent reset mode id */
  EcuM_LastShutdown.MostRecentRstModeId     = EcuM_ShutdownCauseTarget.ResetMode;
  /* Disable data protection */
  SchM_Exit_EcuM_SHUTDOWN_TARGET_PROTECTION();

  /* call to allow the system designer to notify that the GO OFF I state is about to be entered. */
  EcuM_OnGoOffOne();

#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  (void)GetTaskID(&EcuM_WaitingTaskId);
  (void)GetSpinlock(ECUM_OS_SPINLOCK);
  /* Set a shutdown flag to be read by slave core */
  EcuM_ShutdownMask = ECUM_SLAVE_CORE_MASK;
  (void)ReleaseSpinlock(ECUM_OS_SPINLOCK);
#endif
#if (STD_ON == ECUM_ALARM_CLOCK_PRESENT)
  EcuM_ClearAlarm();
#endif

  /* Deinitializes the BSW Mode Manager */
  BswM_Deinit();
  /* Deinitializes the schedule Manager */
  SchM_Deinit();

  if (EcuM_ShutdownCauseTarget.SelectShutdownTarget == ECUM_SHUTDOWN_TARGET_OFF)
  {
    /* Check for any Pending Wakeup Events, if present update the
     *   shutdownTarget as ECUM_SHUTDOWN_TARGET_RESET */
    if ((EcuM_PendingWakeupEvents != ECUM_NO_EVENTS) && (EcuM_ptrEcuMConfigPtr != NULL_PTR))
    {
      /* polyspace +2 RTE:NIV [Not a defect:Low] "Value of EcuM_ptrEcuMConfigPtr is generated by generation tool" */
      (void)EcuM_SelectShutdownTarget(ECUM_SHUTDOWN_TARGET_RESET, EcuM_ptrEcuMConfigPtr->EcuMDefaultResetMode);
    }
  }
#if (STD_ON == ECUM_MULTI_CORE_SUPPORT)
  /* Wait for all slaves to complete their shutdown */
  EcuM_OsWaitEvent();

  /* polyspace-begin RTE:UNR [Not a defect:Low] "EcuM_HaltMask shall be updated in other event, it's dependence on api EcuM_OsWaitEvent" */
  /* polyspace-begin MISRA-C3:2.1 [Not a defect:Low] "variable EcuM_ShutdownMask shall be update by other Event after EcuM_OsWaitEvent execute." */
  /* polyspace-begin MISRA-C3:14.3 [Not a defect:Low] "variable EcuM_ShutdownMask shall be update by other Event after EcuM_OsWaitEvent execute." */
  /* polyspace-begin DEFECT:DEAD_CODE [Not a defect:Low] "Related to cores synchronization mechanism, firstly EcuM_ShutdownMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_ShutdownMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  /* Call Shutdown for all cores if slave core has signalled sleep */
  /* polyspace +1 CWE:561 CWE:570 CWE:571 [Justified:Low] "Related to cores synchronization mechanism, firstly EcuM_ShutdownMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_ShutdownMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
  if (EcuM_ShutdownMask == (uint8)ECUM_ZERO)
  {
    ShutdownAllCores((StatusType)E_OK);

    /* Set stdRetVal to E_OK */
    stdRetVal = (Std_ReturnType)E_OK;
  }
  else
  {
#if (STD_ON == ECUM_DEV_ERROR_DETECT)
    /* Report to DET */
    (void)EcuM_DetReportError(ECUM_GODOWNHALTPOLL_SID, ECUM_E_SHUTDOWN_FAILED);
#endif
    /* Set stdRetVal to E_NOT_OK */
    stdRetVal = (Std_ReturnType)E_NOT_OK;
  }
/* polyspace-end DEFECT:DEAD_CODE [Not a defect:Low] "Related to cores synchronization mechanism, firstly EcuM_HaltMask is set to ECUM_SLAVE_CORE_MASK, and after that EcuM_HaltMask mask would been clear by slave cores in the waiting time EcuM_OsWaitEvent()" */
/* polyspace-end MISRA-C3:14.3 [Not a defect:Low] "variable EcuM_ShutdownMask shall be update by other Event." */
/* polyspace-end MISRA-C3:2.1 [Not a defect:Low] "variable EcuM_ShutdownMask shall be update by other Event." */
/* polyspace-end RTE:UNR [Not a defect:Low] "EcuM_HaltMask shall be updated in other event, it's dependence on api EcuM_OsWaitEvent" */
#else /* (STD_ON == ECUM_MULTI_CORE_SUPPORT) */
  ShutdownOS((StatusType)E_OK);

  /* Set stdRetVal to E_OK */
  stdRetVal = (Std_ReturnType)E_OK;
#endif

  return stdRetVal;
}

#define ECUM_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

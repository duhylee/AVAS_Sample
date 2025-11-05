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
**  SRC-MODULE: OsImp_Hook.c                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Provision of helper functions for OS Hooks                    **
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
** 1.0.0     11-Jun-2024    YE.Lee        CP44-7994                           **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace:begin<RTE:UNR:Not a defect : No Action Planned> This code has already been verified and no impact of this rule violation */
/* polyspace:begin<MISRA-C3:8.13:Not a defect:Justify with annotations> The pointer points const-qualified type */
/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "OsImp_Hook.h"

/*******************************************************************************
**                      Global Data                                           **
*******************************************************************************/
/* polyspace-begin DEFECT:DATA_RACE [Not a defect:High] "The variables use CoreId as a lndex" */
/* polyspace-begin MISRA-C3:8.7 [Not a Defect] "global variable can be used for external linkage" */
#define OSIMP_START_SEC_VAR_CLEARED_32
#include "MemMap.h"
uint32 OsImp_GulOsErrorCount[OSIMP_CORE_COUNT];
uint32 OsImp_GulOsLimitError[OSIMP_CORE_COUNT];
uint32 OsImp_GulOsStackFaultError[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"
OsImp_ErrorType OsImp_GaaOsError[OSIMP_CORE_COUNT][OSIMP_SZ_OSERROR];
#define OSIMP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"
/* polyspace-end MISRA-C3:8.7 */
/* polyspace-end DEFECT:DATA_RACE [Not a defect:High] "The variables use CoreId as a lndex" */

/*******************************************************************************
**                      Function Definitions                                  **
*******************************************************************************/
#define OSIMP_START_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
 ** Function Name        : OsImp_ToEnumError                                  **
 **                                                                           **
 ** Service ID           : NA                                                 **
 **                                                                           **
 ** Description          : This function is used to convert OS error type.    **
 **                        From StatusType to Os_ErrorValueType               **
 **                                                                           **
 ** Sync/Async           : Synchronous                                        **
 **                                                                           **
 ** Re-entrancy          : Re-entrant                                         **
 **                                                                           **
 ** Input Parameters     : LddError      Error reason                         **
 **                                      (range : 1 ~ 103)                    **
 ** InOut Parameters     : None                                               **
 **                                                                           **
 ** Output Parameters    : None                                               **
 **                                                                           **
 ** Return parameter     : The error code of Os_ErrorValueType                **
 **                                                                           **
 ** Preconditions        : None                                               **
 **                                                                           **
 ** Remarks              : Global Variable(s)     :                           **
 **                        None                                               **
 **                                                                           **
 **                        Function(s) invoked    :                           **
 **                        None                                               **
 ******************************************************************************/
/* polyspace +2 CODE-METRIC:VG [Justified:High] "using for Error Id" */
/* polyspace +1 CODE-METRIC:FXLN [Justified:High] "using for Error Id" */
FUNC(OsImp_ErrorValueType, OSIMP_CODE) OsImp_ToEnumError(StatusType LddError)
{
  OsImp_ErrorValueType err;

  switch (LddError)
  {
    case E_OK:
      err = _E_OK;
      break;
    case E_OS_ACCESS:
      err = _E_OS_ACCESS;
      break;
    case E_OS_CALLEVEL:
      err = _E_OS_CALLEVEL;
      break;
    case E_OS_ID:
      err = _E_OS_ID;
      break;
    case E_OS_LIMIT:
      err = _E_OS_LIMIT;
      break;
    case E_OS_NOFUNC:
      err = _E_OS_NOFUNC;
      break;
    case E_OS_RESOURCE:
      err = _E_OS_RESOURCE;
      break;
    case E_OS_STATE:
      err = _E_OS_STATE;
      break;
    case E_OS_VALUE:
      err = _E_OS_VALUE;
      break;
    case E_OS_SERVICEID:
      err = _E_OS_SERVICEID;
      break;
    case E_OS_ILLEGAL_ADDRESS:
      err = _E_OS_ILLEGAL_ADDRESS;
      break;
    case E_OS_MISSINGEND:
      err = _E_OS_MISSINGEND;
      break;
    case E_OS_DISABLEDINT:
      err = _E_OS_DISABLEDINT;
      break;
    case E_OS_CORE:
      err = _E_OS_CORE;
      break;
    case E_OS_INTERFERENCE_DEADLOCK:
      err = _E_OS_INTERFERENCE_DEADLOCK;
      break;
    case E_OS_NESTING_DEADLOCK:
      err = _E_OS_NESTING_DEADLOCK;
      break;
    case E_OS_SPINLOCK:
      err = _E_OS_SPINLOCK;
      break;
    case E_OS_PARAM_POINTER:
      err = _E_OS_PARAM_POINTER;
      break;
    case E_OS_STACKFAULT:
      err = _E_OS_STACKFAULT;
      break;
    case E_OS_PROTECTION_MEMORY:
      err = _E_OS_PROTECTION_MEMORY;
      break;
    case E_OS_PROTECTION_TIME:
      err = _E_OS_PROTECTION_TIME;
      break;
    case E_OS_PROTECTION_LOCKED:
      err = _E_OS_PROTECTION_LOCKED;
      break;
    case E_OS_PROTECTION_EXCEPTION:
      err = _E_OS_PROTECTION_EXCEPTION;
      break;
    case E_OS_PROTECTION_ARRIVAL:
      err = _E_OS_PROTECTION_ARRIVAL;
      break;
    case E_OS_SYS_ALARM_INUSE:
      err = _E_OS_SYS_ALARM_INUSE;
      break;
    case E_OS_SYS_RAMECC:
      err = _E_OS_SYS_RAMECC;
      break;
    case E_OS_SYS_DFLASHECC:
      err = _E_OS_SYS_DFLASHECC;
      break;
    case E_OS_SYS_PFLASHECC:
      err = _E_OS_SYS_PFLASHECC;
      break;
    case E_OS_SYS_CORE_IS_DOWN:
      err = _E_OS_SYS_CORE_IS_DOWN;
      break;
    case E_OS_SYS_NMI:
      err = _E_OS_SYS_NMI;
      break;
    case E_OS_SYS_INTERCOREMSG:
      err = _E_OS_SYS_INTERCOREMSG;
      break;
    default:
      err = _E_OS_SYS_PANIC;
      break;
  }
  return err;
}

#if ((OSIMP_ERROR_HOOK == STD_ON) && (OSIMP_USE_GET_SERVICE_ID == STD_ON))
/*****************************************************************************
 ** Function Name        : OsImp_GetErrorEnumServiceId                      **
 **                                                                         **
 ** Service ID           : NA                                               **
 **                                                                         **
 ** Description          : This function is used to get the OS service ID   **
 **                        where the error occurred.                        **
 **                                                                         **
 ** Sync/Async           : Synchronous                                      **
 **                                                                         **
 ** Re-entrancy          : Non Re-entrant                                   **
 **                                                                         **
 ** Input Parameters     : None                                             **
 **                                                                         **
 ** InOut Parameters     : None                                             **
 **                                                                         **
 ** Output Parameters    : None                                             **
 **                                                                         **
 ** Return parameter     : The Os Service Id of OsImp_ErrorApiType          **
 **                                                                         **
 ** Preconditions        : None                                             **
 **                                                                         **
 ** Remarks              : Global Variable(s)     :                         **
 **                        None                                             **
 **                                                                         **
 **                        Function(s) invoked    :                         **
 **                        OSErrorGetServiceId()                            **
 *****************************************************************************/
/* polyspace +2 CODE-METRIC:FXLN [Justified:High] "using for Error Id" */
/* polyspace +1 CODE-METRIC:VG [Justified:High] "using for Error Id" */
FUNC(OsImp_ErrorApiType, OSIMP_CODE) OsImp_GetErrorEnumServiceId(void)
{
  OSServiceIdType serviceId;
  OsImp_ErrorApiType enumApiId;

  serviceId = OSErrorGetServiceId();

  switch (serviceId)
  {
    /* services for memory protection */
    #if (OSIMP_MEMORY_PROTECTION == STD_ON)
    #if (OSIMP_TRUSTED_FUNC_COUNT != OS_ZERO)
    case OSServiceId_CallTrustedFunction:
      enumApiId = _CallTrustedFunction;
      break;
    #endif
    #endif /* #if (OS_MEMORY_PROTECTION == STD_ON) */

    /* services for OS-Application */
    #if (OSIMP_APPLICATION == STD_ON)
    case OSServiceId_TerminateApplication:
      enumApiId = _TerminateApplication;
      break;
    case OSServiceId_AllowAccess:
      enumApiId = _AllowAccess;
      break;
    case OSServiceId_GetApplicationState:
      enumApiId = _GetApplicationState;
      break;
    #endif /* (OS_APPLICATION == STD_ON) */

    /* services for Task */
    #if (OSIMP_TASK == STD_ON)
    case OSServiceId_ActivateTask:
      enumApiId = _ActivateTask;
      break;
    case OSServiceId_TerminateTask:
      enumApiId = _TerminateTask;
      break;
    case OSServiceId_ChainTask:
      enumApiId = _ChainTask;
      break;
    case OSServiceId_Schedule:
      enumApiId = _Schedule;
      break;
    case OSServiceId_GetTaskID:
      enumApiId = _GetTaskID;
      break;
    case OSServiceId_GetTaskState:
      enumApiId = _GetTaskState;
      break;
    case OSServiceId_ActivateTaskAsyn:
      enumApiId = _ActivateTaskAsyn;
      break;
    #endif /* #if (OS_TASK == STD_ON) */

    /* services for resource */
    #if (OSIMP_RESOURCE == STD_ON)
    case OSServiceId_GetResource:
      enumApiId = _GetResource;
      break;
    case OSServiceId_ReleaseResource:
      enumApiId = _ReleaseResource;
      break;
    #endif /* #if (OS_RESOURCE == STD_ON) */

    /* services for event */
    #if (OSIMP_EVENT == STD_ON)
    case OSServiceId_SetEvent:
      enumApiId = _SetEvent;
      break;
    case OSServiceId_ClearEvent:
      enumApiId = _ClearEvent;
      break;
    case OSServiceId_GetEvent:
      enumApiId = _GetEvent;
      break;
    case OSServiceId_WaitEvent:
      enumApiId = _WaitEvent;
      break;
    case OSServiceId_SetEventAsyn:
      enumApiId = _SetEventAsyn;
      break;
    #endif /* #if (OS_EVENT == STD_ON) */

    /* services for alarm */
    #if (OSIMP_ALARM == STD_ON)
    case OSServiceId_GetAlarmBase:
      enumApiId = _GetAlarmBase;
      break;
    case OSServiceId_GetAlarm:
      enumApiId = _GetAlarm;
      break;
    case OSServiceId_SetRelAlarm:
      enumApiId = _SetRelAlarm;
      break;
    case OSServiceId_SetAbsAlarm:
      enumApiId = _SetAbsAlarm;
      break;
    case OSServiceId_CancelAlarm:
      enumApiId = _CancelAlarm;
      break;
    #endif /* #if (OS_ALARM == STD_ON) */

    /* services for counter */
    #if (OSIMP_COUNTER == STD_ON)
    case OSServiceId_IncrementCounter:
      enumApiId = _IncrementCounter;
      break;
    case OSServiceId_GetCounterValue:
      enumApiId = _GetCounterValue;
      break;
    case OSServiceId_GetElapsedValue:
      enumApiId = _GetElapsedValue;
      break;
    #endif /* #if (OS_COUNTER == STD_ON) */

    /* services for scheduletable */
    #if (OSIMP_SCHEDTABLE == STD_ON)
    case OSServiceId_StartScheduleTableRel:
      enumApiId = _StartScheduleTableRel;
      break;
    case OSServiceId_StartScheduleTableAbs:
      enumApiId = _StartScheduleTableAbs;
      break;
    case OSServiceId_StopScheduleTable:
      enumApiId = _StopScheduleTable;
      break;
    case OSServiceId_NextScheduleTable:
      enumApiId = _NextScheduleTable;
      break;
    #if (OSIMP_SCHED_EXPLICIT_SYNC == STD_ON)
    case OSServiceId_StartScheduleTableSynchron:
      enumApiId = _StartScheduleTableSynchron;
      break;
    case OSServiceId_SyncScheduleTable:
      enumApiId = _SyncScheduleTable;
      break;
    case OSServiceId_SetScheduleTableAsync:
      enumApiId = _SetScheduleTableAsync;
      break;
    #endif /* #if (OS_SCHED_EXPLICIT_SYNC == STD_ON) */
    case OSServiceId_GetScheduleTableStatus:
      enumApiId = _GetScheduleTableStatus;
      break;
    #endif /* #if (OS_SCHEDTABLE == STD_ON) */

    #if (OSIMP_SPINLOCK == STD_ON)
    case OSServiceId_GetSpinlock:
      enumApiId = _GetSpinlock;
      break;
    case OSServiceId_ReleaseSpinlock:
      enumApiId = _ReleaseSpinlock;
      break;
    case OSServiceId_TryToGetSpinlock:
      enumApiId = _TryToGetSpinlock;
      break;
    #endif /* #if (OS_SPINLOCK == STD_ON) */

    #if ((OSIMP_TRUSTED_START_INDX != OS_ZERO) && (OSIMP_PERIPHERAL == STD_ON))
    case OSServiceId_ReadPeripheral8:
      enumApiId = _ReadPeripheral8;
      break;
    case OSServiceId_ReadPeripheral16:
      enumApiId = _ReadPeripheral16;
      break;
    case OSServiceId_ReadPeripheral32:
      enumApiId = _ReadPeripheral32;
      break;
    case OSServiceId_WritePeripheral8:
      enumApiId = _WritePeripheral8;
      break;
    case OSServiceId_WritePeripheral16:
      enumApiId = _WritePeripheral16;
      break;
    case OSServiceId_WritePeripheral32:
      enumApiId = _WritePeripheral32;
      break;
    case OSServiceId_ModifyPeripheral8:
      enumApiId = _ModifyPeripheral8;
      break;
    case OSServiceId_ModifyPeripheral16:
      enumApiId = _ModifyPeripheral16;
      break;
    case OSServiceId_ModifyPeripheral32:
      enumApiId = _ModifyPeripheral32;
      break;
    #endif /* #if ((OS_TRUSTED_START_INDX != OS_ZERO) && (OS_PERIPHERAL == STD_ON)) */

    #if (OSIMP_CAT2_ISR_COUNT != OS_ZERO)
    case OSServiceId_DisableInterruptSource:
      enumApiId = _DisableInterruptSource;
      break;
    case OSServiceId_EnableInterruptSource:
      enumApiId = _EnableInterruptSource;
      break;
    case OSServiceId_ClearPendingInterrupt:
      enumApiId = _ClearPendingInterrupt;
      break;
    #endif /* #if (OS_CAT2_ISR_COUNT != OS_ZERO) */

    case OSServiceId_ControlIdle:
      enumApiId = _ControlIdle;
      break;

    default:
      enumApiId = _NoAPI;
      break;
  }
  return enumApiId;
}
#endif /* End of #if ((OS_ERROR_HOOK == STD_ON) && (OS_USE_GET_SERVICE_ID .. */

#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"

/*******************************************************************************
**               PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                 **
*******************************************************************************/
/* polyspace:end<MISRA-C3:8.13:Not a defect:Justify with annotations> The pointer points const-qualified type */
/* polyspace:end<RTE:UNR:Not a defect : No Action Planned> This code has already been verified and no impact of this rule violation */
/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/


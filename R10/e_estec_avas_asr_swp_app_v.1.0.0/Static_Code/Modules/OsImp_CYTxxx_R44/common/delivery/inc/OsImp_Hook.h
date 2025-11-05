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
**  SRC-MODULE: OsImp_Hook.h                                                  **
**                                                                            **
**  TARGET    : All                                                           **
**                                                                            **
**  PRODUCT   : AUTOSAR OS Improvement Code                                   **
**                                                                            **
**  PURPOSE   : Header file for Os Hook containing the declaration of error   **
**              information                                                   **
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
** 1.1.0     07-Jul-2025    IJ.Won        CP44STD-6758                        **
** 1.0.0     11-Jun-2024    YE.Lee        CP44-7994                           **
*******************************************************************************/

/*******************************************************************************
**              PRE-JUSTIFICATION BEGIN (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-begin MISRA-C3:D4.5 [Not a Defect] "Declare a name _VAR because it is same with VAR" */

#ifndef OSIMP_HOOK_H
#define OSIMP_HOOK_H

/*******************************************************************************
**                      Include Section                                       **
*******************************************************************************/
#include "Os.h"
#include "Os_ErrorExternal.h"
#include "OsImp.h"
/*******************************************************************************
**                      Global Data Types                                     **
*******************************************************************************/
#define OSIMP_SZ_OSERROR 8
#define OSIMP_MASK_OSERROR_BUF 0x7

/** OS Error code redefine for easy to see in debugger */
typedef enum
{
  _E_OK = E_OK,
  _E_OS_ACCESS = E_OS_ACCESS,       /* Access to the service/object denied */
  _E_OS_CALLEVEL = E_OS_CALLEVEL,   /* Access to the service from
                                       the ISR is not permitted */
  _E_OS_ID = E_OS_ID,               /* Object ID is invalid */
  _E_OS_LIMIT = E_OS_LIMIT,         /* Limit of services/objects exceeded */
  _E_OS_NOFUNC = E_OS_NOFUNC,       /* The object is not used,
                                       service rejected */
  _E_OS_RESOURCE = E_OS_RESOURCE,   /* Task still occupies resource */
  _E_OS_STATE = E_OS_STATE,         /* The state of the object is not correct
                                       for the required service */
  _E_OS_VALUE = E_OS_VALUE,         /* Value outside of the admissible limit */
  _E_OS_SERVICEID = E_OS_SERVICEID, /* Service can not be called */
  _E_OS_ILLEGAL_ADDRESS = E_OS_ILLEGAL_ADDRESS, /* An invalid address is given
                                                  as a parameter to a service */
  _E_OS_MISSINGEND = E_OS_MISSINGEND,   /* Tasks terminates without a
                                          TerminateTask() or ChainTask() call */
  _E_OS_DISABLEDINT = E_OS_DISABLEDINT, /* A service of the OS is called inside
                                           an interrupt disable/enable pair */
  _E_OS_CORE = E_OS_CORE,          /* The OS API is not allowed between cores */
  _E_OS_INTERFERENCE_DEADLOCK = E_OS_INTERFERENCE_DEADLOCK, /* The spinlock
                                      referred by the parameter SpinlockID is
                             already occupied by a TASK/ISR2 on the same core */
  _E_OS_NESTING_DEADLOCK = E_OS_NESTING_DEADLOCK, /* A TASK tries to occupy the
                                    spinlock while holding a different spinlock
                                           in a way that may cause a deadlock */
  _E_OS_SPINLOCK = E_OS_SPINLOCK,  /* This error means de-scheduling with
                                                           occupied spinlock. */
  _E_OS_PARAM_POINTER = E_OS_PARAM_POINTER, /* A pointer argument of an API is
                                                                 NULL pointer */
  _E_OS_STACKFAULT = E_OS_STACKFAULT,       /* A stack fault detected via
                                                   stack monitoring by the OS */
  _E_OS_PROTECTION_MEMORY = E_OS_PROTECTION_MEMORY, /* A memory access
                                                         violation occurred */
  _E_OS_PROTECTION_TIME = E_OS_PROTECTION_TIME, /* A Task/Category 2 ISR exceeds
                                                    its execution time budget */
  _E_OS_PROTECTION_LOCKED = E_OS_PROTECTION_LOCKED, /* A Task/Category 2 ISR
                                                          blocks for too long */
  _E_OS_PROTECTION_EXCEPTION = E_OS_PROTECTION_EXCEPTION,  /* A trap occurred */
  _E_OS_PROTECTION_ARRIVAL = E_OS_PROTECTION_ARRIVAL, /* A Task/Category 2 ISR
                                                        arrives before its
                                                        timeframe has expired */
  /* Implementation specific error codes */
  _E_OS_SYS_ALARM_INUSE = E_OS_SYS_ALARM_INUSE,/* Counter interrupt is nested */
  _E_OS_SYS_RAMECC = E_OS_SYS_RAMECC, /* An ECC error has occurred on the RAM */
  _E_OS_SYS_DFLASHECC = E_OS_SYS_DFLASHECC, /* An ECC error has occurred
                                                            on the Data Flash */
  _E_OS_SYS_PFLASHECC = E_OS_SYS_PFLASHECC, /* An ECC error has occurred
                                                         on the Program Flash */
  _E_OS_SYS_CORE_IS_DOWN = E_OS_SYS_CORE_IS_DOWN, /* This error code means that
                                              the core is shutting down state */
  _E_OS_SYS_PANIC = E_OS_SYS_PANIC,       /* OS fatal error: Assertion failed */
  _E_OS_SYS_NMI = E_OS_SYS_NMI,           /* This error code means that
                                                        NMI handling is fault */
  _E_OS_SYS_INTERCOREMSG = E_OS_SYS_INTERCOREMSG, /* A problem occurred during
                                           the inter-core API request process */
} OsImp_ErrorValueType;

/** OS Service id redefine for easy to see in debugger */
typedef enum
{
  _StartOS = OSServiceId_StartOS,
  _ShutdownOS = OSServiceId_ShutdownOS,
  _GetActiveApplicationMode = OSServiceId_GetActiveApplicationMode,

  /* memory protection services */
  _CallTrustedFunction = OSServiceId_CallTrustedFunction,
  _CheckISRMemoryAccess = OSServiceId_CheckISRMemoryAccess,
  _CheckTaskMemoryAccess = OSServiceId_CheckTaskMemoryAccess,

  /* OS-Application services */
  _GetApplicationID = OSServiceId_GetApplicationID,
  _CheckObjectAccess = OSServiceId_CheckObjectAccess,
  _CheckObjectOwnership = OSServiceId_CheckObjectOwnership,
  _TerminateApplication = OSServiceId_TerminateApplication,
  _AllowAccess = OSServiceId_AllowAccess,
  _GetApplicationState = OSServiceId_GetApplicationState,

  _ShutdownAllCores = OSServiceId_ShutdownAllCores,

  /* task management services */
  _ActivateTask = OSServiceId_ActivateTask,
  _TerminateTask = OSServiceId_TerminateTask,
  _ChainTask = OSServiceId_ChainTask,
  _Schedule = OSServiceId_Schedule,
  _GetTaskID = OSServiceId_GetTaskID,
  _GetTaskState = OSServiceId_GetTaskState,
  _ActivateTaskAsyn = OSServiceId_ActivateTaskAsyn,

  /* interrupt handling services */
  _ResumeAllInterrupts = OSServiceId_ResumeAllInterrupts,
  _SuspendAllInterrupts = OSServiceId_SuspendAllInterrupts,
  _ResumeOSInterrupts = OSServiceId_ResumeOSInterrupts,
  _SuspendOSInterrupts = OSServiceId_SuspendOSInterrupts,
  _EnableAllInterrupts = OSServiceId_EnableAllInterrupts,
  _DisableAllInterrupts = OSServiceId_DisableAllInterrupts,
  _GetISRID = OSServiceId_GetISRID,
  _DisableInterruptSource = OSServiceId_DisableInterruptSource,
  _EnableInterruptSource = OSServiceId_EnableInterruptSource,
  _ClearPendingInterrupt = OSServiceId_ClearPendingInterrupt,

  /* resource management services */
  _GetResource = OSServiceId_GetResource,
  _ReleaseResource = OSServiceId_ReleaseResource,

  /* event control services */
  _SetEvent = OSServiceId_SetEvent,
  _ClearEvent = OSServiceId_ClearEvent,
  _GetEvent = OSServiceId_GetEvent,
  _WaitEvent = OSServiceId_WaitEvent,
  _SetEventAsyn = OSServiceId_SetEventAsyn,

  /* counter services */
  _IncrementCounter = OSServiceId_IncrementCounter,
  _GetCounterValue = OSServiceId_GetCounterValue,
  _GetElapsedValue = OSServiceId_GetElapsedValue,
  /* alarms services */
  _GetAlarmBase = OSServiceId_GetAlarmBase,
  _GetAlarm = OSServiceId_GetAlarm,
  _SetRelAlarm = OSServiceId_SetRelAlarm,
  _SetAbsAlarm = OSServiceId_SetAbsAlarm,
  _CancelAlarm = OSServiceId_CancelAlarm,

  /* schedule table services */
  _StartScheduleTableAbs = OSServiceId_StartScheduleTableAbs,
  _StartScheduleTableRel = OSServiceId_StartScheduleTableRel,
  _StopScheduleTable = OSServiceId_StopScheduleTable,
  _NextScheduleTable = OSServiceId_NextScheduleTable,
  _SyncScheduleTable = OSServiceId_SyncScheduleTable,
  _SetScheduleTableAsync = OSServiceId_SetScheduleTableAsync,
  _GetScheduleTableStatus = OSServiceId_GetScheduleTableStatus,
  _StartScheduleTableSynchron = OSServiceId_StartScheduleTableSynchron,

  /* multi-core services */
  _GetSpinlock = OSServiceId_GetSpinlock,
  _TryToGetSpinlock = OSServiceId_TryToGetSpinlock,
  _ReleaseSpinlock = OSServiceId_ReleaseSpinlock,
  _GetCoreID = OSServiceId_GetCoreID,
  _StartCore = OSServiceId_StartCore,

  /* peripheral services */
  _ReadPeripheral8 = OSServiceId_ReadPeripheral8,
  _ReadPeripheral16 = OSServiceId_ReadPeripheral16,
  _ReadPeripheral32 = OSServiceId_ReadPeripheral32,
  _WritePeripheral8 = OSServiceId_WritePeripheral8,
  _WritePeripheral16 = OSServiceId_WritePeripheral16,
  _WritePeripheral32 = OSServiceId_WritePeripheral32,
  _ModifyPeripheral8 = OSServiceId_ModifyPeripheral8,
  _ModifyPeripheral16 = OSServiceId_ModifyPeripheral16,
  _ModifyPeripheral32 = OSServiceId_ModifyPeripheral32,

  /* control idle services */
  _ControlIdle = OSServiceId_ControlIdle,

  /* No API service (e.g. Stack Monitoring) */
  _NoAPI = OS_INVALID_VALUE,
} OsImp_ErrorApiType;

/* polyspace-begin MISRA-C3:19.2 [Not a defect:Low] "These unions are used for debugging purposes only" */
/** This union is defined for first parameter of OS API */
typedef union
{
  TrustedFunctionIndexType OsTrustedFunctionIndexId;
  TaskType OsTaskId;
  ScheduleTableType OsScheduleTableId;
  ScheduleTableType OsScheduleTableId_From;
  CounterType OsCounterId;
  ApplicationType OsApplicationId;
  TaskRefType OsTaskIdRef;                   /* GetTaskID's 1st param - TaskID */
  ResourceType OsResourceId;
  EventMaskType OsMask;
  AlarmType OsAlarmId;
  SpinlockIdType OsSpinlockId;
  CoreIDType OsCoreId;                    /* ControlIdle's 1st param - CoreID */
  AreaIdType OsArea;
  ISRType OsISRId;
} OsImp_ParamBlockType1;

/** This union is defined for second parameter of OS API */
typedef union
{
  P2VAR(void, AUTOMATIC, OSIMP_VAR) OsTrustedFunctionParams;
  TickType OsOffset;
  TickType OsStart;
  ScheduleTableType OsScheduleTableId_To;
  TickType OsValue;
  ScheduleTableStatusRefType OsScheduleStatus;
  TickRefType OsValueRef;                    /* GetCounterValue's 2nd param - Value */
                                           /* GetElapsedValue's 2nd param - Value */
  RestartType OsRestartOption;
  ApplicationStateRefType OsAppValueRef;     /* GetApplicationState's 2nd param - Value */
  TaskStateRefType OsState;
  EventMaskType OsMask;
  EventMaskRefType OsEvent;
  AlarmBaseRefType OsInfo;
  TickRefType OsTick;
  TickType OsIncrement;
  TickType OsTickStart;                      /* SetAbsAlarm's 2nd param - Start */
  TryToGetSpinlockType* OsSuccess;
  IdleModeType OsIdleMode;                   /* ControlIdle's 2nd param - IdleMode */
  P2CONST(uint32, AUTOMATIC, OSIMP_CONST) OsAddressR;
  P2CONST(uint32, AUTOMATIC, OSIMP_CONST) OsAddressW;
  P2CONST(uint32, AUTOMATIC, OSIMP_CONST) OsAddressM;
  boolean OsClearPending;
} OsImp_ParamBlockType2;

/** This union is defined for third parameter of OS API */
typedef union
{
  TickRefType OsElapsedValue;
  TickType OsCycle;
  uint32* OsReadvalue;
  uint32 OsWriteValue;
  uint32 OsClearmask;
} OsImp_ParamBlockType3;

typedef union
{
  uint32 OsSetmask;
} OsImp_ParamBlockType4;
/* polyspace-end MISRA-C3:19.2 [Justified:Low] "These unions are used to specify error type" */

/** This structure is defined for OS error information type */
typedef struct
{
  OsImp_ErrorApiType enApi;       /**< OS API name */
  OsImp_ErrorValueType enErrorNo; /**< Error reason */
  OsImp_ParamBlockType1 unPar1;   /**< OS API first parameter */
  OsImp_ParamBlockType2 unPar2;   /**< OS API second parameter */
  OsImp_ParamBlockType3 unPar3;   /**< OS API third parameter */
  OsImp_ParamBlockType4 unPar4;   /**< OS API fourth parameter */
} OsImp_ErrorType;

#define OSIMP_START_SEC_VAR_CLEARED_32
#include "MemMap.h"
extern VAR(uint32, OSIMP_VAR) OsImp_GulOsErrorCount[OSIMP_CORE_COUNT];
extern VAR(uint32, OSIMP_VAR) OsImp_GulOsLimitError[OSIMP_CORE_COUNT];
extern VAR(uint32, OSIMP_VAR) OsImp_GulOsStackFaultError[OSIMP_CORE_COUNT];
#define OSIMP_STOP_SEC_VAR_CLEARED_32
#include "MemMap.h"

#define OSIMP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"
extern VAR(OsImp_ErrorType, OSIMP_VAR) OsImp_GaaOsError[OSIMP_CORE_COUNT][OSIMP_SZ_OSERROR];
#define OSIMP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/*******************************************************************************
**                      Function Prototypes                                   **
*******************************************************************************/
#define OSIMP_START_SEC_CODE
#include "MemMap.h"
extern FUNC(OsImp_ErrorValueType, OSIMP_CODE) OsImp_ToEnumError(StatusType LddError);
extern FUNC(OsImp_ErrorApiType, OSIMP_CODE) OsImp_GetErrorEnumServiceId(void);
#define OSIMP_STOP_SEC_CODE
#include "MemMap.h"

#endif /* OSIMP_HOOK_H */

/*******************************************************************************
**              PRE-JUSTIFICATION END (MISRA-C RULE CHECKER)                **
*******************************************************************************/
/* polyspace-end MISRA-C3:D4.5 */

/*******************************************************************************
**                      End of File                                           **
*******************************************************************************/

